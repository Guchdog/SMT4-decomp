// Generated marker list follows; count=100 bytes=9824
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

extern "C" u32 __h18_call_0014d9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d9ec"); // 0x0014d9ec


extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308


extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0


extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_0014782c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014782c"); // 0x0014782c
extern "C" u32 __h18_call_0023e590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023e590"); // 0x0023e590
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_002a4df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a4df0"); // 0x002a4df0
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_00139f54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139f54"); // 0x00139f54
extern "C" u32 __h18_call_0013f6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f6ec"); // 0x0013f6ec
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0024ffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ffbc"); // 0x0024ffbc
extern "C" u32 __h18_call_00250108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250108"); // 0x00250108
extern "C" u32 __h18_call_002502e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002502e8"); // 0x002502e8
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_0025caa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0025caa8"); // 0x0025caa8
extern "C" u32 __h18_call_0027f684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f684"); // 0x0027f684
extern "C" u32 __h18_call_00286c5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_00286c5c"); // 0x00286c5c
extern "C" u32 __h18_call_002a3ff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3ff8"); // 0x002a3ff8
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e971c"); // 0x003e971c


extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610


extern "C" u32 __h18_call_001c0610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c0610"); // 0x001c0610
extern "C" u32 __h18_call_00239d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239d2c"); // 0x00239d2c
extern "C" u32 __h18_call_00239dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239dec"); // 0x00239dec
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a88b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a88b0"); // 0x002a88b0
extern "C" u32 __h18_call_002acac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acac4"); // 0x002acac4
extern "C" u32 __h18_call_002b626c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b626c"); // 0x002b626c
extern "C" u32 __h18_call_002b6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b6410"); // 0x002b6410
extern "C" u32 __h18_call_002b646c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b646c"); // 0x002b646c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c01b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c01b8"); // 0x002c01b8
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_00357530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357530"); // 0x00357530
extern "C" u32 __h18_call_0035a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a420"); // 0x0035a420
extern "C" u32 __h18_call_003e0530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0530"); // 0x003e0530



extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 AsdTexture_func_002bd730(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd730
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 UIQuest_func_0026a02c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026a02c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 camp_func_00232cfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00232cfc
extern "C" u32 camp_func_00249a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249a44
extern "C" u32 camp_func_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ec64
extern "C" u32 camp_func_002890d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002890d0
extern "C" u32 camp_func_0028d498(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028d498
extern "C" u32 camp_func_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028fde4
extern "C" u32 camp_func_0029bc1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029bc1c
extern "C" u32 camp_func_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029bf90
extern "C" u32 camp_func_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ec14
extern "C" u32 camp_func_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ee4c
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae4c4
extern "C" u32 camp_func_002ae818(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae818
extern "C" u32 camp_func_002b4854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4854
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf6d0
extern "C" u32 effParts_func_0025caa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025caa8
extern "C" u32 effParts_func_0028c920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c920
extern "C" u32 engine_func_00146ad8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00146ad8
extern "C" u32 engine_func_00146ce0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00146ce0
extern "C" u32 engine_func_00146cf0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00146cf0
extern "C" u32 engine_func_00146d10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00146d10
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a13d0
extern "C" u32 engine_func_002a308c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a308c
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002b94b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b94b8
extern "C" u32 engine_func_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b96f0
extern "C" u32 engine_func_002bad80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bad80
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1f28
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c4000(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4000
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e3c
extern "C" u32 engine_func_00348d58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00348d58
extern "C" u32 engine_func_00349310(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00349310
extern "C" u32 func_00144918(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00144918
extern "C" u32 func_001500a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001500a0
extern "C" u32 func_0024c740(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c740
extern "C" u32 func_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002acb8c
extern "C" u32 func_002bf558(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf558
extern "C" u32 func_003bcb20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003bcb20
extern "C" u32 script_vm_func_00215ba0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00215ba0
extern "C" u32 script_vm_func_00215bd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00215bd8
extern "C" u32 script_vm_func_0024ecc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ecc0
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_00287990(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287990
extern "C" u32 script_vm_func_00291018(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291018
extern "C" u32 script_vm_func_00295760(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295760
extern "C" u32 script_vm_func_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296bd8
extern "C" u32 script_vm_func_002971e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002971e4
extern "C" u32 script_vm_func_002a3098(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a3098
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002aa504(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa504
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002be548(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be548
extern "C" u32 script_vm_func_003115f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003115f8
extern "C" u32 script_vm_func_00311618(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00311618
extern "C" u32 ui_func_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250fc4
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_00294054(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00294054
extern "C" u32 ui_func_002940ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002940ac
extern "C" u32 ui_func_0029411c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029411c
extern "C" u32 ui_func_00294180(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00294180
extern "C" u32 ui_func_00297920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297920
extern "C" u32 ui_func_002a0678(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0678
extern "C" u32 ui_func_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd58
extern "C" u32 ui_func_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbdac
extern "C" u32 ui_func_002bf460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf460
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c
extern "C" u32 ui_func_002c540c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c540c


extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 engine_func_00155a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155a80
extern "C" u32 engine_func_0018ae60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0018ae60
extern "C" u32 func_0010f110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f110
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002c36ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c36ec
extern "C" u32 func_003823c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003823c8
extern "C" u32 script_vm_func_001e2384(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e2384
extern "C" u32 script_vm_func_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df0c
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002fec24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fec24
extern "C" u32 script_vm_func_002fec44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fec44
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 25 B: full ARM instruction coverage with explicit returns and no PC-relative dispatch.

// DECOMP_FUNC(0x002fe874, 72)
extern "C" u32 engine_func_002fe874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x3u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = script_vm_func_001e2384(t3, t2, t1, t0);
    return 0x1u;
}

// DECOMP_FUNC(0x00206f30, 76)
extern "C" u32 camp_func_00206f30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00206f78; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x6fu));
    r0 = _cfg_rd8((r0 + 0x6fu));
    r0 = (r2) - (r0);
L_00206f78:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211e90, 76)
extern "C" u32 engine_func_00211e90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = (static_cast<s32>(t1) < static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    u32 t4 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t5 = engine_func_0018ae60(t0, t3, t4, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00220eb4, 76)
extern "C" u32 __h18_lift_00220eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220eb4");
extern "C" u32 __h18_lift_00220eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x100u);
    r4 = r0;
    r5 = r2;
    r1 = 0x100u;
    r0 = sp;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x104u));
    r2 = 0x100u;
    r1 = sp;
    r0 = __h18_call_002acac4(r0, r1, r2, r3);
    r1 = r5;
    r0 = (sp) + (0x104u);
    r0 = __h18_call_001c0610(r0, r1, r2, r3);
    sp = (sp) + (0x10cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c794, 76)
extern "C" u32 script_vm_func_0023c794(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r3 = 0x0u;
    r4 = 0x85u;
    r1 = r3;
    r2 = (~(0x0u));
L_0023c7b4:;
    r12 = (r0) + ((r3 << 3u));
    r3 = (r3) + (0x1u);
    r7 = _cfg_rd32((r12 + 0x5a8u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { r7 = _cfg_rd32((r12 + 0x5acu)); }
    if (Z) { (void)_cfg_sub_f(r7, r5, N, Z, C, V); }
    if (Z) { _cfg_wr32((r12 + 0x5a8u), r2); r12 = (r12 + 0x5a8u); }
    if (Z) { _cfg_wr32((r12 + 0x4u), r1); }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0023c7b4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027390c, 76)
extern "C" u32 script_vm_func_0027390c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027392c; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_0027392c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273940; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_00273940:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273954; }
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00273954:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aeb2c, 76)
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002aeb74; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aeb54; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002aeb54:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aeb68; }
    r0 = ui_func_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_002aeb68:;
    _cfg_wr32((r4 + 0x10u), r5);
    r4 = (r4 + 0x10u);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
L_002aeb74:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5ab8, 76)
extern "C" u32 engine_func_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = 0x10000u;
    if (Z) { goto L_002c5afc; }
    r0 = engine_func_002b94b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c5afc; }
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c5afc; }
    r0 = AsdTexture_func_002bd730(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r4 + 0x10u), r0);
L_002c5afc:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c79c8, 76)
extern "C" u32 engine_func_002c79c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = effParts_func_0025caa8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0x90u), r5);
    r2 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xacu), r0); }
    if (!Z) { r2 = _cfg_rd32((r4 + 0x88u)); }
    if (!Z) { _cfg_wr32((r0 + 0xb0u), r2); }
    if (Z) { _cfg_wr32((r4 + 0x8cu), r0); }
    if (Z) { _cfg_wr32((r0 + 0xb0u), r1); }
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4684, 76)
extern "C" u32 func_002e4684(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = _cfg_rd16(r0);
    r0 = camp_func_00249a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = camp_func_00249a44(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r5 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r4 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_002e46cc; }
    r0 = _cfg_rd16((r5 + 0x26u));
    r1 = _cfg_rd16((r4 + 0x26u));
    r0 = (r0) - (r1);
L_002e46cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e491c, 76)
extern "C" u32 camp_func_002e491c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_002e4964; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x54u));
    r0 = _cfg_rd8((r0 + 0x54u));
    r0 = (r2) - (r0);
