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

extern "C" u32 __h18_call_0014e634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014e634"); // 0x0014e634
extern "C" u32 __h18_call_002b0408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b0408"); // 0x002b0408
extern "C" u32 __h18_call_0016e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e468"); // 0x0016e468
extern "C" u32 __h18_call_0016ce08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce08"); // 0x0016ce08
extern "C" u32 __h18_call_0016ce20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce20"); // 0x0016ce20
extern "C" u32 __h18_call_0016ce34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce34"); // 0x0016ce34
extern "C" u32 __h18_call_0016ce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce48"); // 0x0016ce48
extern "C" u32 __h18_call_0016ce5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce5c"); // 0x0016ce5c
extern "C" u32 __h18_call_0016ce70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce70"); // 0x0016ce70
extern "C" u32 __h18_call_0016ce84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce84"); // 0x0016ce84
extern "C" u32 __h18_call_0016ce9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce9c"); // 0x0016ce9c
extern "C" u32 __h18_call_0016c4b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c4b0"); // 0x0016c4b0
extern "C" u32 __h18_call_00174a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a68"); // 0x00174a68
extern "C" u32 __h18_call_00173408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173408"); // 0x00173408
extern "C" u32 __h18_call_00173420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173420"); // 0x00173420
extern "C" u32 __h18_call_00173434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173434"); // 0x00173434
extern "C" u32 __h18_call_00173448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173448"); // 0x00173448
extern "C" u32 __h18_call_0017345c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017345c"); // 0x0017345c
extern "C" u32 __h18_call_00173470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173470"); // 0x00173470
extern "C" u32 __h18_call_00173484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173484"); // 0x00173484
extern "C" u32 __h18_call_0017349c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017349c"); // 0x0017349c
extern "C" u32 __h18_call_00172ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ab0"); // 0x00172ab0
extern "C" u32 __h18_call_0017b068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b068"); // 0x0017b068
extern "C" u32 __h18_call_00179a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a08"); // 0x00179a08
extern "C" u32 __h18_call_00179a20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a20"); // 0x00179a20
extern "C" u32 __h18_call_00179a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a34"); // 0x00179a34
extern "C" u32 __h18_call_00179a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a48"); // 0x00179a48
extern "C" u32 __h18_call_00179a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a5c"); // 0x00179a5c
extern "C" u32 __h18_call_00179a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a70"); // 0x00179a70
extern "C" u32 __h18_call_00179a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a84"); // 0x00179a84
extern "C" u32 __h18_call_00179a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179a9c"); // 0x00179a9c
extern "C" u32 __h18_call_001790b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001790b0"); // 0x001790b0
extern "C" u32 __h18_call_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170"); // 0x002bb170
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_0016ccec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ccec"); // 0x0016ccec
extern "C" u32 __h18_call_0016cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd04"); // 0x0016cd04
extern "C" u32 __h18_call_0016cd18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd18"); // 0x0016cd18
extern "C" u32 __h18_call_0016cd2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd2c"); // 0x0016cd2c
extern "C" u32 __h18_call_0016cd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd40"); // 0x0016cd40
extern "C" u32 __h18_call_0016cd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd54"); // 0x0016cd54
extern "C" u32 __h18_call_0016cd68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd68"); // 0x0016cd68
extern "C" u32 __h18_call_0016d15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d15c"); // 0x0016d15c
extern "C" u32 __h18_call_0016d174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d174"); // 0x0016d174
extern "C" u32 __h18_call_0016d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d188"); // 0x0016d188
extern "C" u32 __h18_call_0016d19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d19c"); // 0x0016d19c
extern "C" u32 __h18_call_0016d1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d1b0"); // 0x0016d1b0
extern "C" u32 __h18_call_0016d1c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d1c4"); // 0x0016d1c4
extern "C" u32 __h18_call_0016d1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d1d8"); // 0x0016d1d8
extern "C" u32 __h18_call_0016d1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d1f0"); // 0x0016d1f0
extern "C" u32 __h18_call_0016c764(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c764"); // 0x0016c764
extern "C" u32 __h18_call_0016d3b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d3b4"); // 0x0016d3b4
extern "C" u32 __h18_call_0016d3cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d3cc"); // 0x0016d3cc
extern "C" u32 __h18_call_0016d3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d3e0"); // 0x0016d3e0
extern "C" u32 __h18_call_0016d3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d3f4"); // 0x0016d3f4
extern "C" u32 __h18_call_0016d408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d408"); // 0x0016d408
extern "C" u32 __h18_call_0016d41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d41c"); // 0x0016d41c
extern "C" u32 __h18_call_0016d430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d430"); // 0x0016d430
extern "C" u32 __h18_call_0016c9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c9ac"); // 0x0016c9ac
extern "C" u32 __h18_call_001732ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001732ec"); // 0x001732ec
extern "C" u32 __h18_call_00173304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173304"); // 0x00173304
extern "C" u32 __h18_call_00173318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173318"); // 0x00173318
extern "C" u32 __h18_call_0017332c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017332c"); // 0x0017332c
extern "C" u32 __h18_call_00173340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173340"); // 0x00173340
extern "C" u32 __h18_call_00173354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173354"); // 0x00173354
extern "C" u32 __h18_call_00173368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173368"); // 0x00173368
extern "C" u32 __h18_call_0017375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017375c"); // 0x0017375c
extern "C" u32 __h18_call_00173774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173774"); // 0x00173774
extern "C" u32 __h18_call_00173788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173788"); // 0x00173788
extern "C" u32 __h18_call_0017379c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017379c"); // 0x0017379c
extern "C" u32 __h18_call_001737b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001737b0"); // 0x001737b0
extern "C" u32 __h18_call_001737c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001737c4"); // 0x001737c4
extern "C" u32 __h18_call_001737d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001737d8"); // 0x001737d8
extern "C" u32 __h18_call_001737f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001737f0"); // 0x001737f0
extern "C" u32 __h18_call_00172d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172d64"); // 0x00172d64
extern "C" u32 __h18_call_001739b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001739b4"); // 0x001739b4
extern "C" u32 __h18_call_001739cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001739cc"); // 0x001739cc
extern "C" u32 __h18_call_001739e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001739e0"); // 0x001739e0
extern "C" u32 __h18_call_001739f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001739f4"); // 0x001739f4
extern "C" u32 __h18_call_00173a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a08"); // 0x00173a08
extern "C" u32 __h18_call_00173a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a1c"); // 0x00173a1c
extern "C" u32 __h18_call_00173a30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a30"); // 0x00173a30
extern "C" u32 __h18_call_00172fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172fac"); // 0x00172fac
extern "C" u32 __h18_call_001798ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001798ec"); // 0x001798ec
extern "C" u32 __h18_call_00179904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179904"); // 0x00179904
extern "C" u32 __h18_call_00179918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179918"); // 0x00179918
extern "C" u32 __h18_call_0017992c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017992c"); // 0x0017992c
extern "C" u32 __h18_call_00179940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179940"); // 0x00179940
extern "C" u32 __h18_call_00179954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179954"); // 0x00179954
extern "C" u32 __h18_call_00179968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179968"); // 0x00179968
extern "C" u32 __h18_call_00179d5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179d5c"); // 0x00179d5c
extern "C" u32 __h18_call_00179d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179d74"); // 0x00179d74
extern "C" u32 __h18_call_00179d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179d88"); // 0x00179d88
extern "C" u32 __h18_call_00179d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179d9c"); // 0x00179d9c
extern "C" u32 __h18_call_00179db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179db0"); // 0x00179db0
extern "C" u32 __h18_call_00179dc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179dc4"); // 0x00179dc4
extern "C" u32 __h18_call_00179dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179dd8"); // 0x00179dd8
extern "C" u32 __h18_call_00179df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179df0"); // 0x00179df0
extern "C" u32 __h18_call_00179364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179364"); // 0x00179364
extern "C" u32 __h18_call_00179fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179fb4"); // 0x00179fb4
extern "C" u32 __h18_call_00179fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179fcc"); // 0x00179fcc
extern "C" u32 __h18_call_00179fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179fe0"); // 0x00179fe0
extern "C" u32 __h18_call_00179ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179ff4"); // 0x00179ff4
extern "C" u32 __h18_call_0017a008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a008"); // 0x0017a008
extern "C" u32 __h18_call_0017a01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a01c"); // 0x0017a01c
extern "C" u32 __h18_call_0017a030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a030"); // 0x0017a030
extern "C" u32 __h18_call_001795ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001795ac"); // 0x001795ac


extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774


extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_003bbd24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003bbd24"); // 0x003bbd24
extern "C" u32 __h18_call_003f621c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f621c"); // 0x003f621c


extern "C" u32 __h18_call_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240e04"); // 0x00240e04
extern "C" u32 __h18_call_00251100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00251100"); // 0x00251100
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14


extern "C" u32 __h18_call_0015459c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015459c"); // 0x0015459c
extern "C" u32 __h18_call_002a4bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4bac"); // 0x002a4bac


extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_0035ff6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ff6c"); // 0x0035ff6c


extern "C" u32 __h18_call_00153468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153468"); // 0x00153468
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a80b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a80b4"); // 0x002a80b4
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5b38"); // 0x002b5b38
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb1bc"); // 0x002bb1bc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_0037c4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037c4e8"); // 0x0037c4e8
extern "C" u32 __h18_call_0037c808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037c808"); // 0x0037c808


extern "C" u32 __h18_call_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d188"); // 0x0023d188
extern "C" u32 __h18_call_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8"); // 0x002ac5d8
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_0013991c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013991c"); // 0x0013991c
extern "C" u32 __h18_call_00139984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139984"); // 0x00139984
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48


extern "C" u32 __h18_call_0010a4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010a4c4"); // 0x0010a4c4
extern "C" u32 __h18_call_0010ae9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ComWin_CheckFlag"); // 0x0010ae9c
extern "C" u32 __h18_call_0010ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010ec6c"); // 0x0010ec6c
extern "C" u32 __h18_call_0011305c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011305c"); // 0x0011305c
extern "C" u32 __h18_call_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858"); // 0x00123858
extern "C" u32 __h18_call_0015a38c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a38c"); // 0x0015a38c
extern "C" u32 __h18_call_0022cac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022cac4"); // 0x0022cac4
extern "C" u32 __h18_call_0027edf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027edf8"); // 0x0027edf8
extern "C" u32 __h18_call_002aa418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa418"); // 0x002aa418
extern "C" u32 __h18_call_002adb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002adb34"); // 0x002adb34
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdd1c"); // 0x002bdd1c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf140"); // 0x002bf140
extern "C" u32 __h18_call_002bf2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf2b0"); // 0x002bf2b0
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_002c25f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f4"); // 0x002c25f4
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002dc3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dc3fc"); // 0x002dc3fc
extern "C" u32 __h18_call_002e4328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e4328"); // 0x002e4328
extern "C" u32 __h18_call_0036e9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0036e9d8"); // 0x0036e9d8



