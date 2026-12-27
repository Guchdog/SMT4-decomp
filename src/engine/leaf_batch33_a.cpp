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

extern "C" u32 __h18_call_0023610c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023610c"); // 0x0023610c
extern "C" u32 __h18_call_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc"); // 0x002358dc
extern "C" u32 __h18_call_003eb2a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb2a4"); // 0x003eb2a4
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_002a3428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3428"); // 0x002a3428


extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_00235dbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235dbc"); // 0x00235dbc
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770"); // 0x002b7770
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_0037a4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a4b8"); // 0x0037a4b8


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8


extern "C" u32 __h18_call_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a08"); // 0x00235a08
extern "C" u32 __h18_call_00235ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00235ac4"); // 0x00235ac4
extern "C" u32 __h18_call_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235ddc"); // 0x00235ddc
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_0037fcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fcc8"); // 0x0037fcc8
extern "C" u32 __h18_call_0038007c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038007c"); // 0x0038007c
extern "C" u32 __h18_call_003fb4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb4ec"); // 0x003fb4ec


extern "C" u32 __h18_call_002b5c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5c40"); // 0x002b5c40


extern "C" u32 __h18_call_00155748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155748"); // 0x00155748
extern "C" u32 __h18_call_001557dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001557dc"); // 0x001557dc
extern "C" u32 __h18_call_00155808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155808"); // 0x00155808
extern "C" u32 __h18_call_0015582c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015582c"); // 0x0015582c
extern "C" u32 __h18_call_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d188"); // 0x0023d188
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a4528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4528"); // 0x002a4528
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00"); // 0x002c6c00
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780
extern "C" u32 __h18_call_0034dff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034dff8"); // 0x0034dff8
extern "C" u32 __h18_call_0034ed9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ed9c"); // 0x0034ed9c
extern "C" u32 __h18_call_0034ee20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ee20"); // 0x0034ee20
extern "C" u32 __h18_call_003560bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003560bc"); // 0x003560bc
extern "C" u32 __h18_call_003e6a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6a44"); // 0x003e6a44


extern "C" u32 __h18_call_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0"); // 0x00139ae0
extern "C" u32 __h18_call_0023b834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b834"); // 0x0023b834
extern "C" u32 __h18_call_0023b934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023b934"); // 0x0023b934
extern "C" u32 __h18_call_002a86e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a86e4"); // 0x002a86e4
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_00347190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00347190"); // 0x00347190
extern "C" u32 __h18_call_0035532c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0035532c"); // 0x0035532c
extern "C" u32 __h18_call_0035fd8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035fd8c"); // 0x0035fd8c
extern "C" u32 __h18_call_003602e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003602e0"); // 0x003602e0
extern "C" u32 __h18_call_00395a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395a4c"); // 0x00395a4c


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_0034f30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034f30c"); // 0x0034f30c
extern "C" u32 __h18_call_0034f978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f978"); // 0x0034f978
extern "C" u32 __h18_call_003f5428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5428"); // 0x003f5428


extern "C" u32 __h18_call_0018bfd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0018bfd8"); // 0x0018bfd8
extern "C" u32 __h18_call_001eca68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eca68"); // 0x001eca68
extern "C" u32 __h18_call_002250e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002250e8"); // 0x002250e8
extern "C" u32 __h18_call_002420c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002420c8"); // 0x002420c8
extern "C" u32 __h18_call_0026c9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c9e8"); // 0x0026c9e8
extern "C" u32 __h18_call_0026ca24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca24"); // 0x0026ca24
extern "C" u32 __h18_call_0028c0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0a8"); // 0x0028c0a8
extern "C" u32 __h18_call_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0b8"); // 0x0028c0b8
extern "C" u32 __h18_call_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec"); // 0x0028c0ec
extern "C" u32 __h18_call_0028c124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c124"); // 0x0028c124
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c92c"); // 0x0033c92c


extern "C" u32 __h18_call_001d2460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_001d2460"); // 0x001d2460
extern "C" u32 __h18_call_00232a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232a54"); // 0x00232a54
extern "C" u32 __h18_call_00232ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232ab4"); // 0x00232ab4
extern "C" u32 __h18_call_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262bd4"); // 0x00262bd4
extern "C" u32 __h18_call_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262c1c"); // 0x00262c1c
extern "C" u32 __h18_call_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5e10"); // 0x002b5e10
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_00356874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356874"); // 0x00356874
extern "C" u32 __h18_call_003650cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003650cc"); // 0x003650cc
extern "C" u32 __h18_call_00379c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379c24"); // 0x00379c24
extern "C" u32 __h18_call_0037a3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a3fc"); // 0x0037a3fc
extern "C" u32 __h18_call_0037bc48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc48"); // 0x0037bc48
extern "C" u32 __h18_call_0037cbf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037cbf8"); // 0x0037cbf8
extern "C" u32 __h18_call_003e698c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e698c"); // 0x003e698c
extern "C" u32 __h18_call_003e69dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e69dc"); // 0x003e69dc



extern "C" u32 __h18_call_0015dadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dadc"); // 0x0015dadc
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b1f8"); // 0x0022b1f8
extern "C" u32 __h18_call_0022df64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022df64"); // 0x0022df64
extern "C" u32 __h18_call_0023077c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023077c"); // 0x0023077c
extern "C" u32 __h18_call_00231318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231318"); // 0x00231318
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_00235ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00235ac4"); // 0x00235ac4
extern "C" u32 __h18_call_00237ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00237ad4"); // 0x00237ad4
extern "C" u32 __h18_call_00241b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b74"); // 0x00241b74
extern "C" u32 __h18_call_00245414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00245414"); // 0x00245414
extern "C" u32 __h18_call_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5ec"); // 0x0024c5ec
extern "C" u32 __h18_call_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c60c"); // 0x0024c60c
extern "C" u32 __h18_call_0024fab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonTrack_func_0024fab8"); // 0x0024fab8
extern "C" u32 __h18_call_0024fd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024fd10"); // 0x0024fd10
extern "C" u32 __h18_call_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c110"); // 0x0025c110
extern "C" u32 __h18_call_00263978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_ShowMessage"); // 0x00263978
extern "C" u32 __h18_call_00269404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBehavior_func_00269404"); // 0x00269404
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7cc"); // 0x0026b7cc
extern "C" u32 __h18_call_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dd94"); // 0x0027dd94
extern "C" u32 __h18_call_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e9e4"); // 0x0027e9e4
extern "C" u32 __h18_call_0027ea24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ea24"); // 0x0027ea24
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00292310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00292310"); // 0x00292310
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297178"); // 0x00297178
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029dc00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dc00"); // 0x0029dc00
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5e10"); // 0x002b5e10
extern "C" u32 __h18_call_002b5f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5f6c"); // 0x002b5f6c
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002baca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002baca8"); // 0x002baca8
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbd58"); // 0x002bbd58
extern "C" u32 __h18_call_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac"); // 0x002bbdac
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdbcc"); // 0x002bdbcc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1a48"); // 0x002c1a48
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1f44"); // 0x002c1f44
extern "C" u32 __h18_call_002c1fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c1fa4"); // 0x002c1fa4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c68bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c68bc"); // 0x002c68bc
extern "C" u32 __h18_call_0030f244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030f244"); // 0x0030f244
extern "C" u32 __h18_call_003560dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003560dc"); // 0x003560dc
extern "C" u32 __h18_call_00356b3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356b3c"); // 0x00356b3c
extern "C" u32 __h18_call_0035b0a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b0a4"); // 0x0035b0a4
extern "C" u32 __h18_call_0035fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fc3c"); // 0x0035fc3c
extern "C" u32 __h18_call_0035fdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fdfc"); // 0x0035fdfc
extern "C" u32 __h18_call_003769cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003769cc"); // 0x003769cc
extern "C" u32 __h18_call_00376b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376b4c"); // 0x00376b4c
extern "C" u32 __h18_call_0037bb60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bb60"); // 0x0037bb60
extern "C" u32 __h18_call_0037c424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c424"); // 0x0037c424
extern "C" u32 __h18_call_0037f544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f544"); // 0x0037f544
extern "C" u32 __h18_call_0037f980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f980"); // 0x0037f980
extern "C" u32 __h18_call_003899b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003899b4"); // 0x003899b4
extern "C" u32 __h18_call_00389a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389a84"); // 0x00389a84
extern "C" u32 __h18_call_003a9660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a9660"); // 0x003a9660
extern "C" u32 __h18_call_003a9868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a9868"); // 0x003a9868


extern "C" u32 engine_func_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138f5c


// Batch 33 A: raw ARM/Thumb encodings with explicit bounded return/data tails.

// DECOMP_FUNC(0x00395fd8, 112)
extern "C" u32 __h18_lift_00395fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00395fd8");
extern "C" u32 __h18_lift_00395fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = 0x66666667u;
    r4 = (r0) + (0x24u);
    r0 = _cfg_rd32((r0 + 0x58u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 2u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r0 = _cfg_add_f(r0, (r1 << 1u), N, Z, C, V);
    if (Z) { r0 = r5; }
    if (Z) { r0 = __h18_call_00395a4c(r0, r1, r2, r3); }
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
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

// DECOMP_FUNC(0x00398b80, 112)
extern "C" u32 __h18_lift_00398b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00398b80");
extern "C" u32 __h18_lift_00398b80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x308u);
    r1 = 0x0u;
    r5 = r0;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x394u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xa4u), r0);
    _cfg_wr32((r4 + 0xacu), r0);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398bec; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398bec; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x2u;
    return __h18_call_00297178(r0, r1, r2, r3);
L_00398bec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8aa4, 112)
extern "C" u32 __h18_lift_003a8aa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a8aa4");
extern "C" u32 __h18_lift_003a8aa4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a8b0c; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5a4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a8af0; }
    r0 = 0x97u;
    _cfg_wr32((r4 + 0x594u), r0);
    r0 = r4;
    r0 = __h18_call_003a9868(r0, r1, r2, r3);
