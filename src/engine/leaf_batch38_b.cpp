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

extern "C" u32 __h18_call_00239c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239c78"); // 0x00239c78
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b94"); // 0x002b5b94


extern "C" u32 __h18_call_0023fce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fce0"); // 0x0023fce0
extern "C" u32 __h18_call_0024745c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024745c"); // 0x0024745c
extern "C" u32 __h18_call_002474a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002474a0"); // 0x002474a0
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44"); // 0x0024ba44
extern "C" u32 __h18_call_0024c5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5dc"); // 0x0024c5dc
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58"); // 0x0027dc58
extern "C" u32 __h18_call_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c"); // 0x0029423c
extern "C" u32 __h18_call_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284"); // 0x00295284
extern "C" u32 __h18_call_00295300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295300"); // 0x00295300
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_0033445c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033445c"); // 0x0033445c


extern "C" u32 __h18_call_0022c6f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c6f8"); // 0x0022c6f8
extern "C" u32 __h18_call_002a465c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocTexCtrl_func_002a465c"); // 0x002a465c
extern "C" u32 __h18_call_002a7144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7144"); // 0x002a7144
extern "C" u32 __h18_call_002a7170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7170"); // 0x002a7170
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1784"); // 0x002c1784
extern "C" u32 __h18_call_002c17ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c17ac"); // 0x002c17ac
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_0039729c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039729c"); // 0x0039729c
extern "C" u32 __h18_call_003fb348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb348"); // 0x003fb348


extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364


extern "C" u32 __h18_call_001e1000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001e1000"); // 0x001e1000
extern "C" u32 __h18_call_00206204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00206204"); // 0x00206204
extern "C" u32 __h18_call_0022cac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022cac4"); // 0x0022cac4
extern "C" u32 __h18_call_0026c9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c9e8"); // 0x0026c9e8
extern "C" u32 __h18_call_0026ca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca0c"); // 0x0026ca0c
extern "C" u32 __h18_call_0026ca24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca24"); // 0x0026ca24
extern "C" u32 __h18_call_0027edf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027edf8"); // 0x0027edf8
extern "C" u32 __h18_call_002adb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002adb34"); // 0x002adb34
extern "C" u32 __h18_call_002dc3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002dc3fc"); // 0x002dc3fc
extern "C" u32 __h18_call_002e4328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e4328"); // 0x002e4328


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00227220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00227220"); // 0x00227220
extern "C" u32 __h18_call_0022788c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022788c"); // 0x0022788c
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8"); // 0x002339e8
extern "C" u32 __h18_call_00233f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00233f0c"); // 0x00233f0c
extern "C" u32 __h18_call_00237a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237a5c"); // 0x00237a5c
extern "C" u32 __h18_call_00241e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241e88"); // 0x00241e88
extern "C" u32 __h18_call_0027e094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e094"); // 0x0027e094
extern "C" u32 __h18_call_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0"); // 0x0027eda0
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00368cc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368cc0"); // 0x00368cc0
extern "C" u32 __h18_call_0036c070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036c070"); // 0x0036c070
extern "C" u32 __h18_call_00370a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370a18"); // 0x00370a18
extern "C" u32 __h18_call_00370ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370ca4"); // 0x00370ca4
extern "C" u32 __h18_call_00370eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00370eb4"); // 0x00370eb4
extern "C" u32 __h18_call_0037143c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037143c"); // 0x0037143c
extern "C" u32 __h18_call_003719b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003719b0"); // 0x003719b0


extern "C" u32 __h18_call_0012a69c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a69c"); // 0x0012a69c
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002bb420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb420"); // 0x002bb420
extern "C" u32 __h18_call_002bb480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb480"); // 0x002bb480
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5c4"); // 0x002bb5c4
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4


extern "C" u32 __h18_call_0022d944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022d944"); // 0x0022d944
extern "C" u32 __h18_call_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230e54"); // 0x00230e54
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cbec"); // 0x0029cbec
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_003abd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003abd08"); // 0x003abd08


extern "C" u32 __h18_call_0024745c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024745c"); // 0x0024745c
extern "C" u32 __h18_call_002474a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002474a0"); // 0x002474a0
extern "C" u32 __h18_call_00249324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effP2A_func_00249324"); // 0x00249324
extern "C" u32 __h18_call_00249588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effTLP_func_00249588"); // 0x00249588
extern "C" u32 __h18_call_0024c5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5dc"); // 0x0024c5dc
extern "C" u32 __h18_call_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5ec"); // 0x0024c5ec
extern "C" u32 __h18_call_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c60c"); // 0x0024c60c
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_0022df64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022df64"); // 0x0022df64
extern "C" u32 __h18_call_0022e008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e008"); // 0x0022e008
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_0023e548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e548"); // 0x0023e548
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a6444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6444"); // 0x002a6444
extern "C" u32 __h18_call_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04"); // 0x002a7f04
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_0034c6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034c6ec"); // 0x0034c6ec



extern "C" u32 __h18_call_0011cfac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011cfac"); // 0x0011cfac
extern "C" u32 __h18_call_00138800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138800"); // 0x00138800
extern "C" u32 __h18_call_00141940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141940"); // 0x00141940
extern "C" u32 __h18_call_0019931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019931c"); // 0x0019931c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_0022a640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlHelp_func_0022a640"); // 0x0022a640
extern "C" u32 __h18_call_0022a76c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a76c"); // 0x0022a76c
extern "C" u32 __h18_call_0022d5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022d5c8"); // 0x0022d5c8
extern "C" u32 __h18_call_0022e638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e638"); // 0x0022e638
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_00266e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266e10"); // 0x00266e10
extern "C" u32 __h18_call_0026c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026c7e8"); // 0x0026c7e8
extern "C" u32 __h18_call_00282c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282c44"); // 0x00282c44
extern "C" u32 __h18_call_0028d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d1d4"); // 0x0028d1d4
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7af0"); // 0x002b7af0
extern "C" u32 __h18_call_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b34"); // 0x002b7b34
extern "C" u32 __h18_call_002b7b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b70"); // 0x002b7b70
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002bc828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc828"); // 0x002bc828
extern "C" u32 __h18_call_002bcdf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcdf8"); // 0x002bcdf8
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c2210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2210"); // 0x002c2210
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0031c3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031c3c4"); // 0x0031c3c4
extern "C" u32 __h18_call_003a820c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a820c"); // 0x003a820c


// Batch 38 B: exact raw code.bin bytes in ARM mode; no semantic reconstruction.

extern "C" u32 engine_func_002c42fc(s32* out_idx, const u32* handles, u32 count,
                                    u32 wait_all, s32 timeout_lo, s32 timeout_hi);
extern "C" void engine_func_002c5468(u32 err, u32 neg);
extern "C" void engine_func_002c41e8(u8* event_obj);
extern "C" void script_vm_func_002c4160(u8* cs_obj);
extern "C" void engine_func_002c4360(u32 thread_obj);

static inline void svc_close_handle(u32 handle) {
#if defined(__arm__)
    register u32 r0 asm("r0") = handle;
    asm volatile("svc #0x23" : "+r"(r0) : : "r1", "r2", "r3", "memory");
#else
    (void)_cfg_svc(0x23u, handle);
#endif
}

// DECOMP_FUNC(0x002e2ea0, 156)
extern "C" void engine_func_002e2ea0(u8* self) {
    u32 h44 = *reinterpret_cast<const u32*>(self + 0x44u);
    s32 out_idx = 0;
    u32 rc = engine_func_002c42fc(&out_idx, &h44, 1u, 0u, -1, -1);
    if ((rc >> 31) != 0u) {
        engine_func_002c5468(rc, rc >> 31);
    }

    self[0x48u] = 1u;
    engine_func_002c41e8(self + 0x44u);

    if (*reinterpret_cast<u32*>(self + 0x44u) != 0u) {
        svc_close_handle(*reinterpret_cast<u32*>(self + 0x44u));
        *reinterpret_cast<u32*>(self + 0x44u) = 0u;
    }

    script_vm_func_002c4160(self + 0x2Cu);

    if (*reinterpret_cast<u32*>(self + 0x28u) != 0u) {
        engine_func_002c4360(*reinterpret_cast<u32*>(self + 0x28u));
        *reinterpret_cast<u32*>(self + 0x28u) = 0u;
    }

    if (*reinterpret_cast<u32*>(self + 0x4Cu) != 0u) {
        svc_close_handle(*reinterpret_cast<u32*>(self + 0x4Cu));
        *reinterpret_cast<u32*>(self + 0x4Cu) = 0u;
    }
}

// DECOMP_FUNC(0x002ecf8c, 176)
extern "C" void camp_func_002ecf8c() {
    u8* obj = *reinterpret_cast<u8* const*>(0x0043DE68);
    if (obj == nullptr) {
        return;
    }

    u32 h42c = *reinterpret_cast<const u32*>(obj + 0x42Cu);
    s32 out_idx = 0;
    u32 rc = engine_func_002c42fc(&out_idx, &h42c, 1u, 0u, -1, -1);
    if ((rc >> 31) != 0u) {
        engine_func_002c5468(rc, rc >> 31);
    }

    obj[0x430u] = 1u;
    engine_func_002c41e8(obj + 0x42Cu);

    if (*reinterpret_cast<u32*>(obj + 0x42Cu) != 0u) {
        svc_close_handle(*reinterpret_cast<u32*>(obj + 0x42Cu));
        *reinterpret_cast<u32*>(obj + 0x42Cu) = 0u;
    }

    script_vm_func_002c4160(obj + 0x434u);

    if (*reinterpret_cast<u32*>(obj + 0x44Cu) != 0u) {
        engine_func_002c4360(*reinterpret_cast<u32*>(obj + 0x44Cu));
        *reinterpret_cast<u32*>(obj + 0x44Cu) = 0u;
    }

    *reinterpret_cast<s32*>(obj + 0x428u) = -1;
}

extern "C" void engine_func_00388264(u8* mgr, s32 slot, u8* self, u8* out_buf);
extern "C" void script_vm_func_00297704(u8* out_buf, u8* self, u32 a2);
extern "C" u8* scrScriptProcess_func_002972f8(u32 h, u32 a1);
extern "C" void script_vm_func_002971e4(u8* proc, u32 a1);
extern "C" u32 script_vm_func_0019dfbc(u8* proc);
extern "C" void script_vm_func_002a755c(u8* proc);

// DECOMP_FUNC(0x003358f4, 256)
extern "C" u32 script_vm_func_003358f4(u8* self) {
    switch (*reinterpret_cast<const u32*>(self + 0x0Cu)) {
    case 1u: {
        u8* const* g_433158_ptr = reinterpret_cast<u8* const*>(0x00433158);
        u8* mgr = *g_433158_ptr;
        s32 slot = *reinterpret_cast<const s32*>(mgr + 0x444u);
        if (slot != -1) {
            engine_func_00388264(mgr, slot, self, self + 0x10u);
            *reinterpret_cast<s32*>((*g_433158_ptr) + 0x444u) = -1;
        } else {
            script_vm_func_00297704(self + 0x10u, self, 0u);
        }
        *reinterpret_cast<u32*>(self + 0x0Cu) = 2u;
        break;
    }
    case 2u: {
        u32 h0 = *reinterpret_cast<const u32*>(self);
        if (h0 != 0u) {
            u8* proc = scrScriptProcess_func_002972f8(h0, 0u);
            *reinterpret_cast<u8**>(self + 4u) = proc;
            *reinterpret_cast<u32*>(proc + 0x108u) = 1u;
            script_vm_func_002971e4(*reinterpret_cast<u8* const*>(self + 4u), 0u);
            *reinterpret_cast<u32*>(self + 0x0Cu) = 3u;
        }
        break;
    }
    case 3u:
        if (script_vm_func_0019dfbc(*reinterpret_cast<u8* const*>(self + 4u)) == 2u) {
            *reinterpret_cast<u32*>(self + 0x0Cu) = 4u;
        }
        break;
    case 4u: {
        u8* proc = *reinterpret_cast<u8* const*>(self + 4u);
        if (proc != nullptr) {
            script_vm_func_002a755c(proc);
            *reinterpret_cast<u8**>(self + 4u) = nullptr;
        }
        u32 h0 = *reinterpret_cast<const u32*>(self);
        if (h0 != 0u) {
            engine_func_002c4360(h0);
            *reinterpret_cast<u32*>(self) = 0u;
        }
        break;
    }
    default:
        break;
    }
    return 0u;
}

extern "C" u32 camp_func_003c8e54(u32 a0, u32 a1, u32 a2, u32 a3);
extern "C" u32 camp_func_003c9224(u32 a0, u32 a1, u32 a2, u32* a3);
extern "C" u32 camp_func_003c9344(u32 a0, u32 a1, u32 a2, u32* a3);
extern "C" const u8* camp_func_002b9364(u32 id);
extern "C" const u8* camp_func_0031ef10(u8 b1, u8 b2);

// DECOMP_FUNC(0x003c9dbc, 256)
extern "C" u32 camp_func_003c9dbc(u32 a0, u32 a1, u32 a2, u32* a3) {
    u32 mode = camp_func_003c8e54(a0, a1, a2, reinterpret_cast<u32>(a3));
    switch (mode) {
    case 1u:
        return camp_func_003c9224(a0, a1, a2, a3);
    case 2u:
    case 3u:
        return camp_func_003c9344(a0, a1, a2, a3);
    case 4u: {
        const u8* d1 = camp_func_002b9364(a1);
        const u8* d2 = camp_func_002b9364(a2);
        const u8* res = camp_func_0031ef10(d1[2], d2[2]);
        if (a1 == a2 || res == nullptr) {
            return 0u;
        }
        u32 w0 = a3[0];
        u32 w1 = a3[1];
        w0 = (w0 & ~0x3FFFFFFFu) | (a1 & 0xFFFF7FFFu) | ((a2 << 15) & 0x3FFF8000u);
        u32 h2 = *reinterpret_cast<const u16*>(res + 2);
        w1 = (w1 & ~0x0001FFFCu) | ((h2 << 2) & ~0x00020000u);
        a3[0] = w0;
        a3[1] = w1;
        return 1u;
    }
    default:
        return 0u;
    }
}

extern "C" {
s32 engine_func_00296f60(u32);
s32 engine_func_002c1f28(void);
u32* engine_func_002c4b84(u32, u32, u32, u32, u32);
u32 engine_func_002467b0(u32, u32, u32);
void* engine_func_002c5978(u32, u32, u32, u32, u32, u32, void*);
void camp_func_002c4c00(u32, u32, u32, u32, u32, u32, void*, void*);
void ui_func_00249f1c(void*);
}

// DECOMP_FUNC(0x002fe1b4, 260)
extern "C" u32 BustupEffect_func_002fe1b4() {
    s32 v = engine_func_00296f60(0u);
    if (engine_func_002c1f28() != 0) {
        return 1u;
    }

    u32* buf = engine_func_002c4b84(0x100u, 0x100u, 0u, 0xCu, 1u);
    buf[0] = 0u;
    buf[1] = 0u;
    buf[2] = 0u;

    buf[0] = engine_func_002467b0(0xAu, 7u, 0u);
    f32* fbuf = reinterpret_cast<f32*>(buf);
    fbuf[1] = 0.0f;
    fbuf[2] = static_cast<f32>(v);

    void* obj5 = engine_func_002c5978(
        0x004037E8u, 2u, 0u, 0u, 0x001DFADCu, 0x002DB898u, buf);
    camp_func_002c4c00(
        0x004037D8u, 0x71u, 0u, 0u, 0x001DFB40u, 0u, buf, obj5);
    ui_func_00249f1c(obj5);
    return 1u;
}

struct AllocatorVtable_003fc1fc {
    void* (*alloc)(void* self, u32 size);
    void (*free)(void* self, void* ptr);
    void (*on_oom)(void* self, u32 tag, u32 size);
};

struct Allocator_003fc1fc {
    const AllocatorVtable_003fc1fc* vtable;
};

struct Buffer_003fc1fc {
    Allocator_003fc1fc* alloc;
    u8* data;
    u32 capacity;
    u32 size;
};

// DECOMP_FUNC(0x003fc1fc, 260)
extern "C" u32 func_003fc1fc(Buffer_003fc1fc* self, u32 new_cap) {
    if (self->capacity >= new_cap) {
        return 1u;
    }

    Allocator_003fc1fc* alloc = self->alloc;
    u8* new_buf = nullptr;
    u32 eff_cap = 0u;

    if (new_cap != 0u) {
        new_buf = static_cast<u8*>(alloc->vtable->alloc(alloc, new_cap));
        if (new_buf == nullptr) {
            alloc->vtable->on_oom(alloc, 0x0040FE40u, new_cap);
        }
        if (new_buf == nullptr) {
            alloc->vtable->free(alloc, nullptr);
            return 0u;
        }
        eff_cap = new_cap;
    }

    u32 count = self->size;
    u8* old_buf = self->data;
    if (new_buf != nullptr) {
        for (u32 i = 0u; i < count; ++i) {
            new_buf[i] = old_buf[i];
        }
    }

    self->data = new_buf;
    self->capacity = eff_cap;
    alloc->vtable->free(alloc, old_buf);
    return 1u;
}

struct Node_002c27ec {
    u32 key;
    u32 fields[5];
    Node_002c27ec* next;
};

struct Table_002c27ec {
    u8 pad[0xA4];
    Node_002c27ec* buckets[32];
    u32 slot_idx;
    Node_002c27ec* slots[1];
};

typedef Node_002c27ec* (*AllocFn_002c27ec)(u32, u32, u32, u32);

// DECOMP_FUNC(0x002c27ec, 264)
extern "C" Node_002c27ec* battle_func_002c27ec(u32 key) {
    Table_002c27ec* table = reinterpret_cast<Table_002c27ec*>(0x004C6290u);
    u32 bucket = key & 0x1Fu;
    Node_002c27ec* cur = table->buckets[bucket];
    while (cur != nullptr && cur->key != key) {
        cur = cur->next;
    }

    if (key != 0u && cur == nullptr) {
        AllocFn_002c27ec alloc_fn = *reinterpret_cast<const AllocFn_002c27ec*>(0x0044E330u);
        Node_002c27ec* node = (alloc_fn != nullptr)
            ? alloc_fn(0x10000u, 0x100u, 0u, sizeof(Node_002c27ec))
            : nullptr;
        node->fields[0] = 0u;
        node->fields[1] = 0u;
        node->fields[2] = 0u;
        node->fields[3] = 0u;
        node->fields[4] = 0u;
        node->next = nullptr;
        node->key = key;

        Node_002c27ec* head = table->buckets[bucket];
        if (head == nullptr) {
            table->buckets[bucket] = node;
        } else if (head->key > key) {
            node->next = head;
            table->buckets[bucket] = node;
        } else {
            Node_002c27ec* prev = head;
            Node_002c27ec* next = head->next;
            while (next != nullptr && next->key <= key) {
                prev = next;
                next = next->next;
            }
            prev->next = node;
            if (next != nullptr) {
                node->next = next;
            }
        }
        cur = node;
    }

    table->slots[table->slot_idx] = cur;
    return cur;
}

static inline u32 clamp_u8_002c2be8(f32 v) {
    if (v > 1.0f) {
        v = 1.0f;
    } else if (v < 0.0f) {
        v = 0.0f;
    }
    return static_cast<u32>(0.5f + v * 255.0f) & 0xFFu;
}

// DECOMP_FUNC(0x002c2be8, 264)
extern "C" u32 engine_func_002c2be8(const f32* rgba) {
    u32 r = clamp_u8_002c2be8(rgba[0]);
    u32 g = clamp_u8_002c2be8(rgba[1]);
    u32 b = clamp_u8_002c2be8(rgba[2]);
    u32 a = clamp_u8_002c2be8(rgba[3]);
    return (a << 24) | (b << 16) | (g << 8) | r;
}

extern "C" {
void ui_func_002b03b0(void);
void ui_func_002575fc(void*, f32, f32, f32);
void ui_func_0025b988(void);
}

// DECOMP_FUNC(0x002d5854, 264)
extern "C" void ui_func_002d5854(void* p0, void* p1, f32 x0, f32 y0, f32 x1, f32 y1, f32 z, f32 width) {
    if (x0 < x1 || y0 > y1) {
        f32 tx = x0;
        x0 = x1;
        x1 = tx;
        f32 ty = y0;
        y0 = y1;
        y1 = ty;
    }

    f32 dx = y1 - y0;
    f32 dy = -(x1 - x0);
    f32 len_sq = dx * dx + dy * dy;
    f32 len;
    
#if defined(__arm__)
    asm("vsqrt.f32 %0, %1" : "=t"(len) : "t"(len_sq));
#else
    len = _cfg_sqrtf(len_sq);
#endif

    if (len == 0.0f) {
        return;
    }

    f32 nx = (dx / len) * width;
    f32 ny = (dy / len) * width;
    f32 x2 = x0 + nx;
    f32 y2 = y0 + ny;
    f32 x3 = x1 + nx;
    f32 y3 = y1 + ny;

    ui_func_002b03b0();
    ui_func_002575fc(p0, x0, y0, z);
    ui_func_002575fc(p1, x1, y1, z);
    ui_func_002575fc(p0, x2, y2, z);
    ui_func_002575fc(p1, x3, y3, z);
    ui_func_0025b988();
}

extern "C" {
void func_0024ae90(u32);
}

// DECOMP_FUNC(0x002e234c, 264)
extern "C" u32 func_002e234c(u8* obj, u32 color0, u32 color1, u32 alpha) {
    u32* words = reinterpret_cast<u32*>(obj);
    words[0x5C / 4] = (color0 >> 24) & 0xFFu;
    words[0x60 / 4] = (color0 >> 16) & 0xFFu;
    words[0x64 / 4] = (color0 >> 8) & 0xFFu;
    words[0x68 / 4] = color0 & 0xFFu;
    words[0x6C / 4] = color1 & 0xFFu;
    words[0x70 / 4] = alpha & 0xFFu;

    u32 c2 = (color0 & ~0xFFu) | (alpha & 0xFFu);
    words[0x74 / 4] = color0;
    words[0x78 / 4] = color1;
    words[0x7C / 4] = c2;

    func_0024ae90(1u);

    u8* g = *reinterpret_cast<u8**>(0x0043E278u);
    *reinterpret_cast<f32*>(g + 0xE98) = -3.0f;
    *reinterpret_cast<f32*>(g + 0xE9C) = 403.0f;
    *reinterpret_cast<f32*>(g + 0xEA0) = -3.0f;
    *reinterpret_cast<f32*>(g + 0xEA4) = 403.0f;
    *reinterpret_cast<f32*>(g + 0xEA8) = -3.0f;
    *reinterpret_cast<f32*>(g + 0xEAC) = -3.0f;
    *reinterpret_cast<f32*>(g + 0xEB0) = 243.0f;
    *reinterpret_cast<f32*>(g + 0xEB4) = 243.0f;
    *reinterpret_cast<u32*>(g + 0xED0) = color0;
    *reinterpret_cast<u32*>(g + 0xED4) = color1;
    *reinterpret_cast<u32*>(g + 0xED8) = c2;
    *reinterpret_cast<f32*>(g + 0xEC4) = 0.0f;
    *reinterpret_cast<u8*>(g + 0xECC) = 1u;
    *reinterpret_cast<u32*>(g + 0xEC8) = 1u;
    *reinterpret_cast<u32*>(g + 0xE90) = 3u;
    *reinterpret_cast<u8*>(g + 0xE8D) = 1u;
    return color0;
}