L_002e4964:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e49ec, 76)
extern "C" u32 camp_func_002e49ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_0028fde4(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_002e4a34; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6fu));
    r1 = _cfg_rd8((r4 + 0x6fu));
    r0 = (r0) - (r1);
L_002e4a34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00201384, 80)
extern "C" u32 engine_func_00201384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = func_0010f110(t1, 0u, 0u, 0u);
    u32 t3 = (t1 & 0xffu);
    u32 t4 = func_002c36ec(t3, 0u, 0u, 0u);
    u32 t5 = script_vm_func_002bf9e8(t0, 0u, 0u, 0u);
    u32 t6 = func_002c36ec(t2, 0u, 0u, 0u);
    u32 t7 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00207280, 80)
extern "C" u32 camp_func_00207280(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_002072cc; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002072cc; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_002072cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227918, 80)
extern "C" u32 __h18_lift_00227918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227918");
extern "C" u32 __h18_lift_00227918(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r6 = r0;
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = sp;
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x2u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd16s((sp + 0x4u));
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00262448, 80)
extern "C" u32 script_vm_func_00262448(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r0;
    r1 = r2;
    r7 = r3;
    r0 = r6;
    r0 = camp_func_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r1 = r7;
    r0 = r6;
    r0 = camp_func_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd16((r0 + 0x8u));
    r2 = _cfg_rd16((r4 + 0x8u));
    r3 = _cfg_rd16((r4 + 0xau));
    r0 = _cfg_rd16((r0 + 0xau));
    r1 = (r2) - (r12);
    _cfg_wr16((r5 + 0x18u), r1);
    r0 = (r3) - (r0);
    _cfg_wr16((r5 + 0x1au), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002841a0, 80)
extern "C" u32 script_vm_func_002841a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((r0 + 0x38u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x3cu));
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x40u));
    _cfg_wr32((r4 + 0xcu), r1);
    if (Z) { goto L_002841ec; }
    r0 = _cfg_rd16((r0 + 0xcu));
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x6au)); }
    if (!Z) { _cfg_wr16((r4 + 0x10u), r0); }
L_002841ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac3b8, 80)
extern "C" u32 engine_func_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x8u);
    r0 = script_vm_func_002a3098(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac404; }
    r0 = (r4) + (0x8u);
    r0 = engine_func_002a308c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac404; }
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002ac404; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_002ac404:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5b44, 80)
extern "C" u32 script_vm_func_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_asr32(r4, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u))); _cfg_logic_f(r4, N, Z);
    r4 = (r4) ^ ((r3 >> 1u));
    if (!N) { goto L_002b5b5c; }
    r0 = _cfg_sub_f(0x0u, r0, N, Z, C, V);
    r1 = (0x0u) - (r1) - (C ? 0u : 1u);
L_002b5b5c:;
    _cfg_logic_f((r3) & (r3), N, Z);
    if (!N) { goto L_002b5b6c; }
    r2 = _cfg_sub_f(0x0u, r2, N, Z, C, V);
    r3 = (0x0u) - (r3) - (C ? 0u : 1u);
L_002b5b6c:;
    r0 = script_vm_func_002aa504(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x40000000u), N, Z);
    if (Z) { goto L_002b5b80; }
    r0 = _cfg_sub_f(0x0u, r0, N, Z, C, V);
    r1 = (0x0u) - (r1) - (C ? 0u : 1u);
L_002b5b80:;
    _cfg_logic_f((r4) & (0x80000000u), N, Z);
    if (Z) { goto L_002b5b90; }
    r2 = _cfg_sub_f(0x0u, r2, N, Z, C, V);
    r3 = (0x0u) - (r3) - (C ? 0u : 1u);
L_002b5b90:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4abc, 80)
extern "C" u32 camp_func_002e4abc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002e4b08; }
    r0 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002e4b08; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002e4b08:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002feb44, 80)
extern "C" u32 engine_func_002feb44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x0u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xcu;
    r1 = sp;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206d38, 84)
extern "C" u32 engine_func_00206d38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x5bu));
    r1 = _cfg_rd8((r6 + 0x5bu));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00206d88; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_00206d88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207138, 84)
extern "C" u32 func_00207138(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r0 = camp_func_002ae818(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    r0 = camp_func_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x28u));
    r1 = _cfg_rd16((r6 + 0x28u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00207188; }
    r0 = _cfg_rd32(r4);
    r0 = camp_func_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = camp_func_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
    r1 = _cfg_rd16((r4 + 0x24u));
    r0 = (r0) - (r1);
L_00207188:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002193e0, 84)
extern "C" u32 engine_func_002193e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0xa6u));
    r0 = _cfg_rd16((r0 + 0xa6u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00219430; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_00219430:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00221114, 84)
extern "C" u32 engine_func_00221114(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_0028686c(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_00289640(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t4 = engine_func_00286928(t1, t2, t3, 0x13u);
    return t4;
}

// DECOMP_FUNC(0x0024f1a4, 84)
extern "C" u32 battle_func_0024f1a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_00155a80(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((t0 + 0x70u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x6cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x60u)) = static_cast<u32>(0x0u);
    u32 t2 = (t0 + 0xcu);
    *reinterpret_cast<u32*>((t0 + 0x64u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    u32 t3 = (t0 + 0xcu);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x1cu)));
    *reinterpret_cast<u32*>((t0 + 0x6cu)) = static_cast<u32>(t4);
    u32 t5 = (t0 + 0xcu);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0x24u)));
    *reinterpret_cast<u32*>((t0 + 0x64u)) = static_cast<u32>(t6);
    u32 t7 = (t0 + 0xcu);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>((t7 + 0x20u)));
    *reinterpret_cast<u32*>((t0 + 0x60u)) = static_cast<u32>(t8);
    return t8;
}