L_003a8ad8:;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
L_003a8af0:;
    r0 = 0x1fu;
    _cfg_wr32((r4 + 0x594u), r0);
    r0 = r4;
    r0 = __h18_call_003a9660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a8ad8;
L_003a8b0c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acc2c, 112)
extern "C" u32 __h18_lift_003acc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003acc2c");
extern "C" u32 __h18_lift_003acc2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43d9e0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (C) { r1 = 0x4u; }
    if (C) { _cfg_wr8((r0 + 0x1fu), r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e64f0, 112)
extern "C" u32 __h18_lift_003e64f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64f0");
extern "C" u32 __h18_lift_003e64f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    r3 = 0x1u;
    r1 = r5;
    r2 = r5;
    r12 = 0x2u;
    r6 = r3;
L_003e6510:;
    _cfg_logic_f((r4) & (((r2 >= 32u) ? 0u : (r6 << (r2 & 31u)))), N, Z);
    if (Z) { goto L_003e6524; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (Z) { r5 = 0x1u; }
L_003e6524:;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003e6510; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6550; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6550; }
    r0 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_003e6550:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = 0x3f800000u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f5980, 112)
extern "C" u32 __h18_lift_003f5980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5980");
extern "C" u32 __h18_lift_003f5980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = 0x44e918u;
    r4 = r1;
    r5 = r2;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003f59e8; }
    r0 = 0x1cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f59e8; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = (r0) + (0x10u);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    _cfg_wr32(r6, r0);
    r0 = 0x1u;
L_003f59e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030f610, 116)
extern "C" u32 __h18_lift_0030f610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030f610");
extern "C" u32 __h18_lift_0030f610(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x29u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r6) + ((r4 << 3u)); }
    if (!C) { goto L_0030f67c; }
    r6 = 0x433158u;
    r2 = 0x1u;
    r1 = 0x23u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0030f67c; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_003899b4(r0, r1, r2, r3);
L_0030f67c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003112b4, 116)
extern "C" u32 __h18_lift_003112b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003112b4");
extern "C" u32 __h18_lift_003112b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    if (Z) { r6 = 0x0u; }
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    if (Z) { r4 = 0x0u; }
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (Z) { r5 = 0x0u; }
    r0 = 0x3u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (!Z) { r0 = __h18_call_00245414(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { r0 = __h18_call_00245414(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5u; }
    if (!Z) { r0 = __h18_call_00245414(r0, r1, r2, r3); }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00364f04, 116)
extern "C" u32 __h18_lift_00364f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00364f04");
extern "C" u32 __h18_lift_00364f04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x420e18u;
    _cfg_wr32(r4, r0);
    r0 = (r4) + (0x208u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xcu), r0); }
    if (!Z) { _cfg_wr32((r4 + 0x14u), r0); }
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x10u), r0); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x1cu), r0); }
    if (!Z) { _cfg_wr32((r4 + 0x20u), r0); }
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x24u), r0); }
    if (!Z) { _cfg_wr32((r4 + 0x28u), r0); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036f91c, 116)
extern "C" u32 __h18_lift_0036f91c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f91c");
extern "C" u32 __h18_lift_0036f91c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f938; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000011u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r2 = r0; }
    if (Z) { goto L_0036f93c; }
L_0036f938:;
    r2 = 0x0u;
L_0036f93c:;
    r1 = _cfg_rd32((r2 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f984; }
    _cfg_wr32((r2 + 0x2cu), r0);
    r12 = _cfg_rd32((r2 + 0x38u));
    r1 = (r2) + (0x38u);
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r12); }
    if (Z) { r1 = r3; }
    r2 = _cfg_rd32((r2 + 0x30u));
    r12 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x1cu), r3); }
    if (!Z) { goto L_0036f984; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x2010000u; }
    return __h18_call_0023610c(r0, r1, r2, r3);
L_0036f984:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036fa40, 116)
extern "C" u32 __h18_lift_0036fa40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fa40");
extern "C" u32 __h18_lift_0036fa40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fa5c; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000021u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r2 = r0; }
    if (Z) { goto L_0036fa60; }
L_0036fa5c:;
    r2 = 0x0u;
L_0036fa60:;
    r1 = _cfg_rd32((r2 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036faa8; }
    _cfg_wr32((r2 + 0x2cu), r0);
    r12 = _cfg_rd32((r2 + 0x38u));
    r1 = (r2) + (0x38u);
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r12); }
    if (Z) { r1 = r3; }
    r2 = _cfg_rd32((r2 + 0x30u));
    r12 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x1cu), r3); }
    if (!Z) { goto L_0036faa8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x2010000u; }
    return __h18_call_0023610c(r0, r1, r2, r3);
L_0036faa8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e8cc, 116)
extern "C" u32 engine_func_0037e8cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = engine_func_00138f5c(t0, a1, a2, a3);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xeu)) = static_cast<u8>(0x0u);
    u32 t2 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    *reinterpret_cast<u8*>((a0 + 0xfu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x10u)) = static_cast<u8>(0x0u);
    u32 t3 = 0x0u; f32 f1; __builtin_memcpy(&f1, &t3, 4);
    *reinterpret_cast<f32*>((a0 + 0x14u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x18u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x1cu)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x20u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x24u)) = f1;
    *reinterpret_cast<u8*>((a0 + 0x2eu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x2cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<f32*>((a0 + 0x28u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x30u)) = f1;
    *reinterpret_cast<u8*>((a0 + 0x34u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x35u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<f32*>((a0 + 0x38u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x3cu)) = f1;
    *reinterpret_cast<u32*>((a0 + 0x40u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0037e958, 116)
extern "C" u32 __h18_lift_0037e958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037e958");
extern "C" u32 __h18_lift_0037e958(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x58u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = (r5) + (0x10u);
    r1 = (r5) + (0x14u);
    r2 = (r4) + (0x58u);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0015dadc(r0, r1, r2, r3);
    r4 = (r4) + (0x58u);
    r5 = (r5) + (0x8u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r6 = 0x7fffu; }
    if (Z) { goto L_0037e9c4; }
L_0037e9a0:;
    r0 = _cfg_rd32((r4 - 0x18u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0037e9c4; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { r0 = (r4) - (0x58u); }
    if (!Z) { r0 = __h18_call_0037c424(r0, r1, r2, r3); }
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0037e9a0; }
L_0037e9c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381324, 116)
extern "C" u32 __h18_lift_00381324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381324");
extern "C" u32 __h18_lift_00381324(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r5 = _cfg_rd32((r0 + 0xcu));
    r9 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00381388; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x68u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00381384; }
L_00381354:;
    r6 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + (r6 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00381378; }
    r1 = sp;
    r0 = 0x1u;
    r0 = __h18_call_003f5428(r0, r1, r2, r3);
    _cfg_wr32((r5 + (r6 << 2u)), r9);
L_00381378:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00381354; }
L_00381384:;
    _cfg_wr32((r8 + 0xcu), r9);
L_00381388:;
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r8 + 0x4u), r9);
    _cfg_wr32((r8 + 0x8u), r9);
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

// DECOMP_FUNC(0x00396178, 116)
extern "C" u32 func_00396178(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421f64u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(a1);
    *reinterpret_cast<u32*>((a0 + 0x24u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x68u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x6cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x70u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x14u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<f32*>((a0 + 0x28u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x2cu)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x30u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x40u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x44u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x48u)) = f0;
    u32 t1 = 0x3f800000u; f32 f1; __builtin_memcpy(&f1, &t1, 4);
    *reinterpret_cast<f32*>((a0 + 0x4cu)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x50u)) = f1;
    *reinterpret_cast<f32*>((a0 + 0x54u)) = f1;
    return a0;
}

// DECOMP_FUNC(0x003e85ec, 116)
extern "C" u32 __h18_lift_003e85ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e85ec");
extern "C" u32 __h18_lift_003e85ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r6 = (r0) + (0x4u);
    r12 = 0x0u;
    r4 = _cfg_rd32(r6);
    r2 = 0x3u;
    r0 = r12;
    r1 = r12;
    r3 = 0x4u;
    r5 = 0x1u;
L_003e8610:;
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r5 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_003e8624; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (Z) { r12 = 0x1u; }
L_003e8624:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003e8610; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8650; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8650; }
    r0 = (r6) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_003e8650:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = 0x3f800000u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030f3a0, 120)
extern "C" u32 __h18_lift_0030f3a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030f3a0");
extern "C" u32 __h18_lift_0030f3a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0024c60c(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_0024fd10(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0xcu));
    r4 = r0;
    r2 = r6;
    r0 = __h18_call_0024fab8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    r7 = _cfg_rd16((r5 + 0xcu));
    r6 = (r6) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = ((r7) & 0xFFFFu);
    r1 = _cfg_rd32(r4);
    r2 = r6;
    r0 = __h18_call_00269404(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = r5;
    r0 = __h18_call_0024c5ec(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0030f410; }
    r1 = _cfg_rd16((r5 + 0x1cu));
    r0 = r4;
    r0 = __h18_call_0030f244(r0, r1, r2, r3);
L_0030f410:;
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

// DECOMP_FUNC(0x0030f684, 120)
extern "C" u32 __h18_lift_0030f684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030f684");
extern "C" u32 __h18_lift_0030f684(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2u;
    r0 = 0x29u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r6) + ((r0 << 3u)); }
    if (!C) { goto L_0030f6f4; }
    r6 = 0x433158u;
    r2 = 0x2u;
    r1 = 0x23u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_0030f6f4; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389a84(r0, r1, r2, r3);
L_0030f6f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377008, 120)
extern "C" u32 __h18_lift_00377008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377008");
extern "C" u32 __h18_lift_00377008(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd32((r2 + 0x18u));
    sp = (sp) - (0x30u);
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32((sp + 0x8u), s[1]);
    _cfg_wr32((sp + 0xcu), s[1]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x1cu), s[0]);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x20u), s[0]);
    _cfg_logic_f((r12) & (0x2u), N, Z);
    r12 = 0x1000000u;
    _cfg_wr32((sp + 0x28u), r4);
    _cfg_wr32((sp + 0x24u), r4);
    _cfg_wr32((sp + 0x2cu), r4);
    if (!Z) { r12 = (r12) | (_cfg_asr32(r12, 23u)); }
    r4 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r12);
    r12 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r12 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037a354, 120)