extern "C" {
void engine_func_002c4b30(void*, u32);
void engine_func_002c2210(void*, u32);
void battle_func_0018a004(void*);
void ui_func_002be7fc(char*, ...);
void engine_func_002a0c54(char*, u32);
u32 engine_func_0029a2d0(char*, u32);
}

// DECOMP_FUNC(0x00310b70, 264)
extern "C" void _3dEventModelMap_func_00310b70(u32 a0, u32 a1) __asm__("3dEventModelMap_func_00310b70");
extern "C" void _3dEventModelMap_func_00310b70(u32 a0, u32 a1) {
    u32* obj = engine_func_002c4b84(0x100u, 0x100u, 0u, 0x550u, 1u);
    engine_func_002c4b30(obj, 0x550u);
    obj[4] = a0;
    obj[5] = a1;
    engine_func_002c2210(obj + 8, 1u);
    battle_func_0018a004(obj);

    if (engine_func_002c1f28() != 0) {
        obj[2] = 0u;
    } else {
        char buf[64];
        ui_func_002be7fc(buf, 0x00403690u, obj[4], obj[5]);
        engine_func_002a0c54(buf, 0u);
        reinterpret_cast<u8*>(obj)[0x1C] = 1u;
        ui_func_002be7fc(buf, 0x0040366Cu, obj[4], obj[5]);
        obj[6] = engine_func_0029a2d0(buf, 0x38u);
        obj[3] = 0u;
        obj[2] = 1u;
    }

    obj[0] = reinterpret_cast<u32>(engine_func_002c5978(
        0x004036F4u, 2u, 0u, 0u, 0x00221D24u, 0x002FE108u, obj));
}

extern "C" {
u32 battle_func_002a7f04(void);
void battle_func_002c0000(f32*, u32);
void func_002b22fc(f32*, f32, f32, f32);
void script_vm_func_002b71f8(f32*, const f32*, const f32*);
void func_0026e9d8(f32*, const f32*, const f32*);
}

// DECOMP_FUNC(0x0032af68, 264)
extern "C" void battle_func_0032af68(f32* out_vec, const f32* in_vec, s32 rx, s32 ry, s32 rz) {
    f32 mat[16];
    f32 mx[16];
    f32 my[16];
    f32 mz[16];
    f32 v[4];

    u32 id = battle_func_002a7f04();
    battle_func_002c0000(mat, id);

    v[0] = in_vec[0];
    v[1] = in_vec[1];
    v[2] = in_vec[2];
    v[3] = 1.0f;

    const f32 scale = 256.0f / 360.0f;
    func_002b22fc(mx, static_cast<f32>(rx) * scale, 0.0f, 0.0f);
    script_vm_func_002b71f8(mat, mat, mx);

    func_002b22fc(my, 0.0f, static_cast<f32>(ry) * scale, 0.0f);
    script_vm_func_002b71f8(mat, mat, my);

    func_002b22fc(mz, 0.0f, 0.0f, static_cast<f32>(rz) * scale);
    script_vm_func_002b71f8(mat, mat, mz);

    func_0026e9d8(v, mat, v);
    out_vec[0] = v[0];
    out_vec[1] = v[1];
    out_vec[2] = v[2];
}

extern "C" {
u32 engine_func_002c0bcc(u32);
}

// DECOMP_FUNC(0x00381bc8, 264)
extern "C" u32 engine_func_00381bc8(u8* self) {
    if (self[8] == 0x0Fu) {
        self[8] = 0u;
    }

    u32 pick = engine_func_002c0bcc(3u);
    u32 mask = self[8];

    bool found = false;
    while (!found) {
        for (u32 i = 0u; i < 4u; ++i) {
            if ((mask & (1u << i)) != 0u) {
                continue;
            }
            if (pick != 0u) {
                --pick;
                continue;
            }
            if (self[10] != i) {
                self[10] = static_cast<u8>(i);
                found = true;
                break;
            }
        }
    }

    u32 idx = self[10];
    u32 bit = 1u << idx;
    self[8] = static_cast<u8>(mask | bit);
    return ((self[9] & bit) != 0u) ? 5u : idx;
}

extern "C" {
u32 func_002698f4(u8*, u8*);
void func_00246df8(u32);
void func_00246d40(void);
u32 func_00246d94(void);
void engine_func_00246c68(u8*, u8*, u8*, u8*);
void ui_func_00256c90(u8*, u16);
}

__attribute__((always_inline)) static inline void render_helper_002f9710(u8* self) {
    u32 v0 = *reinterpret_cast<u32*>(self + 0x34);
    u8* p_obj = *reinterpret_cast<u8**>(self + 0x3C);
    u8* r6 = *reinterpret_cast<u8**>(self + 0x40);
    u8* r5 = *reinterpret_cast<u8**>(p_obj + 4);
    u32 v1 = *reinterpret_cast<u32*>(r6 + 0x34);
    if (v0 > v1 && v1 != 0u) {
        return;
    }

    u32 r8 = func_002698f4(r6, r6 + 0x24);
    func_00246df8(*reinterpret_cast<u32*>(self + 0x30));

    u32* g = reinterpret_cast<u32*>(0x004EA81Cu);
    g[0x110 / 4] = g[0x100 / 4];
    g[0x114 / 4] = g[0x104 / 4];
    g[0x118 / 4] = g[0x108 / 4];
    g[0x11C / 4] = g[0x10C / 4];

    func_00246df8(r8);
    func_00246d40();
    u32 color = func_00246d94();
    *reinterpret_cast<u32*>(r5 + 0x50) = color;

    engine_func_00246c68(r5, self, self + 0x10, self + 0x20);
    u16 flags = *reinterpret_cast<u16*>(r5);
    if (r6[0x56] != 0u) {
        flags |= 0x100u;
    } else {
        flags &= static_cast<u16>(~0x100u);
    }
    *reinterpret_cast<u16*>(r5) = flags;

    u16 arg = static_cast<u16>(*reinterpret_cast<u32*>(r6 + 0x28));
    ui_func_00256c90(r5, arg);
}

// DECOMP_FUNC(0x002f9710, 272)
extern "C" void func_002f9710(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x0030337c, 272)
extern "C" void func_0030337c(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x00314530, 272)
extern "C" void func_00314530(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x003152ec, 272)
extern "C" void func_003152ec(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x00319a6c, 272)
extern "C" void func_00319a6c(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x0031a858, 272)
extern "C" void func_0031a858(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x003204bc, 272)
extern "C" void func_003204bc(u8* self) {
    render_helper_002f9710(self);
}

// DECOMP_FUNC(0x00321440, 272)
extern "C" void func_00321440(u8* self) {
    render_helper_002f9710(self);
}

extern "C" {
void script_vm_func_0023e634(u8*);
u8* camp_func_002a8a08(void);
u8* script_vm_func_002b66ec(void);
u8* camp_func_002a89e4(s32);
}

// DECOMP_FUNC(0x0033a8a4, 272)
extern "C" void script_vm_func_0033a8a4(u8* self) {
    u8* base = *reinterpret_cast<u8**>(self + 0x1FC0);
    for (u32 i = 0u; i < 0x6Du; ++i) {
        u8* entry = base + i * 0x288u;
        if (entry == nullptr) {
            continue;
        }
        u32 flags = *reinterpret_cast<u32*>(entry);
        if ((flags & 1u) == 0u || (flags & 0x40u) != 0u || (flags & 0x10u) != 0u) {
            continue;
        }

        u8* p = *reinterpret_cast<u8**>(entry + 0x278);
        if (p != nullptr) {
            script_vm_func_0023e634(p + 0x72);
            p = *reinterpret_cast<u8**>(entry + 0x278);
            if ((*reinterpret_cast<u16*>(p + 0x72) & 2u) != 0u) {
                *reinterpret_cast<u16*>(p + 0x2A) = 0u;
            }
        } else if ((p = *reinterpret_cast<u8**>(entry + 0x27C)) != nullptr) {
            script_vm_func_0023e634(p + 0x44);
            p = *reinterpret_cast<u8**>(entry + 0x27C);
            if ((*reinterpret_cast<u16*>(p + 0x44) & 2u) != 0u) {
                *reinterpret_cast<u16*>(p + 0x2A) = 0u;
            }
        } else if ((p = *reinterpret_cast<u8**>(entry + 0x280)) != nullptr) {
            script_vm_func_0023e634(p + 0x44);
        }
    }

    u8* mgr = camp_func_002a8a08();
    for (s32 j = -1; j < static_cast<s32>(mgr[0x910B]); ++j) {
        if (j < 0) {
            u8* obj = script_vm_func_002b66ec();
            script_vm_func_0023e634(obj + 0x72);
        } else {
            u8* obj = camp_func_002a89e4(j);
            if (obj != nullptr) {
                script_vm_func_0023e634(obj + 0x44);
            }
        }
    }
}

extern "C" {
void func_0017f910(u8*, const u8*);
void func_0017f79c(u8*, const u8*, s32, s32, u8*);
}

struct AllocPair_003f63b8 {
    void* (*alloc)(s32);
    void (*free)(void*);
};

// DECOMP_FUNC(0x003f63b8, 272)
extern "C" u32 func_003f63b8(u8* self, const u8* data, s32 total_bytes) {
    s32 channels = *reinterpret_cast<s32*>(self + 0x20);
    s32 needed = (total_bytes - channels * 4) * 4;
    *reinterpret_cast<s32*>(self + 0x18) = needed;

    if (needed > *reinterpret_cast<s32*>(self + 0x14)) {
        AllocPair_003f63b8* alloc_pair = reinterpret_cast<AllocPair_003f63b8*>(0x0044E960u);
        *reinterpret_cast<s32*>(self + 0x14) = needed;
        void* old_buf = *reinterpret_cast<void**>(self + 0x10);
        if (old_buf != nullptr) {
            alloc_pair->free(old_buf);
        }
        void* new_buf = alloc_pair->alloc(needed);
        *reinterpret_cast<void**>(self + 0x10) = new_buf;
        if (new_buf == nullptr) {
            return 0u;
        }
    }

    for (s32 ch = 0; ch < *reinterpret_cast<s32*>(self + 0x20); ++ch) {
        func_0017f910(self + ch * 8, data);
        data += 4;
    }

    s32 ch_cnt = *reinterpret_cast<s32*>(self + 0x20);
    s32 blocks = (*reinterpret_cast<s32*>(self + 0x18) >> ch_cnt) / 256;
    u8* out = *reinterpret_cast<u8**>(self + 0x10);
    for (s32 b = 0; b < blocks; ++b) {
        for (s32 ch = 0; ch < *reinterpret_cast<s32*>(self + 0x20); ++ch) {
            s32 cur_ch = *reinterpret_cast<s32*>(self + 0x20);
            func_0017f79c(self + ch * 8, data, 0x80, cur_ch, out + ch * 2);
            data += 0x80;
        }
        out += (*reinterpret_cast<s32*>(self + 0x20)) << 9;
    }

    return 1u;
}

struct FreeNode_003fabcc {
    u8 pad[0xC];
    FreeNode_003fabcc* next;
};

struct Chunk_003fabcc {
    Chunk_003fabcc* prev;
    u32 count;
    u8* data;
};

struct Pool_003fabcc {
    Allocator_003fc1fc* alloc;
    Chunk_003fabcc* head;
    FreeNode_003fabcc* free_list;
    u8* cur;
    u8* end;
};

// DECOMP_FUNC(0x003fabcc, 276)
extern "C" u8* func_003fabcc(Pool_003fabcc* pool) {
    u8* slot = nullptr;
    if (pool->free_list != nullptr) {
        slot = reinterpret_cast<u8*>(pool->free_list);
        pool->free_list = pool->free_list->next;
    } else if (pool->cur != pool->end) {
        slot = pool->cur;
        pool->cur = slot + 0x24u;
    } else {
        u32 count = 0x20u;
        if (pool->head != nullptr) {
            u32 prev_cnt = pool->head->count;
            u32 grown = prev_cnt + (prev_cnt >> 1) + (prev_cnt >> 3);
            u32 min_grown = prev_cnt + 0x20u;
            count = (min_grown > grown) ? min_grown : grown;
        }

        Chunk_003fabcc* chunk = static_cast<Chunk_003fabcc*>(
            pool->alloc->vtable->alloc(pool->alloc, sizeof(Chunk_003fabcc)));
        if (chunk == nullptr) {
            pool->alloc->vtable->on_oom(pool->alloc, 0x0040FE40u, sizeof(Chunk_003fabcc));
        }

        u32 bytes = count * 0x24u;
        u8* data = static_cast<u8*>(pool->alloc->vtable->alloc(pool->alloc, bytes));
        if (data == nullptr) {
            pool->alloc->vtable->on_oom(pool->alloc, 0x0040FE40u, bytes);
        }

        chunk->data = data;
        chunk->prev = pool->head;
        chunk->count = count;
        pool->head = chunk;

        slot = chunk->data;
        pool->end = slot + bytes;
        pool->cur = slot + 0x24u;
    }

    *reinterpret_cast<u32*>(slot + 4) = 0u;
    *reinterpret_cast<u32*>(slot + 8) = 0u;
    *reinterpret_cast<u32*>(slot + 12) = 0u;
    slot[0] = 0u;
    return slot;
}

extern "C" {
void func_00246a98(u32);
void func_002b0908(u32, u32, u32, u32, s32, s32, s32, s32);
}

static inline void draw_bar_002fb0e0(u32 tex_id, s32 w) {
    s32 y = (w < 0xF0) ? ((0xF0 - w) / 2) : 0;
    func_002b0908(2u, 0xAu, tex_id, 0u, y, 0x190, w, 0xB);
}

// DECOMP_FUNC(0x002fb0e0, 280)
extern "C" void func_002fb0e0(s32 t) {
    if (t > 0x14A) {
        return;
    }

    s32 alpha = 0xFF;
    if (t > 0x136) {
        alpha += (0x136 - t) << 5;
        if (alpha < 0) {
            return;
        }
    }

    func_00246a98(static_cast<u32>(alpha) & 0xFFu);

    s32 d1 = t - 0xF0;
    if (d1 > 5) {
        d1 = 5;
    }
    draw_bar_002fb0e0(0x00009088u, (d1 * 240) / 5);

    s32 d2 = t - 0xF5;
    if (d2 > 8) {
        d2 = 8;
    }
    draw_bar_002fb0e0(0x00009089u, (d2 * 240) / 8);

    func_00246a98(0xFFu);
}

// DECOMP_FUNC(0x0037d91c, 280)
extern "C" s32 func_0037d91c(u8* self, u32 a1) {
    if (self[5] == 0u) {
        return 0;
    }

    static const u32 kPairOffsets[4] = {0x6Eu, 0x74u, 0x7Au, 0x80u};
    for (u32 i = 0u; i < 4u; ++i) {
        u32 off = kPairOffsets[i];
        s16 limit = *reinterpret_cast<s16*>(self + off);
        s16 cur = *reinterpret_cast<s16*>(self + off + 2u);
        if (cur < limit) {
            *reinterpret_cast<s16*>(self + off + 2u) = static_cast<s16>(cur + 1);
        }
    }

    if (self[0x4A] != 0u) {
        if (*reinterpret_cast<u32*>(self + 0xC4) == 0u) {
            self[0x4A] = 0u;
        } else {
            return 1;
        }
    }

    s32 timer = *reinterpret_cast<s32*>(self + 0x44);
    if (timer > 0) {
        --timer;
        *reinterpret_cast<s32*>(self + 0x44) = timer;
        if (timer > 0) {
            return 1;
        }
    }

    if (*reinterpret_cast<u32*>(self + 0x20) == 0u) {
        return 1;
    }

    typedef u32 (*StepFn_0037d91c)(u8*, u32);
    s32 iters = 0;
    while (*reinterpret_cast<s32*>(self + 0x44) == 0 && self[0x4A] == 0u) {
        ++iters;
        if (iters > 10000) {
            return 1;
        }
        StepFn_0037d91c fn = (*reinterpret_cast<StepFn_0037d91c**>(self))[2];
        if (fn(self, a1) == 1u) {
            return -1;
        }
    }

    return 1;
}

extern "C" {
void engine_func_00234e70(void*, u32, u32);
void engine_func_00341c74(void*);
void engine_func_002ae074(void*, const char*, void*);
void engine_func_0028c8a8(void*, u32, void*);
}

// DECOMP_FUNC(0x00384ac8, 280)
extern "C" void engine_func_00384ac8(u8* self) {
    u32 idx = *reinterpret_cast<u32*>(self + 4);
    u8* slot = self + 0x5C8 + idx * 8u;
    u32 fn_or_off = *reinterpret_cast<u32*>(slot);
    s32 adj = *reinterpret_cast<s32*>(slot + 4);

    if (fn_or_off != 0u || (adj & 1) != 0) {
        u8* this_adj = self + (adj >> 1);
        typedef void (*PmfFn_00384ac8)(u8*);
        PmfFn_00384ac8 fn;
        if ((adj & 1) != 0) {
            u8* vtbl = *reinterpret_cast<u8**>(this_adj);
            fn = *reinterpret_cast<PmfFn_00384ac8*>(vtbl + fn_or_off);
        } else {
            fn = reinterpret_cast<PmfFn_00384ac8>(fn_or_off);
        }
        fn(this_adj);
    }

    if (self[0x21] == 0u) {
        u32 cur = *reinterpret_cast<u32*>(self + 0xFB4);
        u32 target = *reinterpret_cast<u32*>(self + 0xFB0);
        if (cur != target) {
            *reinterpret_cast<u32*>(self + 0xFB4) = target;
            engine_func_00234e70(*reinterpret_cast<void**>(self + 0xFAC), target, 0u);
        }
        engine_func_00341c74(*reinterpret_cast<void**>(self + 0xFAC));
    }

    if (self[0xD40] == 0u && self[0x21] == 0u) {
        self[0xD40] = 1u;
        for (u32 i = 0u; i < 6u; ++i) {
            char buf[32];
            u8 vec[16];
            ui_func_002be7fc(buf, "dummy_npc%d", i + 1u);

            u8* fac = *reinterpret_cast<u8**>(self + 0xFAC);
            u8* fac_1c = *reinterpret_cast<u8**>(fac + 0x1C);
            engine_func_002ae074(*reinterpret_cast<void**>(fac_1c + 8), buf, vec);

            u8* a = *reinterpret_cast<u8**>(self + 0xD10 + i * 4u);
            engine_func_0028c8a8(*reinterpret_cast<void**>(a + 8), 0u, vec);

            u8* b = *reinterpret_cast<u8**>(self + 0xD28 + i * 4u);
            engine_func_0028c8a8(*reinterpret_cast<void**>(b + 8), 0u, vec);
        }
    }
}

extern "C" {
u32 shop_func_002334d8(u8*, s16);
u32 shop_func_002bef70(u8*);
u32 ui_func_002bef7c(u8*);
void shop_func_002313d4(u8*, u32, u32);
void script_vm_func_002b8b78(u32);
void camp_func_0029dc00(u8*);
void camp_func_002a0f68(u32);
void unite_func_00233804(u8*, u32, u32, s32);
}

// DECOMP_FUNC(0x003a7084, 280)
extern "C" void shop_func_003a7084(u8* self) {
    s16 idx = *reinterpret_cast<s16*>(self + 0xA5B4);
    u32 res = shop_func_002334d8(self + 0xDC, idx);

    s32 item_idx = *reinterpret_cast<s16*>(self + 0xA5B4);
    u8* item = self + 0xFC + item_idx * 140;
    u32 a = shop_func_002bef70(item);
    u32 b = ui_func_002bef7c(item);
    shop_func_002313d4(self + 0xC8, b, a);

    if (res == 0u) {
        return;
    }

    if (self[0x5A4] == 0u) {
        script_vm_func_002b8b78(0x2Du);
    } else {
        script_vm_func_002b8b78((self[0x5A5] == 1u) ? 0x4Cu : 0x4Du);
    }

    camp_func_0029dc00(self);
    camp_func_002a0f68(0u);
    *reinterpret_cast<u32*>(self + 0x14) = 2u;
    *reinterpret_cast<u32*>(self + 0x18) = 0u;
    shop_func_002313d4(self + 0xC8, 0u, 0u);

    typedef void (*VFn_003a7084)(u8*, u8*);
    u8* obj = *reinterpret_cast<u8**>(self + 0x590);
    (*reinterpret_cast<VFn_003a7084**>(obj))[2](obj, self + 0x20);

    obj = *reinterpret_cast<u8**>(self + 0x590);
    *reinterpret_cast<u16*>(obj + 4) |= 0x1000u;

    s32 cnt = *reinterpret_cast<s32*>(self + 0x28);
    if (cnt >= 10) {
        cnt = 10;
    }
    unite_func_00233804(self + 0x55C, 0x1Du, 0x40Eu, cnt);
    self[0x56C] = 1u;
}

extern "C" {
void camp_func_002c3b44(char*, u32);
u32 engine_func_002b0614(const char*);
u8* AsdFile_func_002b0434(const char*, u32);
void engine_func_002b0418(u8*, u32);
void engine_func_0014e744(u8*, u32);
void engine_func_001181b0(u8*);
u32 engine_func_0014e634(u8*);
void engine_func_002b0408(u8*);
}

