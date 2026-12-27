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

extern "C" u32 __h18_call_001408c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001408c0"); // 0x001408c0
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_00131350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00131350"); // 0x00131350
extern "C" u32 __h18_call_002c14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14e4"); // 0x002c14e4
extern "C" u32 __h18_call_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14b8"); // 0x002c14b8
extern "C" u32 __h18_call_0014fe08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fe08"); // 0x0014fe08
extern "C" u32 __h18_call_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0efc"); // 0x002c0efc
extern "C" u32 __h18_call_00210030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00210030"); // 0x00210030


extern "C" u32 __h18_call_00151304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151304"); // 0x00151304
extern "C" u32 __h18_call_002a409c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a409c"); // 0x002a409c
extern "C" u32 __h18_call_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acb8c"); // 0x002acb8c
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_00146458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146458"); // 0x00146458
extern "C" u32 __h18_call_002a88b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a88b0"); // 0x002a88b0


extern "C" u32 __h18_call_002b5c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5c40"); // 0x002b5c40


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00230ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230ae8"); // 0x00230ae8
extern "C" u32 __h18_call_002334d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002334d8"); // 0x002334d8
extern "C" u32 __h18_call_00233538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233538"); // 0x00233538
extern "C" u32 __h18_call_00233584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233584"); // 0x00233584
extern "C" u32 __h18_call_002335a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002335a4"); // 0x002335a4
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8"); // 0x002acbd8
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4


extern "C" u32 __h18_call_0015f748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f748"); // 0x0015f748
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_0024df10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024df10"); // 0x0024df10
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_0010083c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_0010083c"); // 0x0010083c
extern "C" u32 __h18_call_00124afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00124afc"); // 0x00124afc
extern "C" u32 __h18_call_001d21a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d21a0"); // 0x001d21a0
extern "C" u32 __h18_call_00220880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220880"); // 0x00220880
extern "C" u32 __h18_call_0022e58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e58c"); // 0x0022e58c
extern "C" u32 __h18_call_0024c62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c62c"); // 0x0024c62c
extern "C" u32 __h18_call_00256a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00256a50"); // 0x00256a50
extern "C" u32 __h18_call_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263e48"); // 0x00263e48
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002a8a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8a8c"); // 0x002a8a8c
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_002bda1c"); // 0x002bda1c
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002d8424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002d8424"); // 0x002d8424
extern "C" u32 __h18_call_002f6550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Destroy"); // 0x002f6550



extern "C" u32 __h18_call_0010e580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e580"); // 0x0010e580
extern "C" u32 __h18_call_0010e8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010e8c4"); // 0x0010e8c4
extern "C" u32 __h18_call_0010ed98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ed98"); // 0x0010ed98
extern "C" u32 __h18_call_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011a244"); // 0x0011a244
extern "C" u32 __h18_call_001470e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001470e0"); // 0x001470e0
extern "C" u32 __h18_call_001a7cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a7cac"); // 0x001a7cac
extern "C" u32 __h18_call_001e2878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e2878"); // 0x001e2878
extern "C" u32 __h18_call_0022013c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022013c"); // 0x0022013c
extern "C" u32 __h18_call_0022033c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022033c"); // 0x0022033c
extern "C" u32 __h18_call_00241d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241d88"); // 0x00241d88
extern "C" u32 __h18_call_002544e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002544e4"); // 0x002544e4
extern "C" u32 __h18_call_00255198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255198"); // 0x00255198
extern "C" u32 __h18_call_0026d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetVisibility"); // 0x0026d8c0
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc"); // 0x0028cabc
extern "C" u32 __h18_call_0028df70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028df70"); // 0x0028df70
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002935ec"); // 0x002935ec
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_002a17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a17d4"); // 0x002a17d4
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b2d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2d6c"); // 0x002b2d6c
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b8794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8794"); // 0x002b8794
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd94"); // 0x002bcd94
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1f44"); // 0x002c1f44
extern "C" u32 __h18_call_002c1fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c1fa4"); // 0x002c1fa4
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002cbee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbee0"); // 0x002cbee0
extern "C" u32 __h18_call_002e13e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e13e4"); // 0x002e13e4
extern "C" u32 __h18_call_002ee514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ee514"); // 0x002ee514
extern "C" u32 __h18_call_00335b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00335b84"); // 0x00335b84
extern "C" u32 __h18_call_00343c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343c3c"); // 0x00343c3c
extern "C" u32 __h18_call_00343c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343c64"); // 0x00343c64
extern "C" u32 __h18_call_00343cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343cac"); // 0x00343cac
extern "C" u32 __h18_call_00343dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343dd8"); // 0x00343dd8
extern "C" u32 __h18_call_00356dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356dfc"); // 0x00356dfc
extern "C" u32 __h18_call_003bc094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecIcon48_func_003bc094"); // 0x003bc094


// Batch 38 C: exact ARM instruction encodings; Capstone-covered code ends at the unconditional return.
// Word-aligned trailing bytes (when present) are preserved as bounded literal/data words.
// DECOMP_FUNC(0x0033c92c, 52)
// 10 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c92c");
extern "C" u32 __h18_lift_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x40800000u;
    r1 = 0x3u;
    s[2] = 0x0u;
    _cfg_wr32((r0 + 0x390u), r1);
    _cfg_wr32((r0 + 0x398u), s[0]);
    _cfg_wr32((r0 + 0x394u), s[2]);
    s[1] = 0x41000000u;
    r0 = (r0) + (0x39cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d280, 76)
// 16 ARM instructions through pop {r4, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0011d280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d280");
extern "C" u32 __h18_lift_0011d280(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0011d2a8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r1 = 0x40b590u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r4, r1);
L_0011d2a8:;
    r4 = r0;
    r1 = 0x11d2b4u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356684, 76)
// 18 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00356684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00356684");
extern "C" u32 __h18_lift_00356684(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = r2;
    r7 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a046dau; }
    if (Z) { r1 = 0x3566acu; }
    if (Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = r7;
    r2 = r6;
    _cfg_wr32(sp, r0);
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_00356dfc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00123a58, 84)
// 16 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00123a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00123a58");
extern "C" u32 __h18_lift_00123a58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r4 + 0x160u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x401u; }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x158u));
    r1 = 0x40000001u;
    r0 = (r0) + (0x1u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 29u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) + ((r1 << 31u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x158u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001572f0, 88)
// 18 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_001572f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001572f0");
extern "C" u32 __h18_lift_001572f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[2] = 0x40c00000u;
    s[1] = 0xc2b4cccdu;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_00157314; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_00157314:;
    s[1] = 0x41200000u;
    r1 = 0x411e78u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) + (0x388u);
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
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

// DECOMP_FUNC(0x001d24c8, 96)
// 18 ARM instructions through pop {r4, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001d24c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d24c8");
extern "C" u32 __h18_lift_001d24c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x10u);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x1b5054u;
    r1 = 0x20ec34u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1d2504u) + (0x14u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002df524, 96)
// 15 ARM instructions through pop {pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_002df524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002df524");
extern "C" u32 __h18_lift_002df524(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x4cu);
    r3 = r0;
    _cfg_wr32(sp, r1);
    r2 = r3;
    r1 = (0x2df540u) + (0x20u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    r1 = 0x4474f0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r1 + 0x2b4u), r0);
    sp = (sp) + (0x4cu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128034, 100)
// 21 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00128034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128034");
extern "C" u32 __h18_lift_00128034(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_get_tls();
    r2 = (r0) + (0x60u);
    _cfg_wr32((r0 + 0x5cu), r2);
    r0 = 0x0u;
    r1 = 0x0u;
    r4 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1005b4u;
    _cfg_wr32((r2 + 0x4u), r0);
    r0 = 0x128094u;
    _cfg_wr32((r2 + 0x8u), r0);
    _cfg_wr32(r2, r1);
    _cfg_wr8((r2 + 0xcu), r1);
    _cfg_wr32((r2 + 0x10u), r1);
    _cfg_wr32((r2 + 0x14u), r1);
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((r2 + 0x18u), r1);
    if (!Z) { r0 = __h18_call_0010083c(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x1cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013a56c, 100)
// 12 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0013a56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a56c");
extern "C" u32 __h18_lift_0013a56c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013a598; }
    r1 = r4;
    _cfg_wr8((r5 + 0x2u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4e6f64u;
    return __h18_call_001470e0(r0, r1, r2, r3);
L_0013a598:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109624, 108)
// 22 ARM instructions through pop {r4, r5, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00109624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00109624");
extern "C" u32 __h18_lift_00109624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = 0x4e3f4cu;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r4 = (~(0x0u));
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0x10u), r3);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x14u), r3);
    _cfg_wr32(r1, r12);
    r5 = 0x1181f4u;
    r1 = r0;
    r2 = r3;
    r0 = (0x109668u) + (0x1cu);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r3);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010deec, 112)
// 12 ARM instructions through pop {r3, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0010deec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxCommandList_func_0010deec");
extern "C" u32 __h18_lift_0010deec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x127u;
    r0 = (0x10def8u) + (0x28u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d854, 112)
// 25 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0011d854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d854");
extern "C" u32 __h18_lift_0011d854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465660u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x4656b0u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r0);
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0a0cff9u; }
    if (!Z) { goto L_0011d8a0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r0;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x0u;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
L_0011d8a0:;
    r4 = r0;
    r1 = 0x11d8acu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eb428, 112)