extern "C" u32 __h18_lift_0037a354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a354");
extern "C" u32 __h18_lift_0037a354(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x2b00u);
    r0 = _cfg_rd8((r0 + 0xcau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a3c4; }
    r0 = 0x2bcau;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0xd50u);
    r0 = __h18_call_0037cbf8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00379c24(r0, r1, r2, r3);
    r0 = 0x2980u;
    r1 = (r4) + (0xd4u);
    r5 = _cfg_rd32((r0 + r4));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r5) + (0x14u);
    r1 = (r5) + (0x18u);
    r2 = (r4) + (0xd4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
L_0037a3c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037eeec, 120)
extern "C" u32 __h18_lift_0037eeec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037eeec");
extern "C" u32 __h18_lift_0037eeec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x60u));
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_0037a4b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037ef3c; }
L_0037ef14:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r5) + ((r0 << 6u));
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002b4e44(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037ef14; }
L_0037ef3c:;
    r0 = _cfg_rd8((r5 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037ef60; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r5) + (0x44u);
    /* nop/hint */
    r0 = __h18_call_002b7770(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r0);
L_0037ef60:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032c8d0, 124)
extern "C" u32 __h18_lift_0032c8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032c8d0");
extern "C" u32 __h18_lift_0032c8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { goto L_0032c8f8; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0xfu;
    r2 = 0x0u;
    r0 = (~(0x0u));
    return __h18_call_00292310(r0, r1, r2, r3);
L_0032c8f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = _cfg_rd8(r0);
    r1 = _cfg_rd8(r1);
    r0 = (r0) - (r1);
    return r0;
    r1 = _cfg_rd16(r1);
    r0 = _cfg_rd16(r0);
    r0 = (r1) - (r0);
    return r0;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    return r0;
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00340958, 124)
extern "C" u32 __h18_lift_00340958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00340958");
extern "C" u32 __h18_lift_00340958(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r1);
    if (N != V) { s[1] = _cfg_rd32((r0 + 0x18u)); }
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1])); }
    if (N != V) { goto L_0034099c; }
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_003409a0; }
    r2 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = _cfg_rd32((r0 + 0x1cu)); }
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1])); }
    if (Z || (N != V)) { goto L_003409a0; }
L_0034099c:;
    _cfg_wr32((r0 + 0x8u), s[0]);
L_003409a0:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x8u), s[0]); }
    if (!Z && (N == V)) { goto L_003409c8; }
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[0] = s[1]; }
    _cfg_wr32((r0 + 0x8u), s[0]);
L_003409c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003474b0, 124)
extern "C" u32 __h18_lift_003474b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003474b0");
extern "C" u32 __h18_lift_003474b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00347528; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x3dcu);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { goto L_00347514; }
    r0 = r4;
    r0 = __h18_call_00347190(r0, r1, r2, r3);
    r6 = _cfg_rd32((r4 + 0x18u));
    r7 = (r6 << 1u);
    r0 = r7;
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x48u));
    r8 = r0;
    r2 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r8;
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = 0x0u;
    _cfg_wr8((r5 + 0x8u), r1);
L_00347514:;
    r2 = r5;
    r1 = (r4) + (0x4cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0023b934(r0, r1, r2, r3);
L_00347528:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034eda4, 124)
extern "C" u32 __h18_lift_0034eda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034eda4");
extern "C" u32 __h18_lift_0034eda4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (C) { goto L_0034ee14; }
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = ((r4 << 3u)) - (r4);
    r6 = 0x0u;
    r4 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034ede8; }
    r0 = __h18_call_002bd620(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_0034ede8:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034ee08; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
L_0034ee08:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4c40f8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0034ee14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354d98, 124)
extern "C" u32 __h18_lift_00354d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354d98");
extern "C" u32 __h18_lift_00354d98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = 0x44e650u;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xc92044e7u; }
    if (!Z) { goto L_00354e08; }
    r1 = 0x4u;
    r0 = sp;
    r0 = __h18_call_00356874(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00354e04; }
    r3 = 0x0u;
    r1 = _cfg_rd32(sp);
    r2 = r3;
    r0 = r6;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    if (N == V) { _cfg_wr32((r4 + 0x8u), r0); }
    if (N == V) { goto L_00354e04; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00354e04:;
    r0 = r5;
L_00354e08:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037db2c, 124)
extern "C" u32 __h18_lift_0037db2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037db2c");
extern "C" u32 __h18_lift_0037db2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    r4 = r0;
    r5 = r2;
    if (Z) { r0 = __h18_call_00235ddc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037db60; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x20u));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037db60:;
    r0 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x138u)); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x138u)); }
    if (Z) { _cfg_wr32((r5 + 0xc4u), r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037db90; }
L_0037db7c:;
    r1 = _cfg_rd32((r0 + 0x138u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0037db94; }
    r1 = _cfg_rd32((r4 + 0x138u));
    _cfg_wr32((r0 + 0x138u), r1);
L_0037db90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0037db94:;
    r0 = r1;
    r1 = _cfg_rd32((r1 + 0x138u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037db7c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037dba8, 124)
extern "C" u32 __h18_lift_0037dba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037dba8");
extern "C" u32 __h18_lift_0037dba8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r5 + 0xc4u)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037dc20; }
L_0037dbc4:;
    r0 = _cfg_rd32((r4 + 0x120u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x120u), r0); }
    r1 = _cfg_rd32((r4 + 0x120u));
    r0 = r4;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037dbfc; }
    r1 = _cfg_rd8((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_0037dbfc; }
    r1 = _cfg_rd8((r5 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0038007c(r0, r1, r2, r3); }
L_0037dbfc:;
    r0 = _cfg_rd8((r4 + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037dc14; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0037fcc8(r0, r1, r2, r3);
L_0037dc14:;
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037dbc4; }
L_0037dc20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e1f0, 124)
extern "C" u32 __h18_lift_0037e1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e1f0");
extern "C" u32 __h18_lift_0037e1f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x42199cu;
    _cfg_wr32(r5, r0);
    r0 = r5;
    r0 = __h18_call_00235ac4(r0, r1, r2, r3);
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e234; }
L_0037e218:;
    r0 = _cfg_rd8((r4 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00235a08(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037e218; }
L_0037e234:;
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e254; }
L_0037e240:;
    r0 = r4;
    r0 = __h18_call_00235ddc(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037e240; }
L_0037e254:;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0xc4u), r0);
    _cfg_wr8((r5 + 0x5u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038e510, 124)
extern "C" u32 __h18_lift_0038e510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0038e510");
extern "C" u32 __h18_lift_0038e510(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0038e568; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0038e564; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038e564; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r5 = 0x0u;
    r1 = 0x2u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038e564; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_0038e564:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0038e568:;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039496c, 124)
extern "C" u32 __h18_lift_0039496c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039496c");
extern "C" u32 __h18_lift_0039496c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x43988cu; }
    if (Z) { r1 = 0x0u; }
    if (!Z) { goto L_003949e0; }
L_0039498c:;
    r0 = (r2) + ((r1 << 4u));
    r3 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_003949d4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003949e0; }
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003949e0; }
    r0 = 0x2u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c1f44(r0, r1, r2, r3);
L_003949d4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0039498c; }
L_003949e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b9458, 124)
extern "C" u32 __h18_lift_003b9458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9458");
extern "C" u32 __h18_lift_003b9458(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xd9cu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003b94d0; }
    r0 = r4;
    r0 = __h18_call_0022b1f8(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0027e9e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x15cu);
    r1 = _cfg_rd8((r0 + 0x3fu));
    r0 = _cfg_rd32((r4 + 0xd80u));
    r0 = __h18_call_0027ea24(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr8((r4 + 0x6ccu), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x2u);
    r0 = __h18_call_00263978(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_0023077c(r0, r1, r2, r3);
L_003b94d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ddd7c, 124)
extern "C" u32 __h18_lift_003ddd7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddd7c");
extern "C" u32 __h18_lift_003ddd7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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
    r3 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r4 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
    r0 = _cfg_rd32(r0);
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    s[3] = 0x42c80000u;
    r1 = 0x4u;
    _cfg_wr8((r0 + 0x4u), r1);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r1 = s[0];
    r2 = s[1];
    r3 = s[2];
    _cfg_wr8((r0 + 0x20u), r1);
    _cfg_wr8((r0 + 0x21u), r2);
    _cfg_wr8((r0 + 0x22u), r3);
    _cfg_wr32((r0 + 0x28u), r4);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x003f78d0, 124)
extern "C" u32 __h18_lift_003f78d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f78d0");
extern "C" u32 __h18_lift_003f78d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x8u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32((r0 + 0x10u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r2 = (r2) - (r1);
    if (C && !Z) { r0 = (((r2 << 27u)) >= 32u ? 0u : ((r0) << (((r2 << 27u)) & 31u))); }
    r12 = (r3) + (_cfg_asr32(r2, 4u));
    if (C && !Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r3) + (_cfg_asr32(r2, 4u)); }
    if (Z || (N != V)) { goto L_003f7920; }
L_003f7914:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003f7914; }
L_003f7920:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f7940; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003f7940:;
    r0 = (r4) - (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003023d4, 128)