// DECOMP_FUNC(0x002c5e3c, 284)
extern "C" void* engine_func_002c5e3c(const char* path, u32* out_size, u32 flags, u32 a3) {
    char buf[0x100];
    camp_func_002c3b44(buf, sizeof(buf));

    if (*reinterpret_cast<const u8*>(0x00465040u) != 0u || engine_func_002b0614(path) != 0u) {
        ui_func_002be7fc(buf, path);
    } else {
        ui_func_002be7fc(buf, "rom:/%s", path);
    }

    u8* file = AsdFile_func_002b0434(buf, 0u);
    u32 mode = ((flags & 1u) != 0u) ? 1u : 0u;
    if ((flags & 2u) != 0u) {
        mode |= 0x10u;
    }
    engine_func_002b0418(file, mode);
    engine_func_0014e744(file, a3);
    engine_func_001181b0(file);

    if (engine_func_0014e634(file) != 0u) {
        if (out_size != nullptr) {
            *out_size = 0u;
        }
        engine_func_002b0408(file);
        return nullptr;
    }

    if (out_size != nullptr) {
        *out_size = *reinterpret_cast<u32*>(file + 0x18);
    }
    void* data = *reinterpret_cast<void**>(file + 0x0C);
    *reinterpret_cast<void**>(file + 0x0C) = nullptr;
    engine_func_002b0408(file);
    return data;
}

extern "C" {
u32* engine_func_002c34a4(u32, u32, u32, u32, u32, u32);
u8* effGeometry_func_002691f0(u32);
}

// DECOMP_FUNC(0x003203a0, 284)
extern "C" u32* effPolygonFlash_func_003203a0(u8* self) {
    u8* r6 = *reinterpret_cast<u8**>(self + 0x3C);
    u8* r4 = *reinterpret_cast<u8**>(self + 0x40);

    u32 count = *reinterpret_cast<u32*>(r4 + 0x38);
    u32* out = engine_func_002c34a4(0x10000u, 0x100u, 0u, count * 24u + 16u, 0x10u, 1u);
    out[0] = reinterpret_cast<u32>(out + 4);
    out[2] = reinterpret_cast<u32>(out);

    u32 v70 = *reinterpret_cast<u32*>(r4 + 0x70);
    if (v70 <= 1u) {
        v70 = 1u;
    }
    *reinterpret_cast<u32*>(r4 + 0x70) = v70;

    u8* geom = effGeometry_func_002691f0(*reinterpret_cast<u32*>(r6 + 4));
    out[1] = reinterpret_cast<u32>(geom);

    u32 n = *reinterpret_cast<u32*>(r4 + 0x38);
    if (n != 0u) {
        u8* g8 = *reinterpret_cast<u8**>(geom + 8);
        f32* dst = *reinterpret_cast<f32**>(g8 + 0x3C);
        for (u32 i = 0u; i < n; ++i) {
            if ((i & 1u) != 0u) {
                dst[0] = 0.5f;
                dst[1] = 0.0f;
                dst[2] = 0.0f;
                dst[3] = 0.0f;
                dst[4] = 0.5f;
                dst[5] = 1.0f;
                dst[6] = 0.0f;
                dst[7] = 1.0f;
            } else {
                dst[0] = 1.0f;
                dst[1] = 0.0f;
                dst[2] = 0.5f;
                dst[3] = 0.0f;
                dst[4] = 1.0f;
                dst[5] = 1.0f;
                dst[6] = 0.5f;
                dst[7] = 1.0f;
            }
            dst += 8;
        }
    }

    return out;
}

extern "C" {
void engine_func_0011a178(u8*, u8*, s32, s32);
void engine_func_002bc828(u32, u32, s32, s32);
void battle_func_002c2a2c(u32);
}

// DECOMP_FUNC(0x002c37b4, 288)
extern "C" void engine_func_002c37b4(u32 mode) {
    u8* g = reinterpret_cast<u8*>(0x004E39E0u);
    u32 slot_idx = 0u;

    if (mode == 0u) {
        *reinterpret_cast<u8**>(g + 0x170) = g + 0x88;
        *reinterpret_cast<u8**>(g + 0x16C) = g;
    } else if (mode == 1u) {
        u8* p = reinterpret_cast<u8*>(0x004E3AA4u);
        *reinterpret_cast<u8**>(g + 0x16C) = p - 0x98;
        *reinterpret_cast<u8**>(g + 0x170) = p;
    } else if (mode == 2u) {
        if (*reinterpret_cast<u32*>(g + 0x84) != 0u) {
            *reinterpret_cast<u8**>(g + 0x170) = g + 0x88;
        } else {
            *reinterpret_cast<u8**>(g + 0x170) = reinterpret_cast<u8*>(0x004E3AE0u);
        }
        *reinterpret_cast<u8**>(g + 0x16C) = reinterpret_cast<u8*>(0x004E3A38u);
        slot_idx = 1u;
    }

    u8* p170 = *reinterpret_cast<u8**>(g + 0x170);
    engine_func_0011a178(
        p170, p170 + 0x18, *reinterpret_cast<s32*>(p170 + 0x30), *reinterpret_cast<s32*>(p170 + 0x34));

    p170 = *reinterpret_cast<u8**>(g + 0x170);
    s32 w = *reinterpret_cast<s32*>(p170 + 0x30);
    s32 h = *reinterpret_cast<s32*>(p170 + 0x34);
    u32 fmt = *reinterpret_cast<u32*>(p170 + 0x38);
    if (fmt == 0x501u && g[0x200u + slot_idx] == 0u) {
        w >>= 1;
    } else if (fmt == 0x502u && g[0x200u + slot_idx] == 0u) {
        w >>= 1;
        h >>= 1;
    }
    engine_func_002bc828(0u, 0u, w, h);

    if (*reinterpret_cast<u32*>(g + 0x1F4) == 1u) {
        u32* p16c = *reinterpret_cast<u32**>(g + 0x16C);
        battle_func_002c2a2c(p16c[0]);
        u32 idx = p16c[5];
        battle_func_002c27ec(p16c[2u + idx]);
    }
}

extern "C" {
u32 ui_func_00249bac(void);
void func_00249b54(u32, s32*, s32*);
u8* ui_func_00293c98(void);
u8* battle_func_00249b0c(u8*);
void battle_func_0028df54(u32);
}