// 22 ARM instructions through pop {pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001eb428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001eb428");
extern "C" u32 __h18_lift_001eb428(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r2 = 0x210640u;
    r0 = 0x4e3f64u;
    r1 = 0x0u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32(r0);
    r3 = 0x0u;
    r2 = r3;
    r0 = (0x1eb45cu) + (0x2cu);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r0 = 0x465108u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001eb478; }
    sp = (sp) + (0xcu);
    lr = _cfg_rd32(sp + 0u);
    sp += 4u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
L_001eb478:;
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f5ec8, 112)
// 21 ARM instructions through pop {r4, r5, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_002f5ec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5ec8");
extern "C" u32 __h18_lift_002f5ec8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002f5f08; }
    r2 = r5;
    r1 = (0x2f5ef8u) + (0x24u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002d8424(r0, r1, r2, r3);
    r4 = r0;
L_002f5f08:;
    r0 = r4;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00131128, 120)
// 29 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00131128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00131128");
extern "C" u32 __h18_lift_00131128(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00131198; }
    r0 = 0xaaaaaaabu;
    r4 = r1;
    r5 = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r2)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r8 = (r0 >> 6u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00131188; }
L_00131158:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    r6 = (r7) + (0x10u);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_001408c0(r0, r1, r2, r3); }
    r2 = (r0) + (0x58u);
    r1 = (r6) + (0x4u);
    r0 = r6;
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    r4 = (r4) + (0x60u);
    if (N != V) { goto L_00131158; }
L_00131188:;
    r0 = 0x1u;
    _cfg_wr32((r7 + 0x20u), r8);
    _cfg_wr8(r7, r0);
    _cfg_wr32((r7 + 0x1cu), r8);
L_00131198:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e257c, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001e257c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e257c");
extern "C" u32 __h18_lift_001e257c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e25a0; }
L_001e2590:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e2590; }
L_001e25a0:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e25c0; }
L_001e25b0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001e25b0; }
L_001e25c0:;
    s[2] = 0x3f000000u;
    s[1] = 0x41b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e25f4, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001e25f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e25f4");
extern "C" u32 __h18_lift_001e25f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e2618; }
L_001e2608:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e2608; }
L_001e2618:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e2638; }
L_001e2628:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001e2628; }
L_001e2638:;
    s[2] = 0x3f000000u;
    s[1] = 0x41340000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282588, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00282588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282588");
extern "C" u32 __h18_lift_00282588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002825ac; }
L_0028259c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0028259c; }
L_002825ac:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002825cc; }
L_002825bc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_002825bc; }
L_002825cc:;
    s[2] = 0x3f000000u;
    s[1] = 0x42b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00334064, 120)
// 25 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00334064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00334064");
extern "C" u32 __h18_lift_00334064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1fdu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = 0x1feu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = 0x1ffu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r0 + 0x74u));
    r0 = (r0) + (r4);
    (void)_cfg_add_f(r0, 0x3e8u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xfffffc19u; }
    if (Z || (N != V)) { goto L_003340c0; }
    (void)_cfg_sub_f(r0, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x3e7u; }
L_003340c0:;
    _cfg_wr16((r1 + 0x74u), r0);
L_003340c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c4c8, 124)
// 30 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0011c4c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c4c8");
extern "C" u32 __h18_lift_0011c4c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r12 = (r3) + (0x2u);
    r0 = (r3) + (0x4u);
    s[0] = 0x3b000000u;
    r4 = (r1) + (0x4u);
    r5 = (r1) + (0x8u);
L_0011c4e8:;
    { u32 _a = r3; u32 _wb = (r3 + 0x6u); r6 = _cfg_rd16s(_a); r3 = _wb; }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    s[1] = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    { u32 _a = r12; u32 _wb = (r12 + 0x6u); r6 = _cfg_rd16s(_a); r12 = _wb; }
    r1 = (r1) + (0xcu);
    s[1] = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    { u32 _a = r0; u32 _wb = (r0 + 0x6u); r6 = _cfg_rd16s(_a); r0 = _wb; }
    r4 = (r4) + (0xcu);
    s[1] = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r5, s[1]);
    r5 = (r5) + (0xcu);
    if (!Z) { goto L_0011c4e8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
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

// DECOMP_FUNC(0x0029c0fc, 124)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc");
extern "C" u32 __h18_lift_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002544e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = (r0 + (r5 << 2u));
    r2 = (~(r1));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (C && !Z) { r1 = (r1) + (r4); }
    if (!C || Z) { r1 = (~(0x0u)); }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (Z) { goto L_0029c150; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (Z) { goto L_0029c15c; }
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z) { goto L_0029c168; }
    (void)_cfg_sub_f(r5, 0x26u, N, Z, C, V);
    if (!Z) { goto L_0029c174; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343c64(r0, r1, r2, r3);
L_0029c150:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343cac(r0, r1, r2, r3);
L_0029c15c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343dd8(r0, r1, r2, r3);
L_0029c168:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343c3c(r0, r1, r2, r3);
L_0029c174:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b740c, 124)
// 27 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c");
extern "C" u32 __h18_lift_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r0 = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { s[2] = 0x47800000u; }
    if (N != V) { goto L_002b7434; }
L_002b7424:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002b7424; }
L_002b7434:;
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    s[3] = 0x0u;
    r1 = 0x407fc0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    r0 = s[2];
    r0 = ((r0) & 0xFFFFu);
    s[2] = r0;
    r0 = (r0) & (0xffu);
    r0 = (r1) + ((r0 << 4u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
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

// DECOMP_FUNC(0x003954cc, 124)
// 27 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_003954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003954cc");
extern "C" u32 __h18_lift_003954cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x70u));
    s[0] = 0x0u;
    s[1] = 0xc3fa0000u;
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x70u), r1);
    r1 = (r0) + (0x74u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = 0x49f91cu;
    _cfg_wr32((r0 + 0x7cu), s[0]);
    r1 = _cfg_rd8((r1 + 0x348u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395534; }
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395534; }
    r1 = (r0) + (0x28u);
    s[2] = 0x3eaaaaabu;
    s[3] = _cfg_rd32((r0 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x60u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    return __h18_call_001e2878(r0, r1, r2, r3);
L_00395534:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00242130, 128)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00242130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00242130");
extern "C" u32 __h18_lift_00242130(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x10u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x2b0u));
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r0 + 0x74u));
    if (C && !Z) { r1 = _cfg_rd32((r4 + 0x2acu)); }
    r0 = 0x0u;
    if (!C || Z) { goto L_002421a8; }
L_0024216c:;
    r12 = (r0) + ((r0 << 1u));
    r12 = (r1) + ((r12 << 5u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { goto L_0024219c; }
    r0 = (r0) + ((r0 << 1u));
    r2 = 0x2u;
    r0 = (r2) + ((r0 << 5u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) + (r1);
    r1 = 0x323232ffu;
    return __h18_call_0029f10c(r0, r1, r2, r3);
L_0024219c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_0024216c; }
L_002421a8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002562e4, 128)
// 30 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002562e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002562e4");
extern "C" u32 __h18_lift_002562e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r5 = (r0) + (0x600u);
    r1 = _cfg_rd16((r5 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00256358; }
    r3 = 0x3u;
    r2 = r4;
    r1 = (~(0x0u));
    r0 = __h18_call_001a7cac(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x4u), r0);
    r0 = 0x2a5u;
    r1 = (r4) - (0x200u);
    r1 = _cfg_sub_f(r1, 0xa3u, N, Z, C, V);
    if (!Z) { goto L_0025633c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = r2;
    r0 = (r0) - (0x43u);
    return __h18_call_002899c4(r0, r1, r2, r3);
L_0025633c:;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00256358; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r0 = 0x263u;
    r1 = r2;
    return __h18_call_002899c4(r0, r1, r2, r3);
L_00256358:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acbd8, 128)
// 28 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8");
extern "C" u32 __h18_lift_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x476634u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002acc40; }
    r0 = 0x476634u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002acc40; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_002acc40:;
    r0 = 0x4efd6cu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb270, 128)
// 28 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270");
extern "C" u32 __h18_lift_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x47235cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb2d8; }
    r0 = 0x47235cu;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb2d8; }
    r3 = 0x4ea470u;
    r1 = 0x0u;
    r0 = (r3) + (0x4u);
    r2 = (r3) + (0x8u);
    _cfg_wr8(r3, r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r3) + (0x10u);
    _cfg_wr32((r3 + 0xcu), r2);
    r2 = (r3) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r3;
    _cfg_wr32((r3 + 0x18u), r2);
    r2 = 0x100000u;
    r1 = 0x1409d0u;
    r0 = r0;
    r0 = 0x47235cu;
    r0 = r0;
L_002bb2d8:;
    r0 = 0x4ea470u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019d84c, 132)
// 17 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0019d84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlAction_func_0019d84c");
extern "C" u32 __h18_lift_0019d84c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x434278u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019d88c; }
    r1 = 0x2f23u;
    r0 = (0x19d86cu) + (0x2cu);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x3c74u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