// DECOMP_FUNC(0x0026fbd0, 84)
extern "C" u32 script_vm_func_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r1 = (~(0x0u));
    _cfg_wr16((sp + 0x4u), r1);
    _cfg_wr16((sp + 0x8u), r1);
    _cfg_wr16((sp + 0x6u), r1);
    _cfg_wr16((sp + 0xau), r1);
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr8(sp, r1);
    _cfg_wr8((sp + 0xcu), r2);
    _cfg_wr16((sp + 0xeu), r2);
    _cfg_wr16((sp + 0x10u), r2);
    _cfg_wr16((sp + 0x2u), r0);
    r2 = 0x12u;
    r1 = sp;
    r0 = 0x5u;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296d8c, 84)
extern "C" u32 __h18_lift_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c");
extern "C" u32 __h18_lift_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r12 = _cfg_rd32((sp + 0x1cu));
    r4 = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296dd8; }
    r5 = _cfg_rd32((r12 + 0x14u));
    r4 = (r12) + ((r4 << 4u));
    r4 = (r4) + (r5);
    r5 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296dd8; }
    r4 = _cfg_rd32((r4 + 0x8u));
    r12 = _cfg_add_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_00296dd8; }
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r12);
    r0 = __h18_call_00286c5c(r0, r1, r2, r3);
L_00296dd8:;
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x002dce58, 84)
extern "C" u32 engine_func_002dce58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0x66u));
    r0 = _cfg_rd16s((r0 + 0x66u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002dcea8; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_002dcea8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e46d0, 84)
extern "C" u32 engine_func_002e46d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x5bu));
    r0 = _cfg_rd8((r0 + 0x5bu));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002e4720; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_002e4720:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4764, 84)
extern "C" u32 engine_func_002e4764(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x59u));
    r0 = _cfg_rd8((r0 + 0x59u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002e47b4; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_002e47b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4998, 84)
extern "C" u32 func_002e4998(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x55u));
    r0 = _cfg_rd8((r0 + 0x55u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002e49e8; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002ae4c4(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x54u));
    r0 = _cfg_rd8((r0 + 0x54u));
    r0 = (r2) - (r0);
L_002e49e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f27a0, 84)
extern "C" u32 engine_func_002f27a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0xa6u));
    r1 = _cfg_rd16((r6 + 0xa6u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002f27f0; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_002f27f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f31bc, 84)
extern "C" u32 engine_func_002f31bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = effParts_func_0028c920(r0, r1, r2, r3);
    r5 = r0;
    r0 = effParts_func_0025caa8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0x90u), r5);
    r2 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xacu), r0); }
    if (!Z) { r2 = _cfg_rd32((r4 + 0x88u)); }
    if (!Z) { _cfg_wr32((r0 + 0xb0u), r2); }
    if (Z) { _cfg_wr32((r4 + 0x8cu), r0); }
    if (Z) { _cfg_wr32((r0 + 0xb0u), r1); }
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002013e8, 88)
extern "C" u32 camp_func_002013e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_0029ec14(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_0029ec14(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = (r0) & (0x1fu);
    r2 = (r2) & (0x1fu);
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_0020143c; }
    r0 = _cfg_rd8((r4 + 0x2u));
    r2 = _cfg_rd8((r1 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_0020143c; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_0020143c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219434, 88)
extern "C" u32 __h18_lift_00219434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00219434");
extern "C" u32 __h18_lift_00219434(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r6 + 0x54u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r1 = (r1 >> 20u);
    r0 = _cfg_sub_f(r1, (r0 >> 20u), N, Z, C, V);
    if (!Z) { goto L_00219488; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_00219488:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230ec0, 88)
extern "C" u32 func_00230ec0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    s[0] = r2;
    s[1] = r3;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r12 = r1;
    r0 = r12;
    r4 = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_rd32((sp + 0x14u));
    r3 = r4;
    _cfg_wr32(sp, s[2]);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    r1 = s[1];
    r2 = s[0];
    r0 = script_vm_func_002be548(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002356ec, 88)
extern "C" u32 script_vm_func_002356ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x5acu));
    r6 = r1;
    r0 = script_vm_func_00291018(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r5 = r0;
    if (!Z) { r0 = (r4) + (0x400u); }
    if (!Z) { r0 = (r0) + (0x1b4u); }
    if (!Z) { goto L_0023572c; }
    r0 = _cfg_rd32((r4 + 0x5a0u));
    r1 = r6;
    r0 = script_vm_func_00291018(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1a8u);
L_0023572c:;
    _cfg_wr32((r4 + 0x5c4u), r0);
    r0 = _cfg_rd32(r0);
    r1 = r5;
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002738b4, 88)
extern "C" u32 script_vm_func_002738b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = 0xfu;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r5);
    if (Z) { goto L_002738e0; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002738e0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002738f4; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_002738f4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273908; }
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00273908:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002904ec, 88)
extern "C" u32 __h18_lift_002904ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904ec");
extern "C" u32 __h18_lift_002904ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0x138u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (C && !Z) { goto L_0029051c; }
    r0 = _cfg_rd8((r4 + 0x138u));
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00290540; }
L_0029051c:;
    r0 = _cfg_rd8((r4 + 0x147u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00290540; }
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x202u));
    r0 = (r0) & (0x4u);
    r0 = (r0 >> 2u);
L_00290540:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ad98, 88)
extern "C" u32 ui_func_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x77u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x5u) : (0x4u);
    u32 t2 = battle_func_002931cc(0x78u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x79u, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x7au, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = (static_cast<s32>(t7) > static_cast<s32>(0x8u)) ? (0x8u) : (t7);
    return t8;
}

// DECOMP_FUNC(0x0029cb94, 88)
extern "C" u32 script_vm_func_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x7bu, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x5u) : (0x4u);
    u32 t2 = battle_func_002931cc(0x7cu, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x7du, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x7eu, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = (static_cast<s32>(t7) > static_cast<s32>(0x8u)) ? (0x8u) : (t7);
    return t8;
}