// DECOMP_FUNC(0x002f7280, 288)
extern "C" u32 engine_func_002f7280() {
    u16 target_id = static_cast<u16>(engine_func_00296f60(0u));
    u32 bit_idx = static_cast<u32>(engine_func_00296f60(1u));
    engine_func_00296f60(2u);

    u32 kind = ui_func_00249bac();
    s32 count = 0;
    s32 start = 0;
    func_00249b54(kind, &start, &count);

    u32 mask = 1u << bit_idx;
    for (s32 i = start; i < start + count; ++i) {
        u8* mgr = ui_func_00293c98();
        u8* base = *reinterpret_cast<u8**>(mgr + 0x1FC0);
        u8* entry = base + i * 0x288;
        u32 flags = *reinterpret_cast<u32*>(entry);
        if ((flags & 0x10u) == 0u && (flags & 1u) != 0u && (flags & 0x40u) == 0u) {
            if (*reinterpret_cast<u16*>(entry + 0xCE) == target_id &&
                (*reinterpret_cast<u16*>(entry + 0x1C6) & mask) != 0u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    u8* mgr = ui_func_00293c98();
    if (mgr[0x49C5] != 0u) {
        u8* mgr2 = ui_func_00293c98();
        u8* obj = battle_func_00249b0c(mgr2);
        if (obj != nullptr && (*reinterpret_cast<u16*>(obj + 0x1C6) & mask) != 0u) {
            battle_func_0028df54(1u);
            return 1u;
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

// DECOMP_FUNC(0x002f74ec, 288)
extern "C" u32 ui_func_002f74ec() {
    const u32 slot = static_cast<u32>(engine_func_00296f60(0u));
    engine_func_00296f60(1u);

    const u32 kind = ui_func_00249bac();
    s32 start = 0;
    s32 count = 0;
    func_00249b54(kind, &start, &count);

    const s32 end = start + count;
    for (s32 i = start; i < end; ++i) {
        u8* const mgr = ui_func_00293c98();
        u8* const base = *reinterpret_cast<u8* const*>(mgr + 0x1FC0u);
        const u8* const entry = base + i * 0x288;
        const u32 flags = *reinterpret_cast<const u32*>(entry);
        if ((flags & 0x10u) == 0u && (flags & 1u) != 0u && (flags & 0x40u) == 0u) {
            const u16 val = *reinterpret_cast<const u16*>(entry + slot * 2u + 0x1F2u);
            const u32 top6 = static_cast<u32>(val) >> 10;
            if (top6 == 0u || top6 == 2u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    u8* const mgr = ui_func_00293c98();
    if (mgr[0x49C5u] != 0u) {
        const u8* const obj = battle_func_00249b0c(ui_func_00293c98());
        if (obj != nullptr) {
            const u16 val = *reinterpret_cast<const u16*>(obj + slot * 2u + 0x1F2u);
            const u32 top6 = static_cast<u32>(val) >> 10;
            if (top6 == 0u || top6 == 2u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

extern "C" u8* script_vm_func_0027eb98(u32);
extern "C" const u8* battle_func_002ae3f0(u32);

__attribute__((always_inline)) static inline bool check_skill_attr_table_00312028(
    const u8* base, u32 offset, u32 target_attr) {
    for (s32 i = 0; i < 8; ++i) {
        const u16 id = *reinterpret_cast<const u16*>(base + offset + static_cast<u32>(i) * 2u);
        const u8* const skill = battle_func_002ae3f0(id);
        if (skill != nullptr) {
            const u32 w28 = *reinterpret_cast<const u32*>(skill + 0x28u);
            const u32 attr = (w28 >> 12) & 0x1Fu;
            if (attr == target_attr) {
                return true;
            }
        }
    }
    return false;
}

// DECOMP_FUNC(0x00312028, 288)
extern "C" u32 battle_func_00312028() {
    const u32 target_attr = static_cast<u32>(engine_func_00296f60(0u));
    const u32 ctx_arg = *reinterpret_cast<const u32*>(0x0043427Cu);
    const u8* const ctx = script_vm_func_0027eb98(ctx_arg);
    const u8* const unit = *reinterpret_cast<const u8* const*>(ctx + 0x20u);

    const u8* const tbl1 = *reinterpret_cast<const u8* const*>(unit + 0x278u);
    if (tbl1 != nullptr && check_skill_attr_table_00312028(tbl1, 0x34u, target_attr)) {
        battle_func_0028df54(1u);
        return 1u;
    }

    const u8* const tbl2 = *reinterpret_cast<const u8* const*>(unit + 0x27Cu);
    if (tbl2 != nullptr && check_skill_attr_table_00312028(tbl2, 0x34u, target_attr)) {
        battle_func_0028df54(1u);
        return 1u;
    }

    if (*reinterpret_cast<const u32*>(unit + 0x284u) != 0u) {
        const u16 unit_id = *reinterpret_cast<const u16*>(unit + 0xCEu);
        const u8* const data = camp_func_002b9364(unit_id);
        if (check_skill_attr_table_00312028(data, 0x3Cu, target_attr)) {
            battle_func_0028df54(1u);
            return 1u;
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

extern "C" void engine_func_002c3aa8(void*);
extern "C" void func_0015a3f4(u32, u32);
extern "C" void engine_func_002c3a24(void*);

// DECOMP_FUNC(0x0034ee28, 288)
extern "C" void engine_func_0034ee28(u32 index) {
    u8* const state = reinterpret_cast<u8*>(0x0044D0F8u);
    const u32 count = *reinterpret_cast<const u32*>(state + 0x14u);
    if (count <= index) {
        return;
    }

    void* const mutex = reinterpret_cast<void*>(0x004C40F8u);
    engine_func_002c3aa8(mutex);

    u8* const base = *reinterpret_cast<u8* const*>(state + 0x08u);
    u8* const entry = base + index * 0x70u;
    func_0015a3f4(*reinterpret_cast<const u32*>(entry), 1u);

    const u32 tail = *reinterpret_cast<const u32*>(state + 0x1Cu);
    u8** const ring = reinterpret_cast<u8**>(0x004C4104u);
    for (u32 idx = tail; idx < *reinterpret_cast<const u32*>(state + 0x18u); ++idx) {
        const u32 slot = idx & 0x3Fu;
        if (ring[slot * 3u] == entry) {
            ring[slot * 3u] = nullptr;
        }
    }

    *reinterpret_cast<u32*>(entry + 0x44u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x48u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x4Cu) = 0u;
    *reinterpret_cast<u32*>(entry + 0x50u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x58u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x5Cu) = 0u;
    *reinterpret_cast<u32*>(entry + 0x60u) = 0u;
    *reinterpret_cast<u32*>(entry + 0x64u) = 0u;

    engine_func_002c3a24(mutex);
}

__attribute__((always_inline)) static inline u8* resolve_rel_ptr_0036f1b8(u8* field) {
    const s32 off = *reinterpret_cast<const s32*>(field);
    return (off != 0) ? (field + off) : nullptr;
}

// DECOMP_FUNC(0x0036f1b8, 288)
extern "C" void engine_func_0036f1b8(u8* self) {
    u8* const header = *reinterpret_cast<u8* const*>(self);
    u8* cur = resolve_rel_ptr_0036f1b8(header + 0x10u);
    const u32 outer_count = *reinterpret_cast<const u32*>(header + 0x0Cu);
    u8* const end = cur + outer_count * 4u;

    while (cur != end) {
        u8* const group = resolve_rel_ptr_0036f1b8(cur);
        const u32 inner_count = *reinterpret_cast<const u32*>(group);
        u32* const id_arr = reinterpret_cast<u32*>(resolve_rel_ptr_0036f1b8(group + 0x0Cu));

        for (u32 i = 0; i < inner_count; ++i) {
            u8* const item_arr = resolve_rel_ptr_0036f1b8(group + 4u);
            u8* const item = resolve_rel_ptr_0036f1b8(item_arr + i * 4u);

            if (item != nullptr) {
                const u32 res_handle = *reinterpret_cast<const u32*>(item + 0x18u);
                if (res_handle != 0u) {
                    u8* const obj = *reinterpret_cast<u8* const*>(group + 0x14u);
                    const u8* const vtbl = *reinterpret_cast<const u8* const*>(obj);
                    using ReleaseFn = void (*)(u8*, u32);
                    const ReleaseFn fn = *reinterpret_cast<const ReleaseFn*>(vtbl + 0x0Cu);
                    fn(obj, res_handle);
                    *reinterpret_cast<u32*>(item + 0x18u) = 0u;
                    *reinterpret_cast<u32*>(item + 0x1Cu) = 0u;
                }
            }

            const u32 cb_arg = *reinterpret_cast<const u32*>(item + 0x24u);
            const u32 id_val = id_arr[i];
            if (cb_arg != 0u) {
                using NotifyFn = void (*)(u32, u32, u32, u32);
                const NotifyFn notify = *reinterpret_cast<const NotifyFn*>(0x0044E334u);
                notify(cb_arg, 0x0102u, id_val, *reinterpret_cast<const u32*>(item + 0x20u));
                *reinterpret_cast<u32*>(item + 0x20u) = 0u;
            }
        }

        engine_func_002c4b30(id_arr, inner_count * 4u);
        *reinterpret_cast<u32*>(group + 0x14u) = 0u;
        *reinterpret_cast<u32*>(group + 0x10u) &= ~1u;
        cur += 4u;
    }
}

extern "C" void engine_func_002c3b48(void*, u32);
extern "C" void ui_func_002bcf58(void*, const void*, u32);
extern "C" void effObjectParticle_func_003137c4(void*, u32, void*);
extern "C" void script_vm_func_002a7aa0(u32);
extern "C" u8* engine_func_0028549c(u32, u32);
extern "C" void engine_func_0031cf9c(void*);

// DECOMP_FUNC(0x002d1550, 292)
extern "C" u8* engine_func_002d1550(u8* src) {
    const u8* const src_meta = *reinterpret_cast<const u8* const*>(src + 0x9Cu);
    u8* const r6 = *reinterpret_cast<u8* const*>(src_meta + 0x24u);
    u32 w = *reinterpret_cast<const u32*>(r6 + 0x20u);
    if (w == 0u) {
        w = *reinterpret_cast<const u32*>(r6 + 0xB8u);
    }
    const u32 h = *reinterpret_cast<const u32*>(r6 + 0x24u);
    u32 count = w * h;
    if (count > 0x64u) {
        count = 0x64u;
    }

    u8* const dst = reinterpret_cast<u8*>(engine_func_002c34a4(0x10000u, 0x100u, 0u, 0xA8u, 0x10u, 1u));
    engine_func_002c3b48(dst, 0xA8u);
    *reinterpret_cast<u32*>(dst + 0u) = count;
    *reinterpret_cast<s32*>(dst + 4u) = -1;
    *reinterpret_cast<f32*>(dst + 8u) = 1.0f;
    ui_func_002bcf58(dst + 0x10u, src + 0x10u, 0x44u);

    const u16 id = *reinterpret_cast<const u16*>(*reinterpret_cast<const u8* const*>(src + 0x9Cu));
    effObjectParticle_func_003137c4(dst, id, r6);

    const u8* const dst_meta = *reinterpret_cast<const u8* const*>(dst + 0x9Cu);
    if (*reinterpret_cast<const u32*>(dst_meta + 8u) == 0u) {
        return dst;
    }

    const u16 kind = *reinterpret_cast<const u16*>(src + 0x0Cu);
    if (kind == 3u) {
        const u32 old_54 = *reinterpret_cast<const u32*>(dst + 0x54u);
        if (old_54 != 0u) {
            script_vm_func_002a7aa0(old_54);
        }
        u8* const new_54 = engine_func_0028549c(*reinterpret_cast<const u32*>(src + 0x54u), 0u);
        *reinterpret_cast<u8**>(dst + 0x54u) = new_54;
        u8* p = *reinterpret_cast<u8* const*>(new_54 + 8u);
        p = *reinterpret_cast<u8* const*>(p + 0x2Cu);
        p = *reinterpret_cast<u8* const*>(p + 0x220u);
        p = *reinterpret_cast<u8* const*>(p + 8u);
        *reinterpret_cast<u32*>(p + 0x28u) = 1u;
    }

    *reinterpret_cast<u16*>(dst + 0x0Cu) = *reinterpret_cast<const u16*>(src + 0x0Cu);
    engine_func_0031cf9c(dst);
    return dst;
}

extern "C" u8* engine_func_0024c5ec(u8*);
extern "C" u8* engine_func_0024c60c(u8*);
extern "C" void engine_func_002c5ff4(void*, void*, u32);

// DECOMP_FUNC(0x002fade4, 292)
extern "C" u8* effPolygonWind_func_002fade4(u8* src) {
    u8* r5 = engine_func_0024c5ec(src);
    const u16 kind1c = *reinterpret_cast<const u16*>(src + 0x1Cu);
    if (kind1c != 1u && kind1c == 4u) {
        r5 = nullptr;
    }

    u8* const r6 = engine_func_0024c60c(src);
    const u16 idx = *reinterpret_cast<const u16*>(src + 0x0Cu);
    const u8* const entry = reinterpret_cast<const u8*>(0x00472840u) + idx * 28u;
    const u32 extra_size = *reinterpret_cast<const u32*>(entry + 0x18u);

    u8* const dst = reinterpret_cast<u8*>(
        engine_func_002c34a4(0x10000u, 0x100u, 0u, extra_size + 0x50u, 0x10u, 1u));
    *reinterpret_cast<s32*>(dst + 0x30u) = -1;
    *reinterpret_cast<u8**>(dst + 0x40u) = dst + 0x50u;
    *reinterpret_cast<u32*>(dst + 0x34u) = 0u;
    *reinterpret_cast<u32*>(dst + 0x38u) = idx;

    const u32* const src_vec = reinterpret_cast<const u32*>(0x00472520u);
    u32* const dst_vec = reinterpret_cast<u32*>(dst + 0x20u);
    for (u32 i = 0; i < 4u; ++i) {
        dst_vec[i] = src_vec[i];
    }

    *reinterpret_cast<u32*>(dst + 0x00u) = 0u;
    *reinterpret_cast<u32*>(dst + 0x04u) = 0u;
    *reinterpret_cast<u32*>(dst + 0x08u) = 0u;
    *reinterpret_cast<f32*>(dst + 0x0Cu) = 1.0f;
    *reinterpret_cast<u32*>(dst + 0x10u) = 0u;
    *reinterpret_cast<u32*>(dst + 0x14u) = 0u;
    *reinterpret_cast<u32*>(dst + 0x18u) = 0u;
    *reinterpret_cast<f32*>(dst + 0x1Cu) = 1.0f;

    engine_func_002c5ff4(dst + 0x50u, r6, extra_size);

    using Fn1 = u32 (*)(u8*, u8*);
    const Fn1 fn1 = *reinterpret_cast<const Fn1*>(entry + 4u);
    *reinterpret_cast<u32*>(dst + 0x3Cu) = fn1(r6, r5);

    using Fn2 = void (*)(u8*);
    const Fn2 fn2 = *reinterpret_cast<const Fn2*>(entry);
    fn2(dst);

    return dst;
}

// DECOMP_FUNC(0x002ff4c4, 292)
extern "C" u32 engine_func_002ff4c4() {
    const u16 target_id = static_cast<u16>(engine_func_00296f60(0u));
    const u32 bit_idx = static_cast<u32>(engine_func_00296f60(1u));
    engine_func_00296f60(2u);

    const u32 kind = ui_func_00249bac();
    s32 start = 0;
    s32 count = 0;
    func_00249b54(kind, &start, &count);

    const u32 mask = 1u << bit_idx;
    for (s32 i = start; i < start + count; ++i) {
        u8* const mgr = ui_func_00293c98();
        u8* const base = *reinterpret_cast<u8* const*>(mgr + 0x1FC0u);
        const u8* const entry = base + i * 0x288;
        const u32 flags = *reinterpret_cast<const u32*>(entry);
        if ((flags & 0x10u) == 0u && (flags & 1u) != 0u && (flags & 0x40u) == 0u &&
            *reinterpret_cast<const u16*>(entry + 0xCEu) == target_id) {
            if ((*reinterpret_cast<const u16*>(entry + 0x1C6u) & mask) != 0u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    u8* const mgr = ui_func_00293c98();
    if (mgr[0x49C5u] != 0u) {
        const u8* const obj = battle_func_00249b0c(ui_func_00293c98());
        if (obj != nullptr && (*reinterpret_cast<const u16*>(obj + 0x1C6u) & mask) != 0u) {
            battle_func_0028df54(1u);
            return 1u;
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

// DECOMP_FUNC(0x002ff928, 292)
extern "C" u32 engine_func_002ff928() {
    const u16 target_id = static_cast<u16>(engine_func_00296f60(0u));
    const s32 min_val = engine_func_00296f60(1u);
    engine_func_00296f60(2u);

    const u32 kind = ui_func_00249bac();
    s32 start = 0;
    s32 count = 0;
    func_00249b54(kind, &start, &count);

    for (s32 i = start; i < start + count; ++i) {
        u8* const mgr = ui_func_00293c98();
        u8* const base = *reinterpret_cast<u8* const*>(mgr + 0x1FC0u);
        const u8* const entry = base + i * 0x288;
        const u32 flags = *reinterpret_cast<const u32*>(entry);
        if ((flags & 0x10u) == 0u && (flags & 1u) != 0u && (flags & 0x40u) == 0u &&
            *reinterpret_cast<const u16*>(entry + 0xCEu) == target_id) {
            const s32 val = static_cast<s32>(*reinterpret_cast<const u16*>(entry + 0x1CCu));
            if (val >= min_val) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    u8* const mgr = ui_func_00293c98();
    if (mgr[0x49C5u] != 0u) {
        const u8* const obj = battle_func_00249b0c(ui_func_00293c98());
        if (obj != nullptr && *reinterpret_cast<const u16*>(obj + 0xCEu) == target_id &&
            static_cast<s32>(*reinterpret_cast<const u16*>(obj + 0x1CCu)) >= min_val) {
            battle_func_0028df54(1u);
            return 1u;
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

extern "C" void func_003fb348(void*, void*, const void*, const void*);
extern "C" void func_0022c6f8(void*, u32, u32);

// DECOMP_FUNC(0x003b2410, 296)
extern "C" u32 func_003b2410(u8* self, u8* stream) {
    u8** const stream_slot = reinterpret_cast<u8**>(self + 0x1470u);
    if (*stream_slot != nullptr) {
        const u32 ptr_1428 = *reinterpret_cast<const u32*>(self + 0x1428u);
        const u32 val_8 = *reinterpret_cast<const u32*>(ptr_1428 + 8u);
        u8 tmp[8];
        func_003fb348(tmp, self + 0x1414u, &val_8, &ptr_1428);

        func_0022c6f8(self + 0x1434u, 0u, *reinterpret_cast<const u32*>(self + 0x1440u));
        *reinterpret_cast<u32*>(self + 0x1440u) = 0u;
        *reinterpret_cast<u32*>(self + 0x00u) = 0u;
        *reinterpret_cast<u32*>(self + 0x04u) = 0u;
        *reinterpret_cast<u32*>(self + 0x1478u) = 0x40u;
        self[0x1485u] = 1u;
        self[0x1486u] = 0u;
    }

    *stream_slot = stream;
    using StreamCheckFn = u32 (*)(u8*);
    const u8* const vtbl = *reinterpret_cast<const u8* const*>(stream);
    const StreamCheckFn check_fn = *reinterpret_cast<const StreamCheckFn*>(vtbl + 0x0Cu);
    if (check_fn(stream) == 0u) {
        return 0x41u;
    }

    u8* const cur_stream = *stream_slot;
    using StreamByteFn = u8 (*)(u8*);
    const u8* const vtbl2 = *reinterpret_cast<const u8* const*>(cur_stream);
    const StreamByteFn byte_fn = *reinterpret_cast<const StreamByteFn*>(vtbl2 + 4u);
    self[0x1488u] = byte_fn(cur_stream);

    *reinterpret_cast<u32*>(self + 0x00u) = 0u;
    *reinterpret_cast<u32*>(self + 0x04u) = 0u;
    *reinterpret_cast<u32*>(self + 0x08u) = 0u;
    *reinterpret_cast<u32*>(self + 0x0Cu) = 0u;
    *reinterpret_cast<u32*>(self + 0x1478u) = 0x40u;
    *reinterpret_cast<u32*>(self + 0x147Cu) = 0x10000u;
    self[0x1487u] = 0u;
    self[0x1489u] = 0u;
    return 0u;
}

// DECOMP_FUNC(0x002fdd60, 304)
extern "C" s32 ui_func_002fdd60(s32 idx) {
    const s32 limit = *reinterpret_cast<const s32*>(0x00433278u);
    if (limit - idx - 1 < 0) {
        return 0;
    }

    const u8* const entry = reinterpret_cast<const u8*>(0x00478000u) + idx * 0x148;
    u32 max_val = 0u;
    for (u32 k = 0u; k < 6u; ++k) {
        const u32 v = *reinterpret_cast<const u32*>(entry + 0x30u + k * 0x18u);
        if (v > max_val) {
            max_val = v;
        }
    }

    s32 best = static_cast<s32>(max_val);
    const s32 item_count = *reinterpret_cast<const s32*>(entry + 0x28u);
    if (item_count > 0) {
        const u8* const rec_base = *reinterpret_cast<const u8* const*>(entry + 0x24u);
        const u8* const items = *reinterpret_cast<const u8* const*>(entry + 0x13Cu);
        u8 buf[0x348];

        for (s32 i = 0; i < item_count; ++i) {
            const u8* const item = items + i * 20;
            const s32 rec_idx = *reinterpret_cast<const s32*>(item);
            ui_func_002bcf58(buf, rec_base + rec_idx * 0x348, 0x348u);

            const u8 kind = buf[0x344];
            s32 a = *reinterpret_cast<const s16*>(item + 6);
            if (a < 1) {
                a = 1;
            }
            const s32 b = *reinterpret_cast<const s16*>(item + 4);
            s32 c = 0;
            if (kind == 0u) {
                c = static_cast<s16>(*reinterpret_cast<const u16*>(buf + 0xFC));
            } else if (kind == 1u || kind == 2u || kind == 3u) {
                c = static_cast<s16>(*reinterpret_cast<const u16*>(buf + 0x16C));
            }

            const s32 score = a * c + b;
            if (score > best) {
                best = score;
            }
        }
    }

    return best;
}

// DECOMP_FUNC(0x002ffa4c, 304)
extern "C" u32 engine_func_002ffa4c() {
    const u16 target_id = static_cast<u16>(engine_func_00296f60(0u));
    const u32 slot = static_cast<u32>(engine_func_00296f60(1u));
    engine_func_00296f60(2u);

    const u32 kind = ui_func_00249bac();
    s32 start = 0;
    s32 count = 0;
    func_00249b54(kind, &start, &count);

    for (s32 i = start; i < start + count; ++i) {
        u8* const mgr = ui_func_00293c98();
        u8* const base = *reinterpret_cast<u8* const*>(mgr + 0x1FC0u);
        const u8* const entry = base + i * 0x288;
        const u32 flags = *reinterpret_cast<const u32*>(entry);
        if ((flags & 0x10u) == 0u && (flags & 1u) != 0u && (flags & 0x40u) == 0u &&
            *reinterpret_cast<const u16*>(entry + 0xCEu) == target_id) {
            const u16 val = *reinterpret_cast<const u16*>(entry + slot * 2u + 0x1F2u);
            if ((static_cast<u32>(val) >> 10) == 2u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    u8* const mgr = ui_func_00293c98();
    if (mgr[0x49C5u] != 0u) {
        const u8* const obj = battle_func_00249b0c(ui_func_00293c98());
        if (obj != nullptr && *reinterpret_cast<const u16*>(obj + 0xCEu) == target_id) {
            const u16 val = *reinterpret_cast<const u16*>(obj + slot * 2u + 0x1F2u);
            if ((static_cast<u32>(val) >> 10) == 2u) {
                battle_func_0028df54(1u);
                return 1u;
            }
        }
    }

    battle_func_0028df54(0u);
    return 1u;
}

extern "C" const u8* camp_func_002b4854(u32);
extern "C" const u8* ui_func_0027dca0(u8*, s32);

// DECOMP_FUNC(0x003bce98, 304)
extern "C" u32 ui_func_003bce98(u32 skill_id, u32 item_id, u32 /*unused*/, s32 unit_idx) {
    const u8* const skill = battle_func_002ae3f0(skill_id);
    const u8* const item = camp_func_002b4854(item_id);
    if (skill == nullptr && item == nullptr) {
        return 0u;
    }
    if (skill != nullptr && (*reinterpret_cast<const u32*>(skill + 0x38u) & 0x7Fu) == 0u) {
        return 0u;
    }
    if (item != nullptr && (item[0x6Au] & 0x7Fu) == 0u) {
        return 0u;
    }

    u32 kind = 0u;
    if (skill != nullptr) {
        kind = *reinterpret_cast<const u32*>(skill + 0x38u) & 0x7Fu;
    } else if (item != nullptr) {
        kind = static_cast<u32>(item[0x6Au] & 0x7Fu);
    }

    u32 mask = 0u;
    switch (kind) {
        case 12u:
            mask = 0x3E0u;
            break;
        case 14u:
            mask = 0x7E2u;
            break;
        case 17u:
            mask = 0x3E2u;
            break;
        case 18u:
            mask = 0x1C0u;
            break;
        case 21u:
            mask = 0x220u;
            break;
        default:
            mask = (kind < 32u) ? (1u << kind) : 0u;
            break;
    }

    u16 unit_flags = 0u;
    if (unit_idx < 0x6D) {
        const u8* const unit = ui_func_0027dca0(ui_func_00293c98(), unit_idx);
        unit_flags = *reinterpret_cast<const u16*>(unit + 0xFAu);
    } else {
        const u8* const unit = camp_func_002a89e4(unit_idx - 0x6D);
        unit_flags = *reinterpret_cast<const u16*>(unit + 0x44u);
    }

    return ((unit_flags & mask) != 0u) ? mask : 0u;
}

extern "C" u32 engine_func_002bf85c(u8*);
extern "C" u32 engine_func_00141940(u8*, u32);
extern "C" u32 script_vm_func_00266e10(u32);
extern "C" u32 func_002c1f44(u32);
extern "C" u32 func_002bcdf8(void*, void*, u32, u32);

// DECOMP_FUNC(0x002cbfdc, 308)
extern "C" u32 script_vm_func_002cbfdc(u32 arg0, u32 slot) {
    u8* const base = reinterpret_cast<u8*>(0x004E1F68u);
    u8* const r4 = base + 0x784u;
    const u8* const p = *reinterpret_cast<const u8* const*>(base + 0x1204u);
    if (base[0x11CCu] == 0u || *reinterpret_cast<const u32*>(p + 0x10u) == 0u) {
        return 0u;
    }
    if (slot >= 0x10u) {
        return 0u;
    }
    if (engine_func_002bf85c(base) == 0u) {
        return 0u;
    }
    if (engine_func_00141940(base, arg0) == 0u) {
        return 0u;
    }
    if (script_vm_func_00266e10(slot) != 0u) {
        return 0u;
    }
    if (func_002c1f44(arg0) == 0u) {
        return 0u;
    }

    u8* const slot_obj = r4 + slot * 0x84u;
    const u32 res = func_002bcdf8(slot_obj + 0x3Cu, r4 + 0x87Cu + slot * 4u, arg0, 0u);
    const u32 ok = ((res & 0xFFu) == 0u) ? 1u : 0u;

    const u8 b = r4[0xA49u];
    f32 f = 0.0f;
    if (b != 0u) {
        const u32 scale_bits = 0x3C810204u;
        f32 scale = 0.0f;
        __builtin_memcpy(&scale, &scale_bits, sizeof(scale));
        f = 1.0f + (static_cast<f32>(b) - 64.0f) * scale;
        if (f > 1.0f) {
            f = 1.0f;
        }
    }
    *reinterpret_cast<f32*>(slot_obj + 0x84u) = f;

    if (ok != 0u) {
        *reinterpret_cast<u32*>(r4 + 0xA40u) |= (1u << slot);
    }

    return ok;
}

extern "C" s32 engine_func_002b9408(const char*, u32, u32*);
extern "C" u32 engine_func_002c6388(u16*, const char*, s32, u32*);
extern "C" s32 engine_func_002bb8e4(void*, const u16*, u32);
extern "C" void engine_func_002bce48();
extern "C" void helper_S4FsReader_func_0034e028(void*, void*, void*);
extern "C" u32 nn_sdk_func_0034e344(void*);
extern "C" void nn_sdk_func_003f691c(void*, u32, void*);
extern "C" void helper_S4Player_func_003516a8(void*, void*, void*, void*, void*, void*);
extern "C" void nn_sdk_func_00351698(void*);

// DECOMP_FUNC(0x0032b5f8, 308)
extern "C" void nn_sdk_func_0032b5f8(const char* path) {
    u16 utf16_buf[264];
    u32 conv_state[2] = {0u, 0u};
    using InitConvFn = u32 (*)(u32*);
    reinterpret_cast<InitConvFn>(0x002B9427u)(&conv_state[0]);

    u16* dst = utf16_buf;
    const char* cur = path;
    for (;;) {
        const s32 step = engine_func_002b9408(cur, 0x105u, &conv_state[0]);
        if (step == 0) {
            break;
        }
        if (engine_func_002c6388(dst, cur, step, &conv_state[0]) == 0u) {
            break;
        }
        ++dst;
        cur += step;
    }
    *dst = 0u;

    u8* const fs_reader_ctx = reinterpret_cast<u8*>(0x004C40E4u);
    *reinterpret_cast<u32*>(fs_reader_ctx + 0x04u) = 0u;
    *reinterpret_cast<u32*>(fs_reader_ctx + 0x08u) = 0u;
    *reinterpret_cast<u32*>(fs_reader_ctx + 0x0Cu) = 0u;
    *reinterpret_cast<u32*>(fs_reader_ctx + 0x10u) = 0u;

    if (engine_func_002bb8e4(fs_reader_ctx, utf16_buf, 1u) < 0) {
        engine_func_002bce48();
    }

    helper_S4FsReader_func_0034e028(
        reinterpret_cast<void*>(0x004C4080u),
        reinterpret_cast<void*>(0x004C40E0u),
        reinterpret_cast<void*>(0x004C3A38u));
    const u32 handle = nn_sdk_func_0034e344(reinterpret_cast<void*>(0x004C4080u));
    nn_sdk_func_003f691c(
        reinterpret_cast<void*>(0x0044D024u),
        handle,
        reinterpret_cast<void*>(0x004C4080u));

    void* const player = reinterpret_cast<void*>(0x004C3B20u);
    helper_S4Player_func_003516a8(
        player,
        reinterpret_cast<void*>(0x004C3A38u),
        reinterpret_cast<void*>(0x0044D024u),
        reinterpret_cast<void*>(0x0044D030u),
        reinterpret_cast<void*>(0x004C3A50u),
        reinterpret_cast<void*>(0x004C3AF8u));

    for (;;) {
        nn_sdk_func_00351698(player);
        const u32 status = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(player) + 0x0Cu);
        if (status == 7u || status == 1u) {
            break;
        }
    }
}

extern "C" void script_vm_func_002aeb2c(u32, u32);
extern "C" void engine_func_002741f4();
extern "C" void engine_func_002a4ef0(u32);
extern "C" void PlaceWin_Dismiss();

__attribute__((always_inline)) static inline void clear_vm_003b8d2c(u8* self, u32 offset) {
    u8** const slot = reinterpret_cast<u8**>(self + offset);
    if (*slot != nullptr) {
        script_vm_func_002a755c(*slot);
        *slot = nullptr;
    }
}

__attribute__((always_inline)) static inline void clear_handle_003b8d2c(u8* self, u32 offset) {
    u32* const slot = reinterpret_cast<u32*>(self + offset);
    if (*slot != 0u) {
        engine_func_002c4360(*slot);
        *slot = 0u;
    }
}

// DECOMP_FUNC(0x003b8d2c, 308)
extern "C" void engine_func_003b8d2c(u8* self) {
    clear_vm_003b8d2c(self, 0xD74u);
    clear_handle_003b8d2c(self, 0xD6Cu);
    clear_handle_003b8d2c(self, 0xD70u);
    clear_vm_003b8d2c(self, 0xD9Cu);
    clear_handle_003b8d2c(self, 0xD94u);
    clear_handle_003b8d2c(self, 0xD98u);

    script_vm_func_002aeb2c(0x21u, *reinterpret_cast<const u32*>(self + 0x90u));
    engine_func_002741f4();

    if (self[0xE58u] != 0u && reinterpret_cast<const u8*>(0x0049F91Cu)[0x34u] == 0u) {
        self[0xE58u] = 0u;
        engine_func_002a4ef0(*reinterpret_cast<const u32*>(self + 0xE5Cu));
        for (s32 i = 0; i < 10; ++i) {
            clear_handle_003b8d2c(self, 0xE60u + static_cast<u32>(i) * 4u);
        }
    }

    if (self[0xDACu] == 0u) {
        PlaceWin_Dismiss();
    }
}

// DECOMP_FUNC(0x002c28f4, 312)
extern "C" void battle_func_002c28f4(s32 count, u32* out_ids) {
    if (count <= 0) {
        return;
    }

    u8* const table_base = reinterpret_cast<u8*>(0x004C6290u);
    u8* const state_base = reinterpret_cast<u8*>(0x0044E330u);
    using AllocFn = u8* (*)(u32, u32, u32, u32);

    for (s32 i = 0; i < count; ++i) {
        const AllocFn alloc = *reinterpret_cast<const AllocFn*>(state_base);
        u8* const node = (alloc != nullptr) ? alloc(0x10000u, 0x100u, 0u, 0x1Cu) : nullptr;
        for (u32 w = 0u; w < 7u; ++w) {
            reinterpret_cast<u32*>(node)[w] = 0u;
        }

        u32 id = *reinterpret_cast<const u32*>(state_base + 0x0Cu);
        for (;;) {
            const u32 bucket = id & 0x1Fu;
            u8** const head_slot = reinterpret_cast<u8**>(table_base + 0xA4u + bucket * 4u);
            u8* prev = nullptr;
            u8* cur = *head_slot;
            bool collision = false;

            while (cur != nullptr) {
                const u32 cur_id = *reinterpret_cast<const u32*>(cur);
                if (cur_id == id) {
                    collision = true;
                    break;
                }
                if (cur_id > id) {
                    break;
                }
                prev = cur;
                cur = *reinterpret_cast<u8* const*>(cur + 0x18u);
            }

            if (collision) {
                ++id;
                continue;
            }

            *reinterpret_cast<u32*>(node) = id;
            *reinterpret_cast<u8**>(node + 0x18u) = cur;
            if (prev != nullptr) {
                *reinterpret_cast<u8**>(prev + 0x18u) = node;
            } else {
                *head_slot = node;
            }
            out_ids[i] = id;
            break;
        }

        *reinterpret_cast<u32*>(state_base + 0x0Cu) = id + 1u;
    }
}

extern "C" void ui_func_002c3ba8(u8*);
extern "C" u32 script_vm_func_002bef14();
extern "C" u32 ui_func_002c5f7c(u32, u32);
extern "C" u32 battle_func_002bf41c(u32);
extern "C" void ui_func_002857f4(u32, u32, u32);
extern "C" void ui_func_002c1b64(u8*);
extern "C" void ui_func_002c1abc(u8*);

// DECOMP_FUNC(0x003a39f8, 312)
extern "C" void ui_func_003a39f8(u8* self) {
    const s32 mode = *reinterpret_cast<const s32*>(self + 4u);
    if (mode <= 0 || mode >= 0x12) {
        return;
    }

    u8* const* const g_ptr = reinterpret_cast<u8* const*>(0x0044EA00u);
    ui_func_002c3ba8(*g_ptr);
    script_vm_func_002bef14();
    const u32 new_val = ui_func_002c5f7c(1u, 0u);

    using NotifyFn = void (*)(u32);
    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 prev_val = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx + 1u;
        *reinterpret_cast<u32*>(stk + 8u + (idx + 1u) * 4u) = new_val;
        if (stk[0x18u] != 0u || prev_val != new_val) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(new_val);
            stk[0x18u] = 0u;
        }
    }

    const u32 f1 = *reinterpret_cast<const u32*>(self + 0x15D40u);
    if (battle_func_002bf41c(f1) != 0u) {
        ui_func_002857f4(f1, 0u, 0u);
    }
    const u32 f2 = *reinterpret_cast<const u32*>(self + 0x15D44u);
    if (battle_func_002bf41c(f2) != 0u) {
        ui_func_002857f4(f2, 0u, 0u);
    }

    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 old_top = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx - 1u;
        const u32 restored = *reinterpret_cast<const u32*>(stk + 8u + (idx - 1u) * 4u);
        if (stk[0x18u] != 0u || old_top != restored) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(restored);
            stk[0x18u] = 0u;
        }
    }

    ui_func_002c1b64(*g_ptr);
    ui_func_002c1abc(*g_ptr);
}

extern "C" void engine_func_002bc014(void*);
extern "C" void ui_func_002bbdac(u8*, void*, void*, void*);
extern "C" void ui_func_002bbd58(u32, void*);

__attribute__((always_inline)) static inline bool is_identity_mat4_002c1b64(const u8* mat_ptr) {
    const u32* const u = reinterpret_cast<const u32*>(mat_ptr);
    const f32* const f = reinterpret_cast<const f32*>(mat_ptr);
    if (u[0] != 0x3F800000u || f[1] != 0.0f || f[2] != 0.0f || f[3] != 0.0f) {
        return false;
    }
    if (f[4] != 0.0f || u[5] != 0x3F800000u || f[6] != 0.0f || f[7] != 0.0f) {
        return false;
    }
    if (f[8] != 0.0f || f[9] != 0.0f || u[10] != 0x3F800000u || f[11] != 0.0f) {
        return false;
    }
    if (f[12] != 0.0f || f[13] != 0.0f || f[14] != 0.0f || u[15] != 0x3F800000u) {
        return false;
    }
    return true;
}

// DECOMP_FUNC(0x002c1b64, 316)
extern "C" void ui_func_002c1b64(u8* self) {
    if (self[0x5B0u] == 0u && is_identity_mat4_002c1b64(self + 0x530u)) {
        return;
    }

    engine_func_002bc014(self + 0x530u);
    engine_func_002bc014(self + 0x570u);
    ui_func_002bbdac(self, self + 0x114Cu, self + 0x110Cu, self + 0x530u);
    ui_func_002bbd58(*reinterpret_cast<const u32*>(self + 0x52Cu), self + 0x118Cu);
    self[0x5B0u] = 0u;
}

// DECOMP_FUNC(0x0033d4dc, 316)
extern "C" void camp_func_0033d4dc(u8* self, const u8* src_items, u32 count) {
    if (count > 9u) {
        count = 9u;
    }
    *reinterpret_cast<u32*>(self + 0x2F4u) = count;

    for (u32 i = 0u; i < count; ++i) {
        const u32* const s = reinterpret_cast<const u32*>(src_items + i * 24u);
        u32* const d = reinterpret_cast<u32*>(self + i * 0x54u + 0x3Cu);
        for (u32 w = 0u; w < 6u; ++w) {
            d[w] = s[w];
        }
    }

    *reinterpret_cast<s32*>(self + 0x2F8u) = -1;
    *reinterpret_cast<s32*>(self + 0x2FCu) = -1;

    for (u32 i = 0u; i < count; ++i) {
        u8* const slot = self + i * 0x54u;
        *reinterpret_cast<u32*>(slot + 0x34u) = 0u;
        slot[0x38u] = 1u;
        *reinterpret_cast<u32*>(slot + 0x2Cu) = 0u;
        *reinterpret_cast<u32*>(slot + 0x30u) = 0u;

        const u16 bits = *reinterpret_cast<const u16*>(slot + 0x4Cu);
        for (u32 bit = 0u; bit < 11u; ++bit) {
            if ((bits & (1u << bit)) != 0u) {
                const u32 n = *reinterpret_cast<const u32*>(slot + 0x2Cu);
                *reinterpret_cast<u32*>(slot + n * 4u) = bit;
                *reinterpret_cast<u32*>(slot + 0x2Cu) = n + 1u;
            }
        }

        if (slot[0x40u] != 0u) {
            const u32 kind = *reinterpret_cast<const u32*>(slot + 0x44u);
            const s32 val = *reinterpret_cast<const s32*>(slot + 0x48u);
            if (kind == 1u) {
                const s32 cur = *reinterpret_cast<const s32*>(self + 0x2F8u);
                if (val > cur) {
                    *reinterpret_cast<s32*>(self + 0x2F8u) = val;
                }
            } else {
                const s32 cur = *reinterpret_cast<const s32*>(self + 0x2FCu);
                if (val > cur) {
                    *reinterpret_cast<s32*>(self + 0x2FCu) = val;
                }
            }
        }
    }

    *reinterpret_cast<s32*>(self + 0x2F8u) += 1;
    *reinterpret_cast<s32*>(self + 0x2FCu) += 1;
}

extern "C" u8* ui_func_002c0ac8();
extern "C" void ui_func_002bf710(f32);
extern "C" void ui_func_002bf460(u32, u32, u32, u32, u32, u32);

// DECOMP_FUNC(0x0038ac90, 316)
extern "C" u32 ui_func_0038ac90() {
    u8* const r5 = ui_func_002c0ac8();
    if (r5[0x415u] == 0u || (*reinterpret_cast<const u32*>(r5) & 0x10u) == 0u) {
        return 0u;
    }

    u8* const* const g_ptr = reinterpret_cast<u8* const*>(0x0044EA00u);
    const u32 new_val = ui_func_002c5f7c(1u, 0u);

    using NotifyFn = void (*)(u32);
    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 prev_val = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx + 1u;
        *reinterpret_cast<u32*>(stk + 8u + (idx + 1u) * 4u) = new_val;
        if (stk[0x18u] != 0u || prev_val != new_val) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(new_val);
            stk[0x18u] = 0u;
        }
    }

    ui_func_002bf710(*reinterpret_cast<const f32*>(r5 + 0x460u));
    ui_func_002bf460(2u, 0xEu, 0x14Fu, 0u, 0u, 6u);
    ui_func_002bf710(1.0f);

    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 old_top = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx - 1u;
        const u32 restored = *reinterpret_cast<const u32*>(stk + 8u + (idx - 1u) * 4u);
        if (stk[0x18u] != 0u || old_top != restored) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(restored);
            stk[0x18u] = 0u;
        }
    }

    script_vm_func_002bef14();
    ui_func_002c1b64(*g_ptr);
    ui_func_002c1abc(*g_ptr);
    return 0u;
}

extern "C" void camp_func_002a6214(u32, u32);
extern "C" u32 script_vm_func_002c5e2c(const char*);

// DECOMP_FUNC(0x003b84e4, 320)
extern "C" void script_vm_func_003b84e4(u8* self) {
    const s32 mode = *reinterpret_cast<const s16*>(self + 0x3Cu);
    switch (mode) {
        case 0:
        case 1:
            *reinterpret_cast<u32*>(self + 0x90u) = 0u;
            *reinterpret_cast<u32*>(self + 0x94u) = 0u;
            break;
        case 2:
        case 5:
            *reinterpret_cast<u32*>(self + 0x90u) = 1u;
            *reinterpret_cast<u32*>(self + 0x94u) = 0x3E8u;
            break;
        case 3:
        case 4:
            *reinterpret_cast<u32*>(self + 0x90u) = 2u;
            *reinterpret_cast<u32*>(self + 0x94u) = 0x7D0u;
            break;
        default:
            break;
    }

    camp_func_002a6214(0x21u, *reinterpret_cast<const u32*>(self + 0x90u));

    char buf1[0x20];
    char buf2[0x24];
    const s32 m1 = *reinterpret_cast<const s16*>(self + 0x3Cu);
    ui_func_002be7fc(buf1, reinterpret_cast<const char*>(0x00404E98u), m1, m1);
    const s32 m2 = *reinterpret_cast<const s16*>(self + 0x3Cu);
    ui_func_002be7fc(buf2, reinterpret_cast<const char*>(0x00404E80u), m2, m2);

    script_vm_func_00297704(reinterpret_cast<u8*>(buf1), self + 0xD6Cu, 0u);
    script_vm_func_00297704(reinterpret_cast<u8*>(buf2), self + 0xD70u, 0u);

    const u32 h0 = script_vm_func_002c5e2c(reinterpret_cast<const char*>(0x00404E68u));
    *reinterpret_cast<u32*>(self + 0xD94u) = h0;
    const u32 h1 = script_vm_func_002c5e2c(reinterpret_cast<const char*>(0x00404E50u));
    *reinterpret_cast<u32*>(self + 0xD98u) = h1;
    *reinterpret_cast<u8**>(self + 0xD9Cu) = scrScriptProcess_func_002972f8(h0, h1);

    switch (*reinterpret_cast<const s16*>(self + 0x3Cu)) {
        case 0:
        case 4:
        case 5:
            *reinterpret_cast<u32*>(self + 0x20u) |= 0x10000000u;
            break;
        case 1:
        case 2:
        case 3:
            *reinterpret_cast<u32*>(self + 0x20u) &= ~0x10000000u;
            break;
        default:
            break;
    }
}

extern "C" u32 func_00193b54();
extern "C" f32 ui_func_002ba46c(u8*, f32);

// DECOMP_FUNC(0x00311350, 324)
extern "C" u32 ui_func_00311350() {
    if (func_00193b54() == 0u) {
        return 0u;
    }

    u8* const* const g_ptr = reinterpret_cast<u8* const*>(0x0044EA00u);
    ui_func_002c3ba8(*g_ptr);
    const u32 new_val = ui_func_002c5f7c(1u, 0u);

    using NotifyFn = void (*)(u32);
    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 prev_val = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx + 1u;
        *reinterpret_cast<u32*>(stk + 8u + (idx + 1u) * 4u) = new_val;
        if (stk[0x18u] != 0u || prev_val != new_val) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(new_val);
            stk[0x18u] = 0u;
        }
    }

    ui_func_002bf710(1.0f);
    script_vm_func_002bef14();

    const u32 scale_bits = 0x3E8A3D71u;
    f32 scale = 0.0f;
    __builtin_memcpy(&scale, &scale_bits, sizeof(scale));
    const f32 res_f = ui_func_002ba46c(*g_ptr, scale);
    const s32 r3_val = static_cast<s32>(res_f);
    const u32 r2_val = static_cast<u32>(*reinterpret_cast<const u16*>(0x0043E2F0u + 6u)) + 0x185u;
    ui_func_002bf460(2u, 0xEu, r2_val, static_cast<u32>(r3_val), 0u, 6u);

    {
        u8* const stk = *g_ptr + 0x124Cu;
        const u32 idx = *reinterpret_cast<const u32*>(stk);
        const u32 old_top = *reinterpret_cast<const u32*>(stk + 8u + idx * 4u);
        *reinterpret_cast<u32*>(stk) = idx - 1u;
        const u32 restored = *reinterpret_cast<const u32*>(stk + 8u + (idx - 1u) * 4u);
        if (stk[0x18u] != 0u || old_top != restored) {
            (*reinterpret_cast<const NotifyFn*>(stk + 0x1Cu))(restored);
            stk[0x18u] = 0u;
        }
    }

    ui_func_002bf710(1.0f);
    script_vm_func_002bef14();
    return 0u;
}

extern "C" u32 engine_func_00263534(u32, u32, u32);
extern "C" u32 ui_func_002b5c2c(u32);
extern "C" u32 engine_func_003582b4(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void engine_func_002390dc(u32);

// DECOMP_FUNC(0x00310448, 328)
extern "C" u32 engine_func_00310448(
    u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 ret = 5u;
    u8* const sl = reinterpret_cast<u8*>(0x00464FA8u);
    const u8* const obj0 = *reinterpret_cast<const u8* const*>(sl + 4u);
    const u32 r0 = engine_func_00263534(*reinterpret_cast<const u32*>(obj0 + 0x18u), a0, a1);

    if (static_cast<s32>(r0) >= 0) {
        u32* const p = *reinterpret_cast<u32* const*>(sl + 4u);
        if (p != nullptr) {
            p[0] = a0;
            p[1] = a1;
        }
        engine_func_002390dc(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p) + 0x18u));
        return 6u;
    }

    if (r0 != 0xC8810BEFu) {
        if (r0 == 0xC8810BEAu) {
            ret = 2u;
        }
        return ret;
    }

    const u32 len = ui_func_002b5c2c(a5);
    const u8* const obj1 = *reinterpret_cast<const u8* const*>(sl + 4u);
    const u32 r358 = engine_func_003582b4(
        *reinterpret_cast<const u32*>(obj1 + 0x18u),
        a0,
        a1,
        a2,
        a3,
        a4,
        a5,
        len * 2u,
        0x80000u,
        0x80000u,
        a6,
        a7,
        0x19000u);

    if (r358 == 0xC8E10868u) {
        ret = 3u;
    } else if (r358 == 0xC8E10867u) {
        ret = 4u;
    }

    const u8* const obj2 = *reinterpret_cast<const u8* const*>(sl + 4u);
    const u32 r0_2 = engine_func_00263534(*reinterpret_cast<const u32*>(obj2 + 0x18u), a0, a1);
    if (static_cast<s32>(r0_2) < 0) {
        return ret;
    }

    u32* const p = *reinterpret_cast<u32* const*>(sl + 4u);
    if (p != nullptr) {
        p[0] = a0;
        p[1] = a1;
    }
    engine_func_002390dc(*reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(p) + 0x18u));
    return 1u;
}

// DECOMP_FUNC(0x00363a90, 328)
extern "C" u32 __h18_lift_00363a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363a90");
extern "C" u32 __h18_lift_00363a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363bcc; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r8 = 0x4091f4u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363b0c; }
    r0 = _cfg_rd32((r5 + 0x54u));
    r4 = 0x0u;
    r6 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00363bcc; }
L_00363acc:;
    r0 = _cfg_rd32((r5 + 0x68u));
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((r1 + 0x4u), r7);
    r0 = _cfg_rd32((r5 + 0x24u));
    r3 = _cfg_rd32(r8);
    r2 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_00363afc; }
    r0 = _cfg_rd32(r5);
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363afc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00363acc; }
    goto L_00363bcc;
L_00363b0c:;
    r0 = _cfg_rd8((r5 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363bcc; }
    r0 = _cfg_rd32((r5 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363bcc; }
    r1 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00363b58; }
    s[0] = _cfg_rd32((r5 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x10u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00363b58; }
    s[0] = _cfg_rd32((r5 + 0x40u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00363bcc; }
L_00363b58:;
    r0 = _cfg_rd32((r5 + 0x54u));
    r4 = 0x0u;
    r6 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00363bac; }
L_00363b6c:;
    r0 = _cfg_rd32((r5 + 0x68u));
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((r1 + 0x4u), r7);
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd32(r8);
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_00363ba0; }
    r0 = _cfg_rd32(r5);
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363ba0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00363b6c; }
L_00363bac:;
    r1 = _cfg_rd32((r5 + 0x60u));
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x60u));
    r1 = _cfg_rd32((r5 + 0x40u));
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = _cfg_rd32((r5 + 0x60u));
    _cfg_wr8((r0 + 0x18u), r7);
L_00363bcc:;
    _cfg_wr8((r5 + 0x58u), r7);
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

// DECOMP_FUNC(0x002e1584, 332)
extern "C" u32 __h18_lift_002e1584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e1584");
extern "C" u32 __h18_lift_002e1584(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r6 = r0;
    r7 = r1;
    r5 = r2;
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0xbu;
    r1 = 0x39u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r6);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r8);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r9 = 0x0u;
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
    if (Z) { goto L_002e1620; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002e1620:;
    r0 = 0x75u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0xcu;
    r1 = 0x39u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_002e1688; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002e1688:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x76u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = 0x92u;
    r1 = 0x39u;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x003a8314, 332)
extern "C" u32 __h18_lift_003a8314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a8314");
extern "C" u32 __h18_lift_003a8314(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a8454; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a83b8; }
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = r4;
    r0 = __h18_call_003a820c(r0, r1, r2, r3);
    r1 = 0x43d9c8u;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_0022d5c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r6) - (0x1u); }
    if (!Z && (N == V)) { goto L_003a83a8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a83a8; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = (r5) + (r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) - (0x1u); }
L_003a83a8:;
    r2 = r5;
    r1 = r6;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_0022e638(r0, r1, r2, r3);
L_003a83b8:;
    /* nop */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = (r4) + (0x500u);
    r5 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0xa8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a8448; }
    r0 = _cfg_rd8((r0 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0xbu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    /* nop */
    return __h18_call_0026c7e8(r0, r1, r2, r3);
L_003a8448:;
    r4 = (r4) + (0x14u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_003a8454:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d9948, 332)
extern "C" u32 __h18_lift_003d9948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9948");
extern "C" u32 __h18_lift_003d9948(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r0) + (0x3000u);
    r8 = 0x0u;
    _cfg_wr32((r7 + 0x48u), r8);
    r0 = __h18_call_00227220(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_0022788c(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_0027e094(r0, r1, r2, r3);
    r5 = 0x0u;
    r9 = (~(0x0u));
L_003d9978:;
    r1 = (r5) + ((r5 << 2u));
    r0 = (r6) + ((r1 << 3u));
    r4 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b0u));
    _cfg_wr32((r4 + 0x4u), r9);
    _cfg_wr32((r4 + 0x24u), r8);
    _cfg_wr32((r4 + 0x8u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x1cu), r8);
    if (Z) { goto L_003d99b0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r8);
L_003d99b0:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d99dc; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
L_003d99dc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9978; }
    r4 = 0x0u;
L_003d99ec:;
    r1 = (r4) + ((r4 << 1u));
    r0 = (r6) + ((r1 << 4u));
    r5 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    _cfg_wr32((r5 + 0x39cu), r8);
    r0 = (r0) + (0x3a0u);
    _cfg_wr32((r5 + 0x398u), r9);
    r0 = __h18_call_00241e88(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    _cfg_wr32((r5 + 0x3c4u), r8);
    if (N != V) { goto L_003d99ec; }
    r0 = 0x1cfcu;
    r1 = 0xcu;
    _cfg_wr32((r7 + 0x28u), r8);
    _cfg_wr8((r7 + 0x38u), r1);
    r5 = 0x0u;
    r9 = 0xffu;
    _cfg_wr32((r0 + r6), r8);
L_003d9a38:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r4 = (r6) + ((r0 << 2u));
    r4 = (r4) + (0x25c0u);
    r0 = (r4) + (0x8u);
    _cfg_wr8(r4, r9);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9a6c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
L_003d9a6c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    _cfg_wr8((r4 + 0x88u), r8);
    if (N != V) { goto L_003d9a38; }
    r0 = _cfg_rd32((r7 + 0x28u));
    r0 = (r0) | (0x100u);
    _cfg_wr32((r7 + 0x28u), r0);
    r7 = (r7 + 0x28u);
    _cfg_wr32((r7 + 0x1ecu), r8);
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

// DECOMP_FUNC(0x002dfe88, 336)
extern "C" u32 __h18_lift_002dfe88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfe88");
extern "C" u32 __h18_lift_002dfe88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r4 = 0x1u;
    r7 = 0x0u;
    r9 = (r0) | (0x4u);
    r10 = r4;
L_002dfea4:;
    /* nop */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r5 = (r4) + ((r1 >> 29u));
    r2 = (r5) & ~(0x7u);
    r0 = (r0) + (_cfg_asr32(r5, 3u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd8((r0 + 0xd9cu));
    r6 = ((r2) >= 32u ? 0u : ((r10) << ((r2) & 31u)));
    _cfg_logic_f((r0) & (r6), N, Z);
    if (!Z) { goto L_002dff28; }
    r0 = r4;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002dfefc; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = (r0) + (_cfg_asr32(r5, 3u));
    r1 = _cfg_rd8((r0 + 0xd9cu));
    r1 = (r1) | (r6);
    _cfg_wr8((r0 + 0xd9cu), r1);
    goto L_002dff28;
L_002dfefc:;
    r0 = r4;
    r0 = __h18_call_00282c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002dff28; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = (r0) + (_cfg_asr32(r5, 3u));
    r7 = 0x1u;
    r1 = _cfg_rd8((r0 + 0xd9cu));
    r1 = (r1) | (r6);
    _cfg_wr8((r0 + 0xd9cu), r1);
L_002dff28:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8du, N, Z, C, V);
    if (!C) { goto L_002dfea4; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002dffb8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002dffb8; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V);
    if (Z) { goto L_002dffb8; }
    r0 = 0x408u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002dffb8; }
    r4 = 0x4b7608u;
    r5 = 0x0u;
    r1 = 0x40450cu;
    r0 = (r4) + (0x0u);
    _cfg_wr8(r4, r5);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = 0x447a98u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x14u), r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r3 = r9;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    s[1] = s[0];
    r2 = r0;
    r0 = 0x1u;
    r1 = 0x61a84u;
    return __h18_call_002bfdfc(r0, r1, r2, r3);
L_002dffb8:;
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

// DECOMP_FUNC(0x003740f0, 336)
extern "C" u32 __h18_lift_003740f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003740f0");
extern "C" u32 __h18_lift_003740f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r10 = 0x0u;
    r0 = 0x4214c4u;
    _cfg_wr32(r9, r0);
    r8 = _cfg_rd32((r9 + 0x10u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037419c; }
    r4 = (r8) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00374160; }
L_00374120:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00374154; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00374154:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00374120; }
L_00374160:;
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r8 + 0xcu), r1);
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00374184; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00374184:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x10u), r10);
L_0037419c:;
    r8 = _cfg_rd32((r9 + 0x14u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00374234; }
    r4 = (r8) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_003741f8; }
L_003741b8:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003741ec; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003741ec:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003741b8; }
L_003741f8:;
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r8 + 0xcu), r1);
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037421c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037421c:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x14u), r10);
L_00374234:;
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

