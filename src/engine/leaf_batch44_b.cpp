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

extern "C" u32 __h18_call_002aed40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aed40"); // 0x002aed40
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b94"); // 0x002b5b94
extern "C" u32 __h18_call_0026e88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026e88c"); // 0x0026e88c
extern "C" u32 __h18_call_00263194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263194"); // 0x00263194
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c


extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0015ed54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015ed54"); // 0x0015ed54
extern "C" u32 __h18_call_0015ef0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015ef0c"); // 0x0015ef0c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44


extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_00130244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00130244"); // 0x00130244
extern "C" u32 __h18_call_00235eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235eec"); // 0x00235eec
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002b5d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5d70"); // 0x002b5d70
extern "C" u32 __h18_call_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b756c"); // 0x002b756c
extern "C" u32 __h18_call_002bb88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb88c"); // 0x002bb88c
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4


extern "C" u32 __h18_call_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58"); // 0x0027dc58
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002d8bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d8bd4"); // 0x002d8bd4
extern "C" u32 __h18_call_002d8c60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d8c60"); // 0x002d8c60
extern "C" u32 __h18_call_0033e2dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033e2dc"); // 0x0033e2dc
extern "C" u32 __h18_call_0033e338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033e338"); // 0x0033e338


extern "C" u32 __h18_call_0023610c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023610c"); // 0x0023610c
extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_00245bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245bb8"); // 0x00245bb8
extern "C" u32 __h18_call_00256bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256bec"); // 0x00256bec
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_00263720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263720"); // 0x00263720
extern "C" u32 __h18_call_002ae474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae474"); // 0x002ae474
extern "C" u32 __h18_call_002ae49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae49c"); // 0x002ae49c
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_00357be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00357be4"); // 0x00357be4
extern "C" u32 __h18_call_0035a080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a080"); // 0x0035a080
extern "C" u32 __h18_call_0035a154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a154"); // 0x0035a154
extern "C" u32 __h18_call_0036f49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036f49c"); // 0x0036f49c
extern "C" u32 __h18_call_003e0738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0738"); // 0x003e0738
extern "C" u32 __h18_call_003e0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0790"); // 0x003e0790


extern "C" u32 __h18_call_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00126edc"); // 0x00126edc
extern "C" u32 __h18_call_00240420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240420"); // 0x00240420
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002a150c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a150c"); // 0x002a150c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bcf34"); // 0x002bcf34
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_00337020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00337020"); // 0x00337020
extern "C" u32 __h18_call_00361b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00361b70"); // 0x00361b70
extern "C" u32 __h18_call_00361b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00361b7c"); // 0x00361b7c
extern "C" u32 __h18_call_00386144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00386144"); // 0x00386144
extern "C" u32 __h18_call_0038f950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038f950"); // 0x0038f950
extern "C" u32 __h18_call_003d8c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d8c44"); // 0x003d8c44


extern "C" u32 __h18_call_0010fa24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fa24"); // 0x0010fa24
extern "C" u32 __h18_call_00121d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121d70"); // 0x00121d70
extern "C" u32 __h18_call_00237ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00237ad4"); // 0x00237ad4
extern "C" u32 __h18_call_002a6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6e10"); // 0x002a6e10
extern "C" u32 __h18_call_002ad46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad46c"); // 0x002ad46c
extern "C" u32 __h18_call_002b5a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002b5a04"); // 0x002b5a04
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002bac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac34"); // 0x002bac34
extern "C" u32 __h18_call_002baca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002baca8"); // 0x002baca8
extern "C" u32 __h18_call_002bacec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bacec"); // 0x002bacec
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5c4"); // 0x002bb5c4
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c4000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4000"); // 0x002c4000
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00351e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351e18"); // 0x00351e18
extern "C" u32 __h18_call_00351e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351e68"); // 0x00351e68
extern "C" u32 __h18_call_00351e98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351e98"); // 0x00351e98
extern "C" u32 __h18_call_00351ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351ee0"); // 0x00351ee0


extern "C" u32 __h18_call_00139bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139bac"); // 0x00139bac
extern "C" u32 __h18_call_00139bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139bd8"); // 0x00139bd8
extern "C" u32 __h18_call_00139c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139c04"); // 0x00139c04
extern "C" u32 __h18_call_00139fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139fd8"); // 0x00139fd8
extern "C" u32 __h18_call_0013a1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a1d4"); // 0x0013a1d4
extern "C" u32 __h18_call_0013a480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a480"); // 0x0013a480
extern "C" u32 __h18_call_0013a62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013a62c"); // 0x0013a62c
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_002885d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002885d4"); // 0x002885d4
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002b5a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002b5a04"); // 0x002b5a04
extern "C" u32 __h18_call_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5b38"); // 0x002b5b38
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7b0"); // 0x002bb7b0
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00360cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360cd8"); // 0x00360cd8
extern "C" u32 __h18_call_003eb4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003eb4f4"); // 0x003eb4f4


extern "C" u32 __h18_call_0010fc44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010fc44"); // 0x0010fc44
extern "C" u32 __h18_call_0010fca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010fca0"); // 0x0010fca0
extern "C" u32 __h18_call_00150e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150e38"); // 0x00150e38
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00155720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155720"); // 0x00155720
extern "C" u32 __h18_call_001db94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db94c"); // 0x001db94c
extern "C" u32 __h18_call_0023d04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d04c"); // 0x0023d04c
extern "C" u32 __h18_call_0023f440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023f440"); // 0x0023f440
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7c04"); // 0x002a7c04
extern "C" u32 __h18_call_002a7dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7dd8"); // 0x002a7dd8
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf798"); // 0x002bf798
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5fbc"); // 0x002c5fbc



extern "C" u32 __h18_call_00100b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100b44"); // 0x00100b44
extern "C" u32 __h18_call_00109690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_00109690"); // 0x00109690
extern "C" u32 __h18_call_0010b974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_0010b974"); // 0x0010b974
extern "C" u32 __h18_call_0010c5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_0010c5d4"); // 0x0010c5d4
extern "C" u32 __h18_call_0010d370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010d370"); // 0x0010d370
extern "C" u32 __h18_call_0010d40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_0010d40c"); // 0x0010d40c
extern "C" u32 __h18_call_00119cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00119cc8"); // 0x00119cc8
extern "C" u32 __h18_call_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858"); // 0x00123858
extern "C" u32 __h18_call_0012638c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0012638c"); // 0x0012638c
extern "C" u32 __h18_call_00128098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128098"); // 0x00128098
extern "C" u32 __h18_call_0012fbf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012fbf4"); // 0x0012fbf4
extern "C" u32 __h18_call_0014e584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014e584"); // 0x0014e584
extern "C" u32 __h18_call_001dcd28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dcd28"); // 0x001dcd28
extern "C" u32 __h18_call_002217d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectProcess_func_002217d8"); // 0x002217d8
extern "C" u32 __h18_call_002227dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002227dc"); // 0x002227dc
extern "C" u32 __h18_call_002315b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002315b4"); // 0x002315b4
extern "C" u32 __h18_call_002315c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002315c8"); // 0x002315c8
extern "C" u32 __h18_call_00231b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231b54"); // 0x00231b54
extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_00233ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233ac0"); // 0x00233ac0
extern "C" u32 __h18_call_00234278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234278"); // 0x00234278
extern "C" u32 __h18_call_002347ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347ac"); // 0x002347ac
extern "C" u32 __h18_call_002347b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347b8"); // 0x002347b8
extern "C" u32 __h18_call_00234a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234a3c"); // 0x00234a3c
extern "C" u32 __h18_call_0023554c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023554c"); // 0x0023554c
extern "C" u32 __h18_call_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239fac"); // 0x00239fac
extern "C" u32 __h18_call_0023a068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a068"); // 0x0023a068
extern "C" u32 __h18_call_0023a11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a11c"); // 0x0023a11c
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024eed4"); // 0x0024eed4
extern "C" u32 __h18_call_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002573ec"); // 0x002573ec
extern "C" u32 __h18_call_002597cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002597cc"); // 0x002597cc
extern "C" u32 __h18_call_00263140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263140"); // 0x00263140
extern "C" u32 __h18_call_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f25c"); // 0x0026f25c
extern "C" u32 __h18_call_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fc24"); // 0x0026fc24
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de94"); // 0x0027de94
extern "C" u32 __h18_call_0027ec30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027ec30"); // 0x0027ec30
extern "C" u32 __h18_call_0027ec98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027ec98"); // 0x0027ec98
extern "C" u32 __h18_call_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0"); // 0x0027eda0
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_00287590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287590"); // 0x00287590
extern "C" u32 __h18_call_002876d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002876d0"); // 0x002876d0
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00291e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00291e48"); // 0x00291e48
extern "C" u32 __h18_call_00293ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293ca8"); // 0x00293ca8
extern "C" u32 __h18_call_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c"); // 0x0029423c
extern "C" u32 __h18_call_00294334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294334"); // 0x00294334
extern "C" u32 __h18_call_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284"); // 0x00295284
extern "C" u32 __h18_call_00295300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295300"); // 0x00295300
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_0029933c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029933c"); // 0x0029933c
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_002a14e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a14e8"); // 0x002a14e8
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a515c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a515c"); // 0x002a515c
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a6228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6228"); // 0x002a6228
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a882c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a882c"); // 0x002a882c
extern "C" u32 __h18_call_002a8978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8978"); // 0x002a8978
extern "C" u32 __h18_call_002a8ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8ab0"); // 0x002a8ab0
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14"); // 0x002adb14
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002b67c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67c0"); // 0x002b67c0
extern "C" u32 __h18_call_002b67e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67e0"); // 0x002b67e0
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002baca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002baca8"); // 0x002baca8
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988"); // 0x002bb988
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bcfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bcfcc"); // 0x002bcfcc
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf8d4"); // 0x002bf8d4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_002c1df4"); // 0x002c1df4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b90"); // 0x002c2b90
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4460"); // 0x002c4460
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c57a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57a4"); // 0x002c57a4
extern "C" u32 __h18_call_002c57b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57b4"); // 0x002c57b4
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_0031e500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031e500"); // 0x0031e500
extern "C" u32 __h18_call_00353bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353bf8"); // 0x00353bf8
extern "C" u32 __h18_call_003c3034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3034"); // 0x003c3034
extern "C" u32 __h18_call_003d5a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d5a5c"); // 0x003d5a5c
extern "C" u32 __h18_call_003d9948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9948"); // 0x003d9948
extern "C" u32 __h18_call_003df108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df108"); // 0x003df108
extern "C" u32 __h18_call_003eb4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003eb4f4"); // 0x003eb4f4


// Batch 44 B: 100 CFG-checked, disjoint TODO functions encoded byte-for-byte.

// DECOMP_FUNC(0x001f7e1c, 228)
extern "C" u32 __h18_lift_001f7e1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlCamera_func_001f7e1c");
extern "C" u32 __h18_lift_001f7e1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x1e4928u;
    r1 = 0x2c9decu;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1f7e58u) + (0x58u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r5 = 0x4342c8u;
    _cfg_wr32((r4 + 0x44u), r0);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f7e98; }
    r1 = 0x939u;
    r0 = (0x1f7e78u) + (0x50u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x848u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
L_001f7e98:;
    sp = (sp) + (0x14u);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_003d5a5c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00243390, 232)
extern "C" u32 __h18_lift_00243390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243390");
extern "C" u32 __h18_lift_00243390(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    sp = (sp) - (0x8u);
    r7 = r2;
    r8 = r3;
    r1 = 0x2c4u;
    r0 = (0x2433b4u) + (0xa0u);
    r0 = r0;
    r10 = 0x1u;
    r9 = 0x10u;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = r0;
    lr = (r4) + (0x8u);
    r0 = 0x8u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    lr = (r4) + (0x18u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r4;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r1 = 0x2cfu;
    r0 = (0x243418u) + (0x3cu);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r5 = r0;
    r2 = 0x68u;
    r1 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r1 = 0x2u;
    return __h18_call_002573ec(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002f3480, 240)
extern "C" u32 __h18_lift_002f3480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_002f3480");
extern "C" u32 __h18_lift_002f3480(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x2eb574u;
    r1 = 0x30faa4u;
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
    r0 = (0x2f34bcu) + (0x58u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = 0xc42u;
    r0 = (0x2f34ccu) + (0x64u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x434290u;
    _cfg_wr32(r1, r0);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b3b30, 248)
extern "C" u32 __h18_lift_001b3b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("jyoucyu_func_001b3b30");
extern "C" u32 __h18_lift_001b3b30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r1 = 0x4cu;
    r0 = (0x1b3b44u) + (0x8cu);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = 0xcu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = 0x446d78u;
    r5 = 0x0u;
    r3 = 0x1c0300u;
    r2 = 0x20fd44u;
    _cfg_wr32(r1, r0);
    _cfg_wr8((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = r0;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r5;
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x1b3ba0u) + (0x6cu);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r2 = 0x1e9728u;
    _cfg_wr32(r4, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x84u;
    r0 = (0x1b3bc4u) + (0x58u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de2a4, 248)
extern "C" u32 __h18_lift_002de2a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("effMenu_func_002de2a4");
extern "C" u32 __h18_lift_002de2a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r5 = r0;
    r8 = r1;
    r6 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r7 = r3;
    s[16] = _cfg_rd32((sp + 0x28u));
    r1 = 0xab0u;
    r0 = (0x2de2d0u) + (0x98u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x44u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = r8;
    { u32 _a = r4; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de358; }
    r1 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de334; }
L_002de324:;
    r0 = r1;
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002de324; }
L_002de334:;
    _cfg_wr32((r0 + 0x40u), r4);
    r4 = (r4) + (0x3cu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
L_002de340:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002de358:;
    _cfg_wr32((r5 + 0x8u), r4);
    _cfg_wr32((r4 + 0x3cu), r2);
    _cfg_wr32((r4 + 0x40u), r2);
    goto L_002de340;
    return r0;
}

// DECOMP_FUNC(0x001a8f00, 252)
extern "C" u32 __h18_lift_001a8f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a8f00");
extern "C" u32 __h18_lift_001a8f00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0x447a78u;
    sp = (sp) - (0x80u);
    r2 = 0x1u;
    r0 = 0x0u;
    r4 = _cfg_rd32(r3);
    r1 = 0x49f91cu;
    r4 = (r4) + (0xc000u);
    r4 = (r4) + (0xbd0u);
    _cfg_wr8(r4, r2);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x18u, N, Z, C, V);
    if (Z) { goto L_001a8fa4; }
    r3 = r2;
    r1 = (0x1a8f50u) + (0x74u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001a8f54:;
    r1 = 0x7u;
    r0 = sp;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = s[0];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001a8fa4:;
    r1 = (0x1a8facu) + (0x38u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001a8f54;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00103aa0, 256)
extern "C" u32 __h18_lift_00103aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdNgc_func_00103aa0");
extern "C" u32 __h18_lift_00103aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002c5fbc(r0, r1, r2, r3);
    r1 = 0x5du;
    r0 = (0x103ab8u) + (0x68u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10000u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x464fd8u;
    r5 = 0x4e0e88u;
    _cfg_wr32(r1, r0);
    r1 = r0;
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0010fc44(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00103b18; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0010fca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103b18; }
    r1 = _cfg_rd32(r5);
    r0 = 0x1u;
    r1 = (r1) | (0x1u);
    _cfg_wr32(r5, r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00103b18:;
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00247c64, 256)
extern "C" u32 __h18_lift_00247c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SaveLoad_Thread_func_00247c64");
extern "C" u32 __h18_lift_00247c64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r8 = r3;
    r4 = _cfg_rd32((sp + 0x28u));
    r1 = 0xfeu;
    r0 = (0x247c88u) + (0x94u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x5cu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r10 = 0x43e310u;
    r11 = (~(0x0u));
    r1 = (r0) + (0x4u);
    r9 = 0x0u;
    _cfg_wr32((r10 + 0x4u), r0);
    _cfg_wr8(r0, r5);
    _cfg_wr32((r0 + 0x20u), r11);
    _cfg_wr32((r0 + 0x18u), r4);
    _cfg_wr32((r0 + 0x14u), r8);
    _cfg_wr32((r0 + 0x24u), r11);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r9);
    }
    r4 = r0;
    _cfg_wr32((r0 + 0x58u), r9);
    _cfg_wr32((r0 + 0x50u), r9);
    r1 = (r0) + (0x50u);
    _cfg_wr32((r0 + 0x54u), r9);
    r0 = 0x404338u;
    r2 = r9;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00247d0c; }
    r0 = 0x404354u;
    r2 = 0x0u;
    r1 = (r4) + (0x54u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
L_00247d0c:;
    _cfg_wr32((r10 + 0xcu), r11);
    _cfg_wr8((r10 + 0x2u), r9);
    _cfg_wr8((r10 + 0x3u), r9);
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

// DECOMP_FUNC(0x00398cc4, 256)
extern "C" u32 __h18_lift_00398cc4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_00398cc4");
extern "C" u32 __h18_lift_00398cc4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = r1;
    r7 = r2;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    s[16] = s[0];
    r5 = _cfg_rd32((sp + 0x2cu));
    r6 = _cfg_rd32((sp + 0x28u));
    r0 = 0x3u;
    r0 = __h18_call_002aed40(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = ((r4) & 0xFFFFu);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x44u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xffff8140u; }
    s[4] = s[16];
    r1 = 0x323232ffu;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x72e027ffu; }
    s[2] = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398d3c; }
    s[0] = 0x3f333333u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[0]));
    _cfg_vcmp_f(s[2], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[2]; }
L_00398d3c:;
    r0 = (r4 >> 8u);
    s[3] = s[2];
    _cfg_wr8(sp, r0);
    r2 = 0x0u;
    _cfg_wr8((sp + 0x1u), r4);
    _cfg_wr8((sp + 0x2u), r2);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r2 = sp;
    if (Z) { goto L_00398d84; }
    s[0] = r8;
    r0 = 0x4u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r7;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00398d9c;
L_00398d84:;
    s[0] = r8;
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r7;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_00398d9c:;
    sp = (sp) + (0x8u);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002bf710(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0021ad44, 260)
extern "C" u32 __h18_lift_0021ad44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlAIScript_func_0021ad44");
extern "C" u32 __h18_lift_0021ad44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = 0x151u;
    sp = (sp) - (0x14u);
    r0 = (0x21ad5cu) + (0x98u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x90u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r5 = 0x434260u;
    r2 = 0x20ec0cu;
    r1 = 0x2e05d8u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    _cfg_wr32(sp, r2);
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x21adb0u) + (0x84u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r0);
    r4 = _cfg_rd32(r5);
    r5 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021add0; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_0021add0:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ade4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r5);
L_0021ade4:;
    _cfg_wr32((r4 + 0xcu), r5);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010dbc0, 264)
extern "C" u32 __h18_lift_0010dbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMdlManager_func_0010dbc0");
extern "C" u32 __h18_lift_0010dbc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x36du;
    sp = (sp) - (0xcu);
    r0 = (0x10dbd8u) + (0x8cu);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x4u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0010dc58; }
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    r0 = 0x4dad60u;
    r0 = __h18_call_002c2b90(r0, r1, r2, r3);
    r0 = 0x4dad6cu;
    r0 = __h18_call_002c2b90(r0, r1, r2, r3);
    r1 = 0x118838u;
    r0 = 0x1174e4u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    r3 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = r5;
    r0 = (0x10dc3cu) + (0x74u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r5 = 0x464ad8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r5, r0);
    if (!Z) { goto L_0010dc58; }
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
L_0010dc58:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00248130, 264)
extern "C" u32 __h18_lift_00248130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00248130");
extern "C" u32 __h18_lift_00248130(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x4u));
    lr = 0xffffu;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd16((r0 + 0xcu));
    r0 = _cfg_rd16((r0 + 0xeu));
    r5 = (r2) * (r0);
    r2 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00248224; }
L_00248158:;
    r0 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r0 = _cfg_rd16((r2 + 0x2u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { goto L_00248218; }
    r3 = _cfg_rd16((r2 + 0x4u));
    r0 = lr;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00248190; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_002481a8; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0024820c; }
    goto L_002481bc;
L_00248190:;
    r3 = _cfg_rd16(r2);
    r0 = _cfg_rd16((r2 + 0xcu));
    r1 = (r1) - (r3);
    r0 = (r0) + (r1);
    r0 = ((r0) & 0xFFFFu);
    goto L_0024820c;
L_002481a8:;
    r0 = _cfg_rd16(r2);
    r0 = (r1) - (r0);
    r0 = (r2) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0xcu));
    goto L_0024820c;
L_002481bc:;
    r12 = _cfg_rd16((r2 + 0xcu));
    r2 = (r2 + 0xcu);
    r3 = (r2) + (0x2u);
    r2 = (r2) + ((r12 << 2u));
    r12 = (r2) - (0x2u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (C && !Z) { goto L_0024820c; }
L_002481d4:;
    r2 = (r12) - (r3);
    r2 = _cfg_asr32(r2, 2u);
    r2 = (r2) + ((r2 >> 31u));
    r2 = _cfg_asr32(r2, 1u);
    r2 = (r3) + ((r2 << 2u));
    r6 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (C && !Z) { r12 = (r2) - (0x4u); }
    if (!C) { r3 = (r2) + (0x4u); }
    if (!Z) { goto L_00248204; }
    r0 = _cfg_rd16((r2 + 0x2u));
    goto L_0024820c;
L_00248204:;
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!C || Z) { goto L_002481d4; }
L_0024820c:;
    (void)_cfg_sub_f(r0, lr, N, Z, C, V);
    if (!Z) { goto L_00248228; }
    goto L_00248224;
L_00248218:;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00248158; }
L_00248224:;
    r0 = _cfg_rd16((r4 + 0x2u));
L_00248228:;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c6c10(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001034c8, 268)
extern "C" u32 __h18_lift_001034c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001034c8");
extern "C" u32 __h18_lift_001034c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x46501cu;
    r2 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001035b0; }
    r0 = 0x0u;
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r0;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r4 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (Z) { goto L_001035b0; }
    r0 = 0x10u;
    r0 = __h18_call_0010fa24(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r5);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0xc" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0xcu, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r6 = 0x465000u;
    r4 = 0x1u;
    r0 = (r6) + (0x24u);
    _cfg_wr8(r6, r4);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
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
    r0 = 0x46501cu;
    _cfg_wr8((r5 + 0x4u), r4);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = 0x46501cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001035a8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_001035a8:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
L_001035b0:;
    sp = (sp) + (0x10u);
    r0 = (0x1035bcu) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4000(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00106024, 268)
extern "C" u32 __h18_lift_00106024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00106024");
extern "C" u32 __h18_lift_00106024(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001060e0; }
    r0 = 0x0u;
    r0 = __h18_call_0010d40c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    r1 = 0x1u;
    if (!Z) { r0 = (0x10605cu) + (0x88u); }
    if (Z) { r0 = (0x106060u) + (0xb0u); }
    r0 = __h18_call_00109690(r0, r1, r2, r3);
    r0 = __h18_call_0010b974(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0010d370(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_0010d370(r0, r1, r2, r3);
    r1 = 0xd0000u;
    r0 = 0x0u;
    r0 = __h18_call_002c1df4(r0, r1, r2, r3);
    r1 = 0x220000u;
    r0 = 0x1u;
    r0 = __h18_call_002c1df4(r0, r1, r2, r3);
    r1 = 0x80000u;
    r0 = 0x2u;
    r0 = __h18_call_002c1df4(r0, r1, r2, r3);
    r1 = 0x280000u;
    r0 = 0x3u;
    r0 = __h18_call_002c1df4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0010c5d4(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00119cc8(r0, r1, r2, r3);
    r0 = 0x4c53c4u;
    r1 = 0x40u;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r3 = 0x44e098u;
    r0 = 0x4c53c4u;
    r1 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((r3 + 0x4u), r1);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x20u);
    _cfg_wr32(r0, r2);
L_001060e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e2144, 276)
extern "C" u32 __h18_lift_001e2144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEvent_func_001e2144");
extern "C" u32 __h18_lift_001e2144(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x50u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e21f8; }
    r2 = 0x1d3cd8u;
    r0 = _cfg_rd32(r4);
    r1 = 0x21ec00u;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1e2190u) + (0x78u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r0);
    r1 = 0x28du;
    r0 = (0x1e21a0u) + (0x7cu);
    r0 = r0;
    r6 = 0x1u;
    r1 = 0x100u;
    r3 = 0x30u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x435d48u;
    r7 = 0x0u;
    r5 = r0;
    _cfg_wr32(r1, r0);
    _cfg_wr32(r0, r7);
    r1 = 0x4009d4u;
    r0 = (r4) + (0x100u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e21f8; }
    r0 = (r4) + (0x100u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r5, r6); }
    if (!Z) { _cfg_wr8((r5 + 0x2cu), r7); }
L_001e21f8:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002228ec, 276)
extern "C" u32 __h18_lift_002228ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("NpcRoomDebug_func_002228ec");
extern "C" u32 __h18_lift_002228ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44d1b0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00222930; }
    r1 = 0x54u;
    r0 = (0x222910u) + (0x88u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0xcu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
L_00222930:;
    r5 = 0x0u;
    r4 = r0;
    r0 = 0x1ed5c0u;
    _cfg_wr32(r4, r5);
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r5;
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x222960u) + (0x74u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = 0x212320u;
    _cfg_wr32(r4, r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x73u;
    r0 = (0x222988u) + (0x64u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00266c58, 280)
extern "C" u32 __h18_lift_00266c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266c58");
extern "C" u32 __h18_lift_00266c58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x49fa1cu;
    r0 = 0x447060u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r1) - (0x100u);
    r2 = _cfg_rd8((r1 + 0x45u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00266c90; }
    r1 = _cfg_rd8((r1 + 0x1du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00266c90; }
    r1 = _cfg_rd8((r0 + 0x999u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00266ca4; }
L_00266c90:;
    /* nop */
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x11du), r0);
L_00266ca0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00266ca4:;
    r1 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r1, 0x66u, N, Z, C, V);
    if (Z) { r1 = 0x1000055u; }
    if (Z) { goto L_00266cd0; }
    (void)_cfg_sub_f(r1, 0x67u, N, Z, C, V);
    if (Z) { r1 = 0x1000056u; }
    if (Z) { goto L_00266cd0; }
    r1 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (Z) { r1 = 0x1000054u; }
    if (!Z) { r1 = 0x1000053u; }
L_00266cd0:;
    _cfg_wr32((r4 + 0x28u), r1);
    r0 = _cfg_rd32((r0 + 0x994u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_00266d10; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00266d10; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1000037u; }
    if (Z) { goto L_00266d0c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1000038u; }
    if (!Z) { goto L_00266d10; }
L_00266d0c:;
    _cfg_wr32((r4 + 0x28u), r0);
L_00266d10:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_002876d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00266d3c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_00266ca0; }
L_00266d30:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00287590(r0, r1, r2, r3);
L_00266d3c:;
    /* nop */
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00266d30;
    return r0;
}