// DECOMP_FUNC(0x002aa8b0, 88)
extern "C" u32 __h18_lift_002aa8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002aa8b0");
extern "C" u32 __h18_lift_002aa8b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r1) + (0x4u);
    r5 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = (r1) + (r2);
    r1 = (r1) - (r0);
    r1 = (r1) - (0x18u);
    r1 = (r1 >> 3u);
    _cfg_wr32((r0 + 0x8u), r1);
    { u32 _a = (r4 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0014782c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    r1 = (r1) | (0x4u);
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r5 + 0x34u), r0);
    _cfg_wr32((r5 + 0x30u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aec80, 88)
extern "C" u32 script_vm_func_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x40u);
    r6 = r2;
    r2 = (sp) + (0x50u);
    r5 = r1;
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = 0x0u;
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x18u), r4);
    lr = (sp) + (0x8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x1u;
    _cfg_wr16((sp + 0x2cu), r2);
    _cfg_wr16((sp + 0x2eu), r2);
    r2 = sp;
    r1 = r6;
    r0 = r5;
    r0 = func_00144918(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb88c, 88)
extern "C" u32 __h18_lift_002bb88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb88c");
extern "C" u32 __h18_lift_002bb88c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    sp = (sp) - (0xcu);
    r1 = (r0) & ~(0x1u);
    r0 = sp;
    r0 = __h18_call_002a88b0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_002bb8cc; }
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0xcu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_002bb8d8;
L_002bb8cc:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
L_002bb8d8:;
    sp = (sp) + (0xcu);
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dca40, 88)
extern "C" u32 camp_func_002dca40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = camp_func_0029ec14(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_0029ec14(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = (r0) & (0x1fu);
    r2 = (r2) & (0x1fu);
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002dca94; }
    r0 = _cfg_rd8((r4 + 0x2u));
    r2 = _cfg_rd8((r1 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002dca94; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_002dca94:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dcc78, 88)
extern "C" u32 camp_func_002dcc78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002890d0(r0, r1, r2, r3);
    r0 = camp_func_0028d498(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002890d0(r0, r1, r2, r3);
    r0 = camp_func_0028d498(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_002dcccc; }
    r0 = _cfg_rd16((r7 + 0x26u));
    r1 = _cfg_rd16((r6 + 0x26u));
    r0 = (r0) - (r1);
L_002dcccc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e14a8, 88)
extern "C" u32 engine_func_002e14a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = 0x20000u;
    if (Z) { goto L_002e14f8; }
    r0 = engine_func_002b94b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e14f8; }
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) | (0x20u);
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e14f8; }
    r0 = AsdTexture_func_002bd730(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r4 + 0x10u), r0);
L_002e14f8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1500, 88)
extern "C" u32 engine_func_002e1500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = 0x30000u;
    if (Z) { goto L_002e1550; }
    r0 = engine_func_002b94b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1550; }
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) | (0x40u);
    _cfg_wr32((r4 + 0x10u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1550; }
    r0 = AsdTexture_func_002bd730(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r4 + 0x10u), r0);
L_002e1550:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f27f4, 88)
extern "C" u32 __h18_lift_002f27f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f27f4");
extern "C" u32 __h18_lift_002f27f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x54u));
    r1 = _cfg_rd32((r6 + 0x54u));
    r0 = (r0 >> 20u);
    r0 = _cfg_sub_f(r0, (r1 >> 20u), N, Z, C, V);
    if (!Z) { goto L_002f2848; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_002f2848:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206f7c, 92)
extern "C" u32 func_00206f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x70u));
    r2 = _cfg_rd32((r0 + 0x70u));
    r0 = (r1) & (0xffu);
    r1 = (r2) & (0xffu);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00206fd4; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x6fu));
    r0 = _cfg_rd8((r0 + 0x6fu));
    r0 = (r2) - (r0);
L_00206fd4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210758, 92)
extern "C" u32 func_00210758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x40u);
    r12 = r1;
    r1 = (sp) + (0x48u);
    r0 = (r0) | (0x8000u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r4 = r2;
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[3]);
    _cfg_wr32((sp + 0x10u), r2);
    r2 = (sp) + (0x14u);
    r1 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r2 = sp;
    _cfg_wr16((sp + 0x2cu), r1);
    _cfg_wr16((sp + 0x2eu), r1);
    r1 = r4;
    r0 = r12;
    r0 = func_00144918(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021178c, 92)
extern "C" u32 ui_func_0021178c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x234u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = engine_func_00289640(r0, r1, r2, r3);
    r12 = 0x0u;
    r2 = r0;
    r3 = 0x7u;
    r1 = r5;
    r0 = r4;
    _cfg_wr32(sp, r12);
    _cfg_wr32((sp + 0x4u), r12);
    r0 = engine_func_00286928(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237bb8, 92)
extern "C" u32 __h18_lift_00237bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237bb8");
extern "C" u32 __h18_lift_00237bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r4 = r6;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00237c0c; }
    r5 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_00237bfc; }
L_00237bdc:;
    r1 = r5;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00237bdc; }
L_00237bfc:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32(r4, r4);
    _cfg_wr32((r4 + 0x4u), r4);
L_00237c0c:;
    r0 = (r6) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023d1d4, 92)
extern "C" u32 __h18_lift_0023d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d1d4");
extern "C" u32 __h18_lift_0023d1d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x94u);
    r5 = r0;
    r4 = r1;
    r0 = sp;
    r0 = __h18_call_002b646c(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002b6410(r0, r1, r2, r3);
    r0 = 0x2u;
    r12 = (((r4 >> 24u)) >= 32u ? 0u : ((r12) >> (((r4 >> 24u)) & 31u)));
    r1 = (((r4 >> 16u)) >= 32u ? 0u : ((r1) >> (((r4 >> 16u)) & 31u)));
    _cfg_wr8((sp + 0x18u), r0);
    _cfg_wr8((sp + 0x2au), r12);
    r3 = (((r4 >> 8u)) >= 32u ? 0u : ((r3) >> (((r4 >> 8u)) & 31u)));
    r2 = 0xeu;
    _cfg_wr8((sp + 0x2bu), r1);
    r1 = r5;
    r0 = sp;
    _cfg_wr8((sp + 0x1du), r2);
    _cfg_wr8((sp + 0x2cu), r3);
    r0 = __h18_call_002b626c(r0, r1, r2, r3);
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00250f58, 92)
extern "C" u32 camp_func_00250f58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x9u, 0x3u, a2, a3);
    u32 t1 = (a0 - a1);
    u32 t2 = (t1 + 0xau);
    u32 t3 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t4 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    if (t4 <= t3) {
        u32 t5 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
        u32 t6 = (t5 - 0x1u);
    }
    u32 t7 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t8 = (t7 + (t3 << 0x1u));
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u16*>(t8));
    return t9;
}

// DECOMP_FUNC(0x002315c8, 96)
extern "C" u32 __h18_lift_002315c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("camp_func_002315c8");
extern "C" u32 __h18_lift_002315c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r2;
    r7 = r3;
    { u32 _a = (sp + 0x18u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    _cfg_wr32(r6, r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr32(r7, r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023160c; }
    r1 = _cfg_rd16s(r1);
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16s((r0 + 0x2u));
    goto L_00231620;
L_0023160c:;
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) & ~(0x8000u);
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd16((r0 + 0x6u));
    r0 = (r0) & ~(0x8000u);
L_00231620:;
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00234840, 96)
extern "C" u32 __h18_lift_00234840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_00234840");
extern "C" u32 __h18_lift_00234840(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = r1;
    r1 = r2;
    r2 = r3;
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r8 = r3;
    r5 = r2;
    r6 = r1;
    r7 = r0;
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x5au));
    _cfg_wr16((r4 + 0x58u), r0);
    _cfg_wr16((r4 + 0x5cu), r7);
    _cfg_wr16((r4 + 0x5eu), r6);
    _cfg_wr16((r4 + 0x60u), r5);
    r0 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x62u), r8);
    _cfg_wr16((r4 + 0x5au), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bd2e8, 96)