// DECOMP_FUNC(0x002feefc, 340)
extern "C" u32 __h18_lift_002feefc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002feefc");
extern "C" u32 __h18_lift_002feefc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r8 = 0x34u;
L_002fef14:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r6) + ((r6 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x1u), N, Z); }
    if (Z) { goto L_002ff024; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r0 = _cfg_rd16((r5 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_002ff024; }
    r0 = _cfg_rd32((r5 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002fef94; }
L_002fef60:;
    r0 = _cfg_rd32((r5 + 0x278u));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002fef88; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff040; }
L_002fef88:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002fef60; }
L_002fef94:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002fefd8; }
L_002fefa4:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002fefcc; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff040; }
L_002fefcc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002fefa4; }
L_002fefd8:;
    r0 = _cfg_rd32((r5 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff024; }
    r0 = _cfg_rd16((r5 + 0xceu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_002feff4:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ff018; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff040; }
L_002ff018:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002feff4; }
L_002ff024:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6du, N, Z, C, V);
    if (N != V) { goto L_002fef14; }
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
L_002ff040:;
    r0 = 0x1u;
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

// DECOMP_FUNC(0x0036a7b8, 340)
extern "C" u32 __h18_lift_0036a7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a7b8");
extern "C" u32 __h18_lift_0036a7b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x3cu));
    r1 = 0x10u;
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0036a8f8; }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (0x10u);
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[9] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[10] = 0x40000000u;
    s[8] = 0x3f800000u;
    r1 = 0x40b718u;
    r2 = (r0) + (0x20u);
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[12] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[9]));
    s[11] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[10]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[13] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[10]));
    s[14] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[9]));
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[9] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[3]));
    s[15] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[3]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[12]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[14]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[14]));
    s[7] = _cfg_u32(_cfg_f32(s[13]) - _cfg_f32(s[10]));
    s[12] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[15]));
    s[10] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[10]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[11]));
    _cfg_wr32(r0, s[12]);
    _cfg_wr32((r0 + 0x4u), s[3]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[12]));
    _cfg_wr32((r0 + 0x14u), s[9]);
    _cfg_wr32((r0 + 0x18u), s[7]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    _cfg_wr32((r0 + 0x24u), s[10]);
    _cfg_wr32((r0 + 0x28u), s[8]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0036a8e4; }
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0036a8e4; }
    s[1] = _cfg_rd32(r2);
    s[0] = _cfg_rd32((r2 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    _cfg_vcmp_f(s[1], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0036a8ec; }
L_0036a8e4:;
    r0 = 0x0u;
    return r0;
L_0036a8ec:;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_0036a8f8:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ff5e8, 344)
extern "C" u32 __h18_lift_002ff5e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ff5e8");
extern "C" u32 __h18_lift_002ff5e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_002ff638; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_002ff638; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_002ff638:;
    r0 = 0x3u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_002ff6c8; }
L_002ff668:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002ff6b4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002ff6b4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_002ff6b4; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_002ff718; }
L_002ff6b4:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ff668; }
L_002ff6c8:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff72c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff72c; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_002ff72c; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_002ff72c; }
L_002ff718:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002ff72c:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x003245a8, 348)
extern "C" u32 __h18_lift_003245a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_003245a8");
extern "C" u32 __h18_lift_003245a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r7 = r1;
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0xb4du;
    sp = (sp) - (0xcu);
    r5 = (r0 << 5u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r1 = 0x4cu;
    _cfg_wr32((r0 + 0x8u), r0);
    r5 = r0;
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r4 + 0x38u));
    r3 = 0x4737c2u;
    r2 = 0x4u;
    r1 = 0x2u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002474a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = r0;
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_00324690; }
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0024745c(r0, r1, r2, r3);
L_00324638:;
    r2 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003246e0; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_003246e0; }
    s[2] = 0x3f000000u;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
L_00324664:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003246b0; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    r3 = (r0) + (0x18u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_003246d0;
L_00324690:;
    r0 = 0x13u;
    r0 = __h18_call_0024c5dc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00324638;
L_003246b0:;
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r0 + 0x1cu), s[1]);
L_003246d0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_00324664; }
L_003246e0:;
    sp = (sp) + (0xcu);
    r0 = r5;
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