L_0019d88c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020edb0, 132)
// 31 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0020edb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020edb0");
extern "C" u32 __h18_lift_0020edb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x435d60u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0020ee28; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x10000u, N, Z, C, V);
    _cfg_wr32((r1 + 0x8u), r2);
    if (C) { r2 = 0xffffu; }
    if (C) { _cfg_wr32((r1 + 0x8u), r2); }
    r2 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0020ee18; }
    r3 = (r0) + (0x4000u);
    r3 = (r3) + (0x4a0u);
    { u32 _a = r3; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) & (0x40000u);
    r3 = (r3) & (0x4u);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0020ee18; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r1;
    return __h18_call_00335b84(r0, r1, r2, r3);
L_0020ee18:;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = __h18_call_0022013c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
L_0020ee28:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210074, 132)
// 32 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00210074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00210074");
extern "C" u32 __h18_lift_00210074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x150u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002100f0; }
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x154u));
    r3 = _cfg_rd32((r1 + 0x28u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = r2 + (r0 * r3);
    r4 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002100f0; }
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
L_002100f0:;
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

// DECOMP_FUNC(0x00231ec0, 132)
// 28 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00231ec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231ec0");
extern "C" u32 __h18_lift_00231ec0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x18u));
    s[2] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[4] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    r0 = __h18_call_0024c62c(r0, r1, r2, r3);
    s[2] = 0x43b40000u;
    s[3] = 0x3fb40000u;
    r1 = 0x43b40000u;
    s[1] = s[2];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = s[1];
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2])); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f52c4, 132)
// 30 ARM instructions through pop {r4, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002f52c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f52c4");
extern "C" u32 __h18_lift_002f52c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0xe7e3ffffu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002f52f8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f530c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f5320; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (Z) { r0 = __h18_call_002e13e4(r0, r1, r2, r3); }
    goto L_002f5328;
L_002f52f8:;
    r1 = 0x4651e8u;
    r0 = 0xc8804464u;
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f530c:;
    r0 = r1;
    r0 = __h18_call_002cbee0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f5328;
L_002f5320:;
    r0 = r1;
    r0 = __h18_call_0022033c(r0, r1, r2, r3);
L_002f5328:;
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017fae4, 136)
// 29 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0017fae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0017fae4");
extern "C" u32 __h18_lift_0017fae4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002ee514(r0, r1, r2, r3);
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    r2 = (r4) + (0x400u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r4) + (0x400u);
    _cfg_wr32((sp + 0x8u), s[0]);
    r3 = sp;
    r2 = (r2) + (0x114u);
    r1 = (r1) + (0x108u);
    r0 = r4;
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    s[3] = 0x3fd55555u;
    s[0] = _cfg_rd32((r0 + 0x120u));
    r1 = 0x1u;
    s[2] = 0x46c80000u;
    s[1] = 0x3dcccccdu;
    r0 = r4;
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00241d88(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00223fc4, 136)
// 34 ARM instructions through pop {r4, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_00223fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223fc4");
extern "C" u32 __h18_lift_00223fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!C) { switch (r4) { case 0u: goto L_00224044; case 1u: goto L_00224044; case 2u: goto L_00224044; case 3u: goto L_00224044; case 4u: goto L_00224044; case 5u: goto L_00224044; case 6u: goto L_00224008; case 7u: goto L_00224018; case 8u: goto L_00224028; case 9u: goto L_00224038; default: break; } }
    goto L_00224044;
L_00224008:;
    r0 = _cfg_rd8((r0 + 0x13u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00224048; }
    goto L_00224044;
L_00224018:;
    r0 = _cfg_rd8((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00224048; }
    goto L_00224044;
L_00224028:;
    r0 = _cfg_rd8((r0 + 0x17u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00224048; }
    goto L_00224044;
L_00224038:;
    r0 = _cfg_rd8((r0 + 0x16u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00224048; }
L_00224044:;
    r0 = 0x0u;
L_00224048:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e00c, 136)
// 34 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e00c");
extern "C" u32 __h18_lift_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = (~(0x0u));
    r7 = r5;
L_0027e020:;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r6) + ((r0 << 3u));
    r4 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b0u));
    _cfg_wr32((r4 + 0x4u), r8);
    _cfg_wr32((r4 + 0x24u), r7);
    _cfg_wr32((r4 + 0x8u), r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x1cu), r7);
    if (Z) { goto L_0027e058; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r7);
L_0027e058:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e084; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0027e084:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0027e020; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a17fc, 136)
// 29 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002a17fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a17fc");
extern "C" u32 __h18_lift_002a17fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x40000000u;
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_002a1824; }
    s[3] = s[1];
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_002a1824:;
    s[3] = 0x3f000000u;
    s[4] = 0x43800000u;
    r0 = _cfg_rd8(r0);
    r1 = 0x47354cu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    r1 = s[0];
    r0 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_002a186c; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_002a186c:;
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

// DECOMP_FUNC(0x003e0a18, 136)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_003e0a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0a18");
extern "C" u32 __h18_lift_003e0a18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r4 = r2;
    r1 = 0x60u;
    r0 = r6;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x12u;
    r1 = 0x2u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r4);
    r0 = _cfg_rd32(r5);
    r3 = (sp) + (0xcu);
    r2 = 0x60u;
    r1 = r6;
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = 0xfdc00000u;
    (void)_cfg_sub_f(r1, (r0 << 22u), N, Z, C, V);
    if (Z) { goto L_003e0a8c; }
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810befu; }
    if (!Z) { goto L_003e0a8c; }
L_003e0a8c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230d24, 140)
// 35 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_00230d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230d24");
extern "C" u32 __h18_lift_00230d24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    r0 = (r0) - (0x2u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00230d68; case 1u: goto L_00230d70; case 2u: goto L_00230d78; case 3u: goto L_00230d80; case 4u: goto L_00230d88; case 5u: goto L_00230d90; case 6u: goto L_00230d98; default: break; } }
    goto L_00230da8;
L_00230d68:;
    r0 = _cfg_rd16(r4);
    goto L_00230d9c;
L_00230d70:;
    r0 = _cfg_rd16((r4 + 0x2u));
    goto L_00230d9c;
L_00230d78:;
    r0 = _cfg_rd16((r4 + 0x6u));
    goto L_00230d9c;
L_00230d80:;
    r0 = _cfg_rd16((r4 + 0x8u));
    goto L_00230d9c;
L_00230d88:;
    r0 = _cfg_rd16((r4 + 0xau));
    goto L_00230d9c;
L_00230d90:;
    r0 = _cfg_rd16((r4 + 0xcu));
    goto L_00230d9c;
L_00230d98:;
    r0 = _cfg_rd16((r4 + 0x4u));
L_00230d9c:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00230dac; }
L_00230da8:;
    r0 = 0x0u;
L_00230dac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00297724, 140)
// 32 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00297724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297724");
extern "C" u32 __h18_lift_00297724(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + (0x20u);
    s[0] = 0x0u;
    r1 = (r1) - (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r2 = _cfg_rd8((r1 + r2));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_00297758; case 1u: goto L_00297764; case 2u: goto L_00297770; case 3u: goto L_0029778c; default: break; } }
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00297758:;
    r0 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32((r0 + 0x3cu));
    goto L_00297784;
L_00297764:;
    r0 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32((r0 + 0x3cu));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00297770:;
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x4c4744u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    s[0] = r0;
L_00297784:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0029778c:;
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x4c4d44u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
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