// DECOMP_FUNC(0x002ebe10, 280)
extern "C" u32 __h18_lift_002ebe10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("BustupEffect_func_002ebe10");
extern "C" u32 __h18_lift_002ebe10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0xcu);
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002ebec0; }
    r1 = 0x89u;
    r0 = (0x2ebe44u) + (0x88u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x24u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    s[0] = 0x41200000u;
    r3 = 0x0u;
    _cfg_wr32(r0, r3);
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x10u), r3);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r3);
    r1 = 0x2d6544u;
    r2 = 0x1f3658u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    { u32 _a = (r0 + 0x1cu); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    _cfg_wr32((r0 + 0x4u), s[17]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x2ebec0u) + (0x58u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
L_002ebec0:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e0200, 296)
extern "C" u32 __h18_lift_002e0200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0200");
extern "C" u32 __h18_lift_002e0200(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r7 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r6 = 0x44cd88u;
    r4 = 0x0u;
    r1 = 0x18u;
    r5 = 0x1u;
    r0 = _cfg_rd32(r6);
    _cfg_wr16((r0 + 0x8u), r4);
    _cfg_wr16((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x6u), r5);
    _cfg_wr16((r0 + 0xau), r5);
    r1 = 0x1c0u;
    r0 = (0x2e0248u) + (0xc8u);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r1 = _cfg_rd16s((r2 + 0xau));
    r1 = (r2) + ((r1 << 3u));
    _cfg_wr32((r1 + 0x1cu), r0);
    r0 = 0x0u;
L_002e025c:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r1) + ((r0 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd8((r1 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e0284; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002e025c; }
    r0 = (~(0x0u));
L_002e0284:;
    s[0] = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16((r2 + 0xcu), r0);
    r3 = _cfg_rd32((r2 + 0x10u));
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r3 = (r3) + (0x1u);
    r1 = (r2) + ((r0 << 2u));
    _cfg_wr32((r2 + 0x10u), r3);
    _cfg_wr8((r1 + 0x58u), r5);
    r1 = (r1 + 0x58u);
    r3 = (r1) + (0xcu);
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0x4u), r5);
    _cfg_wr32((r1 + 0x18u), s[0]);
    r2 = (0x0u) - (r7);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    _cfg_wr32((r1 + 0x1cu), r4);
    _cfg_wr8((r1 + 0x20u), r5);
    _cfg_wr16((r1 + 0x22u), r4);
    r0 = _cfg_rd32(r6);
    r3 = _cfg_rd16((r0 + 0xau));
    _cfg_wr16((r1 + 0x24u), r3);
    _cfg_wr32((r1 + 0x28u), r2);
    _cfg_wr8((r1 + 0x2cu), r4);
    _cfg_wr32((r1 + 0x30u), r4);
    _cfg_wr8((r1 + 0x34u), r4);
    r2 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr32((r1 + 0x38u), r2);
    r0 = (r0) + ((r2 << 3u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x1cu));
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
    return __h18_call_002a06c8(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x001e2258, 300)
extern "C" u32 __h18_lift_001e2258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlStage_func_001e2258");
extern "C" u32 __h18_lift_001e2258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x1d3d0cu;
    r1 = 0x21ecacu;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1e2294u) + (0xa0u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r1 = 0x241u;
    r0 = (0x1e22a4u) + (0xa4u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0xc4u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x4398d0u;
    s[0] = 0x0u;
    r5 = r0;
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r0 + 0x98u), s[0]);
    _cfg_wr32((r0 + 0x94u), s[0]);
    _cfg_wr32((r0 + 0x90u), s[0]);
    r0 = (~(0x0u));
    _cfg_wr16((r5 + 0x8cu), r0);
    r0 = _cfg_rd32((r4 + 0x13cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x140u)); }
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N == V) { goto L_001e2318; }
    r2 = 0x0u;
    r1 = (r4) + (0xc8u);
    r0 = r4;
    r0 = __h18_call_0027de94(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0xe7u));
    r1 = _cfg_rd8s((r4 + 0xe8u));
    r2 = (r4) + (0x13cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_001e2318:;
    r4 = (r4) + (0x13cu);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    { u32 _a = (r5 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c7a54, 304)
extern "C" u32 __h18_lift_002c7a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonRing_func_002c7a54");
extern "C" u32 __h18_lift_002c7a54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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
    r6 = r0;
    r8 = r1;
    r0 = 0x472718u;
    r1 = (r6) + ((r6 << 1u));
    sp = (sp) - (0x8u);
    r5 = (r0) + ((r1 << 3u));
    r1 = 0x2d4u;
    r7 = _cfg_rd32((r5 + 0x14u));
    r0 = (0x2c7a80u) + (0xc0u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r7) + (0x50u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r3 = (r0) + (0x50u);
    r12 = (r0) + (0x34u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x40u), r3);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (~(0x0u));
    _cfg_wr32((r0 + 0x30u), r2);
    r2 = 0x472520u;
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) + (0x20u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = r7;
    _cfg_wr32((r0 + 0x2cu), s[3]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = r8;
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x3cu), r1);
    r1 = _cfg_rd32(r5);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x002c336c, 312)
extern "C" u32 __h18_lift_002c336c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxRenderSystem_func_002c336c");
extern "C" u32 __h18_lift_002c336c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    r1 = 0x4e39e0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = r0;
    if (!Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    r0 = 0x200u;
    if (Z) { goto L_002c33a4; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_002c33b4; }
    goto L_002c33c0;
L_002c33a4:;
    _cfg_wr32((r4 + 0x14u), r0);
    r5 = (r1) + (0x88u);
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_002c33c0;
L_002c33b4:;
    _cfg_wr32((r4 + 0x14u), r0);
    r5 = (r1) + (0x100u);
    _cfg_wr32((r4 + 0x18u), r0);
L_002c33c0:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32(r5);
    r1 = 0x1405u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r1) - (0x2u); }
    if (Z) { _cfg_wr32((r4 + 0x20u), r0); }
    if (Z) { goto L_002c33f0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x20u), r1); }
L_002c33f0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = (r4) + (0x14u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) * (r2);
    _cfg_wr32((r4 + 0x28u), r0);
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r0 = (r0 << 2u); }
    if (!Z) { r0 = (r0 << 1u); }
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = 0xb86u;
    r0 = (0x2c3428u) + (0x40u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r4 + 0x28u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    /* nop/hint */
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f80b0, 316)
extern "C" u32 __h18_lift_001f80b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEffect_func_001f80b0");
extern "C" u32 __h18_lift_001f80b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1e4990u;
    r1 = 0x2c9f7cu;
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
    r0 = (0x1f80ecu) + (0x9cu);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002217d8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3cu), r0);
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c4460(r0, r1, r2, r3);
    r2 = 0x20eca8u;
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = r1;
    r2 = r1;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = 0x71u;
    r0 = (0x1f813cu) + (0x60u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x40u), r0);
    r1 = 0x1302u;
    r0 = (0x1f814cu) + (0x64u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x32a4u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x435d00u;
    _cfg_wr32((r1 + 0x18u), r0);
    sp = (sp) + (0x10u);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_003d9948(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003d8b08, 316)
extern "C" u32 __h18_lift_003d8b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d8b08");
extern "C" u32 __h18_lift_003d8b08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    r5 = (r6) + (0x1c00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    r5 = (r5) + (0x29cu);
    if (Z) { goto L_003d8b50; }
    r0 = _cfg_rd8((r4 + 0x12u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    _cfg_wr8((r4 + 0x12u), r0);
    r1 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x12u), r7); }
    goto L_003d8ba8;
L_003d8b50:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d8b8c; }
    r0 = _cfg_rd8((r4 + 0x12u));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x12u), r0);
    if (N == V) { goto L_003d8ba8; }
    r0 = _cfg_rd8(r5);
    r0 = (r0) - (0x1u);
    _cfg_wr8((r4 + 0x12u), r0);
    goto L_003d8ba8;
L_003d8b8c:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x13u)); }
    if (!Z) { r0 = (r0) - (0x1u); }
    if (Z) { goto L_003d8c24; }
L_003d8ba4:;
    _cfg_wr8((r4 + 0x13u), r0);
L_003d8ba8:;
    r1 = _cfg_rd8s((r4 + 0x12u));
    r0 = r6;
    r0 = __h18_call_00337020(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x13u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0) - (0x1u); }
    if (N != V) { _cfg_wr8((r4 + 0x13u), r0); }
    if (N != V) { goto L_003d8bd4; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x13u), r7); }
L_003d8bd4:;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003d8c44(r0, r1, r2, r3);
L_003d8be0:;
    r3 = 0xffffu;
    r2 = (r6) + (0x1c00u);
    r0 = 0x0u;
    r2 = (r2) + (0x298u);
L_003d8bf0:;
    r12 = (r0) + ((r0 << 2u));
    r1 = _cfg_rd32(r2);
    r12 = (r12) + ((r0 << 6u));
    r0 = (r0) + (0x1u);
    r1 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r12) & (0x8u), N, Z);
    if (Z) { r12 = _cfg_rd32((r1 + 0x68u)); }
    if (!Z) { _cfg_wr32((r1 + 0x64u), r3); }
    if (Z) { _cfg_wr32((r1 + 0x64u), r12); }
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d8bf0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003d8c24:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x13u)); }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_003d8ba4; }
    goto L_003d8be0;
    return r0;
}

// DECOMP_FUNC(0x001fc2ec, 320)
extern "C" u32 __h18_lift_001fc2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mikadoMain_func_001fc2ec");
extern "C" u32 __h18_lift_001fc2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r1;
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r1 = 0x7bu;
    r0 = (0x1fc310u) + (0xb8u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0xcu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r7 = 0x44cfd0u;
    r8 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((r7 + 0x4u), r0);
    _cfg_wr8((r0 + 0x4u), r8);
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr8(r7, r8);
    _cfg_wr8((r0 + 0x5u), r8);
    if (Z) { goto L_001fc36c; }
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001fc36c; }
    r1 = _cfg_rd16s(r5);
    _cfg_wr32((r7 + 0x8u), r1);
    r1 = _cfg_rd16s((r5 + 0x2u));
    _cfg_wr32((r7 + 0xcu), r1);
L_001fc36c:;
    r2 = 0x1fdf4cu;
    r1 = 0x2d5430u;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1fc394u) + (0x74u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r2 = _cfg_rd32((r7 + 0x4u));
    r1 = 0x2d5488u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0xe7u;
    r0 = (0x1fc3c0u) + (0x5cu);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x002ee3d0, 324)
extern "C" u32 __h18_lift_002ee3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ee3d0");
extern "C" u32 __h18_lift_002ee3d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = 0x0u;
    r0 = 0x2215e8u;
    sp = (sp) - (0xcu);
    r3 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r4;
    r1 = 0x2u;
    r0 = (0x2ee3fcu) + (0xb4u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r5 = 0x43dea8u;
    r1 = 0x2fccb4u;
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32(r5, r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = 0x65u;
    r0 = (0x2ee424u) + (0xa4u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = 0x2fccd4u;
    _cfg_wr32((r5 + 0x4u), r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x75u;
    r0 = (0x2ee448u) + (0x94u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = 0x30a07cu;
    _cfg_wr32((r5 + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0xd3u;
    r0 = (0x2ee46cu) + (0x84u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = 0x2fcc94u;
    _cfg_wr32((r5 + 0x10u), r0);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0xe6u;
    r0 = (0x2ee490u) + (0x74u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r0);
    r0 = __h18_call_001dcd28(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r4);
    r0 = _cfg_rd32(r5);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030a28c, 328)
extern "C" u32 __h18_lift_0030a28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("decomp_func_0030a28c");
extern "C" u32 __h18_lift_0030a28c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r5 = r1;
    r8 = r0;
    sp = (sp) - (0x10u);
    r0 = 0x40362cu;
    r6 = r2;
    r7 = r3;
    r1 = 0x70u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x2cu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r9 = 0x0u;
    r4 = r0;
    r1 = 0x224730u;
    _cfg_wr32(r4, r9);
    _cfg_wr32((r4 + 0x4u), r9);
    _cfg_wr32((r4 + 0x8u), r9);
    _cfg_wr32((r4 + 0xcu), r9);
    _cfg_wr32((r4 + 0x10u), r9);
    _cfg_wr32((r4 + 0x14u), r9);
    _cfg_wr32((r4 + 0x18u), r9);
    _cfg_wr32((r4 + 0x1cu), r9);
    _cfg_wr32((r4 + 0x20u), r9);
    _cfg_wr32((r4 + 0x24u), r9);
    r0 = 0x2fecfcu;
    _cfg_wr32((r4 + 0x28u), r9);
    r10 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = r9;
    r0 = 0x40361cu;
    r2 = r9;
    r1 = 0x2u;
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r10 = 0x2247c8u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x403608u;
    r2 = r3;
    r1 = 0x75u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x403608u;
    r1 = 0xd3u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    s[2] = r7;
    s[0] = r5;
    s[1] = r6;
    r9 = (r4) + (0x1cu);
    r3 = 0x80u;
    r2 = 0x1u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = (r4) + (0x8u);
    r0 = r8;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002a14e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0038c0fc, 332)
extern "C" u32 __h18_lift_0038c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocIcon_func_0038c0fc");
extern "C" u32 __h18_lift_0038c0fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    sp = (sp) - (0xcu);
    r1 = 0x3fu;
    r0 = (0x38c118u) + (0xf0u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x80u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x2000u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002bf798(r0, r1, r2, r3);
    r1 = 0x2000u;
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r4 = 0x0u;
L_0038c148:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r4) + ((r4 << 1u));
    r2 = 0x300u;
    r0 = (r0) + ((r4 << 10u));
    r1 = (r6) + ((r1 << 8u));
    r0 = (r0) + (0x800u);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (!C) { goto L_0038c148; }
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r0);
    /* nop/hint */
    r0 = __h18_call_001db94c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0x8u));
    r1 = 0xde1u;
    r6 = 0x10000u;
    r4 = 0x1000000u;
    _cfg_wr32((r3 + 0x4u), r1);
    r7 = _cfg_rd32((r5 + 0x8u));
    r12 = 0x0u;
    r0 = 0x40u;
    r2 = 0x6754u;
    _cfg_wr32((r7 + 0x8u), r6);
    r6 = _cfg_rd32((r5 + 0x8u));
    r3 = 0x8363u;
    r1 = 0x2000u;
    _cfg_wr32((r6 + 0xcu), r4);
    r4 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x10u), r12);
    r12 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r12 + 0x14u), r0);
    r12 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r12 + 0x18u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x1cu), r2);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x20u), r3);
    r0 = (r5) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x24u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r5 + 0x8u));
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002bd730(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0038eca0, 336)
extern "C" u32 __h18_lift_0038eca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038eca0");
extern "C" u32 __h18_lift_0038eca0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1000u);
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0x8u));
    r5 = (r5) + (0x1b0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038ed18; }
    r0 = (r4) + (0x1000u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r6 = 0x0u;
    r0 = (r0) + (0x5f0u);
    if (Z) { goto L_0038ed48; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0038ed14; }
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038ed14; }
    r0 = r5;
    r0 = __h18_call_0027eda0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038ed14; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r6);
L_0038ed14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0038ed18:;
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x64u;
    r0 = r5;
    r0 = __h18_call_0027ec98(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    goto L_0038ed94;
L_0038ed48:;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0038ed14; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    r7 = 0x100016du;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038ed9c; }
    r0 = r7;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (~(0x0u));
    r0 = r4;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_0027ec30(r0, r1, r2, r3);
    r0 = 0x2u;
L_0038ed94:;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0038ed9c:;
    /* nop */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0038ed14; }
    r0 = r7;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0xfu;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038ede0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r6);
L_0038ede0:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0027ec30(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002946f4, 340)
extern "C" u32 __h18_lift_002946f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946f4");
extern "C" u32 __h18_lift_002946f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r7 = r0;
    r5 = r1;
    r6 = r2;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_0029472c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00294774; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002947d8; }
    goto L_0029479c;
L_0029472c:;
    r0 = _cfg_rd16((r0 + 0x6u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r4 = r0;
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_0023d04c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16((r4 + 0x72u));
    r2 = _cfg_rd16((r4 + 0x70u));
    r1 = (0x294764u) + (0x90u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002947d8;
L_00294774:;
    r0 = _cfg_rd16((r0 + 0x8u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r1 = (0x29478cu) + (0x84u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002947d8;
L_0029479c:;
    r0 = _cfg_rd16((r0 + 0xau));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r4 = r0;
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0023d04c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16((r4 + 0x72u));
    r2 = _cfg_rd16((r4 + 0x70u));
    r1 = (0x2947d4u) + (0x58u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_002947d8:;
    r3 = r6;
    r2 = (sp) + (0x8u);
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00203350, 348)
extern "C" u32 __h18_lift_00203350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("UIFade_func_00203350");
extern "C" u32 __h18_lift_00203350(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r7 = 0x1u;
    r5 = 0x43dd38u;
    r6 = 0x0u;
    r0 = _cfg_rd8s(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0020341c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002033a4; }
    r1 = 0x78u;
    r0 = (0x203388u) + (0xb8u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x14u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
L_002033a4:;
    r0 = 0x1907e8u;
    r4 = _cfg_rd32((r5 + 0x4u));
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x2033c4u) + (0xb4u);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r8 = 0x1a6c5cu;
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r3;
    r1 = 0x7cu;
    r0 = (0x2033e8u) + (0xa0u);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0xdau;
    r0 = (0x203410u) + (0x88u);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
L_0020341c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr8((r0 + 0x10u), r7);
    r0 = _cfg_rd8(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r5, r0);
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

// DECOMP_FUNC(0x00309878, 348)
extern "C" u32 __h18_lift_00309878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00309878");
extern "C" u32 __h18_lift_00309878(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00245bb8(r0, r1, r2, r3);
    r0 = __h18_call_002ae49c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00245bb8(r0, r1, r2, r3);
    r0 = __h18_call_002ae474(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x130cu;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x120u);
    r2 = _cfg_rd32((r2 + r0));
    r1 = (r1) + ((r2 << 2u));
    r1 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r1 + 0x1f4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003099a0; }
    r2 = (r6 >> 16u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    r3 = ((r6) & 0xFFFFu);
    if (!C || Z) { r1 = (r5) - (0x1u); }
    if (C && !Z) { r1 = r2; }
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (C) { r12 = (r4) - (0x1u); }
    if (!C) { r12 = r3; }
    r0 = (r0) + (0x160u);
    r1 = (r1) | ((r12 << 16u));
    r12 = 0x11ecu;
    r12 = _cfg_rd32((r12 + r0));
    r0 = (r0) + ((r12 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x1f4u));
    r12 = ((r0) & 0xFFFFu);
    r0 = (r2) + ((r0 >> 16u));
    r2 = (r0) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
    if (N != V) { goto L_00309920; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (C) { r2 = (r5) - (0x1u); }
L_00309920:;
    r0 = (r3) + (r12);
    r3 = (r0) - (0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00309944; }
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (C) { r0 = (r4) - (0x1u); }
    if (!C) { r0 = (r0) - (0x1u); }
    r0 = (r0 << 16u);
L_00309944:;
    r2 = (r2) | (r0);
L_00309948:;
    r3 = 0x4729e0u;
    r0 = 0x4729e4u;
    r12 = 0xf0066u;
    r3 = _cfg_rd32(r3);
    r4 = _cfg_rd32(r0);
    _cfg_wr32((r3 + (r4 << 2u)), r1);
    r1 = _cfg_rd32(r0);
    r1 = (r3) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x4u), r12);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r3 + (r1 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r1 = (r12) | (_cfg_asr32(r12, 17u));
    r2 = (r3) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x4u), r1);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b7354(r0, r1, r2, r3);
L_003099a0:;
    r0 = 0xffff0000u;
    r2 = (r5) - (0x1u);
    r1 = 0x0u;
    r0 = (r0) + ((r4 << 16u));
    r2 = (r2) | (r0);
    goto L_00309948;
    return r0;
}

// DECOMP_FUNC(0x00343f24, 352)
extern "C" u32 __h18_lift_00343f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00343f24");
extern "C" u32 __h18_lift_00343f24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r7 = r0;
    r0 = _cfg_rd16((r1 + 0x6u));
    r4 = r1;
    r6 = r2;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r5 = r0;
    r1 = r8;
    r0 = r7;
    r0 = __h18_call_0023d04c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16((r5 + 0x72u));
    r2 = _cfg_rd16((r5 + 0x70u));
    r1 = (0x343f74u) + (0xbcu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = r6;
    r2 = (sp) + (0x8u);
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x8u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r5 = r0;
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_0023d04c(r0, r1, r2, r3);
    r3 = _cfg_rd16((r5 + 0x72u));
    r2 = _cfg_rd16((r5 + 0x70u));
    r1 = (0x343fc0u) + (0x8cu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = r6;
    r2 = (sp) + (0x8u);
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xau));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    _cfg_wr32(sp, r8);
    r3 = _cfg_rd16((r0 + 0x72u));
    r2 = _cfg_rd16((r0 + 0x70u));
    r4 = r0;
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0023d04c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16((r4 + 0x72u));
    r2 = _cfg_rd16((r4 + 0x70u));
    r1 = (0x344010u) + (0x58u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = r6;
    r2 = (sp) + (0x8u);
    r1 = 0x2u;
    r0 = r7;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039d758, 352)
extern "C" u32 __h18_lift_0039d758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039d758");
extern "C" u32 __h18_lift_0039d758(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    sp = (sp) - (0x24u);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_0039d7e8; }
    r1 = (sp) + (0x14u);
    r0 = (sp) + (0x10u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0xfa4u;
    r3 = (sp) + (0xcu);
    r2 = (sp) + (0x8u);
    r0 = 0x1cu;
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r5 = (sp) + (0x8u);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_002315b4(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039d7b4; }
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039d7f4; }
L_0039d7b4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (Z) { goto L_0039d7e8; }
    r0 = __h18_call_00231b54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039d7dc; }
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039d87c; }
L_0039d7dc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x20000u);
L_0039d7e4:;
    _cfg_wr32((r4 + 0x10u), r0);
L_0039d7e8:;
    sp = (sp) + (0x24u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0039d7f4:;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_003c3034(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r4) + (0x4cu);
    r0 = (r0) | (0x10000u);
    _cfg_wr32((r4 + 0x10u), r0);
    s[0] = _cfg_rd32((sp + 0x18u));
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x44u), s[1]);
    s[1] = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r4 + 0x48u), s[2]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x18u));
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x2cu), s[1]);
    s[1] = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r4 + 0x30u), s[1]);
    { u32 _a = (r4 + 0x34u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x40u), s[0]);
    _cfg_wr8((r4 + 0x54u), r2);
    _cfg_wr8((r4 + 0x55u), r2);
    goto L_0039d7e8;
L_0039d87c:;
    r0 = _cfg_rd8s((r4 + 0x55u));
    r1 = 0xffffu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr8((r4 + 0x55u), r0); }
    r0 = _cfg_rd8s((r4 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z && (N == V)) { r0 = (r0) | (0x20000u); }
    if (Z || (N != V)) { goto L_0039d7e8; }
    goto L_0039d7e4;
    return r0;
}

// DECOMP_FUNC(0x002bf148, 360)
extern "C" u32 __h18_lift_002bf148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf148");
extern "C" u32 __h18_lift_002bf148(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) & (0x1fu);
    r6 = 0x4c6290u;
    r7 = (r6) + ((r0 << 2u));
    r4 = _cfg_rd32((r7 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bf18c; }
L_002bf168:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_002bf184; }
    r4 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bf168; }
    goto L_002bf18c;
L_002bf184:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bf23c; }
L_002bf18c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bf23c; }
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002bf1c0; }
    r3 = 0x44u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r4 = r0;
L_002bf1c0:;
    r1 = 0x44u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x300u;
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32(r4, r5);
    r0 = _cfg_rd32((r7 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r7 + 0x1cu), r4); }
    if (Z) { goto L_002bf23c; }
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (C && !Z) { _cfg_wr32((r4 + 0x40u), r0); }
    if (C && !Z) { _cfg_wr32((r7 + 0x1cu), r4); }
    if (C && !Z) { goto L_002bf23c; }
    r1 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bf238; }
L_002bf208:;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!C || Z) { goto L_002bf228; }
    _cfg_wr32((r0 + 0x40u), r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x40u), r1);
    if (!Z) { goto L_002bf23c; }
    goto L_002bf238;
L_002bf228:;
    r0 = r1;
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bf208; }
L_002bf238:;
    _cfg_wr32((r0 + 0x40u), r4);
L_002bf23c:;
    r1 = _cfg_rd32((r6 + 0x9cu));
    r0 = 0x4652a0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bf25c; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32(r0);
    r2 = (r3) - (r2);
    _cfg_wr32((r1 + 0xcu), r2);
L_002bf25c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x9cu), r4);
    if (!Z) { r2 = _cfg_rd32((r4 + 0x4u)); }
    r1 = 0x4652a4u;
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002bf290; }
    r3 = _cfg_rd32((r4 + 0xcu));
    r3 = (r3) + (r2);
    _cfg_wr32(r0, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r2);
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002bf290:;
    r2 = 0x0u;
    _cfg_wr32(r1, r2);
    _cfg_wr32(r0, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1824, 360)
extern "C" u32 __h18_lift_002e1824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1824");
extern "C" u32 __h18_lift_002e1824(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r5) + (0xd00u);
    r0 = _cfg_rd32((r0 + 0xd34u));
    r8 = 0x0u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002e18a8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002e186c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0x0u; }
    if (Z) { r4 = r6; }
    if (Z) { goto L_002e1924; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { _cfg_wr32((r5 + 0xd2cu), r0); }
    if (Z) { goto L_002e18a8; }
    goto L_002e189c;
L_002e186c:;
    r0 = _cfg_rd8((r7 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e188c; }
    r0 = 0x20u;
    r0 = __h18_call_002597cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x7u; }
    if (!Z) { goto L_002e1898; }
L_002e188c:;
    r0 = 0x3cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0xbu;
L_002e1898:;
    _cfg_wr32((r5 + 0xd2cu), r0);
L_002e189c:;
    r0 = _cfg_rd32((r5 + 0xd34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e18ac; }
L_002e18a8:;
    r8 = 0x2u;
L_002e18ac:;
    r0 = _cfg_rd8((r7 + 0x61u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1964; }
L_002e18b8:;
    r0 = _cfg_rd8((r7 + 0x63u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e18e4; }
    r0 = 0x0u;
    r1 = r0;
    _cfg_wr8((r5 + 0xd63u), r0);
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_002e18e4:;
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x144u);
    r0 = __h18_call_0031e500(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    /* nop */
    if (Z) { goto L_002e191c; }
    r0 = __h18_call_002227dc(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = 0x43daa8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0x68u));
    if (!Z) { r1 = (r1) | (0x2u); }
    if (Z) { r1 = (r1) & ~(0x2u); }
    _cfg_wr8((r0 + 0x68u), r1);
L_002e191c:;
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002e1924:;
    r0 = r4;
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x48u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002e1924; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x8u; }
    if (!Z) { goto L_002e1898; }
    r0 = 0x3cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop */
    goto L_002e1898;
L_002e1964:;
    /* nop */
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { r0 = 0x3u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xd61u), r0);
    goto L_002e18b8;
    return r0;
}