// DECOMP_FUNC(0x002c4000, 352)
extern "C" u32 __h18_lift_002c4000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4000");
extern "C" u32 __h18_lift_002c4000(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r3 = sp;
L_002c4010:;
    r1 = _cfg_rd8s((r0 + r2));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3au, N, Z, C, V); }
    if (Z) { goto L_002c4070; }
    _cfg_wr8((r3 + r2), r1);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002c4010; }
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
    r12 = 0x407fbcu;
    r1 = 0x0u;
    r0 = r1;
    r2 = r1;
L_002c4044:;
    r3 = _cfg_rd8s((r12 + r2));
    (void)_cfg_sub_f(r3, 0x3au, N, Z, C, V);
    if (Z) { goto L_002c40b8; }
    r5 = (((r0 << 8u)) >= 32u ? 0u : ((r5) << (((r0 << 8u)) & 31u)));
    r4 = (r5) | ((r1 >> 24u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r1 = (r3) | ((r1 << 8u));
    r0 = (r4) | (_cfg_asr32(r3, 31u));
    if (N != V) { goto L_002c4044; }
    goto L_002c40b0;
L_002c4070:;
    r1 = 0x0u;
    lr = 0x3au;
    _cfg_wr8((r3 + r2), lr);
    r0 = r1;
    r12 = r3;
    r2 = r1;
L_002c4088:;
    r3 = _cfg_rd8s((r12 + r2));
    (void)_cfg_sub_f(r3, 0x3au, N, Z, C, V);
    if (Z) { goto L_002c40b8; }
    r5 = (((r0 << 8u)) >= 32u ? 0u : ((r5) << (((r0 << 8u)) & 31u)));
    lr = (r5) | ((r1 >> 24u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r1 = (r3) | ((r1 << 8u));
    r0 = (lr) | (_cfg_asr32(r3, 31u));
    if (N != V) { goto L_002c4088; }
L_002c40b0:;
    r1 = 0x0u;
    r0 = r1;
L_002c40b8:;
    r3 = 0x4d43e0u;
    r2 = 0x0u;
L_002c40c0:;
    lr = (r3) + ((r2 << 4u));
    { u32 _b = lr;
    r12 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r4 = (r12) ^ (r1);
    r12 = (lr) ^ (r0);
    r12 = (r12) | (r4); _cfg_logic_f(r12, N, Z);
    if (!Z) { goto L_002c410c; }
    r0 = (r3) + ((r2 << 4u));
    r1 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd8s((r0 + 0xdu));
    r12 = r1;
    _cfg_wr32((r0 + 0x8u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r1;
    if (Z) { goto L_002c4118; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c4144; }
    goto L_002c4124;
L_002c410c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (!C) { goto L_002c40c0; }
L_002c4118:;
    sp = (sp) + (0xcu);
    r0 = 0xc8804465u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002c4124:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x44e650u;
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x8u), r4); }
L_002c4144:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031d344, 352)
extern "C" u32 __h18_lift_0031d344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_0031d344");
extern "C" u32 __h18_lift_0031d344(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r7 = r1;
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x82au;
    sp = (sp) - (0xcu);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r0 << 3u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r1 = 0x4cu;
    _cfg_wr32((r0 + 0x8u), r0);
    r5 = r0;
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r4 + 0x38u));
    r3 = 0x4737c2u;
    r2 = 0x4u;
    r1 = 0x2u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002474a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = r0;
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_0031d430; }
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0024745c(r0, r1, r2, r3);
L_0031d3d8:;
    r2 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d480; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_0031d480; }
    s[2] = 0x3f000000u;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
L_0031d404:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031d450; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    r3 = (r0) + (0x18u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0031d470;
L_0031d430:;
    r0 = 0x12u;
    r0 = __h18_call_0024c5dc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0031d3d8;
L_0031d450:;
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r0 + 0x1cu), s[1]);
L_0031d470:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_0031d404; }
L_0031d480:;
    sp = (sp) + (0xcu);
    r0 = r5;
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

// DECOMP_FUNC(0x00321590, 352)
extern "C" u32 __h18_lift_00321590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_00321590");
extern "C" u32 __h18_lift_00321590(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r7 = r1;
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x666u;
    sp = (sp) - (0xcu);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r0 << 3u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r1 = 0x4cu;
    _cfg_wr32((r0 + 0x8u), r0);
    r5 = r0;
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r4 + 0x38u));
    r3 = 0x4737c2u;
    r2 = 0x4u;
    r1 = 0x2u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002474a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = r0;
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_0032167c; }
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0024745c(r0, r1, r2, r3);
L_00321624:;
    r2 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003216cc; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_003216cc; }
    s[2] = 0x3f000000u;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
L_00321650:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0032169c; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    r3 = (r0) + (0x18u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_003216bc;
L_0032167c:;
    r0 = 0x13u;
    r0 = __h18_call_0024c5dc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00321624;
L_0032169c:;
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r0 + 0x1cu), s[1]);
L_003216bc:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_00321650; }
L_003216cc:;
    sp = (sp) + (0xcu);
    r0 = r5;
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

// DECOMP_FUNC(0x00379660, 352)
extern "C" u32 __h18_lift_00379660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379660");
extern "C" u32 __h18_lift_00379660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x14u), r0);
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x9cu), r1);
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr8((r4 + 0x8au), r0);
    _cfg_wr8((r4 + 0x8bu), r0);
    _cfg_wr8((r4 + 0x8cu), r0);
    _cfg_wr8((r4 + 0x85u), r0);
    _cfg_wr8((r4 + 0x86u), r0);
    _cfg_wr8((r4 + 0x87u), r0);
    _cfg_wr8((r4 + 0x88u), r0);
    _cfg_wr8((r4 + 0x89u), r0);
    s[1] = 0x3f800000u;
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x94u), r0);
    _cfg_wr32((r4 + 0x64u), s[1]);
    _cfg_wr32((r4 + 0x68u), s[1]);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr32((r4 + 0x74u), s[1]);
    _cfg_wr32((r4 + 0x78u), s[1]);
    _cfg_wr32((r4 + 0x7cu), r0);
    _cfg_wr32((r4 + 0x80u), r0);
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0xb0u), s[1]);
    r1 = (r4) + (0xb4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = 0x6u;
    _cfg_wr32((r4 + 0xa0u), s[1]);
    _cfg_wr32((r4 + 0xa4u), s[1]);
    _cfg_wr32((r4 + 0xa8u), r0);
    _cfg_wr32((r4 + 0xacu), r0);
    _cfg_wr32((r4 + 0xbcu), s[0]);
    _cfg_wr8((r4 + 0x99u), r0);
    _cfg_wr32((r4 + 0xc0u), s[0]);
    _cfg_wr32((r4 + 0xd0u), s[0]);
    _cfg_wr32((r4 + 0xc4u), s[0]);
    _cfg_wr32((r4 + 0xc8u), s[0]);
    _cfg_wr32((r4 + 0xccu), s[0]);
    _cfg_wr32((r4 + 0x30u), s[1]);
    _cfg_wr32((r4 + 0x34u), s[1]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x40u), s[0]);
    _cfg_wr32((r4 + 0x44u), s[0]);
    _cfg_wr32((r4 + 0x48u), s[0]);
    _cfg_wr32((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x5cu), s[1]);
    _cfg_wr32((r4 + 0x58u), s[1]);
    _cfg_wr32((r4 + 0x60u), s[0]);
    r0 = r5;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r2 = 0x3u;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = (r4) + (0x89u);
    _cfg_wr8((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x14u), r1);
    r1 = r0;
    _cfg_wr32((r0 + 0x10u), r6);
    r0 = r5;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x84u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_0024f210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f210"); // 0x0024f210
extern "C" u32 __h18_call_0025c07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c07c"); // 0x0025c07c
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
// DECOMP_FUNC(0x002c8b2c, 356)
extern "C" u32 __h18_lift_002c8b2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_002c8b2c");
extern "C" u32 __h18_lift_002c8b2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    r4 = 0x0u;
    r8 = r0;
    r10 = r1;
    r7 = 0x1869fu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[21] = s[0];
    s[20] = s[1];
    s[22] = s[2];
    r6 = _cfg_rd32((sp + 0x6cu));
    r11 = _cfg_rd32((sp + 0x68u));
    r0 = __h18_call_0024f210(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002c8c78; }
    r9 = 0x447e70u;
    s[0] = 0x41a00000u;
    s[19] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[0]));
L_002c8b74:;
    r0 = r4;
    r0 = __h18_call_0025c07c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002c8c64; }
    r1 = _cfg_rd32(r9);
    r12 = _cfg_rd16s((r1 + 0x4u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!Z) { goto L_002c8c64; }
    r0 = _cfg_rd16s((r5 + 0x2u));
    r1 = _cfg_rd16s((r1 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002c8c64; }
    r0 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { goto L_002c8bc8; }
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x38u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_002c8c64; }
L_002c8bc8:;
    r12 = _cfg_rd16s((r5 + 0x6u));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r5 + 0xau));
    s[2] = r12;
    s[1] = r1;
    s[0] = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = s[3];
    s[16] = s[4];
    s[18] = s[5];
    if (Z || (N != V)) { goto L_002c8c0c; }
    _cfg_vcmp_f(s[4], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_002c8c64; }
L_002c8c0c:;
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (N == V) { goto L_002c8c20; }
    _cfg_vcmp_f(s[19], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_002c8c64; }
L_002c8c20:;
    s[2] = s[22];
    s[1] = s[20];
    s[0] = s[21];
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_002c8c64; }
    r3 = _cfg_rd32((sp + 0x3cu));
    r7 = r0;
    _cfg_wr32(r3, s[17]);
    _cfg_wr32((r3 + 0x4u), s[16]);
    _cfg_wr32((r3 + 0x8u), s[18]);
    r0 = _cfg_rd16s((r5 + 0xcu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r11, s[0]);
L_002c8c64:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_0024f210(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002c8b74; }
L_002c8c78:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    sp = (sp) + (0x20u);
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
}


// DECOMP_FUNC(0x00365430, 356)
extern "C" u32 __h18_lift_00365430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00365430");
extern "C" u32 __h18_lift_00365430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420e2cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x12cu);
    r4 = r0;
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00365478; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00365478:;
    r4 = (r4) - (0x60u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003654a0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003654a0:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003654c8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003654c8:;
    r0 = _cfg_rd32((r4 - 0x10u));
    _cfg_wr32((r4 - 0xcu), r0);
    r0 = _cfg_rd32((r4 - 0x14u));
    r4 = (r4 - 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003654f0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003654f0:;
    r4 = (r4) - (0x68u);
    r1 = (r4) + (0x20u);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00365520; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00365520:;
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = (r4 + 0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00365548; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00365548:;
    r5 = (r4) - (0x48u);
    r0 = (r4) - (0x40u);
    r4 = _cfg_rd32((r4 - 0x40u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00365588; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00365588:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038f7ec, 356)
extern "C" u32 __h18_lift_0038f7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038f7ec");
extern "C" u32 __h18_lift_0038f7ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x432fc8u;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x754u));
    r2 = (r1) & ~(0x100u);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x754u), r2);
    _cfg_wr8((r0 + 0xd50u), r1);
    _cfg_wr8((r0 + 0xb81u), r1);
    r0 = _cfg_rd32(r4);
    r6 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r0 = 0x433130u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0x10cu);
    _cfg_wr8(r0, r6);
    r0 = (r5) + (0x2e8u);
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    r0 = (r5) + (0x2b4u);
    r0 = __h18_call_002339ac(r0, r1, r2, r3);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x1b0u);
    r0 = __h18_call_0027eda0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_00233f0c(r0, r1, r2, r3);
    r4 = (r5) + (0x1000u);
    r4 = (r4) + (0x7a0u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f8b0; }
    r0 = (r5) + (0x1400u);
    r0 = (r0) + (0x3acu);
    r1 = _cfg_rd32(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0038f898; }
    r1 = (~(0x0u));
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
L_0038f898:;
    r0 = _cfg_rd32(r5);
    r1 = (r0) & ~(0x3000u);
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_0038f8b0:;
    r4 = (r5) + (0x1000u);
    r4 = (r4) + (0xc30u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
    r0 = _cfg_rd32((r5 + 0x358u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f8d8; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x358u), r6);
L_0038f8d8:;
    r0 = _cfg_rd32((r5 + 0x350u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f8ec; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x350u), r6);
L_0038f8ec:;
    r4 = 0x0u;
L_0038f8f0:;
    r1 = r4;
    r0 = 0x3au;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0038f8f0; }
    r0 = 0x3au;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = (r5) + (0x4u);
    r1 = 0x14u;
    r0 = (r0) | (0x1u);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r5 + 0x208u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f944; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x208u), r6);
L_0038f944:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c06ac, 356)
extern "C" u32 __h18_lift_003c06ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c06ac");
extern "C" u32 __h18_lift_003c06ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x100u), N, Z); }
    if (Z) { _cfg_logic_f((r0) & (0x200u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003c07f8; }
    r0 = 0x1c6u;
    r7 = 0x0u;
    r0 = _cfg_rd16((r0 + r4));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003c0700; }
    _cfg_logic_f((r6) & (0x8u), N, Z);
    if (Z) { goto L_003c0720; }
L_003c0700:;
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_003c0738; }
    sp = (sp) + (0xcu);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x13u;
    return __h18_call_0022a76c(r0, r1, r2, r3);
L_003c0720:;
    sp = (sp) + (0xcu);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x24u;
    return __h18_call_0022a76c(r0, r1, r2, r3);
L_003c0738:;
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003c0758; }
    sp = (sp) + (0xcu);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x14u;
    return __h18_call_0022a76c(r0, r1, r2, r3);
L_003c0758:;
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0xdu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z || (N != V)) { goto L_003c0788; }
    sp = (sp) + (0xcu);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x1fu;
    return __h18_call_0022a76c(r0, r1, r2, r3);
L_003c0788:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003c0800; }
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c0800; }
    r4 = 0x15u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = (r0) + (0x4000u);
    r2 = (r2) + (0x4a0u);
    r1 = r0;
    r2 = _cfg_rd32(r2);
    r0 = 0x0u;
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_003c07f8; }
    _cfg_logic_f((r2) & (0x100u), N, Z);
    if (!Z) { goto L_003c07f8; }
    r2 = (r1) + (0x2000u);
    r1 = (~(0x0u));
    r3 = _cfg_rd32((r2 + 0x230u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r4;
    r0 = r1;
    r0 = __h18_call_0022a640(r0, r1, r2, r3);
L_003c07f8:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003c0800:;
    sp = (sp) + (0xcu);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c20a8, 360)
extern "C" u32 __h18_lift_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8");
extern "C" u32 __h18_lift_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = (r4) + (0x4u);
    r0 = 0x0u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r12 = (r4) + (0x10u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r12 = (r4) + (0x20u);
    r2 = _cfg_rd32(r3);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x1cu), r2);
    r2 = (r4) + (0x1cu);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r4) + (0x10u);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = (r4) + (0x4u);
    s[5] = _cfg_rd32((r4 + 0x10u));
    s[4] = _cfg_rd32((r4 + 0x14u));
    s[3] = _cfg_rd32((r4 + 0x18u));
    r1 = (r4) + (0x4u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[17])); }
    if (Z) { _cfg_wr32((r4 + 0x18u), s[0]); }
    r0 = __h18_call_002b7b70(r0, r1, r2, r3);
    r1 = (r4) + (0x38u);
    r0 = (r4) + (0x128u);
    r0 = __h18_call_002b7b34(r0, r1, r2, r3);
    r2 = 0x30u;
    r1 = (r4) + (0x68u);
    r0 = (r4) + (0x38u);
    r0 = __h18_call_002b7af0(r0, r1, r2, r3);
    r0 = (r4) + (0x78u);
    s[7] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_rd32((r4 + 0x6cu));
    s[1] = _cfg_rd32((r4 + 0x70u));
    s[0] = _cfg_rd32((r4 + 0x74u));
    r2 = (r4) + (0x1c8u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0xa0u);
    _cfg_wr32((r4 + 0x98u), s[16]);
    _cfg_wr32((r4 + 0x9cu), s[16]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = (r4) + (0x1a8u);
    s[8] = _cfg_rd32((r4 + 0x88u));
    _cfg_wr32((r4 + 0x198u), s[7]);
    s[7] = _cfg_rd32((r4 + 0x8cu));
    _cfg_wr32((r4 + 0x19cu), s[2]);
    s[2] = _cfg_rd32((r4 + 0x90u));
    _cfg_wr32((r4 + 0x1a0u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x94u));
    _cfg_wr32((r4 + 0x1a4u), s[0]);
    _cfg_wr32((r4 + 0x1b8u), s[8]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    r0 = (r4) + (0x98u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x198u);
    _cfg_wr32((r4 + 0x1bcu), s[7]);
    _cfg_wr32((r4 + 0x1c0u), s[2]);
    _cfg_wr32((r4 + 0x1c4u), s[1]);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    r2 = (r4) + (0x1d0u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c2200; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = (r4) + (0x38u);
    r0 = (r4) + (0x4a0u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0011cfac(r0, r1, r2, r3);
L_002c2200:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e2074, 360)
extern "C" u32 __h18_lift_002e2074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e2074");
extern "C" u32 __h18_lift_002e2074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[17] = 0x0u;
    _cfg_vcmp_f(s[1], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002e21c8; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r6 = 0x44ea00u;
    r0 = (r1) & (0xffu);
    s[0] = r0;
    r1 = (r1) & ~(0xffu);
    r4 = _cfg_rd32(r6);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r5 = (r1) | (r0);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r7 = 0x0u;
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
    if (Z) { goto L_002e2118; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002e2118:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c17ac(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32(r6);
    s[16] = _cfg_u32(static_cast<float>(s[0]));
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c1784(r0, r1, r2, r3);
    s[0] = r0;
    r3 = r5;
    r2 = r3;
    s[3] = s[16];
    r1 = r2;
    r0 = r1;
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = s[17];
    s[4] = s[0];
    s[1] = s[0];
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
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
    if (Z) { goto L_002e21c8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002e21c8:;
    r0 = 0x0u;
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

// DECOMP_FUNC(0x0033659c, 360)
extern "C" u32 __h18_lift_0033659c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033659c");
extern "C" u32 __h18_lift_0033659c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[376];
    _cfg_zero_sp(sp_buf, 376u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 376));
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
    r6 = (r0) + (0x1c00u);
    r6 = (r6) + (0x29cu);
    r4 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xf4u);
    r1 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003366f0; }
    r5 = (r0) + (0x1c00u);
    s[16] = 0x0u;
    r8 = 0x0u;
    r9 = (~(0x0u));
    r7 = sp;
    r5 = (r5) + (0x298u);
L_003365d8:;
    r0 = sp;
    r3 = 0x14u;
    r1 = (r7) + (0x4u);
    r2 = (r7) + (0x8u);
L_003365e8:;
    _cfg_wr16(r0, r9);
    r0 = (r0 + 0xcu);
    _cfg_wr32(r1, s[16]);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0xcu);
    _cfg_wr16(r2, r8);
    r2 = (r2 + 0xcu);
    if (!Z) { goto L_003365e8; }
    r1 = 0x0u;
    r0 = 0x4u;
L_00336608:;
    r2 = _cfg_rd32(r5);
    r3 = (r0) + ((r0 << 2u));
    r3 = (r3) + ((r0 << 6u));
    r2 = (r2) + ((r3 << 2u));
    r3 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x80u), N, Z); }
    if (Z) { goto L_00336650; }
    r3 = _cfg_rd8s((r2 + 0x44u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00336650; }
    r3 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd16((r2 + 0x62u));
    r3 = (r7) + ((r3 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr16(r3, r12);
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r3 + 0x4u), r2);
L_00336650:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00336608; }
    r3 = 0x32c91cu;
    r2 = 0xcu;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    lr = 0x0u;
    r2 = lr;
L_00336674:;
    r12 = _cfg_rd32(r5);
    r1 = (r2) + ((r2 << 1u));
    r0 = 0x4u;
    r1 = (r7) + ((r1 << 2u));
    r11 = _cfg_rd16s(r1);
L_00336688:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r12) + ((r1 << 2u));
    r3 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x80u), N, Z); }
    if (Z) { goto L_003366c8; }
    r3 = _cfg_rd8s((r1 + 0x44u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16s((r1 + 0x62u)); }
    if (Z) { (void)_cfg_sub_f(r3, r11, N, Z, C, V); }
    if (!Z) { goto L_003366c8; }
    r0 = lr;
    lr = (lr) + (0x1u);
    _cfg_wr8((r1 + 0x45u), r0);
    goto L_003366d4;
L_003366c8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00336688; }
L_003366d4:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    if (N != V) { goto L_00336674; }
    r0 = _cfg_rd8(r6);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_003365d8; }
L_003366f0:;
    sp = (sp) + (0xf4u);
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
}

// DECOMP_FUNC(0x0034c584, 360)
extern "C" u32 __h18_lift_0034c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Filter4Poly_func_0034c584");
extern "C" u32 __h18_lift_0034c584(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = 0x32eu;
    r0 = 0x3ff848u;
    r0 = r0;
    r4 = 0x1u;
    r1 = 0x100u;
    r3 = 0xa0u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r1 = 0x32fu;
    r0 = 0x3ff848u;
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x88u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r4 = 0x0u;
    r7 = 0x1cu;
    r8 = 0x40u;
    _cfg_wr32((r5 + 0x18u), r0);
L_0034c5f4:;
    _cfg_logic_f((r6) & (0x8u), N, Z);
    if (Z) { goto L_0034c628; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = (r4) + ((r4 << 2u));
    r0 = (r7) + ((r0 << 3u));
    r1 = _cfg_rd32((r1 + r0));
    r0 = 0x16u;
    r0 = __h18_call_0023e548(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x18u));
    r1 = (r4) + ((r4 << 4u));
    r1 = (r8) + ((r1 << 2u));
    _cfg_wr32((r2 + r1), r0);
    goto L_0034c68c;
L_0034c628:;
    _cfg_logic_f((r6) & (0x40u), N, Z);
    if (Z) { goto L_0034c65c; }
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = (r4) + ((r4 << 2u));
    r1 = (r7) + ((r1 << 3u));
    r1 = _cfg_rd32((r0 + r1));
    r0 = 0x16u;
    r0 = __h18_call_002a6444(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = (r4) + ((r4 << 4u));
    r2 = (r8) + ((r2 << 2u));
    _cfg_wr32((r1 + r2), r0);
    goto L_0034c68c;
L_0034c65c:;
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (Z) { goto L_0034c68c; }
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = (r4) + ((r4 << 2u));
    r1 = (r7) + ((r1 << 3u));
    r1 = _cfg_rd32((r0 + r1));
    r0 = 0x16u;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = (r4) + ((r4 << 4u));
    r2 = (r8) + ((r2 << 2u));
    _cfg_wr32((r1 + r2), r0);
L_0034c68c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034c5f4; }
    r0 = r5;
    r0 = __h18_call_0034c6ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = 0x0u;
L_0034c6b4:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r4) + ((r4 << 4u));
    r6 = (r0) + ((r1 << 2u));
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034c6b4; }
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