extern "C" u32 __h18_lift_003023d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBlurFilter_func_003023d4");
extern "C" u32 __h18_lift_003023d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x34u;
    r4 = _cfg_rd32((r0 + 0xc0u));
    r0 = 0x410044u;
    sp = (sp) - (0xcu);
    r5 = (r4) * (r1);
    r1 = 0x4b6u;
    r0 = r0;
    r0 = 0x10u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x408487eeu; }
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00302440; }
L_00302424:;
    r2 = (r1) + ((r1 << 2u));
    r2 = (r2) + ((r1 << 3u));
    r1 = (r1) + (0x1u);
    r2 = (r0) + ((r2 << 2u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    _cfg_wr32((r2 + 0x4u), s[0]);
    if (N != V) { goto L_00302424; }
L_00302440:;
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

// DECOMP_FUNC(0x003434d0, 128)
extern "C" u32 __h18_lift_003434d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003434d0");
extern "C" u32 __h18_lift_003434d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x5b0u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00343500; }
    r2 = 0x40u;
    r1 = (r4) + (0x570u);
    r0 = r5;
    r0 = __h18_call_002c1a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034354c; }
L_00343500:;
    r1 = r5;
    r0 = (r4) + (0x570u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = (r4) + (0x570u);
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r2 = (r4) + (0x1000u);
    r1 = (r4) + (0x1000u);
    r3 = (r4) + (0x530u);
    r2 = (r2) + (0x10cu);
    r1 = (r1) + (0x14cu);
    r0 = r4;
    r0 = __h18_call_002bbdac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = __h18_call_002bbd58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5b0u), r0);
L_0034354c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f8f8, 128)
extern "C" u32 __h18_lift_0034f8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f8f8");
extern "C" u32 __h18_lift_0034f8f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f95c; }
    r0 = __h18_call_0034ee20(r0, r1, r2, r3);
    r5 = 0x0u;
    r0 = r5;
    r1 = r5;
    _cfg_wr8((r4 + 0x24u), r5);
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr8((r4 + 0x25u), r5);
    _cfg_wr32((r4 + 0x20u), r5);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f95c; }
    r0 = __h18_call_0034ed9c(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_0034f95c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f990, 128)
extern "C" u32 __h18_lift_0034f990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f990");
extern "C" u32 __h18_lift_0034f990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = r4;
L_0034f9a0:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f9e4; }
    r0 = (r5) + ((r4 << 5u));
    r0 = (r0) + (0x40u);
    r0 = __h18_call_0034dff8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r6 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { { u32 _a = (r5 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { _cfg_wr32((r5 + 0x14u), r7); }
    _cfg_wr32((r6 + 0x10u), r7);
L_0034f9e4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0034f9a0; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a1a0, 128)
extern "C" u32 __h18_lift_0035a1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0035a1a0");
extern "C" u32 __h18_lift_0035a1a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0xd0000u;
    r1 = 0x4u;
    r0 = sp;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r1 = 0x35a1bcu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = 0x4c6458u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = 0x42d000u;
    r0 = __h18_call_0035532c(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_0035a1e8; }
    r0 = 0x4c6458u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035a1e8:;
    r0 = 0x42f000u;
    r4 = _cfg_rd8((r0 + 0x2cu));
    r5 = _cfg_rd8((r0 + 0x2du));
    r0 = 0x4c6458u;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r1 = _cfg_rd16(sp);
    r0 = (r4) | ((r5 << 8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { r0 = 0x1u; }
    if (!C) { r0 = 0x0u; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036fab4, 128)
extern "C" u32 __h18_lift_0036fab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fab4");
extern "C" u32 __h18_lift_0036fab4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0036fad4; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000011u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r5 = r0; }
    if (Z) { goto L_0036fad8; }
L_0036fad4:;
    r5 = 0x0u;
L_0036fad8:;
    r2 = _cfg_rd32((r5 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fb24; }
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = (r5) + (0x38u);
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = r6; }
    if (!Z) { r4 = (r1) + (r0); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fb20; }
    r12 = 0x44e334u;
    r3 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x101u;
    r12 = _cfg_rd32(r12);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r6);
L_0036fb20:;
    _cfg_wr32((r5 + 0x2cu), r6);
L_0036fb24:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036fb9c, 128)
extern "C" u32 __h18_lift_0036fb9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036fb9c");
extern "C" u32 __h18_lift_0036fb9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0036fbbc; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20000021u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r5 = r0; }
    if (Z) { goto L_0036fbc0; }
L_0036fbbc:;
    r5 = 0x0u;
L_0036fbc0:;
    r2 = _cfg_rd32((r5 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fc0c; }
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = (r5) + (0x38u);
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = r6; }
    if (!Z) { r4 = (r1) + (r0); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fc08; }
    r12 = 0x44e334u;
    r3 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x101u;
    r12 = _cfg_rd32(r12);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r6);
L_0036fc08:;
    _cfg_wr32((r5 + 0x2cu), r6);
L_0036fc0c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037a55c, 128)
extern "C" u32 __h18_lift_0037a55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0037a55c");
extern "C" u32 __h18_lift_0037a55c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x34u));
    r5 = _cfg_rd32((r4 + 0x34u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd8((r5 + 0x1cu));
    r0 = (r0) & ~(0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037a598; }
    r0 = __h18_call_003560bc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x18u), r0);
    r0 = _cfg_asr32(r0, 31u);
    r5 = _cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0037a5d4; }
    goto L_0037a5bc;
L_0037a598:;
    /* nop/hint */
    r0 = __h18_call_003560bc(r0, r1, r2, r3);
    r1 = 0x37a5a8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    r5 = 0x1u;
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0037a5d4;
L_0037a5bc:;
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4cu)); }
    r0 = _cfg_rd32((r0 + 0x18u));
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
L_0037a5d4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037ef64, 128)
extern "C" u32 __h18_lift_0037ef64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ef64");
extern "C" u32 __h18_lift_0037ef64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r2 = 0x1u; }
    r5 = r0;
    _cfg_wr8((r0 + 0xeu), r1);
    if (!Z) { _cfg_wr8((r0 + 0x54u), r2); }
    r0 = _cfg_rd8((r5 + 0x54u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!Z) { r6 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r5 + 0x53u));
    if (!Z) { r6 = 0x1u; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_0037efe0; }
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037efdc; }
L_0037efb0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r5) + ((r0 << 6u));
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (!Z) { r0 = __h18_call_00235dbc(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037efb0; }
L_0037efdc:;
    _cfg_wr8((r5 + 0x53u), r6);
L_0037efe0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00395828, 128)
extern "C" u32 __h18_lift_00395828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00395828");
extern "C" u32 __h18_lift_00395828(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x447e88u;
    r1 = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + (0x10u);
    r2 = _cfg_rd32(r2);
    r1 = (r1) + (0x28u);
    r2 = (r2) + (0x1cu);
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_rd32(r2);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[5] = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[6] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x8u), s[0]);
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

// DECOMP_FUNC(0x003ae56c, 128)
extern "C" u32 __h18_lift_003ae56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ae56c");
extern "C" u32 __h18_lift_003ae56c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = _cfg_rd32((r0 + 0x20u));
    r0 = 0x0u;
    r2 = _cfg_rd32(r12);
    r2 = (r2) + (0x1fc0u);
    r3 = _cfg_rd32(r2);
L_003ae588:;
    r2 = (r0) + ((r0 << 4u));
    r2 = (r2) + ((r0 << 6u));
    r2 = _cfg_add_f(r3, (r2 << 3u), N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r2 + 0x27cu)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ae5d0; }
    r2 = _cfg_rd16((r2 + 0x46u));
    r4 = _cfg_rd16((r1 + 0x46u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_003ae5d0; }
    r2 = (r0) + ((r0 << 7u));
    r0 = (r2) + ((r0 << 8u));
    r2 = 0x604u;
    r0 = (r12) + ((r0 << 2u));
    r0 = (r0) + (0x5000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0xd60u);
    return __h18_call_002bcf58(r0, r1, r2, r3);
L_003ae5d0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003ae588; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00339a94, 132)
extern "C" u32 __h18_lift_00339a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00339a94");
extern "C" u32 __h18_lift_00339a94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r4 + 0x398u));
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00339b0c; }
    r0 = _cfg_rd32((r4 + 0x398u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00339b08; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32((r4 + 0x398u));
    r1 = 0x0u;
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x398u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x398u));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00339b08:;
    r0 = 0x1u;
L_00339b0c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x003567f0, 132)
extern "C" u32 __h18_lift_003567f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003567f0");
extern "C" u32 __h18_lift_003567f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x420948u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r6);
    r5 = r6;
    _cfg_wr32(r4, r0);
L_0035680c:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00356828; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00356828:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0035680c; }
    r0 = (r4) + (0xf4u);
    r4 = 0x420b00u;
    _cfg_wr32(r0, r4);
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x24u), r6); }
    r0 = __h18_call_002a4528(r0, r1, r2, r3);
    _cfg_wr32((r0 - 0x3cu), r4);
    r0 = (r0 - 0x3cu);
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x24u), r6); }
    r0 = __h18_call_002a4528(r0, r1, r2, r3);
    r0 = (r0) - (0xb8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aea88, 132)
extern "C" u32 __h18_lift_003aea88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aea88");
extern "C" u32 __h18_lift_003aea88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x439c88u;
    r4 = _cfg_rd32((r6 + 0x20u));
    r5 = (r4) + (0x7c00u);
    r5 = (r5) + (0x238u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_003aeb00; }
    r0 = 0x7e20u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0033c92c(r0, r1, r2, r3);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002250e8(r0, r1, r2, r3);
    r0 = 0x7u;
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32((r6 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aeb00; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aeb00; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r4) + (0x2200u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0028c0a8(r0, r1, r2, r3);
L_003aeb00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00308c98, 136)
extern "C" u32 __h18_lift_00308c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00308c98");
extern "C" u32 __h18_lift_00308c98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = ((r4 << 3u)) - (r4); }
    if (!C) { r0 = (r5) + ((r0 << 2u)); }
    if (!C) { goto L_00308cf8; }
    r1 = 0x433158u;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r1 + 0x404u));
    r1 = _cfg_rd32((r1 + 0x408u));
    r2 = (r2) + (r0);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!C) { r0 = (r4) - (r0); }
    if (!C) { r0 = ((r0 << 3u)) - (r0); }
    if (!C) { r0 = (r1) + ((r0 << 2u)); }
    if (C) { r0 = 0x0u; }