extern "C" u32 __h18_call_00129510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129510"); // 0x00129510
extern "C" u32 __h18_call_001382cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001382cc"); // 0x001382cc
extern "C" u32 __h18_call_00153a14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153a14"); // 0x00153a14
extern "C" u32 __h18_call_0019db00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019db00"); // 0x0019db00
extern "C" u32 __h18_call_0019dc34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dc34"); // 0x0019dc34
extern "C" u32 __h18_call_0019f99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019f99c"); // 0x0019f99c
extern "C" u32 __h18_call_001a8bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8bf0"); // 0x001a8bf0
extern "C" u32 __h18_call_001b4200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001b4200"); // 0x001b4200
extern "C" u32 __h18_call_001b4a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b4a54"); // 0x001b4a54
extern "C" u32 __h18_call_001d3410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d3410"); // 0x001d3410
extern "C" u32 __h18_call_001d35d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d35d0"); // 0x001d35d0
extern "C" u32 __h18_call_001e38f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e38f8"); // 0x001e38f8
extern "C" u32 __h18_call_00208b58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208b58"); // 0x00208b58
extern "C" u32 __h18_call_0020d7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d7b8"); // 0x0020d7b8
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14"); // 0x0023de14
extern "C" u32 __h18_call_00248c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248c58"); // 0x00248c58
extern "C" u32 __h18_call_0024df00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024df00"); // 0x0024df00
extern "C" u32 __h18_call_0024df10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024df10"); // 0x0024df10
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_0025b98c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025b98c"); // 0x0025b98c
extern "C" u32 __h18_call_00262c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262c64"); // 0x00262c64
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_00263eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263eac"); // 0x00263eac
extern "C" u32 __h18_call_0027079c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027079c"); // 0x0027079c
extern "C" u32 __h18_call_0027154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_OpcodeEvaluator"); // 0x0027154c
extern "C" u32 __h18_call_00274200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274200"); // 0x00274200
extern "C" u32 __h18_call_00274230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274230"); // 0x00274230
extern "C" u32 __h18_call_00274a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274a08"); // 0x00274a08
extern "C" u32 __h18_call_0027521c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027521c"); // 0x0027521c
extern "C" u32 __h18_call_0027549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027549c"); // 0x0027549c
extern "C" u32 __h18_call_002755d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002755d4"); // 0x002755d4
extern "C" u32 __h18_call_00275818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275818"); // 0x00275818
extern "C" u32 __h18_call_00276cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276cac"); // 0x00276cac
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00297e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297e30"); // 0x00297e30
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002b1590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1590"); // 0x002b1590
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b80d4"); // 0x002b80d4
extern "C" u32 __h18_call_002b8524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8524"); // 0x002b8524
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5094"); // 0x002c5094
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c8804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c8804"); // 0x002c8804
extern "C" u32 __h18_call_002cd824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cd824"); // 0x002cd824
extern "C" u32 __h18_call_002d1c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d1c1c"); // 0x002d1c1c
extern "C" u32 __h18_call_002d52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d52c8"); // 0x002d52c8
extern "C" u32 __h18_call_002df714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df714"); // 0x002df714
extern "C" u32 __h18_call_002f3be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f3be0"); // 0x002f3be0
extern "C" u32 __h18_call_00307978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_MessageWindowHook"); // 0x00307978
extern "C" u32 __h18_call_00310b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00310b24"); // 0x00310b24
extern "C" u32 __h18_call_0032ff4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032ff4c"); // 0x0032ff4c
extern "C" u32 __h18_call_0033e9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033e9f8"); // 0x0033e9f8
extern "C" u32 __h18_call_0033f4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033f4ec"); // 0x0033f4ec
extern "C" u32 __h18_call_003531e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003531e8"); // 0x003531e8
extern "C" u32 __h18_call_0038a164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a164"); // 0x0038a164
extern "C" u32 __h18_call_0038a344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a344"); // 0x0038a344
extern "C" u32 __h18_call_0039549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039549c"); // 0x0039549c
extern "C" u32 __h18_call_00395800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395800"); // 0x00395800
extern "C" u32 __h18_call_00395a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395a28"); // 0x00395a28
extern "C" u32 __h18_call_00396060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396060"); // 0x00396060


// Batch 42 A: 100 fresh disjoint TODO functions, encoded byte-for-byte.

// DECOMP_FUNC(0x002ac550, 136)
extern "C" u32 __h18_lift_002ac550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac550");
extern "C" u32 __h18_lift_002ac550(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r2;
    r5 = 0x2u;
    if (Z) { goto L_002ac57c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ac590; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { r5 = 0x1u; }
    goto L_002ac598;
L_002ac57c:;
    /* nop/hint */
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002ac598;
L_002ac590:;
    r5 = 0x3u;
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
L_002ac598:;
    r3 = _cfg_rd32((r4 + 0x12cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac5b4; }
    r2 = _cfg_rd32((r4 + 0x130u));
    r1 = r5;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_002ac5b4:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x134u), r0);
    _cfg_wr8((r4 + 0xc5u), r0);
    _cfg_wr8((r4 + 0xc6u), r0);
    _cfg_wr8((r4 + 0xc7u), r0);
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002ac5d8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002f465c, 136)
extern "C" u32 __h18_lift_002f465c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f465c");
extern "C" u32 __h18_lift_002f465c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x448c58u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x24u);
    lr = (sp) + (0x14u);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 4u));
    r12 = _cfg_rd16s((r0 + 0x26u));
    r3 = _cfg_rd16s((r0 + 0x24u));
    r2 = _cfg_rd8((r0 + 0x23u));
    r1 = _cfg_rd8((r0 + 0x22u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    lr = (sp) + (0x4u);
    r12 = _cfg_rd8((r0 + 0x21u));
    r3 = _cfg_rd8((r0 + 0x20u));
    r2 = _cfg_rd8((r0 + 0x19u));
    r1 = _cfg_rd8((r0 + 0x18u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = _cfg_rd8((r0 + 0x17u));
    _cfg_wr32(sp, r1);
    r12 = _cfg_rd16s((r0 + 0x1au));
    r3 = _cfg_rd8((r0 + 0x16u));
    r2 = _cfg_rd8((r0 + 0x15u));
    s[0] = r12;
    r1 = _cfg_rd8((r0 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x1cu));
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_001e38f8(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    lr = _cfg_rd32(sp + 0u);
    sp += 4u;
    return __h18_call_0025b98c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003095c8, 136)
extern "C" u32 __h18_lift_003095c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003095c8");
extern "C" u32 __h18_lift_003095c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44ea00u;
    r1 = 0x11ecu;
    r2 = 0x4729e0u;
    r3 = 0xf0107u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r2);
    r0 = (r0) + (0x60u);
    r1 = _cfg_rd32((r1 + r0));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x1f4u));
    r1 = (r0) & ~(0xf00u);
    r0 = 0x4729e4u;
    r1 = (r1) | (r4);
    r12 = _cfg_rd32(r0);
    _cfg_wr32((r2 + (r12 << 2u)), r1);
    r1 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002b7354(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return __h18_call_00248c58(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0034bd18, 136)
extern "C" u32 __h18_lift_0034bd18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034bd18");
extern "C" u32 __h18_lift_0034bd18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = 0x420598u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_0034bd40; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r5);
L_0034bd40:;
    r1 = 0x4203e0u;
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r4, r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034bd5c; }
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_0034bd5c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034bd70; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_0034bd70:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034bd8c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_0034bd8c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037a26c, 136)
extern "C" u32 __h18_lift_0037a26c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0037a26c");
extern "C" u32 __h18_lift_0037a26c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r4 = r0;
    r5 = r3;
    r9 = r1;
    r10 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = (sp) + (0x28u);
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x30u);
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x2bc8u;
    _cfg_wr16((r0 + r4), r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0xau;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r2 = 0x28u;
    r3 = (r4) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = r0;
    _cfg_wr8((r0 + 0x4u), r2);
    r0 = (r0) + (0x10u);
    r2 = (r1) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = r6;
    _cfg_wr16((r1 + 0x1cu), r5);
    _cfg_wr8((r1 + 0x1eu), r7);
    _cfg_wr8((r1 + 0x1fu), r8);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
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
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010ba7c, 140)
extern "C" u32 __h18_lift_0010ba7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ba7c");
extern "C" u32 __h18_lift_0010ba7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0010baec; }
    r6 = 0x4e3cf4u;
    r5 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0010baec; }
L_0010baa0:;
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32((r0 + (r5 << 3u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010badc; }
L_0010bab0:;
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0010bad0; }
    r1 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010baf0; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0010bad0:;
    r4 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010bab0; }
L_0010badc:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010baa0; }
L_0010baec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0010baf0:;
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = __h18_call_002c5094(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0010bad0;
    return r0;
}

// DECOMP_FUNC(0x001484dc, 140)
extern "C" u32 __h18_lift_001484dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001484dc");
extern "C" u32 __h18_lift_001484dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r1;
    r0 = r0;
    r1 = _cfg_rd32((r4 + 0x28u));
    r9 = 0x0u;
    r0 = (r1) + (0x3u);
    r6 = (r0) & ~(0x3u);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r5 = (r6) + (0x10u);
    r7 = r1;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C) { goto L_00148560; }
    r2 = (r5) - (r1);
    r0 = r4;
    r0 = __h18_call_00153a14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r5);
    if (Z) { goto L_00148560; }
    _cfg_wr32((r6 + 0x8u), r9);
    _cfg_wr32((r6 + 0x4u), r7);
    _cfg_wr32(r6, r8);
    _cfg_wr32((r6 + 0xcu), r9);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r5 = 0x1u;
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r6 + 0xcu), r0);
    _cfg_wr32((r4 + 0x30u), r6);
L_00148550:;
    r0 = r4;
    r0 = r0;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00148560:;
    r5 = 0x0u;
    goto L_00148550;
    return r0;
}

// DECOMP_FUNC(0x00155b30, 140)
extern "C" u32 __h18_lift_00155b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155b30");
extern "C" u32 __h18_lift_00155b30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    r0 = r5;
    r0 = __h18_call_0014e634(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x14u));
    r6 = 0x0u;
    if (Z) { goto L_00155b7c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r6); }
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155ba8; }
    r2 = 0x0u;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_00155ba8;
L_00155b7c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r5 + 0xcu)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r3 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155ba4; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00155ba4:;
    _cfg_wr32((r5 + 0xcu), r6);
L_00155ba8:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002b0408(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0015632c, 140)
extern "C" u32 __h18_lift_0015632c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015632c");
extern "C" u32 __h18_lift_0015632c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x3e80u, N, Z, C, V);
    if (C && !Z) { r1 = 0x3e80u; }
    s[0] = r1;
    s[1] = 0x3c03126fu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[2] = 0x40000000u;
    s[1] = 0x3f800000u;
    s[3] = 0x47000000u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[2] = s[1];
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r1 = (0x0u) - (r1);
    r0 = s[0];
    _cfg_wr16((r4 + 0x8u), r0);
    _cfg_wr16((r4 + 0xau), r1);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = (r4) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015a38c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001dc8c8, 140)