// DECOMP_FUNC(0x00255108, 144)
// 36 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_00255108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255108");
extern "C" u32 __h18_lift_00255108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x2f00u);
    r5 = r0;
    r0 = _cfg_rd16s((r4 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0025512c; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00255198(r0, r1, r2, r3);
L_0025512c:;
    r0 = _cfg_rd16((r4 + 0x1eu));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    _cfg_wr16((r4 + 0x1eu), r0);
    if (N != V) { goto L_00255158; }
    r0 = r5;
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0025516c;
L_00255158:;
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2f00u);
    r0 = _cfg_rd16s((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0025512c; }
L_0025516c:;
    r0 = _cfg_rd16s((r4 + 0x1eu));
    r1 = (r5) + (0x1f00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r5) + ((r0 << 1u)); }
    if (N == V) { r0 = (r0) + (0x2f00u); }
    if (N != V) { r2 = 0x0u; }
    if (N == V) { r0 = _cfg_rd16((r0 + 0x6u)); }
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { _cfg_wr16((r4 + 0x1eu), r2); }
    _cfg_wr16((r1 + 0xc8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a96c, 144)
// 35 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0026a96c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a96c");
extern "C" u32 __h18_lift_0026a96c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x43da28u;
    r5 = _cfg_rd32((r7 + 0x4u));
L_0026a97c:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x34u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026a9d4; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { r0 = __h18_call_002a8a8c(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_0026a9cc; }
    r0 = __h18_call_002a8a8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a8c(r0, r1, r2, r3);
L_0026a9cc:;
    /* nop/hint */
    r0 = __h18_call_002a8a8c(r0, r1, r2, r3);
L_0026a9d4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0026a97c; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r2 = 0x3u;
    r1 = 0x0u;
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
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

// DECOMP_FUNC(0x0028dc54, 144)
// 27 ARM instructions through pop {r4, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_0028dc54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028dc54");
extern "C" u32 __h18_lift_0028dc54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43da28u;
    r0 = _cfg_rd8s((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028dcb0; }
    r0 = 0x12u;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x12u;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r0 = __h18_call_00220880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028dc98; }
    r0 = (0x28dc94u) + (0x30u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
L_0028dc98:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028dcb0; }
    r0 = (0x28dcacu) + (0x28u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
L_0028dcb0:;
    r0 = _cfg_rd8((r4 + 0x1u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r4 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7f04, 144)
// 32 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04");
extern "C" u32 __h18_lift_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x476638u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002a7f7c; }
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7f7c; }
    r0 = 0x4efd9cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476638u;
    r0 = r0;
L_002a7f7c:;
    r0 = 0x4efd9cu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ad5a0, 144)
// 32 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0");
extern "C" u32 __h18_lift_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r2 = 0x47800000u;
    r3 = s[1];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { s[2] = 0x47800000u; }
    if (N != V) { goto L_002ad5c8; }
L_002ad5b8:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { goto L_002ad5b8; }
L_002ad5c8:;
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    s[3] = 0x0u;
    r3 = 0x407fc0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    r2 = s[2];
    r2 = ((r2) & 0xFFFFu);
    s[2] = r2;
    r2 = (r2) & (0xffu);
    r2 = (r3) + ((r2 << 4u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32(r2);
    s[4] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    _cfg_wr32(r0, s[0]);
    _cfg_wr32(r1, s[2]);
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

// DECOMP_FUNC(0x002adbe4, 144)
// 34 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002adbe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adbe4");
extern "C" u32 __h18_lift_002adbe4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x44e650u;
    if (!Z) { r6 = 0x64u; }
    if (Z) { r6 = 0x17cu; }
    r4 = 0x0u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002adc68; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002adc34; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_002adc34; }
    r0 = (r0) & (0xfu);
    r1 = (r0) + (0x1u);
    r0 = r6;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r4 = r0;
L_002adc34:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = (r0) + (r4);
    r1 = (((r0 << 16u)) >= 32u ? 0u : ((r1) << (((r0 << 16u)) & 31u)));
    r1 = (((r1 >> 16u)) >= 32u ? 0u : ((r1) >> (((r1 >> 16u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002adc68; }
    r12 = 0xf4240u;
    r2 = 0x0u;
    r3 = r2;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = r4 + (r2 * r12);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r2 + (r1 * r3);
    return __h18_call_002bb490(r0, r1, r2, r3);
L_002adc68:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ba948, 144)
// 34 ARM instructions through bx lr; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002ba948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba948");
extern "C" u32 __h18_lift_002ba948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r1 = 0x4652a8u;
    r4 = _cfg_rd32(r1);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x4655c0u; }
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_002ba9c8; }
L_002ba970:;
    r3 = 0x0u;
L_002ba974:;
    r12 = (r1) + ((r3 << 4u));
    r5 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_002ba9b0; }
    r5 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_002ba9a0; }
    r5 = _cfg_rd32(r6);
    r7 = _cfg_rd32(r5);
    r7 = (r7) | (0x1u);
    _cfg_wr32(r5, r7);
L_002ba9a0:;
    _cfg_wr32((r12 + 0xcu), r2);
    _cfg_wr32(r12, r2);
    _cfg_wr32((r12 + 0x4u), r2);
    _cfg_wr32((r12 + 0x8u), r2);
L_002ba9b0:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002ba974; }
    r1 = _cfg_rd32((r1 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ba970; }
L_002ba9c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bda1c, 144)
// 21 ARM instructions through pop {r4, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_002bda1c");
extern "C" u32 __h18_lift_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x89u;
    r0 = (0x2bda30u) + (0x40u);
    r0 = r0;
    r1 = r4;
    r0 = 0xb4u;
    r0 = __h18_call_00124afc(r0, r1, r2, r3);
    r3 = 0x402u;
    r2 = 0x0u;
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x34u), r3);
    _cfg_wr8((r0 + 0xacu), r2);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0xb0u), r2);
    _cfg_wr32((r0 + 0x9cu), r1);
    r1 = 0x464d48u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = (r1) & ~(0xffu);
    _cfg_wr32((r0 + 0x38u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033f90c, 144)
// 20 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0033f90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EventSaveData_func_0033f90c");
extern "C" u32 __h18_lift_0033f90c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r4 = r0;
    r5 = 0x44u;
    r1 = 0x79u;
    r0 = (0x33f928u) + (0x34u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r6 = r0;
    r1 = (r4) + (0x100u);
    r2 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r6;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00357b54, 144)
// 33 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00357b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357b54");
extern "C" u32 __h18_lift_00357b54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x10u), r3);
    r3 = (sp) + (0x8u);
    r6 = _cfg_rd32((sp + 0x28u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r5 = (sp) + (0x10u);
    r4 = 0x8u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r1 = _cfg_rd32(r0);
    r3 = r6;
    r4 = _cfg_rd32((r1 + 0x14u));
    if (Z) { goto L_00357bbc; }
    r2 = 0x0u;
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r4)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00357bb4; }
L_00357ba4:;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810befu; }
    if (!Z) { r0 = 0x0u; }
L_00357bb4:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00357bbc:;
    r2 = 0x1u;
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r4)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_00357ba4; }
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    if (!Z && (N == V)) { { u32 _b = r1; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r3); _cfg_wr32(_b + 8u, r5); _cfg_wr32(_b + 12u, r6); _cfg_wr32(_b + 16u, r7); _cfg_wr32(_b + 20u, r8); _cfg_wr32(_b + 24u, r9); _cfg_wr32(_b + 28u, r11); } }
    return r0;
}

// DECOMP_FUNC(0x003e616c, 144)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_003e616c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e616c");
extern "C" u32 __h18_lift_003e616c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e618c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003e618c:;
    r0 = 0x476640u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003e61e4; }
    r0 = 0x476640u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003e61e4; }
    r4 = 0x4efdf4u;
    r5 = 0x7e1u;
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = 0x476640u;
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r5);
    r0 = r0;
L_003e61e4:;
    r0 = 0x4efdf4u;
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

// DECOMP_FUNC(0x003e61fc, 144)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_003e61fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e61fc");
extern "C" u32 __h18_lift_003e61fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e621c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003e621c:;
    r0 = 0x476640u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003e6274; }
    r0 = 0x476640u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003e6274; }
    r4 = 0x4efdf4u;
    r5 = 0x7e1u;
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = 0x476640u;
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r5);
    r0 = r0;
L_003e6274:;
    r0 = 0x4efdf4u;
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

// DECOMP_FUNC(0x001a06d4, 148)
// 23 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_001a06d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecProcess_func_001a06d4");
extern "C" u32 __h18_lift_001a06d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (0x1a06e0u) + (0x54u);
    r1 = 0x281u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x460u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x460u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x43de68u;
    r1 = r5;
    _cfg_wr32(r0, r4);
    r0 = 0x14u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003bc094(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x4u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00257bf0, 148)
// 35 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0");
extern "C" u32 __h18_lift_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dcf0u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x43dcf0u;
    if (!Z) { r2 = 0x0u; }
    if (Z) { r2 = 0x1u; }
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x7f0u);
    _cfg_wr8(r0, r2);
    r0 = 0x17f0u;
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00257c4c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x1u;
    r2 = 0x0u;
    r1 = 0x12u;
    r0 = 0x3u;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_00257c4c:;
    r0 = 0x3u;
    r0 = __h18_call_0028df70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00257c78; }
    r1 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x1u;
    r2 = 0xbu;
    r0 = r1;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_00257c78:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276718, 148)
// 33 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00276718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276718");
extern "C" u32 __h18_lift_00276718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x1b8u);
    r4 = r0;
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276788; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x15eu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00276784; }
    _cfg_wr16((sp + 0x4u), r0);
    r0 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x388u));
    r3 = 0x1b4u;
    r2 = _cfg_rd32(r0);
    r0 = 0x38e4b4u;
    r2 = _cfg_rd32((r2 + 0x384u));
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276790; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276790; }
L_00276784:;
    r0 = 0x0u;
L_00276788:;
    sp = (sp) + (0x1b8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00276790:;
    sp = (sp) + (0x1b8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00292eb0, 148)
// 36 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0");
extern "C" u32 __h18_lift_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44e140u;
    r0 = _cfg_rd8(r6);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r6, r0);
    if (!Z && (N == V)) { goto L_00292f3c; }
    r4 = _cfg_rd32((r6 + 0x4u));
    r5 = (r4) + (0x1200u);
    r0 = _cfg_rd16s((r5 + 0xfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295b9c(r0, r1, r2, r3); }
    r0 = _cfg_rd16s((r5 + 0xfeu));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00292f14; }
    r5 = (r4) + (0x1c00u);
    r5 = (r5) + (0x274u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00292f14; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_00292f14:;
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r7);
    _cfg_wr8(r6, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002f6550(r0, r1, r2, r3);
L_00292f3c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb8e4, 148)
// 36 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4");
extern "C" u32 __h18_lift_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r7 = r2;
    r8 = r1;
    r0 = r1;
    r0 = __h18_call_002b5c40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    if (Z) { goto L_002bb96c; }
    r4 = r0;
    r5 = (sp) + (0x4u);
    r0 = r8;