L_00308cf8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00310860, 136)
extern "C" u32 __h18_lift_00310860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00310860");
extern "C" u32 __h18_lift_00310860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e188u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0xau;
    r5 = 0x1u;
    r4 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x8cu), r5);
    r0 = __h18_call_0018bfd8(r0, r1, r2, r3);
    s[0] = r0;
    _cfg_wr16((r4 + 0x90u), r0);
    _cfg_wr16((r4 + 0x92u), r0);
    r1 = 0xbu;
    r0 = (r4) + (0x800u);
    r3 = (r4) + (0xa4u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = (r0) + (0x184u);
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x94u), s[0]);
    _cfg_wr8((r4 + 0x88u), r5);
    _cfg_wr32(sp, r1);
    s[0] = 0x3f800000u;
    r1 = 0xeu;
    r4 = r0;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x11u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00353760, 136)
extern "C" u32 __h18_lift_00353760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353760");
extern "C" u32 __h18_lift_00353760(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r1 = _cfg_rd8((r0 + 0x10u));
    sp = (sp) - (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x8cu; }
    if (Z) { goto L_0035379c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0xdu; }
    if (Z) { goto L_0035379c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00353798; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x10u; }
    if (Z) { goto L_0035379c; }
L_00353798:;
    r1 = 0x0u;
L_0035379c:;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd8((r0 + 0x11u));
    r1 = (r1) | (0x40000u);
    r2 = (r2) & ~(0xf00000u);
    r0 = (r0) | ((r2 << 8u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (0x3537bcu) + (0x24u);
    r1 = 0x11u;
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00252539u)(r0, r1, r2, r3);
    r0 = (sp) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_0035fd8c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    sp = (sp) + (0x1cu);
    if (Z) { r0 = 0x0u; }
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00368c38, 136)
extern "C" u32 __h18_lift_00368c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368c38");
extern "C" u32 __h18_lift_00368c38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4210b0u;
    r1 = 0x421ca0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = (r4) + (0x20u);
    _cfg_wr32((r4 + 0x28u), r1);
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368c80; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00368c80:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x18u), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368cb0; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00368cb0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a7a50, 136)
extern "C" u32 __h18_lift_003a7a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a7a50");
extern "C" u32 __h18_lift_003a7a50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xfcu);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7ad4; }
    r0 = __h18_call_00231318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7ad4; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = r1;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0029dc00(r0, r1, r2, r3);
L_003a7ad4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c2fac, 136)
extern "C" u32 __h18_lift_003c2fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2fac");
extern "C" u32 __h18_lift_003c2fac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8(r0);
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c2fdc; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
L_003c2fc8:;
    r6 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c3008; }
    goto L_003c2ff0;
L_003c2fdc:;
    /* nop */
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c2fc8;
L_003c2ff0:;
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_003c3008:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c3030; }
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
L_003c3030:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030ab94, 140)
extern "C" u32 __h18_lift_0030ab94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030ab94");
extern "C" u32 __h18_lift_0030ab94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x8u);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = 0x2d0474u;
    r6 = r0;
    r2 = r0;
    _cfg_wr8((sp + 0x4u), r4);
    r3 = 0x4u;
    r1 = r7;
    r0 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x5u), r5);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030ac14; }
    _cfg_wr8((sp + 0x4u), r5);
    r3 = 0x4u;
    r2 = r6;
    r1 = r7;
    r0 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x5u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0030ac14:;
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

// DECOMP_FUNC(0x003247b0, 140)
extern "C" u32 __h18_lift_003247b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003247b0");
extern "C" u32 __h18_lift_003247b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44dc20u;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00324820; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xd03cu; }
    if (!Z) { r0 = _cfg_rd32((r0 + r1)); }
    if (Z) { goto L_003247e4; }
L_003247dc:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_00324828;
L_003247e4:;
    r0 = 0xcf78u;
    r0 = _cfg_rd32((r0 + r1));
    r2 = (r0) + ((r0 << 4u));
    r0 = (r2) + ((r0 << 5u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (0xd000u);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = (r0) + ((r1 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    goto L_003247dc;
L_00324820:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_00324828:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00347b80, 140)
extern "C" u32 __h18_lift_00347b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00347b80");
extern "C" u32 __h18_lift_00347b80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x60u));
    r1 = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r2 + 0x10u));
    r2 = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r2 = _cfg_rd32((r0 + 0x60u));
    r1 = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x10u));
    s[1] = _cfg_rd32((r2 + 0x14u));
    r1 = (r1) + (0x14u);
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r3 = _cfg_rd32((r0 + 0x60u));
    r1 = _cfg_rd32((r0 + 0x4u));
    { u32 _a = (r3 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1) + (0x28u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r1 + 0x8u), s[0]);
    r1 = _cfg_rd32((r0 + 0x60u));
    r0 = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x3cu), r1);
    r0 = (r0 + 0x3cu);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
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

// DECOMP_FUNC(0x0034bad0, 140)
extern "C" u32 __h18_lift_0034bad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034bad0");
extern "C" u32 __h18_lift_0034bad0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r2 + 0x10u));
    r2 = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x10u));
    s[1] = _cfg_rd32((r2 + 0x14u));
    r1 = (r1) + (0x14u);
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x4u));
    { u32 _a = (r3 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = (r1) + (0x28u);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r1 + 0x8u), s[0]);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x3cu), r1);
    r0 = (r0 + 0x3cu);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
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

// DECOMP_FUNC(0x00355fe0, 140)
extern "C" u32 __h18_lift_00355fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00355fe0");
extern "C" u32 __h18_lift_00355fe0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r7 = r1;
    r0 = r1;
    r0 = __h18_call_002b5c40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    if (Z) { goto L_00356060; }
    r4 = r0;
    r6 = (sp) + (0x4u);
    r0 = r7;
L_00356010:;
    { u32 _a = r0; u32 _wb = (r0 + 0x2u); r1 = _cfg_rd16(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x3au, N, Z, C, V);
    if (!Z) { goto L_00356010; }
    r1 = 0x4u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    r2 = r6;
    r0 = (r0 << 1u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r4);
    r1 = sp;
    r3 = _cfg_rd32((r0 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r1 = _cfg_rd32(sp); }
    if (N == V) { _cfg_wr32(r5, r1); }
L_00356060:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00357a3c, 140)
extern "C" u32 __h18_lift_00357a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00357a3c");
extern "C" u32 __h18_lift_00357a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4656cau;
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xc8a10bf0u; }
    if (Z) { goto L_00357ab0; }
    r0 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00357ab0; }
    r5 = 0x4e629cu;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0035b0a4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (!N) { goto L_00357a94; }
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00357a94:;
    r0 = 0xf42400u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x2u), r0);
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
L_00357ab0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036afcc, 140)
extern "C" u32 __h18_lift_0036afcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036afcc");
extern "C" u32 __h18_lift_0036afcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r4 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x58u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036b050; }
    r0 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x4091f4u; }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_0036b048; }
    goto L_0036b034;
L_0036b000:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r1 + (r5 << 2u)));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0036b030; }
    r2 = _cfg_rd32((r4 + 0x64u));
    r0 = r4;
    r1 = (r2) + ((r1 << 6u));
    r2 = _cfg_rd32(r4);
    r3 = _cfg_rd32((r2 + 0x18u));
    r2 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036b030:;
    r5 = (r5) + (0x1u);
L_0036b034:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036b000; }
L_0036b048:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x58u), r0);
L_0036b050:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380cb0, 140)
extern "C" u32 __h18_lift_00380cb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380cb0");
extern "C" u32 __h18_lift_00380cb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = (r0) & (0x2u); }
    if (!Z) { r0 = (r0 >> 1u); }
    if (!Z) { goto L_00380d0c; }
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00380d10; }
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    if (Z) { r0 = __h18_call_003eb2a4(r0, r1, r2, r3); }
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r1 = (r0 >> 3u);
    r1 = (r1) + (r4);
    r0 = (r0) & (0x7u);
    r1 = _cfg_rd8((r1 + 0x10u));
    r0 = (((r0) & 0xFFu) >= 32u ? 0u : ((r1) >> ((r0) & 31u)));
    r0 = (r0) & (0x1u);
L_00380d0c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00380d10:;
    r1 = 0x471c20u;
    r0 = (r0) & (0x38u);
    r0 = (r0 >> 3u);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = (r4) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_00380d0c; }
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

// DECOMP_FUNC(0x003e9ff8, 140)
extern "C" u32 __h18_lift_003e9ff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ff8");
extern "C" u32 __h18_lift_003e9ff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { { u32 _b = r2; s[0] = _cfg_rd32(_b + 0u); s[1] = _cfg_rd32(_b + 4u); s[2] = _cfg_rd32(_b + 8u); s[3] = _cfg_rd32(_b + 12u); } }
    if (Z) { r1 = (r1) + (0xb8u); }
    if (Z) { goto L_003ea038; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { { u32 _b = r2; s[0] = _cfg_rd32(_b + 0u); s[1] = _cfg_rd32(_b + 4u); s[2] = _cfg_rd32(_b + 8u); s[3] = _cfg_rd32(_b + 12u); } }
    if (Z) { r1 = (r1) + (0xc8u); }
    if (Z) { goto L_003ea038; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003ea040; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32((r1 + 0xe4u), r0); }
    return r0;
L_003ea038:;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    return r0;
L_003ea040:;
    s[2] = _cfg_rd32(r2);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[4] = 0x3f800000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32((r1 + 0xd8u), s[2]);
    _cfg_wr32((r1 + 0xdcu), s[1]);
    _cfg_wr32((r1 + 0xe0u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6f04, 140)
extern "C" u32 __h18_lift_003f6f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f6f04");
extern "C" u32 __h18_lift_003f6f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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
    s[1] = 0x4222f983u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    sp = (sp) - (0x44u);
    s[0] = s[17];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[16] = s[0];
    s[0] = s[17];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[17] = s[0];
    r0 = sp;
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[17])));
    _cfg_wr32(sp, s[16]);
    r0 = 0x4ea81cu;
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x20u), s[17]);
    _cfg_wr32((sp + 0x28u), s[16]);
    r1 = (r0) + (0x140u);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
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
    r1 = (sp) + (0x2cu);
    s[1] = _cfg_rd32((sp + 0x24u));
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    s[7] = _cfg_rd32(_b + 16u);
    }
    r1 = (r0) + (0x16cu);
    _cfg_wr32((r0 + 0x160u), s[17]);
    _cfg_wr32((r0 + 0x164u), s[1]);
    _cfg_wr32((r0 + 0x168u), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    _cfg_wr32(_b + 16u, s[7]);
    }
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp += 4u;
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