extern "C" u32 __h18_lift_001dc8c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001dc8c8");
extern "C" u32 __h18_lift_001dc8c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x528u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dc8f0; }
    r0 = _cfg_rd32((r4 + 0x528u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001dc8f0:;
    r0 = _cfg_rd32((r4 + 0x52cu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dc910; }
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001dc910:;
    /* nop */
    r0 = __h18_call_00262c64(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002cd824(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x530u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00310b24(r0, r1, r2, r3); }
    r0 = r4;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = 0x433260u;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0032ff4c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00276170, 140)
extern "C" u32 __h18_lift_00276170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276170");
extern "C" u32 __h18_lift_00276170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { goto L_00276198; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_002761b8; }
L_0027618c:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd0u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00276198:;
    /* nop */
    r0 = __h18_call_002d1c1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0027618c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xdeu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002761b8:;
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_002761e0; }
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002761ec; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x3fu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002761e0:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd1u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002761ec:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd9u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0027f19c, 140)
extern "C" u32 __h18_lift_0027f19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f19c");
extern "C" u32 __h18_lift_0027f19c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r5 = 0x448c20u;
    r3 = _cfg_rd32(r5);
L_0027f1ac:;
    r4 = (r3) + ((r2 << 5u));
    r12 = _cfg_rd8((r4 + 0xcu));
    r4 = (r4 + 0xcu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027f1cc; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0027f1ac; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0027f1cc:;
    r6 = 0x1u;
    _cfg_wr8(r4, r6);
    r2 = 0x0u;
    _cfg_wr16((r4 + 0x10u), r1);
    r3 = (r4) + (0x14u);
    _cfg_wr16((r4 + 0x12u), r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r4 + 0x4u), r0);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r2); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r2); }
    if (Z) { goto L_0027f210; }
L_0027f1fc:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0027f210:;
    /* nop */
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_0027f1fc;
    return r0;
}

// DECOMP_FUNC(0x0027fe84, 140)
extern "C" u32 __h18_lift_0027fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fe84");
extern "C" u32 __h18_lift_0027fe84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4474f0u;
    r2 = 0x0u;
    s[0] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x4u));
    r3 = (r1) + (0x1cu);
    _cfg_wr8((r1 + 0x21cu), r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r1 + 0x8u), r2);
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r3 = (r1) + (0x28u);
    _cfg_wr32((r1 + 0x290u), s[0]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    if (Z) { goto L_0027fef8; }
    _cfg_wr32((r1 + 0x20cu), s[0]);
    _cfg_wr32((r1 + 0x210u), s[0]);
    _cfg_wr8((r1 + 0xb0u), r2);
    r3 = 0xau;
    _cfg_wr8((r1 + 0xb1u), r2);
    _cfg_wr16((r1 + 0xb2u), r3);
    _cfg_wr16((r1 + 0xb4u), r2);
    s[1] = 0x3f800000u;
    _cfg_wr32((r1 + 0xb8u), s[0]);
    r3 = (r1) + (0xbcu);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { s[0] = 0x43340000u; }
    if (Z) { _cfg_wr32((r1 + 0x290u), s[0]); }
L_0027fef8:;
    /* nop */
    return __h18_call_00307978(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0028d1d4, 140)
extern "C" u32 __h18_lift_0028d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d1d4");
extern "C" u32 __h18_lift_0028d1d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3000u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    _cfg_wr32((r4 + 0x5cu), r1);
    if (Z) { goto L_0028d1f8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d208; }
    goto L_0028d24c;
L_0028d1f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = 0x29u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_0028d208:;
    /* nop */
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028d24c; }
    r2 = 0x1u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x5cu));
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00297e30(r0, r1, r2, r3);
L_0028d24c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = 0x9u;
    return __h18_call_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002aa38c, 140)
extern "C" u32 __h18_lift_002aa38c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa38c");
extern "C" u32 __h18_lift_002aa38c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, r9);
    r0 = r2;
    r12 = r3;
    { u32 _a = (sp + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r5 = _cfg_rd16((r1 + 0xcu));
    r9 = _cfg_rd16((r1 + 0x8u));
    r6 = _cfg_rd16((r1 + 0xeu));
    s[8] = s[4];
    s[4] = r9;
    s[9] = r5;
    s[6] = r6;
    r4 = _cfg_rd16((r1 + 0xau));
    r8 = _cfg_rd8((r1 + 0x7u));
    r7 = _cfg_rd8((r1 + 0x5u));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[14] = _cfg_u32(static_cast<float>(s[9]));
    s[13] = _cfg_u32(static_cast<float>(s[6]));
    s[5] = r4;
    s[7] = r7;
    r1 = _cfg_rd8s((r1 + 0x4u));
    s[6] = r1;
    s[9] = _cfg_u32(static_cast<float>(s[5]));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    s[5] = r8;
    s[10] = _cfg_u32(_cfg_f32(s[14]) / _cfg_f32(s[4]));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    s[11] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    r1 = r12;
    s[12] = _cfg_u32(static_cast<float>(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[4]));
    s[4] = s[10];
    s[5] = _cfg_u32(_cfg_f32(s[13]) / _cfg_f32(s[9]));
    s[7] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[9]));
    r0 = r0;
    return __h18_call_002aa418(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b7f08, 140)
extern "C" __attribute__((naked)) void camp_func_002b7f08() {
    asm volatile(
        ".arm\n"
        ".hword 0xbdf0, 0xb5ff, 0x0007, 0x000e\n"
        ".hword 0x0014, 0xb081, 0xd03b, 0x2e00\n"
        ".hword 0xd039, 0x2e0a, 0xd902, 0x9b04\n"
        ".hword 0xf7ff, 0xfef4, 0x1e76, 0x003d\n"
        ".hword 0x4366, 0x1970, 0x9000, 0xe02b\n"
        ".hword 0x002e, 0x192d, 0xe000, 0x1b36\n"
        ".hword 0x42be, 0xd305, 0x9a04, 0x0029\n"
        ".hword 0x0030, 0x4790, 0x2800, 0xdcf6\n"
        ".hword 0x0020, 0x4328, 0x1931, 0x0780\n"
        ".hword 0xd00b, 0x2000, 0xe016, 0x182a\n"
        ".hword 0x6813, 0xe001, 0x6816, 0x5116\n"
        ".hword 0x1b12, 0x428a, 0xd2fa, 0x1d00\n"
        ".hword 0x5113, 0x42a0, 0xd20c, 0xe7f2\n"
        ".hword 0x182a, 0x7813, 0xe001, 0x7816\n"
        ".hword 0x5516, 0x1b12, 0x428a, 0xd2fa\n"
        ".hword 0x1c40, 0x5513, 0x42a0, 0xd3f3\n"
        ".hword 0x9800, 0x4285, 0xd3d0, 0xb005\n"
        ".hword 0xbdf0, 0xffff\n"
    );
}

// DECOMP_FUNC(0x0033f460, 140)
extern "C" u32 __h18_lift_0033f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f460");
extern "C" u32 __h18_lift_0033f460(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033f4a0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr8((r4 + 0x3cu), r0);
    _cfg_wr8((r4 + 0x3du), r0);
L_0033f4a0:;
    r0 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    if (Z) { goto L_0033f4d0; }
    r0 = __h18_call_0038a164(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (0x0u) - (r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0033f4ec(r0, r1, r2, r3);
L_0033f4d0:;
    /* nop */
    r0 = __h18_call_0038a344(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0033e9f8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00350530, 140)
extern "C" u32 __h18_lift_00350530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350530");
extern "C" u32 __h18_lift_00350530(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2e8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00350574; }
L_00350548:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350564; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00350564:;
    r0 = _cfg_rd32((r4 + 0x2e8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00350548; }
L_00350574:;
    r0 = _cfg_rd32((r4 + 0x484u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003505b0; }
L_00350584:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x488u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003505a0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003505a0:;
    r0 = _cfg_rd32((r4 + 0x484u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00350584; }
L_003505b0:;
    r0 = (r4) + (0x158u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003f621c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037aef4, 140)
extern "C" u32 __h18_lift_0037aef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037aef4");
extern "C" u32 __h18_lift_0037aef4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x98u));
    r2 = _cfg_rd32((r0 + 0x50u));
    r5 = _cfg_rd32((r0 + 0x258u));
    r1 = (r1) + (r2);
    { s32 _sv = static_cast<s32>(r1); r6 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    r1 = (r0) + (0xd4u);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0xcu));
    r2 = (r5) + (0xcu);
    r0 = r4;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0037af70; }
L_0037af30:;
    r4 = _cfg_rd8((r1 - 0x3cu));
    r2 = _cfg_rd32((r1 - 0x84u));
    r12 = 0x7fu;
    r3 = 0x0u;
    r2 = (r2) + (r4);
    (void)_cfg_sub_f(r2, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r2 = r12; }
    if (!Z && (N == V)) { goto L_0037af58; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = r3; }
L_0037af58:;
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037af70; }
    r1 = _cfg_rd32(r1);
    r2 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0037af30; }
L_0037af70:;
    r2 = (r0) + (0xd4u);
    r0 = (r5) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003807ec, 140)
extern "C" u32 __h18_lift_003807ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003807ec");
extern "C" u32 __h18_lift_003807ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x98u));
    r2 = _cfg_rd32((r0 + 0x50u));
    r5 = _cfg_rd32((r0 + 0x194u));
    r1 = (r1) + (r2);
    { s32 _sv = static_cast<s32>(r1); r6 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    r1 = (r0) + (0xd4u);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0xcu));
    r2 = (r5) + (0xcu);
    r0 = r4;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00380868; }
L_00380828:;
    r4 = _cfg_rd8((r1 - 0x3cu));
    r2 = _cfg_rd32((r1 - 0x84u));
    r12 = 0x7fu;
    r3 = 0x0u;
    r2 = (r2) + (r4);
    (void)_cfg_sub_f(r2, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r2 = r12; }
    if (!Z && (N == V)) { goto L_00380850; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = r3; }
L_00380850:;
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00380868; }
    r1 = _cfg_rd32(r1);
    r2 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00380828; }
L_00380868:;
    r2 = (r0) + (0xd4u);
    r0 = (r5) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00396090, 140)
extern "C" u32 __h18_lift_00396090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396090");
extern "C" u32 __h18_lift_00396090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_003960b8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003960dc; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x68u)); }
    if (!Z) { goto L_003960d0; }
    goto L_003960fc;
L_003960b8:;
    r0 = 0x24u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { r0 = __h18_call_00395a28(r0, r1, r2, r3); }
L_003960cc:;
    _cfg_wr32((r4 + 0x68u), r0);