extern "C" u32 __h18_lift_002bd2e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd2e8");
extern "C" u32 __h18_lift_002bd2e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r0 = r2;
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_002bd344; }
L_002bd308:;
    r1 = (r0) + ((r5 << 1u));
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    if (!Z) { goto L_002bd308; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bd334; }
    r1 = _cfg_rd32(r4);
    r2 = (((r5 << 1u)) >= 32u ? 0u : ((r2) << (((r5 << 1u)) & 31u)));
    r1 = (r12) + ((r1 << 1u));
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
L_002bd334:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (r5);
    _cfg_wr32(r4, r0);
    r0 = r5;
L_002bd344:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206dcc, 100)
extern "C" u32 engine_func_00206dcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x54u));
    r2 = _cfg_rd32((r0 + 0x54u));
    r0 = (((r1 << 22u)) >= 32u ? 0u : ((r0) << (((r1 << 22u)) & 31u)));
    r1 = (((r2 << 22u)) >= 32u ? 0u : ((r1) << (((r2 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00206e2c; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_00206e2c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245414, 100)
extern "C" u32 battle_func_00245414(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = battle_func_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r1 = _cfg_rd16((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_00245474; }
    r1 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_00245474; }
    r2 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd16((r0 + 0xeu)); }
    if (!Z) { (void)_cfg_sub_f(r3, r4, N, Z, C, V); }
    if (Z) { goto L_00245474; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = ((r4) & 0xFFFFu);
    if (Z) { _cfg_wr16((r0 + 0xau), r1); }
    if (Z) { goto L_00245474; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0xcu), r1); }
    if (Z) { goto L_00245474; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r0 + 0xeu), r1); }
L_00245474:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b4d78, 100)
extern "C" u32 __h18_lift_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4d78");
extern "C" u32 __h18_lift_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
L_002b4d88:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d9ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = r0; _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r4 + 0x178u), r1);
    if (Z) { goto L_002b4dcc; }
L_002b4da0:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002b4da0; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r6);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r6); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r6); }
L_002b4dcc:;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002b4d88; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5d0c, 100)
extern "C" u32 __h18_lift_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c");
extern "C" u32 __h18_lift_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x30u);
    r4 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r5 = _cfg_rd32((r6 + 0x24u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b5d60; }
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r6 + 0x24u), r0);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r1 = _cfg_rd32((r6 + 0x14u));
    r0 = r5;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r1 = _cfg_rd32((r6 + 0x18u));
    if (Z) { goto L_002b5d60; }
    r1 = (r1) + (r0);
    r2 = 0x0u;
    r0 = __h18_call_00139f54(r0, r1, r2, r3);
L_002b5d60:;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3a44, 100)
extern "C" u32 engine_func_002c3a44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (sp) + (0x18u);
    r5 = r1;
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r6 = r2;
    r1 = r3;
    r0 = (r4) + (0x18u);
    r0 = engine_func_00146ce0(r0, r1, r2, r3);
    r1 = r7;
    r0 = (r4) + (0x18u);
    r0 = engine_func_00146cf0(r0, r1, r2, r3);
    r1 = r8;
    r0 = (r4) + (0x18u);
    r0 = engine_func_00146d10(r0, r1, r2, r3);
    r2 = r6;
    r1 = r5;
    r0 = (r4) + (0x18u);
    r0 = engine_func_00146ad8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c3aa4; }
    r1 = _cfg_rd32((r4 + 0x54u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x54u), r1);
L_002c3aa4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d7ae4, 100)
extern "C" u32 engine_func_002d7ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = func_002892a0(a0, a1, a2, a3);
    u32 t1 = func_003823c8(t0, 0u, 0u, 0u);
    u32 t2 = (t1 & 0xffu);
    u32 t3 = func_0028686c(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t5 = engine_func_00289640(t4, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t6 = engine_func_00286928(t3, t4, t5, t2);
    return t6;
}

// DECOMP_FUNC(0x002e47b8, 100)
extern "C" u32 engine_func_002e47b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x54u));
    r1 = _cfg_rd32((r6 + 0x54u));
    r0 = (((r0 << 22u)) >= 32u ? 0u : ((r0) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 << 22u)) >= 32u ? 0u : ((r1) << (((r1 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002e4818; }
    r0 = _cfg_rd16(r4);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = engine_func_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_002e4818:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f49c8, 100)
extern "C" u32 engine_func_002f49c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002f4a24; }
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f4a0c; }
    r0 = 0x0u;
    r0 = script_vm_func_00287990(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = script_vm_func_00287990(r0, r1, r2, r3);
    goto L_002f4a24;
L_002f4a0c:;
    r1 = r4;
    r0 = 0x0u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x1u;
    r0 = ui_func_002a0678(r0, r1, r2, r3);
L_002f4a24:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237e94, 104)
extern "C" u32 __h18_lift_00237e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237e94");
extern "C" u32 __h18_lift_00237e94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0xcu));
    r6 = r1;
    r4 = (r1) + (0x4u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { _cfg_wr32(r5, r1); }
    if (Z) { goto L_00237ef8; }
    r2 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00237ed8; }
    _cfg_wr32((r2 + 0x8u), r1);
    _cfg_wr32(r2, r2);
    _cfg_wr32((r2 + 0xcu), r1);
    _cfg_wr32((r2 + 0x4u), r2);
L_00237ed8:;
    r1 = _cfg_rd32(r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r6 + 0x14u));
    _cfg_wr32((r0 + 0x10u), r1);
L_00237ef8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dccd0, 104)
extern "C" u32 __h18_lift_002dccd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dccd0");
extern "C" u32 __h18_lift_002dccd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x58u));
    r2 = _cfg_rd8((r6 + 0x58u));
    r0 = (r1 >> 4u);
    r0 = _cfg_sub_f(r0, (r2 >> 4u), N, Z, C, V);
    if (!Z) { goto L_002dcd34; }
    r0 = (r1) & (0xfu);
    r1 = (r2) & (0xfu);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002dcd34; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x98u));
    r0 = (r2) - (r0);
L_002dcd34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f1438, 104)
extern "C" u32 ui_func_002f1438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    r5 = r0;
    if (N == V) { goto L_002f1474; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r4 = _cfg_rd32((r0 + 0x27cu));
    goto L_002f1480;
L_002f1474:;
    r0 = (r4) - (0x6du);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r4 = r0;
L_002f1480:;
    r1 = r5;
    r0 = r4;
    r0 = func_003bcb20(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = script_vm_func_00295760(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00223190, 108)
extern "C" u32 script_vm_func_00223190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = ((r0) & 0xFFFFu);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002231d0; }
    r0 = r4;
    r0 = engine_func_00348d58(r0, r1, r2, r3);
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002231f8; }
    r0 = UIQuest_func_0026a02c(r0, r1, r2, r3);
    r0 = r4;
    r0 = script_vm_func_00311618(r0, r1, r2, r3);
L_002231d0:;
    /* nop */
    r0 = script_vm_func_003115f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002231f8; }
    r0 = script_vm_func_00296bd8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
L_002231f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002231fc, 108)
extern "C" u32 script_vm_func_002231fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = ((r0) & 0xFFFFu);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022323c; }
    r0 = r4;
    r0 = engine_func_00349310(r0, r1, r2, r3);
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_00223264; }
    r0 = UIQuest_func_0026a02c(r0, r1, r2, r3);
    r0 = r4;
    r0 = script_vm_func_00215bd8(r0, r1, r2, r3);