L_002bb918:;
    { u32 _a = r0; u32 _wb = (r0 + 0x2u); r1 = _cfg_rd16(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x3au, N, Z, C, V);
    if (!Z) { goto L_002bb918; }
    r1 = 0x4u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    r2 = r5;
    r0 = (r0 << 1u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r4);
    r3 = r7;
    r1 = sp;
    r12 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r1 = _cfg_rd32(sp); }
    if (N == V) { _cfg_wr32(r6, r1); }
L_002bb96c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcd00, 148)
// 36 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002bcd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd00");
extern "C" u32 __h18_lift_002bcd00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3154u;
    r0 = 0x0u;
    r3 = r0;
    r12 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32(r1);
L_002bcd20:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r12, r3, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002bcd7c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = r4;
    if (Z || (N != V)) { goto L_002bcd58; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x70u)); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002bcd58; }
L_002bcd48:;
    r1 = _cfg_rd32((r1 + 0x70u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x70u));
    if (!Z) { goto L_002bcd48; }
L_002bcd58:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bcd7c; }
    r1 = _cfg_rd32((r1 + 0x90u));
    r1 = (r1) & (0x2u);
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bcd7c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
L_002bcd7c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002bcd20; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035771c, 148)
// 34 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0035771c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035771c");
extern "C" u32 __h18_lift_0035771c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r12 = _cfg_rd32((sp + 0x18u));
    if (!Z) { r0 = 0x8a01bf9u; }
    r6 = r2;
    if (!Z) { goto L_00357788; }
    r0 = (r5 << 20u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0xe0e01bf1u; }
    if (!Z) { goto L_00357788; }
    r0 = (r6 << 20u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0xe0e01bf2u; }
    if (!Z) { goto L_00357788; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_0015f748(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00357788; }
    r2 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x14u), r2);
    r4 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
L_00357788:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035779c; }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c5468(r0, r1, r2, r3);
L_0035779c:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015712c, 152)
// 31 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0015712c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015712c");
extern "C" u32 __h18_lift_0015712c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3e0ade7fu;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_0015716c; }
    s[1] = s[0];
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00157164; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0015716c; }
L_00157164:;
    r0 = 0x50u;
L_00157168:;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0015716c:;
    r1 = 0x3f666666u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3e80u; }
    if (Z || (N != V)) { goto L_00157168; }
    r1 = 0x411a18u;
    s[1] = 0x3e0ade7fu;
    s[2] = 0x41efffffu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r1) + ((r0 << 1u));
    r0 = _cfg_rd16(r0);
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

// DECOMP_FUNC(0x002ac4b8, 152)
// 38 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_002ac4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac4b8");
extern "C" u32 __h18_lift_002ac4b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = __h18_call_00151304(r0, r1, r2, r3);
    r7 = r0;
    r8 = 0x0u;
L_002ac4d0:;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac54c; }
    r5 = _cfg_rd32((r6 + 0xcu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x14u), r8); }
    r0 = _cfg_rd8((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r5) + (0xcu); }
    if (Z) { goto L_002ac524; }
L_002ac4f8:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_002ac524; }
    r4 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac4f8; }
    r2 = _cfg_rd32((r4 + 0x14u));
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_002ac4f8;
L_002ac524:;
    r1 = _cfg_rd32((r5 + 0xcu));
    r2 = (r5) + (0xcu);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002acb8c(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r6) + (0x4u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002ac4d0;
L_002ac54c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aefc8, 152)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002aefc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aefc8");
extern "C" u32 __h18_lift_002aefc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r4 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = s[0];
    s[18] = s[1];
    s[16] = 0x0u;
    r5 = r1;
    if (C) { goto L_002af03c; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002af03c; }
    r0 = 0x409430u;
    r1 = 0x464a70u;
    s[2] = s[16];
    s[1] = s[18];
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r1 = _cfg_rd32((r1 + 0xcu));
    s[0] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = r5;
    s[6] = s[2];
    s[3] = s[2];
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[7] = 0x3f800000u;
    s[5] = 0x41500000u;
    s[4] = 0x41200000u;
    return __h18_call_002b2d6c(r0, r1, r2, r3);
L_002af03c:;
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

// DECOMP_FUNC(0x0022fd54, 156)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fd54");
extern "C" u32 __h18_lift_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x860u));
    r1 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r1);
    r0 = (r4) + ((r0 << 2u));
    r5 = (r0) + (0x880u);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x28u);
    r1 = r5;
    r6 = r0;
    r0 = __h18_call_00230ae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x85cu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002335a4(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002334d8(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002334d8(r0, r1, r2, r3);
    r4 = 0x0u;
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022fde8; }
    r0 = r6;
    r0 = __h18_call_00233584(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_00233538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_0022fde8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a337c, 156)
// 35 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c");
extern "C" u32 __h18_lift_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = s[0];
    r1 = (r0 << 1u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x7fu);
    (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V);
    if (N == V) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[1] = 0x7149f2cau;
    s[2] = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    if (N == V) { goto L_002a33cc; }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002a3400; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_002a3400; }
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    if (!Z) { r0 = 0xbf800000u; }
    goto L_002a3400;
L_002a33cc:;
    r2 = 0x7fffffu;
    r2 = ((r1) >= 32u ? 0u : ((r2) >> ((r1) & 31u)));
    _cfg_logic_f((r0) & (r2), N, Z);
    if (Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002a3400; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a33fc; }
    r3 = 0x800000u;
    r1 = ((r1) >= 32u ? 0u : ((r3) >> ((r1) & 31u)));
    r0 = (r0) + (r1);
L_002a33fc:;
    r0 = (r0) & ~(r2);
L_002a3400:;
    s[0] = r0;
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

// DECOMP_FUNC(0x002b288c, 156)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_002b288c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b288c");
extern "C" u32 __h18_lift_002b288c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r0; _cfg_logic_f(r2, N, Z);
    r0 = _cfg_rd32((r1 + 0x18u));
    r4 = r1;
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    r5 = r0;
    if (Z) { goto L_002b2908; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r3 = 0x0u;
    r12 = (r1) | (r0); _cfg_logic_f(r12, N, Z);
    if (Z) { _cfg_wr32(r2, r3); }
    if (Z) { _cfg_wr32((r2 + 0x4u), r3); }
    if (Z) { goto L_002b28e0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x18u), r0); }
    if (Z) { _cfg_wr32((r0 + 0x14u), r3); }
    if (Z) { _cfg_wr32(r2, r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x14u), r1); }
    if (Z) { _cfg_wr32((r1 + 0x18u), r3); }
    if (Z) { _cfg_wr32((r2 + 0x4u), r1); }
L_002b28e0:;
    r0 = _cfg_rd32(r2);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2904; }
L_002b28f0:;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b28f0; }
L_002b2904:;
    _cfg_wr32((r2 + 0x8u), r1);
L_002b2908:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105e9c, 160)
// 33 ARM instructions through pop {r4, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00105e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105e9c");
extern "C" u32 __h18_lift_00105e9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00105f1c; }
    r0 = 0x0u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000000u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000002u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000001u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    s[0] = 0x43480000u;
    r0 = __h18_call_0010e580(r0, r1, r2, r3);
    s[0] = 0x44480000u;
    r0 = __h18_call_0010e8c4(r0, r1, r2, r3);
    s[0] = 0x437a0000u;
    r0 = __h18_call_0010ed98(r0, r1, r2, r3);
    r0 = 0x44e0b0u;
    r0 = _cfg_rd8((r0 + 0x1u));
    r0 = __h18_call_0011a244(r0, r1, r2, r3);
    r0 = 0x4c5404u;
    r1 = 0x80u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return __h18_call_002c583c(r0, r1, r2, r3);
L_00105f1c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d44c, 160)
// 38 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0015d44c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d44c");
extern "C" u32 __h18_lift_0015d44c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x8u);
    r7 = r0;
    sp = (sp) - (0x14u);
    r4 = r2;
    r5 = r3;
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r3 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((sp + 0x8u), r0);
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r4 << 22u), N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_0015d4d0; }
    r0 = _cfg_rd32(r7);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x19" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x19u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1319u;
    r1 = r0;
    r0 = _cfg_rd8((r0 + r7));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r1 + r7), r0);
L_0015d4d0:;
    r0 = r6;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd038, 160)
// 35 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001dd038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd038");
extern "C" u32 __h18_lift_001dd038(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = s[0];
    s[2] = 0x3f800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    (void)_cfg_sub_f(r12, 0x3f800000u, N, Z, C, V);
    r12 = 0x43e278u;
    if (N != V) { s[0] = s[2]; }
    s[3] = 0x43c80000u;
    s[4] = 0x43700000u;
    r4 = _cfg_rd32(r12);
    r12 = s[1];
    s[6] = 0x0u;
    r5 = 0x1u;
    (void)_cfg_sub_f(r12, 0x3f800000u, N, Z, C, V);
    if (N != V) { s[1] = s[2]; }
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    r12 = (r4) + (0xc00u);
    s[5] = _cfg_u32((-_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((r12 + 0x298u), s[2]);
    _cfg_wr32((r12 + 0x29cu), s[0]);
    _cfg_wr32((r12 + 0x2a0u), s[2]);
    _cfg_wr32((r12 + 0x2a4u), s[0]);
    _cfg_wr32((r12 + 0x2a8u), s[5]);
    _cfg_wr32((r12 + 0x2acu), s[5]);
    _cfg_wr32((r12 + 0x2b0u), s[1]);
    _cfg_wr32((r12 + 0x2b4u), s[1]);
    _cfg_wr32((r4 + 0xec0u), r1);
    _cfg_wr32((r12 + 0x2c4u), s[6]);
    _cfg_wr8((r4 + 0xeccu), r2);
    _cfg_wr32((r4 + 0xec8u), r0);
    _cfg_wr32((r4 + 0xe90u), r3);
    _cfg_wr8((r4 + 0xe8du), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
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

// DECOMP_FUNC(0x002310d8, 160)
// 40 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_002310d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002310d8");
extern "C" u32 __h18_lift_002310d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd16(r0);
    r0 = r5;
    r0 = __h18_call_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00231170; case 1u: goto L_00231124; case 2u: goto L_00231138; case 3u: goto L_00231138; case 4u: goto L_00231138; case 5u: goto L_00231138; case 6u: goto L_00231138; case 7u: goto L_00231138; case 8u: goto L_00231138; case 9u: goto L_0023114c; case 10u: goto L_00231160; default: break; } }
    goto L_00231170;
L_00231124:;
    r0 = r5;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd8((r0 + 0x6fu)); }
    goto L_00231170;
L_00231138:;
    r0 = r5;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16((r0 + 0x98u)); }
    goto L_00231170;