// DECOMP_FUNC(0x0034f27c, 144)
extern "C" u32 __h18_lift_0034f27c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f27c");
extern "C" u32 __h18_lift_0034f27c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0034f978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f304; }
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f2bc; }
    r0 = (r4) + (0x1cu);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x40u);
    r2 = (r4) + (0x10u);
    r0 = r4;
    r0 = __h18_call_0034f30c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f304; }
L_0034f2bc:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f300; }
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0034f304; }
    r0 = (r4) + (0x24u);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x80u);
    r2 = (r4) + (0x18u);
    r0 = r4;
    r0 = __h18_call_0034f30c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x401u; }
    if (!Z) { _cfg_wr32((r4 + 0x30u), r0); }
    if (Z) { goto L_0034f304; }
L_0034f300:;
    r0 = 0x1u;
L_0034f304:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376a90, 144)
extern "C" u32 __h18_lift_00376a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376a90");
extern "C" u32 __h18_lift_00376a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x421540u;
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd8((r5 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_00376af4; }
L_00376ab0:;
    r0 = (r5) + ((r4 << 4u));
    r0 = (r0) + (0x8u);
    r1 = r5;
    r0 = __h18_call_0037bb60(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00376ab0; }
    r2 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x55u), r2);
    s[0] = 0x3f800000u;
    _cfg_wr8((r5 + 0x54u), r0);
    s[1] = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr32((r5 + 0x4cu), s[0]);
    _cfg_wr32((r5 + 0x50u), s[1]);
    _cfg_wr32((r5 + 0x48u), s[0]);
L_00376af4:;
    r1 = 0x37bbd8u;
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002c68bc(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037740c, 144)
extern "C" u32 __h18_lift_0037740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037740c");
extern "C" u32 __h18_lift_0037740c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    s[2] = 0x3f800000u;
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    _cfg_wr32((r0 + 0x48u), s[2]);
    _cfg_wr32((r0 + 0x4cu), s[2]);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x50u), s[2]);
    s[1] = 0x3f000000u;
    r3 = (r0) + (0x58u);
    _cfg_wr32((r0 + 0x54u), r2);
    r1 = 0x1u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr8((r0 + 0x60u), r1);
    _cfg_wr32((r0 + 0x64u), r2);
    _cfg_wr32((r0 + 0x68u), r2);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x28u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32(r0, s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038b978, 144)
extern "C" u32 __h18_lift_0038b978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b978");
extern "C" u32 __h18_lift_0038b978(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0038b9a0; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
L_0038b9a0:;
    r0 = _cfg_rd8((r4 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0038ba00; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038ba00; }
    r5 = r0;
    r0 = (r0 << 4u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038b9fc; }
    r1 = 0x38b368u;
    r3 = r5;
    r2 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
L_0038b9fc:;
    _cfg_wr32((r4 + 0x4cu), r0);
L_0038ba00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a95b4, 144)
extern "C" u32 __h18_lift_003a95b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a95b4");
extern "C" u32 __h18_lift_003a95b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0029eb14(r0, r1, r2, r3); }
    r5 = (r4) + (0x188u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9640; }
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9640; }
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9640; }
    r0 = (r4) + (0x96u);
    r0 = __h18_call_0022df64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a9640; }
    r0 = 0x7u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003a9640:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ab568, 144)
extern "C" u32 __h18_lift_003ab568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003ab568");
extern "C" u32 __h18_lift_003ab568(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xfcu);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab5f4; }
    r0 = __h18_call_00231318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab5f4; }
    r0 = __h18_call_00241b74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab5f4; }
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab5f4; }
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xc8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = r1;
    return __h18_call_002313d4(r0, r1, r2, r3);
L_003ab5f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6c54, 144)
extern "C" u32 __h18_lift_003e6c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e6c54");
extern "C" u32 __h18_lift_003e6c54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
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
    r6 = r0;
    r7 = r2;
    r8 = r1;
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r6);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003e6ccc; }
L_003e6c88:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r5 = 0x0u; }
    if (!C || Z) { goto L_003e6ca0; }
    r0 = (r6) + ((r4 << 3u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r5 = (r1) + (r6);
L_003e6ca0:;
    r2 = r9;
    r1 = (r5) + (0xcu);
    r0 = r8;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003e6cd4; }
    r0 = _cfg_rd32(r6);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e6c88; }
L_003e6ccc:;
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
L_003e6cd4:;
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32(r7, r0);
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

// DECOMP_FUNC(0x003eb1c8, 144)
extern "C" u32 __h18_lift_003eb1c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb1c8");
extern "C" u32 __h18_lift_003eb1c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) - (0x50u);
    r0 = _cfg_rd8((r0 - 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0xdu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003eb250; }
    r0 = _cfg_rd32((r5 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003eb204; }
    s[0] = _cfg_rd32((r5 + 0x70u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003eb218; }
L_003eb204:;
    r0 = r5;
    r0 = __h18_call_0037f980(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003eb228;
L_003eb218:;
    r0 = _cfg_rd8((r5 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r5; }
    if (Z) { r0 = __h18_call_0037f544(r0, r1, r2, r3); }
L_003eb228:;
    r4 = 0x0u;
L_003eb22c:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003eb244; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00235ac4(r0, r1, r2, r3); }
L_003eb244:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_003eb22c; }
L_003eb250:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eb2a4, 144)
extern "C" u32 __h18_lift_003eb2a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb2a4");
extern "C" u32 __h18_lift_003eb2a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (N == V) { goto L_003eb2ec; }
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003eb320; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x3f800000u; }
    if (N != V) { r0 = 0x80000000u; }
    goto L_003eb320;
L_003eb2ec:;
    r2 = 0x7fffffu;
    r2 = ((r1) >= 32u ? 0u : ((r2) >> ((r1) & 31u)));
    _cfg_logic_f((r0) & (r2), N, Z);
    if (Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003eb320; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003eb31c; }
    r3 = 0x800000u;
    r1 = ((r1) >= 32u ? 0u : ((r3) >> ((r1) & 31u)));
    r0 = (r0) + (r1);
L_003eb31c:;
    r0 = (r0) & ~(r2);
L_003eb320:;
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

// DECOMP_FUNC(0x003093e8, 148)
extern "C" u32 __h18_lift_003093e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003093e8");
extern "C" u32 __h18_lift_003093e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030940c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0030940c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00309424; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00309424:;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = 0x439c60u;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003111b8, 148)
extern "C" u32 __h18_lift_003111b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003111b8");
extern "C" u32 __h18_lift_003111b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00311240; }
    r0 = _cfg_rd32((r4 + 0x670u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00311210; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x670u));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00311240; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x670u));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    goto L_00311234;
L_00311210:;
    r0 = _cfg_rd32((r4 + 0x674u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00311240; }
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00311240; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
L_00311234:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x46u)); }
    if (!Z) { r0 = __h18_call_0028df54(r0, r1, r2, r3); }
L_00311240:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00327a50, 148)
extern "C" u32 __h18_lift_00327a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00327a50");
extern "C" u32 __h18_lift_00327a50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44ea80u;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00327a90; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x3u;
    r0 = __h18_call_00262c1c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00327a90; }
    r1 = 0x3u;
    r0 = __h18_call_00262bd4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r5);
L_00327a90:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (!Z) { r0 = __h18_call_00262c1c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001d2460(r0, r1, r2, r3);
    r1 = 0x44f858u;
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = (r1) - (0x350u);
    _cfg_wr32((r0 + 0xcu), r5);
    r0 = 0x4d8bd0u;
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r1 + 0xcu), r5);
    _cfg_wr8(r0, r5);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349a90, 148)
extern "C" u32 __h18_lift_00349a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00349a90");
extern "C" u32 __h18_lift_00349a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r6);
    r1 = _cfg_rd32(r0);
    r2 = (r1) - (0x6700u);
    r2 = _cfg_sub_f(r2, 0x52u, N, Z, C, V);
    if (Z) { r3 = 0x4u; }
    if (Z) { goto L_00349acc; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x354u, N, Z, C, V);
    if (Z) { r3 = 0x3u; }
    if (Z) { goto L_00349acc; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x358u, N, Z, C, V);
    if (!Z) { r2 = 0x6756u; }
    if (Z) { r3 = 0x2u; }
    if (!Z) { r3 = 0x1u; }
L_00349acc:;
    r1 = (r0) + (0x18u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) * (r2);
    r4 = (r1) * (r3);
    r1 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349b14; }
L_00349ae8:;
    r12 = _cfg_rd32((r0 + 0x10u));
    r2 = (r1) + (0x1u);
    r2 = (r2) + (r12);
    r12 = (r12) + (r1);
    r6 = _cfg_rd8(r2);
    r5 = _cfg_rd8(r12);
    r1 = (r1) + (r3);
    _cfg_wr8(r12, r6);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    _cfg_wr8(r2, r5);
    if (!Z && (N == V)) { goto L_00349ae8; }