L_0022323c:;
    /* nop */
    r0 = script_vm_func_00215ba0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00223264; }
    r0 = script_vm_func_00296bd8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
L_00223264:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230e54, 108)
extern "C" u32 func_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r3;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[1] = r2;
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0xcu);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    r12 = _cfg_rd32((sp + 0x10u));
    r2 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r12);
    r0 = _cfg_rd32((r0 + 0x10u));
    r3 = s[1];
    r1 = r0;
    r0 = 0x2u;
    r0 = func_002bf558(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230f18, 108)
extern "C" u32 ui_func_00230f18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r3;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[1] = r2;
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0xcu);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    r12 = _cfg_rd32((sp + 0x10u));
    r2 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r12);
    r0 = _cfg_rd32((r0 + 0x10u));
    r3 = s[1];
    r1 = r0;
    r0 = 0x2u;
    r0 = ui_func_002bf460(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026c97c, 108)
extern "C" u32 script_vm_func_0026c97c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r2;
    r7 = r1;
    r0 = r1;
    r0 = camp_func_002b4854(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0026c9e4; }
    r0 = 0x0u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    r2 = r6;
    r1 = r4;
    r0 = r5;
    r0 = camp_func_00232cfc(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0026c9e0; }
    r0 = _cfg_rd8((r4 + 0x6eu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0026c9e0; }
    r1 = 0x1u;
    r0 = r7;
    r0 = ui_func_00250fc4(r0, r1, r2, r3);
L_0026c9e0:;
    r0 = r5;
L_0026c9e4:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026e910, 108)
extern "C" u32 __h18_lift_0026e910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_0026e910");
extern "C" u32 __h18_lift_0026e910(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r4 = r0;
    if (N != V) { r4 = r1; }
    r7 = _cfg_rd32((sp + 0x18u));
    if (N != V) { r1 = r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { goto L_0026e978; }
    r0 = (r2) + ((r2 >> 31u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r5 = (r4) - (r1);
    r6 = _cfg_asr32(r0, 1u);
    if (N != V) { r3 = (0x0u) - (r3); }
    r0 = r3;
    r1 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r1) - (r6);
    r1 = r6;
    r0 = (r0) * (r5);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r5) - (r0); }
    r0 = (r4) - (r0);
L_0026e978:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a150c, 108)
extern "C" u32 engine_func_002a150c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r1;
    sp = (sp) - (0xcu);
    r1 = 0x0u;
    r0 = engine_func_002a13d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r4 + 0x330u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a1570; }
    r0 = (r4) + (0x300u);
    r0 = (r0) + (0x31u);
    r0 = engine_func_002c4000(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x331u), r1);
    _cfg_wr32((r4 + 0x335u), r1);
    _cfg_wr32((r4 + 0x339u), r1);
    _cfg_wr32((r4 + 0x33du), r1);
    r2 = (r0) & (0x80000000u); _cfg_logic_f(r2, N, Z);
    _cfg_wr8((r4 + 0x330u), r1);
    if (!N) { goto L_002a1570; }
    r1 = r0;
    r0 = sp;
    r0 = engine_func_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r5 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_002a1570:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c0144, 108)
extern "C" u32 __h18_lift_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0144");
extern "C" u32 __h18_lift_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r7 = r2;
    r2 = _cfg_rd32((sp + 0x20u));
    r8 = r3;
    r6 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002c01b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c01a4; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002c01a4; }
    r1 = (r4) + (r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r5, r0, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_002c01a4; }
    r1 = (r5) + (r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r6 = 0x1u; }
L_002c01a4:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0026ace0, 112)
extern "C" u32 camp_func_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x12u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x3u) : (0x2u);
    u32 t2 = battle_func_002931cc(0x13u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x14u, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x15u, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = battle_func_002931cc(0x16u, 0u, 0u, 0u);
    u32 t9 = (t8 != 0x0u) ? ((t7 + 0x1u)) : (t7);
    u32 t10 = battle_func_002931cc(0x17u, 0u, 0u, 0u);
    u32 t11 = (t10 != 0x0u) ? ((t9 + 0x1u)) : (t9);
    return t11;
}

// DECOMP_FUNC(0x00288310, 112)
extern "C" u32 func_00288310(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x528u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r1 = (r4) + (0x400u); }
    if (Z) { r5 = 0x3u; }
    if (Z) { r1 = (r1) + (0x278u); }
    if (Z) { goto L_0028834c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = (r4) + (0x400u); }
    if (!Z) { r5 = 0x0u; }
    if (Z) { r5 = 0x4u; }
    if (Z) { r1 = (r1) + (0x2b8u); }
L_0028834c:;
    r0 = _cfg_rd8((r4 + 0x5f4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0028837c; }
    r3 = (r4) + (0x530u);
    r2 = 0x0u;
    r0 = r4;
    r0 = ui_func_002bbdac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = ui_func_002bbd58(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5f4u), r5);
L_0028837c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3ba8, 112)
extern "C" u32 ui_func_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x528u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r1 = (r4) + (0x400u); }
    if (Z) { r5 = 0x1u; }
    if (Z) { r1 = (r1) + (0x1f8u); }
    if (Z) { goto L_002c3be4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = (r4) + (0x400u); }
    if (!Z) { r5 = 0x0u; }
    if (Z) { r5 = 0x2u; }
    if (Z) { r1 = (r1) + (0x238u); }
L_002c3be4:;
    r0 = _cfg_rd8((r4 + 0x5f4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_002c3c14; }
    r3 = (r4) + (0x530u);
    r2 = 0x0u;
    r0 = r4;
    r0 = ui_func_002bbdac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = ui_func_002bbd58(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5f4u), r5);
L_002c3c14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f3210, 112)
extern "C" u32 engine_func_002f3210(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = sp;
    r0 = engine_func_002c5e3c(r0, r1, r2, r3);
    r6 = r0;
    r0 = effParts_func_0028c920(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = effParts_func_0025caa8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0x90u), r5);
    r2 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xacu), r0); }
    if (!Z) { r2 = _cfg_rd32((r4 + 0x88u)); }
    if (!Z) { _cfg_wr32((r0 + 0xb0u), r2); }
    if (Z) { _cfg_wr32((r4 + 0x8cu), r0); }
    if (Z) { _cfg_wr32((r0 + 0xb0u), r1); }
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x8u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cdd1c, 116)
extern "C" u32 script_vm_func_002cdd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = engine_func_00289640(t0, 0u, 0u, 0u);
    if (t2 == 0x0u) {
        u32 t3 = ui_func_0028df3c(0x1u, 0u, 0u, 0u);
        u32 t4 = UIQuest_func_0026a02c(t3, 0u, 0u, 0u);
        u32 t5 = script_vm_func_002fec44(t1, 0u, 0u, 0u);
    }
    u32 t6 = script_vm_func_002fec24(t2, 0u, 0u, 0u);
    if (t6 == 0x0u) return t6;
    u32 t7 = script_vm_func_00296bd8(t6, 0u, 0u, 0u);
    u32 t8 = script_vm_func_002b8b78(0x90u, 0u, 0u, 0u);
    u32 t9 = (~(0x0u));
    u32 t10 = ui_func_0028df3c(t9, 0u, 0u, 0u);
    u32 t11 = script_vm_func_0028df0c(0x0u, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ec4bc, 116)