// DECOMP_FUNC(0x0036bf08, 360)
extern "C" u32 __h18_lift_0036bf08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036bf08");
extern "C" u32 __h18_lift_0036bf08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421218u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = (r0) + (0x2cu);
    r5 = 0x1u;
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x30u));
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r2 = (r0) - (r1);
    if (C && !Z) { r0 = (r2 << 28u); }
    r3 = (r5) + (_cfg_asr32(r2, 3u));
    if (C && !Z) { r0 = (r0 >> 31u); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r5) + (_cfg_asr32(r2, 3u)); }
    if (Z || (N != V)) { goto L_0036bf5c; }
L_0036bf50:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036bf50; }
L_0036bf5c:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036bf7c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036bf7c:;
    r4 = (r4) - (0x10u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r2 = (r0) - (r1); }
    r3 = (r0) - (r1);
    if (C && !Z) { r2 = (r2 << 28u); }
    if (C && !Z) { r2 = (r2 >> 31u); }
    if (!C || Z) { r2 = 0x0u; }
    r0 = (r2) + (0x1u);
    r2 = (r5) + (_cfg_asr32(r3, 3u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r5) + (_cfg_asr32(r3, 3u)); }
    if (Z || (N != V)) { goto L_0036bfc0; }
L_0036bfb4:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036bfb4; }
L_0036bfc0:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036bfe0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036bfe0:;
    r6 = (r4) - (0x10u);
    r4 = _cfg_rd32((r4 - 0xcu));
    r5 = _cfg_rd32((r6 + 0x8u));
    r8 = r4;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0036c040; }
L_0036bff8:;
    r7 = _cfg_rd32((r4 + 0x4u));
    r0 = (r4) + (0x4u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036c034; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036c034:;
    r4 = (r4) + (0xcu);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0036bff8; }
L_0036c040:;
    _cfg_wr32((r6 + 0x8u), r8);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r6 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036c064; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036c064:;
    r0 = (r6) - (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034e350, 364)
extern "C" u32 __h18_lift_0034e350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e350");
extern "C" u32 __h18_lift_0034e350(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e4b0; }
    r0 = _cfg_rd32((r4 + 0x50u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x18u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r2 = _cfg_rd32((r4 + 0x30u));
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
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    r6 = 0x0u;
    r5 = (r4) + (0x30u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e3d0; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_0034e3d0:;
    r7 = 0x44d130u;
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e3fc; }
    r5 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_0034e3fc:;
    _cfg_wr32((r7 + 0x4u), r6);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32(r7, r6);
    _cfg_wr32((r4 + 0x48u), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r5 = (r4) + (0x4cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e42c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_0034e42c:;
    r0 = _cfg_rd32((r4 + 0x50u));
    r5 = (r4) + (0x50u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e444; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_0034e444:;
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e464; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r6);
L_0034e464:;
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e484; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r6);
L_0034e484:;
    r2 = 0x0u;
    r3 = r2;
    _cfg_wr32((r4 + 0x28u), r6);
    r1 = r2;
    r12 = r2;
    { u32 _a = r4; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r4 + 0x38u), r6);
    _cfg_wr32((r4 + 0x3cu), r6);
    r4 = (r4) + (0x18u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
L_0034e4b0:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003fc300, 364)
extern "C" u32 __h18_lift_003fc300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_003fc300");
extern "C" u32 __h18_lift_003fc300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[472];
    _cfg_zero_sp(sp_buf, 472u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 440));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    sp = (sp) - (0x134u);
    r4 = (sp) + (0x168u);
    r5 = r0;
    r2 = (sp) + (0x120u);
    r6 = 0x0u;
    r10 = (sp) + (0x108u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r6);
    }
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    { u32 _a = r5; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1 << 2u);
    r0 = (sp) + (0x12cu);
    r2 = _cfg_add_f(r2, r1, N, Z, C, V);
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0xcu));
    r3 = (r3) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003fc42c; }
    r4 = _cfg_rd32((sp + 0x12cu));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { r0 = (r9 >> 1u); }
    if (!Z) { _cfg_wr32((sp + 0x130u), r0); }
    if (Z) { goto L_003fc428; }
L_003fc36c:;
    r0 = (r5) + (0x10u);
    r11 = (sp) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r6 = 0x0u;
    _cfg_wr32(sp, r10);
    r2 = _cfg_add_f(r0, r4, N, Z, C, V);
    r0 = 0x18u;
    r3 = (r3) + (0x0u) + (C ? 1u : 0u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r7 = r2;
    r8 = r3;
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003fc3e0; }
    r6 = _cfg_rd32((sp + 0x11cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fc3dc; }
    r2 = _cfg_add_f(r7, 0x18u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r3 = (r8) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003fc3e0; }
L_003fc3dc:;
    r0 = 0x0u;
L_003fc3e0:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003fc42c; }
    r0 = _cfg_rd32((sp + 0x124u));
    r2 = _cfg_rd32((sp + 0x108u));
    r1 = (sp) + (0x8u);
    r3 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x120u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r9, r6, N, Z, C, V); }
    if (!Z) { goto L_003fc41c; }
    r2 = _cfg_rd32((sp + 0x130u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c91u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003fc45c; }
L_003fc41c:;
    r4 = _cfg_rd32((sp + 0x118u));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003fc36c; }
L_003fc428:;
    r0 = 0xc880446fu;
L_003fc42c:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003fc454; }
    r1 = _cfg_rd32((sp + 0x138u));
    r0 = _cfg_rd32((sp + 0x128u));
    r4 = (sp) + (0x10cu);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((sp + 0x13cu));
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x0u;
L_003fc454:;
    sp = (sp) + (0x144u);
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
L_003fc45c:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x128u), r4);
    goto L_003fc42c;
    return r0;
}

// DECOMP_FUNC(0x002c72b0, 368)
extern "C" u32 __h18_lift_002c72b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_002c72b0");
extern "C" u32 __h18_lift_002c72b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    s[0] = r0;
    s[1] = r1;
    r5 = r3;
    r12 = 0x4724ccu;
    r6 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r3 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd32((sp + 0x34u));
    r9 = 0x44ea00u;
    s[18] = 0x0u;
    r4 = (r3 << 16u);
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r12 = (r4 >> 24u);
    r1 = (r3 << 24u);
    r4 = (r2 << 16u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    r12 = (r1) | ((r12 << 16u));
    r1 = (r4 >> 24u);
    r4 = (r2 << 24u);
    r7 = (r2 << 8u);
    r4 = (r4) | ((r1 << 16u));
    r0 = (r3 << 8u);
    r1 = (r7 >> 24u);
    r0 = (r0 >> 24u);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[17] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = (r4) | ((r1 << 8u));
    r12 = (r12) | ((r0 << 8u));
    r7 = (r1) | ((r2 >> 24u));
    r1 = 0x1u;
    r4 = _cfg_rd32(r9);
    r8 = (r12) | ((r3 >> 24u));
    r0 = r1;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r10 = 0x0u;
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
    if (Z) { goto L_002c738c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002c738c:;
    r0 = _cfg_rd32(r9);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = r5;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[17])));
    s[4] = s[18];
    r3 = r7;
    r1 = r8;
    r2 = r3;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r6;
    r0 = r1;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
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
    if (Z) { goto L_002c740c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002c740c:;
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
}

// DECOMP_FUNC(0x002ebc10, 368)
extern "C" u32 __h18_lift_002ebc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ebc10");
extern "C" u32 __h18_lift_002ebc10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = r0;
    r6 = 0x0u;
    r10 = 0x4e1f68u;
    r0 = (r10) + (0x0u);
    r4 = (r0) + (0x400u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x184u);
    r1 = (r10) + (0x1000u);
    r0 = _cfg_rd8((r0 + 0x48u));
    r7 = _cfg_rd32((r1 + 0x218u));
    r4 = (r4) + (0x384u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ebd64; }
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (C) { goto L_002ebd64; }
    r9 = (r10) + (0x0u);
    r0 = r9;
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ebd64; }
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ebd64; }
    r0 = r5;
    r0 = __h18_call_00266e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ebd64; }
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0x3bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ebcd4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ebcbc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002ebcdc; }
    goto L_002ebd64;
L_002ebcbc:;
    r0 = r8;
    r0 = __h18_call_00138800(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop */
    if (!Z) { goto L_002ebcdc; }
    goto L_002ebd64;
L_002ebcd4:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002ebd64; }
L_002ebcdc:;
    r1 = (r5) + ((r5 << 5u));
    r0 = (r4) + ((r5 << 2u));
    r7 = (r4) + ((r1 << 2u));
    r1 = (r0) + (0x800u);
    r1 = (r1) + (0x7cu);
    r0 = (r7) + (0x3cu);
    r3 = 0x0u;
    r2 = r8;
    r0 = __h18_call_002bcdf8(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0xffu), N, Z);
    r0 = _cfg_rd8((r4 + 0xa49u));
    if (Z) { r6 = 0x1u; }
    if (!Z) { r6 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x0u; }
    if (Z) { goto L_002ebd48; }
    s[0] = r0;
    s[3] = 0x42800000u;
    s[1] = 0x3f800000u;
    s[2] = 0x3c810204u;
    s[4] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = s[1];
    s[3] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[1]; }
L_002ebd48:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r7 + 0x84u), s[0]);
    if (Z) { goto L_002ebd64; }
    r1 = _cfg_rd32((r4 + 0xa40u));
    r2 = 0x1u;
    r1 = (r1) | (((r5 >= 32u) ? 0u : (r2 << (r5 & 31u))));
    _cfg_wr32((r4 + 0xa40u), r1);
L_002ebd64:;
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

// DECOMP_FUNC(0x002fc864, 368)
extern "C" u32 __h18_lift_002fc864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fc864");
extern "C" u32 __h18_lift_002fc864(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r8 = r0;
    r0 = __h18_call_0031c3c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc9cc; }
    r0 = __h18_call_0031c3c4(r0, r1, r2, r3);
    r7 = (r8) + (0x100u);
    r1 = (~(0x0u));
    _cfg_wr16((r7 + 0x20u), r0);
    _cfg_wr32((r8 + 0x104u), r1);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r9 = 0x2u;
L_002fc89c:;
    r0 = (r5) + (r4);
    r6 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002fc904; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16s((r7 + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002fc904; }
    r0 = _cfg_rd8s((r6 + 0x8u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0xau;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002fc904; }
    r0 = _cfg_rd8s((r6 + 0x8u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fc924; }
L_002fc904:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_002fc89c; }
    r0 = _cfg_rd32((r8 + 0x104u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002fc92c; }
    goto L_002fc9c4;
L_002fc924:;
    r0 = 0x5u;
    goto L_002fc9c0;
L_002fc92c:;
    r0 = (r5) + (r4);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002fc99c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16s((r7 + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002fc99c; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0xau;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002fc994; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fc99c; }
L_002fc994:;
    _cfg_wr32((r8 + 0x104u), r9);
    goto L_002fc9c4;
L_002fc99c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002fc92c; }
    r0 = _cfg_rd32((r8 + 0x104u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002fc9c4; }
    r0 = 0x0u;
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x4u;
L_002fc9c0:;
    _cfg_wr32((r8 + 0x104u), r0);
L_002fc9c4:;
    r4 = 0x2u;
    _cfg_wr32((r8 + 0x110u), r9);
L_002fc9cc:;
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
}

// DECOMP_FUNC(0x002c1320, 372)
extern "C" u32 __h18_lift_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1320");
extern "C" u32 __h18_lift_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1; _cfg_logic_f(r5, N, Z);
    r4 = 0x0u;
    sp = (sp) - (0x10u);
    r6 = r4;
    r7 = r0;
    if (!Z) { _cfg_wr8(r5, r6); }
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1378; }
    r8 = 0x400u;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_002bb5c4(r0, r1, r2, r3);
    r1 = 0x2c1364u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1474; }
L_002c1378:;
    /* nop/hint */
    r0 = __h18_call_002bb420(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002c13c4; }
    r8 = 0x200u;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_002bb5c4(r0, r1, r2, r3);
    r1 = 0x2c13a8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1474; }
L_002c13c4:;
    r0 = 0x3u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
    r8 = 0xc8a0cff0u;
    r9 = 0xe0a0cc08u;
    r10 = 0xc8a0cc02u;
L_002c13d8:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_0012a69c(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r10, N, Z, C, V); }
    if (Z) { goto L_002c1418; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1444; }
    goto L_002c1474;
L_002c1418:;
    r12 = 0xf4240u;
    r1 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = r4 + (r2 * r12);
    r1 = r2 + (r1 * r3);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002c13d8;
L_002c1444:;
    r0 = 0x44e370u;
    r3 = 0x0u;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r3;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r5, r0); }
L_002c1474:;
    sp = (sp) + (0x10u);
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
}

// DECOMP_FUNC(0x003941c0, 376)
extern "C" u32 __h18_lift_003941c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003941c0");
extern "C" u32 __h18_lift_003941c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    { u32 _a = r1; u32 _wb = (r1 + 0x8u); r5 = _cfg_rd32(_a); r1 = _wb; }
    r6 = _cfg_rd32(r1);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394204; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r2 = 0x80u;
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r1 = 0x3u; }
    r0 = r5;
    r0 = __h18_call_002a465c(r0, r1, r2, r3);
    r5 = r0;
L_00394204:;
    r2 = 0x4u;
    r1 = (0x394210u) + (0x120u);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0039432c; }
    r0 = _cfg_rd32((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_00394270; }
L_00394234:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_logic_f((r0) & (0x60u), N, Z);
    _cfg_wr32((r4 + 0xcu), r5);
    if (Z) { goto L_00394320; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00394314; }
    r1 = 0x20000u;
    r0 = r4;
    r0 = __h18_call_002a7170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00394320;
L_00394270:;
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    r0 = 0x0u;
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r5 + 0x10u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r5 + 0x18u));
    _cfg_wr32((r1 + 0x1cu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r1 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r6) - (r0);
    _cfg_wr32((r1 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) | (0x10u);
    _cfg_wr32((r0 + 0x2cu), r1);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00394300; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x40u), r0);
L_00394300:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r5);
    _cfg_wr32((r1 + 0x24u), r0);
    goto L_00394234;
L_00394314:;
    r1 = 0x30000u;
    r0 = r4;
    r0 = __h18_call_002a7170(r0, r1, r2, r3);
L_00394320:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a7144(r0, r1, r2, r3);
L_0039432c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ab5f8, 376)
extern "C" u32 __h18_lift_003ab5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003ab5f8");
extern "C" u32 __h18_lift_003ab5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r4 = 0x1fu;
    r5 = r0;
    r3 = 0x0u;
    r7 = r4;
    r2 = r3;
    r1 = 0x3u;
    r0 = (r0) + (0xc8u);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r6 = 0x1u;
    r3 = 0x0u;
    r1 = 0x4c7u;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = 0x4c8u;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = 0x4cau;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab75c; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003ab6e4; }
L_003ab6a0:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003ab6c0; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab6d8; }
L_003ab6c0:;
    r2 = (r8) + (r4);
    r3 = 0x0u;
    r1 = r4;
    r0 = r5;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_003abd08(r0, r1, r2, r3);
L_003ab6d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003ab6a0; }
L_003ab6e4:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003ab748; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r7) + (0x1u);
    _cfg_wr32(sp, r1);
    r1 = r0;
    r3 = 0x1u;
    r2 = r4;
    r0 = r5;
    r0 = __h18_call_003abd08(r0, r1, r2, r3);
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x1a8u);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
L_003ab748:;
    sp = (sp) + (0x8u);
    r1 = r7;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0022d944(r0, r1, r2, r3);
L_003ab75c:;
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

// DECOMP_FUNC(0x003b3380, 376)
extern "C" u32 __h18_lift_003b3380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b3380");
extern "C" u32 __h18_lift_003b3380(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x470u);
    r6 = (r4) + (0x1400u);
    r0 = _cfg_rd32(r0);
    r5 = (r4) + (0x1400u);
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    r6 = (r6) + (0x14u);
    r5 = (r5) + (0x34u);
    if (Z) { goto L_003b3414; }
    r12 = _cfg_rd32((r6 + 0x14u));
    r1 = r6;
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = _cfg_rd32((r12 + 0x8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_003fb348(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0xcu));
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0022c6f8(r0, r1, r2, r3);
    r3 = 0x1478u;
    r1 = 0x0u;
    _cfg_wr32((r5 + 0xcu), r7);
    _cfg_wr32(r4, r1);
    r12 = 0x40u;
    r9 = (r3) + (0xdu);
    _cfg_wr32((r4 + 0x4u), r1);
    r8 = 0x1u;
    r0 = (r3) + (0xeu);
    _cfg_wr32((r3 + r4), r12);
    _cfg_wr8((r9 + r4), r8);
    _cfg_wr8((r0 + r4), r7);
L_003b3414:;
    r1 = 0x421fb8u;
    r0 = (r4) + (0x1400u);
    r0 = (r0) + (0x44u);
    _cfg_wr32(r0, r1);
    r0 = __h18_call_0039729c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0xcu));
    r4 = r5;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0022c6f8(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r7);
    _cfg_wr32((r4 + 0x8u), r7);
    r0 = _cfg_rd32((r6 + 0x14u));
    r4 = r6;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003b34e0; }
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    _cfg_wr32(sp, r0);
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_003fb348(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b34e0; }
L_003b34a0:;
    r5 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b34a0; }
L_003b34e0:;
    r0 = (r4) - (0x1400u);
    sp = (sp) + (0x10u);
    r0 = (r0) - (0x14u);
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

// DECOMP_FUNC(0x003fc46c, 376)
extern "C" u32 __h18_lift_003fc46c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_003fc46c");
extern "C" u32 __h18_lift_003fc46c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[520];
    _cfg_zero_sp(sp_buf, 520u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 488));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    sp = (sp) - (0x164u);
    r4 = (sp) + (0x198u);
    r5 = r0;
    r6 = 0x0u;
    r10 = (sp) + (0x108u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x150u), r3);
    _cfg_wr32((sp + 0x14cu), r6);
    _cfg_wr32((sp + 0x130u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    { u32 _a = r5; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1 << 2u);
    r0 = (sp) + (0x154u);
    r2 = _cfg_add_f(r2, r1, N, Z, C, V);
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0xcu));
    r3 = (r3) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003fc59c; }
    r4 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { r0 = (r9 >> 1u); }
    if (!Z) { _cfg_wr32((sp + 0x134u), r0); }
    if (Z) { goto L_003fc598; }
L_003fc4dc:;
    r1 = (r5) + (0x10u);
    r0 = 0x20u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r11 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_add_f(r1, r4, N, Z, C, V);
    r8 = (r3) + (0x0u) + (C ? 1u : 0u);
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r6 = 0x0u;
    r7 = r2;
    r3 = r8;
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003fc550; }
    r6 = _cfg_rd32((sp + 0x124u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fc54c; }
    r2 = _cfg_add_f(r7, 0x20u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r3 = (r8) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003fc550; }
L_003fc54c:;
    r0 = 0x0u;
L_003fc550:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003fc59c; }
    r0 = _cfg_rd32((sp + 0x150u));
    r3 = _cfg_rd32((sp + 0x108u));
    r1 = (sp) + (0x8u);
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x130u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r9, r6, N, Z, C, V); }
    if (!Z) { goto L_003fc58c; }
    r2 = _cfg_rd32((sp + 0x134u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c91u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003fc5d4; }
L_003fc58c:;
    r4 = _cfg_rd32((sp + 0x120u));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003fc4dc; }
L_003fc598:;
    r0 = 0xc880446fu;
L_003fc59c:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003fc5cc; }
    r1 = _cfg_rd32((sp + 0x168u));
    r0 = _cfg_rd32((sp + 0x14cu));
    r5 = (sp) + (0x10cu);
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((sp + 0x16cu));
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = _cfg_rd32((sp + 0x11cu));
    _cfg_wr32((r0 + 0x10u), r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = 0x0u;
L_003fc5cc:;
    sp = (sp) + (0x174u);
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
L_003fc5d4:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x14cu), r4);
    goto L_003fc59c;
    return r0;
}

// DECOMP_FUNC(0x002d91a0, 380)
extern "C" u32 __h18_lift_002d91a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d91a0");
extern "C" u32 __h18_lift_002d91a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44e178u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x18u);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d92e0; }
    r1 = 0x53cu;
    s[16] = 0x0u;
    s[17] = 0x40900000u;
    s[18] = 0x40c9999au;
    s[19] = 0xbf800000u;
    r0 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    s[1] = 0x3dcccccdu;
    s[2] = 0x46c80000u;
    s[0] = 0x420c0000u;
    r1 = (r5) + (0x530u);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x114u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r6 = (r5) + (0x400u);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    r6 = (r6) + (0x108u);
    _cfg_wr32((r0 + 0x8u), s[19]);
    _cfg_wr32(r6, s[16]);
    _cfg_wr32((r6 + 0x4u), s[18]);
    r1 = (r5) + (0x520u);
    _cfg_wr32((r6 + 0x8u), s[17]);
    _cfg_wr32(r1, s[16]);
    _cfg_wr32((r1 + 0x4u), s[16]);
    r4 = (r5) + (0x400u);
    _cfg_wr32((r1 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0x12cu), s[17]);
    s[17] = 0x3f800000u;
    r1 = (sp) + (0xcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((sp + 0x14u), s[16]);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = _cfg_rd32((r4 + 0x12cu));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = r1;
    r1 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[1]);
    s[1] = r2;
    r2 = 0xc8u;
    r0 = r2;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[1] = r3;
    r3 = 0xf0u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = __h18_call_002bc828(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002c2210(r0, r1, r2, r3);
    r3 = (sp) + (0xcu);
    r2 = sp;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r4 = (r4) + (0x130u);
    s[3] = 0x3fd55555u;
    r1 = 0x1u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r5;
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    s[1] = s[17];
    s[0] = 0x40333333u;
    r0 = r5;
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
L_002d92e0:;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x003135ec, 380)
extern "C" u32 __h18_lift_003135ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBlurFilter_func_003135ec");
extern "C" u32 __h18_lift_003135ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0xc0u);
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
    r5 = r0;
    r0 = 0x34u;
    r1 = 0x3f7u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x8u);
    r8 = _cfg_rd32(r5);
    r4 = (r8) * (r0);
    r0 = 0x410044u;
    r0 = r0;
    r0 = 0x10u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    r9 = r0;
    if (Z || (N != V)) { goto L_00313740; }
    s[21] = 0xc0490fdbu;
    s[19] = 0x3f000000u;
    s[20] = 0x40000000u;
    s[22] = 0x408487eeu;