// DECOMP_FUNC(0x002d1c34, 364)
extern "C" u32 __h18_lift_002d1c34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d1c34");
extern "C" u32 __h18_lift_002d1c34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4474d8u;
    sp = (sp) - (0x88u);
    r3 = 0xau;
    r2 = 0x4u;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd16s((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_002d1cdc; }
    if (N == V) { goto L_002d1c78; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d1d5c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d1d50; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002d1c94; }
    goto L_002d1d50;
L_002d1c78:;
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_002d1cf0; }
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (Z) { goto L_002d1d38; }
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (!Z) { goto L_002d1d50; }
    goto L_002d1d5c;
L_002d1c94:;
    r2 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr16((r0 + 0x14u), r3); }
    if (Z || (N != V)) { goto L_002d1d50; }
    r1 = (0x2d1cacu) + (0xc0u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x80u;
    r2 = 0x3u;
    r1 = (r0) + (0x28u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a14e8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd16((r1 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r1 + 0x14u), r0);
    goto L_002d1d50;
L_002d1cdc:;
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x24u), r2); }
    if (!Z) { _cfg_wr16((r0 + 0x14u), r3); }
    goto L_002d1d50;
L_002d1cf0:;
    r1 = _cfg_rd16s((r0 + 0x1eu));
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd16s((r0 + 0x1cu));
    r1 = (0x2d1d04u) + (0x80u);
    r0 = (sp) + (0x8u);
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x80u;
    r2 = 0x3u;
    r1 = (r0) + (0x20u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a14e8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd16((r1 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r1 + 0x14u), r0);
    goto L_002d1d50;
L_002d1d38:;
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d1d50; }
    r1 = 0x63u;
    _cfg_wr32((r0 + 0x24u), r2);
    _cfg_wr16((r0 + 0x14u), r1);
L_002d1d50:;
    sp = (sp) + (0x88u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002d1d5c:;
    sp = (sp) + (0x88u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00129138, 368)
extern "C" u32 __h18_lift_00129138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00129138");
extern "C" u32 __h18_lift_00129138(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r0;
    r6 = r1;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0a801u; }
    if (Z) { goto L_001291cc; }
    r0 = 0x1318u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00129288; }
    r5 = 0x0u;
    r1 = 0x1u;
    r0 = sp;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00129190; }
    r2 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r4, r2);
L_00129190:;
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r2 = 0x2u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_00139c04(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_001291d4; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001291c8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_001291c8:;
    r0 = r7;
L_001291cc:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_001291d4:;
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r5);
    r0 = __h18_call_00139bd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0012926c; }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x4u), r0); }
    if (Z) { goto L_0012926c; }
    r0 = 0x2000u;
    r0 = __h18_call_00139bac(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0013a62c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00129278; }
    r0 = 0x4e8568u;
    r0 = __h18_call_00139fd8(r0, r1, r2, r3);
    r0 = 0x4ead10u;
    /* nop/hint */
    r0 = __h18_call_0013a480(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb7b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b5b38(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0013a1d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00129288;
L_0012926c:;
    sp = (sp) + (0x14u);
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00129278:;
    r0 = 0x15acu;
    r1 = 0x1u;
    _cfg_wr8((r0 + r4), r1);
    _cfg_wr32((r4 + 0x14u), r5);
L_00129288:;
    sp = (sp) + (0x14u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eb7b4, 368)
extern "C" u32 __h18_lift_002eb7b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdCec_func_002eb7b4");
extern "C" u32 __h18_lift_002eb7b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[504];
    _cfg_zero_sp(sp_buf, 504u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 504));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x178u);
    r5 = r0;
    r6 = r1;
    r4 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0035a154(r0, r1, r2, r3);
    r0 = (sp) + (0x170u);
    r0 = __h18_call_00263720(r0, r1, r2, r3);
    r8 = 0x464fa8u;
    r0 = _cfg_rd32((r8 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x1u;
    if (N != V) { r1 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eb8d8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eb8cc; }
    r3 = r5;
    r2 = 0x0u;
    r1 = (sp) + (0x170u);
    r0 = __h18_call_003e0738(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = r5;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_003e0790(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x48eu;
    r0 = (0x2eb84cu) + (0xa8u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = r7;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r2 = (sp) + (0x170u);
    r1 = 0x0u;
    r5 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r8 + 0x4u));
    r3 = r7;
    r2 = r5;
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00357be4(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_002eb8b8; }
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0035a080(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r4 = 0x1u;
L_002eb8b8:;
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
L_002eb8cc:;
    sp = (sp) + (0x178u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002eb8d8:;
    /* nop/hint */
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002eb8cc;
    return r0;
}

// DECOMP_FUNC(0x002eb924, 368)
extern "C" u32 __h18_lift_002eb924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdCec_func_002eb924");
extern "C" u32 __h18_lift_002eb924(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[512];
    _cfg_zero_sp(sp_buf, 512u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 512));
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
    sp = (sp) - (0x17cu);
    r5 = r0;
    r6 = r1;
    r4 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0035a154(r0, r1, r2, r3);
    r0 = (sp) + (0x170u);
    r0 = __h18_call_00263720(r0, r1, r2, r3);
    r8 = 0x464fa8u;
    r0 = _cfg_rd32((r8 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x1u;
    if (N != V) { r1 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32((r0 + 0x3c0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eba48; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002eba3c; }
    r3 = r5;
    r2 = 0x1u;
    r1 = (sp) + (0x170u);
    r0 = __h18_call_003e0738(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = r5;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_003e0790(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x5f6u;
    r0 = (0x2eb9bcu) + (0xa8u);
    r0 = r0;
    r9 = 0x1u;
    r1 = 0x100u;
    r3 = r7;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r1 = (sp) + (0x170u);
    r5 = r0;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32((r8 + 0x4u));
    r3 = r7;
    r2 = r5;
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00357be4(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_002eba28; }
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0035a080(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r4 = 0x1u;
L_002eba28:;
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
L_002eba3c:;
    sp = (sp) + (0x17cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002eba48:;
    /* nop/hint */
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002eba3c;
    return r0;
}

// DECOMP_FUNC(0x0038f67c, 368)
extern "C" u32 __h18_lift_0038f67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038f67c");
extern "C" u32 __h18_lift_0038f67c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r6 = 0x432fc8u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r5 = 0x0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f71c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038f714; }
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (!Z) { goto L_0038f714; }
    r0 = _cfg_rd32((r4 + 0x358u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = (r4) + (0x350u);
    _cfg_wr32((r4 + 0x358u), r5);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x358u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    r0 = __h18_call_0023554c(r0, r1, r2, r3);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038f714; }
L_0038f704:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_0038f714:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f71c:;
    r2 = _cfg_rd32((r0 + 0x754u));
    r1 = (r2) & (0x10u);
    r2 = (r2) & ~(0x70u);
    r1 = (((r1 >> 4u)) >= 32u ? 0u : ((r1) >> (((r1 >> 4u)) & 31u))); _cfg_logic_f(r1, N, Z);
    _cfg_wr32((r0 + 0x754u), r2);
    if (Z) { goto L_0038f754; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0038f704; }
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038f754:;
    r0 = sp;
    r0 = __h18_call_00234278(r0, r1, r2, r3);
    r7 = 0x1u;
    r1 = r5;
    r0 = (sp) + (0x28u);
    _cfg_wr8(sp, r7);
    _cfg_wr32((sp + 0xcu), r5);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0xc8u;
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd8((r4 + 0x210u));
    (void)_cfg_sub_f(r0, 0x6au, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r4 + 0x220u)); }
    if (Z) { goto L_0038f7b0; }
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r2 = 0x2u; }
    if (Z) { r2 = 0x1u; }
L_0038f7b0:;
    lr = (sp) + (0x8u);
    r5 = _cfg_rd32((sp + 0x10u));
    { u32 _b = lr;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x14u);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x24u), r5);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0x0u;
    r1 = (sp) + (0x14u);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002baca8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r7);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8280, 368)
extern "C" u32 __h18_lift_003c8280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlStage_func_003c8280");
extern "C" u32 __h18_lift_003c8280(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r0 = (r0) + (0xb8u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c82d0; }
    r0 = 0x4017bcu;
    r1 = 0xa5u;
    r0 = r0;
    r0 = 0x1000u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xacu), r0);
L_003c82d0:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c8318; }
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c8308; }
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    _cfg_wr8((r0 + 0x10u), r6);
L_003c8308:;
    _cfg_wr32((r4 + 0xb0u), r0);
    r1 = _cfg_rd32((r4 + 0xacu));
    r2 = 0x1000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
L_003c8318:;
    r2 = _cfg_rd32((r4 + 0xa4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8370; }
    r1 = 0x0u;
    r0 = r1;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r1;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r5 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { goto L_003c83d0; }
L_003c8370:;
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r4 + 0xb0u));
    r12 = 0x4u;
    _cfg_wr32((sp + 0x10u), r12);
    r12 = 0x3f70f0u;
    r3 = 0x11u;
    r2 = 0x3c8224u;
    _cfg_wr32((sp + 0x14u), r12);
    r12 = 0x3f7220u;
    r0 = (r4) + (0xa4u);
    _cfg_wr32((sp + 0x18u), r12);
    r12 = 0x3f71acu;
    _cfg_wr32((sp + 0x1cu), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (r12);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r6);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_003c83d0:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00384180, 372)
extern "C" u32 __h18_lift_00384180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00384180");
extern "C" u32 __h18_lift_00384180(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003842c8; }
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[17] = 0x0u;
    r3 = 0x80u;
    r2 = r3;
    s[0] = s[17];
    r1 = r3;
    r0 = r3;
    s[3] = 0x43700000u;
    s[2] = 0x43a00000u;
    s[4] = s[0];
    s[1] = s[0];
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x660u));
    r6 = _cfg_rd32((r5 + 0x65cu));
    s[18] = 0x41000000u;
    s[16] = 0x3f800000u;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z && (N == V)) { r6 = r0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x41c00000u; }
    r7 = (~(0x0u));
    r8 = 0x8u;
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0038429c; }
    if (Z || (N != V)) { goto L_00384258; }
L_00384208:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x600u);
    r1 = 0x0u;
    r0 = _cfg_rd16((r0 + 0xccu));
    r0 = __h18_call_002bcfcc(r0, r1, r2, r3);
    r1 = ((r4 << 3u)) - (r4);
    s[3] = s[16];
    r1 = (r8) + ((r1 << 1u));
    s[0] = r1;
    s[2] = s[17];
    r2 = r0;
    r1 = r7;
    s[4] = s[3];
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[19];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00384208; }
L_00384258:;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x258u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r0 = ((r0 << 3u)) - (r0);
    s[3] = s[16];
    r0 = (r8) + ((r0 << 1u));
    s[0] = r0;
    s[2] = s[17];
    r1 = r7;
    r2 = 0x4059b8u;
    s[4] = s[3];
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[18];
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
    return __h18_call_002be77c(r0, r1, r2, r3);
L_0038429c:;
    s[3] = s[16];
    s[0] = s[18];
    s[2] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r7;
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    s[4] = s[3];
    s[1] = s[0];
    r2 = 0x405980u;
    return __h18_call_002be77c(r0, r1, r2, r3);
L_003842c8:;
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
    return r0;
}

// DECOMP_FUNC(0x00139268, 376)
extern "C" u32 __h18_lift_00139268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00139268");
extern "C" u32 __h18_lift_00139268(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r6;
    r9 = 0x185u;
    r5 = 0x471b5cu;
    r8 = (r9) + (0x1u);
L_00139284:;
    r0 = (r7) + (0x8u);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r7 + 0x14u), r4);
    _cfg_wr32((r7 + 0x18u), r4);
    _cfg_wr32((r7 + 0xcu), r4);
    r2 = 0x3u;
    _cfg_wr32((r7 + 0x10u), r4);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop */
    if (N) { goto L_001392b8; }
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
L_001392b8:;
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001392f8; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0xe6u, N, Z, C, V);
    if (N != V) { goto L_001392f8; }
    (void)_cfg_sub_f(r2, 0x154u, N, Z, C, V);
    if (N == V) { goto L_001392f8; }
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00139284;
L_001392f8:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0013932c; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0x64u, N, Z, C, V);
    if (N != V) { goto L_0013932c; }
    (void)_cfg_sub_f(r2, 0xb3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013932c; }
L_00139318:;
    /* nop */
    r0 = __h18_call_00128098(r0, r1, r2, r3);
    r6 = 0x1u;
    /* nop */
    goto L_00139284;
L_0013932c:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0013934c; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0x168u, N, Z, C, V);
    if (N != V) { goto L_0013934c; }
    (void)_cfg_sub_f(r2, r9, N, Z, C, V);
    if (Z || (N != V)) { goto L_00139368; }
L_0013934c:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001393bc; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x190u, N, Z, C, V); }
    if (N == V) { goto L_001393bc; }
L_00139368:;
    r6 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_002a882c(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001393a4; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_001393a4; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00139318; }
L_001393a4:;
    r1 = 0x1393acu;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_00139318;
L_001393bc:;
    r1 = 0x1393c4u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_00139284;
    return r0;
}

// DECOMP_FUNC(0x0015dd70, 376)
extern "C" u32 __h18_lift_0015dd70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015dd70");
extern "C" u32 __h18_lift_0015dd70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = r1;
    r0 = _cfg_rd8((r0 + 0xeu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0015dd98; }
    r0 = 0xfff6003cu;
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = (r1) - (r0); }
L_0015dd98:;
    r6 = (r5) + (0x10u);
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015ded4; }
    r10 = 0x7fffu;
    r9 = 0x0u;
    r8 = 0x1u;
L_0015ddbc:;
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015dec8; }
    r1 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015dec8; }
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r11 = r0;
    if (Z || (N != V)) { goto L_0015ddf4; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z) { goto L_0015de18; }
L_0015ddf4:;
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = __h18_call_0015ed54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0015ef0c(r0, r1, r2, r3); }
    r7 = (r7) - (r11);
    /* nop/hint */
    goto L_0015dec8;
L_0015de18:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r8 << (r0 & 31u)))), N, Z);
    if (Z) { goto L_0015deb0; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0015de40; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
L_0015de40:;
    r0 = (r5) + (0x10u);
    r11 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) | (r1); _cfg_logic_f(r2, N, Z);
    if (Z) { _cfg_wr32((r5 + 0x4u), r9); }
    if (Z) { _cfg_wr32((r5 + 0x8u), r9); }
    if (Z) { goto L_0015de8c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015de74; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + 0x24u), r0);
    if (Z) { _cfg_wr32((r5 + 0x4u), r1); }
L_0015de74:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015de8c; }
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x28u), r1);
    if (Z) { _cfg_wr32((r5 + 0x8u), r0); }
L_0015de8c:;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r5);
    r1 = (r0) & ~((((r1 & 0xFFu) >= 32u) ? 0u : (r8 << (r1 & 31u))));
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd16((r5 + 0xcu));
    r0 = (r0) - (0x1u);
    _cfg_wr16((r5 + 0xcu), r0);
    r0 = r11;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
L_0015deb0:;
    r2 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015dec8; }
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0015dec8:;
    r4 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015ddbc; }
L_0015ded4:;
    r0 = r6;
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

// DECOMP_FUNC(0x00249da4, 376)
extern "C" u32 __h18_lift_00249da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249da4");
extern "C" u32 __h18_lift_00249da4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r0 = 0x522u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249dcc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249ebc; }
L_00249dcc:;
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x84u));
    r4 = r0;
    r8 = 0x0u;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x80u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00249e18; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r4 + 0x84u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x80u), r8);
L_00249e18:;
    r9 = 0x1u;
    r0 = r4;
    _cfg_wr8((r4 + 0x30u), r9);
    r0 = __h18_call_002a8978(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = __h18_call_0024eed4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00249ea0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = 0x2u;
    if (Z) { goto L_00249ec0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00249ed8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00249ebc; }
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = (r0) + (0x34u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r0 + 0x78u), r9);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x40u);
    r1 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002a515c(r0, r1, r2, r3);
L_00249ea0:;
    r0 = _cfg_rd32((r4 + 0x78u));
    _cfg_wr32((r4 + 0x24u), r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x78u), r9); }
    if (Z) { _cfg_wr8((r4 + 0x30u), r8); }
    if (Z) { _cfg_wr32((r4 + 0x28u), s[0]); }
L_00249ebc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00249ec0:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x78u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00249ed8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_00249ef8; }
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
L_00249ef0:;
    _cfg_wr32((r4 + 0x78u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00249ef8:;
    r1 = 0x7u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00249ef0;
    return r0;
}

extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
// DECOMP_FUNC(0x0010befc, 380)
extern "C" u32 __h18_lift_0010befc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010befc");
extern "C" u32 __h18_lift_0010befc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4e3154u;
    r7 = r5;
    r0 = _cfg_rd8((r5 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c038; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r9 = 0x0u;
    _cfg_wr32((r0 + 0x1e8u), r9);
    __sync_synchronize();
    _cfg_wr32((r0 + 0x1ecu), r9);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0010c02c; }
L_0010bf38:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = r5;
    if (N != V) { goto L_0010c01c; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = r4;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0010c01c; }
    r6 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r2;
    if (Z || (N != V)) { goto L_0010bf84; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r6 = _cfg_rd32((r6 + 0x70u)); }
    r0 = _cfg_asr32(r4, 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0010bf84; }
L_0010bf74:;
    r1 = _cfg_rd32((r6 + 0x70u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = _cfg_rd32((r1 + 0x70u));
    if (!Z) { goto L_0010bf74; }
L_0010bf84:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c01c; }
    r8 = (r5) + (0x8u);
    r0 = r8;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0010bfec; }
L_0010bfa4:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0010c03c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = r5;
    if (Z) { goto L_0010bfec; }
L_0010bfb8:;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0010c064; }
    r0 = _cfg_rd32((r6 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c04c; }
    r1 = _cfg_rd32((r6 + 0x70u));
    _cfg_wr32((r0 + 0x70u), r1);
    r3 = _cfg_rd32((r6 + 0x70u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x74u), r0); }
L_0010bfe0:;
    r0 = _cfg_rd32((r2 + 0x4u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x4u), r0);
L_0010bfec:;
    r0 = _cfg_rd32((r6 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bd620(r0, r1, r2, r3); }
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
L_0010c01c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010bf38; }
L_0010c02c:;
    r0 = (~(0x0u));
    _cfg_wr8((r7 + 0x15u), r9);
    _cfg_wr32((r7 + 0x10u), r0);
L_0010c038:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0010c03c:;
    r0 = _cfg_rd32((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010bfa4; }
    goto L_0010bfec;
L_0010c04c:;
    r0 = _cfg_rd32((r6 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x74u), r9); }
    if (!Z) { _cfg_wr32(r2, r0); }
    if (Z) { _cfg_wr32(r2, r9); }
    goto L_0010bfe0;
L_0010c064:;
    r1 = _cfg_rd32((r1 + 0x70u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010bfb8; }
    goto L_0010bfe0;
    return r0;
}


// DECOMP_FUNC(0x001dffbc, 380)
extern "C" u32 __h18_lift_001dffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dffbc");
extern "C" u32 __h18_lift_001dffbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dfff4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e00ac; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001e00e4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001e010c; }
    goto L_001e0114;
L_001dfff4:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e0038; }
    r1 = _cfg_rd8((r4 + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e0038; }
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[1] = 0x40000000u;
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x40u), s[0]);
    r0 = __h18_call_00293ca8(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x40u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0])); }
    if (!C || Z) { _cfg_wr32((r4 + 0x40u), s[0]); }
L_001e0038:;
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001e010c; }
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e0090; }
    r0 = _cfg_rd8((r4 + 0x14u));
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e010c; }
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001e010c;
L_001e0090:;
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e010c; }
    s[1] = 0x3f800000u;
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    goto L_001e010c;
L_001e00ac:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001e010c; }
    r0 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e010c; }
    r1 = 0x1u;
    r0 = __h18_call_00294334(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x4u), r1);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x30u), r0);
    goto L_001e010c;
L_001e00e4:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001e010c; }
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = 0x7u;
    r0 = __h18_call_0029423c(r0, r1, r2, r3);
    r0 = 0x3u;
L_001e0108:;
    _cfg_wr32((r4 + 0x4u), r0);
L_001e010c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e0114:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_001e0108; }
    goto L_001e010c;
    return r0;
}

// DECOMP_FUNC(0x001f7ca0, 380)
extern "C" u32 __h18_lift_001f7ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f7ca0");
extern "C" u32 __h18_lift_001f7ca0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r0 + 0x84u));
    r5 = _cfg_rd32((sp + 0x30u));
    r6 = r2;
    r0 = (r0) + (0x1u);
    r8 = r3;
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 30u));
    r1 = (r1) & ~(0x3u);
    r0 = (r0) - (r1);
    _cfg_wr32((r4 + 0x84u), r0);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    r0 = 0x434278u;
    r3 = 0x3c7u;
    r1 = 0x0u;
    r12 = (r6) + ((r6 << 4u));
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + ((r6 << 6u));
    _cfg_wr32(r2, r4);
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r0) * (r3);
    r3 = 0x1fc0u;
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x4u);
    _cfg_wr8((r0 + 0x4u), r1);
    r3 = _cfg_rd32((r3 + r4));
    _cfg_wr32((r0 + 0x24u), r1);
    r3 = (r3) + ((r12 << 3u));
    _cfg_wr32((r0 + 0x20u), r3);
    r12 = _cfg_rd32(r3);
    _cfg_logic_f((r12) & (0x80u), N, Z);
    if (!Z) { goto L_001f7d50; }
    r9 = _cfg_rd16s((r3 + 0x8u));
    r12 = 0x1e98u;
    r10 = (r9) + ((r9 << 2u));
    r12 = _cfg_rd32((r12 + r4));
    r9 = (r10) + ((r9 << 6u));
    r12 = (r12) + ((r9 << 2u));
    _cfg_wr32((r0 + 0x24u), r12);
L_001f7d50:;
    r3 = (r3) + (0xccu);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr16((r0 + 0x2cu), r6);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x580u), r5);
    r9 = (r0) + (0x30u);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32(r0, r1);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = _cfg_rd32(r2);
    r1 = (r1) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r1 = 0x80u; }
    if (Z) { goto L_001f7de8; }
L_001f7d90:;
    _cfg_wr32(r0, r1);
L_001f7d94:;
    r0 = _cfg_rd32(r2);
    r1 = _cfg_rd32((r0 + 0x84u));
    r0 = r2;
    r0 = __h18_call_00256bec(r0, r1, r2, r3);
    r2 = 0x1e47dcu;
    r0 = _cfg_rd32(r4);
    r1 = 0x2c9dacu;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x1u;
    r0 = (0x1f7dd4u) + (0x38u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x84u));
    r1 = (r4) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xcu), r0);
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
L_001f7de8:;
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { r1 = 0x1000u; }
    if (!Z) { goto L_001f7d90; }
    goto L_001f7d94;
    return r0;
}

// DECOMP_FUNC(0x0026ee9c, 380)
extern "C" u32 __h18_lift_0026ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ee9c");
extern "C" u32 __h18_lift_0026ee9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[5] = s[3];
    s[7] = 0x42f00000u;
    s[10] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r12 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (Z) { goto L_0026ef40; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[4] = s[0];
    s[6] = s[0];
    if (!Z) { s[0] = s[1]; }
    if (Z) { s[1] = s[2]; }
    if (Z) { s[0] = s[10]; }
    if (!Z) { s[1] = s[10]; }
    if (Z) { s[7] = 0x42480000u; }
    if (!Z) { s[2] = s[0]; }
L_0026eedc:;
    s[12] = 0xbf800000u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0026efe0; }
    s[8] = s[6];
    s[9] = s[2];
    s[13] = 0x3f000000u;
L_0026eef8:;
    r5 = (r4) + ((r4 << 1u));
    r5 = (r3) + ((r5 << 2u));
    s[2] = _cfg_rd32((r5 + 0x1cu));
    s[11] = _cfg_rd32((r5 + 0x20u));
    s[6] = _cfg_rd32((r5 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    r5 = (r3) + ((r4 << 2u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[11])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[6] = _cfg_rd32((r5 + 0x4cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[10], s[6], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0026efa4; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0026efb4; }
    goto L_0026ef54;
L_0026ef40:;
    s[0] = s[1];
    s[1] = s[2];
    s[4] = s[10];
    s[6] = s[0];
    goto L_0026eedc;
L_0026ef54:;
    s[6] = _cfg_rd32((r3 + 0x98u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[6], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0026efa4; }
    s[6] = _cfg_rd32((r3 + 0x9cu));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[3]));
    _cfg_vcmp_f(s[6], s[9], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0026efa4; }
    s[6] = _cfg_rd32((r3 + 0xa0u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[6], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0026efa4; }
    s[6] = _cfg_rd32((r3 + 0xa4u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[6], s[9], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0026efb4; }
L_0026efa4:;
    _cfg_wr32(r0, s[12]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (~(0x0u));
    return r0;
L_0026efb4:;
    _cfg_vcmp_f(s[2], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0026efd4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[13]))); }
    r12 = 0x1u;
    if (!Z) { s[5] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2])); }
    if (Z) { s[5] = s[2]; }
L_0026efd4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (N != V) { goto L_0026eef8; }
L_0026efe0:;
    r2 = 0x3a83126fu;
    r1 = s[5];
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { s[5] = s[12]; }
    _cfg_wr32(r0, s[5]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r12;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282600, 380)
extern "C" u32 __h18_lift_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600");
extern "C" u32 __h18_lift_00282600(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x7e921fb6u;
    r1 = s[0];
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r2, (r1 << 1u), N, Z, C, V);
    r0 = sp;
    if (!C || Z) { goto L_00282630; }
    r0 = 0x73000000u;
    (void)_cfg_sub_f(r0, (r1 << 1u), N, Z, C, V);
    if (C && !Z) { r0 = (~(0x0u)); }
    if (!C || Z) { r0 = 0x0u; }
    _cfg_wr32(sp, r0);
    goto L_00282698;