extern "C" u32 func_002ec4bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x114u));
    r6 = 0x0u;
    r5 = r6;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    r0 = _cfg_rd32((r4 + 0x108u));
    if (Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002ec4f8; }
    r0 = 0x120u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
L_002ec4f8:;
    r1 = r5;
    r0 = r4;
    r0 = script_vm_func_0024ecc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ec528; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r4 + 0x128u), r0); }
    r0 = _cfg_rd32((r4 + 0x114u));
    r6 = 0x2u;
    _cfg_wr32((r4 + 0x110u), r0);
L_002ec528:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024efe8, 120)
extern "C" u32 __h18_lift_0024efe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024efe8");
extern "C" u32 __h18_lift_0024efe8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r3 + 0x58u));
    r12 = _cfg_rd32((r3 + 0x54u));
    r0 = (r0) - (r12);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0024f05c; }
    r2 = _cfg_rd32((r3 + 0x8u));
    r0 = 0x0u;
    r5 = _cfg_rd32((r2 + 0x14u));
    r2 = (r2 + 0x14u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r2 = r0; }
    if (!Z) { r2 = (r2) + (r5); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0024f03c; }
    r2 = (r2) + ((r1 << 4u));
    r5 = _cfg_rd32((r2 + 0x28u));
    r2 = (r2 + 0x28u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r5) + (r2); }
L_0024f03c:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r3 + 0x34u));
    r2 = _cfg_rd32((r12 + (r1 << 2u)));
    r1 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = sp;
    r0 = __h18_call_003e971c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
L_0024f05c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026f9f4, 124)
extern "C" u32 camp_func_0026f9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x1cu));
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026fa64; }
    r0 = ui_func_00297920(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = ui_func_00294180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026fa64; }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = sp;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = ui_func_0029411c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[2] = s[0];
    s[1] = s[0];
    r0 = ui_func_002940ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r4) + (0xcu);
    r0 = ui_func_00294054(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = camp_func_0029bc1c(r0, r1, r2, r3);
    r5 = 0x1u;
L_0026fa64:;
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b6d94, 124)
extern "C" u32 battle_func_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_002b6dd8; }
    if (!Z && (N == V)) { goto L_002b6dc4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002b6dd8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    goto L_002b6dd8;
L_002b6dc4:;
    (void)_cfg_sub_f(r0, 0x5cu, N, Z, C, V);
    if (Z) { r1 = 0x4u; }
    if (Z) { goto L_002b6dd8; }
    (void)_cfg_sub_f(r0, 0x5du, N, Z, C, V);
    if (Z) { r1 = 0x3u; }
L_002b6dd8:;
    r0 = 0xau;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = ((r4 << 3u)) - (r4); }
    if (!C) { r0 = (r0) + ((r4 << 4u)); }
    if (!C) { r0 = (r5) + ((r0 << 2u)); }
    if (C) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e990, 132)
extern "C" u32 __h18_lift_0029e990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e990");
extern "C" u32 __h18_lift_0029e990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x3u;
    r0 = _cfg_rd32(r0);
    r7 = 0x0u;
    r4 = r7;
    (void)_cfg_sub_f(r6, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_0029e9d0; }
    r0 = (r0 << 17u);
    r3 = 0x0u;
    r0 = (r0 >> 17u);
    r2 = r3;
    r1 = 0x1u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r4 = r0;
L_0029e9d0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r5);
    r0 = (r0 << 30u);
    r0 = (r0) | ((r1 >> 2u));
    (void)_cfg_sub_f(r6, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_0029ea0c; }
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r5);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x1u;
    r0 = (r0 << 2u);
    r0 = (r0 >> 17u);
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r4 = (r4) + (r0);
L_0029ea0c:;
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

// DECOMP_FUNC(0x002b5318, 132)
extern "C" u32 __h18_lift_002b5318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5318");
extern "C" u32 __h18_lift_002b5318(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r1;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    sp = (sp) - (0x10u);
    r4 = 0x0u;
    if (Z) { goto L_002b5390; }
    r12 = _cfg_rd32((r1 + 0xcu));
    r0 = (r1) + (0xcu);
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r3; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b535c; }
    r12 = _cfg_rd32(r0);
    _cfg_logic_f((r12) & (0x80000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_002b535c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b5390; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x4u), r3);
    r0 = __h18_call_0013f6ec(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = sp;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x80000004u); }
L_002b5390:;
    sp = (sp) + (0x10u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00231e38, 136)
extern "C" u32 __h18_lift_00231e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231e38");
extern "C" u32 __h18_lift_00231e38(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    r0 = __h18_call_0027f684(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0xb4u, N, Z, C, V);
    if (Z) { goto L_00231eb8; }
    if (!Z && (N == V)) { goto L_00231e84; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00231eb4; }
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { r4 = 0x3u; }
    if (Z) { goto L_00231eb8; }
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
    if (Z) { goto L_00231eb8; }
    (void)_cfg_sub_f(r0, 0x87u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    goto L_00231eb8;
L_00231e84:;
    (void)_cfg_sub_f(r0, 0xe1u, N, Z, C, V);
    if (Z) { r4 = 0x7u; }
    if (Z) { goto L_00231eb8; }
    r0 = (r0) - (0x100u);
    r0 = _cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r4 = 0x6u; }
    if (Z) { goto L_00231eb8; }
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { r4 = 0x5u; }
    if (Z) { goto L_00231eb8; }
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (!Z) { goto L_00231eb8; }
L_00231eb4:;
    r4 = 0x4u;
L_00231eb8:;
    r0 = r4;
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

// DECOMP_FUNC(0x002bb804, 136)
extern "C" u32 __h18_lift_002bb804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb804");
extern "C" u32 __h18_lift_002bb804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3; _cfg_logic_f(r5, N, Z);
    sp = (sp) - (0xcu);
    r7 = r0;
    r9 = r1;
    r6 = r2;
    r8 = 0x0u;
    if (Z) { goto L_002bb87c; }
L_002bb824:;
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x4u), r5);
    r1 = (r0) & ~(0x1u);
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002a4df0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_002bb884; }
    r1 = (r7) + (0x4u);
    r12 = _cfg_rd32((sp + 0x8u));
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r8 = (r8) + (r12);
    r0 = _cfg_add_f(r0, r12, N, Z, C, V);
    r4 = (r3) + (_cfg_asr32(r12, 31u)) + (C ? 1u : 0u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (Z) { goto L_002bb87c; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (r12); }
    if (!Z) { r5 = (r5) - (r12); }
    if (!Z) { goto L_002bb824; }
L_002bb87c:;
    r0 = 0x0u;
    _cfg_wr32(r9, r8);
L_002bb884:;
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

// DECOMP_FUNC(0x002c5190, 136)
extern "C" u32 func_002c5190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r4 = r1;
    r6 = r7;
    r0 = ui_func_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c51dc; }
    r0 = _cfg_rd32((r5 + 0x528u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x248u); }
    if (Z) { r6 = (r4) + (0x208u); }
    if (Z) { goto L_002c51e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x2f8u); }
    if (Z) { r6 = (r4) + (0x2b8u); }
    if (Z) { goto L_002c51e4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002c51e4; }
L_002c51dc:;
    r7 = (r4) + (0xa8u);
    r6 = (r4) + (0x68u);