L_003960d0:;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0039549c(r0, r1, r2, r3);
L_003960dc:;
    r0 = 0x1cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { r0 = __h18_call_00396060(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_003960cc;
L_003960fc:;
    r0 = 0x10u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { r0 = __h18_call_00395800(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_003960cc;
    return r0;
}

// DECOMP_FUNC(0x0016ceb4, 144)
extern "C" u32 __h18_lift_0016ceb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ceb4");
extern "C" u32 __h18_lift_0016ceb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x16cec0u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16cec8u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16cee0u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016ce08(r0, r1, r2, r3); case 1u: return __h18_call_0016ce20(r0, r1, r2, r3); case 2u: return __h18_call_0016ce34(r0, r1, r2, r3); case 3u: return __h18_call_0016ce48(r0, r1, r2, r3); case 4u: return __h18_call_0016ce5c(r0, r1, r2, r3); case 5u: return __h18_call_0016ce70(r0, r1, r2, r3); case 8u: return __h18_call_0016ce84(r0, r1, r2, r3); case 9u: return __h18_call_0016ce9c(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r2) & (0x5000000u); }
    if (Z) { { u32 _b = r3; _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x202u); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_0016c4b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016cfd8, 144)
extern "C" __attribute__((naked)) void func_0016cfd8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x051a, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0000, 0x0309, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd11, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d0e4, 144)
extern "C" __attribute__((naked)) void func_0016d0e4() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x04d7, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0303, 0x0405\n"
        ".hword 0x0202, 0x0909, 0x0808, 0x0000\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0303, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd7b, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d33c, 144)
extern "C" __attribute__((naked)) void func_0016d33c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0441, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0509, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d57c, 144)
extern "C" __attribute__((naked)) void func_0016d57c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x03b1, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0303, 0x0809, 0x0405, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0404, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce7, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d6a0, 144)
extern "C" __attribute__((naked)) void func_0016d6a0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0368, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0505, 0x0303, 0x0409, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0304, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfc9e, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d7ac, 144)
extern "C" __attribute__((naked)) void func_0016d7ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0325, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0508, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0016d8b8, 144)
extern "C" __attribute__((naked)) void func_0016d8b8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x02e2, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0404, 0x0303, 0x0508, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0403, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfca2, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x001734b4, 144)
extern "C" u32 __h18_lift_001734b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001734b4");
extern "C" u32 __h18_lift_001734b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x1734c0u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x1734c8u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x1734e0u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00173408(r0, r1, r2, r3); case 1u: return __h18_call_00173420(r0, r1, r2, r3); case 2u: return __h18_call_00173434(r0, r1, r2, r3); case 3u: return __h18_call_00173448(r0, r1, r2, r3); case 4u: return __h18_call_0017345c(r0, r1, r2, r3); case 5u: return __h18_call_00173470(r0, r1, r2, r3); case 8u: return __h18_call_00173484(r0, r1, r2, r3); case 9u: return __h18_call_0017349c(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r2) & (0x5000000u); }
    if (Z) { { u32 _b = r3; _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x202u); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_00172ab0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001735d8, 144)
extern "C" __attribute__((naked)) void func_001735d8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x051a, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0000, 0x0309, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd11, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x001736e4, 144)
extern "C" __attribute__((naked)) void func_001736e4() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x04d7, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0303, 0x0405\n"
        ".hword 0x0202, 0x0909, 0x0808, 0x0000\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0303, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd7b, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0017393c, 144)
extern "C" __attribute__((naked)) void func_0017393c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0441, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0509, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00173b7c, 144)
extern "C" __attribute__((naked)) void func_00173b7c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x03b1, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0303, 0x0809, 0x0405, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0404, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce7, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00173ca0, 144)
extern "C" __attribute__((naked)) void func_00173ca0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0368, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0505, 0x0303, 0x0409, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0304, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfc9e, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00173dac, 144)
extern "C" __attribute__((naked)) void func_00173dac() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0325, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0508, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00173eb8, 144)
extern "C" __attribute__((naked)) void func_00173eb8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x02e2, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0404, 0x0303, 0x0508, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0403, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfca2, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00179ab4, 144)
extern "C" u32 __h18_lift_00179ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179ab4");
extern "C" u32 __h18_lift_00179ab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x179ac0u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x179ac8u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x179ae0u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00179a08(r0, r1, r2, r3); case 1u: return __h18_call_00179a20(r0, r1, r2, r3); case 2u: return __h18_call_00179a34(r0, r1, r2, r3); case 3u: return __h18_call_00179a48(r0, r1, r2, r3); case 4u: return __h18_call_00179a5c(r0, r1, r2, r3); case 5u: return __h18_call_00179a70(r0, r1, r2, r3); case 8u: return __h18_call_00179a84(r0, r1, r2, r3); case 9u: return __h18_call_00179a9c(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r2) & (0x5000000u); }
    if (Z) { { u32 _b = r3; _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x202u); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    if (Z) { r0 = (r0) & ((r3 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_001790b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00179bd8, 144)
extern "C" __attribute__((naked)) void func_00179bd8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x051a, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0000, 0x0309, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd11, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00179ce4, 144)
extern "C" __attribute__((naked)) void func_00179ce4() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x04d7, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0303, 0x0405\n"
        ".hword 0x0202, 0x0909, 0x0808, 0x0000\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0303, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfd7b, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00179f3c, 144)
extern "C" __attribute__((naked)) void func_00179f3c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0441, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0509, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0017a17c, 144)
extern "C" __attribute__((naked)) void func_0017a17c() {
    asm volatile(
        ".arm\n"
        ".hword 0x6da3, 0xe1a0, 0x5f43, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x03b1, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0303, 0x0809, 0x0405, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0404, 0x0000, 0x0404, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce7, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0017a2a0, 144)
extern "C" __attribute__((naked)) void func_0017a2a0() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50fc, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60cc, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0368, 0xbb00, 0x6f43, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0505, 0x0303, 0x0409, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x00b0, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0304, 0x0000, 0x0400, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6002, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfc9e, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0017a3ac, 144)
extern "C" __attribute__((naked)) void func_0017a3ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x0325, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0508, 0x0202\n"
        ".hword 0x0000, 0x0304, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6008, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfce5, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0017a4b8, 144)
extern "C" __attribute__((naked)) void func_0017a4b8() {
    asm volatile(
        ".arm\n"
        ".hword 0x6e23, 0xe1a0, 0x50e4, 0xe24f\n"
        ".hword 0x5006, 0xe7d5, 0x60b4, 0xe24f\n"
        ".hword 0x6005, 0xe7d6, 0x3613, 0xe1a0\n"
        ".hword 0x2006, 0xe052, 0x800e, 0xe1a0\n"
        ".hword 0x02e2, 0xbb00, 0x60f4, 0xe24f\n"
        ".hword 0x5105, 0xe796, 0xe008, 0xe1a0\n"
        ".hword 0xf006, 0xe085, 0x0000, 0x0000\n"
        ".hword 0x0404, 0x0303, 0x0508, 0x0202\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0202, 0x0303\n"
        ".hword 0x0403, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6004, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xfca2, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0023c318, 144)
extern "C" u32 __h18_lift_0023c318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c318");
extern "C" u32 __h18_lift_0023c318(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r1;
    r5 = r2;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x435ea0u; }
    if (Z) { r3 = 0x0u; }
    if (!Z) { goto L_0023c388; }
L_0023c344:;
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r2) + ((r1 << 2u));
    r12 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_0023c394; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0023c388; }
    r0 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr32((sp + 0x8u), r3);
    r0 = _cfg_rd16((r1 + 0x8u));
    r3 = 0x0u;
    r1 = r6;
    r0 = (r0) + (r5);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_0023c388:;
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0023c394:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (N != V) { goto L_0023c344; }
    goto L_0023c388;
    return r0;
}

// DECOMP_FUNC(0x002767b0, 144)
extern "C" u32 __h18_lift_002767b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002767b0");
extern "C" u32 __h18_lift_002767b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_001b4200(r0, r1, r2, r3);
    r0 = __h18_call_002d52c8(r0, r1, r2, r3);
    r0 = __h18_call_002f3be0(r0, r1, r2, r3);
    r0 = __h18_call_00208b58(r0, r1, r2, r3);
    r0 = __h18_call_00307978(r0, r1, r2, r3);
    r0 = __h18_call_0027154c(r0, r1, r2, r3);
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xb8u), r0);
    r0 = __h18_call_001a8bf0(r0, r1, r2, r3);
    r0 = __h18_call_0019dc34(r0, r1, r2, r3);
    r0 = __h18_call_0019db00(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[3] = _cfg_rd32((r0 + 0x50u));
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_001d3410(r0, r1, r2, r3);
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r0 = __h18_call_0027549c(r0, r1, r2, r3);
    r0 = __h18_call_0027521c(r0, r1, r2, r3);
    r0 = __h18_call_00276cac(r0, r1, r2, r3);
    r0 = __h18_call_00274230(r0, r1, r2, r3);
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    r0 = __h18_call_00275818(r0, r1, r2, r3);
    r0 = __h18_call_001b4a54(r0, r1, r2, r3);
    r0 = __h18_call_0020d7b8(r0, r1, r2, r3);
    r0 = __h18_call_00274200(r0, r1, r2, r3);
    r0 = __h18_call_002c8804(r0, r1, r2, r3);
    r0 = __h18_call_002df714(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_001d35d0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037a4b8, 144)
extern "C" u32 __h18_lift_0037a4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a4b8");
extern "C" u32 __h18_lift_0037a4b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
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
    r7 = r1;
    r9 = r0;
    r10 = (r0) + (0x2cu);
    r0 = r10;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r8 = 0x0u;
    r11 = 0x4u;
L_0037a4dc:;
    r0 = (r8) & (0xffu);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r9) + ((r0 << 2u));
    r4 = _cfg_rd32((r5 + 0x4u));
L_0037a4ec:;
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    r1 = r4;
    if (Z) { goto L_0037a530; }
    r0 = _cfg_rd32((r1 + 0x14u));
    r6 = r4;
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0037a4ec; }
    r0 = r5;
    r0 = __h18_call_002bb170(r0, r1, r2, r3);
    r0 = (r6) + (0x8u);
    _cfg_wr8((r6 + 0x10u), r11);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0037a4ec;
L_0037a530:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (!C) { goto L_0037a4dc; }
    r0 = r10;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003a6ff4, 144)
extern "C" u32 __h18_lift_003a6ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a6ff4");
extern "C" u32 __h18_lift_003a6ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = 0x1fu;
    _cfg_wr32((r4 + 0x594u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0xa698u;
    r0 = (r4) + ((r0 << 3u));
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a7038; }
    r2 = 0xa69cu;
    r2 = _cfg_rd32((r2 + r0));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003a7060; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7060; }
L_003a7038:;
    r0 = (r0) + (0xa400u);
    r0 = (r0) + (0x29cu);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_003a7058; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_003a7058:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003a7060:;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003aafc8, 144)
extern "C" u32 __h18_lift_003aafc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003aafc8");
extern "C" u32 __h18_lift_003aafc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = 0x1fu;
    _cfg_wr32((r4 + 0x594u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = 0xa688u;
    r0 = (r4) + ((r0 << 3u));
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ab00c; }
    r2 = 0xa68cu;
    r2 = _cfg_rd32((r2 + r0));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003ab034; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab034; }
L_003ab00c:;
    r0 = (r0) + (0xa400u);
    r0 = (r0) + (0x28cu);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_003ab02c; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_003ab02c:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003ab034:;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
    return r0;
}

extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_00147830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147830"); // 0x00147830
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
// DECOMP_FUNC(0x002c255c, 148)
extern "C" u32 __h18_lift_002c255c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c255c");
extern "C" u32 __h18_lift_002c255c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x34u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002c25c8; }
L_002c2574:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd8((r0 + 0x41u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c25b8; }
    r2 = _cfg_rd8((r5 + 0x30u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r0 + 0x40u));
    r2 = _cfg_rd32((r1 + 0x44u));
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r1) * (r0);
    r1 = (r0 << 2u);
    r0 = r2;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