L_00282630:;
    r3 = 0x46490e49u;
    r2 = (r1) & ~(0x80000000u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C || Z) { goto L_00282694; }
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    s[1] = 0x3f22f983u;
    s[4] = 0x39fda000u;
    s[3] = 0x2c34611au;
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x4b000000u;
    if (!Z) { s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1])); }
    if (!Z) { s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1])); }
    if (Z) { s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1])); }
    if (Z) { s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1])); }
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[2];
    s[2] = 0x3fc90000u;
    r0 = (r0) & (0x3u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = 0x33a22000u;
    _cfg_wr32(sp, r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    goto L_00282698;
L_00282694:;
    r0 = __h18_call_003eb4f4(r0, r1, r2, r3);
L_00282698:;
    r0 = _cfg_rd32(sp);
    s[1] = s[0];
    s[0] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002826d8; }
    r0 = s[1];
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    (void)_cfg_sub_f(r0, 0xff000000u, N, Z, C, V);
    if (C && !Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[1])); }
    if (!C) { r3 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    if (!Z) { r3 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = 0x1u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[1] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[1]));
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002826d8:;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00282710; }
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    s[3] = 0x394c6d33u;
    s[0] = 0x3c0882dau;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[3] = 0xbe2aaaa0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = s[1];
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    if (!Z) { r3 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    goto L_00282734;
L_00282710:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[3] = 0xbab23ab9u;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    s[2] = 0x3d2a9fcau;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[3] = 0xbeffffddu;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    if (Z) { r3 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
L_00282734:;
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r3 = _cfg_rd32(sp + 0u);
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

// DECOMP_FUNC(0x0036fc1c, 380)
extern "C" u32 __h18_lift_0036fc1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fc1c");
extern "C" u32 __h18_lift_0036fc1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
L_0036fc1c:;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + (0x1cu);
    r3 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r1); }
    if (Z) { r2 = r3; }
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_0036fd64; }
    if (N == V) { goto L_0036fc70; }
    (void)_cfg_sub_f(r2, 0x20000002u, N, Z, C, V);
    if (Z) { goto L_0036fd50; }
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_0036fd50; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!Z) { r3 = (r1) + (r0); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r3;
    goto L_0036fc1c;
L_0036fc70:;
    lr = 0x2010000u;
    r2 = (r2) - (0x10u);
    r2 = _cfg_sub_f(r2, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_0036fcec; }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!Z) { goto L_0036fd50; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r3; }
    r12 = r0; _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_0036fcb0; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000021u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = 0x0u; }
L_0036fcb0:;
    r1 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036fd50; }
    _cfg_wr32((r0 + 0x2cu), r12);
    r2 = _cfg_rd32((r0 + 0x38u));
    r1 = (r0) + (0x38u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r3; }
    r2 = _cfg_rd32((r0 + 0x30u));
    r4 = _cfg_rd32((r1 + 0x18u));
    r0 = r12;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036fd4c; }
    goto L_0036fd7c;
L_0036fcec:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r3; }
    r12 = r0; _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_0036fd14; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000011u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = 0x0u; }
L_0036fd14:;
    r1 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036fd50; }
    _cfg_wr32((r0 + 0x2cu), r12);
    r2 = _cfg_rd32((r0 + 0x38u));
    r1 = (r0) + (0x38u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r3; }
    r2 = _cfg_rd32((r0 + 0x30u));
    r4 = _cfg_rd32((r1 + 0x18u));
    r0 = r12;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fd54; }
L_0036fd4c:;
    _cfg_wr32((r1 + 0x1cu), r3);
L_0036fd50:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0036fd54:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036fd84; }
L_0036fd5c:;
    r2 = lr;
    goto L_0036fd84;
L_0036fd64:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!Z) { r3 = (r1) + (r0); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r3;
    return __h18_call_0036f49c(r0, r1, r2, r3);
L_0036fd7c:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fd5c; }
L_0036fd84:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0023610c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00110f10, 384)
extern "C" u32 __h18_lift_00110f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00110f10");
extern "C" u32 __h18_lift_00110f10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x30u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0x10cu);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_00111008; }
    r5 = 0x433158u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00121d70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111008; }
    r6 = 0x432fc8u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002ad46c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111008; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002bacec(r0, r1, r2, r3);
    r8 = 0x1u;
    r0 = (sp) + (0x4u);
    _cfg_wr8(sp, r8);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r7);
    r5 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r7);
    r1 = r7;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r7;
    r0 = (sp) + (0x28u);
    _cfg_wr8(sp, r8);
    _cfg_wr32((sp + 0xcu), r7);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r7 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0xc8u;
    _cfg_wr8(sp, r0);
    { u32 _b = r7;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r7 = (sp) + (0x14u);
    r0 = _cfg_rd32(sp);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r2 = 0x65u;
    r3 = 0x0u;
    r0 = _cfg_rd32(r6);
    r1 = (sp) + (0x14u);
    r0 = __h18_call_002baca8(r0, r1, r2, r3);
L_00111008:;
    r6 = (r4) + (0x4000u);
    r6 = (r6) + (0x510u);
    r2 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111078; }
    r1 = 0x0u;
    r0 = r1;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r1;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r5 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (Z) { goto L_00111078; }
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = r6; }
    if (Z) { r0 = __h18_call_002bac34(r0, r1, r2, r3); }
L_00111078:;
    sp = (sp) + (0x30u);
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

// DECOMP_FUNC(0x00123178, 384)
extern "C" u32 __h18_lift_00123178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123178");
extern "C" u32 __h18_lift_00123178(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = r1;
    if (Z || (N != V)) { goto L_0012328c; }
    r8 = 0x4c6290u;
    r10 = 0x44e330u;
    r11 = 0x0u;
L_00123198:;
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123280; }
    r1 = (r0) & (0x1fu);
    r5 = 0x0u;
    r1 = (r8) + ((r1 << 2u));
    r4 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123280; }
L_001231bc:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001231dc; }
    r5 = r4;
    r4 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001231bc; }
    goto L_00123280;
L_001231dc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123280; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00123280; }
    r0 = _cfg_rd32((r8 + 0xa0u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { _cfg_wr32((r8 + 0xa0u), r11); }
    if (Z) { _cfg_wr8((r8 + 0x12u), r11); }
    r0 = _cfg_rd32((r8 + 0x9cu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0012321c; }
    r0 = 0x4652a4u;
    _cfg_wr32(r0, r11);
    r0 = 0x4652a0u;
    _cfg_wr32(r0, r11);
    _cfg_wr32((r8 + 0x9cu), r11);
L_0012321c:;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r10 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00123240; }
    r2 = _cfg_rd32(r4);
    r1 = 0x105u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123240:;
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r1 = _cfg_rd32((r10 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { _cfg_wr32((r10 + 0x8u), r0); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x40u)); }
    if (!Z) { _cfg_wr32((r5 + 0x40u), r0); }
    if (Z) { goto L_00123290; }
L_00123260:;
    r12 = _cfg_rd32((r10 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123280; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123280:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (N != V) { goto L_00123198; }
L_0012328c:;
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
L_00123290:;
    r0 = (r0) & (0x1fu);
    r0 = (r8) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r1 + 0x40u));
    _cfg_wr32((r0 + 0x1cu), r1);
    goto L_00123260;
    return r0;
}

// DECOMP_FUNC(0x00147d5c, 384)
extern "C" u32 __h18_lift_00147d5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00147d5c");
extern "C" u32 __h18_lift_00147d5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r9 = r0;
    r7 = r3;
    r0 = 0x44e378u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) ^ (r2);
    r0 = (r0) ^ (r3);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00147db8; }
    r0 = 0x44e370u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) ^ (r6);
    r0 = (r0) ^ (r7);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00147db8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r4 = r0;
    r5 = r1;
    goto L_00147dc0;
L_00147db8:;
    r4 = 0x0u;
    r5 = r4;
L_00147dc0:;
    r8 = 0xbad34aeeu;
L_00147dc4:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = sp;
    r0 = r9;
    r0 = __h18_call_002bb5c4(r0, r1, r2, r3);
    r2 = 0x147de0u;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = r2; }
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00147e0c; }
    sp = (sp) + (0xcu);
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
L_00147e0c:;
    r0 = 0x44e378u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r1 = (r1) ^ (r7);
    r0 = (r6) ^ (r2);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00147ea8; }
    r0 = 0x44e370u;
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r6) ^ (r2);
    r1 = (r7) ^ (r3);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00147eb4; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r2 = r0;
    r0 = r1;
    r1 = _cfg_sub_f(r2, r4, N, Z, C, V);
    r11 = 0x0u;
    r0 = (r0) - (r5) - (C ? 0u : 1u);
    lr = r11;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r8)); r10 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, lr);
    }
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r2)); r10 = static_cast<u32>(_p); lr = static_cast<u32>(_p >> 32); }
    lr = _cfg_rd32((sp + 0x4u));
    r12 = r11;
    r3 = _cfg_add_f(r3, r12, N, Z, C, V);
    r10 = (r10) + (lr) + (C ? 1u : 0u);
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r8)); r12 = static_cast<u32>(_p); lr = static_cast<u32>(_p >> 32); }
    r11 = _cfg_asr32(r0, 31u);
    lr = lr + (r11 * r8);
    r11 = _cfg_rd32(sp);
    r11 = lr + (r0 * r11);
    { u64 _p = ((static_cast<u64>(r11) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r2) * static_cast<u64>(r1)); r12 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_add_f(r12, r3, N, Z, C, V);
    r1 = (r11) + (r10) + (C ? 1u : 0u);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    { u32 _sa = (r7), _sb = (r1), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N == V) { goto L_00147eb4; }
L_00147ea8:;
    sp = (sp) + (0xcu);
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
L_00147eb4:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00147dc4;
    return r0;
}

// DECOMP_FUNC(0x00207e04, 384)
extern "C" u32 __h18_lift_00207e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEncount_func_00207e04");
extern "C" u32 __h18_lift_00207e04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r2 = 0x1fc610u;
    r1 = 0x2d4f88u;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x207e40u) + (0xf4u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x51cu;
    r0 = (0x207e50u) + (0xf8u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x14u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r1 = 0x435d30u;
    r6 = 0x0u;
    r5 = r0;
    _cfg_wr32(r1, r0);
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00207e98; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r6);
L_00207e98:;
    r0 = 0x0u;
    r2 = 0x32u;
    r1 = (~(0x0u));
L_00207ea4:;
    r3 = (r4) + ((r0 << 5u));
    r12 = 0x3f8u;
    _cfg_wr32((r3 + 0x3f4u), r1);
    _cfg_wr8((r3 + 0x3fau), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r12 + r3), r1);
    if (!Z) { goto L_00207ea4; }
    r1 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = 0x44b7u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00207f24; }
    r0 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00207f24; }
    r0 = _cfg_rd32((r4 + 0xe0u));
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_00207f24; }
    r4 = (r4) + (0x4000u);
    r4 = (r4) + (0x4a0u);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40000000u), N, Z); }
    if (!Z) { goto L_00207f24; }
    r0 = 0x2u;
    r0 = __h18_call_00270298(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r1 = (r1) | (0x40000000u);
    _cfg_wr32(r4, r1);
L_00207f24:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b217c, 384)
extern "C" u32 __h18_lift_002b217c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_002b217c");
extern "C" u32 __h18_lift_002b217c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0x94u);
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r1 = 0x14144cu;
    { u32 _a = (sp + 0xb0u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r1 = 0x4092c0u;
    r2 = 0x50u;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x4d4680u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r2 = sp;
    if (Z) { goto L_002b22ac; }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x8u);
    r9 = (sp) + (0x10u);
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (sp) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r9 = (sp) + (0x20u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r9 = (sp) + (0x30u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
L_002b2208:;
    r1 = (sp) + (0x40u);
    r3 = (r1) + ((r8 << 4u));
    _cfg_wr8((r0 + 0x6cu), r8);
    r12 = _cfg_rd32(r3);
    r1 = (r0) + (0x2cu);
    r7 = (r0) + (0x44u);
    r12 = (r2) + ((r12 << 4u));
    { u32 _b = r12;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r12 = (r12) + (0x8u);
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0x34u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r0) + (0x3cu);
    r12 = _cfg_rd32((r3 + 0x4u));
    r12 = (r2) + ((r12 << 4u));
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((r12 + 0x8u));
    r12 = _cfg_rd32((r12 + 0xcu));
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r7 = (r0) + (0x54u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0x4cu);
    r12 = _cfg_rd32((r3 + 0x8u));
    r12 = (r2) + ((r12 << 4u));
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((r12 + 0x8u));
    r12 = _cfg_rd32((r12 + 0xcu));
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0x5cu);
    r3 = _cfg_rd32((r3 + 0xcu));
    r2 = (r2) + ((r3 << 4u));
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r0 + 0x68u), r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x7du), r1);
    sp = (sp) + (0x94u);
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
L_002b22ac:;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r9 = (sp) + (0x10u);
    s[0] = _cfg_rd32((r0 + 0x84u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((sp + 0xcu), s[0]);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r9 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x1cu), s[0]);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r9 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x2cu), s[0]);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((sp + 0x3cu), s[0]);
    goto L_002b2208;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0011b8d0, 388)
extern "C" u32 __h18_lift_0011b8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011b8d0");
extern "C" u32 __h18_lift_0011b8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x50u);
    r6 = r2;
    r8 = 0x44e650u;
    r4 = r0;
    r5 = r1;
    r2 = 0x0u;
    r0 = 0x1u;
    r1 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x20u), r2);
    { u32 _a = (sp + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x2cu), r0);
    r8 = _cfg_rd32((r8 + 0x10u));
    lr = (sp) + (0x18u);
    r7 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x30u), r8);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r7 = (sp) + (0x8u);
    r12 = 0xcu;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = 0x3u;
    r1 = (sp) + (0x20u);
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002b5d70(r0, r1, r2, r3);
    r1 = 0x11b940u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = 0x4d4358u;
    r7 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    r8 = 0xf96047a2u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = r0; }
    if (Z) { goto L_0011b9bc; }
    r1 = 0x420998u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r7 = r0;
L_0011b96c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0011b9fc; }
    r2 = 0x28u;
    r1 = (sp) + (0x28u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32(r7);
    r2 = 0x0u;
    r0 = r7;
    r3 = r2;
    r12 = _cfg_rd32(r1);
    r1 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r6 = (~(0x0u));
    if (N) { goto L_0011ba0c; }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (!Z) { goto L_0011ba0c; }
    goto L_0011b9dc;
L_0011b9bc:;
    r0 = _cfg_rd32((sp + 0x20u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = r8;
    r1 = 0x11b9d0u;
    r0 = __h18_call_002bbd10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0011b96c;
L_0011b9dc:;
    r2 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = (r2) + (r3);
    r0 = (r0) + (r1);
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    if (N) { goto L_0011ba14; }
L_0011b9fc:;
    r2 = (r5) + ((r5 << 1u));
    r1 = (r4 << 5u);
    r1 = (r1) + ((r2 << 3u));
    r6 = (r1) + (r0);
L_0011ba0c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0011ba28; }
L_0011ba14:;
    r0 = _cfg_rd32((sp + 0x20u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = r8;
    r1 = 0x11ba28u;
    r0 = __h18_call_002bbd10(r0, r1, r2, r3);
L_0011ba28:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x50u);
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

// DECOMP_FUNC(0x00282314, 388)
extern "C" u32 __h18_lift_00282314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282314");
extern "C" u32 __h18_lift_00282314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4474f0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x220u);
    r1 = (r0) + (0x4cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_00282348; }
    r1 = (r0) + (0x18u);
    r0 = (r0) + (0x30u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r0 = 0x1u;
    return r0;
L_00282348:;
    r1 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028242c; }
    s[1] = _cfg_rd32((r0 + 0x1cu));
    s[4] = _cfg_rd32((r0 + 0x34u));
    s[3] = _cfg_rd32((r0 + 0x18u));
    s[5] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[2] = 0x3f800000u;
    s[5] = _cfg_rd32((r0 + 0x6cu));
    r1 = (r0) + (0x30u);
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[4] = _cfg_rd32((r0 + 0x30u));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32(r1, s[3]);
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    s[4] = _cfg_rd32((r0 + 0x24u));
    s[6] = _cfg_rd32((r0 + 0x3cu));
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[5] = _cfg_rd32((r0 + 0x40u));
    s[0] = _cfg_rd32((r0 + 0x2cu));
    s[3] = _cfg_rd32((r0 + 0x44u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32((r0 + 0x6cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r1 = (r0) + (0x3cu);
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r0 + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32(r1, s[2]);
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
L_00282414:;
    _cfg_wr32((r1 + 0x8u), s[0]);
    r1 = _cfg_rd32((r0 + 0x50u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = 0x0u;
    return r0;
L_0028242c:;
    s[0] = _cfg_rd32((r0 + 0x30u));
    s[1] = _cfg_rd32((r0 + 0x54u));
    r1 = (r0) + (0x3cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x34u));
    s[1] = _cfg_rd32((r0 + 0x58u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x5cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x38u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x3cu));
    s[1] = _cfg_rd32((r0 + 0x60u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x3cu), s[0]);
    s[0] = _cfg_rd32((r0 + 0x40u));
    s[1] = _cfg_rd32((r0 + 0x64u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x40u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x44u));
    s[1] = _cfg_rd32((r0 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    goto L_00282414;
    return r0;
}

// DECOMP_FUNC(0x0034b79c, 388)
extern "C" u32 __h18_lift_0034b79c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034b79c");
extern "C" u32 __h18_lift_0034b79c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x1cu));
    r5 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034b904; }
    r7 = 0xffff8001u;
    s[20] = 0x38000000u;
    s[21] = 0x37800000u;
    s[22] = 0x43800000u;
    s[18] = 0x0u;
    r8 = (r7 >> 16u);
L_0034b7e4:;
    r1 = _cfg_rd32((r6 + 0x18u));
    r0 = (r5) + ((r5 << 2u));
    r4 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4cu), r0);
    r1 = _cfg_rd32((r6 + 0x1cu));
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0034b8a0; }
    r1 = 0x8000u;
    r0 = r7;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (0x24u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = r8;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[16] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[0] = s[19];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = s[19];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x40u), s[17]);
    _cfg_wr32((r4 + 0x44u), s[0]);
    _cfg_wr32((r4 + 0x48u), s[18]);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x40u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x44u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x44u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0x48u), s[0]);
L_0034b8a0:;
    r1 = 0x0u;
    r2 = 0x3f800000u;
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(r4, r2);
    _cfg_wr32((r4 + 0x8u), r1);
    r3 = _cfg_rd32((r4 + 0x40u));
    r12 = (r4) + (0x10u);
    r5 = (r5) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r3);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r4) + (0x24u);
    _cfg_wr32((r4 + 0x18u), r1);
    r3 = _cfg_rd32((r4 + 0x44u));
    _cfg_wr32((r4 + 0x20u), r1);
    _cfg_wr32((r4 + 0x1cu), r3);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x48u));
    { u32 _a = (r4 + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0x34u), r1);
    r4 = (r4 + 0x34u);
    r4 = (r4) + (0x4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0034b7e4; }
L_0034b904:;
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

// DECOMP_FUNC(0x00390250, 388)
extern "C" u32 __h18_lift_00390250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00390250");
extern "C" u32 __h18_lift_00390250(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r5 = r0;
    r7 = 0x432fc8u;
    r0 = __h18_call_00361b70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00361b7c(r0, r1, r2, r3); }
    r0 = 0x433158u;
    r1 = _cfg_rd32(r0);
    r0 = sp;
    r0 = __h18_call_002a150c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x80u);
    r0 = __h18_call_00126edc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8(sp, r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r6);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r6;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = _cfg_rd32(r4);
    r4 = (r4 + 0xcu);
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r5) + (0x214u);
    _cfg_wr32((r5 + 0x210u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = r5;
    r0 = __h18_call_0038f950(r0, r1, r2, r3);
    r0 = 0x3au;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_003902e4:;
    r1 = r4;
    r0 = 0x3au;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003902e4; }
    r0 = 0x3ff148u;
    r2 = 0x0u;
    r1 = (sp) + (0x14u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x350u), r0);
    r0 = 0x41u;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x354u), r0);
    r2 = _cfg_rd32((r5 + 0x350u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x358u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r5 + 0x208u));
    r2 = (r5) + (0x4u);
    r1 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00390360; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x208u), r6);
L_00390360:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x2u;
    _cfg_wr8((r0 + 0xd50u), r1);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x130u);
    r1 = 0x80u;
    r4 = r0;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = 0x23u;
    r1 = (0x390398u) + (0x18u);
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150c30, 392)
extern "C" u32 __h18_lift_00150c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_00150c30");
extern "C" u32 __h18_lift_00150c30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x8cu);
    r9 = r2;
    r7 = r3;
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r1;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32(r4);
    r1 = r11;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00150d5c; }
    r10 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x8u), r10);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r1 = r5;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150d5c; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150d5c; }
    r6 = r0;
    r0 = (sp) + (0x2fu);
    r5 = (r0) & ~(0x1fu);
    r3 = 0x2cu;
    r2 = r5;
    r1 = r11;
    r0 = r4;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002a7c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2cu, N, Z, C, V);
    if (!Z) { goto L_00150d58; }
    r8 = r5;
    r0 = r5;
    r0 = __h18_call_002a7dd8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_00155720(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00150d58; }
    r0 = (r5) + ((r6 << 2u));
    r8 = (r0) + (0x4u);
    r0 = _cfg_rd32(r9);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    r1 = (r0) + (r9);
    if (!C || Z) { r0 = (r6) + (r8); }
    if (!C || Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (C && !Z) { goto L_00150d58; }
    r3 = r5;
    r2 = r6;
    r1 = r11;
    r0 = r4;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002a7c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_00150d64; }
L_00150d58:;
    r0 = 0x0u;
L_00150d5c:;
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
L_00150d64:;
    r1 = 0x4145a4u;
    r0 = (r6) + (r5);
    r2 = 0x1u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r0, r1);
    r1 = r6;
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r0 = (sp) + (0x78u);
    /* nop/hint */
    r0 = __h18_call_00150e38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r6;
    r1 = r11;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
    r0 = r6;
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

// DECOMP_FUNC(0x0023ce64, 392)
extern "C" u32 __h18_lift_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64");
extern "C" u32 __h18_lift_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r0) + (0x1c00u);
    r6 = r1;
    r0 = (r0) + (0x298u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = (r1) + ((r6 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    s[16] = 0x40000000u;
    r4 = (r0) + ((r1 << 2u));
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0023cea8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023cf5c; }
L_0023cea8:;
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16s((r4 + 0x62u)); }
    if (!Z) { r7 = 0x0u; }
    if (Z) { goto L_0023ceec; }
L_0023cec4:;
    r1 = (r0) + ((r7 << 1u));
    r3 = _cfg_rd16s((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_0023cee4; }
    r1 = _cfg_rd16s((r1 + 0xau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0023cfc8; }
    r7 = (r7) + (0x1u);
L_0023cee4:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0023cef0; }
L_0023ceec:;
    r7 = 0x0u;
L_0023cef0:;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = (r0) + ((r7 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x40u));
    r1 = sp;
    r0 = __h18_call_0033e338(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_0023cf48:;
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    sp = (sp) + (0xcu);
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
L_0023cf5c:;
    r0 = 0x1e88u;
    r0 = _cfg_rd32((r0 + r5));
    r0 = __h18_call_002d8bd4(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = r0;
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = r6;
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    /* nop/hint */
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9eu));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x41700000u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0023cfbc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[0] = 0xc1a00000u; }
L_0023cfbc:;
    s[1] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    goto L_0023cf48;
L_0023cfc8:;
    r7 = (r7) + (0x2u);
    (void)_cfg_sub_f(r7, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0023cec4; }
    goto L_0023ceec;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0024d648, 392)
extern "C" u32 __h18_lift_0024d648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024d648");
extern "C" u32 __h18_lift_0024d648(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r0) + (0x1c00u);
    r6 = r1;
    r0 = (r0) + (0x298u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = (r1) + ((r6 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    s[16] = 0x40000000u;
    r4 = (r0) + ((r1 << 2u));
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0024d68c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024d740; }
L_0024d68c:;
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16s((r4 + 0x62u)); }
    if (!Z) { r7 = 0x0u; }
    if (Z) { goto L_0024d6d0; }
L_0024d6a8:;
    r1 = (r0) + ((r7 << 1u));
    r3 = _cfg_rd16s((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_0024d6c8; }
    r1 = _cfg_rd16s((r1 + 0xau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0024d7ac; }
    r7 = (r7) + (0x1u);
L_0024d6c8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0024d6d4; }
L_0024d6d0:;
    r7 = 0x0u;
L_0024d6d4:;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = (r0) + ((r7 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x40u));
    r1 = sp;
    r0 = __h18_call_0033e2dc(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_0024d72c:;
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    sp = (sp) + (0xcu);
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
L_0024d740:;
    r0 = 0x1e88u;
    r0 = _cfg_rd32((r0 + r5));
    r0 = __h18_call_002d8c60(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = r0;
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = r6;
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    /* nop/hint */
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9eu));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x41700000u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0024d7a0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[0] = 0xc1a00000u; }
L_0024d7a0:;
    s[1] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    goto L_0024d72c;
L_0024d7ac:;
    r7 = (r7) + (0x2u);
    (void)_cfg_sub_f(r7, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0024d6a8; }
    goto L_0024d6d0;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0037a750, 392)
extern "C" u32 __h18_lift_0037a750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0037a750");
extern "C" u32 __h18_lift_0037a750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r4 = r0;
    r0 = (sp) + (0x24u);
    r7 = r3;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r5 = _cfg_rd32((sp + 0x20u));
    r0 = 0x421774u;
    _cfg_wr8((r4 + 0x4u), r3);
    _cfg_wr32((r4 + 0xcu), r3);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x10u), r3);
    _cfg_wr32((r4 + 0x18u), r3);
    r8 = 0x420870u;
    _cfg_wr32((r4 + 0x1cu), r3);
    _cfg_wr32((r4 + 0x20u), r3);
    _cfg_wr32((r4 + 0x24u), r3);
    _cfg_wr32((r4 + 0x28u), r3);
    r0 = _cfg_rd32(r8);
    r12 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0x14u), r0);
    r6 = _cfg_rd32((r8 + 0xcu));
    r8 = _cfg_rd32((r0 - 0x30u));
    r0 = 0xe7e3ffffu;
    _cfg_wr32((r12 + r8), r6);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (r4) + (0x40u);
    _cfg_wr32((r4 + 0x38u), r3);
    _cfg_wr32((r4 + 0x3cu), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = (r4) + (0x48u);
    r8 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = r5;
    _cfg_wr8((r4 + 0x50u), r3);
    r0 = (r4) + (0x14u);
    _cfg_wr8((r4 + 0x51u), r8);
    r0 = __h18_call_00130244(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a844; }
    r6 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0x34u), r6);
    r0 = _cfg_rd8((r4 + 0x30u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a860; }
    r0 = 0x0u;
    r1 = r0;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = sp;
    r0 = (r6) + (0x4u);
    r0 = __h18_call_002bb88c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x18u), r0);
    if (N == V) { r5 = _cfg_rd32(sp); }
    r0 = _cfg_asr32(r0, 31u);
    r0 = _cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0037a8ac; }
    goto L_0037a87c;
L_0037a844:;
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a8c0; }
L_0037a854:;
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0037a8c0;
L_0037a860:;
    r0 = (r6) + (0x4u);
    r1 = sp;
    r0 = __h18_call_002bb88c(r0, r1, r2, r3);
    r1 = 0x37a874u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r5 = _cfg_rd32(sp);