L_00349b14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349b24, 148)
extern "C" u32 __h18_lift_00349b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00349b24");
extern "C" u32 __h18_lift_00349b24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r6);
    r1 = _cfg_rd32(r0);
    r2 = (r1) - (0x6700u);
    r2 = _cfg_sub_f(r2, 0x52u, N, Z, C, V);
    if (Z) { r3 = 0x4u; }
    if (Z) { goto L_00349b60; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x354u, N, Z, C, V);
    if (Z) { r3 = 0x3u; }
    if (Z) { goto L_00349b60; }
    r2 = (r1) - (0x6400u);
    r2 = _cfg_sub_f(r2, 0x358u, N, Z, C, V);
    if (!Z) { r2 = 0x6756u; }
    if (Z) { r3 = 0x2u; }
    if (!Z) { r3 = 0x1u; }
L_00349b60:;
    r1 = (r0) + (0x18u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) * (r2);
    r4 = (r1) * (r3);
    r1 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349ba8; }
L_00349b7c:;
    r12 = _cfg_rd32((r0 + 0x10u));
    r2 = (r1) + (0x2u);
    r2 = (r2) + (r12);
    r12 = (r12) + (r1);
    r6 = _cfg_rd8(r2);
    r5 = _cfg_rd8(r12);
    r1 = (r1) + (r3);
    _cfg_wr8(r12, r6);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    _cfg_wr8(r2, r5);
    if (!Z && (N == V)) { goto L_00349b7c; }
L_00349ba8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035fa44, 148)
extern "C" u32 __h18_lift_0035fa44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fa44");
extern "C" u32 __h18_lift_0035fa44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x4cu);
    r12 = (sp) + (0x80u);
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    r12 = (sp) + (0x94u);
    r4 = _cfg_rd32((sp + 0xbcu));
    { u32 _b = r12;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    r11 = _cfg_rd32((sp + 0xa4u));
    r0 = __h18_call_00237ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0d018u; }
    if (Z) { goto L_0035facc; }
    r1 = _cfg_rd32((sp + 0xb8u));
    r2 = (sp) + (0x38u);
    r0 = _cfg_rd32((sp + 0xc0u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r12 = (sp) + (0xa8u);
    _cfg_wr32((sp + 0x44u), r0);
    _cfg_wr32((sp + 0x40u), r4);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (sp) + (0x28u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = (sp) + (0x20u);
    r2 = (sp) + (0xcu);
    r0 = _cfg_rd32((sp + 0xa0u));
    r12 = (sp) + (0x4cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    { u32 _a = (sp + 0x8cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r8);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_0035fc3c(r0, r1, r2, r3);
L_0035facc:;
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
}

// DECOMP_FUNC(0x0035fad8, 148)
extern "C" u32 __h18_lift_0035fad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fad8");
extern "C" u32 __h18_lift_0035fad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r12 = (sp) + (0x78u);
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    r12 = (sp) + (0x8cu);
    r4 = _cfg_rd32((sp + 0xacu));
    { u32 _b = r12;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    r11 = _cfg_rd32((sp + 0x9cu));
    r0 = __h18_call_00237ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0d018u; }
    if (Z) { goto L_0035fb60; }
    r1 = _cfg_rd32((sp + 0xa8u));
    r2 = (sp) + (0x30u);
    r0 = _cfg_rd32((sp + 0xb0u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r12 = (sp) + (0x44u);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = _cfg_rd32((sp + 0xa4u));
    r1 = _cfg_rd32((sp + 0xa0u));
    r2 = _cfg_rd32((sp + 0x98u));
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x38u), r4);
    _cfg_wr32((sp + 0x28u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((sp + 0x88u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
    r0 = _cfg_rd32((sp + 0x84u));
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_0035fdfc(r0, r1, r2, r3);
L_0035fb60:;
    sp = (sp) + (0x54u);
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

// DECOMP_FUNC(0x00360270, 148)
extern "C" u32 __h18_lift_00360270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360270");
extern "C" u32 __h18_lift_00360270(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1; _cfg_logic_f(r12, N, Z);
    r3 = r0;
    r1 = r2;
    r0 = 0x0u;
    if (Z) { goto L_0036029c; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_003602a4; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003602b0; }
    r0 = (r3 << 1u);
    return __h18_call_003602e0(r0, r1, r2, r3);
L_0036029c:;
    r0 = r3;
    return __h18_call_002c615c(r0, r1, r2, r3);
L_003602a4:;
    r1 = (r2 << 1u);
    r0 = r3;
    return __h18_call_002c615c(r0, r1, r2, r3);
L_003602b0:;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003602d4; }
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    r0 = 0x4e6f64u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    return __h18_call_002a86e4(r0, r1, r2, r3);
L_003602d4:;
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

// DECOMP_FUNC(0x00365038, 148)
extern "C" u32 __h18_lift_00365038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00365038");
extern "C" u32 __h18_lift_00365038(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r5 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    s[16] = 0x0u;
    s[0] = s[16];
    s[17] = s[0];
    if (Z) { goto L_0036508c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
L_0036508c:;
    _cfg_wr32(sp, s[16]);
    r0 = (sp) + (0x4u);
    s[1] = 0x3f800000u;
    r2 = sp;
    r1 = r4;
    _cfg_wr32((sp + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = r5;
    _cfg_wr32((sp + 0x10u), s[16]);
    _cfg_wr32((sp + 0x14u), s[1]);
    r0 = __h18_call_003650cc(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036773c, 148)
extern "C" u32 __h18_lift_0036773c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036773c");
extern "C" u32 __h18_lift_0036773c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r1);
    r5 = r1;
    r2 = 0x4u;
    r1 = 0x168u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003677ac; }
    r1 = r5;
    r2 = 0x0u;
    r3 = r4;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x420f04u;
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr8((r0 + 0x148u), r1);
    r1 = _cfg_rd8((r4 + 0x11u));
    _cfg_wr8((r0 + 0x149u), r1);
    r1 = _cfg_rd8((r4 + 0x12u));
    _cfg_wr8((r0 + 0x14au), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x14cu), r1);
    r1 = (r0) + (0x150u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
L_003677ac:;
    r6 = r0;
    r1 = r5;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = r6;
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

// DECOMP_FUNC(0x00397208, 148)
extern "C" u32 __h18_lift_00397208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00397208");
extern "C" u32 __h18_lift_00397208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd8((r0 + 0xcu));
    r2 = _cfg_rd8((r1 + 0xcu));
    r1 = (r3) - (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_0039723c; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd8((r2 + 0xcu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_00397298; }
L_0039723c:;
    r1 = (r1) & (0xffu);
    _cfg_wr8((r0 + 0xcu), r1);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { _cfg_wr8((r0 + 0xcu), r1); }
    r0 = r4;
    r0 = __h18_call_00232ab4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00232ab4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00232ab4(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00232a54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0x4u);
    return __h18_call_00232a54(r0, r1, r2, r3);
L_00397298:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c3084, 148)
extern "C" u32 __h18_lift_003c3084(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003c3084");
extern "C" u32 __h18_lift_003c3084(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r4 = _cfg_rd32((r0 + 0x3cu));
    r12 = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[2] = r4;
    s[0] = r12;
    r12 = (r4) - (r12);
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[4] = _cfg_rd32((r0 + 0x40u));
    r7 = 0x41400000u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r6 = _cfg_rd32((sp + 0x10u));
    r4 = 0x0u;
    _cfg_wr32(r1, r4);
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = r12;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r5 = s[0];
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { s[0] = 0x41400000u; }
    s[4] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[0]));
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(r2, s[0]);
    r0 = _cfg_rd32((r0 + 0x30u));
    _cfg_wr32(r3, r0);
    _cfg_wr32(r6, s[3]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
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

// DECOMP_FUNC(0x003e7214, 148)
extern "C" u32 __h18_lift_003e7214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7214");
extern "C" u32 __h18_lift_003e7214(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r4 = r2;
    r0 = __h18_call_003e6a44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e729c; }
    r0 = _cfg_rd32(r0);
    r5 = (~(0x0u));
    r1 = r0;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r6 + 0x3cu));
    r0 = __h18_call_00155748(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_003e72a0; }
    r0 = __h18_call_00155808(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e7278; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e728c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003e72a0; }
    goto L_003e7294;
L_003e7278:;
    r0 = r6;
    r0 = __h18_call_0015582c(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x8u));
    /* nop/hint */
    goto L_003e7294;
L_003e728c:;
    r0 = r6;
    r0 = __h18_call_001557dc(r0, r1, r2, r3);
L_003e7294:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r5);
L_003e729c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003e72a0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00348950, 152)
extern "C" u32 __h18_lift_00348950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00348950");
extern "C" u32 __h18_lift_00348950(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x64u));
    r1 = 0x420488u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (Z) { goto L_00348978; }
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x64u), r5);
L_00348978:;
    r1 = 0x4203e0u;
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r4, r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00348994; }
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_00348994:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003489a8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_003489a8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003489c4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_003489c4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00355058, 152)
extern "C" u32 __h18_lift_00355058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00355058");
extern "C" u32 __h18_lift_00355058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r5 = r3;
    r2 = r0;
    r3 = r1;
    { u32 _a = (sp + 0x38u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r1 = 0x1u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002b5f6c(r0, r1, r2, r3);
    r0 = 0x44e650u;
    r1 = (~(0x0u));
    r12 = (sp) + (0x4u);
    r3 = r7;
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32(sp, r1);
    r2 = r6;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = r1;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_00356b3c(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_003550e0; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0xdcu, N, Z, C, V);
    if (N != V) { goto L_003550e0; }
    (void)_cfg_sub_f(r1, 0xe5u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xc8804482u; }
    if (!Z && (N == V)) { goto L_003550e0; }
L_003550e0:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00376e8c, 152)
extern "C" u32 __h18_lift_00376e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376e8c");
extern "C" u32 __h18_lift_00376e8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = _cfg_rd8((r0 + 0x82u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00376f1c; }
    r6 = 0x376e78u;
    r7 = 0x0u;
    r9 = r7;
L_00376eac:;
    r0 = (r8) + ((r7 << 4u));
    r5 = (r0) + (0x8u);
    r4 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00376ef4; }
L_00376ec0:;
    r1 = (r4) - (0xecu);
    r4 = _cfg_rd32(r4);
    r0 = sp;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00376b4c(r0, r1, r2, r3);
    r0 = sp;
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00376ec0; }
L_00376ef4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00376eac; }
    r0 = r8;
    r0 = __h18_call_003769cc(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x82u), r0);
    _cfg_wr8((r8 + 0x81u), r9);
    _cfg_wr32((r8 + 0x5cu), r9);
    _cfg_wr32((r8 + 0x60u), r9);