L_002c25b8:;
    r0 = _cfg_rd32((r5 + 0x34u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002c2574; }
L_002c25c8:;
    r0 = _cfg_rd8((r5 + 0x30u));
    r1 = _cfg_rd32((r5 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { r0 = 0x1u; }
    r1 = (r1 << 1u);
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x1f8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_00147830(r0, r1, r2, r3);
    r0 = 0x4c6290u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x9cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c2674; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c2620; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c2674; }
L_002c2620:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r1 << 2u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = 0x4652a0u;
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r1);
    r1 = 0x4652a4u;
    _cfg_wr32(r1, r0);
L_002c2674:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0037cb64, 148)
extern "C" u32 __h18_lift_0037cb64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037cb64");
extern "C" u32 __h18_lift_0037cb64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_002bb1bc(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x21u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x2bu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd8((r6 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037cbc8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0037cbe0; }
L_0037cba8:;
    _cfg_wr8((r4 + 0x14u), r0);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    return __h18_call_002bb0b4(r0, r1, r2, r3);
L_0037cbc8:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0037c4e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0037cba8;
L_0037cbe0:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0037c808(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0037cba8;
    return r0;
}

// DECOMP_FUNC(0x003df36c, 148)
extern "C" u32 __h18_lift_003df36c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df36c");
extern "C" u32 __h18_lift_003df36c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r1 = 0x1u;
    r4 = r2;
    _cfg_wr8((sp + 0x19u), r1);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (sp) + (0x8u);
    { u32 _a = (r0 + 0x24u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = sp;
    r0 = __h18_call_0035ff6c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = r0; }
    if (!Z) { goto L_003df3ec; }
    r2 = 0x1ffffu;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r12 = 0x0u;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r3 = (r2 << 17u);
    r1 = (r1) + (r12) + (C ? 1u : 0u);
    r0 = (r0) & (r3);
    r1 = (r1) & (r12);
    r2 = 0x20000u;
    r3 = r12;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r0);
L_003df3ec:;
    sp = (sp) + (0x20u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003dfa7c, 148)
extern "C" u32 __h18_lift_003dfa7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dfa7c");
extern "C" u32 __h18_lift_003dfa7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r1 = 0x1u;
    r4 = r2;
    _cfg_wr8((sp + 0x19u), r1);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (sp) + (0x8u);
    { u32 _a = (r0 + 0x24u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = sp;
    r0 = __h18_call_0035ff6c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = r0; }
    if (!Z) { goto L_003dfafc; }
    r2 = 0x1ffffu;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r12 = 0x0u;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r3 = (r2 << 17u);
    r1 = (r1) + (r12) + (C ? 1u : 0u);
    r0 = (r0) & (r3);
    r1 = (r1) & (r12);
    r2 = 0x20000u;
    r3 = r12;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r0);
L_003dfafc:;
    sp = (sp) + (0x20u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00128308, 152)
extern "C" u32 __h18_lift_00128308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128308");
extern "C" u32 __h18_lift_00128308(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_0012832c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012838c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00128388; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00139984(r0, r1, r2, r3);
L_0012832c:;
    r0 = 0x465710u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r1) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x4u), r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00128388; }
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128388; }
    r4 = 0x472a50u;
    r1 = 0x0u;
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128388; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0x40b594u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r4, r0);
L_00128388:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0012838c:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0013991c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0014bda4, 152)
extern "C" u32 __h18_lift_0014bda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bda4");
extern "C" u32 __h18_lift_0014bda4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r1;
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = (r0) + (0x10u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0014be2c; }
    r2 = _cfg_rd8((r12 + 0x98u));
    r3 = _cfg_rd32((r12 + 0x50u));
    r2 = (r2) + (r3);
L_0014bdc8:;
    (void)_cfg_sub_f(r2, 0x7fu, N, Z, C, V);
    r3 = r2;
    r4 = 0x7fu;
    lr = (r1) - (0xe4u);
    r5 = 0x0u;
    if (!Z && (N == V)) { r3 = r4; }
    if (!Z && (N == V)) { goto L_0014bdec; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { r3 = r5; }
L_0014bdec:;
    r6 = _cfg_rd8((lr + 0x98u));
    lr = _cfg_rd32((lr + 0x50u));
    r4 = 0x7fu;
    r5 = 0x0u;
    lr = (lr) + (r6);
    (void)_cfg_sub_f(lr, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { lr = r4; }
    if (!Z && (N == V)) { goto L_0014be14; }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (N != V) { lr = r5; }
L_0014be14:;
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014be2c; }
    r1 = _cfg_rd32(r1);
    r3 = (r0) + (0x10u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_0014bdc8; }
L_0014be2c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (0xcu);
    r2 = (r12) + (0xe4u);
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002977b0, 152)
extern "C" u32 __h18_lift_002977b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002977b0");
extern "C" u32 __h18_lift_002977b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + (0x20u);
    r1 = (r1) - (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r2 = _cfg_rd8((r1 + r2));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_002977e4; case 1u: goto L_002977f0; case 2u: goto L_00297804; case 3u: goto L_00297818; case 4u: goto L_002977e4; default: break; } }
    goto L_00297838;
L_002977e4:;
    r0 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002977f0:;
    r0 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32((r0 + 0x3cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00297804:;
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x4c4744u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00297818:;
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x4c4d44u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00297838:;
    r0 = 0x0u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002b7978, 152)
extern "C" u32 __h18_lift_002b7978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7978");
extern "C" u32 __h18_lift_002b7978(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = r1;
    r0 = 0x464c40u;
    r6 = r2;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2]; s[19] = s[3];
    r7 = r3;
    r0 = _cfg_rd32(r0);
    s[20] = s[4];
    if (Z) { r4 = r0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = r0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = r0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = r0; }
    r0 = __h18_call_002b8524(r0, r1, r2, r3);
    s[4] = 0x0u;
    s[8] = s[20];
    s[3] = s[19];
    s[7] = s[4];
    s[6] = s[4];
    s[5] = s[4];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002b1590(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x002b7a10, 152)
extern "C" u32 __h18_lift_002b7a10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7a10");
extern "C" u32 __h18_lift_002b7a10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = r1;
    r0 = 0x464c40u;
    r6 = r2;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2]; s[19] = s[3];
    r7 = r3;
    r0 = _cfg_rd32(r0);
    s[20] = s[4];
    if (Z) { r4 = r0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = r0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = r0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = r0; }
    r0 = __h18_call_002b8524(r0, r1, r2, r3);
    s[4] = 0x0u;
    s[8] = s[20];
    s[3] = s[19];
    s[7] = s[4];
    s[6] = s[4];
    s[5] = s[4];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002b1590(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x002f7bcc, 152)
extern "C" u32 __h18_lift_002f7bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f7bcc");
extern "C" u32 __h18_lift_002f7bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002f7bf8; case 1u: goto L_002f7c0c; case 2u: goto L_002f7c20; case 3u: goto L_002f7c34; case 4u: goto L_002f7c48; default: break; } }
    goto L_002f7c5c;
L_002f7bf8:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x20u));
    /* nop/hint */
    goto L_002f7c40;
L_002f7c0c:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x22u));
    /* nop/hint */
    goto L_002f7c40;
L_002f7c20:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x24u));
    /* nop/hint */
    goto L_002f7c40;
L_002f7c34:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x26u));
L_002f7c40:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_002f7c5c;
L_002f7c48:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x28u));
    /* nop/hint */
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_002f7c5c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030faa4, 152)
extern "C" u32 __h18_lift_0030faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030faa4");
extern "C" u32 __h18_lift_0030faa4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x434290u;
    r5 = r0;
    r4 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030fb10; }
L_0030fac4:;
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { r2 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { _cfg_wr32((r4 + 0x8u), r1); }
    if (!Z) { _cfg_wr32((r1 + 0xcu), r2); }
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { r2 = _cfg_rd32((r0 + 0x10u)); }
    if (Z) { _cfg_wr32((r4 + 0xcu), r1); }
    if (!Z) { _cfg_wr32((r1 + 0x10u), r2); }
    r1 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030fac4; }