L_0037a87c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { _cfg_wr32((r4 + 0x44u), r5); }
    r1 = r2;
    r0 = (r4) + (0x38u);
    _cfg_wr32((r4 + 0x38u), r5);
    r0 = __h18_call_00235eec(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x52u), r8);
    _cfg_wr8((r4 + 0x50u), r8);
    sp = (sp) + (0x8u);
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
L_0037a8ac:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037a854; }
L_0037a8c0:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0038b1ac, 392)
extern "C" u32 __h18_lift_0038b1ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b1ac");
extern "C" u32 __h18_lift_0038b1ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r6 = 0x1u;
    r4 = r1;
    _cfg_wr8(r0, r6);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r7);
    r5 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r7);
    r1 = r7;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038b244; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038b23c; }
    r0 = (r0) + (0x88u);
    r0 = __h18_call_00234a3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038b23c; }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { _cfg_wr8(r5, r7); }
    if (!Z) { goto L_0038b23c; }
    r0 = 0x64u;
    _cfg_wr8(r5, r0);
    { u32 _a = (r4 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0038b23c:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038b244:;
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = (r0) + (0x88u);
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f7130u;
    r3 = 0x11u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f7230u;
    r2 = 0x38b040u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f71dcu;
    _cfg_wr32((sp + 0x1cu), r4);
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r7);
    r1 = (r1) + (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (Z) { goto L_0038b23c; }
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121208, 396)
extern "C" u32 __h18_lift_00121208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121208");
extern "C" u32 __h18_lift_00121208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00121388; }
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00121388; }
    s[1] = _cfg_rd32((r1 + 0x10u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00121388; }
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00121388; }
    s[1] = _cfg_rd32((r1 + 0x18u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00121388; }
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00121388; }
    s[1] = _cfg_rd32((r1 + 0x1cu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00121388; }
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00121388; }
    r0 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001212ac; }
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { r2 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00121388; }
L_001212ac:;
    r2 = _cfg_rd8((r4 + 0x10eu));
    r5 = (r4) + (0x100u);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00121328; }
    r2 = _cfg_rd32(r1);
    r3 = _cfg_rd32((r4 + 0xf8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_00121388; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r3 = _cfg_rd32((r4 + 0xfcu));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_00121388; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121314; }
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r4 + 0x100u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_00121388; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r4 + 0x104u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { goto L_00121388; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x108u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { goto L_00121388; }
L_00121314:;
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r1 + 0x20u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00121388; }
L_00121328:;
    r0 = _cfg_rd8((r1 + 0x20u));
    r2 = 0x22u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x4u; }
    _cfg_wr8((r4 + 0x10du), r0);
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121370; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r4) + (0x38u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = (r4) + (0x38u);
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr32((r4 + 0x20u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_00121370:;
    r0 = _cfg_rd8((r5 + 0xeu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_0012fbf4(r0, r1, r2, r3); }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00121388:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269768, 396)
extern "C" u32 __h18_lift_00269768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269768");
extern "C" u32 __h18_lift_00269768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_002697b0; }
    s[0] = r2;
    r3 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_002697b4; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    s[1] = 0x0u;
    s[4] = 0x3f800000u;
    if (Z) { goto L_002697c8; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { s[2] = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { goto L_00269830; }
L_002697a8:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
L_002697b0:;
    return r0;
L_002697b4:;
    s[1] = r1;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    goto L_002697f8;
L_002697c8:;
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269800; }
    s[1] = r1;
    s[3] = r3;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
L_002697f8:;
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    goto L_002697a8;
L_00269800:;
    r2 = (r2) - (r3);
    s[3] = r2;
    r1 = (r1) - (r3);
    s[5] = r1;
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    if (!Z) { goto L_002698dc; }
    goto L_002698e4;
L_00269830:;
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269868; }
    s[1] = r1;
    s[3] = r3;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    goto L_002697a8;
L_00269868:;
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r12 = s[0];
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_002698b0; }
    r2 = (r12) - (r3);
    s[3] = r2;
    r1 = (r1) - (r3);
    s[5] = r1;
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    if (!Z) { goto L_002698dc; }
    goto L_002698e4;
L_002698b0:;
    r2 = (r2) - (r12);
    s[3] = r2;
    r1 = (r1) - (r12);
    s[5] = r1;
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    if (Z) { goto L_002698e4; }
L_002698dc:;
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[3]));
    goto L_002697a8;
L_002698e4:;
    s[1] = s[4];
    goto L_002697a8;
    return r0;
}

// DECOMP_FUNC(0x0028949c, 396)
extern "C" u32 __h18_lift_0028949c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028949c");
extern "C" u32 __h18_lift_0028949c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43ded0u;
    r8 = 0x0u;
    r4 = r8;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002894e4; }
L_002894c0:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r6 + 0x4u), r8); }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002894c0; }
L_002894e4:;
    r0 = 0x0u;
L_002894e8:;
    r1 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289514; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_002894e8; }
L_00289504:;
    r1 = (~(0x0u));
    r0 = 0x0u;
    r2 = 0xau;
    goto L_00289528;
L_00289514:;
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x4u), r7);
    goto L_00289504;
L_00289520:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0028953c; }
L_00289528:;
    r3 = (r5) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r1 = r0; }
    goto L_0028955c;
L_0028953c:;
    r3 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028955c; }
    r4 = (r5) + ((r1 << 2u));
    r1 = r0;
    _cfg_wr32((r4 + 0x4u), r12);
    _cfg_wr32((r3 + 0x4u), r8);
L_0028955c:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_00289520; }
    _cfg_wr32((r5 + 0x2cu), r8);
L_0028956c:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289590; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    _cfg_wr32((r5 + 0x2cu), r0);
    if (N != V) { goto L_0028956c; }
L_00289590:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r7 = 0x0u;
    r4 = r7;
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028960c; }
L_002895a8:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289610; }
    r1 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002895f0; }
    r0 = __h18_call_002b756c(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002b756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_002895f0; }
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r7 = 0x1u;
    _cfg_wr32((r6 + 0x4u), r1);
    r6 = (r6 + 0x4u);
    _cfg_wr32((r6 + 0x4u), r0);
L_002895f0:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002895a8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00289590; }
L_0028960c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00289610:;
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x1u; }
    if (!Z) { _cfg_wr32((r6 + 0x4u), r0); }
    goto L_002895f0;
    return r0;
}

// DECOMP_FUNC(0x0033a648, 396)
extern "C" u32 __h18_lift_0033a648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlMain_func_0033a648");
extern "C" u32 __h18_lift_0033a648(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r0 = (r0) + (0x4a00u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r5 = (r4) + (0x4800u);
    r5 = (r5) + (0x1f4u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033a6a0; }
    r1 = 0xf0bu;
    r0 = 0x400bb4u;
    r0 = r0;
    r0 = 0x1000u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
L_0033a6a0:;
    r6 = (r4) + (0x4800u);
    r6 = (r6) + (0x1f8u);
    r8 = 0x0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033a6f0; }
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033a6e0; }
    _cfg_wr32(r0, r8);
    _cfg_wr32((r0 + 0x4u), r8);
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), r8);
    _cfg_wr8((r0 + 0x10u), r8);
L_0033a6e0:;
    _cfg_wr32(r6, r0);
    r1 = _cfg_rd32(r5);
    r2 = 0x1000u;
    r0 = __h18_call_002bcf34(r0, r1, r2, r3);
L_0033a6f0:;
    r5 = (r4) + (0x4800u);
    r5 = (r5) + (0x1ecu);
    r2 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a750; }
    r1 = 0x0u;
    r0 = r1;
    r7 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r1;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r7 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r7 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { goto L_0033a7b0; }
L_0033a750:;
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32(r6);
    r12 = 0x4u;
    _cfg_wr32((sp + 0x10u), r12);
    r12 = 0x3f70a0u;
    r3 = 0x11u;
    r2 = 0x339d98u;
    _cfg_wr32((sp + 0x14u), r12);
    r12 = 0x3f720cu;
    r0 = r5;
    _cfg_wr32((sp + 0x18u), r12);
    r12 = 0x3f7170u;
    _cfg_wr32((sp + 0x1cu), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (r12);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r8);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r8);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0033a7b0:;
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

// DECOMP_FUNC(0x003544d4, 396)
extern "C" u32 __h18_lift_003544d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003544d4");
extern "C" u32 __h18_lift_003544d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r7 = r1;
    r10 = r0;
    r6 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32(r7);
    r4 = r2;
    r9 = r3;
    r1 = 0x6u;
    r0 = __h18_call_00239fac(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003545f4; }
    r5 = 0x4c7030u;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r7);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_003545f4; }
    r0 = _cfg_rd32(sp);
    r2 = 0x44u;
    r1 = (r0) + (0x54u);
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_00354568; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_00354568; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00354564; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_00354568; }
L_00354564:;
    r0 = 0x0u;
L_00354568:;
    r2 = (r0) | (0x40000u);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd8((r4 + 0x5u));
    r7 = (r5) + (0x50u);
    r0 = (r0) & ~(0xf00000u);
    r4 = 0x0u;
    r0 = (r1) | ((r0 << 8u));
    r1 = (r5) + (0x48u);
    r8 = 0x1fu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_003545a4;
L_00354594:;
    /* nop */
    r0 = __h18_call_00100b44(r0, r1, r2, r3);
    _cfg_wr8((r7 + r4), r0);
    r4 = (r4) + (0x1u);
L_003545a4:;
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (C) { goto L_003545b8; }
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00354594; }
L_003545b8:;
    r0 = 0x0u;
    _cfg_wr8((r7 + r4), r0);
    r0 = _cfg_rd32(r9);
    r2 = 0x14u;
    r1 = (r9) + (0x4u);
    _cfg_wr32((r5 + 0x70u), r0);
    r0 = (r5) + (0x74u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r1 = 0x4c7000u;
    r2 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023a11c(r0, r1, r2, r3);
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    /* nop */
    if (Z) { goto L_00354608; }
L_003545f4:;
    r1 = r0;
    r0 = r10;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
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
L_00354608:;
    /* nop */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0035462c; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00354640; }
L_0035462c:;
    r1 = 0xc9413891u;
    r0 = r10;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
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
L_00354640:;
    r1 = 0x4c7000u;
    r0 = r10;
    r0 = __h18_call_0023a068(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0038c2ac, 396)
extern "C" u32 __h18_lift_0038c2ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038c2ac");
extern "C" u32 __h18_lift_0038c2ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x90u);
    r7 = 0x1u;
    r4 = r1;
    _cfg_wr8(r0, r7);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r8);
    r5 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r8);
    r1 = r8;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x432fc8u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038c358; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038c3c4; }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { _cfg_wr8(r5, r8); }
    if (!Z) { goto L_0038c3c4; }
    { u32 _a = (r4 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9213801u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x67u; }
    if (Z) { _cfg_wr8(r5, r0); }
    if (Z) { goto L_0038c3c4; }
    r0 = 0x64u;
    _cfg_wr8(r5, r0);
    sp = (sp) + (0x90u);
    r0 = (r4) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002a1578(r0, r1, r2, r3);
L_0038c358:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x5a8u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002347b8(r0, r1, r2, r3);
    r0 = (sp) + (0x4u);
    /* nop */
    r0 = __h18_call_002347ac(r0, r1, r2, r3);
    r5 = r0;
    r2 = r0;
    r3 = 0x0u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_003df108(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r2 = (r6) + (0x18u);
    r1 = (r6) + (0x7cu);
    r0 = (sp) + (0x88u);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_00353bf8(r0, r1, r2, r3);
    { u32 _a = (sp + 0x88u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r4 + 0x4u), r7);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x4u);
    r0 = r0;
L_0038c3c4:;
    sp = (sp) + (0x90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039444c, 396)
extern "C" u32 __h18_lift_0039444c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039444c");
extern "C" u32 __h18_lift_0039444c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[648];
    _cfg_zero_sp(sp_buf, 648u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 648));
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
    r0 = 0x0u;
    sp = (sp) - (0x208u);
    _cfg_wr32(r1, r0);
    r8 = r0;
    _cfg_wr32(r2, r0);
    r0 = _cfg_rd8((r4 + 0x4u));
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003944d0; }
    r2 = _cfg_rd32(r4);
    r0 = 0x0u;
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r0;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r7 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r7 << 22u), N, Z, C, V);
    if (Z) { goto L_003945a8; }
    _cfg_wr8((r4 + 0x4u), r8);
    r0 = __h18_call_00351e68(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    _cfg_wr32(r5, r0);
    if (!N) { goto L_003944e4; }
    goto L_003945b4;
L_003944d0:;
    /* nop/hint */
    r0 = __h18_call_00237ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003944f0; }
L_003944e4:;
    sp = (sp) + (0x208u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003944f0:;
    r1 = r8;
    r0 = (sp) + (0x200u);
    _cfg_wr32((sp + 0x200u), r8);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00394518; }
    r2 = _cfg_rd32((sp + 0x200u));
    r0 = 0x0u;
    _cfg_wr32(r4, r2);
L_00394518:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_00351ee0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    _cfg_wr32(r5, r0);
    if (!N) { goto L_00394558; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003945a8; }
L_00394544:;
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r8);
    /* nop/hint */
    goto L_003945a8;
L_00394558:;
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_00351e18(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    _cfg_wr32(r5, r0);
    if (!N) { goto L_00394594; }
    r0 = 0xc9209f84u;
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x76bfu; }
    if (Z) { _cfg_wr32(r6, r0); }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003945a8; }
    goto L_00394544;
L_00394594:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    sp = (sp) + (0x208u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003945a8:;
    sp = (sp) + (0x208u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003945b4:;
    r0 = r6;
    r0 = __h18_call_00351e98(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003945a8; }
    goto L_00394544;
    return r0;
}

// DECOMP_FUNC(0x003df874, 396)
extern "C" u32 __h18_lift_003df874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df874");
extern "C" u32 __h18_lift_003df874(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = (0x3df888u) + (0x15cu);
    r5 = r7;
    _cfg_wr32((sp + 0x10u), r0);
    r4 = _cfg_rd32(r1);
    r6 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003df8c8; }
L_003df89c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x40u;
    r1 = r8;
    r0 = _cfg_rd32((r0 + (r5 << 3u)));
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003df9d0; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_003df89c; }
L_003df8c8:;
    r0 = r7;
L_003df8cc:;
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
L_003df9d0:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x4u;
    r1 = (r1) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + r1));
    goto L_003df8cc;
    return r0;
}

// DECOMP_FUNC(0x00153a58, 400)
//
// Appends the matrix block of one draw entry to the GPU command stream.
// `draw_entry+8` selects between two render-state variants: when it is 2 the
// render-state word at [render_state+0x14] gets bit 1 set and bit 2 cleared,
// and per-node flag bit 9 chooses between the two matrix lists returned by the
// model vtable; any other value sets bit 2 and clears bit 1 and always uses
// the first matrix list.
// The first emitted matrix carries a 12-byte header (0x80000019, 0x000f02c0,
// matrix_count tag) and occupies 0x3c bytes; every following matrix occupies
// 0x30 bytes.  One trailing word is reserved even when count <= 0.
extern "C" void func_002a1a90(void* dst, const void* src);          // 0x002a1a90
extern "C" void func_002a1ac8(void* dst, const void* src, u32 tag); // 0x002a1ac8
extern u32* g_GpuCommandCursor;                                     // 0x004652a0

namespace {

// Return value of the model vtable slots: word +4 points at the matrix array.
struct MatrixListView {
    u32 unknown_00;
    u8* matrices_04;
};

// Model object at unit+0x220.
struct RenderModel {
    void** vtable_00;
    u32 unknown_04;
    u8* chain_root_08;
};

using GetMatrixList = void* (*)(void*);

// The original dereferences relative tables without a null guard: a zero
// relative offset falls back to low addresses (0x0 / 0x4) instead of an empty
// table.  Those loads go through this opaque helper so the compiler keeps the
// fallback instead of folding it away as undefined behaviour.
__attribute__((noinline)) u32 LoadUntabled(u32 address) {
    return *reinterpret_cast<const u32*>(address);
}

}  // namespace

extern "C" void func_00153a58(void* scene, void* unit, void* draw_entry, s32 count) {
    u8* const scene_render = *reinterpret_cast<u8**>(static_cast<u8*>(scene) + 0x08);
    u8* const render_state = *reinterpret_cast<u8**>(scene_render + 0x08);
    const u32 entry_type = *reinterpret_cast<u32*>(static_cast<u8*>(draw_entry) + 0x08);
    const bool is_type_two = entry_type == 2u;

    // entry_type == 2 sets bit 1 and clears bit 2; every other type clears
    // bit 1 and sets bit 2.  The original performs two stores to the same
    // word; only the second is observable because no call or read happens
    // between them.
    const u32 flags = *reinterpret_cast<u32*>(render_state + 0x14);
    *reinterpret_cast<u32*>(render_state + 0x14) =
        (flags & ~6u) | (is_type_two ? 2u : 4u);

    RenderModel* const model =
        *reinterpret_cast<RenderModel**>(static_cast<u8*>(unit) + 0x220);
    u8* const chain_root = model->chain_root_08;

    // Two vtable slots (offsets 0x1c and 0x24) each return a matrix list view.
    void** vtable = model->vtable_00;
    void* const list_one = reinterpret_cast<GetMatrixList>(vtable[0x1c / 4])(model);
    vtable = model->vtable_00;
    void* const list_two = reinterpret_cast<GetMatrixList>(vtable[0x24 / 4])(model);

    // When entry_type != 2 the per-node flag is masked away and list_one wins.
    const u32 list_selector_mask = is_type_two ? 0u : 1u;
    const u32 tag = (0xfff00000u + ((static_cast<u32>(count) * 3u) << 22)) | 0x000f02c1u;

    for (s32 i = 0; i < count; ++i) {
        const u32 index_offset =
            *reinterpret_cast<u32*>(static_cast<u8*>(draw_entry) + 0x04);
        const u32 element = index_offset != 0
            ? *reinterpret_cast<u32*>(static_cast<u8*>(draw_entry) + 0x04 +
                                       index_offset + static_cast<u32>(i) * 4u)
            : LoadUntabled(static_cast<u32>(i) * 4u);

        // chain_root+0x1c addresses 16-byte records; the word at +0x28 is a
        // relative offset to the node whose +4 flags choose the matrix list.
        u32 node_flags;
        const u32 chain_offset = *reinterpret_cast<u32*>(chain_root + 0x1c);
        if (chain_offset != 0) {
            u8* const record = chain_root + 0x1c + chain_offset + element * 16u;
            const u32 node_offset = *reinterpret_cast<u32*>(record + 0x28);
            node_flags = node_offset != 0
                ? *reinterpret_cast<u32*>(record + 0x28 + node_offset + 4)
                : LoadUntabled(4u);
        } else {
            node_flags = LoadUntabled(4u);
        }

        const u32 node_bit = (node_flags >> 9) & 1u;
        const u8* const source =
            reinterpret_cast<MatrixListView*>(
                (node_bit & ~list_selector_mask) == 0 ? list_one : list_two)
                ->matrices_04 +
            ((element * 3u) << 4);

        if (i == 0) {
            u32* const header = g_GpuCommandCursor;
            header[0] = 0x80000019u;
            header[1] = 0x000f02c0u;
            func_002a1ac8(header + 2, source, tag);
            g_GpuCommandCursor = g_GpuCommandCursor + (0x3c / 4);
        } else {
            func_002a1a90(g_GpuCommandCursor, source);
            g_GpuCommandCursor = g_GpuCommandCursor + (0x30 / 4);
        }
    }

    // Reserve the trailing word (also on the count <= 0 path).
    g_GpuCommandCursor = g_GpuCommandCursor + 1;
}

// DECOMP_FUNC(0x002a6e10, 400)
//
// Converts a signed whole-day count (days since 2000-01-01) into a calendar
// date and writes the three fields through optional output pointers:
//   r0 -> year, r1 -> month (1..12), r2 -> day (1..31).
// The count is rebased on 2000-03-01 by subtracting the 60 days that precede
// March in the 2000 leap year, then peeled off in 400-year, 100-year, 4-year
// and 1-year stages.  The 400-year stage uses truncating signed division and
// then corrects a negative remainder, i.e. it computes the floor; the later
// remainders are already non-negative.  The month is derived with the
// `(5*doy + 2) / 153` March-based index and shifted by three after September.
// `year_in_quad == 4` is the leap day at the end of a four-year group: the
// normal month path would report it as March 1 of the following year, so the
// original forces month 2 / day 29 and leaves the year unchanged.  The second
// half of the original test (`century == 4`) cannot be reached because the
// century quotient is bounded by 3.
//
// There are no direct calls and no global accesses; only the three optional
// 32-bit stores are observable.
extern "C" void func_002a6e10(s32* out_year, s32* out_month, s32* out_day,
                              s32 day_count) {
    // The original subtracts 60 with 32-bit wrap-around (`sub r3, r3, #0x3c`).
    const s32 shifted =
        __builtin_bit_cast(s32, static_cast<u32>(day_count) - 0x3cu);

    // 400-year era.  Magic-multiply division truncates toward zero, then a
    // negative remainder decrements the quotient, so the result is the floor.
    s32 era = shifted / 146097;
    s32 days_in_era = shifted - era * 146097;
    if (days_in_era < 0) {
        era = era - 1;
        days_in_era = days_in_era + 146097;
    }

    // 100-year stage (0..3) and 4-year stage (0..24).
    const s32 century = days_in_era / 36524;
    days_in_era = days_in_era - century * 36524;

    const s32 quad = days_in_era / 1461;
    days_in_era = days_in_era - quad * 1461;

    // Year inside the four-year group (0..4) and day of the March-based year.
    const s32 year_in_quad = days_in_era / 365;
    const s32 day_of_year = days_in_era - year_in_quad * 365;

    // March-based month index (0 = March .. 11 = February).
    const s32 month_index = (5 * day_of_year + 2) / 153;

    s32 year = 2000 + 400 * era + 100 * century + 4 * quad + year_in_quad;
    s32 day = day_of_year - (153 * month_index + 2) / 5 + 1;
    s32 month;

    if (year_in_quad == 4 || century == 4) {
        // Leap day: the original writes 0x0B then subtracts 9 (giving 2),
        // forces the day to 0x1D (29), and its `ip -= 1` / `ip += 1` pair
        // cancels out.
        month = 0x0b - 9;
        day = 0x1d;
    } else if (month_index <= 9) {
        month = month_index + 3;
    } else {
        month = month_index - 9;
        year = year + 1;
    }

    // Each store is guarded by its own pointer (`strne`).
    if (out_year != nullptr) {
        *out_year = year;
    }
    if (out_month != nullptr) {
        *out_month = month;
    }
    if (out_day != nullptr) {
        *out_day = day;
    }
}

// Configuration table at 0x00439a70.  The selector word at object+0x08 is
// compared against these values before the generic game-over transition.
struct BtlGameOverSelectors {
    u32 selector_00;
    u32 selector_04;
    u32 script_slot_value_08;
    u32 selector_0c;
    u32 script_slot_value_10;
    u32 selector_14;
    u32 message_id_18;
    u32 message_arg_1c;
    u32 selector_limit_20;
};

// Step state used by the 0x003358f4/0x003359f4/0x00335b84 game-over state
// machine.  Only the fields touched by this function are declared.
struct BtlGameOverStepWork {
    u32 state_00;      // written 3 before the loads and 4 before the tail call
    u32 flags_04;      // bit 0 selects the gameover/level-event asset pair
    u32 selector_08;   // compared against BtlGameOverSelectors
    u32 file_bf_0c;    // first load destination
    u32 field_10;
    u32 file_mbm_14;   // second load destination
};

extern "C" const BtlGameOverSelectors g_BtlGameOverSelectors;  // 0x00439a70
extern "C" void* g_BtlGameOverHookTarget;                      // 0x00439ca8

extern "C" u32 battle_func_00282a90(u32, u32, u32, u32, u32, u32, u32, u32);
extern "C" void battle_func_00267f68(void* target);
// The fifth argument is the bit pattern of a float (0.0f) read by the callee
// from the first stack slot, so every argument after the fourth is passed on
// the stack.
extern "C" void battle_func_0023f3d8(u32, u32, u32, u32, u32, s32, s32, s32, s32);
extern "C" void script_vm_func_0029c660(u32 slot, u32 value, u32 byte_value);
extern "C" u32 script_vm_func_00297704(const char* name, void* output, u32 flags);
extern "C" u8* ui_func_002c0b94(void);
extern "C" u32 battle_func_0023f2f0(void* work);

// DECOMP_FUNC(0x003359f4, 400)
extern "C" u32 script_vm_func_003359f4(BtlGameOverStepWork* work) {
    // Every selector comparison reloads work+0x08: each earlier branch may call
    // a helper that rewrites it.
    if (work->selector_08 == g_BtlGameOverSelectors.selector_00) {
        battle_func_00282a90(0, 0, 0, 0, 8, 0, 11, 0);
        battle_func_00267f68(g_BtlGameOverHookTarget);
    }

    if (work->selector_08 == g_BtlGameOverSelectors.selector_14) {
        battle_func_0023f3d8(
            0, 0, g_BtlGameOverSelectors.message_id_18, 0x10,
            0 /* 0.0f bit pattern */,
            static_cast<s32>(g_BtlGameOverSelectors.message_arg_1c),
            0, 2, -1);
    }

    if (work->selector_08 == g_BtlGameOverSelectors.selector_04) {
        script_vm_func_0029c660(
            0, g_BtlGameOverSelectors.script_slot_value_08, 0xff);
    }

    if (work->selector_08 == g_BtlGameOverSelectors.selector_0c) {
        script_vm_func_0029c660(
            1, g_BtlGameOverSelectors.script_slot_value_10, 0xff);
    }

    // Selectors at or below the table limit leave the state machine alone.
    if (work->selector_08 <= g_BtlGameOverSelectors.selector_limit_20) {
        return 0;
    }

    work->state_00 = 3;

    // flags_04 is read again for the second load: the first helper may change
    // it.
    if ((work->flags_04 & 1u) == 0) {
        script_vm_func_00297704(
            "battle/gameover/gameover.bf", &work->file_bf_0c, 0);
    } else {
        script_vm_func_00297704(
            "battle/gameover/level_event.bf", &work->file_bf_0c, 0);
    }
    if ((work->flags_04 & 1u) == 0) {
        script_vm_func_00297704(
            "battle/gameover/gameover.mbm", &work->file_mbm_14, 0);
    } else {
        script_vm_func_00297704(
            "battle/gameover/level_event.mbm", &work->file_mbm_14, 0);
    }

    // Saturating byte counter at +0x24B29 inside the work block returned by
    // 0x002c0b94.
    u8* const counter = ui_func_002c0b94() + 0x24B29u;
    const u8 value = *counter;
    if (value < 0xffu) {
        *counter = static_cast<u8>(value + 1u);
    }

    work->state_00 = 4;
    return battle_func_0023f2f0(work);
}