L_002c51e4:;
    r3 = (r5) + (0x530u);
    r2 = r6;
    r1 = r7;
    r0 = r5;
    r0 = ui_func_002bbdac(r0, r1, r2, r3);
    r1 = (r5) + (0x1000u);
    r0 = _cfg_rd32((r5 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = ui_func_002bbd58(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32((r5 + 0x6f8u), r4);
    _cfg_wr8((r5 + 0x5f4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00225678, 140)
extern "C" u32 __h18_lift_00225678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225678");
extern "C" u32 __h18_lift_00225678(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r1 = _cfg_rd32((sp + 0x30u));
    r6 = r0;
    r0 = 0x0u;
    r8 = _cfg_rd32((sp + 0x3cu));
    r5 = r3;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = r2;
    r3 = r0;
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_00239d2c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002256fc; }
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = r8;
    r1 = (sp) + (0x34u);
    _cfg_wr32(r4, r0);
    r0 = (r4) + (0x4u);
    r0 = __h18_call_0035a420(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002256fc; }
    r3 = r4;
    r2 = r5;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_00239dec(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
L_002256fc:;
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

// DECOMP_FUNC(0x002939a4, 140)
extern "C" u32 __h18_lift_002939a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002939a4");
extern "C" u32 __h18_lift_002939a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    _cfg_wr8((r4 + 0x22u), r1);
    r0 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r2);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0023e590(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = _cfg_rd32(sp);
    r0 = (r0) - (r1);
    r0 = (r0 << 12u);
    r2 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r2 >> 29u));
    r0 = _cfg_asr32(r0, 3u);
    _cfg_wr32((r4 + 0x8u), r0);
    r2 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) - (r2);
    r0 = (r0 << 12u);
    r3 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r3 >> 29u));
    r0 = _cfg_asr32(r0, 3u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = (r1 << 12u);
    r1 = (r2 << 12u);
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac42c, 140)
extern "C" u32 engine_func_002ac42c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x18u;
    r0 = func_001500a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac4b4; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = r0;
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    r3 = (r4) + (0x8u);
    r2 = (r0) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x8u), r2);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0xcu));
    r2 = (r4) + (0xcu);
    r0 = (r4) + (0x8u);
    r0 = func_002acb8c(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    r1 = (r5) + (0x8u);
    r2 = r4;
    r0 = engine_func_002bf774(r0, r1, r2, r3);
    r0 = 0x1u;
L_002ac4b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022100c, 144)
extern "C" u32 camp_func_0022100c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = 0x0u;
    if (Z) { goto L_0022108c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = camp_func_0024ec64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (~(0x0u)); }
    if (Z) { goto L_0022108c; }
    r0 = ((r4) & 0xFFFFu);
    r0 = camp_func_0029bf90(r0, r1, r2, r3);
    r4 = r0;
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00221088; }
    r0 = r4;
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00221088; }
    r0 = r4;
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022108c; }
L_00221088:;
    r5 = 0x1u;
L_0022108c:;
    r0 = r5;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00248818, 144)
extern "C" u32 engine_func_00248818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002c2b1c(r0, r1, r2, r3);
    r1 = ((r5 << 4u)) - (r5);
    r2 = (r0) + ((r1 << 3u));
    r3 = (r2) + ((r4 << 3u));
    r1 = 0x1u;
    r12 = _cfg_rd8((r3 + 0x3cu));
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r3 + 0x42u), r1); }
    r3 = (r4) - (0x1u);
    r3 = (r2) + ((r3 << 3u));
    r12 = _cfg_rd8((r3 + 0x3cu));
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r3 + 0x42u), r1); }
    r3 = (r4) + (0x1u);
    r2 = (r2) + ((r3 << 3u));
    r3 = _cfg_rd8((r2 + 0x3cu));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r2 + 0x42u), r1); }
    r2 = (r5) - (0x1u);
    r2 = ((r2 << 4u)) - (r2);
    r2 = (r0) + ((r2 << 3u));
    r2 = (r2) + ((r4 << 3u));
    r3 = _cfg_rd8((r2 + 0x3cu));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r2 + 0x42u), r1); }
    r2 = (r5) + (0x1u);
    r2 = ((r2 << 4u)) - (r2);
    r0 = (r0) + ((r2 << 3u));
    r0 = (r0) + ((r4 << 3u));
    r2 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 + 0x42u), r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a014, 148)
extern "C" u32 __h18_lift_0021a014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a014");
extern "C" u32 __h18_lift_0021a014(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r1;
    r1 = r2; _cfg_logic_f(r1, N, Z);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    sp = (sp) - (0xcu);
    r5 = r0;
    if (Z) { goto L_0021a03c; }
    r0 = __h18_call_002502e8(r0, r1, r2, r3);
    goto L_0021a044;
L_0021a03c:;
    /* nop/hint */
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
L_0021a044:;
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { goto L_0021a06c; }
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32(sp, s[16]);
    r2 = 0x2u;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_00250108(r0, r1, r2, r3);
L_0021a06c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021a09c; }
    r0 = _cfg_rd32(r4);
    r2 = 0x2u;
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = r5;
    r0 = __h18_call_0024ffbc(r0, r1, r2, r3);
L_0021a09c:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x0023d2b4, 148)
extern "C" u32 __h18_lift_0023d2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d2b4");
extern "C" u32 __h18_lift_0023d2b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xacu);
    r5 = r0;
    r4 = r1;
    r0 = sp;
    r0 = __h18_call_00357530(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((sp + 0x1cu), r0);
    r1 = _cfg_rd32((r4 + 0x30u));
    r2 = 0x1u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr8((sp + 0x8u), r1);
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr8((sp + 0x9u), r1);
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr8((sp + 0xau), r1);
    r1 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    _cfg_wr8((sp + 0xbu), r1);
    r1 = _cfg_rd32((r4 + 0x3cu));
    _cfg_wr8((sp + 0x58u), r0);
    _cfg_wr8((sp + 0x7cu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    _cfg_wr8((sp + 0xcu), r1);
    _cfg_wr8((sp + 0xa0u), r0);
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_003e0530(r0, r1, r2, r3);
    sp = (sp) + (0xacu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f3120, 156)
extern "C" u32 __h18_lift_002f3120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f3120");
extern "C" u32 __h18_lift_002f3120(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_0025caa8(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0xc0u;
    r1 = r6;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = 0x90u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x84u), r1);
    _cfg_wr8((r4 + 0x88u), r0);
    r7 = 0x0u;
    _cfg_wr8((r4 + 0x89u), r7);
    r0 = r4;
    _cfg_wr8((r4 + 0x8au), r7);
    r0 = __h18_call_002a3ff8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x98u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x98u), r0);
    r0 = _cfg_rd32((r6 + 0x90u));
    _cfg_wr32((r4 + 0x90u), r0);
    r0 = _cfg_rd32((r6 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0xb0u), r4); }
    if (!Z) { r1 = _cfg_rd32((r6 + 0xacu)); }
    if (!Z) { _cfg_wr32((r4 + 0xacu), r1); }
    if (Z) { _cfg_wr32((r4 + 0xacu), r7); }
    if (Z) { _cfg_wr32((r5 + 0x88u), r4); }
    _cfg_wr32((r6 + 0xacu), r4);
    _cfg_wr32((r4 + 0xb0u), r6);
    r0 = _cfg_rd32((r5 + 0x80u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x80u), r0);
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