L_0030fb10:;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030fb28; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
L_0030fb28:;
    r0 = _cfg_rd32((r5 + 0x28u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0031bac8, 152)
extern "C" u32 __h18_lift_0031bac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031bac8");
extern "C" u32 __h18_lift_0031bac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0031bad4:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0031bad4; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop */
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x34u));
    /* nop */
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r4 = 0x0u;
L_0031bb10:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x48u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0031bb10; }
    r0 = _cfg_rd32((r5 + 0x38u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    /* nop */
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8cu));
    /* nop */
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x88u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00152434, 156)
extern "C" u32 __h18_lift_00152434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152434");
extern "C" u32 __h18_lift_00152434(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr16((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x14u), r6);
    _cfg_wr32((r0 + 0x10u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0x24u), r6);
    _cfg_wr32((r0 + 0x20u), r6);
    _cfg_wr32((r0 + 0x1cu), r6);
    _cfg_wr32((r0 + 0x18u), r6);
    _cfg_wr32((r0 + 0x34u), r6);
    _cfg_wr32((r0 + 0x30u), r6);
    _cfg_wr32((r0 + 0x2cu), r6);
    r4 = r0;
    _cfg_wr32((r0 + 0x28u), r6);
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = (r1) + (0x10u);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x50u), r1);
    _cfg_wr8((r4 + 0x4cu), r0);
    r0 = _cfg_rd16s((r4 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_001524bc; }
L_001524a4:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x5au));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001524a4; }
L_001524bc:;
    r0 = (r4) + (0x54u);
    _cfg_wr16((r4 + 0x5au), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = (~(0x0u));
    r0 = r0;
    r1 = (r1) & (0xffu);
    r1 = (r1) | ((r1 << 8u));
    r1 = (r1) | ((r1 << 16u));
    _cfg_wr32(r0, r1);
    _cfg_wr16((r0 + 0x4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015616c, 156)
extern "C" u32 __h18_lift_0015616c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015616c");
extern "C" u32 __h18_lift_0015616c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16((r2 + 0x2u));
    r0 = (r0) + (r4);
    r5 = r2;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = __h18_call_002b5b38(r0, r1, r2, r3);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    r3 = _cfg_rd16(r2);
    r12 = (r1) + ((r1 << 2u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { r3 = _cfg_rd16((r2 + 0x2u)); }
    r0 = (r0) + ((r12 << 2u));
    if (!Z) { _cfg_wr16((r0 + 0x2u), r3); }
    r3 = _cfg_rd16(r2);
    _cfg_logic_f((r3) & (0x4u), N, Z);
    if (Z) { goto L_001561ec; }
    r3 = _cfg_rd16((r2 + 0x6u));
    _cfg_wr16((r0 + 0x6u), r3);
    r3 = _cfg_rd16((r2 + 0xcu));
    _cfg_wr16((r0 + 0xcu), r3);
    r3 = _cfg_rd16((r2 + 0xeu));
    _cfg_wr16((r0 + 0xeu), r3);
    r3 = _cfg_rd16((r2 + 0x10u));
    _cfg_wr16((r0 + 0x10u), r3);
    r3 = _cfg_rd16((r2 + 0x12u));
    _cfg_wr16((r0 + 0x12u), r3);
L_001561ec:;
    r3 = _cfg_rd16(r2);
    _cfg_logic_f((r3) & (0x2u), N, Z);
    if (!Z) { r3 = _cfg_rd32((r2 + 0x8u)); }
    if (!Z) { _cfg_wr32((r0 + 0x8u), r3); }
    r0 = 0x4e6f64u;
    return __h18_call_00153468(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0019da64, 156)
extern "C" u32 __h18_lift_0019da64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019da64");
extern "C" u32 __h18_lift_0019da64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x1u;
    r0 = 0x0u;
    r4 = _cfg_rd32(r2);
    r4 = (r4) + (0xc000u);
    r4 = (r4) + (0xc50u);
    r2 = (r4) + (0xcu);
    _cfg_wr8(r4, r1);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x7u;
    r0 = (0x19da9cu) + (0x48u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r4 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c880(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001b4374, 156)
extern "C" u32 __h18_lift_001b4374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b4374");
extern "C" u32 __h18_lift_001b4374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x1u;
    r0 = 0x0u;
    r4 = _cfg_rd32(r2);
    r4 = (r4) + (0xc000u);
    r4 = (r4) + (0xc10u);
    r2 = (r4) + (0xcu);
    _cfg_wr8(r4, r1);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x7u;
    r0 = (0x1b43acu) + (0x48u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r4 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c880(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001dc57c, 156)
extern "C" u32 __h18_lift_001dc57c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dc57c");
extern "C" u32 __h18_lift_001dc57c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0xaaaaaaabu;
L_001dc588:;
    r5 = (r4) + (0x420u);
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x78u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (r0) - (r1);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (C) { goto L_001dc600; }
    { u64 _p = (static_cast<u64>(r6) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_rd32((r4 + 0x6cu));
    r3 = 0x1u;
    r1 = (r1 >> 3u);
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + ((r1 << 2u));
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r1 = (r0) + (0x80u);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003bbd24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x78u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x78u), r0);
    { u32 _a = (r4 + 0x6cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x6cu), r0);
    if (N != V) { goto L_001dc600; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_001dc600:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dc588;
    return r0;
}

// DECOMP_FUNC(0x00231338, 156)
extern "C" u32 __h18_lift_00231338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00231338");
extern "C" u32 __h18_lift_00231338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0023136c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00231394; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00231368; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
L_00231368:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0023136c:;
    r1 = 0x0u;
    r0 = (r4) + (0x178u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x2u);
    r0 = (r0) | (0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00231394:;
    r5 = (r4) + (0x198u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0x164u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x00233a24, 156)
extern "C" u32 __h18_lift_00233a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00233a24");
extern "C" u32 __h18_lift_00233a24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_00233a7c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00233a78; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00233a78; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r5 = 0x0u;
    r1 = 0x10u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00233a78; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_00233a78:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00233a7c:;
    r0 = 0xfu;
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    r1 = (~(0x0u));
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x00248284, 156)
extern "C" u32 __h18_lift_00248284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00248284");
extern "C" u32 __h18_lift_00248284(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x1u;
    r0 = 0x0u;
    r4 = _cfg_rd32(r2);
    r4 = (r4) + (0xc000u);
    r4 = (r4) + (0xc30u);
    r2 = (r4) + (0xcu);
    _cfg_wr8(r4, r1);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x7u;
    r0 = (0x2482bcu) + (0x48u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r4 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c880(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0029923c, 156)
extern "C" u32 __h18_lift_0029923c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029923c");
extern "C" u32 __h18_lift_0029923c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = 0x0u;
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_00299274; case 1u: goto L_00299280; case 2u: goto L_00299290; case 3u: goto L_002992c4; case 4u: goto L_002992a0; case 5u: goto L_002992b0; default: break; } }
    goto L_002992d0;
L_00299274:;
    r0 = _cfg_rd8(r0);
    r4 = (r0) & (0x1u);
    goto L_002992d0;
L_00299280:;
    r0 = _cfg_rd8(r0);
    r0 = (r0) & (0x2u);
    r4 = (r0 >> 1u);
    goto L_002992d0;
L_00299290:;
    r0 = _cfg_rd8(r0);
    r0 = (r0) & (0x4u);
    r4 = (r0 >> 2u);
    goto L_002992d0;
L_002992a0:;
    r0 = _cfg_rd8(r0);
    r0 = (r0) & (0x10u);
    r4 = (r0 >> 4u);
    goto L_002992d0;
L_002992b0:;
    r0 = r6;
    r0 = __h18_call_00251100(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_002992d0;
L_002992c4:;
    r0 = _cfg_rd8(r0);
    r0 = (r0) & (0x8u);
    r4 = (r0 >> 3u);
L_002992d0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b0788, 156)
extern "C" u32 __h18_lift_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0788");
extern "C" u32 __h18_lift_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    r0 = (~(0x0u));
    if (!C) { switch (r1) { case 0u: goto L_002b0798; case 1u: goto L_002b07c8; case 2u: goto L_002b0798; case 3u: goto L_002b0800; case 4u: goto L_002b0798; case 5u: goto L_002b07d0; case 6u: goto L_002b07d8; case 7u: goto L_002b07e0; case 8u: goto L_002b07e8; case 9u: goto L_002b07f0; case 10u: goto L_002b07f8; default: break; } }
L_002b0798:;
    return r0;
L_002b07c8:;
    r0 = 0x5a5a5affu;
    return r0;
L_002b07d0:;
    r0 = 0xb252ceffu;
    return r0;
L_002b07d8:;
    r0 = 0xf721f9ffu;
    return r0;
L_002b07e0:;
    r0 = 0x52dee7ffu;
    return r0;
L_002b07e8:;
    r0 = 0xefd629ffu;
    return r0;
L_002b07f0:;
    r0 = 0x7e620cffu;
    return r0;
L_002b07f8:;
    r0 = (~(0x7fu));
    return r0;
L_002b0800:;
    r0 = 0xff5400ffu;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1ca0, 156)
extern "C" u32 __h18_lift_002c1ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1ca0");
extern "C" u32 __h18_lift_002c1ca0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = r1;
    r0 = 0x464c40u;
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
    r7 = r3;
    r0 = _cfg_rd32(r0);
    s[24] = s[8];
    if (Z) { r4 = r0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = r0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = r0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = r0; }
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
    r0 = __h18_call_002b1590(r0, r1, r2, r3);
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
}

// DECOMP_FUNC(0x002c9dec, 156)
extern "C" u32 __h18_lift_002c9dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c9dec");
extern "C" u32 __h18_lift_002c9dec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r7 = 0x4342c8u;
    r6 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9e70; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_0024df10(r0, r1, r2, r3);
    r8 = 0x0u;
    r0 = r8;
    _cfg_wr32((r4 + 0x2cu), r8);
    r0 = __h18_call_0024df00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x730u));
    r5 = (r4) + (0x730u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9e48; }
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    _cfg_wr32(r5, r8);
    _cfg_wr32((r4 + 0x734u), r8);
L_002c9e48:;
    r0 = (r4) + (0x58u);
    r0 = __h18_call_00263eac(r0, r1, r2, r3);
    s[0] = 0x41200000u;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0019f99c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r8);
L_002c9e70:;
    r0 = _cfg_rd32((r6 + 0x44u));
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

// DECOMP_FUNC(0x002ebb40, 156)
extern "C" u32 __h18_lift_002ebb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ebb40");
extern "C" u32 __h18_lift_002ebb40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1u;
    r3 = 0xf0111u;
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32(r0);
    _cfg_wr32((r1 + (r12 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r12 = (r3) - (0x1u);
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x4u), r3);
    r2 = _cfg_rd32(r0);
    r3 = 0x1u;
    r2 = (r2) + (0x2u);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r1 + (r2 << 2u)), r3);
    r2 = _cfg_rd32(r0);
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x4u), r12);
    r2 = _cfg_rd32(r0);
    r2 = (r2) + (0x2u);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r1 + (r2 << 2u)), r4);
    r3 = _cfg_rd32(r0);
    r2 = 0x100e0u;
    r1 = (r1) + ((r3 << 2u));
    _cfg_wr32((r1 + 0x4u), r2);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b7354(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00397cc0, 156)
extern "C" u32 __h18_lift_00397cc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00397cc0");
extern "C" u32 __h18_lift_00397cc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    r5 = (r6) + (0x900u);
    r0 = _cfg_rd16s((r5 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x0u; }
    if (Z || (N != V)) { goto L_00397d10; }
L_00397ce0:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x3eu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00397ce0; }
    r1 = 0x11eu;
    r2 = (~(0x0u));
    r0 = (r6) + (0x820u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x3eu), r0);
L_00397d10:;
    r1 = 0x0u;
    r0 = 0x2eu;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x2eu;
    /* nop/hint */
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x654u));
    /* nop/hint */
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x650u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x64cu));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    /* nop/hint */
    return __h18_call_002c0128(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ae940, 156)
extern "C" u32 __h18_lift_003ae940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003ae940");
extern "C" u32 __h18_lift_003ae940(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1;
    r1 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x7c00u);
    r0 = (r0) + (0x294u);
    r7 = r0;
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
    r0 = (r4) + (0x2000u);
    r1 = r7;
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002adb34(r0, r1, r2, r3);
    r0 = (r4) + (0x2000u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x460u);
    if (Z) { goto L_003ae9d0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002dc3fc(r0, r1, r2, r3);
L_003ae9d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002e4328(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011cd48, 160)
extern "C" u32 __h18_lift_0011cd48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0011cd48");
extern "C" u32 __h18_lift_0011cd48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x3fau;
L_0011cd54:;
    r0 = 0x471ba4u;
    r1 = r5;
    r0 = __h18_call_001382cc(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    if (!Z) { r1 = (((r0 >> 27u)) >= 32u ? 0u : ((r1) >> (((r0 >> 27u)) & 31u))); }
    if (!Z) { r2 = (r1) - (0x20u); }
    if (Z) { r2 = (((r0 >> 27u)) >= 32u ? 0u : ((r2) >> (((r0 >> 27u)) & 31u))); }
    (void)_cfg_add_f(r2, 0x5u, N, Z, C, V);
    r3 = r0;
    if (!Z) { goto L_0011cd98; }
    r1 = (r0) & (0x7e00000u);
    r2 = (((r1 >> 21u)) >= 32u ? 0u : ((r2) >> (((r1 >> 21u)) & 31u)));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (Z) { r1 = (((r3 << 22u)) >= 32u ? 0u : ((r1) << (((r3 << 22u)) & 31u))); }
    if (Z) { r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u))); }
    if (Z) { (void)_cfg_sub_f(r1, r4, N, Z, C, V); }
    if (Z) { goto L_0011cdc0; }
L_0011cd98:;
    r0 = (r3) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0011cdb8; }
    r0 = __h18_call_00129510(r0, r1, r2, r3);
    r3 = r0;
    r0 = 0x471b90u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