// ---------------------------------------------------------------------------
// 0x0034fc14 (400 B): step-wait and per-slot counter stage of the action-step
// object that also drives camp_func_00351040 (0x00351040).  Both functions read
// the same layout: a signed entry limit at +0x2E8, an array of object pointers
// at +0x2EC, 40-byte entries at +0x30C, two slot indices at +0x46C and two
// per-slot counters at +0x47C.
//
// ABI: r0 = object (the only argument).  Returns 0 when the step state is
// neither 3 nor 6, or after the animation subobject at +0x158 reports an
// incomplete queue; otherwise returns 1 after the two slot counters are
// serviced.  No other register or stack word is read on entry.
//
// The +0x158 subobject is examined through func_0023a774 (remaining count =
// [p+0x58] - [p+0x5C], C++ linkage in leaf_matching.cpp) and through
// engine_func_0023a690, whose return value is used only as a zero/non-zero
// test.  States 1, 7 and 8 all end the wait loop; state 7 is also the abort
// state written when the animation check fails.
// ---------------------------------------------------------------------------

// 0x0023A774: signed remaining count of the subobject at object+0x158.
s32 func_0023a774(u8* sub);
extern "C" u32 engine_func_0023a690(void* sub);        // 0x0023A690
extern "C" void camp_func_00351040(void* obj);         // 0x00351040
extern "C" void nn_sdk_func_002c4244(void* sync);      // 0x002C4244
extern "C" void engine_func_002c3aa8(void* lock);      // 0x002C3AA8
extern "C" void engine_func_002c3a24(void* lock);      // 0x002C3A24
extern "C" void AsdThread_Sleep(u32 lo, u32 hi);       // 0x002BB490
// 0x002C615C is the signed integer divide/modulo helper (`__aeabi_idivmod`);
// the quotient is returned in r0 and the remainder in r1, and only r0 is used.
extern "C" u64 ui_func_002c615c(s32 numerator, s32 denominator);  // 0x002C615C

// Animation subobject at object+0x158; only the two words read by 0x0023A774 /
// 0x0023A690 are named.
struct AnimSub34fc14 {
    u8  unknown_00[0x58];
    s32 remaining_end_58;     // +0x58  read by 0x0023A774 / 0x0023A690
    s32 remaining_pos_5c;     // +0x5C  read by 0x0023A774 / 0x0023A690
    u8  unknown_60[0x130];
};
static_assert(sizeof(AnimSub34fc14) == 0x190, "AnimSub34fc14 size");

// 40-byte entry in the table at object+0x30C.  The word at +0x08 selects a
// two-frame granularity when it is 0 or 1 (the same test and table appear in
// camp_func_00351040).
struct StepEntry34fc14 {
    u32 unknown_00;
    u32 unknown_04;
    u32 mode_08;              // +0x08  0/1 -> factor 2, any other value -> 1
    u8  unknown_0c[0x1C];
};
static_assert(sizeof(StepEntry34fc14) == 40, "StepEntry34fc14 size");

struct StepSlotObject34fc14;

// Virtual table of the per-slot objects; the function calls the entries at
// +0x10 and +0x1C only.
struct StepSlotVTable34fc14 {
    void* unknown_00;
    void* unknown_04;
    void* unknown_08;
    void* unknown_0c;
    void (*read_value_10)(StepSlotObject34fc14* self, u32* out);  // +0x10
    void* unknown_14;
    void* unknown_18;
    void (*advance_1c)(StepSlotObject34fc14* self);               // +0x1C
};

struct StepSlotObject34fc14 {
    const StepSlotVTable34fc14* vtable_00;
};

// Only the offsets touched by this function (and the two neighbours that share
// the layout) are declared.
struct EngineStepObject34fc14 {
    u8  unknown_000[0x0C];
    u32 state_0c;                 // +0x0C  3/6 start a step, 1/7/8 finish it
    u8  unknown_010[0x10];
    u32 sync_state_20;            // +0x20  sync word reset by 0x002C4244
    u8  unknown_024[0x158 - 0x024];
    AnimSub34fc14 anim_158;       // +0x158
    s32 entry_limit_2e8;          // +0x2E8  signed bound for the slot indices
    StepSlotObject34fc14* slot_object_2ec[8];   // +0x2EC
    StepEntry34fc14 slot_entry_30c[8];          // +0x30C
    u8  unknown_44c[0x46C - 0x44C];
    s32 slot_index_46c[2];        // +0x46C  negative selects nothing
    u8  unknown_474[0x47C - 0x474];
    s32 slot_counter_47c[2];      // +0x47C  incremented once per frame
};
static_assert(offsetof(EngineStepObject34fc14, state_0c) == 0x00C);
static_assert(offsetof(EngineStepObject34fc14, sync_state_20) == 0x020);
static_assert(offsetof(EngineStepObject34fc14, anim_158) == 0x158);
static_assert(offsetof(EngineStepObject34fc14, entry_limit_2e8) == 0x2E8);
static_assert(offsetof(EngineStepObject34fc14, slot_object_2ec) == 0x2EC);
static_assert(offsetof(EngineStepObject34fc14, slot_entry_30c) == 0x30C);
static_assert(offsetof(EngineStepObject34fc14, slot_index_46c) == 0x46C);
static_assert(offsetof(EngineStepObject34fc14, slot_counter_47c) == 0x47C);

extern "C" u32 engine_func_0034fc14(EngineStepObject34fc14* obj) {
    // Only a non-zero remaining count enters the animation bookkeeping block.
    if (func_0023a774(reinterpret_cast<u8*>(&obj->anim_158)) != 0) {
        // 0x0023A690 returns 1 once the queued animation records match the
        // remaining count and 0 when the subobject is not ready; a zero result
        // aborts the step through state 7.
        if (engine_func_0023a690(&obj->anim_158) == 0) {
            obj->state_0c = 7;
        }
        camp_func_00351040(obj);
    }

    // Steps are only serviced in state 3 or 6; everything else returns without
    // touching the object.
    if (obj->state_0c != 3 && obj->state_0c != 6) {
        return 0;
    }

    // State 1 cannot reach this point (it was filtered above), but the original
    // keeps the test because the transition block is shared with the sibling
    // step functions.
    if (obj->state_0c != 1) {
        if (obj->state_0c == 6) {
            nn_sdk_func_002c4244(&obj->sync_state_20);
        }
        engine_func_002c3aa8(obj);          // lock the step object
        obj->state_0c = 2;
        engine_func_002c3a24(obj);          // unlock
    }

    // Wait for another task to finish the step.  The original busy-waits with
    // AsdThread_Sleep(0x0007A120, 0), the same interval used by 0x00351040.
    while (obj->state_0c != 1 && obj->state_0c != 8 && obj->state_0c != 7) {
        AsdThread_Sleep(0x0007A120, 0);
    }

    for (s32 slot = 0; slot < 2; ++slot) {
        const s32 index = obj->slot_index_46c[slot];
        if (index < 0) {
            continue;
        }

        // Out-of-range indices leave the granularity at zero: the original
        // compares the signed limit first and then tests the computed entry
        // address itself against zero before reading entry+0x08.
        s32 granularity = 0;
        if (obj->entry_limit_2e8 > index) {
            const u32 entry_address = reinterpret_cast<u32>(obj)
                + static_cast<u32>(index) * sizeof(StepEntry34fc14)
                + 0x30Cu;
            if (entry_address != 0) {
                const u32 mode =
                    *reinterpret_cast<const u32*>(entry_address + 8u);
                granularity = (mode == 0u || mode == 1u) ? 2 : 1;
            }
        }

        // The current value comes from virtual slot +0x10 of the per-index
        // object; the frame count is the value truncated to a multiple of the
        // granularity with the signed divide helper.
        StepSlotObject34fc14* const target = obj->slot_object_2ec[index];
        u32 value;
        target->vtable_00->read_value_10(target, &value);

        const s32 quotient = static_cast<s32>(
            ui_func_002c615c(static_cast<s32>(value), granularity));
        const s32 frames = quotient * granularity;

        for (s32 frame = 0; frame < frames; ++frame) {
            // The index and the object pointer are reloaded on every iteration
            // because the advance call may update them.
            const s32 current = obj->slot_index_46c[slot];
            StepSlotObject34fc14* const current_target =
                obj->slot_object_2ec[current];
            current_target->vtable_00->advance_1c(current_target);
            ++obj->slot_counter_47c[slot];
        }
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x0037a8d8 (400 B): initializer for the engine object class whose first
// vftable is 0x00421774 (its virtual slots point into the 0x0037a5dc..0x0037b404
// family).  The object embeds an AsdFileObject-style base subobject at +0x14,
// set up through the 0x00420870 vtable-table entry: the table's vftable word is
// copied to +0x14 and the table's complete-object pointer is stored at
// `+0x14 + vftable[-0x30]` (the MSVC virtual-base offset also used by the
// AsdFile constructor, see src/engine/asd_file.cpp).
//
// ABI: r0 = object (returned), r1 = resource block, r2 -> +0x40, r3 -> +0x44,
// then the error callback and its argument as two stack words.  The original
// copies those two words with `vldmia`/`vstmia`.
// ---------------------------------------------------------------------------

// 0x00420870: {vftable = 0x004208B0, 0x003FF29C, 0x003FF29C, self = 0x004208B0}.
// Only the words read here are named; the vftable pointer is also the base for
// the `[-0x30]` virtual-base offset lookup.
struct VTableTableEntry37a8d8 {
    void* vftable_00;   // +0x00  copied to object+0x14
    u32 field_04;       // +0x04  not read here
    u32 field_08;       // +0x08  not read here
    void* self_0c;      // +0x0C  complete-object pointer
};
static_assert(offsetof(VTableTableEntry37a8d8, self_0c) == 0x0C);

// Resource block passed in r1.  0x002bb88c is handed `&handle_04` and treats it
// as {handle@0x00, outputs at +0x0C/+0x10}.
struct Resource37a8d8 {
    u32 field_00;       // +0x00
    u32 handle_04;      // +0x04  tagged handle read by 0x002bb88c
    u32 field_08;       // +0x08
    u32 field_0c;       // +0x0C  rewritten by 0x002bb88c
    u32 field_10;       // +0x10  rewritten by 0x002bb88c
    u32 field_14;       // +0x14
    s32 status_18;      // +0x18  status returned by 0x002bb88c
    u8  quiet_1c;       // +0x1C  nonzero suppresses the 0x002bbd10 report
};
static_assert(offsetof(Resource37a8d8, status_18) == 0x18);
static_assert(offsetof(Resource37a8d8, quiet_1c) == 0x1C);

using ErrorCallback37a8d8 = void (*)(u32 code, u32 arg);

struct EngineObject37a8d8 {
    void* vftable_00;                 // +0x00  0x00421774
    u8  byte_04;                      // +0x04  cleared
    u8  pad_05[0x07];                 // +0x05..+0x0B untouched
    u32 field_0c;                     // +0x0C  cleared
    u32 field_10;                     // +0x10  cleared
    void* base_vftable_14;            // +0x14  embedded AsdFileObject-style vfptr
    u32 base_18;                      // +0x18  cleared
    u32 base_1c;                      // +0x1C  cleared
    u32 base_20;                      // +0x20  cleared
    u32 base_24;                      // +0x24  cleared
    u32 base_28;                      // +0x28  cleared
    u32 status_2c;                    // +0x2C  0xE7E3FFFF initial status
    u32 field_30;                     // +0x30  untouched
    Resource37a8d8* resource_34;      // +0x34  r1
    u32 range_38;                     // +0x38  view start / low helper output
    u32 range_3c;                     // +0x3C  view length, cleared
    u32 field_40;                     // +0x40  r2
    u32 field_44;                     // +0x44  r3, or helper output when r3 == 0
    ErrorCallback37a8d8 callback_48;  // +0x48  first stack word
    u32 callback_arg_4c;              // +0x4C  second stack word
    u8  active_50;                    // +0x50  0 at entry, 1 on the success path
    u8  flag_51;                      // +0x51  cleared
    u8  initialized_52;               // +0x52  previous-state byte, cleared on success
};
static_assert(offsetof(EngineObject37a8d8, base_vftable_14) == 0x14);
static_assert(offsetof(EngineObject37a8d8, status_2c) == 0x2C);
static_assert(offsetof(EngineObject37a8d8, resource_34) == 0x34);
static_assert(offsetof(EngineObject37a8d8, range_38) == 0x38);
static_assert(offsetof(EngineObject37a8d8, field_40) == 0x40);
static_assert(offsetof(EngineObject37a8d8, callback_48) == 0x48);
static_assert(offsetof(EngineObject37a8d8, active_50) == 0x50);
static_assert(offsetof(EngineObject37a8d8, initialized_52) == 0x52);

extern "C" const VTableTableEntry37a8d8 g_AsdFileVTableTable;      // 0x00420870
// 0x002bb88c: queries `handle_block` (handle at +0x00) and copies the 8-byte
// result to handle_block+0x0C and *out_pair only when the status is >= 0.
extern "C" s32 engine_func_002bb88c(void* handle_block, u32* out_pair);
// 0x002bbd10: records a negative status together with the report site.
extern "C" void nn_sdk_func_002bbd10(s32 status, const void* site, u32 kind);
// 0x00235eec: sets the second word of the two-word range at `range`.
extern "C" void func_00235eec(void* range, s32 offset, s32 mode);
// 0x002b93f0: virtual release dispatch.  Only reachable from the
// statically-unreachable cleanup block described below.
extern "C" void engine_func_002b93f0(void* object);

// DECOMP_FUNC(0x0037a8d8, 400)
extern "C" EngineObject37a8d8* engine_func_0037a8d8(
    EngineObject37a8d8* self, Resource37a8d8* resource, u32 field_40,
    u32 field_44, ErrorCallback37a8d8 callback, u32 callback_arg) {
    u8* const bytes = reinterpret_cast<u8*>(self);

    // Header: +0x05..+0x0B and +0x30..+0x33 are deliberately not written.
    self->byte_04 = 0;
    self->field_0c = 0;
    self->vftable_00 = reinterpret_cast<void*>(0x00421774);
    self->field_10 = 0;
    self->base_18 = 0;
    self->base_1c = 0;
    self->base_20 = 0;
    self->base_24 = 0;
    self->base_28 = 0;

    // Embedded base subobject: copy the vftable, then apply the MSVC
    // virtual-base complete-object store.
    void* const base_vftable = g_AsdFileVTableTable.vftable_00;
    self->base_vftable_14 = base_vftable;
    const u32 virtual_base_offset = *reinterpret_cast<const u32*>(
        static_cast<const u8*>(base_vftable) - 0x30);
    *reinterpret_cast<void**>(bytes + 0x14 + virtual_base_offset) =
        g_AsdFileVTableTable.self_0c;

    self->status_2c = 0xE7E3FFFFu;
    self->resource_34 = resource;
    self->range_38 = 0;
    self->range_3c = 0;
    self->field_40 = field_40;
    self->field_44 = field_44;
    self->callback_48 = callback;
    self->callback_arg_4c = callback_arg;
    self->active_50 = 0;
    self->flag_51 = 0;

    // The original reads the previous-state byte here and tests it with a
    // compile-time-zero operand (the hard-wired zero in r8) and with +0x50,
    // which was just cleared.  The guarded release is therefore unreachable;
    // its shape (0x002b93f0 on `handle_04 & ~1`, then two clears) is kept in
    // source for documentation and folded away by the compiler.
    const u8 was_initialized = self->initialized_52;
    if (was_initialized != 0 && false && self->active_50 != 0) {
        const u32 tagged = self->resource_34->handle_04;
        if ((tagged & ~1u) != 0) {
            engine_func_002b93f0(reinterpret_cast<void*>(tagged & ~1u));
            self->resource_34->handle_04 = 0;
        }
        self->active_50 = 0;
    }

    // 0x002bb88c writes an 8-byte result pair; only the low word is used.
    // quiet_1c selects between "record the status" (negative status returns
    // through the error callback) and "report and continue".
    u32 result[2];
    if (resource->quiet_1c == 0) {
        // This path does not pre-clear the output pair; the helper leaves it
        // untouched when it reports a negative status.
        const s32 status = engine_func_002bb88c(&resource->handle_04, result);
        if (status < 0) {
            // The original passes the address of the failing call itself
            // (`mov r1, pc`) as the report site.
            nn_sdk_func_002bbd10(status, &&report_site, 1);
        report_site:
            (void)0;
        }
    } else {
        result[0] = 0;
        result[1] = 0;
        const s32 status = engine_func_002bb88c(&resource->handle_04, result);
        resource->status_18 = status;
        if (status < 0) {
            // Error callback: the code is re-read from the resource block and
            // the callback argument from +0x4C.  The load is performed even
            // when the callback is null.
            ErrorCallback37a8d8 const error_callback = self->callback_48;
            const u32 code = self->resource_34->status_18;
            if (error_callback != nullptr) {
                error_callback(code, self->callback_arg_4c);
            }
            return self;
        }
    }

    const u32 value = result[0];
    if (field_44 == 0) {
        self->field_44 = value;
    }
    self->range_38 = value;
    func_00235eec(&self->range_38, 0, 0);
    self->initialized_52 = 0;
    self->active_50 = 1;
    return self;
}

extern "C" u32 __h18_call_002f47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f47cc"); // 0x002f47cc
extern "C" u32 __h18_call_0021e680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021e680"); // 0x0021e680
extern "C" u32 __h18_call_0027f19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f19c"); // 0x0027f19c
// DECOMP_FUNC(0x001b48c0, 404)
extern "C" u32 __h18_lift_001b48c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b48c0");
extern "C" u32 __h18_lift_001b48c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1;
    r5 = r0;
    r1 = 0x448c20u;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x1u;
    r1 = _cfg_rd32(r1);
    r4 = r0;
    _cfg_wr8((r1 + 0x9u), r2);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = __h18_call_002f47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = 0x1000260u; }
    if (Z || (N != V)) { goto L_001b497c; }
L_001b48fc:;
    r0 = r4;
    r0 = __h18_call_0021e680(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b4968; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_001b4968; }
    r1 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_001b4968; }
    r3 = _cfg_rd16s((r0 + 0x2u));
    r1 = _cfg_rd16s((r0 + 0x4u));
    r2 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r3;
    s[1] = r1;
    s[2] = r2;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1000000u); }
    if (!Z) { r0 = (r0) + (0x260u); }
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = r7; }
    r0 = __h18_call_0027f19c(r0, r1, r2, r3);
L_001b4968:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002f47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001b48fc; }
L_001b497c:;
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x5u, N, Z, C, V); }
    if (!Z) { goto L_001b4a14; }
    r4 = 0x1000264u;
    s[17] = 0xc3c80000u;
    s[0] = 0x43a50000u;
    s[2] = 0x4525a000u;
    s[1] = s[17];
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027f19c(r0, r1, r2, r3);
    s[1] = s[17];
    s[0] = 0xc4bb8000u;
    s[2] = 0x452be000u;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027f19c(r0, r1, r2, r3);
    s[16] = 0x44c80000u;
    r1 = 0x1u;
    r4 = (r4) - (r1);
    s[0] = s[16]; s[1] = s[17];
    s[2] = 0x44610000u;
    r0 = r4;
    r0 = __h18_call_0027f19c(r0, r1, r2, r3);
    s[2] = s[16];
    s[1] = s[17];
    s[0] = 0xc592e000u;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027f19c(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x1u;
    s[0] = 0xc4480000u;
    s[1] = 0x0u;
    s[2] = 0xc5034000u;
    return __h18_call_0027f19c(r0, r1, r2, r3);
L_001b4a14:;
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


// DECOMP_FUNC(0x002aaa1c, 404)
extern "C" u32 __h18_lift_002aaa1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aaa1c");
extern "C" u32 __h18_lift_002aaa1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r8 = r1;
    r0 = 0x4652a0u;
    r2 = (((r8 >> 7u)) >= 32u ? 0u : ((r2) >> (((r8 >> 7u)) & 31u)));
    r1 = (r1) & ~(0x1u);
    r1 = (r1) + ((r2 << 1u));
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x8u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r1 = 0x4652a0u; }
    if (!C || Z) { _cfg_wr32(r1, r0); }
    if (!C || Z) { goto L_002aaba0; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_002aab98; }
L_002aaa64:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = (r0) + ((r7 << 2u));
    r0 = (r8) - (r7);
    r1 = _cfg_rd32(r5);
    r5 = (r5 + 0x4u);
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    if (C && !Z) { r0 = 0x80u; }
    _cfg_wr32(r4, r1);
    r4 = (r4 + 0x4u);
    r1 = 0xfff00000u;
    r6 = (r0) & ~(0x1u);
    _cfg_logic_f((r6) & (0xeu), N, Z);
    r0 = (r1) + ((r0 << 20u));
    r0 = (r0) | (r9);
    r0 = (r0) | (0xf0000u);
    _cfg_wr32(r4, r0);
    r4 = (r4 + 0x4u);
    if (Z) { goto L_002aaabc; }
L_002aaaa0:;
    r0 = _cfg_rd32(r5);
    r5 = (r5 + 0x4u);
    r6 = (r6) - (0x2u);
    _cfg_logic_f((r6) & (0xeu), N, Z);
    _cfg_wr32(r4, r0);
    r4 = (r4 + 0x4u);
    r1 = _cfg_rd32(r5);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r4, r1);
    r4 = (r4 + 0x4u);
    if (!Z) { goto L_002aaaa0; }
L_002aaabc:;
    (void)_cfg_add_f(r6, 0x80000001u, N, Z, C, V);
    if (C && !Z) { r10 = 0x10u; }
    if (!C || Z) { goto L_002aab28; }
L_002aaac8:;
    r0 = (r4) - (r5);
    r6 = (r6) - (0x10u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r10, _cfg_asr32(r0, 2u), N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_002aab00; }
    r2 = 0x40u;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_0014e584(r0, r1, r2, r3);
    r5 = (r5) + (0x40u);
    r4 = (r4) + (0x40u);
    goto L_002aab1c;
L_002aab00:;
    r1 = _cfg_rd32(r5);
    r5 = (r5 + 0x4u);
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    r4 = (r4 + 0x4u);
    r1 = _cfg_rd32(r5);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r4, r1);
    r4 = (r4 + 0x4u);
    if (N != V) { goto L_002aab00; }
L_002aab1c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002aaac8; }
    goto L_002aab8c;
L_002aab28:;
    r0 = (~(0xeu));
    r0 = (r0) - (r6);
    r3 = 0x0u;
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r12 = r3;
    r0 = (r0) + ((r1 >> 28u));
    r10 = _cfg_asr32(r10, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    r6 = (0x0u) - (r10);
    goto L_002aab80;
L_002aab4c:;
    r1 = (r5) + ((r3 << 2u));
    r0 = (r4) + ((r3 << 2u));
    r1 = (r1) - (0x4u);
    r2 = 0x8u;
    r0 = (r0) - (0x4u);
L_002aab60:;
    r11 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r11);
    r11 = _cfg_rd32((r1 + 0x8u));
    r1 = (r1 + 0x8u);
    _cfg_wr32((r0 + 0x8u), r11);
    r0 = (r0 + 0x8u);
    if (!Z) { goto L_002aab60; }
    r3 = (r3) + (0x10u);
    r12 = (r12) + (0x1u);
L_002aab80:;
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002aab4c; }
    r4 = (r4) - ((r10 << 6u));
L_002aab8c:;
    r7 = (r7) + (0x80u);
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    if (!C) { goto L_002aaa64; }
L_002aab98:;
    r0 = 0x4652a0u;
    _cfg_wr32(r0, r4);
L_002aaba0:;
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