L_0023114c:;
    r0 = r5;
    r0 = __h18_call_00256a50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16((r0 + 0x26u)); }
    goto L_00231170;
L_00231160:;
    r0 = r5;
    r0 = __h18_call_0022e58c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16((r0 + 0x28u)); }
L_00231170:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00240578, 160)
// 24 ARM instructions through pop {r4, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_00240578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00240578");
extern "C" u32 __h18_lift_00240578(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x80u);
    r4 = r0;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002405b0; }
    r2 = (0x2405a4u) + (0x34u);
    r1 = 0x80u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00252539u)(r0, r1, r2, r3);
    goto L_002405cc;
L_002405b0:;
    r3 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002405cc; }
    r2 = (0x2405c4u) + (0x34u);
    r1 = 0x80u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00252539u)(r0, r1, r2, r3);
L_002405cc:;
    r0 = sp;
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00250aac, 160)
// 33 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00250aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250aac");
extern "C" u32 __h18_lift_00250aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    r3 = 0x0u;
    r2 = (0x250abcu) + (0x74u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (N != V) { goto L_00250b10; }
    r12 = 0x66666667u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r0))); r4 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r4 = _cfg_asr32(r12, 2u);
    r12 = (r4) - (_cfg_asr32(r12, 31u));
    r4 = (r2) + ((r12 << 1u));
    r12 = (0x0u) - (r12);
    r5 = _cfg_rd8(r4);
    r12 = (r12) + ((r12 << 2u));
    _cfg_wr8(r1, r5);
    r4 = _cfg_rd8((r4 + 0x1u));
    r0 = (r0) + ((r12 << 1u));
    r0 = (r2) + ((r0 << 1u));
    _cfg_wr8((r1 + 0x1u), r4);
    r2 = _cfg_rd8(r0);
    _cfg_wr8((r1 + 0x2u), r2);
    r0 = _cfg_rd8((r0 + 0x1u));
    _cfg_wr8((r1 + 0x3u), r0);
    _cfg_wr8((r1 + 0x4u), r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00250b10:;
    r0 = (r2) + ((r0 << 1u));
    r2 = _cfg_rd8(r0);
    _cfg_wr8(r1, r2);
    r0 = _cfg_rd8((r0 + 0x1u));
    _cfg_wr8((r1 + 0x1u), r0);
    _cfg_wr8((r1 + 0x2u), r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    if (!N) { r4 = (r2) + ((r2 << 31u)); }
    if (!N) { r5 = (r2) + (0x80000020u); }
    if (!N) { _cfg_wr32(r2, r5); r2 = (r2 + 0x382u); }
    if (!N) { _cfg_wr32(r2, r5); r2 = (r2 + (r2 << 11u)); }
    if (!N) { { u32 _b = r2; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r7); _cfg_wr32(_b + 8u, r8); _cfg_wr32(_b + 12u, r9); _cfg_wr32(_b + 16u, r10); _cfg_wr32(_b + 20u, r12); _cfg_wr32(_b + 24u, lr); } }
    if (Z) { r0 = (r0) & (r0); }
    return r0;
}

// DECOMP_FUNC(0x0027d77c, 160)
// 27 ARM instructions through pop {r4, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d77c");
extern "C" u32 __h18_lift_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x448c58u;
    sp = (sp) - (0x40u);
    r1 = 0x80u;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r3 = r0;
    _cfg_wr32((r4 + 0x8u), r1);
    if (N != V) { goto L_0027d7c0; }
    r2 = (r3) - (0x64u);
    r1 = (0x27d7a8u) + (0x44u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0027d7c0:;
    r2 = r3;
    r1 = (0x27d7ccu) + (0x38u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acc98, 160)
// 40 ARM instructions through pop {r3, r4, r5, r6, r7, r8, sb, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_002acc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acc98");
extern "C" u32 __h18_lift_002acc98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = 0x0u;
    r8 = r1;
    r0 = _cfg_rd32(r0);
    r4 = r6;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (!Z && (N == V)) { r7 = r2; }
    if (Z || (N != V)) { goto L_002acd30; }
L_002accc4:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002accf4; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r9; }
    if (!Z) { r0 = (r0) + (r1); }
L_002accf4:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    r3 = sp;
    r1 = r8;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r2 = r7;
    if (Z) { r0 = r3; }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_00131350(r0, r1, r2, r3); }
    r6 = (r6) | (r0);
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002accc4; }
L_002acd30:;
    r0 = r6;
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

// DECOMP_FUNC(0x002bc014, 160)
// 36 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002bc014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc014");
extern "C" u32 __h18_lift_002bc014(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x476638u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bc090; }
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bc090; }
    r0 = 0x4efd9cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476638u;
    r0 = r0;
L_002bc090:;
    r1 = 0x4efd9cu;
    r0 = r4;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299410, 164)
// 40 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00299410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299410");
extern "C" u32 __h18_lift_00299410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = 0x43da90u;
    r6 = _cfg_rd32(r0);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = (r6) + (0xe00u);
    r9 = (~(0x0u));
    _cfg_wr16((r0 + 0x2u), r9);
    _cfg_wr16((r0 + 0x4u), r9);
    _cfg_wr16((r0 + 0x6u), r9);
    _cfg_wr16((r0 + 0x8u), r9);
    _cfg_wr16((r0 + 0xau), r9);
    r4 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00299494; }
L_00299460:;
    r0 = (r6) + ((r4 << 1u));
    r5 = (r0) + (0xe00u);
    r0 = _cfg_rd16s((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029947c; }
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0xcu), r9);
L_0029947c:;
    r4 = (r4) + (0x1u);
    r0 = r8;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00299460; }
L_00299494:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002994ac; }
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    /* nop/hint */
    return __h18_call_002b9008(r0, r1, r2, r3);
L_002994ac:;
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

// DECOMP_FUNC(0x002fdf00, 164)
// 26 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_002fdf00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_002fdf00");
extern "C" u32 __h18_lift_002fdf00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r1;
    r1 = 0x478000u;
    r2 = (r0) + ((r0 << 3u));
    r0 = (r2) + ((r0 << 5u));
    r5 = (r1) + ((r0 << 3u));
    if (Z || (N != V)) { goto L_002fdf60; }
    r1 = 0xbdu;
    r0 = (0x2fdf2cu) + (0x40u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = 0x348u;
    r1 = 0x100u;
    r6 = (r4) * (r0);
    r2 = 0x0u;
    r0 = r1;
    r3 = r6;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    _cfg_wr32((r5 + 0x24u), r0);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_002fdf60:;
    _cfg_wr32((r5 + 0x20u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00309db8, 164)
// 26 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_00309db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_00309db8");
extern "C" u32 __h18_lift_00309db8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x38u;
    r0 = (0x309dc8u) + (0x58u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = r4;
    _cfg_wr8((r4 + 0xcu), r2);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031bc38, 164)
// 26 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_0031bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_0031bc38");
extern "C" u32 __h18_lift_0031bc38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r1;
    r1 = 0x478000u;
    r2 = (r0) + ((r0 << 3u));
    r0 = (r2) + ((r0 << 5u));
    r5 = (r1) + ((r0 << 3u));
    if (Z || (N != V)) { goto L_0031bc98; }
    r1 = 0xd5u;
    r0 = (0x31bc64u) + (0x40u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = (r4) + ((r4 << 2u));
    r1 = 0x100u;
    r6 = (((r0 << 2u)) >= 32u ? 0u : ((r6) << (((r0 << 2u)) & 31u)));
    r3 = r6;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    _cfg_wr32((r5 + 0x13cu), r0);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_0031bc98:;
    _cfg_wr32((r5 + 0x28u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011a244, 168)
// 37 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011a244");
extern "C" u32 __h18_lift_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4e26ecu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011a2d0; }
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (C && !Z) { r1 = 0x40u; }
    _cfg_wr8((r5 + 0xa49u), r0);
    if (C && !Z) { _cfg_wr8((r5 + 0xa49u), r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[16] = 0x0u; }
    if (Z) { goto L_0011a2a4; }
    r0 = _cfg_rd8((r5 + 0xa49u));
    s[3] = 0x42800000u;
    s[0] = 0x3f800000u;
    s[1] = r0;
    s[2] = 0x3c810204u;
    s[16] = s[0];
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = s[0]; }
L_0011a2a4:;
    r4 = 0x0u;
L_0011a2a8:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x87cu));
    s[0] = s[16];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_002bcd94(r0, r1, r2, r3); }
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_0011a2a8; }
L_0011a2d0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024bc58, 168)
// 41 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bc58");
extern "C" u32 __h18_lift_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r2 = _cfg_rd32(r0);
    r4 = 0x4e494246u;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0024bcf4; }
    r3 = (r0) + (0xcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    r2 = 0x0u;
    if (!Z) { (void)_cfg_sub_f(r12, r1, N, Z, C, V); }
    if (!C || Z) { goto L_0024bcf0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_0024bcd4; }
    r3 = (r3) - (0x4u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r2 = _cfg_rd32((r3 + 0x4u)); r3 = (r3 + 0x4u); }
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    r12 = 0x0u;
    if (Z) { goto L_0024bcd0; }
L_0024bcb4:;
    r5 = (r3) + (0x4u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x8u);
    r2 = (r2) + (r5);
    r12 = (r12) + (r6);
    if (!Z) { goto L_0024bcb4; }
L_0024bcd0:;
    r2 = (r2) + (r12);
L_0024bcd4:;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024bcec; }
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r1 = 0x0u; }
L_0024bcec:;
    r2 = (r2) + (r1);