L_0031365c:;
    r0 = (r6) + ((r6 << 2u));
    r0 = (r0) + ((r6 << 3u));
    r7 = (r9) + ((r0 << 2u));
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r1 = (r1) + (0x1u);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32(r7, r1);
    _cfg_wr32((r7 + 0x4u), s[21]);
    r0 = _cfg_rd32((r5 + 0x10u));
    r4 = (r7) + (0x8u);
    _cfg_wr32((r7 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r7 + 0x14u), r0);
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = 0x0u;
    r2 = _cfg_rev32(r1);
    r3 = _cfg_rev32(r1);
    r12 = _cfg_rev32(r1);
    r10 = (r2 >> 16u);
    r2 = (r3 >> 8u);
    r3 = (r12 >> 24u);
    _cfg_wr8((r7 + 0xcu), r3);
    r1 = _cfg_rev32(r1);
    _cfg_wr8((r7 + 0xdu), r10);
    _cfg_wr8((r7 + 0xeu), r2);
    _cfg_wr8((r7 + 0xfu), r1);
    s[0] = _cfg_rd32((r5 + 0x28u));
    s[18] = _cfg_rd32((r5 + 0x24u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[19]));
    s[17] = _cfg_rd32((r5 + 0x1cu));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[18]) * _cfg_f32(s[0])));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[19]));
    s[1] = _cfg_rd32((r5 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x14u), s[17]);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[18]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x18u), s[1]);
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x20u), s[3]);
    _cfg_wr32((r4 + 0x24u), s[2]);
    _cfg_wr32((r4 + 0x28u), s[4]);
    _cfg_wr32((r7 + 0x4u), s[22]);
    if (N != V) { goto L_0031365c; }
L_00313740:;
    sp = (sp) + (0x8u);
    r0 = r9;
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

// DECOMP_FUNC(0x003a78d4, 380)
extern "C" u32 __h18_lift_003a78d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a78d4");
extern "C" u32 __h18_lift_003a78d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x610u);
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7a44; }
    r0 = (r4) + (0x96u);
    r0 = __h18_call_0022df64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a7a44; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x5a0u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r2 = (r4) + (0x14u);
    r0 = 0x1u;
    r6 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r5 = (r4) + (0x400u);
    r1 = _cfg_rd8((r4 + 0x5a4u));
    _cfg_wr8((r4 + 0x5a5u), r0);
    r5 = (r5) + (0x1a8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x20u);
    if (Z) { goto L_003a79b4; }
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r5 = _cfg_rd16((r0 + 0x4u));
    r0 = 0x4cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0;
    r2 = ((r5) & 0xFFFFu);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_003a7980:;
    r1 = 0x0u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r1 = 0x43d9c8u;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x4u), r0);
    sp = (sp) + (0x610u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0022e008(r0, r1, r2, r3);
L_003a79b4:;
    /* nop/hint */
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r2 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd8s((r4 + 0x94u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = ((r5) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (0x0u) - (r6);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = 0x2du;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r6 = (sp) + (0x4u);
    r0 = ((r5) & 0xFFFFu);
    r1 = r6;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r2 = ((r5) & 0xFFFFu);
    r3 = r6;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a7980;
L_003a7a44:;
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ae354, 380)
extern "C" u32 __h18_lift_003ae354(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("script_vm_func_003ae354");
extern "C" u32 __h18_lift_003ae354(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r6 = r1; _cfg_logic_f(r6, N, Z);
    r8 = 0x1u;
    r9 = 0x0u;
    r11 = 0x439c88u;
    r0 = 0x7e38u;
    r5 = _cfg_rd32((sp + 0x28u));
    r4 = _cfg_rd32((r11 + 0x20u));
    r1 = (r0) + (0xcu);
    r12 = (r0) + (0x65u);
    r7 = (r4) + (0x7c00u);
    _cfg_wr32((r0 + r4), r8);
    r7 = (r7) + (0x23cu);
    _cfg_wr32((r1 + r4), r9);
    r10 = (r0) + (0x66u);
    _cfg_wr32(r7, r6);
    _cfg_wr8((r12 + r4), r2);
    _cfg_wr8((r10 + r4), r3);
    r2 = _cfg_rd32((sp + 0x2cu));
    if (Z) { r3 = 0x0u; }
    if (!Z) { r3 = r5; }
    r1 = r6;
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_001e1000(r0, r1, r2, r3);
    r0 = (r4) + (0x7e00u);
    r1 = _cfg_rd32(r7);
    r3 = _cfg_rd8s((r0 + 0x9eu));
    r2 = _cfg_rd8s((r0 + 0x9du));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00206204(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003ae40c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae40c; }
    r0 = 0xc9d8u;
    r3 = 0x28u;
    r2 = (r0) + (0x8u);
    r1 = (r0) | (_cfg_asr32(r0, 12u));
    _cfg_wr8((r0 + r4), r8);
    _cfg_wr32((r1 + r4), r3);
    r0 = (0x3ae3fcu) + (0xb8u);
    _cfg_wr32((r2 + r4), r9);
    r0 = __h18_call_0026ca24(r0, r1, r2, r3);
    r0 = __h18_call_0026ca0c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0026c9e8(r0, r1, r2, r3);
L_003ae40c:;
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) | (r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003ae4a4; }
    r5 = _cfg_rd32((r11 + 0x20u));
    r1 = (~(0x0u));
    r0 = (r5) + (0x7c00u);
    r0 = (r0) + (0x294u);
    r8 = r0;
    r0 = __h18_call_0027edf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    r7 = (r5) + (0x7e00u);
    r1 = 0x1u;
    _cfg_wr16((r7 + 0x94u), r0);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0x96u), r0);
    r0 = _cfg_rd32(r5);
    r1 = 0x2u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0x98u), r0);
    r0 = _cfg_rd32(r5);
    r1 = 0x3u;
    r0 = __h18_call_0022cac4(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0x9au), r0);
    r0 = (r5) + (0x2000u);
    r1 = r8;
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002adb34(r0, r1, r2, r3);
    r0 = (r4) + (0x2000u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x460u);
    if (Z) { goto L_003ae49c; }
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
    return __h18_call_002dc3fc(r0, r1, r2, r3);
L_003ae49c:;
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
    return __h18_call_002e4328(r0, r1, r2, r3);
L_003ae4a4:;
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

// DECOMP_FUNC(0x0030f924, 384)
extern "C" u32 __h18_lift_0030f924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030f924");
extern "C" u32 __h18_lift_0030f924(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    s[1] = 0x4222f983u;
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    sp = (sp) - (0x14u);
    s[0] = s[17];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[16] = s[0];
    s[0] = s[17];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    r1 = 0x4ea81cu;
    { u32 _b = r5;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r2 = (r1) + (0x100u);
    r0 = (r1) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    s[5] = _cfg_rd32((r1 + 0x100u));
    s[4] = _cfg_rd32((r1 + 0x104u));
    s[3] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    s[2] = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0030f9b0; }
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[3]));
    s[6] = s[4];
    s[4] = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    r0 = _b + 4u;
    }
    s[5] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
L_0030f9b0:;
    r0 = (r1) + (0x100u);
    s[3] = 0x3f800000u;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[16]));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x8u), r3);
    _cfg_wr32((sp + 0xcu), r0);
    s[5] = _cfg_rd32(sp);
    s[7] = _cfg_rd32((sp + 0x8u));
    s[6] = _cfg_rd32((sp + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[7]));
    s[9] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[11] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[12] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    r1 = 0x0u;
    s[5] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[8]));
    s[14] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[10]));
    s[13] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[9]));
    s[15] = s[4];
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[18] = s[6];
    s[17] = s[0];
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[11]) * _cfg_f32(s[1])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[11]) * _cfg_f32(s[1])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[14]) * _cfg_f32(s[16])));
    _cfg_wr32(r4, s[8]);
    _cfg_wr32((r4 + 0x4u), s[15]);
    _cfg_wr32((r4 + 0x8u), s[6]);
    _cfg_wr32((r4 + 0xcu), s[2]);
    _cfg_wr32((r4 + 0x10u), s[4]);
    _cfg_wr32((r4 + 0x14u), s[9]);
    _cfg_wr32((r4 + 0x18u), s[17]);
    _cfg_wr32((r4 + 0x1cu), s[2]);
    _cfg_wr32((r4 + 0x20u), s[18]);
    _cfg_wr32((r4 + 0x24u), s[0]);
    _cfg_wr32((r4 + 0x28u), s[10]);
    _cfg_wr32((r4 + 0x2cu), s[2]);
    _cfg_wr32((r4 + 0x30u), r1);
    _cfg_wr32((r4 + 0x34u), r1);
    _cfg_wr32((r4 + 0x38u), r1);
    _cfg_wr32((r4 + 0x3cu), r1);
    _cfg_wr32((r4 + 0x3cu), s[3]);
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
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

// DECOMP_FUNC(0x003f9258, 388)
extern "C" u32 __h18_lift_003f9258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9258");
extern "C" u32 __h18_lift_003f9258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[17] = _cfg_rd32((r0 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = _cfg_rd32((r4 + 0x14u));
    r3 = _cfg_rd16(r4);
    r0 = (r4) + (0x14u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r2 = (r4) + ((r3 << 2u));
    if (C && !Z) { goto L_003f9328; }
    r12 = _cfg_rd32((r2 + 0x10u));
    r0 = (r2) + (0x10u);
    r12 = (r12 << 20u);
    r12 = (r12 >> 20u);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (C) { goto L_003f9328; }
    r0 = (r3) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[16];
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r4) + ((r0 << 2u));
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    r3 = (r3 << 20u);
    r3 = (r3 >> 20u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f9310; }
L_003f92f8:;
    r3 = _cfg_rd32((r0 - 0x4u));
    r0 = (r0 - 0x4u);
    r3 = (r3 << 20u);
    r3 = (r3 >> 20u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C) { goto L_003f92f8; }
    goto L_003f9328;
L_003f9310:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r3 = (r3 << 20u);
    r3 = (r3 >> 20u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f9310; }
    r0 = (r0) - (0x4u);
L_003f9328:;
    r2 = (r2) + (0x10u);
    r1 = _cfg_rd32(r0);
    r3 = (r1 << 20u);
    r3 = (r3 >> 20u);
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (!Z) { goto L_003f936c; }
    r0 = (r1 >> 12u);
    s[0] = r0;
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    goto L_003f93c8;
L_003f936c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    r1 = (r1 >> 12u);
    s[4] = _cfg_rd32((r4 + 0x8u));
    r2 = (r0 << 20u);
    r0 = (r0 >> 12u);
    r2 = (r2 >> 20u);
    s[1] = r2;
    s[6] = 0x3f800000u;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[5] = s[1];
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    s[0] = r1;
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
L_003f93c8:;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002cfe24, 392)
extern "C" u32 __h18_lift_002cfe24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cfe24");
extern "C" u32 __h18_lift_002cfe24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x3000u);
    r5 = r0;
    _cfg_wr8((r6 + 0x7du), r2);
    _cfg_wr8((r6 + 0x7eu), r3);
    r7 = r3;
    _cfg_wr32((r6 + 0x5cu), r1);
    r0 = __h18_call_0019931c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_002cfe8c; }
L_002cfe54:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = r2;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002cfe54; }
    r0 = _cfg_rd8((r6 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cfea0; }
L_002cfe8c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x1u;
    r1 = 0x2au;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002cfea0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002cfed8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_002cff34; }
L_002cfed8:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = r5;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002cffa4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002cffa4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x3du;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002cff34:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_002cff90; }
    r1 = 0x0u;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = 0x0u;
L_002cff50:;
    r1 = 0x0u;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002cff50; }
    r0 = 0x11u;
    _cfg_wr32((r6 + 0x54u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x1u;
    r1 = 0x10u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002cff90:;
    r1 = _cfg_rd32((r6 + 0x5cu));
    r2 = r7;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0028d1d4(r0, r1, r2, r3);
L_002cffa4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00334a6c, 392)
extern "C" u32 __h18_lift_00334a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00334a6c");
extern "C" u32 __h18_lift_00334a6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r7 = r0;
    r8 = r1;
    r0 = _cfg_rd32((r0 + 0x8u));
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00334bd4; }
L_00334a8c:;
    r0 = 0x1fe8u;
    r6 = (r8) + ((r5 << 3u));
    r1 = _cfg_rd32((r0 + r6));
    r0 = r8;
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    r6 = (r6) + (0x1c00u);
    r6 = (r6) + (0x3e4u);
    r4 = r0;
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00334ae4; }
    r0 = r4;
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_00334ae4; }
    r0 = _cfg_rd32(r6);
    r1 = 0x7u;
    r0 = (r0) | (0x1u);
    _cfg_wr32(r6, r0);
    r0 = r4;
    r0 = __h18_call_0029423c(r0, r1, r2, r3);
L_00334ae4:;
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00334bb8; }
    r0 = r4;
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_00334bb8; }
    r0 = r4;
    r0 = __h18_call_0023fce0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = (r5) + ((r5 << 3u));
    r0 = (r0) | (0x2u);
    _cfg_wr32(r6, r0);
    r1 = (r8) + ((r1 << 3u));
    r2 = _cfg_rd32((r4 + 0x4u));
    r0 = (r1) + (0x1000u);
    r0 = (r0) + (0x74u);
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x14u), r1);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r0 + 0x2cu), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x34u), r1);
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r0 + 0x38u), r1);
    r1 = _cfg_rd8((r4 + 0x3cu));
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = _cfg_rd8((r4 + 0x3du));
    _cfg_wr8((r0 + 0x3du), r1);
    r1 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((r0 + 0x40u), r1);
    r1 = _cfg_rd32((r4 + 0x44u));
    _cfg_wr32((r0 + 0x44u), r1);
L_00334bb8:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00334a8c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00334bec; }
L_00334bd4:;
    r0 = 0x6u;
    _cfg_wr32(r7, r0);
    r1 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0033445c(r0, r1, r2, r3);
L_00334bec:;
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

// DECOMP_FUNC(0x00370890, 392)
extern "C" u32 __h18_lift_00370890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370890");
extern "C" u32 __h18_lift_00370890(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r5 = r0;
    r7 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003709fc; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_00370eb4(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003709fc; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_003719b0(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003709fc; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_00370ca4(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003709fc; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_00370a18(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003709fc; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_0037143c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r6 = r0;
    if (N) { goto L_003709fc; }
    r1 = _cfg_rd8((r5 + 0x1f7u));
    r8 = 0x1u;
    r0 = r7;
    r1 = (r8) & ~(r1); _cfg_logic_f(r1, N, Z);
    r4 = 0x0u;
    if (Z) { goto L_003709f8; }
    r1 = _cfg_rd32((r5 + 0x218u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1000u, N, Z, C, V); }
    if (Z) { goto L_00370a04; }
    r0 = __h18_call_00368cc0(r0, r1, r2, r3);
L_00370974:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x80000000u); }
    if (Z) { goto L_003709f8; }
    r1 = (r5) + (0x1ecu);
    r2 = sp;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_003709b8; }
    r3 = _cfg_rd32(r1);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd8((r1 + 0x4u));
    _cfg_wr8((sp + 0x4u), r3);
    _cfg_wr8((r1 + 0x4u), r0);
    _cfg_wr32(r1, r2);
L_003709b8:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003709f8; }
    r0 = _cfg_rd8((sp + 0x4u));
    r5 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003709f8; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003709f8:;
    r0 = (r4) | (r6);
L_003709fc:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00370a04:;
    /* nop/hint */
    r0 = __h18_call_0036c070(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00370974;
    return r0;
}

// DECOMP_FUNC(0x003dc730, 392)
extern "C" u32 __h18_lift_003dc730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dc730");
extern "C" u32 __h18_lift_003dc730(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0xfcu);
    sp = (sp) - (0x90u);
    r6 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc794; }
L_003dc754:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x8cu;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r1 << 2u));
    r1 = (r0) + (0x1d00u);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dc788; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8ac; }
L_003dc788:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc754; }
L_003dc794:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc7e4; }
L_003dc7a0:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x8cu;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r1 << 2u));
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0xf30u);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dc7d8; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8ac; }
L_003dc7d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc7a0; }
L_003dc7e4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc834; }
L_003dc7f0:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x8cu;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r1 << 2u));
    r1 = (r0) + (0x2000u);
    r1 = (r1) + (0x160u);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dc828; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8ac; }
L_003dc828:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc7f0; }
L_003dc834:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc884; }
L_003dc840:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x8cu;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r1 << 2u));
    r1 = (r0) + (0x2000u);
    r1 = (r1) + (0x390u);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dc878; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8ac; }
L_003dc878:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc840; }
L_003dc884:;
    r0 = 0x3034u;
    r0 = _cfg_rd32((r0 + r5));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8a8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc8ac; }
L_003dc8a8:;
    r0 = 0x1u;
L_003dc8ac:;
    sp = (sp) + (0x90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031a9a8, 396)
extern "C" u32 __h18_lift_0031a9a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonTexPivot_func_0031a9a8");
extern "C" u32 __h18_lift_0031a9a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x410244u;
    sp = (sp) - (0xcu);
    r1 = 0x23u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x148u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x148u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x4u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x24u), r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x20u), s[0]);
    if (Z) { goto L_0031ab1c; }
    r0 = 0x4cu;
    _cfg_wr32(sp, r0);
    r3 = 0x4737c2u;
    r2 = 0x4u;
    r1 = 0x2u;
    r0 = 0x1u;
    r0 = __h18_call_002474a0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x13cu), r0);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = r5;
    r0 = __h18_call_0024c60c(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x10cu;
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_0024c5ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031ab1c; }
    r1 = _cfg_rd16((r5 + 0x1cu));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_0031ab1c; case 1u: goto L_0031aab8; case 2u: goto L_0031aad4; case 3u: goto L_0031ab1c; case 4u: goto L_0031aae8; case 5u: goto L_0031ab1c; case 6u: goto L_0031ab1c; case 7u: goto L_0031ab10; case 8u: goto L_0031ab1c; case 9u: goto L_0031aab8; default: break; } }
    goto L_0031ab1c;
L_0031aab8:;
    r2 = _cfg_rd32((r4 + 0x13cu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_0024745c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0031ab1c;
L_0031aad4:;
    /* nop/hint */
    r0 = __h18_call_00249324(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x144u), r0);
    /* nop/hint */
    goto L_0031ab1c;
L_0031aae8:;
    r0 = _cfg_rd32(r0);
    r5 = _cfg_rd32((r4 + 0x13cu));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0024c5dc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    /* nop/hint */
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0031ab1c;
L_0031ab10:;
    /* nop/hint */
    r0 = __h18_call_00249588(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x140u), r0);
L_0031ab1c:;
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003df164, 396)
extern "C" u32 __h18_lift_003df164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df164");
extern "C" u32 __h18_lift_003df164(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = 0x0u;
    r8 = (0x3df178u) + (0x15cu);
    r5 = r7;
    _cfg_wr32((sp + 0x10u), r0);
    r4 = _cfg_rd32(r1);
    r6 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003df1b8; }
L_003df18c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x40u;
    r1 = r8;
    r0 = _cfg_rd32((r0 + (r5 << 3u)));
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003df2c0; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_003df18c; }
L_003df1b8:;
    r0 = r7;
L_003df1bc:;
    r2 = 0xau;
    r1 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100befu)(r0, r1, r2, r3);
    r4 = r0;
    r5 = r1;
    r3 = 0x1u;
    r1 = 0x7b2u;
    r2 = r3;
    r0 = (sp) + (0x18u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr32((sp + 0xcu), r7);
    r0 = __h18_call_002b5b94(r0, r1, r2, r3);
    r12 = 0xf4240u;
    r3 = r4;
    r1 = 0x0u;
    { u64 _p = (static_cast<u64>(r3) * static_cast<u64>(r12)); r2 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r12 = r4 + (r5 * r12);
    r5 = 0xd7b634dbu;
    r1 = r12 + (r3 * r1);
    r12 = 0x0u;
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r5)); r9 = static_cast<u32>(_p); r8 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r5)); r9 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_rd32(r0);
    r8 = r8 + (r12 * r5);
    r10 = _cfg_asr32(r1, 31u);
    r6 = r12;
    r5 = r11 + (r10 * r5);
    _cfg_wr32(sp, r3);
    lr = _cfg_rd32((r0 + 0x4u));
    r8 = r8 + (r2 * r6);
    r0 = 0x431bde82u;
    r6 = r5 + (r1 * r12);
    r5 = _cfg_add_f(r9, r8, N, Z, C, V);
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r0)); r7 = static_cast<u32>(_p); r8 = static_cast<u32>(_p >> 32); }
    r6 = (r6) + (r12) + (C ? 1u : 0u);
    r3 = r12;
    r4 = r12;
    r12 = r8 + (r12 * r0);
    r5 = _cfg_add_f(r5, r7, N, Z, C, V);
    r2 = r12 + (r2 * r3);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r8 = static_cast<u32>(_p >> 32); }
    r2 = (r2) + (r4) + (C ? 1u : 0u);
    r0 = r8 + (r10 * r0);
    r4 = _cfg_asr32(r2, 31u);
    r3 = r0 + (r1 * r3);
    r2 = _cfg_add_f(r2, r6, N, Z, C, V);
    r4 = (r4) + (_cfg_asr32(r6, 31u)) + (C ? 1u : 0u);
    r0 = _cfg_add_f(r12, r2, N, Z, C, V);
    r2 = (r3) + (r4) + (C ? 1u : 0u);
    r3 = (r1 >> 31u);
    r1 = (r0 >> 18u);
    r0 = (r1) | ((r2 << 14u));
    r1 = _cfg_asr32(r2, 18u);
    r2 = _cfg_add_f(r3, r0, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    r3 = (r1) + (0x0u) + (C ? 1u : 0u);
    r1 = _cfg_add_f(r2, r0, N, Z, C, V);
    r2 = _cfg_rd32((sp + 0x10u));
    r0 = (r3) + (lr) + (C ? 1u : 0u);
    _cfg_wr32((r2 + 0x4u), r0);
    _cfg_wr32(r2, r1);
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
L_003df2c0:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x4u;
    r1 = (r1) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + r1));
    goto L_003df1bc;
    return r0;
}