// DECOMP_FUNC(0x0033574c, 404)
extern "C" u32 __h18_lift_0033574c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033574c");
extern "C" u32 __h18_lift_0033574c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0x84u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_00335774; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
L_00335774:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335788; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_00335788:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    r6 = 0x0u;
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003357b0; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
L_003357b0:;
    r7 = 0x433158u;
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x444u), r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    if (Z) { goto L_0033583c; }
    r1 = _cfg_rd16s((r0 + 0x6u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r5 = (r0) + (0x48u);
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400490u;
    r2 = r5;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = sp;
    /* nop/hint */
    r0 = __h18_call_00240420(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00335828; }
    r1 = 0x4004a0u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00335828:;
    r1 = sp;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
L_00335834:;
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0033583c:;
    r0 = _cfg_rd16((r0 + 0x2u));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r6 = (r0) + (0x8au);
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400490u;
    r2 = r6;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = sp;
    /* nop/hint */
    r0 = __h18_call_00240420(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00335894; }
    r1 = 0x4004a0u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00335894:;
    r1 = sp;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_00386144(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00335834; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr32((r1 + 0x444u), r0);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// Direct calls made by 0x0038B75C.
extern "C" void engine_func_00361710(void* object);                       // 0x00361710
extern "C" void crt_func_00100c74(u16* dst, const u16* src, u32 count);   // 0x00100C74 (Thumb)
extern "C" s32 func_003617ec(void* object, u32 arg1, u32 arg2);           // 0x003617EC
extern "C" void camp_func_001472a8(u32 value);                            // 0x001472A8
extern "C" u32 func_003619cc();                                           // 0x003619CC
extern "C" u32 func_003619fc();                                           // 0x003619FC
extern "C" __attribute__((pcs("aapcs"))) u32
engine_func_00361888(u8* out_byte, void* object, u32 base, u32 size,
                     f32 value, u32 arg5, u32 arg6, u32 arg7, u32 arg8);  // 0x00361888
extern "C" s32 func_0035a614(void* dst, u32* inout1, const u16* text,
                             u32* inout2);                                // 0x0035A614
extern "C" void engine_func_002bce48(u32 result);                         // 0x002BCE48
extern "C" void engine_func_002c3b48(void* dst, u32 size);                // 0x002C3B48

// Stack object built by 0x00361710.  Fields are named after their ARM offsets;
// the constructor writes up to +0x354, so the whole extent is retained.
struct EngineFunc0038b75cObject {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u16 field_20;
    u16 field_22;
    u16 field_24;
    u8  pad_26[0x66];
    u32 field_8c;
    u16 text_90[0x41];
    u8  byte_112;
    u8  byte_113;
    u8  byte_114;
    u8  byte_115;
    u8  byte_116;
    u8  byte_117;
    u8  byte_118;
    u8  byte_119;
    u8  byte_11a;
    u8  byte_11b;
    u8  byte_11c;
    u8  byte_11d;
    u8  pad_11e[2];
    u32 field_120;
    u32 field_124;
    u32 field_128;
    u32 field_12c;
    u32 field_130;
    u16 field_134;
    u16 pad_136;
    u32 field_138;
    u32 field_13c;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u16 pad_14a;
    u32 field_14c;
    u8  field_150[0x202];
    u8  pad_352[2];
    u8  byte_354;
    u8  pad_355[3];
};
static_assert(sizeof(EngineFunc0038b75cObject) == 0x358);

// DECOMP_FUNC(0x0038b75c, 404)
extern "C" __attribute__((pcs("aapcs"))) u32
engine_func_0038b75c([[maybe_unused]] void* context, u8* buffer,
                     const u16* name, u32 buffer_size, u32 flag_a,
                     u32 flag_b, f32 value) {
    alignas(8) EngineFunc0038b75cObject object;
    engine_func_00361710(&object);

    // Field block issued between the constructor and the name copy.
    object.field_00 = 1;
    object.field_08 = 4;
    if (flag_a != 0) {
        object.field_0c = 1;
    }
    if (flag_b != 0) {
        object.field_14 |= 1;
    }
    object.field_20 = static_cast<u16>(buffer_size);
    object.byte_113 = 0;
    object.byte_114 = 1;
    object.byte_115 = 0;

    crt_func_00100c74(object.text_90, name, 0x41);

    const s32 size = func_003617ec(&object, 0, 0);

    camp_func_001472a8(static_cast<u32>(size));
    func_003619cc();
    func_003619fc();

    // __bss_start__; the byte store and the u16 lookup table below live in BSS.
    constexpr u32 kBssBase = 0x00477000;
    *reinterpret_cast<volatile u8*>(kBssBase + 0xFFF) = 0;

    u8 result_byte = 0;
    if (engine_func_00361888(&result_byte, &object, kBssBase,
                             static_cast<u32>(size), value, 0, 0, 0, 0) == 0) {
        return 0;
    }
    if (object.field_138 != 2) {
        return 0;
    }

    u32 inout_a = 0xFFFFFFFFu;
    u32 inout_b = 0;
    const u32 index = object.field_144;
    const u16* entry = reinterpret_cast<const u16*>(kBssBase + index * 2);

    if (func_0035a614(nullptr, &inout_b, entry, &inout_a) < 0) {
        engine_func_002bce48(1);
    }

    engine_func_002c3b48(buffer, buffer_size);

    if (func_0035a614(buffer, &inout_b, entry, &inout_a) < 0) {
        engine_func_002bce48(1);
    }

    return 1;
}

// Direct calls made by 0x0015d944.
extern "C" void* engine_func_002bd48c(u32 id, void* factory, void* owner); // 0x002bd48c
extern "C" void* engine_func_002bb270();                                   // 0x002bb270
extern "C" u32 engine_func_0015e590(void* manager, u32 id);                // 0x0015e590
extern "C" void engine_func_002bd620(void* entry);                         // 0x002bd620

namespace {

// Factory callbacks handed to 0x002BD48C.  The single-slot form initialises
// an object differently from the multi-slot form, so the two addresses are
// kept distinct.  They are only passed as data here, never called.
constexpr u32 kSingleSlotFactory = 0x0015e458;
constexpr u32 kMultiSlotFactory = 0x0015e4a8;

// Fields touched by this function.  The two leading words are the entries
// written by the creation loop; +0x08 is the entry count, +0x0C a caller word
// and +0x10 a float value copied from the fifth (stack) argument.
struct EngineSlotSet {
    void* slots_00[2];
    s32 count_08;
    u32 value_0c;
    f32 value_10;
    u8 flag_14;
    u8 unknown_15;
    u8 flag_16;
    u8 flag_17;
    u8 flag_18;
    u8 unknown_19;
    u8 active_1a;
    u8 failed_1b;
    u32 word_1c;
    u16 half_20;
    u8 flag_22;
    u8 pad_23;
    f32 value_24;
    f32 value_28;
    u8 flag_2c;
    u8 flag_2d;
    u8 pad_2e[2];
    f32 value_30;
    f32 value_34;
    f32 value_38;
    f32 value_3c;
    u32 pad_40;
    f32 value_44;
    f32 value_48;
    f32 value_4c;
};

static_assert(offsetof(EngineSlotSet, count_08) == 0x08);
static_assert(offsetof(EngineSlotSet, value_0c) == 0x0c);
static_assert(offsetof(EngineSlotSet, value_10) == 0x10);
static_assert(offsetof(EngineSlotSet, flag_14) == 0x14);
static_assert(offsetof(EngineSlotSet, flag_16) == 0x16);
static_assert(offsetof(EngineSlotSet, flag_17) == 0x17);
static_assert(offsetof(EngineSlotSet, flag_18) == 0x18);
static_assert(offsetof(EngineSlotSet, active_1a) == 0x1a);
static_assert(offsetof(EngineSlotSet, failed_1b) == 0x1b);
static_assert(offsetof(EngineSlotSet, word_1c) == 0x1c);
static_assert(offsetof(EngineSlotSet, half_20) == 0x20);
static_assert(offsetof(EngineSlotSet, flag_22) == 0x22);
static_assert(offsetof(EngineSlotSet, value_24) == 0x24);
static_assert(offsetof(EngineSlotSet, value_28) == 0x28);
static_assert(offsetof(EngineSlotSet, flag_2c) == 0x2c);
static_assert(offsetof(EngineSlotSet, flag_2d) == 0x2d);
static_assert(offsetof(EngineSlotSet, value_30) == 0x30);
static_assert(offsetof(EngineSlotSet, value_34) == 0x34);
static_assert(offsetof(EngineSlotSet, value_38) == 0x38);
static_assert(offsetof(EngineSlotSet, value_3c) == 0x3c);
static_assert(offsetof(EngineSlotSet, value_44) == 0x44);
static_assert(offsetof(EngineSlotSet, value_48) == 0x48);
static_assert(offsetof(EngineSlotSet, value_4c) == 0x4c);

}  // namespace

// DECOMP_FUNC(0x0015d944, 408)
//
// Initialises a one- or two-slot engine object set and fills it with entries
// created through 0x002BD48C:
//   * the requested count is clamped to [1, 2] with a signed comparison;
//   * the id is unsigned-saturated to 15 bits (negative -> 0, >= 0x8000 ->
//     0x7FFF), matching the `usat r11, #15, r2` instruction;
//   * count == 1 creates one entry with the single-slot factory and stores it
//     at +0x00; count == 2 creates up to two entries with the multi-slot
//     factory and stores them at +0x00/+0x04;
//   * a null creation is retried while 0x002BB270/0x0015E590 report that an
//     object with the same id already exists; otherwise +0x1B records the
//     failure and the partial set is released through 0x002BD620.
// The success path initialises the remaining flag/float block (+0x14 through
// +0x4C) plus +0x0C/+0x10 and returns 1; every failure path returns 0.  The
// fifth argument is the bit pattern of a float passed in the first stack slot
// by the soft-float callers.
extern "C" u32 engine_func_0015d944(void* self_pointer, s32 requested_count,
                                    s32 raw_id, u32 arg_0c,
                                    u32 stack_float_bits) {
    auto* const self = static_cast<EngineSlotSet*>(self_pointer);

    s32 count = requested_count;
    if (count > 2) {
        count = 2;
    } else if (count < 1) {
        count = 1;
    }

    u32 id;
    if (raw_id < 0) {
        id = 0;
    } else if (raw_id > 0x7FFF) {
        id = 0x7FFF;
    } else {
        id = static_cast<u32>(raw_id);
    }

    self->active_1a = 1;
    self->count_08 = 0;
    self->failed_1b = 0;

    if (count == 1) {
        void* const entry = engine_func_002bd48c(
            id, reinterpret_cast<void*>(kSingleSlotFactory), self);
        if (entry == nullptr) {
            return 0;
        }
        self->slots_00[0] = entry;
        self->count_08 = 1;
    } else {
        s32 index = 0;
        while (index < count) {
            void* const entry = engine_func_002bd48c(
                id, reinterpret_cast<void*>(kMultiSlotFactory), self);
            if (entry == nullptr) {
                // A pre-existing object with this id makes the creation retry
                // the same slot rather than counting a failure.
                if (engine_func_0015e590(engine_func_002bb270(), id) != 0) {
                    continue;
                }
                self->failed_1b = 1;
            }
            self->slots_00[index] = entry;
            self->count_08 = self->count_08 + 1;
            ++index;
        }

        if (self->failed_1b != 0) {
            for (s32 slot = 0; slot < self->count_08; ++slot) {
                void* const entry = self->slots_00[slot];
                if (entry != nullptr) {
                    engine_func_002bd620(entry);
                }
            }
            return 0;
        }
    }

    self->active_1a = 0;
    self->half_20 = 0;
    self->flag_17 = 0;
    self->flag_18 = 0;
    self->value_24 = 1.0f;
    self->flag_16 = 0;
    self->word_1c = 0;
    self->value_38 = 1.0f;
    self->flag_22 = 0;
    self->value_3c = 0.0f;
    self->value_30 = 0.0f;
    self->value_34 = 0.0f;
    self->value_44 = 1.0f;
    self->value_0c = arg_0c;
    self->value_10 = __builtin_bit_cast(f32, stack_float_bits);
    self->value_48 = 0.0f;
    self->value_4c = 0.0f;
    self->value_28 = 1.0f;
    self->flag_2c = 0;
    self->flag_2d = 0;
    self->flag_14 = 1;
    return 1;
}

// Direct calls made by 0x00195424.
extern "C" u32 func_00360f48(f32 y, f32 x);                       // 0x00360f48
extern "C" u64 ui_func_002c615c(s32 numerator, s32 denominator);  // 0x002c615c

namespace {

f32 LoadF32(const u8* self, u32 offset) {
    return *reinterpret_cast<const f32*>(self + offset);
}

void StoreS32(u8* self, u32 offset, s32 value) {
    *reinterpret_cast<s32*>(self + offset) = value;
}

// 0x002C615C is the signed integer divide/modulo helper (`__aeabi_idivmod`):
// the quotient is returned in r0 and the remainder in r1.  Only r0 is used.
s32 DivideQuotient(s32 numerator, s32 denominator) {
    return static_cast<s32>(ui_func_002c615c(numerator, denominator));
}

}  // namespace

// DECOMP_FUNC(0x00195424, 408)
//
// Heading updater for a UI object.  The state byte at +0x1D8 selects the work:
//   0        - nothing (r0 is left holding the state byte)
//   1        - derive the +0x0C angle, and the +0x04 angle when +0x130 bit 0
//              is set, from the signs of the +0x124/+0x120 angles and the
//              +0x128 offset divided by +0x34C
//   2        - derive a heading in whole degrees from the vector between the
//              +0x120/+0x124 pair and the +0x2D4/+0x2D8 pair
//   other    - nothing (r0 is left holding the state byte)
// `mirrored` (r1) negates the state-2 heading; the two callers at 0x001AA7DC
// and 0x001AAFF8 pass 0 and 1.  The original leaves an incidental value in r0
// on exit (the state byte, the flags byte, or one of the stored angles); both
// callers reload r0 immediately, but that value is reproduced here so the
// register-level differential is exact.
extern "C" s32 ui_func_00195424(u8* self, s32 mirrored) {
    const u8 state = self[0x1D8];

    if (state == 2) {
        // 0x00360F48 is the 16-bit-units atan2 (0x10000 is one full turn).
        // Removing the quarter-turn offset and scaling by 360/0x10000 yields
        // a whole-degree heading before the optional mirroring.
        const f32 delta_x = LoadF32(self, 0x120) - LoadF32(self, 0x2D4);
        const f32 delta_y = LoadF32(self, 0x124) - LoadF32(self, 0x2D8);
        const u32 angle = func_00360f48(delta_y, delta_x);
        const u32 turn = static_cast<u16>(angle - 0x4000u);
        const s32 degrees = static_cast<s32>((turn * 0x168u) >> 16);
        const s32 heading = mirrored != 0 ? -degrees : degrees;
        StoreS32(self, 0x0C, heading);
        return heading;
    }

    if (state != 1) {
        return state;
    }

    // State 1.  +0x124 (vertical) and +0x120 (horizontal) are compared with
    // `vcmpe.f32 ..., #0` followed by `ble`, so an unordered (NaN) result takes
    // the same less-or-equal arm as a negative value.
    const f32 field_124 = LoadF32(self, 0x124);
    const f32 field_120 = LoadF32(self, 0x120);

    s32 step;
    if (field_124 > 0.0f) {
        const s32 divisor = static_cast<s32>(LoadF32(self, 0x34C));
        step = DivideQuotient(field_120 > 0.0f ? 90 : -90, divisor);
    } else {
        const s32 divisor = static_cast<s32>(LoadF32(self, 0x34C));
        step = field_120 > 0.0f
            ? DivideQuotient(90, divisor) + 90
            : DivideQuotient(-90, divisor) - 90;
    }
    StoreS32(self, 0x0C, step);

    // The +0x04 heading is only updated when bit 0 of the flag byte is set.
    const u8 flags = self[0x130];
    if ((flags & 1u) == 0) {
        return flags;
    }

    s32 second;
    if (field_124 > 0.0f) {
        // `mvngt`/`movle`: positive +0x128 selects -90, otherwise +90.
        const s32 numerator = LoadF32(self, 0x128) > 0.0f ? -90 : 90;
        second = DivideQuotient(numerator,
                                static_cast<s32>(LoadF32(self, 0x34C)));
    } else if (LoadF32(self, 0x128) > 0.0f) {
        second = DivideQuotient(-90, static_cast<s32>(LoadF32(self, 0x34C))) - 90;
    } else {
        second = DivideQuotient(90, static_cast<s32>(LoadF32(self, 0x34C))) + 90;
    }
    StoreS32(self, 0x04, second);
    return second;
}

// 0x00230ae8: touch-region selection for the shop list cursor.
//
// Argument 0 is the touch-region list (+0x18 holds `count` signed 16-bit
// region handles).  Argument 1 is the shop work block whose byte at +0x00
// selects one of two cursor layouts and whose +0x10 sub-object is handed to
// the cursor helpers.  Every registered handle is polled with the UI touch
// helper; states 1/2 mark the list active and states 6 mark a release, both
// recording the handle index in the signed halfword at +0x14.  Only an active
// list updates the selected cursor row, and a row beyond the +0x08 limit is
// rejected.  The original tail-branches into the type-1 setter (0x00299558)
// and returns its first argument in r0 on every non-early exit.
extern "C" s32 ui_func_0029d8fc(s16 handle);                        // 0x0029d8fc
extern "C" s32 camp_func_0029f260(void* cursor);                    // 0x0029f260
extern "C" s32 camp_func_0029ebdc(void* cursor);                    // 0x0029ebdc
extern "C" void* shop_func_00240ea4(const u8* cursor);              // 0x00240ea4
extern "C" void* camp_func_0029e3bc(const u8* cursor);              // 0x0029e3bc
extern "C" void script_vm_func_00299000(void* cursor, s32 value);   // 0x00299000
extern "C" void camp_func_0029d8c0(void* cursor, s32 value);        // 0x0029d8c0
extern "C" void shop_func_0022a60c(void* cursor, s32 value);        // 0x0022a60c
extern "C" s32 engine_func_00299558(void* cursor, s32 value);       // 0x00299558
extern "C" void script_vm_func_002b91c4(void* object);              // 0x002b91c4

namespace {

struct ShopTouchRegionList {
    u32 unknown_00;        // not accessed by this function
    s32 region_04;         // -1: not registered, skip the update
    s32 region_08;         // -1: not registered, skip the update
    s32 region_count_0c;   // -1: not registered; otherwise signed handle count
    u8  debug_flags_10;    // non-zero enables the 0x0100016C registration check
    u8  touch_active_11;   // set by state 1/2, cleared by state 6 or at entry
    u8  touch_release_12;  // set by state 6, cleared at entry
    u8  pad_13;
    s16 active_index_14;   // index stored as a signed halfword
    u16 pad_16;
    s16 handles_18[1];     // region_count_0c signed region handles
};

struct ShopListCursorHost {
    u8  cursor_kind_00;    // 0: 0x299000/0x29D8C0; 1: 0x22A60C/0x299558
    u8  pad_01[7];
    s32 visible_limit_08;  // signed count compared with cursor position + index
    u32 pad_0c;
    u8  cursor_10[1];      // opaque cursor object (helpers read up to +0x62)
};

static_assert(offsetof(ShopTouchRegionList, region_04) == 0x04);
static_assert(offsetof(ShopTouchRegionList, region_08) == 0x08);
static_assert(offsetof(ShopTouchRegionList, region_count_0c) == 0x0C);
static_assert(offsetof(ShopTouchRegionList, debug_flags_10) == 0x10);
static_assert(offsetof(ShopTouchRegionList, touch_active_11) == 0x11);
static_assert(offsetof(ShopTouchRegionList, touch_release_12) == 0x12);
static_assert(offsetof(ShopTouchRegionList, active_index_14) == 0x14);
static_assert(offsetof(ShopTouchRegionList, handles_18) == 0x18);
static_assert(offsetof(ShopListCursorHost, visible_limit_08) == 0x08);
static_assert(offsetof(ShopListCursorHost, cursor_10) == 0x10);

// The original reloads the 32-bit value after every helper call, so the
// signed conversions below stay explicit instead of being cached.
inline s32 WrappingAdd32(s32 left, s32 right) {
    return static_cast<s32>(static_cast<u32>(left) + static_cast<u32>(right));
}

inline u32 PointerWord(const void* pointer) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(pointer));
}

}  // namespace

extern "C" s32 shop_func_00230ae8(void* self_pointer, void* host_pointer) {
    auto* const self = static_cast<ShopTouchRegionList*>(self_pointer);
    auto* const host = static_cast<ShopListCursorHost*>(host_pointer);
    u8* const cursor = host->cursor_10;

    // 0x230B00..0x230B14: any of the three registered-region ids being -1
    // skips the reset/scan block but still reaches the +0x11 state check, so
    // the previously stored touch state is reused as-is.
    const bool registered = self->region_04 != -1 &&
                            self->region_08 != -1 &&
                            self->region_count_0c != -1;
    if (registered) {
        self->active_index_14 = static_cast<s16>(-1);
        self->touch_active_11 = 0;
        self->touch_release_12 = 0;

        const s32 count = self->region_count_0c;
        if (count > 0) {
            s32 index = 0;
            do {
                // 0x230B38..0x230B3C: signed halfword handle at +0x18 + index*2.
                const s32 state = ui_func_0029d8fc(self->handles_18[index]);
                if (state == 1 || state == 2) {
                    self->touch_active_11 = 1;
                    self->active_index_14 = static_cast<s16>(index);
                }
                if (state == 6) {
                    self->touch_active_11 = 0;
                    self->touch_release_12 = 1;
                    self->active_index_14 = static_cast<s16>(index);
                }
                ++index;
            } while (self->region_count_0c > index);
        }
    }

    // 0x230B78: the byte load is also the r0 value of this exit.
    if (self->touch_active_11 == 0) {
        return 0;
    }

    const s32 selected = self->active_index_14;

    // 0x230B84..0x230BA4: cursor position plus the selected index, then the
    // signed limit test `[+0x08] <= position + index`.
    s32 cursor_position;
    if (host->cursor_kind_00 == 1) {
        cursor_position = camp_func_0029ebdc(cursor);
    } else {
        cursor_position = camp_func_0029f260(cursor);
    }
    const s32 visible_end = WrappingAdd32(cursor_position, selected);
    if (host->visible_limit_08 <= visible_end) {
        // The sum is still in r0 on this exit.
        return visible_end;
    }

    // 0x230BAC..0x230BC0: object lookup for the debug registration check.
    void* cursor_object;
    if (host->cursor_kind_00 == 1) {
        cursor_object = shop_func_00240ea4(cursor);
    } else {
        cursor_object = camp_func_0029e3bc(cursor);
    }

    // 0x230BC0..0x230BD0: `cmpne r0, r5` compares the full 32-bit pointer
    // value with the sign-extended selected index.
    if (self->debug_flags_10 != 0 &&
        PointerWord(cursor_object) != static_cast<u32>(selected)) {
        script_vm_func_002b91c4(reinterpret_cast<void*>(0x0100016Cu));
    }

    // 0x230BD4..0x230C34: the same getter is used a third time.
    s32 cursor_value;
    if (host->cursor_kind_00 == 1) {
        cursor_value = camp_func_0029ebdc(cursor);
    } else {
        cursor_value = camp_func_0029f260(cursor);
    }

    // 0x230BE8..0x230C4C: kind 0 stores the position through the +0x24 and
    // +0x20 setters, then falls through to the kind-byte reload at 0x230C50.
    if (host->cursor_kind_00 == 0) {
        script_vm_func_00299000(cursor, cursor_value);
        camp_func_0029d8c0(cursor, selected);
    }

    // 0x230C50..0x230C74: kind 1 stores through 0x22A60C, then tail-branches
    // into 0x299558.  That setter returns r0 unchanged (the cursor pointer).
    if (host->cursor_kind_00 == 1) {
        shop_func_0022a60c(cursor, cursor_value);
        return engine_func_00299558(cursor, selected);
    }

    // Any other kind reloads the selector byte at 0x230C50 and exits with it.
    return host->cursor_kind_00;
}

// Direct calls made by 0x00296390.
extern "C" void script_vm_func_002bf9e8(u32 id);   // 0x002bf9e8
extern "C" s32 ui_func_002bf9f0(void* object);     // 0x002bf9f0

// DECOMP_FUNC(0x00296390, 408)
//
// Runs four passes over the six 140-byte slots of a script-VM work block.
// The slot index is scaled exactly as in the original: `rsb`/`add` produce
// 35*i and the final `lsl #2` turns that into a 140-byte stride.
//
//   1. For i = 0..5: slot 0 is always visited; every later slot is visited
//      only when its signed byte at +0x2D82 is non-zero.  Each visited slot
//      passes `slot + 0x2D84` to 0x002BF9F0.
//   2. For i = 0..5: a slot whose signed byte at +0x2E0E is zero is skipped.
//      Otherwise, when the per-index word at +0x3618 is non-zero and the
//      per-index latch byte at +0x3648 is still zero, the fixed id
//      0x01000174 is forwarded to 0x002BF9E8 and the latch is set to 1.
//      Every non-skipped slot then passes `slot + 0x3158` to 0x002BF9F0.
//   3. For i = 0..5: the result is 1 only when the signed bytes at +0x2E0E
//      and +0x31E2 are non-zero for all six slots; the first zero stops the
//      scan and makes the result 0.
//   4. For i = 0..5: when the signed halfword at +0x31B6 is >= 14, the
//      per-index word at +0x3548 is incremented and reset to zero when the
//      incremented value is signed-greater-or-equal to 0x10000.  This pass
//      always runs, including the failure return of pass 3.
extern "C" s32 script_vm_func_00296390(void* self_pointer) {
    u8* const self = static_cast<u8*>(self_pointer);
    constexpr u32 kSlotStride = 140;  // 35 * 4
    constexpr s32 kSlotCount = 6;

    // Pass 1: reset/update sub-objects.  Slot 0 is unconditional.
    for (s32 index = 0; index < kSlotCount; ++index) {
        u8* const slot = self + static_cast<u32>(index) * kSlotStride;
        if (index != 0 &&
            *reinterpret_cast<const s8*>(slot + 0x2D82) == 0) {
            continue;
        }
        ui_func_002bf9f0(slot + 0x2D84);
    }

    // Pass 2: kick sub-objects that are already switched on.
    for (s32 index = 0; index < kSlotCount; ++index) {
        u8* const slot = self + static_cast<u32>(index) * kSlotStride;
        if (*reinterpret_cast<const s8*>(slot + 0x2E0E) == 0) {
            continue;
        }
        if (*reinterpret_cast<const u32*>(
                self + 0x3618 + static_cast<u32>(index) * 4u) != 0) {
            u8* const latch = self + 0x3648 + static_cast<u32>(index);
            if (*latch == 0) {
                script_vm_func_002bf9e8(0x01000174u);
                *latch = 1;
            }
        }
        ui_func_002bf9f0(slot + 0x3158);
    }

    // Pass 3: all six slots must have both gate bytes set.
    s32 ready = 1;
    for (s32 index = 0; index < kSlotCount; ++index) {
        u8* const slot = self + static_cast<u32>(index) * kSlotStride;
        if (*reinterpret_cast<const s8*>(slot + 0x2E0E) == 0 ||
            *reinterpret_cast<const s8*>(slot + 0x31E2) == 0) {
            ready = 0;
            break;
        }
    }

    // Pass 4: advance the per-slot counters whose signed halfword is >= 14.
    for (s32 index = 0; index < kSlotCount; ++index) {
        u8* const slot = self + static_cast<u32>(index) * kSlotStride;
        if (*reinterpret_cast<const s16*>(slot + 0x31B6) < 14) {
            continue;
        }
        u32* const counter = reinterpret_cast<u32*>(
            self + 0x3548 + static_cast<u32>(index) * 4u);
        const u32 next = *counter + 1u;
        *counter = next;
        if (static_cast<s32>(next) >= 0x10000) {
            *counter = 0;
        }
    }

    return ready;
}

// DECOMP_FUNC(0x0038d26c, 412)
extern "C" u32 __h18_lift_0038d26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038d26c");
extern "C" u32 __h18_lift_0038d26c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = 0x1u;
    r4 = r1;
    _cfg_wr8(r0, r7);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r6);
    r5 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d2f0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038d360; }
    r0 = (r0) + (0x88u);
    r0 = __h18_call_00234a3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d360; }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { _cfg_wr8(r5, r6); }
    if (!Z) { goto L_0038d380; }
    goto L_0038d368;
L_0038d2f0:;
    _cfg_wr32((r4 + 0x4u), r7);
    r0 = (r0) + (0x88u);
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f7150u;
    r3 = 0x11u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f7238u;
    r2 = 0x38cdf4u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f71f4u;
    _cfg_wr32((sp + 0x1cu), r4);
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r6);
    r1 = (r1) + (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (Z) { goto L_0038d360; }
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0038d360:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038d368:;
    r0 = (r4) + (0xcu);
    r3 = (r5) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x64u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8(r5, r1);
L_0038d380:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x4u), r0);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038e2e4, 412)
extern "C" u32 __h18_lift_0038e2e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038e2e4");
extern "C" u32 __h18_lift_0038e2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = 0x1u;
    r4 = r1;
    _cfg_wr8(r0, r7);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r6);
    r5 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038e368; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038e3d8; }
    r0 = (r0) + (0x88u);
    r0 = __h18_call_00234a3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038e3d8; }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { _cfg_wr8(r5, r6); }
    if (!Z) { goto L_0038e3f8; }
    goto L_0038e3e0;
L_0038e368:;
    _cfg_wr32((r4 + 0x4u), r7);
    r0 = (r0) + (0x88u);
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x3f7160u;
    r3 = 0x11u;
    r12 = (~(0x1u));
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x3f723cu;
    r2 = 0x38de60u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x3f7200u;
    _cfg_wr32((sp + 0x1cu), r4);
    r4 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r6);
    r1 = (r1) + (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (Z) { goto L_0038e3d8; }
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0038e3d8:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0038e3e0:;
    r0 = (r4) + (0xcu);
    r3 = (r5) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x64u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8(r5, r1);
L_0038e3f8:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x4u), r0);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b01bc, 412)
extern "C" u32 __h18_lift_003b01bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b01bc");
extern "C" u32 __h18_lift_003b01bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    r4 = r0;
    r5 = r2;
    r9 = 0x0u;
    r6 = 0x422124u;
    r7 = (~(0x0u));
    r10 = 0x1u;
    r11 = 0x2u;
    r8 = 0x6u;
    if (Z) { goto L_003b0288; }
    if (N == V) { goto L_003b0200; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003b0218; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003b0210; }
    goto L_003b0250;