L_0024bcf0:;
    r0 = (r0) + (r2);
L_0024bcf4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002637b4, 168)
// 42 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4");
extern "C" u32 __h18_lift_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002637f4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
L_002637f4:;
    r5 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00263828; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_00263828:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a409c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x14u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00291a5c, 168)
// 41 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c");
extern "C" u32 __h18_lift_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43da28u;
    r0 = _cfg_rd8(r6);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r6, r0);
    if (!Z && (N == V)) { goto L_00291afc; }
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x558u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r5 + 0x558u), r7);
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00291ad4; }
L_00291aa0:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x34u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd8((r0 + 0x494u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a8a8c(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00291aa0; }
L_00291ad4:;
    r0 = _cfg_rd32((r5 + 0x560u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r7);
    _cfg_wr8(r6, r7);
L_00291afc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ad630, 168)
// 38 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad630");
extern "C" u32 __h18_lift_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471b78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002ad6c0; }
    r0 = 0x471b78u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ad6c0; }
    r0 = 0x4e8518u;
    r1 = 0x0u;
    r2 = r1;
    r3 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr8((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr8((r0 + 0x1cu), r3);
    r1 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x34u), r2);
    r3 = (~(0x0u));
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0x44u), r2);
    _cfg_wr32((r0 + 0x48u), r2);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr8((r0 + 0xcu), r2);
    _cfg_wr8((r0 + 0xeu), r2);
    _cfg_wr8((r0 + 0x8u), r2);
    _cfg_wr8((r0 + 0x30u), r2);
    r2 = 0x100000u;
    r1 = 0x14fbe8u;
    r0 = r0;
    r0 = 0x471b78u;
    r0 = r0;
L_002ad6c0:;
    r0 = 0x4e8518u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b6ecc, 168)
// 36 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002b6ecc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b6ecc");
extern "C" u32 __h18_lift_002b6ecc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r5 = r2;
    r6 = r3;
    r4 = 0x0u;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002b6f10; case 1u: goto L_002b6f18; case 2u: goto L_002b6f20; case 3u: goto L_002b6f28; case 4u: goto L_002b6f30; case 5u: goto L_002b6f38; default: break; } }
    goto L_002b6f3c;
L_002b6f10:;
    r4 = 0x411u;
    goto L_002b6f3c;
L_002b6f18:;
    r4 = 0x412u;
    goto L_002b6f3c;
L_002b6f20:;
    r4 = 0x413u;
    goto L_002b6f3c;
L_002b6f28:;
    r4 = 0x414u;
    goto L_002b6f3c;
L_002b6f30:;
    r4 = 0x415u;
    goto L_002b6f3c;
L_002b6f38:;
    r4 = 0x416u;
L_002b6f3c:;
    r3 = r7;
    r1 = 0x13u;
    r2 = r4;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bd688, 168)
// 41 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd688");
extern "C" u32 __h18_lift_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32(r1);
    r0 = 0x44e8b0u;
    r4 = 0x0u;
    r1 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_002bd6e8; }
    if (!Z && (N == V)) { goto L_002bd6c0; }
    (void)_cfg_sub_f(r1, 0x20000002u, N, Z, C, V);
    if (Z) { goto L_002bd708; }
    (void)_cfg_sub_f(r1, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_002bd724; }
    goto L_002bd6f8;
L_002bd6c0:;
    r1 = (r1) - (0x10u);
    r1 = _cfg_sub_f(r1, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_002bd6d8; }
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (!Z) { goto L_002bd724; }
    goto L_002bd718;
L_002bd6d8:;
    r1 = _cfg_rd32(r0);
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002bd724;
L_002bd6e8:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002bd724;
L_002bd6f8:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002bd724;
L_002bd708:;
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002bd724;
L_002bd718:;
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002bd724:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fc16c, 168)
// 30 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 48 bytes.
extern "C" u32 __h18_lift_002fc16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fc16c");
extern "C" u32 __h18_lift_002fc16c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x4640e8u;
    sp = (sp) - (0x104u);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x4d96f0u; }
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_002fc1dc; }
L_002fc18c:;
    r2 = (r4) + (0x1u);
    r1 = (0x2fc198u) + (0x54u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_0028cabc(r0, r1, r2, r3);
    _cfg_wr32((r6 + (r4 << 2u)), r0);
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x16u, N, Z, C, V);
    if (N != V) { goto L_002fc18c; }
    r0 = 0x1u;
    _cfg_wr8(r7, r0);
L_002fc1dc:;
    sp = (sp) + (0x104u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a4dc, 172)
// 40 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0010a4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0010a4dc");
extern "C" u32 __h18_lift_0010a4dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x4e31a0u;
    r0 = 0x0u;
    r2 = 0x80u;
    r1 = (r12) - (0x4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
L_0010a4f0:;
    r4 = (r0) - (0x40u);
    r3 = (r0) - (0x3fu);
    r4 = (r4 << 16u);
    _cfg_wr32((r1 + 0x4u), r4);
    r1 = (r1 + 0x4u);
    r3 = (r3 << 16u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x2u);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0010a4f0; }
    r1 = 0x4e35a0u;
    s[1] = 0x3b808081u;
    r2 = 0x0u;
    r3 = 0x100u;
L_0010a524:;
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = s[0];
    r4 = (r0) & ~(0x80000000u); _cfg_logic_f(r4, N, Z);
    if (Z) { r0 = (r0 >> 31u); }
    if (Z) { r0 = (r0 << 23u); }
    if (Z) { goto L_0010a564; }
    r5 = (r0 << 1u);
    r4 = (r0 << 9u);
    r5 = (r5 >> 24u);
    r0 = (r0 >> 31u);
    r5 = _cfg_rd32((r12 + (r5 << 2u)));
    r4 = (r4 >> 16u);
    r0 = (r4) | ((r0 << 23u));
    r0 = (r0) | (r5);
L_0010a564:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0010a524; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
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

// DECOMP_FUNC(0x00158e9c, 172)
// 39 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00158e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158e9c");
extern "C" u32 __h18_lift_00158e9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[0] = 0x0u;
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00158f34; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_00158f34; }
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[2] = 0x43000000u;
    r2 = 0x41499cu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd8s((r2 + r1)); }
    if (N != V) { goto L_00158f10; }
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (N != V) { r1 = (0x40u) - (r1); }
    if (N != V) { r1 = _cfg_rd8s((r2 + r1)); }
    if (N != V) { goto L_00158f10; }
    (void)_cfg_sub_f(r1, 0x60u, N, Z, C, V);
    if (N != V) { r1 = (r1) + (r2); }
    if (N != V) { r1 = _cfg_rd8((r1 - 0x40u)); }
    if (N == V) { r1 = (0x80u) - (r1); }
    if (N == V) { r1 = _cfg_rd8((r2 + r1)); }
    r1 = (0x0u) - (r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
L_00158f10:;
    s[0] = r1;
    s[2] = 0x3c010204u;
    r0 = _cfg_rd8((r0 + 0xcu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[2] = r0;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
L_00158f34:;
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

// DECOMP_FUNC(0x0021ec00, 172)
// 42 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0021ec00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021ec00");
extern "C" u32 __h18_lift_0021ec00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x435d48u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec80; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec34; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_0021ec34:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec48; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r6);
L_0021ec48:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec5c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
L_0021ec5c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec70; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_0021ec70:;
    _cfg_wr32(r4, r6);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_0021ec80:;
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021eca4; }
    r0 = _cfg_rd32((r5 + 0x50u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0021eca4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_0024f6fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f6fc"); // 0x0024f6fc
extern "C" u32 __h18_call_0024f734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f734"); // 0x0024f734
extern "C" u32 __h18_call_00396d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396d24"); // 0x00396d24
extern "C" u32 __h18_call_003968d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003968d4"); // 0x003968d4
// DECOMP_FUNC(0x00266704, 172)
extern "C" u32 __h18_lift_00266704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266704");
extern "C" u32 __h18_lift_00266704(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002667ac; }
    r0 = 0x0u;
    _cfg_wr16((r5 + 0xa0u), r0);
    r0 = __h18_call_0024f6fc(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00266784; }
L_00266730:;
    r0 = r4;
    r0 = __h18_call_0024f734(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00266778; }
    r2 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00266778; }
    r0 = _cfg_rd8s((r0 + 0x1u));
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00266778; }
    r0 = _cfg_rd16((r5 + 0xa0u));
    r0 = (r5) + ((r0 << 1u));
    _cfg_wr16((r0 + 0xa2u), r4);
    r0 = _cfg_rd16((r5 + 0xa0u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xa0u), r0);
L_00266778:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00266730; }
L_00266784:;
    r4 = 0x0u;