L_0011cdb8:;
    r0 = r3;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0011cdc0:;
    r0 = 0x7a120u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0011cd54;
    return r0;
}

// DECOMP_FUNC(0x001371ec, 160)
extern "C" u32 __h18_lift_001371ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_001371ec");
extern "C" u32 __h18_lift_001371ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = (sp) + (0x20u);
    r8 = 0x4u;
    r2 = _cfg_asr32(r2, 4u);
    { u32 _b = r4;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_asr32(r1, 4u);
    r4 = 0x4c6290u;
    r6 = _cfg_asr32(r6, 4u);
    r7 = _cfg_asr32(r7, 4u);
    r5 = _cfg_rd32((r4 + 0x9cu));
    r9 = _cfg_rd32((r5 + 0x20u));
    r10 = _cfg_rd32((r5 + 0x18u));
    r9 = ((r9 << 3u)) - (r9);
    r9 = (r10) + ((r9 << 2u));
    _cfg_wr8(r9, r8);
    r8 = (r9) + (0x4u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr16((r9 + 0x10u), r2);
    _cfg_wr16((r9 + 0x12u), r1);
    _cfg_wr16((r9 + 0x14u), r7);
    _cfg_wr16((r9 + 0x16u), r6);
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xa0u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00137280; }
    r0 = _cfg_rd8((r4 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00137280; }
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00137280; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x11u), r0);
    r0 = __h18_call_002ba5f8(r0, r1, r2, r3);
L_00137280:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0013af88(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00150918, 160)
extern "C" u32 __h18_lift_00150918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150918");
extern "C" u32 __h18_lift_00150918(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x12u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150938; }
    r0 = __h18_call_0015459c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x12u), r5);
L_00150938:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00150988; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150974; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x20u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00150974; }
    r0 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0015098c; }
L_00150974:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002a4bac(r0, r1, r2, r3);
L_00150980:;
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r4 + 0x24u), r0);
L_00150988:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0015098c:;
    _cfg_wr8((r4 + 0x13u), r5);
    r3 = _cfg_rd32((r4 + 0x14u));
    r0 = 0x1u;
    r1 = r4;
    r0 = (r0) & ~(r3); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00150980; }
    r0 = _cfg_rd32((r1 + 0x12cu));
    r3 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r3 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_00150980;
    return r0;
}

// DECOMP_FUNC(0x0016cd80, 160)
extern "C" u32 __h18_lift_0016cd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd80");
extern "C" u32 __h18_lift_0016cd80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x16cd8cu) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16cd94u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16cdacu) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016ccec(r0, r1, r2, r3); case 1u: return __h18_call_0016cd04(r0, r1, r2, r3); case 2u: return __h18_call_0016cd18(r0, r1, r2, r3); case 3u: return __h18_call_0016cd2c(r0, r1, r2, r3); case 4u: return __h18_call_0016cd40(r0, r1, r2, r3); case 5u: return __h18_call_0016cd54(r0, r1, r2, r3); case 8u: return __h18_call_0016cd68(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x203u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r2 << 6u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_0016c4b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016d208, 160)
extern "C" u32 __h18_lift_0016d208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d208");
extern "C" u32 __h18_lift_0016d208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x16d214u) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16d21cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16d234u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016d15c(r0, r1, r2, r3); case 1u: return __h18_call_0016d174(r0, r1, r2, r3); case 2u: return __h18_call_0016d188(r0, r1, r2, r3); case 3u: return __h18_call_0016d19c(r0, r1, r2, r3); case 4u: return __h18_call_0016d1b0(r0, r1, r2, r3); case 5u: return __h18_call_0016d1c4(r0, r1, r2, r3); case 8u: return __h18_call_0016d1d8(r0, r1, r2, r3); case 9u: return __h18_call_0016d1f0(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_0016c764(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016d448, 160)
extern "C" u32 __h18_lift_0016d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d448");
extern "C" u32 __h18_lift_0016d448(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x16d454u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16d45cu) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16d474u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016d3b4(r0, r1, r2, r3); case 1u: return __h18_call_0016d3cc(r0, r1, r2, r3); case 2u: return __h18_call_0016d3e0(r0, r1, r2, r3); case 3u: return __h18_call_0016d3f4(r0, r1, r2, r3); case 4u: return __h18_call_0016d408(r0, r1, r2, r3); case 5u: return __h18_call_0016d41c(r0, r1, r2, r3); case 9u: return __h18_call_0016d430(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_0016c9ac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00173380, 160)
extern "C" u32 __h18_lift_00173380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173380");
extern "C" u32 __h18_lift_00173380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17338cu) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x173394u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x1733acu) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001732ec(r0, r1, r2, r3); case 1u: return __h18_call_00173304(r0, r1, r2, r3); case 2u: return __h18_call_00173318(r0, r1, r2, r3); case 3u: return __h18_call_0017332c(r0, r1, r2, r3); case 4u: return __h18_call_00173340(r0, r1, r2, r3); case 5u: return __h18_call_00173354(r0, r1, r2, r3); case 8u: return __h18_call_00173368(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x203u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r2 << 6u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_00172ab0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00173808, 160)
extern "C" u32 __h18_lift_00173808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173808");
extern "C" u32 __h18_lift_00173808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x173814u) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x17381cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x173834u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0017375c(r0, r1, r2, r3); case 1u: return __h18_call_00173774(r0, r1, r2, r3); case 2u: return __h18_call_00173788(r0, r1, r2, r3); case 3u: return __h18_call_0017379c(r0, r1, r2, r3); case 4u: return __h18_call_001737b0(r0, r1, r2, r3); case 5u: return __h18_call_001737c4(r0, r1, r2, r3); case 8u: return __h18_call_001737d8(r0, r1, r2, r3); case 9u: return __h18_call_001737f0(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_00172d64(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00173a48, 160)
extern "C" u32 __h18_lift_00173a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a48");
extern "C" u32 __h18_lift_00173a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x173a54u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x173a5cu) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x173a74u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001739b4(r0, r1, r2, r3); case 1u: return __h18_call_001739cc(r0, r1, r2, r3); case 2u: return __h18_call_001739e0(r0, r1, r2, r3); case 3u: return __h18_call_001739f4(r0, r1, r2, r3); case 4u: return __h18_call_00173a08(r0, r1, r2, r3); case 5u: return __h18_call_00173a1c(r0, r1, r2, r3); case 9u: return __h18_call_00173a30(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_00172fac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00179980, 160)
extern "C" u32 __h18_lift_00179980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179980");
extern "C" u32 __h18_lift_00179980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17998cu) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x179994u) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x1799acu) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001798ec(r0, r1, r2, r3); case 1u: return __h18_call_00179904(r0, r1, r2, r3); case 2u: return __h18_call_00179918(r0, r1, r2, r3); case 3u: return __h18_call_0017992c(r0, r1, r2, r3); case 4u: return __h18_call_00179940(r0, r1, r2, r3); case 5u: return __h18_call_00179954(r0, r1, r2, r3); case 8u: return __h18_call_00179968(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { { u32 _b = r9; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r3); _cfg_wr32(_b - 8u, r8); _cfg_wr32(_b - 4u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 4u, r3); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x203u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r2 << 6u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_001790b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00179e08, 160)
extern "C" u32 __h18_lift_00179e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179e08");
extern "C" u32 __h18_lift_00179e08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x179e14u) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x179e1cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x179e34u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00179d5c(r0, r1, r2, r3); case 1u: return __h18_call_00179d74(r0, r1, r2, r3); case 2u: return __h18_call_00179d88(r0, r1, r2, r3); case 3u: return __h18_call_00179d9c(r0, r1, r2, r3); case 4u: return __h18_call_00179db0(r0, r1, r2, r3); case 5u: return __h18_call_00179dc4(r0, r1, r2, r3); case 8u: return __h18_call_00179dd8(r0, r1, r2, r3); case 9u: return __h18_call_00179df0(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x4u;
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
    return __h18_call_00179364(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0017a048, 160)
extern "C" u32 __h18_lift_0017a048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a048");
extern "C" u32 __h18_lift_0017a048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17a054u) - (0xe4u);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x17a05cu) - (0xb4u);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x17a074u) - (0xf4u);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00179fb4(r0, r1, r2, r3); case 1u: return __h18_call_00179fcc(r0, r1, r2, r3); case 2u: return __h18_call_00179fe0(r0, r1, r2, r3); case 3u: return __h18_call_00179ff4(r0, r1, r2, r3); case 4u: return __h18_call_0017a008(r0, r1, r2, r3); case 5u: return __h18_call_0017a01c(r0, r1, r2, r3); case 9u: return __h18_call_0017a030(r0, r1, r2, r3); default: break; }
    if (Z) { r0 = (r2) & (0x20000000u); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { { u32 _b = r8; _cfg_wr32(_b - 12u, r0); _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r8); _cfg_wr32(_b + 0u, r11); } }
    if (Z) { _cfg_wr32(r5, r0); r5 = (r5 - 0x303u); }
    if (Z) { r0 = (r0) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r4 >> (r0 & 31u)))); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r12, 32u)); }
    if (Z) { r0 = (r0) & (((C ? 0x80000000u : 0u) | (r0 >> 1u))); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r4, (r0 & 0xFFu))); }
    if (Z) { r0 = (r0) & ((r8 << 1u)); }
    if (Z) { r0 = (r12) * (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { r0 = (r0) & (r0); }
    if (Z) { _cfg_wr16(r0, r0); r0 = (r0 - r0); }
    if (Z) { r0 = (r0) & (_cfg_asr32(r8, 1u)); }
    if (Z) { _cfg_wr32(r3, r0); r3 = (r3 - 0x103u); }
    if (Z) { r0 = (r0) & ((r5 << 10u)); }
    if (Z) { r0 = (r0) & ((r4 << 8u)); }
    r5 = 0x4u;
    r6 = 0x8u;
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
    return __h18_call_001795ac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001fa6bc, 160)
extern "C" u32 __h18_lift_001fa6bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001fa6bc");
extern "C" u32 __h18_lift_001fa6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x1u;
    r0 = 0x0u;
    r4 = _cfg_rd32(r2);
    r4 = (r4) + (0xc000u);
    r4 = (r4) + (0xbf0u);
    r2 = (r4) + (0xcu);
    _cfg_wr8(r4, r1);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x7u;
    r0 = (0x1fa6f4u) + (0x48u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r4 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0028c880(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00266d70, 160)
extern "C" u32 __h18_lift_00266d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00266d70");
extern "C" u32 __h18_lift_00266d70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44de98u;
    r1 = _cfg_rd32((r1 + 0x20u));
    r2 = _cfg_rd32((r1 + 0x1cu));
    r0 = (r2) - (r0);
    r0 = (r0) - (0x1u);
    r2 = (r1) + (r0);
    r2 = _cfg_rd8((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_00266dac; case 1u: goto L_00266db8; case 2u: goto L_00266dc4; case 3u: goto L_00266de0; case 4u: goto L_00266dac; default: break; } }
    goto L_00266df8;
L_00266dac:;
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32((r0 + 0x3cu));
    goto L_00266dd8;
L_00266db8:;
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32((r0 + 0x3cu));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00266dc4:;
    r0 = (r1) + ((r0 << 2u));
    r1 = 0x4c4744u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    s[0] = r0;
L_00266dd8:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00266de0:;
    r0 = (r1) + ((r0 << 2u));
    r1 = 0x4c4d44u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00266df8:;
    s[0] = 0x0u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0036f380, 160)
extern "C" u32 __h18_lift_0036f380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f380");
extern "C" u32 __h18_lift_0036f380(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0036f3cc; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r3 = 0x2010000u;
    r0 = _cfg_rd32((r1 + 0xcu));
    r2 = 0x0u;
    if (Z) { goto L_0036f3e8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f3cc; }
    r4 = _cfg_rd32((r1 + 0x1cu));
    r0 = r1;
    r12 = r0;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + 0xcu), r1);
    if (Z) { goto L_0036f3d4; }