L_003b0200:;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_003b02d0; }
    (void)_cfg_sub_f(r1, 0x100000u, N, Z, C, V);
    if (Z) { goto L_003b0310; }
L_003b0210:;
    r0 = 0x0u;
L_003b0214:;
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
L_003b0218:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x34u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0214; }
    r1 = _cfg_rd32(r4);
    r2 = (r0) + (0xcu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = 0xcu;
    _cfg_wr32((r0 + 0x8u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r10);
    }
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
L_003b0250:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x24u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0214; }
    r1 = _cfg_rd32(r4);
    r2 = (r0) + (0xcu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = 0x422100u;
    _cfg_wr32((r0 + 0x8u), r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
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
L_003b0288:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x3cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0214; }
    r1 = _cfg_rd32(r4);
    r3 = (r0) + (0xcu);
    r2 = 0x3u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = 0xdu;
    r3 = 0x42216cu;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r3);
    { u32 _a = (r0 + 0x34u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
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
L_003b02d0:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x1cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0214; }
    r1 = _cfg_rd32(r4);
    r2 = (r0) + (0xcu);
    r3 = (r0) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = 0x4u;
    r2 = 0x422148u;
    _cfg_wr32(r0, r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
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
L_003b0310:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r1 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0214; }
    r2 = 0x4221b4u;
    r1 = 0x14u;
    r3 = 0x100000u;
    _cfg_wr32((r0 + 0x8u), r1);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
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

// DECOMP_FUNC(0x003e4508, 412)
extern "C" u32 __h18_lift_003e4508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e4508");
extern "C" u32 __h18_lift_003e4508(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r1;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[21] = s[0];
    sp = (sp) - (0x14u);
    r0 = s[21];
    r1 = (r0) + (0x40000000u);
    r1 = _cfg_add_f(r1, 0x800000u, N, Z, C, V);
    if (Z) { goto L_003e465c; }
    r1 = r2;
    r2 = _cfg_rd32((r2 + 0x3cu));
    r0 = 0x40000000u;
    r5 = (r4) + (0x14u);
    r0 = (r0) & ~(r2); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4668; }
    r0 = sp;
    r0 = __h18_call_00360cd8(r0, r1, r2, r3);
L_003e454c:;
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = 0x10u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4680; }
    s[0] = _cfg_rd32(r5);
    s[1] = 0x0u;
    s[20] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    { u32 _b = r4;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32(r5, s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[16] = s[1]; }
    if (Z) { goto L_003e4588; }
    s[16] = _cfg_u32(_cfg_f32(s[21]) / _cfg_f32(s[0]));
L_003e4588:;
    s[0] = _cfg_rd32(sp);
    r0 = (sp) + (0x4u);
    s[22] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    }
    s[21] = s[22];
    r1 = 0x3f7fff58u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[19]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[20]) * _cfg_f32(s[4])));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    if (!C) { s[21] = 0xbf800000u; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[16])); }
    if (!Z && (N == V)) { s[22] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[16])); }
    if (!Z && (N == V)) { goto L_003e4608; }
    r0 = __h18_call_002885d4(r0, r1, r2, r3);
    s[23] = s[0];
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[24] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[22] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[23]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
L_003e4608:;
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[22]));
    s[3] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[22]));
    s[4] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[22]));
    { u32 _b = sp;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    s[8] = _cfg_rd32(_b + 12u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[5])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[7])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
L_003e462c:;
    r1 = r4;
    _cfg_wr32((r4 + 0x8u), s[1]);
    _cfg_wr32((r4 + 0x10u), s[4]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x3cu), r0);
L_003e465c:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003e4668:;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x10u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    goto L_003e454c;
L_003e4680:;
    _cfg_wr32(r5, s[21]);
    s[1] = _cfg_rd32((sp + 0x8u));
    s[4] = _cfg_rd32((sp + 0xcu));
    { u32 _b = sp;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    goto L_003e462c;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00238990, 416)
extern "C" u32 __h18_lift_00238990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238990");
extern "C" u32 __h18_lift_00238990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = r0;
    r9 = 0x0u;
    r5 = r2;
    r1 = _cfg_rd32((r0 + 0x4u));
    r10 = 0xffffu;
    r8 = r9;
    r11 = (r2) + (0x1u);
    goto L_00238ad8;
L_002389b8:;
    r2 = _cfg_rd16((r0 + 0x8u));
    r7 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r5, r7, N, Z, C, V); }
    if (!C || Z) { goto L_00238a80; }
    (void)_cfg_sub_f(r6, r2, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r7, r5, N, Z, C, V); }
    if (C && !Z) { goto L_00238a04; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x4u), r7);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r2, r1);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r1 = r7;
    /* nop/hint */
    goto L_00238ad8;
L_00238a04:;
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r6, r7, N, Z, C, V); }
    if (!C || Z) { goto L_00238a24; }
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    if (Z) { goto L_00238a30; }
    r3 = (r7) + (0x1u);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (!Z) { goto L_00238a30; }
L_00238a24:;
    r9 = 0x1u;
    _cfg_wr16((r0 + 0xau), r5);
    goto L_00238ad4;
L_00238a30:;
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!C || Z) { (void)_cfg_sub_f(r5, r7, N, Z, C, V); }
    if (!C || Z) { goto L_00238a4c; }
    (void)_cfg_sub_f(r5, r10, N, Z, C, V);
    if (Z) { goto L_00238a88; }
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (!Z) { goto L_00238a88; }
L_00238a4c:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0x8u), r6); }
    if (Z) { goto L_00238a80; }
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x4u), r5);
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr16((r0 + 0xau), r7);
L_00238a80:;
    r0 = 0x1u;
L_00238a84:;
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
L_00238a88:;
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (C) { goto L_00238ad4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00238a80; }
    r7 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_00238ac8; }
    r1 = _cfg_rd32(r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_00238ac8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238a84; }
    goto L_00238b20;
L_00238ad4:;
    r1 = _cfg_rd32((r0 + 0x4u));
L_00238ad8:;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r0 = r1;
    if (!Z) { goto L_002389b8; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00238a80; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_00238b18; }
    r1 = _cfg_rd32(r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_00238b18:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238a84; }
L_00238b20:;
    _cfg_wr16((r0 + 0x8u), r6);
    _cfg_wr16((r0 + 0xau), r5);
    goto L_00238a80;
    return r0;
}

// DECOMP_FUNC(0x002ad8f8, 416)
extern "C" u32 __h18_lift_002ad8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad8f8");
extern "C" u32 __h18_lift_002ad8f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r0;
    r2 = 0x7cfc8400u;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x0u;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r2 = 0x395fu;
    r1 = (r1) + (r2) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0xfff4dbf9u;
    r4 = r2;
    r2 = (sp) + (0x8u);
    r5 = _cfg_add_f(r0, r1, N, Z, C, V);
    r3 = r5;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002a6e10(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r8) & ~(0xffu);
    r3 = 0x92492493u;
    r0 = (r0) & (0xffu);
    r0 = (r0) | (r1);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) & ~(0xff00u);
    r12 = (r5) + (0x6u);
    r5 = r12;
    r1 = (r1 << 8u);
    r1 = (r1) & (0xff00u);
    r2 = (r0) | (r1);
    r1 = 0x0u;
    r8 = r1;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r8)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r12))); r8 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r2 = (r2) & ~(0xff0000u);
    r0 = _cfg_rd32(sp);
    r8 = _cfg_asr32(r5, 2u);
    r5 = (r8) - (_cfg_asr32(r5, 31u));
    r8 = r1;
    r5 = (r5) - ((r5 << 3u));
    r12 = (r12) + (r5);
    r12 = (r12) + (0x7u);
    r5 = r12;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r8)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r12))); r8 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r8 = r1;
    r3 = _cfg_asr32(r5, 2u);
    r3 = (r3) - (_cfg_asr32(r5, 31u));
    r3 = (r3) - ((r3 << 3u));
    r3 = (r3) + (r12);
    r12 = 0x4a90be59u;
    r3 = (r3 << 16u);
    r3 = (r3) & (0xff0000u);
    r3 = (r3) | (r2);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r4))); r12 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = (r3) & ~(0xff000000u);
    r12 = _cfg_asr32(r2, 20u);
    r2 = (r12) - (_cfg_asr32(r2, 31u));
    r12 = 0x45e7b273u;
    r3 = (r3) | ((r2 << 24u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r4))); r12 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r2, 14u);
    r2 = (r12) - (_cfg_asr32(r2, 31u));
    r12 = 0x88888889u;
    r5 = r2;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r8)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r2))); r8 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r8 = _cfg_asr32(r5, 5u);
    r5 = (r8) - (_cfg_asr32(r5, 31u));
    r5 = (r5) - ((r5 << 4u));
    r2 = (r2) + ((r5 << 2u));
    r5 = (r7) & ~(0xffu);
    r7 = 0x10624dd3u;
    r2 = (r2) & (0xffu);
    r5 = (r5) | (r2);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r7)) * static_cast<s64>(static_cast<s32>(r4))); r7 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r7 = _cfg_asr32(r2, 6u);
    r2 = (r7) - (_cfg_asr32(r2, 31u));
    r7 = r2;
    { u64 _p = ((static_cast<u64>(r7) << 32) | static_cast<u64>(r1)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r2))); r1 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r12 = (r5) & ~(0xff00u);
    r1 = _cfg_asr32(r7, 5u);
    r1 = (r1) - (_cfg_asr32(r7, 31u));
    r1 = (r1) - ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = (r1 << 8u);
    r1 = (r1) & (0xff00u);
    r1 = (r1) | (r12);
    r12 = (~(0x7cu));
    r1 = ((r1) & 0xFFFFu);
    r12 = (r2) * (r12);
    r2 = (r4) + ((r12 << 3u));
    r1 = (r1) | ((r2 << 16u));
    _cfg_wr32((r6 + 0x8u), r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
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

// DECOMP_FUNC(0x002aedcc, 416)
extern "C" u32 __h18_lift_002aedcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aedcc");
extern "C" u32 __h18_lift_002aedcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0x14u));
    r6 = r2;
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { goto L_002aee30; }
    r0 = _cfg_rd8((r4 + 0x7cu));
    r7 = 0x433158u;
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aee34; }
    r1 = _cfg_rd32((r4 + 0x84u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002aee2c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r4 + 0x84u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x80u), r8);
L_002aee2c:;
    _cfg_wr32((r4 + 0x14u), r5);
L_002aee30:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002aee34:;
    r0 = _cfg_rd8((r4 + 0x8du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002aee30; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002aee5c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002aef10; }
L_002aee5c:;
    r0 = _cfg_rd8((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aee7c; }
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002aeea4; }
L_002aee7c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aeea4; }
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r1 = (r4) + (0x10u);
    r0 = _cfg_rd32(r7);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r8);
L_002aeea4:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x7cu), r0); }
    if (!Z) { goto L_002aee30; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r2 = r5;
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { { u32 _a = (r4 + 0x80u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    _cfg_wr32((r4 + 0x14u), r5);
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002aef20; }
    r1 = (r4) + (0x10u);
    r0 = _cfg_rd32(r7);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x10000u;
    r0 = __h18_call_002a6228(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002aef28;
L_002aef10:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x18u), r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002aef20:;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_002aef28:;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aee30; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (N == V) { goto L_002aef54; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x3u;
    return __h18_call_002a8ab0(r0, r1, r2, r3);
L_002aef54:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x4u;
    return __h18_call_002a8ab0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bfdfc, 416)
extern "C" u32 __h18_lift_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc");
extern "C" u32 __h18_lift_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 328));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0xc8u);
    r9 = r0;
    r7 = r1;
    r6 = r2;
    r8 = r3;
    r10 = (~(0x0u));
    r1 = 0x40u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r1 = 0x40u;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r1 = 0x40u;
    r0 = (sp) + (0x88u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bff64; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bff64; }
    r0 = 0x4c5634u;
    r0 = _cfg_rd8((r0 + 0x1e6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bff64; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bff64; }
    r1 = (0x2bfe80u) + (0xf8u);
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r2 = r7;
    r1 = (0x2bfe90u) + (0xf4u);
    r0 = (sp) + (0x88u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = (sp) + (0x88u);
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    r2 = (sp) + (0x48u);
    r1 = (0x2bfeacu) + (0xe0u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = __h18_call_0012638c(r0, r1, r2, r3);
    r1 = 0x4c5634u;
    r5 = 0x0u;
    goto L_002bfec8;
L_002bfec0:;
    if (C) { r0 = 0x0u; }
    if (C) { goto L_002bfed0; }
L_002bfec8:;
    r0 = ((r5 << 4u)) - (r5);
    r0 = (r1) + ((r0 << 3u));
L_002bfed0:;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bfeec; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002bfec0; }
    goto L_002bff64;
L_002bfeec:;
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002bff64; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (C) { goto L_002bff64; }
    r0 = ((r5 << 4u)) - (r5);
    r4 = _cfg_add_f(r1, (r0 << 3u), N, Z, C, V);
    if (Z) { goto L_002bff64; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x68u), r1);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x74u), r8);
    _cfg_wr8(r4, r0);
    _cfg_wr32((r4 + 0x54u), r7);
    r0 = (r4) + (0x58u);
    _cfg_wr32((r4 + 0x50u), r9);
    r1 = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = (r4) + (0x1u);
    _cfg_wr8((r4 + 0x75u), r6);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r3 = 0x1263a8u;
    r2 = 0x3u;
    r1 = 0x0u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002b67c0(r0, r1, r2, r3);
    sp = (sp) + (0xc8u);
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
    sp += 32u;
    return r0;
L_002bff64:;
    sp = (sp) + (0xc8u);
    r0 = r10;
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00259818, 420)
extern "C" u32 __h18_lift_00259818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259818");
extern "C" u32 __h18_lift_00259818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = 0x43e2a8u;
    r2 = _cfg_rd16((r0 + 0x34u));
    r1 = _cfg_rd32((r9 + 0x4u));
    r6 = (r1) + (0x24800u);
    r6 = (r6) + (0x3a4u);
    r5 = (r1) + (0x8cu);
    r8 = _cfg_rd16s((r6 + 0x8u));
    _cfg_wr16((r6 + 0x8u), r2);
    r2 = _cfg_rd8((r0 + 0x37u));
    _cfg_wr8((r6 + 0xau), r2);
    r2 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32(r6, r2);
    r0 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32((r6 + 0x4u), r0);
    r3 = _cfg_rd16s((r6 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_00259944; }
L_00259868:;
    r2 = (r5) + (r0);
    r2 = (r2) + (0x9100u);
    r2 = _cfg_rd8s((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002598a8; }
    r12 = (r2) + ((r2 << 7u));
    r12 = (r12) + ((r2 << 8u));
    r2 = (r5) + ((r12 << 2u));
    r2 = _cfg_rd16((r2 + 0xd6u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_002598a8; }
    r1 = (r5) + (r0);
    r1 = (r1) + (0x9000u);
    r0 = 0xffu;
    _cfg_wr8((r1 + 0x108u), r0);
    goto L_002598b4;
L_002598a8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00259868; }
L_002598b4:;
    r4 = 0x0u;
L_002598b8:;
    r0 = (r5) + (r4);
    r7 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r7 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00259934; }
    r2 = _cfg_rd32((r9 + 0x4u));
    r1 = (r0) + ((r0 << 7u));
    r1 = (r1) + ((r0 << 8u));
    r0 = (r2) + (0x8cu);
    r1 = (r0) + ((r1 << 2u));
    r0 = (r1) + (0x90u);
    r1 = _cfg_rd16((r1 + 0xd6u));
    r2 = _cfg_rd16s((r6 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { r0 = __h18_call_0026e88c(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r6 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (Z) { goto L_00259934; }
    r0 = _cfg_rd8s((r7 + 0xf0u));
    r1 = _cfg_rd32((r9 + 0x4u));
    r2 = (r0) + ((r0 << 7u));
    r2 = (r2) + ((r0 << 8u));
    r0 = (r1) + (0x8cu);
    r1 = (r0) + ((r2 << 2u));
    r0 = (r1) + (0x90u);
    r1 = _cfg_rd16((r1 + 0xd6u));
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (Z) { r1 = 0x4u; }
    if (Z) { r0 = __h18_call_00263194(r0, r1, r2, r3); }
L_00259934:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002598b8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00259944:;
    r0 = (r5) + (r4);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002599a8; }
    r2 = _cfg_rd32((r9 + 0x4u));
    r1 = (r0) + ((r0 << 7u));
    r1 = (r1) + ((r0 << 8u));
    r0 = (r2) + (0x8cu);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x90u);
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002599a8; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r2 = _cfg_rd32((r9 + 0x4u));
    r1 = (r0) + ((r0 << 7u));
    r1 = (r1) + ((r0 << 8u));
    r0 = (r2) + (0x8cu);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x90u);
    r1 = 0x4u;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_002599a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00259944; }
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

// DECOMP_FUNC(0x00355160, 420)
extern "C" u32 __h18_lift_00355160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_00355160");
extern "C" u32 __h18_lift_00355160(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0x50u);
    r7 = r0;
    r0 = r2;
    r2 = (sp) + (0x70u);
    r12 = (r1) & ~(0xf00000u);
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    }
    r12 = (r0) | ((r12 << 8u));
    r1 = 0x4008cu;
    r9 = (r9) & ~(0xffu);
    r2 = 0x0u;
    r0 = (r9) | (0x1u);
    r10 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x3cu), r1);
    _cfg_wr32((sp + 0x38u), r12);
    _cfg_wr32((sp + 0x20u), r2);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r12 = 0x2u;
    { u32 _a = (sp + 0x24u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0x44e650u;
    _cfg_wr32((sp + 0x2cu), r2);
    _cfg_wr32((sp + 0x30u), r2);
    _cfg_wr32((sp + 0x34u), r2);
    r3 = _cfg_rd32((r3 + 0x10u));
    r9 = 0x1u;
    lr = (sp) + (0x10u);
    _cfg_wr32((sp + 0x48u), r3);
    r1 = (sp) + (0x24u);
    r10 = 0x14u;
    _cfg_wr32((sp + 0x1cu), r2);
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0xcu), r12);
    _cfg_wr32(sp, r12);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    r10 = (sp) + (0x4u);
    r0 = (sp) + (0x38u);
    r8 = 0x10u;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (sp) + (0x20u);
    r3 = 0x2345678au;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002b5d70(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003552c8; }
    r0 = 0x4d4358u;
    r8 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    r9 = 0xf96047a2u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003552bc; }
    r1 = 0x420998u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r8 = r0;
    r0 = 0x0u;
    if (Z) { goto L_003552a0; }
    r2 = 0x28u;
    r1 = (sp) + (0x28u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32(r8);
    r2 = 0x0u;
    r0 = r8;
    r3 = r2;
    r12 = _cfg_rd32(r1);
    r1 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r1 = (~(0x0u));
    if (N) { goto L_003552b0; }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (!Z) { goto L_003552b0; }
    r3 = _cfg_rd32((sp + 0x30u));
    r12 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32((sp + 0x40u));
    r2 = _cfg_rd32((sp + 0x48u));
    r3 = (r3) + (r12);
    r0 = (r0) + (r2);
    r0 = _cfg_add_f(r0, r3, N, Z, C, V);
    if (N) { goto L_003552b0; }
L_003552a0:;
    r2 = (r5) + ((r5 << 1u));
    r1 = (r4 << 5u);
    r1 = (r1) + ((r2 << 3u));
    r1 = (r1) + (r0);
L_003552b0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r7, r1);
    if (!Z && (N == V)) { goto L_003552d0; }
L_003552bc:;
    r0 = _cfg_rd32((sp + 0x20u));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = r9;
L_003552c8:;
    sp = (sp) + (0x50u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003552d0:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x50u);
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

// DECOMP_FUNC(0x00254ac4, 424)
extern "C" u32 __h18_lift_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ac4");
extern "C" u32 __h18_lift_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[408];
    _cfg_zero_sp(sp_buf, 408u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 408));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    sp = (sp) - (0x118u);
    r5 = r1;
    r6 = r2;
    r4 = r0;
    if (Z) { goto L_00254b24; }
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xf8u, N, Z, C, V);
    r2 = r0;
    if (N == V) { goto L_00254bec; }
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    if (Z || (N != V)) { goto L_00254b24; }
L_00254b00:;
    r3 = _cfg_rd8((r4 + r0));
    (void)_cfg_sub_f(r3, 0x2fu, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (Z) { r1 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_00254bec; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00254b00; }
L_00254b24:;
    r1 = 0x1f0u;
    r0 = r5;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r1 = 0x118u;
    r0 = sp;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r0 = 0x4651e8u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254b64; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_00254b84; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_00254ba4; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00254bd8; }
    goto L_00254bc4;
L_00254b64:;
    r2 = _cfg_rd32(r0);
    r1 = 0x409b58u;
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00254bd8;
L_00254b84:;
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x409b58u;
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00254bd8;
L_00254ba4:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x409b58u;
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00254bd8;
L_00254bc4:;
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = 0x409b58u;
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00254bd8:;
    r0 = sp;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xf8u, N, Z, C, V);
    r3 = r0;
    if (Z || (N != V)) { goto L_00254bf8; }
L_00254bec:;
    sp = (sp) + (0x118u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00254bf8:;
    r2 = (r3) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r6 = sp;
    if (Z || (N != V)) { goto L_00254c44; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r1 = (r5) - (0x2u);
    r0 = (r6) - (0x1u);
    if (!Z) { goto L_00254c20; }
    r12 = _cfg_rd8s((r0 + 0x1u));
    r0 = (r0 + 0x1u);
    _cfg_wr16((r1 + 0x2u), r12);
    r1 = (r1 + 0x2u);
L_00254c20:;
    r12 = _cfg_rd8s((r0 + 0x1u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00254c44; }
L_00254c2c:;
    r4 = _cfg_rd8s((r0 + 0x2u));
    r0 = (r0 + 0x2u);
    _cfg_wr16((r1 + 0x2u), r12);
    r12 = _cfg_rd8s((r0 + 0x1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr16((r1 + 0x4u), r4);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00254c2c; }
L_00254c44:;
    r0 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (N) { goto L_00254c58; }
    r1 = _cfg_rd8s((r6 + r0));
    r0 = (r5) + ((r0 << 1u));
    _cfg_wr16(r0, r1);
L_00254c58:;
    sp = (sp) + (0x118u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fc580, 424)
extern "C" u32 __h18_lift_002fc580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002fc580");
extern "C" u32 __h18_lift_002fc580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r5 = r2;
    r6 = r0;
    r7 = r1;
    r10 = r3;
    r0 = 0x522u;
    { u32 _a = (sp + 0x28u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc5b0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc660; }
L_002fc5b0:;
    r0 = r6;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r11 = 0x1u;
    r4 = r0;
    _cfg_wr8((r0 + 0x30u), r11);
    r0 = __h18_call_002a8978(r0, r1, r2, r3);
    r1 = r7;
    r0 = r6;
    _cfg_wr32((r4 + 0x8u), r7);
    r0 = __h18_call_0024eed4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fc640; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r7 = 0x2u;
    if (Z) { goto L_002fc664; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002fc67c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002fc660; }
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = (r0) + (0x34u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r0 + 0x78u), r11);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x40u);
    r1 = _cfg_rd32((r4 + 0x8u));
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
    return __h18_call_002a515c(r0, r1, r2, r3);
L_002fc640:;
    r1 = _cfg_rd32((r4 + 0x78u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x78u), r11); }
    if (Z) { _cfg_wr8((r4 + 0x30u), r0); }
    if (Z) { _cfg_wr32((r4 + 0x28u), s[0]); }
L_002fc660:;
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
L_002fc664:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x78u), r7);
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
L_002fc67c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc6a4; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002fc6c0; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    r0 = (~(0x0u));
    if (Z) { goto L_002fc6d8; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_002fc6fc; }
    goto L_002fc6d0;
L_002fc6a4:;
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fc6d0;
L_002fc6c0:;
    r2 = 0x0u;
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
L_002fc6d0:;
    _cfg_wr32((r4 + 0x78u), r7);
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
L_002fc6d8:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = r9;
    r2 = r8;
    r1 = r10;
    r0 = __h18_call_002bf8d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fc6a4;
L_002fc6fc:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = r9;
    r2 = r8;
    r1 = r10;
    r0 = __h18_call_002bf8d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fc6c0;
    return r0;
}

// DECOMP_FUNC(0x001f90e4, 428)
extern "C" u32 __h18_lift_001f90e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001f90e4");
extern "C" u32 __h18_lift_001f90e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32(r0);
    r0 = 0x49fb1cu;
    r0 = _cfg_rd16s((r0 + 0x46u));
    r0 = __h18_call_00291e48(r0, r1, r2, r3);
    r2 = 0x0u;
L_001f9100:;
    r1 = (r2) + ((r2 << 1u));
    r1 = (r4) + ((r1 << 7u));
    r3 = _cfg_rd8((r1 + 0x34u));
    r1 = (r1 + 0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r1 + 0x174u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001f9130; }
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (N == V) { goto L_001f9130; }
    r3 = _cfg_rd32((r1 + 0x84u));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_001f9140; }
L_001f9130:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001f9100; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001f9140:;
    r5 = _cfg_rd16s((r0 + 0x18u));
    r3 = (r1) + (0x104u);
    r4 = (r1) + (0x114u);
    s[0] = r5;
    s[3] = 0x3f800000u;
    r2 = (r1) + (0x128u);
    r12 = 0x19u;
    lr = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x104u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x1au));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x108u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x1cu));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r5 = _cfg_rd16s((r0 + 0x1eu));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x110u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x20u));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x114u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x22u));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x118u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x24u));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x11cu), s[0]);
    r5 = _cfg_rd16s((r0 + 0x26u));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x120u), s[0]);
    r5 = _cfg_rd16s((r0 + 0x28u));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x124u), s[0]);
    s[0] = _cfg_rd32(r4);
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    r4 = (r1) + (0x8u);
    { u32 _b = r3;
    s[6] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    { u32 _b = r3;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r3 = (r1) + (0x124u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    _cfg_wr32((r1 + 0x128u), s[0]);
    _cfg_wr32((r1 + 0x12cu), s[2]);
    _cfg_wr32((r1 + 0x130u), s[1]);
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(r2, s[1]);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x8u), s[0]);
    r0 = _cfg_rd16s((r0 + 0x2au));
    r2 = (r1) + (0x104u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x134u), s[0]);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r1) + (0x104u);
    r4 = (r1) + (0x20u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r1 + 0x110u));
    _cfg_wr32((r1 + 0x2cu), r0);
    r1 = (r1 + 0x2cu);
    r1 = (r1) + (0x58u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r12);
    _cfg_wr32(_b + 4u, lr);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// End of Batch 44 B.