L_00266788:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00396d24(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00266788; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003968d4(r0, r1, r2, r3);
L_002667ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00220184, 176)
// 44 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_00220184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00220184");
extern "C" u32 __h18_lift_00220184(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r5) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_0022021c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00220210; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_00220210:;
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022021c:;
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
}

// DECOMP_FUNC(0x00227220, 176)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00227220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00227220");
extern "C" u32 __h18_lift_00227220(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3000u);
    r5 = 0x0u;
    _cfg_wr16((r4 + 0x3au), r5);
    _cfg_wr16((r4 + 0x3cu), r5);
    _cfg_wr16((r4 + 0x3eu), r5);
    _cfg_wr8((r4 + 0x40u), r5);
    _cfg_wr8((r4 + 0x41u), r5);
    _cfg_wr16((r4 + 0x46u), r5);
    r1 = (r0) + (0x3000u);
    _cfg_wr16((r4 + 0x42u), r5);
    _cfg_wr16((r4 + 0x44u), r5);
    s[0] = 0x0u;
    r1 = (r1) + (0x60u);
    _cfg_wr32((r4 + 0x50u), r5);
    r0 = (r0) + (0x3000u);
    _cfg_wr32((r4 + 0x54u), r5);
    _cfg_wr32((r1 + 0x4u), s[0]);
    r0 = (r0) + (0x68u);
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32(r0, s[0]);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) & ~(0x7000u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002272a0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4cu), r5);
L_002272a0:;
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002272b4; }
    r0 = __h18_call_0024df10(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x58u), r5);
L_002272b4:;
    r0 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002272c8; }
    r0 = __h18_call_0024df10(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r5);
L_002272c8:;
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

// DECOMP_FUNC(0x0025722c, 176)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0025722c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effP2A_func_0025722c");
extern "C" u32 __h18_lift_0025722c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r4 = _cfg_rd32(r0);
    r1 = 0x18u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + ((r0 << 2u));
    r5 = (r1) + ((r0 << 2u));
    r1 = 0x96u;
    r0 = (0x257260u) + (0x48u);
    r0 = r0;
    r6 = 0x1u;
    r0 = 0x10u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x18u);
    _cfg_wr32((r0 + 0x10u), r1);
    r5 = r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r4);
    r0 = __h18_call_001d21a0(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x14u), r6);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026d810, 176)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810");
extern "C" u32 __h18_lift_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d8b8; }
    r0 = _cfg_rd8((r5 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0026d87c; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0026d87c; }
L_0026d840:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x7u;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0026d840; }
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = (r0) + (0xc8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_0026d87c:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0026d8a0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0029ccf8(r0, r1, r2, r3); }
L_0026d8a0:;
    r0 = 0x1u;
    r0 = __h18_call_0026d8c0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    r0 = 0x15u;
    return __h18_call_002935ec(r0, r1, r2, r3);
L_0026d8b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a80e0, 176)
// 42 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002a80e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a80e0");
extern "C" u32 __h18_lift_002a80e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r7 = 0x44e3b0u;
    r4 = r0;
    r6 = _cfg_rd8s(r7);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x0u; }
    if (!Z) { _cfg_wr8(r7, r5); }
    if (Z) { goto L_002a8118; }
    r0 = 0x3u;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = r8;
    r0 = __h18_call_002c14b8(r0, r1, r2, r3);
L_002a8118:;
    r8 = (sp) + (0x8u);
L_002a811c:;
    r2 = 0x0u;
    r0 = r4;
    r3 = (sp) + (0xcu);
    r1 = r2;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_0014fe08(r0, r1, r2, r3);
    r2 = _cfg_rd8s((sp + 0xcu));
    r1 = _cfg_rd8s((sp + 0x8u));
    r0 = (r0) & (r2);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_002a8168; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a8180; }
    r0 = 0x1u;
    _cfg_wr8(r7, r0);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c0efc(r0, r1, r2, r3);
L_002a8168:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a811c;
L_002a8180:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aca14, 176)
// 43 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002aca14(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_002aca14");
extern "C" u32 __h18_lift_002aca14(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x20u));
    r6 = r2;
    r7 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002acaa0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002aca74; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0xe0e046bdu; }
    if (!Z) { goto L_002acab8; }
    r0 = _cfg_rd32(r8);
    r1 = (r0) & ~(0x1u);
    r0 = sp;
    r0 = __h18_call_002a88b0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002aca84; }
    r4 = _cfg_rd32((sp + 0x4u));
    r5 = _cfg_rd32(sp);
    _cfg_wr32((r8 + 0x10u), r4);
    _cfg_wr32((r8 + 0xcu), r5);
    goto L_002aca90;
L_002aca74:;
    { u32 _a = (r8 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = _cfg_add_f(r6, r0, N, Z, C, V);
    r7 = (r1) + (r3) + (C ? 1u : 0u);
    goto L_002acaa0;
L_002aca84:;
    r1 = 0x0u;
    _cfg_wr32((r8 + 0xcu), r1);
    _cfg_wr32((r8 + 0x10u), r1);
L_002aca90:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_002acab8; }
    r6 = _cfg_add_f(r6, r5, N, Z, C, V);
    r7 = (r7) + (r4) + (C ? 1u : 0u);
L_002acaa0:;
    sp = (sp) + (0x8u);
    r2 = r6;
    r3 = r7;
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00146458(r0, r1, r2, r3);
L_002acab8:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb360, 176)
// 39 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360");
extern "C" u32 __h18_lift_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x47236cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb3f4; }
    r0 = 0x47236cu;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb3f4; }
    r0 = 0x4ea6d0u;
    r1 = 0x144294u;
    r3 = 0x3u;
    r2 = 0xcu;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r3 = 0x0u;
    r12 = r0;
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr8((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    r0 = (r0 + 0x2cu);
    r0 = (r0) + (0x4u);
    r4 = (~(0x0u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r12 + 0x3cu), r3);
    _cfg_wr16((r12 + 0x40u), r3);
    _cfg_wr32((r12 + 0x44u), r3);
    _cfg_wr16((r12 + 0x48u), r3);
    _cfg_wr32((r12 + 0x4cu), r3);
    r2 = (r12) + (0x50u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r12 + 0x64u), r3);
    _cfg_wr32((r12 + 0x68u), r3);
    r2 = 0x100000u;
    r1 = 0x140190u;
    r0 = r12;
    r0 = r0;
    r0 = 0x47236cu;
    r0 = r0;
L_002bb3f4:;
    r0 = 0x4ea6d0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001df5d4, 180)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001df5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001df5d4");
extern "C" u32 __h18_lift_001df5d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x43dd68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df668; }
    r0 = 0x95c8u;
    s[16] = 0x43f00000u;
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00210030(r0, r1, r2, r3);
    r0 = 0x95ccu;
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00210030(r0, r1, r2, r3);
    r0 = 0x95d0u;
    s[2] = s[16];
    r0 = _cfg_rd32((r0 + r4));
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
    r1 = 0x1u;
    r2 = 0x1e0u;
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = 0x95dcu;
    _cfg_wr32((r5 + 0x38u), s[0]);
    _cfg_wr8((r5 + 0x58u), r1);
    _cfg_wr32((r0 + r4), r2);
    r4 = (r4) + (0x9400u);
    r4 = (r4) + (0x1d8u);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r4, r0);
L_001df668:;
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

// DECOMP_FUNC(0x0020eb58, 180)
// 45 ARM instructions through bx lr; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0020eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020eb58");
extern "C" u32 __h18_lift_0020eb58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x432fe0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020eb78; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_0020eb78:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020ee34, 180)
// 44 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0020ee34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020ee34");
extern "C" u32 __h18_lift_0020ee34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x435d78u;
    r5 = r0;
    r4 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020eebc; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020eeac; }
L_0020ee5c:;
    r2 = _cfg_rd32((r0 + 0x2a8u));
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
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020ee5c; }
L_0020eeac:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
L_0020eebc:;
    r0 = _cfg_rd32((r5 + 0x4cu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020eee0; }
    r0 = _cfg_rd32((r5 + 0x4cu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0020eee0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025036c, 180)
// 31 ARM instructions through pop {r4, r5, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c");
extern "C" u32 __h18_lift_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    r1 = 0xdb3u;
    sp = (sp) - (0xcu);
    r0 = (0x250384u) + (0x68u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x38u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = 0x8u;
    r4 = r0;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x8u);
    r3 = 0x9u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (r4) + (0x1cu);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = r5;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