L_0036f3c8:;
    _cfg_wr32((r12 + 0x20u), r2);
L_0036f3cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0036f3d4:;
    r2 = _cfg_rd32((r12 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f414; }
L_0036f3e0:;
    r2 = r3;
    goto L_0036f414;
L_0036f3e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f3cc; }
    r4 = _cfg_rd32((r1 + 0x1cu));
    r0 = r1;
    r12 = r0;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + 0xcu), r1);
    if (!Z) { goto L_0036f3c8; }
    r2 = _cfg_rd32((r12 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f3e0; }
L_0036f414:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0036e9d8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00105848, 164)
extern "C" u32 __h18_lift_00105848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105848");
extern "C" u32 __h18_lift_00105848(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bdd1c(r0, r1, r2, r3);
    r6 = 0x4e39e0u;
    r0 = _cfg_rd32((r6 + 0x150u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = (r6) + (0x13cu);
    r0 = __h18_call_002bf140(r0, r1, r2, r3);
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r0 = __h18_call_002c25f4(r0, r1, r2, r3);
    r0 = __h18_call_0010ae9c(r0, r1, r2, r3);
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x150u));
    r0 = (r6) + (0x13cu);
    r0 = __h18_call_002bf140(r0, r1, r2, r3);
    r0 = __h18_call_002bf2b0(r0, r1, r2, r3);
    r0 = __h18_call_0011305c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x150u));
    r0 = (0x1u) - (r0);
    _cfg_wr32((r6 + 0x150u), r0);
    r0 = __h18_call_0010a4c4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x150u));
    r0 = (r6) + (0x13cu);
    r0 = __h18_call_002bf140(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x1f4u));
    r1 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001058dc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_0010ec6c(r0, r1, r2, r3);
L_001058dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return __h18_call_0010ec6c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00148438, 164)
extern "C" u32 __h18_lift_00148438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00148438");
extern "C" u32 __h18_lift_00148438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = r0;
    r0 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00148478; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001484d4; }
L_0014845c:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_00148478; }
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014845c; }
    goto L_001484d4;
L_00148478:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001484d4; }
    r2 = (r5) + (0x28u);
    r1 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r5 + 0x28u), r1);
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) - (r1);
    _cfg_wr32((r5 + 0x2cu), r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0x30u), r0);
    r0 = r5;
    r0 = __h18_call_002a80b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = r4;
    r2 = (r0) - (r4);
    r0 = r5;
    r0 = __h18_call_002a80b4(r0, r1, r2, r3);
    r4 = 0x1u;
L_001484c4:;
    r0 = r5;
    r0 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001484d4:;
    r4 = 0x0u;
    goto L_001484c4;
    return r0;
}

// DECOMP_FUNC(0x00230c80, 164)
extern "C" u32 __h18_lift_00230c80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00230c80");
extern "C" u32 __h18_lift_00230c80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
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
    r5 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x10u);
    r1 = (sp) + (0x44u);
    r7 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32((sp + 0x40u));
    r6 = r3;
    { u32 _b = r1;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    }
    s[16] = _cfg_rd32((sp + 0x3cu));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    s[3] = _cfg_rd32(r4);
    s[2] = _cfg_rd32((r4 + 0x4u));
    r4 = (r4) + (0x8u);
    s[0] = r5;
    s[1] = r6;
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (0x230cd4u) + (0x4cu);
    r3 = r7;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), s[18]);
    r0 = r8;
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r1 = s[1];
    r2 = s[0];
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002bef14(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00296f60, 164)
extern "C" uint32_t engine_func_00296f60(uint32_t selector) {
    auto* const globals = reinterpret_cast<volatile uint32_t*>(0x0044de98u);
    auto* const work = reinterpret_cast<volatile uint8_t*>(globals[8]);
    const uint32_t count = *reinterpret_cast<volatile uint32_t*>(work + 0x1cu);
    const uint32_t index = count - selector - 1u;
    const uint8_t type = work[0x20u + index];

    if (type == 0 || type == 4) {
        return reinterpret_cast<volatile uint32_t*>(work + 0x3cu)[index];
    }
    if (type == 1) {
        return static_cast<uint32_t>(static_cast<int32_t>(
            reinterpret_cast<volatile float*>(work + 0x3cu)[index]));
    }
    if (type == 2) {
        const uint32_t slot_index = reinterpret_cast<volatile uint32_t*>(work + 0x3cu)[index];
        return reinterpret_cast<volatile uint32_t*>(0x004c4744u)[slot_index];
    }
    if (type == 3) {
        const uint32_t slot_index = reinterpret_cast<volatile uint32_t*>(work + 0x3cu)[index];
        return static_cast<uint32_t>(static_cast<int32_t>(
            reinterpret_cast<volatile float*>(0x004c4d44u)[slot_index]));
    }
    return 0;
}

// DECOMP_FUNC(0x002bd348, 164)
extern "C" u32 __h18_lift_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd348");
extern "C" u32 __h18_lift_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 16u, r8);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r1 = 0x4e0d88u; }
    r4 = 0x4095acu;
    r3 = r2;
    r5 = (~(0x7u));
    r6 = 0x1u;
L_002bd368:;
    r12 = _cfg_rd8((r0 + r3));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bd394; }
    _cfg_logic_f((r12) & (0x80u), N, Z);
    if (Z) { goto L_002bd3ac; }
    _cfg_wr8((r1 + r2), r12);
    r12 = _cfg_rd8((r0 + r3));
    r7 = (r1) + (r2);
    r3 = (r3) + (0x1u);
    goto L_002bd3c8;
L_002bd394:;
    r0 = 0x0u;
    r3 = (r1) + (r2);
    _cfg_wr8((r1 + r2), r0);
    _cfg_wr8((r3 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_002bd3ac:;
    (void)_cfg_sub_f(r12, 0xau, N, Z, C, V);
    if (Z) { goto L_002bd3d4; }
    r12 = (r4) + ((r12 << 1u));
    r7 = (r1) + (r2);
    r8 = _cfg_rd8(r12);
    _cfg_wr8((r1 + r2), r8);
    r12 = _cfg_rd8((r12 + 0x1u));
L_002bd3c8:;
    _cfg_wr8((r7 + 0x1u), r12);
L_002bd3cc:;
    r2 = (r2) + (0x2u);
    goto L_002bd368;
L_002bd3d4:;
    r12 = (r1) + (r2);
    _cfg_wr8((r1 + r2), r5);
    _cfg_wr8((r12 + 0x1u), r6);
    goto L_002bd3cc;
    return r0;
}

// DECOMP_FUNC(0x003532a8, 164)
extern "C" u32 __h18_lift_003532a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003532a8");
extern "C" u32 __h18_lift_003532a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_003532e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0xe0e13884u; }
    if (!Z) { goto L_003532e0; }
    r0 = (0x3532c8u) + (0x48u);
    _cfg_wr32(sp, r0);
    r3 = (0x3532d0u) + (0x44u);
    r2 = (0x3532d4u) + (0x4cu);
    r1 = (0x3532d8u) + (0x5cu);
    r0 = (0x3532dcu) + (0x60u);
    r0 = __h18_call_003531e8(r0, r1, r2, r3);
L_003532dc:;
    r0 = 0x0u;
L_003532e0:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003532e4:;
    r0 = (0x3532ecu) + (0x24u);
    _cfg_wr32(sp, r0);
    r3 = (0x3532f4u) + (0x4cu);
    r2 = (0x3532f8u) + (0x28u);
    r1 = (0x3532fcu) + (0x38u);
    r0 = (0x353300u) + (0x3cu);
    r0 = __h18_call_003531e8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003532dc;
    return r0;
}

// DECOMP_FUNC(0x0037a1a8, 164)
extern "C" u32 __h18_lift_0037a1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a1a8");
extern "C" u32 __h18_lift_0037a1a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2980u;
    r2 = _cfg_rd8((r0 + 0x98u));
    r3 = _cfg_rd32((r0 + 0x50u));
    r5 = _cfg_rd32((r1 + r0));
    r4 = r0;
    r6 = (r2) + (r3);
    (void)_cfg_sub_f(r6, 0x7fu, N, Z, C, V);
    r1 = 0x7fu;
    r0 = 0x0u;
    if (!Z && (N == V)) { r6 = r1; }
    if (!Z && (N == V)) { goto L_0037a1e0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { r6 = r0; }
L_0037a1e0:;
    r1 = (r4) + (0xd4u);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0037a23c; }
L_0037a1fc:;
    r12 = _cfg_rd8((r1 - 0x3cu));
    r0 = _cfg_rd32((r1 - 0x84u));
    r2 = 0x7fu;
    r3 = 0x0u;
    r0 = (r0) + (r12);
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r2; }
    if (!Z && (N == V)) { goto L_0037a224; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r3; }
L_0037a224:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037a23c; }
    r1 = _cfg_rd32(r1);
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0037a1fc; }
L_0037a23c:;
    r2 = (r4) + (0xd4u);
    r0 = (r5) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002333d4, 168)
extern "C" u32 __h18_lift_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4");
extern "C" u32 __h18_lift_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00233400; case 1u: goto L_00233420; case 2u: goto L_00233440; case 3u: goto L_0023344c; case 4u: goto L_00233410; case 5u: goto L_00233430; case 6u: goto L_0023345c; case 7u: goto L_0023346c; default: break; } }
    return r0;
L_00233400:;
    r2 = 0x0u;
    r0 = (r0) + (0x20u);
    r1 = r2;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_00233410:;
    r0 = (r0) + (0x250u);
    r2 = 0x0u;
    r1 = 0x3u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_00233420:;
    r0 = (r0) + (0xacu);
    r2 = 0x0u;
    r1 = 0x1u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_00233430:;
    r0 = (r0) + (0x2dcu);
    r2 = 0x0u;
    r1 = 0x4u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_00233440:;
    r0 = (r0) + (0x138u);
    r1 = 0x0u;
    return __h18_call_002bf030(r0, r1, r2, r3);
L_0023344c:;
    r0 = (r0) + (0x1c4u);
    r2 = 0x0u;
    r1 = 0x2u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_0023345c:;
    r0 = (r0) + (0x368u);
    r2 = 0x0u;
    r1 = 0x5u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_0023346c:;
    r0 = (r0) + (0x3f4u);
    r2 = 0x0u;
    r1 = 0x6u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
}

// End of Batch 42 A.