L_00376f1c:;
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

// DECOMP_FUNC(0x0037c9e4, 152)
extern "C" u32 __h18_lift_0037c9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c9e4");
extern "C" u32 __h18_lift_0037c9e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x6cu);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + (0x84u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_0037ca58; }
L_0037ca04:;
    r6 = (r5) - (0x48u);
    r7 = r5;
    r5 = _cfg_rd32(r5);
    r0 = (r6) + (0xcu);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r0 = (r4) + (0x80u);
    r1 = r7;
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = (r4) + (0x8cu);
    if (Z) { goto L_0037ca4c; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_002a3428(r0, r1, r2, r3);
L_0037ca4c:;
    r0 = (r4) + (0x84u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_0037ca04; }
L_0037ca58:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037ca78; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r0);
L_0037ca78:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380928, 152)
extern "C" u32 __h18_lift_00380928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00380928");
extern "C" u32 __h18_lift_00380928(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003809bc; }
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x45du), r5);
    r0 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00380968; }
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r1 = (r4) + (0x198u);
    r0 = __h18_call_0037a3fc(r0, r1, r2, r3);
    r0 = (r4) + (0x1a4u);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
L_00380968:;
    _cfg_wr32((r4 + 0x450u), r5);
    _cfg_wr32((r4 + 0x454u), r5);
    r0 = r4;
    _cfg_wr8((r4 + 0x45eu), r5);
    r0 = __h18_call_00379c24(r0, r1, r2, r3);
    r0 = (r4) + (0x1d8u);
    /* nop/hint */
    r0 = __h18_call_0037bc48(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x194u));
    r1 = (r4) + (0xd4u);
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r5) + (0x14u);
    r1 = (r5) + (0x18u);
    r2 = (r4) + (0xd4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
L_003809bc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003fb4f4, 152)
extern "C" u32 __h18_lift_003fb4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb4f4");
extern "C" u32 __h18_lift_003fb4f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r8 = 0x0u;
L_003fb504:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_003fb4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r7 = _cfg_rd32((r4 + 0x8u));
    r5 = r4;
    _cfg_wr32((r4 + 0xcu), r0);
    r4 = (r4 + 0xcu);
    r4 = (r4) + (0x8u);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003fb55c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb574; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003fb574;
L_003fb55c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r8);
    _cfg_wr32((r4 + 0xcu), r8);
L_003fb574:;
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = r7; _cfg_logic_f(r4, N, Z);
    r0 = r6;
    _cfg_wr32((r6 + 0x8u), r5);
    if (!Z) { goto L_003fb504; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00335378, 156)
extern "C" u32 __h18_lift_00335378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00335378");
extern "C" u32 __h18_lift_00335378(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003353bc; }
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
L_003353bc:;
    r4 = 0x0u;
L_003353c0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r0 << 4u));
    r1 = (r0) + (0x10u);
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335404; }
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
L_00335404:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003353c0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354fbc, 156)
extern "C" u32 __h18_lift_00354fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354fbc");
extern "C" u32 __h18_lift_00354fbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = 0x1u;
    r0 = sp;
    r0 = __h18_call_002b5f6c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_003560dc(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r4 = r0;
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00355010; }
    r0 = (((r4 << 22u)) >= 32u ? 0u : ((r0) << (((r4 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r0, 0xdcu, N, Z, C, V);
    if (N != V) { goto L_00355010; }
    (void)_cfg_sub_f(r0, 0xe5u, N, Z, C, V);
    if (Z || (N != V)) { r4 = 0xc8804482u; }
L_00355010:;
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00355048; }
    r3 = 0x0u;
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = r3;
    r0 = r5;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00355048; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00355048:;
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036a90c, 156)
extern "C" u32 __h18_lift_0036a90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a90c");
extern "C" u32 __h18_lift_0036a90c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r2 = 0x10u;
    r2 = (r2) & ~(r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0036a9a0; }
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_0036a998; }
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0036a998; }
    s[1] = _cfg_rd32((r0 + 0x10u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r2 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V); }
    if (!Z) { goto L_0036a998; }
    s[1] = _cfg_rd32((r0 + 0x18u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0036a998; }
    s[1] = _cfg_rd32((r0 + 0x24u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r2 = _cfg_rd32((r0 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V); }
    if (Z) { r1 = (r1) | (0x80u); }
    if (Z) { goto L_0036a99c; }
L_0036a998:;
    r1 = (r1) & ~(0x80u);
L_0036a99c:;
    _cfg_wr32((r0 + 0x3cu), r1);
L_0036a9a0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036f9a0, 156)
extern "C" u32 __h18_lift_0036f9a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f9a0");
extern "C" u32 __h18_lift_0036f9a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f9c0; }
    r2 = 0x20000009u;
    r1 = _cfg_rd32(r0);
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r6 = r0; }
    if (Z) { goto L_0036f9c4; }
L_0036f9c0:;
    r6 = 0x0u;
L_0036f9c4:;
    r7 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fa34; }
    r10 = 0x44e334u;
    r4 = 0x0u;
    r9 = 0x38u;
    r8 = r4;
    r11 = (r9) + (0xc9u);
L_0036f9e4:;
    r0 = (r4) & (0xffu);
    r2 = r7;
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (r6);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    if (Z) { r5 = r8; }
    r0 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036fa24; }
    r12 = _cfg_rd32(r10);
    r3 = _cfg_rd32((r5 + 0x18u));
    r1 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x18u), r8);
L_0036fa24:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0036f9e4; }
    _cfg_wr32((r6 + 0x2cu), r8);
L_0036fa34:;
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

// DECOMP_FUNC(0x003934bc, 156)
extern "C" u32 __h18_lift_003934bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003934bc");
extern "C" u32 __h18_lift_003934bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x432fc8u;
    sp = (sp) - (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r0);
    if (Z) { goto L_00393528; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00393520; }
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (!Z) { goto L_00393520; }
    r0 = _cfg_rd32((r4 + 0x208u));
    r2 = (r4) + (0x4u);
    r5 = 0x0u;
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00393520; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_00393520:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00393528:;
    r1 = (r4) + (0x224u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r12);
    }
    r3 = 0x0u;
    r2 = 0x32u;
    r1 = sp;
    r0 = __h18_call_002baca8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039cbf0, 156)
extern "C" u32 __h18_lift_0039cbf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039cbf0");
extern "C" u32 __h18_lift_0039cbf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0039cc68; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039cc88; }
    r5 = (r4) + (0x224u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cc40; }
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cc40; }
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
L_0039cc40:;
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
    return __h18_call_002313d4(r0, r1, r2, r3);
L_0039cc68:;
    r1 = 0x1u;
    r0 = (r4) + (0x178u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x1000000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0039cc88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ae28c, 156)
extern "C" u32 __h18_lift_003ae28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ae28c");
extern "C" u32 __h18_lift_003ae28c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x439c88u;
    r6 = 0xc9d8u;
    sp = (sp) - (0x40u);
    r12 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r4 = r1;
    r3 = 0x12u;
    r5 = (r0) + (0xc800u);
    r5 = (r5) + (0x1e4u);
    r7 = (r0) + (0xc800u);
    r8 = (r0) + (0xc000u);
    _cfg_wr8((r6 + r0), r12);
    r0 = (r0) + (0xc900u);
    r7 = (r7) + (0x1dcu);
    _cfg_wr32(r5, r3);
    r8 = (r8) + (0x9e0u);
    _cfg_wr16((r0 + 0xe8u), r4);
    r1 = 0x0u;
    _cfg_wr32(r7, r2);
    _cfg_wr32(r8, r1);
    _cfg_wr8(sp, r1);
    r0 = _cfg_rd16((r0 + 0xe8u));
    r0 = __h18_call_002420c8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x3ae2f8u) + (0x2cu);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_001eca68(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_0026ca24(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0026c9e8(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e7128, 156)
extern "C" u32 __h18_lift_003e7128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7128");
extern "C" u32 __h18_lift_003e7128(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r2;
    r0 = __h18_call_003e698c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_003e71c0; }
    r1 = r5;
    r0 = __h18_call_003e69dc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    _cfg_wr8(r4, r1);
    r1 = _cfg_rd8((r0 + 0x1u));
    _cfg_wr8((r4 + 0x1u), r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr8((r4 + 0x2u), r1);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_wr8((r4 + 0x3u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + r0));
    r2 = (r1) & (0xffu);
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    _cfg_wr8((r4 + 0x4u), r2);
    if (C && !Z) { r2 = 0x2u; }
    if (!C || Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    r1 = 0x0u;
    if (!C || Z) { goto L_003e71bc; }
L_003e7198:;
    r3 = _cfg_rd32((r0 + 0x8u));
    r12 = (r4) + (r1);
    r3 = (r3) + (r0);
    r3 = (r3) + (r1);
    r1 = (r1) + (0x1u);
    r3 = _cfg_rd8((r3 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    _cfg_wr8((r12 + 0x5u), r3);
    if (C && !Z) { goto L_003e7198; }
L_003e71bc:;
    r0 = 0x1u;
L_003e71c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
