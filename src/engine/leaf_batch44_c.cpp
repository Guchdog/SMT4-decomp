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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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

extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_00253fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253fa0"); // 0x00253fa0
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_0022e4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e4e8"); // 0x0022e4e8

extern "C" u32 __h18_call_00137aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00137aa0"); // 0x00137aa0
extern "C" u32 __h18_call_001379d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001379d8"); // 0x001379d8
extern "C" u32 __h18_call_002ba948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba948"); // 0x002ba948
extern "C" u32 __h18_call_002ba860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba860"); // 0x002ba860
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_0034f058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f058"); // 0x0034f058
extern "C" u32 __h18_call_0034ef74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ef74"); // 0x0034ef74
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002b0614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b0614"); // 0x002b0614
extern "C" u32 __h18_call_0026ea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026ea7c"); // 0x0026ea7c
extern "C" u32 __h18_call_0026eccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eccc"); // 0x0026eccc
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002263a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002263a0"); // 0x002263a0
extern "C" u32 __h18_call_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022651c"); // 0x0022651c
extern "C" u32 __h18_call_0027edf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027edf8"); // 0x0027edf8
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_002a8948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8948"); // 0x002a8948
extern "C" u32 __h18_call_0023d51c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d51c"); // 0x0023d51c
extern "C" u32 __h18_call_00397fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00397fcc"); // 0x00397fcc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc


extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450


extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
extern "C" u32 __h18_call_002bff9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bff9c"); // 0x002bff9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4


extern "C" u32 __h18_call_00235938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235938"); // 0x00235938
extern "C" u32 __h18_call_0026a86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a86c"); // 0x0026a86c
extern "C" u32 __h18_call_0026a904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a904"); // 0x0026a904
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770"); // 0x002b7770
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_0037d91c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037d91c"); // 0x0037d91c
extern "C" u32 __h18_call_0037da34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037da34"); // 0x0037da34
extern "C" u32 __h18_call_0037dad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037dad8"); // 0x0037dad8
extern "C" u32 __h18_call_0037dba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037dba8"); // 0x0037dba8


extern "C" u32 __h18_call_001c2a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c2a48"); // 0x001c2a48
extern "C" u32 __h18_call_00221a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221a78"); // 0x00221a78
extern "C" u32 __h18_call_002249c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002249c0"); // 0x002249c0
extern "C" u32 __h18_call_00226188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226188"); // 0x00226188
extern "C" u32 __h18_call_002263d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002263d4"); // 0x002263d4
extern "C" u32 __h18_call_00244f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00244f88"); // 0x00244f88
extern "C" u32 __h18_call_003949e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003949e8"); // 0x003949e8
extern "C" u32 __h18_call_003dd8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dd8ac"); // 0x003dd8ac
extern "C" u32 __h18_call_003e2048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2048"); // 0x003e2048


extern "C" u32 __h18_call_00138b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138b68"); // 0x00138b68
extern "C" u32 __h18_call_00259b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b28"); // 0x00259b28
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_002ae474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae474"); // 0x002ae474
extern "C" u32 __h18_call_002ae49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae49c"); // 0x002ae49c
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bda10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bda10"); // 0x002bda10
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c00e8"); // 0x002c00e8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_00144fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMSpr_func_00144fbc"); // 0x00144fbc
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c


extern "C" u32 __h18_call_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00126edc"); // 0x00126edc
extern "C" u32 __h18_call_00128098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128098"); // 0x00128098
extern "C" u32 __h18_call_00139268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00139268"); // 0x00139268
extern "C" u32 __h18_call_0015258c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015258c"); // 0x0015258c
extern "C" u32 __h18_call_0022673c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022673c"); // 0x0022673c
extern "C" u32 __h18_call_00233ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233ac0"); // 0x00233ac0
extern "C" u32 __h18_call_00233f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00233f0c"); // 0x00233f0c
extern "C" u32 __h18_call_0027ec00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027ec00"); // 0x0027ec00
extern "C" u32 __h18_call_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0"); // 0x0027eda0
extern "C" u32 __h18_call_002a882c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a882c"); // 0x002a882c
extern "C" u32 __h18_call_002ad46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad46c"); // 0x002ad46c
extern "C" u32 __h18_call_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14"); // 0x002adb14
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bacec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bacec"); // 0x002bacec
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988"); // 0x002bb988
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c39a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c39a4"); // 0x002c39a4
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_003dfc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dfc58"); // 0x003dfc58
extern "C" u32 __h18_call_003dfd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dfd1c"); // 0x003dfd1c
extern "C" u32 __h18_call_003dff3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dff3c"); // 0x003dff3c


extern "C" u32 __h18_call_00227c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227c48"); // 0x00227c48
extern "C" u32 __h18_call_00229bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00229bd0"); // 0x00229bd0
extern "C" u32 __h18_call_00231318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231318"); // 0x00231318
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00240744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240744"); // 0x00240744
extern "C" u32 __h18_call_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002465c0"); // 0x002465c0
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44"); // 0x0024ba44
extern "C" u32 __h18_call_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256ad8"); // 0x00256ad8
extern "C" u32 __h18_call_00256b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b04"); // 0x00256b04
extern "C" u32 __h18_call_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80"); // 0x00256b80
extern "C" u32 __h18_call_00256bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256bec"); // 0x00256bec
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5fc"); // 0x0027e5fc
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_0028cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd04"); // 0x0028cd04
extern "C" u32 __h18_call_0028cd5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetField2384"); // 0x0028cd5c
extern "C" u32 __h18_call_0028cd78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_IsInactiveOrState0"); // 0x0028cd78
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_00311494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_OpenCategorySelect"); // 0x00311494
extern "C" u32 __h18_call_003bf40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf40c"); // 0x003bf40c


extern "C" u32 __h18_call_0022cb88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022cb88"); // 0x0022cb88
extern "C" u32 __h18_call_0022e244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e244"); // 0x0022e244
extern "C" u32 __h18_call_0022e2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e2ec"); // 0x0022e2ec
extern "C" u32 __h18_call_0022e310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e310"); // 0x0022e310
extern "C" u32 __h18_call_0022e490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e490"); // 0x0022e490
extern "C" u32 __h18_call_00233804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233804"); // 0x00233804
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8"); // 0x002339e8
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_003a9dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003a9dd4"); // 0x003a9dd4


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4
extern "C" u32 __h18_call_002356ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002356ec"); // 0x002356ec
extern "C" u32 __h18_call_0024beac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0024beac"); // 0x0024beac
extern "C" u32 __h18_call_0024bfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024bfbc"); // 0x0024bfbc
extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00290a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00290a68"); // 0x00290a68
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00295ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00295ea8"); // 0x00295ea8
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c"); // 0x0029c68c
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_003882d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003882d8"); // 0x003882d8
extern "C" u32 __h18_call_0038834c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038834c"); // 0x0038834c


extern "C" u32 __h18_call_00140d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140d40"); // 0x00140d40
extern "C" u32 __h18_call_00140dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140dac"); // 0x00140dac
extern "C" u32 __h18_call_00147288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147288"); // 0x00147288
extern "C" u32 __h18_call_00157460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00157460"); // 0x00157460
extern "C" u32 __h18_call_00158db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158db8"); // 0x00158db8
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a4d8"); // 0x0022a4d8
extern "C" u32 __h18_call_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5f8"); // 0x0022a5f8
extern "C" u32 __h18_call_00235938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235938"); // 0x00235938
extern "C" u32 __h18_call_0023599c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023599c"); // 0x0023599c
extern "C" u32 __h18_call_0023e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e48c"); // 0x0023e48c
extern "C" u32 __h18_call_0023e500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e500"); // 0x0023e500
extern "C" u32 __h18_call_0023fc34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fc34"); // 0x0023fc34
extern "C" u32 __h18_call_00242a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00242a80"); // 0x00242a80
extern "C" u32 __h18_call_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002465c0"); // 0x002465c0
extern "C" u32 __h18_call_0024689c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024689c"); // 0x0024689c
extern "C" u32 __h18_call_0024a9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024a9f8"); // 0x0024a9f8
extern "C" u32 __h18_call_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc"); // 0x002564cc
extern "C" u32 __h18_call_0026ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ee9c"); // 0x0026ee9c
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_00282ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282ea0"); // 0x00282ea0
extern "C" u32 __h18_call_00293074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00293074"); // 0x00293074
extern "C" u32 __h18_call_00294174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294174"); // 0x00294174
extern "C" u32 __h18_call_002946b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946b8"); // 0x002946b8
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b06a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b06a0"); // 0x002b06a0
extern "C" u32 __h18_call_002b0788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0788"); // 0x002b0788
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770"); // 0x002b7770
extern "C" u32 __h18_call_002b7a10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7a10"); // 0x002b7a10
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd46c"); // 0x002bd46c
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_0032fc54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032fc54"); // 0x0032fc54
extern "C" u32 __h18_call_0033858c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033858c"); // 0x0033858c
extern "C" u32 __h18_call_00339500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00339500"); // 0x00339500
extern "C" u32 __h18_call_00339a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00339a94"); // 0x00339a94
extern "C" u32 __h18_call_00339b18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00339b18"); // 0x00339b18
extern "C" u32 __h18_call_0033a0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a0c4"); // 0x0033a0c4
extern "C" u32 __h18_call_0033a120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a120"); // 0x0033a120
extern "C" u32 __h18_call_0033a16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a16c"); // 0x0033a16c
extern "C" u32 __h18_call_0033a1dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a1dc"); // 0x0033a1dc
extern "C" u32 __h18_call_0033a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a594"); // 0x0033a594
extern "C" u32 __h18_call_0033ae8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033ae8c"); // 0x0033ae8c
extern "C" u32 __h18_call_0033e9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033e9f8"); // 0x0033e9f8
extern "C" u32 __h18_call_0033f4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033f4ec"); // 0x0033f4ec
extern "C" u32 __h18_call_0037d91c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037d91c"); // 0x0037d91c
extern "C" u32 __h18_call_0037dba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037dba8"); // 0x0037dba8
extern "C" u32 __h18_call_00389dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00389dd8"); // 0x00389dd8
extern "C" u32 __h18_call_0038a0e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a0e8"); // 0x0038a0e8
extern "C" u32 __h18_call_003c08d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c08d4"); // 0x003c08d4
extern "C" u32 __h18_call_003d6d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d6d74"); // 0x003d6d74
extern "C" u32 __h18_call_003d7200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d7200"); // 0x003d7200
extern "C" u32 __h18_call_003dbc68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dbc68"); // 0x003dbc68
extern "C" u32 __h18_call_003dc094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003dc094"); // 0x003dc094
extern "C" u32 __h18_call_003dc368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dc368"); // 0x003dc368
extern "C" u32 __h18_call_003dcdc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dcdc0"); // 0x003dcdc0
extern "C" u32 __h18_call_003dce60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dce60"); // 0x003dce60



extern "C" u32 __h18_call_00100b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100b88"); // 0x00100b88
extern "C" u32 __h18_call_00131bbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00131bbc"); // 0x00131bbc
extern "C" u32 __h18_call_00132240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132240"); // 0x00132240
extern "C" u32 __h18_call_001324e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001324e8"); // 0x001324e8
extern "C" u32 __h18_call_001325d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001325d8"); // 0x001325d8
extern "C" u32 __h18_call_00139230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139230"); // 0x00139230
extern "C" u32 __h18_call_0013924c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013924c"); // 0x0013924c
extern "C" u32 __h18_call_00139268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00139268"); // 0x00139268
extern "C" u32 __h18_call_00139f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139f20"); // 0x00139f20
extern "C" u32 __h18_call_00144fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMSpr_func_00144fbc"); // 0x00144fbc
extern "C" u32 __h18_call_0014ec5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014ec5c"); // 0x0014ec5c
extern "C" u32 __h18_call_00151a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151a9c"); // 0x00151a9c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_00215b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00215b60"); // 0x00215b60
extern "C" u32 __h18_call_0021980c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0021980c"); // 0x0021980c
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a594"); // 0x0022a594
extern "C" u32 __h18_call_0022e7dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e7dc"); // 0x0022e7dc
extern "C" u32 __h18_call_0022fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022fbc0"); // 0x0022fbc0
extern "C" u32 __h18_call_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcf8"); // 0x0022fcf8
extern "C" u32 __h18_call_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fd54"); // 0x0022fd54
extern "C" u32 __h18_call_00230db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230db0"); // 0x00230db0
extern "C" u32 __h18_call_00230f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230f84"); // 0x00230f84
extern "C" u32 __h18_call_00230f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230f98"); // 0x00230f98
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_00232cfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00232cfc"); // 0x00232cfc
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8"); // 0x002339e8
extern "C" u32 __h18_call_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023dd94"); // 0x0023dd94
extern "C" u32 __h18_call_0023ed24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ed24"); // 0x0023ed24
extern "C" u32 __h18_call_0023f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f554"); // 0x0023f554
extern "C" u32 __h18_call_00246874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246874"); // 0x00246874
extern "C" u32 __h18_call_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908"); // 0x00246908
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_0024a964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a964"); // 0x0024a964
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00252520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00252520"); // 0x00252520
extern "C" u32 __h18_call_00256078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256078"); // 0x00256078
extern "C" u32 __h18_call_00256418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256418"); // 0x00256418
extern "C" u32 __h18_call_00256750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00256750"); // 0x00256750
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_0025c550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_0025c550"); // 0x0025c550
extern "C" u32 __h18_call_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c7c4"); // 0x0025c7c4
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262bd4"); // 0x00262bd4
extern "C" u32 __h18_call_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262c1c"); // 0x00262c1c
extern "C" u32 __h18_call_00263194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263194"); // 0x00263194
extern "C" u32 __h18_call_00263254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00263254"); // 0x00263254
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00282c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282c44"); // 0x00282c44
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_00287ce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287ce0"); // 0x00287ce0
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d1d4"); // 0x0028d1d4
extern "C" u32 __h18_call_0028d5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d5c4"); // 0x0028d5c4
extern "C" u32 __h18_call_0028ec90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec90"); // 0x0028ec90
extern "C" u32 __h18_call_0028f5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f5a8"); // 0x0028f5a8
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00297e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297e30"); // 0x00297e30
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_0029909c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029909c"); // 0x0029909c
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a71c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a71c0"); // 0x002a71c0
extern "C" u32 __h18_call_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a728c"); // 0x002a728c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa268"); // 0x002aa268
extern "C" u32 __h18_call_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdb0"); // 0x002abdb0
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ad8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad8f8"); // 0x002ad8f8
extern "C" u32 __h18_call_002ada98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ada98"); // 0x002ada98
extern "C" u32 __h18_call_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14"); // 0x002adb14
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002aecd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aecd8"); // 0x002aecd8
extern "C" u32 __h18_call_002aece4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aece4"); // 0x002aece4
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002af894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af894"); // 0x002af894
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b2530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2530"); // 0x002b2530
extern "C" u32 __h18_call_002b3b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b3b34"); // 0x002b3b34
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b67e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67e0"); // 0x002b67e0
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8"); // 0x002b77b8
extern "C" u32 __h18_call_002b780c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b780c"); // 0x002b780c
extern "C" u32 __h18_call_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7af0"); // 0x002b7af0
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988"); // 0x002bb988
extern "C" u32 __h18_call_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bba04"); // 0x002bba04
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf2cc"); // 0x002bf2cc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c028c"); // 0x002c028c
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1a48"); // 0x002c1a48
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3c18"); // 0x002c3c18
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002c586c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c586c"); // 0x002c586c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c60ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c60ec"); // 0x002c60ec
extern "C" u32 __h18_call_002cfe24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cfe24"); // 0x002cfe24
extern "C" u32 __h18_call_002fcd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectEditor_func_002fcd20"); // 0x002fcd20
extern "C" u32 __h18_call_00302458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00302458"); // 0x00302458
extern "C" u32 __h18_call_0030ee2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee2c"); // 0x0030ee2c
extern "C" u32 __h18_call_0030ee44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee44"); // 0x0030ee44
extern "C" u32 __h18_call_0033522c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033522c"); // 0x0033522c
extern "C" u32 __h18_call_00337104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337104"); // 0x00337104
extern "C" u32 __h18_call_003400a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003400a4"); // 0x003400a4
extern "C" u32 __h18_call_00343550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00343550"); // 0x00343550
extern "C" u32 __h18_call_0035f1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f1b0"); // 0x0035f1b0
extern "C" u32 __h18_call_0035f71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f71c"); // 0x0035f71c
extern "C" u32 __h18_call_003ae4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae4f0"); // 0x003ae4f0
extern "C" u32 __h18_call_003bc164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc164"); // 0x003bc164
extern "C" u32 __h18_call_003bc898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc898"); // 0x003bc898
extern "C" u32 __h18_call_003e1050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1050"); // 0x003e1050


// Batch 44 C: exact raw code.bin wrappers; full mode-specific Capstone coverage, semantics are not reconstructed.

// DECOMP_FUNC(0x001240cc, 380)
// Capstone ARM full coverage (95 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001240cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001240cc");
extern "C" u32 __h18_lift_001240cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[0] = s[1];
    s[1] = 0x0u;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00124140; }
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[0] = s[16]; }
    if (!C || Z) { goto L_00124140; }
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { goto L_00124140; }
    s[17] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[4] = 0x46800000u;
    s[1] = 0x47400000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b3b34(r0, r1, r2, r3);
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_00124140:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ddb40, 400)
// Capstone ARM full coverage (100 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001ddb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ddb40");
extern "C" u32 __h18_lift_001ddb40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd38u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ddb68; }
    r2 = 0x1u;
    s[0] = 0x3f000000u;
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), r1);
L_001ddb68:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028ff04, 428)
// Capstone ARM full coverage (107 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0028ff04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ff04");
extern "C" u32 __h18_lift_0028ff04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x3bu, N, Z, C, V);
    if (C && !Z) { goto L_0028ffd4; }
    r0 = r6;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x6du));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0028ffd4; }
    r0 = _cfg_rd8((r0 + 0x6au));
    r10 = 0x1u;
    r9 = 0x0u;
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0028ffdc; }
    r0 = r6;
    r8 = 0x1u;
    r7 = 0x0u;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0028ffd4; }
    r1 = r0;
    r3 = 0x0u;
    r2 = r8;
    r0 = (~(0x0u));
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_0028ff88:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028ffb8; }
    r3 = 0x0u;
    r2 = r8;
    r1 = r6;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
L_0028ffb8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028ff88; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ffd4; }
L_0028ffcc:;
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
L_0028ffd4:;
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
L_0028ffdc:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = (~(0x0u));
    goto L_0028fff8;
L_0028fff0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00290038; }
L_0028fff8:;
    r0 = r6;
    r8 = (~(0x0u));
    r7 = 0x1u;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    /* nop */
    if (Z) { goto L_0029008c; }
    r3 = 0x0u;
    r2 = r7;
    r0 = r8;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028ffcc; }
    goto L_0029009c;
L_00290038:;
    r7 = 0x90f0u;
    r1 = (r5) + (r4);
    r7 = _cfg_rd8s((r1 + r7));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00290094; }
    r8 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029008c; }
    r1 = r0;
    r3 = 0x0u;
    r2 = r8;
    r0 = r7;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00232cfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0029009c; }
    goto L_0028ffcc;
L_0029008c:;
    r0 = r10;
    goto L_0029009c;
L_00290094:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ffcc; }
L_0029009c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028fff0; }
    goto L_0028ffd4;
    return r0;
}

// DECOMP_FUNC(0x002a6a24, 428)
// Capstone ARM full coverage (107 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002a6a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6a24");
extern "C" u32 __h18_lift_002a6a24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x6754u;
    s[1] = 0x40000000u;
    s[2] = 0x3f800000u;
    s[3] = 0x3f000000u;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    r12 = (r0) - (r3);
    if (Z) { goto L_002a6af0; }
    if (N == V) { goto L_002a6ac8; }
    r12 = 0x1909u;
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r3 = (r0) - (r12);
    if (Z) { goto L_002a6b4c; }
    if (N == V) { goto L_002a6a78; }
    r0 = (r0) - (0x1900u);
    r0 = _cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_002a6b70; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002a6af0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002a6ac4; }
    goto L_002a6a94;
L_002a6a78:;
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_002a6b1c; }
    r0 = (r3) - (0x4d00u);
    r0 = _cfg_sub_f(r0, 0xf7u, N, Z, C, V);
    if (Z) { goto L_002a6b40; }
    (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V);
    if (!Z) { goto L_002a6ac4; }
L_002a6a94:;
    r0 = (r1) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = 0x40800000u; }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002a6bac; }
    r0 = (r0) - (0x6c00u);
    r0 = _cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_002a6b14; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_002a6b14; }
L_002a6ac4:;
    return r0;
L_002a6ac8:;
    r0 = (r12) - (0x2u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002a6b70; case 1u: goto L_002a6b4c; case 2u: goto L_002a6b1c; case 3u: goto L_002a6b40; case 4u: goto L_002a6b98; case 5u: goto L_002a6ba4; default: break; } }
    return r0;
L_002a6af0:;
    r0 = (r1) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = 0x40400000u; }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002a6bac; }
    r0 = (r0) - (0x6f00u);
    r0 = _cfg_sub_f(r0, 0x62u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (!Z) { goto L_002a6ac4; }
L_002a6b14:;
    s[0] = s[1];
    goto L_002a6bac;
L_002a6b1c:;
    r0 = (r1) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_002a6b14; }
    r0 = (r0) - (0x5300u);
    r0 = _cfg_sub_f(r0, 0x5fu, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (!Z) { goto L_002a6ac4; }
    goto L_002a6ba8;
L_002a6b40:;
    s[0] = s[1];
    r0 = 0x6u;
    goto L_002a6bac;
L_002a6b4c:;
    r0 = (r1) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x7u; }
    if (Z) { goto L_002a6ba8; }
    r0 = (r0) - (0x5000u);
    r0 = _cfg_sub_f(r0, 0x360u, N, Z, C, V);
    if (Z) { r0 = 0xau; }
    if (!Z) { goto L_002a6ac4; }
    goto L_002a6b90;
L_002a6b70:;
    r0 = (r1) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x8u; }
    if (Z) { goto L_002a6ba8; }
    r0 = (r0) - (0x5000u);
    r0 = _cfg_sub_f(r0, 0x360u, N, Z, C, V);
    if (Z) { r0 = 0xbu; }
    if (!Z) { goto L_002a6ac4; }
L_002a6b90:;
    s[0] = s[3];
    goto L_002a6bac;
L_002a6b98:;
    s[0] = s[3];
    r0 = 0xcu;
    goto L_002a6bac;
L_002a6ba4:;
    r0 = 0xdu;
L_002a6ba8:;
    s[0] = s[2];
L_002a6bac:;
    _cfg_wr32(r2, r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f4af0, 432)
// Capstone ARM full coverage (108 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002f4af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f4af0");
extern "C" u32 __h18_lift_002f4af0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r6 = 0x432cc8u;
    r5 = _cfg_rd32(r6);
    _cfg_wr8((r5 + 0x5u), r0);
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f4b20; }
    r0 = 0x0u;
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_00287990(r0, r1, r2, r3);
L_002f4b20:;
    r4 = 0x0u;
L_002f4b24:;
    r1 = r4;
    r0 = 0x34u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002f4b24; }
    r0 = 0x34u;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00122e28, 436)
// Capstone ARM full coverage (109 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00122e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00122e28");
extern "C" u32 __h18_lift_00122e28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = (~(0x0u));
    r6 = 0x4655e8u;
    r1 = 0x8acu;
    _cfg_wr32(r6, r0);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00137aa0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    _cfg_wr32(r1, r0);
    r0 = 0x0u;
    r0 = __h18_call_001379d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r4 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00122ea0; }
    r3 = 0x9cu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00122ea0; }
    r1 = 0x9cu;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32(r5, r4);
L_00122ea0:;
    r1 = _cfg_rd32(r6);
    r7 = 0x44e334u;
    _cfg_wr32((r1 + 0x8u), r5);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122f20; }
    r0 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { r9 = 0x0u; }
    if (Z) { goto L_00122eec; }
L_00122ecc:;
    r0 = 0x1u;
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32(r6);
    r1 = 0x9cu;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r9;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00122eec:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r4) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122f20; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00122f20:;
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_00122f7c; }
L_00122f34:;
    r0 = (r5) + ((r5 << 4u));
    r8 = (r4) + ((r0 << 2u));
    r0 = (r8) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r8) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00122f34; }
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122f7c; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00122f7c:;
    r0 = _cfg_rd32(r6);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122fa8; }
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122ecc; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00122fa8:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00122ecc; }
    r3 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_00122ecc;
    return r0;
}

// DECOMP_FUNC(0x0013d9f4, 436)
// Capstone ARM full coverage (109 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0013d9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013d9f4");
extern "C" u32 __h18_lift_0013d9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = r1;
    r5 = r2;
    r4 = r3;
    if (Z) { goto L_0013da20; }
    r1 = _cfg_rd32(r0);
    r2 = 0x10000002u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (Z) { r9 = r0; }
    if (Z) { goto L_0013da24; }
L_0013da20:;
    r9 = 0x0u;
L_0013da24:;
    r0 = (r8 << 1u);
    r10 = (r0) + (0x10u);
    r0 = (r0) + (0x2fu);
    r0 = (r0) & ~(0x1fu);
    r1 = (r0) + (r10);
    r0 = _cfg_rd32(r4);
    r6 = 0x860u;
    r2 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_0013db84; }
    r0 = _cfg_rd32(r5);
    r2 = 0x20u;
    r1 = r6;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0013db88; }
    r3 = 0x420e18u;
    _cfg_wr32((r0 + 0x2cu), r8);
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    }
    r6 = (r0) + (0x204u);
    _cfg_wr8((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x1f8u), r2);
    _cfg_wr32((r0 + 0x1fcu), r2);
    _cfg_wr32((r0 + 0x200u), r2);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = r2;
L_0013daa8:;
    r12 = ((r3 << 3u)) - (r3);
    r3 = (r3) + (0x1u);
    r12 = (r0) + ((r12 << 2u));
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    _cfg_wr32((r12 + 0x44u), r2);
    _cfg_wr32((r12 + 0x4cu), r2);
    _cfg_wr32((r12 + 0x48u), r2);
    _cfg_wr32((r12 + 0x50u), r2);
    if (N != V) { goto L_0013daa8; }
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x1cu), r2);
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x24u), r2);
    r6 = r1;
    r8 = (r1) + (0x210u);
    r4 = 0x0u;
    _cfg_wr32((r0 + 0x28u), r2);
L_0013daf8:;
    r0 = (r7) + (0x1fu);
    r0 = (r0) & ~(0x1fu);
    r5 = (r6) + ((r4 << 2u));
    r7 = (r0) + (r10);
    _cfg_wr32((r5 + 0x1f8u), r0);
    r0 = 0x20000u;
    r0 = __h18_call_002c39a4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((r5 + 0x1f8u));
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r0 = (r0) - (r9);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr32((r5 + 0x200u), r0);
    if (N != V) { goto L_0013daf8; }
    r0 = 0x0u;
L_0013db44:;
    r1 = (r8) + (0x1fu);
    r2 = (r6) + ((r0 << 2u));
    r1 = (r1) & ~(0x1fu);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r8 = (r1) + (0x220u);
    _cfg_wr32((r2 + 0xcu), r1);
    if (N != V) { goto L_0013db44; }
    r0 = (r8) + (0x1fu);
    r0 = (r0) & ~(0x1fu);
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = (r0) + (0x100u);
    r0 = (r0) + (0x9fu);
    r0 = (r0) & ~(0x1fu);
    _cfg_wr32((r6 + 0x24u), r0);
    r0 = r6;
L_0013db84:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0013db88:;
    r0 = _cfg_rd32(r4);
    r1 = r7;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00152f7c, 440)
// Capstone ARM full coverage (110 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00152f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152f7c");
extern "C" u32 __h18_lift_00152f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x4u));
    r6 = r2;
    r4 = r1;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152fbc; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r2 = 0x80u;
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r1 = 0x3u; }
    r0 = r5;
    r0 = __h18_call_00144fbc(r0, r1, r2, r3);
    r5 = r0;
L_00152fbc:;
    r1 = 0x40934cu;
    r2 = 0x4u;
    r0 = r5;
    r0 = __h18_call_002c1a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00152fe4; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_00152fe4:;
    r0 = _cfg_rd32((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_00153064; }
L_00152ff8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_logic_f((r0) & (0x60u), N, Z);
    _cfg_wr32((r4 + 0xcu), r5);
    if (Z) { goto L_00153044; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00153108; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = 0x20000u;
    if (Z) { goto L_00153044; }
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153060; }
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) | (0x20u);
L_00153040:;
    _cfg_wr32((r4 + 0x10u), r1);
L_00153044:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153060; }
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r4 + 0x10u), r0);
L_00153060:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00153064:;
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
    if (!Z) { goto L_001530f4; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x40u), r0);
L_001530f4:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r5);
    _cfg_wr32((r1 + 0x24u), r0);
    goto L_00152ff8;
L_00153108:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = 0x30000u;
    if (Z) { goto L_00153044; }
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153060; }
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) | (0x40u);
    goto L_00153040;
    return r0;
}

// DECOMP_FUNC(0x0022af78, 440)
// Capstone ARM full coverage (110 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0022af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022af78");
extern "C" u32 __h18_lift_0022af78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r8 = r0;
    r0 = ((r6 << 3u)) - (r1);
    r10 = r2;
    r0 = (r0) + ((r0 << 2u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = (r8) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r4 = _cfg_rd32((sp + 0x30u));
    r7 = r3;
    r0 = (r0) + (0x254u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022aff4; }
    r1 = (r6) + (0x15u);
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = _cfg_rd16s((r0 + 0x8u));
    r5 = _cfg_rd16s((r0 + 0xau));
    r2 = 0x1u;
    r3 = r9;
    r1 = 0x2au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    goto L_0022b024;
L_0022aff4:;
    r1 = (r6) + (0x5u);
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = _cfg_rd16s((r0 + 0x8u));
    r5 = _cfg_rd16s((r0 + 0xau));
    r2 = 0x0u;
    r3 = r9;
    r1 = 0x2au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_0022b024:;
    r0 = (0x100u) - (r4);
    s[0] = r0;
    s[1] = 0x3b800000u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { goto L_0022b068; }
    r1 = 0x14u;
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    r3 = _cfg_rd16s((r0 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0xau));
    if (Z) { r1 = 0x72e027ffu; }
    r0 = 0x3u;
    if (!Z) { r1 = (~(0x0u)); }
    goto L_0022b084;
L_0022b068:;
    r1 = 0x4u;
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x323232ffu;
    r0 = 0x2u;
L_0022b084:;
    r12 = (r12) + (r5);
    s[0] = r12;
    r3 = (r3) + (r9);
    r2 = (r8) + ((r10 << 2u));
    s[4] = s[16];
    s[2] = s[17];
    r2 = _cfg_rd32((r2 + 0x530u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r3;
    s[3] = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0022b0f4; }
    r1 = (r6) + (0x15u);
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0x8u));
    r1 = _cfg_rd32((r8 + 0xc5cu));
    r0 = _cfg_rd16s((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N == V) { goto L_0022b100; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = 0x12u;
    r1 = 0x2au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0022b0f4:;
    sp = (sp) + (0x8u);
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
L_0022b100:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = 0x13u;
    r1 = 0x2au;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x00121394, 444)
// Capstone ARM full coverage (111 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00121394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121394");
extern "C" u32 __h18_lift_00121394(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = _cfg_rd8((r0 + 0x8bu));
    r4 = 0x0u;
    r5 = 0x1u;
    if (Z) { goto L_00121478; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_001213c8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00121470; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00121470; }
L_001213c8:;
    r3 = _cfg_rd32((r0 + 0x80u));
    r12 = _cfg_rd32((r0 + 0x7cu));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { s[0] = _cfg_rd32((r0 + 0x78u)); }
    if (N == V) { goto L_00121404; }
    s[1] = r3;
    s[3] = _cfg_rd32((r0 + 0x78u));
    s[0] = _cfg_rd32((r0 + 0x74u));
    s[2] = r12;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
L_00121404:;
    s[1] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { s[1] = _cfg_rd32((r0 + 0x78u)); }
    if (N == V) { goto L_00121458; }
    s[2] = r3;
    s[4] = _cfg_rd32((r0 + 0x78u));
    s[1] = _cfg_rd32((r0 + 0x74u));
    s[3] = r12;
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
L_00121458:;
    r2 = (r0) + (0x7cu);
    _cfg_wr32((r0 + 0x74u), s[1]);
    _cfg_wr32((r0 + 0x78u), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr8((r0 + 0x8cu), r4);
    _cfg_wr8((r0 + 0x8bu), r5);
L_00121470:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00121478:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121470; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00121470; }
    r3 = _cfg_rd32((r0 + 0x80u));
    r12 = _cfg_rd32((r0 + 0x7cu));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { s[1] = _cfg_rd32((r0 + 0x78u)); }
    if (N == V) { goto L_001214cc; }
    s[1] = r3;
    s[3] = _cfg_rd32((r0 + 0x78u));
    s[0] = _cfg_rd32((r0 + 0x74u));
    s[2] = r12;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
L_001214cc:;
    s[2] = r2;
    s[0] = 0x3f800000u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[1];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { s[1] = _cfg_rd32((r0 + 0x78u)); }
    if (N == V) { goto L_00121524; }
    s[2] = r3;
    s[4] = _cfg_rd32((r0 + 0x78u));
    s[1] = _cfg_rd32((r0 + 0x74u));
    s[3] = r12;
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
L_00121524:;
    r2 = (r0) + (0x7cu);
    _cfg_wr32((r0 + 0x74u), s[1]);
    _cfg_wr32((r0 + 0x78u), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = 0x3u;
    _cfg_wr8((r0 + 0x8bu), r1);
    _cfg_wr8((r0 + 0x8cu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028f758, 444)
// Capstone ARM full coverage (111 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028f758");
extern "C" u32 __h18_lift_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[18] = s[0];
    sp = (sp) - (0x3cu);
    s[16] = 0x0u;
    r0 = (sp) + (0x20u);
    s[17] = s[16];
    r0 = __h18_call_002aecd8(r0, r1, r2, r3);
    r0 = 0x464a70u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!C || Z) { goto L_0028f8b4; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_add_f(r1, (r0 << 2u), N, Z, C, V);
    if (Z) { goto L_0028f8b4; }
    r4 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x30u;
    r0 = sp;
    r1 = r4;
    r0 = __h18_call_002aece4(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x8u));
    r6 = r0;
    r0 = sp;
    r1 = r2;
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (Z) { goto L_0028f7f4; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((r1 + r2));
L_0028f7f4:;
    /* nop */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(sp);
    r0 = (r0) - (r5);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028f898; }
L_0028f810:;
    r0 = _cfg_rd32(r4);
    r1 = r7;
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f8c4; }
    r0 = _cfg_rd32(r4);
    r2 = r7;
    r1 = (sp) + (0x20u);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = _cfg_rd8s((sp + 0x26u));
    r3 = _cfg_rd32((sp + 0x8u));
    r0 = sp;
    s[0] = r1;
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    r0 = (r0) + (_cfg_asr32(r3, 1u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    if (Z) { goto L_0028f87c; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((r1 + r2));
L_0028f87c:;
    /* nop */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r7 = r0;
L_0028f888:;
    r0 = _cfg_rd32(sp);
    r0 = (r0) - (r5);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028f810; }
L_0028f898:;
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    sp = (sp) + (0x3cu);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[17] = s[16]; }
    s[0] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0028f8b4:;
    sp = (sp) + (0x3cu);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0028f8c4:;
    r2 = _cfg_rd32((sp + 0x8u));
    r0 = sp;
    r1 = r2;
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (Z) { goto L_0028f8ec; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((r1 + r2));
L_0028f8ec:;
    /* nop */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8s((sp + 0x26u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    goto L_0028f888;
    return r0;
}

// DECOMP_FUNC(0x002b68dc, 444)
// Capstone ARM full coverage (111 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002b68dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b68dc");
extern "C" u32 __h18_lift_002b68dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = r0;
    r10 = r2;
    r7 = r3;
    r9 = 0x44ea00u;
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0x528u));
    r11 = r0;
    r0 = __h18_call_002ae49c(r0, r1, r2, r3);
    r6 = (r0) - (0x1u);
    r0 = r11;
    r0 = __h18_call_002ae474(r0, r1, r2, r3);
    r4 = (r0) - (0x1u);
    r0 = r11;
    r0 = __h18_call_00138b68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (Z) { goto L_002b6930; }
    r0 = (r0) - (0x500u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b6a74; }
L_002b6930:;
    r0 = (r8) + (r10);
    r0 = (r6) - (r0);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = (r6) - (r8);
    if (N != V) { r0 = 0x0u; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = (r5) + (r7);
    if (N != V) { r8 = 0x0u; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r6; }
    (void)_cfg_sub_f(r8, r6, N, Z, C, V);
    r1 = (r4) - (r1);
    r7 = (r4) - (r5);
    r1 = (r1) + (0x1u);
    if (!Z && (N == V)) { r8 = r6; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32(r9);
    if (N != V) { r1 = 0x0u; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { r7 = 0x0u; }
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r5 = (r2) + (0x1000u);
    if (!Z && (N == V)) { r1 = r4; }
    r5 = (r5) + (0x32cu);
    r0 = (r1) | ((r0 << 16u));
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z && (N == V)) { r7 = r4; }
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r6 = 0x0u;
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002b69dc; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_002b69dc:;
    r1 = _cfg_rd32(r9);
    r0 = (r7) | ((r8 << 16u));
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x34cu);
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
    if (Z) { goto L_002b6a24; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002b6a24:;
    r1 = _cfg_rd32(r9);
    r0 = 0x3u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002b6a6c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002b6a6c:;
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
L_002b6a74:;
    r0 = r11;
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + ((r4 >> 31u)); }
    if (!Z) { r5 = (r5 << 1u); }
    if (!Z) { r7 = (r7 << 1u); }
    if (Z) { r4 = _cfg_asr32(r0, 1u); }
    goto L_002b6930;
    return r0;
}

// DECOMP_FUNC(0x00128098, 448)
// Capstone ARM full coverage (112 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00128098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128098");
extern "C" u32 __h18_lift_00128098(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471b5cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x98u);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r2 = 0x14u;
    r3 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002ada98(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00128210; }
    r6 = (sp) + (0x78u);
    r0 = sp;
    r0 = __h18_call_002c586c(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x90u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0x3cu);
    r0 = __h18_call_002ad8f8(r0, r1, r2, r3);
    r3 = (sp) + (0x3cu);
    r5 = 0x0u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x30u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (sp) + (0x30u);
    _cfg_wr8((sp + 0x38u), r5);
    _cfg_wr8((sp + 0x39u), r5);
    r0 = (sp) + (0x70u);
    _cfg_wr8((sp + 0x37u), r5);
    _cfg_wr16((sp + 0x3au), r5);
    r0 = __h18_call_00139f20(r0, r1, r2, r3);
    r0 = __h18_call_0013924c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r1 = 0x18u;
    { u32 _a = (sp + 0x70u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (sp) + (0x40u);
    _cfg_wr16((sp + 0x7eu), r5);
    r0 = __h18_call_00139230(r0, r1, r2, r3);
    r1 = _cfg_rd16((sp + 0x40u));
    r3 = _cfg_rd16((sp + 0x42u));
    r0 = (sp) + (0x40u);
    r2 = 0x0u;
    r12 = 0xbu;
L_00128144:;
    r4 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r1 = (r1) + (r3);
    r3 = _cfg_rd16((r0 + 0x2u));
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r2 = (r2) + (r4);
    if (!Z) { goto L_00128144; }
    r0 = (r1) + (r2);
    r1 = _cfg_rd16((sp + 0x6eu));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x84u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = (sp) + (0x10u);
    _cfg_wr16((r6 + 0x10u), r0);
    r0 = _cfg_rd8((sp + 0x34u));
    _cfg_wr8((r6 + 0x12u), r0);
    r0 = _cfg_rd8((sp + 0x35u));
    _cfg_wr8((r6 + 0x13u), r0);
    r0 = 0x4f00u;
    _cfg_wr32((sp + 0x78u), r0);
    r0 = 0x420768u;
    _cfg_wr16((sp + 0x7cu), r5);
    _cfg_wr32((sp + 0x18u), r5);
    _cfg_wr32((sp + 0x1cu), r5);
    _cfg_wr32((sp + 0x20u), r5);
    _cfg_wr32((sp + 0x24u), r5);
    _cfg_wr32((sp + 0x28u), r5);
    r2 = _cfg_rd32(r0);
    r3 = r2;
    _cfg_wr32((sp + 0x10u), r2);
    r3 = _cfg_rd32((r3 - 0x30u));
    r2 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r1 + r3), r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = r1;
    r0 = __h18_call_00139268(r0, r1, r2, r3);
    r1 = (sp) + (0x78u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bba04(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00128208; }
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r5);
L_00128208:;
    sp = (sp) + (0x98u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00128210:;
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00128238; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0xb4u, N, Z, C, V);
    if (N != V) { goto L_00128238; }
    (void)_cfg_sub_f(r1, 0xc7u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00128208; }
L_00128238:;
    r1 = 0x128240u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00128208; }
    sp = (sp) + (0x98u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bb988(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00206204, 448)
// Capstone ARM full coverage (112 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00206204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00206204");
extern "C" u32 __h18_lift_00206204(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = (r0) + (0x2100u);
    r8 = (r0) + (0x2000u);
    _cfg_wr16((r7 + 0x8cu), r2);
    _cfg_wr16((r7 + 0x8eu), r3);
    _cfg_wr32((r8 + 0x184u), r1);
    r1 = 0x0u;
    r0 = r1;
    r2 = (~(0x0u));
L_0020622c:;
    r3 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0x1u);
    r3 = (r3) + (0x2100u);
    r12 = (r4) + ((r1 << 1u));
    r12 = (r12) + (0x2100u);
    r0 = (r0) + (0x2u);
    _cfg_wr16((r3 + 0xe4u), r2);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r12 + 0xe4u), r2);
    if (N != V) { goto L_0020622c; }
    r2 = (r8) + (0x17cu);
    r0 = 0x0u;
    r1 = 0x2u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r5 = r0;
L_0020626c:;
    r1 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    _cfg_wr8((r0 + 0x85u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3du, N, Z, C, V);
    if (N != V) { goto L_0020626c; }
    r0 = _cfg_rd16s((r7 + 0x8cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020637c; }
    r9 = 0xfa6u;
    r11 = (r9) - (0x5u);
    r10 = (r9) | (_cfg_asr32(r9, 9u));
L_002062ac:;
    r0 = _cfg_rd32((r8 + 0x184u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    if (Z) { goto L_00206380; }
    r1 = 0x1u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0xb10u);
    r1 = 0x8u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1000u);
    r0 = (r0) + (0x88u);
    r1 = 0x3u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1800u);
    r0 = (r0) + (0x378u);
    r1 = r10;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1600u);
    r1 = r11;
L_00206304:;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x2u;
    r0 = (r0) + ((r0 << 2u));
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r6) + (0xb10u);
    r1 = 0x5u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r6) + (0x1000u);
    r0 = (r0) + (0x88u);
    r1 = 0x3u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r6) + (0x1800u);
    r0 = (r0) + (0x378u);
    r1 = 0xau;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r6 = (r6) + (0x400u);
    r6 = (r6) + (0x198u);
    r1 = 0x6u;
    r0 = r6;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0x8cu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002062ac; }
L_0020637c:;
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
L_00206380:;
    r1 = 0x0u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0xb10u);
    r1 = 0x7u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1000u);
    r0 = (r0) + (0x88u);
    r1 = 0x2u;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1800u);
    r0 = (r0) + (0x378u);
    r1 = r9;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = (r6) + (0x1600u);
    r1 = 0xfa0u;
    goto L_00206304;
    return r0;
}

// DECOMP_FUNC(0x003eb334, 448)
// Capstone ARM full coverage (112 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003eb334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eb334");
extern "C" u32 __h18_lift_003eb334(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = s[0];
    r3 = 0x0u;
    r1 = (r0) - (0x800000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    (void)_cfg_sub_f(r1, 0x7f000000u, N, Z, C, V);
    if (!C) { goto L_003eb3cc; }
    r1 = 0xff000000u;
    (void)_cfg_sub_f(r1, (r0 << 1u), N, Z, C, V);
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[0])); }
    if (!C) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); sp += 8u; }
    if (!C) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r1 = (r0) + (0xc0000000u);
    r1 = _cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (Z) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); sp += 8u; }
    if (Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    s[16] = 0x0u;
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003eb398; }
    r0 = 0x1u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[16]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003eb398:;
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003eb3bc; }
    r0 = 0x2u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[1] = 0xbf800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[16]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003eb3bc:;
    s[1] = 0x4b000000u;
    r3 = (~(0x16u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = s[0];
L_003eb3cc:;
    r2 = (~(0x7eu));
    r1 = (r0) + (0x80000u);
    r12 = (r2) + (_cfg_asr32(r1, 23u));
    r1 = (r0 << 9u);
    r1 = (r1) + (0x10000000u);
    r0 = (r0) - ((r12 << 23u));
    r2 = (r1 >> 29u);
    s[0] = r0;
    r1 = 0x3f800000u;
    r1 = (r1) + ((r2 << 20u));
    s[1] = r1;
    r1 = (r3) + (r12);
    r0 = (r1) | (r2); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003eb480; }
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = 0x2c67cu;
    s[3] = 0x3eccf166u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[2] = 0x3f2aaaaau;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    r0 = (0x3eb430u) + (r0);
    s[1] = r1;
    r0 = (r0) + ((r2 << 2u));
    s[3] = _cfg_rd32(r0);
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2c678u;
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[2] = 0x3f317000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[2])));
    r0 = (0x3eb454u) + (r0);
    s[2] = r1;
    s[5] = 0x3805fdf4u;
    r0 = (r0) + ((r2 << 2u));
    s[4] = _cfg_rd32(r0);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[2] = 0x40000000u;
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003eb480:;
    s[1] = 0x3f800000u;
    s[2] = 0x3e42ed21u;
    s[3] = 0x3eaaabc1u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = 0xbe80110au;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[2] = 0xbeffffffu;
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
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

// DECOMP_FUNC(0x003a8cc0, 452)
// Capstone ARM full coverage (113 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003a8cc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003a8cc0");
extern "C" u32 __h18_lift_003a8cc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r9 = (r0) + (0x590u);
    r0 = _cfg_rd32((r0 + 0x590u));
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x15cu);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = __h18_call_002339ac(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1a8u);
    r10 = r0;
    r0 = __h18_call_0022e490(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x5a4u));
    r8 = (r5) + (0x500u);
    r11 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_003a8d74; }
    r0 = r5;
    r0 = __h18_call_003a9dd4(r0, r1, r2, r3);
L_003a8d1c:;
    r0 = _cfg_rd32((r5 + 0x590u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r1 = (r1) | (0x1000u);
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd8((r8 + 0xa4u));
    r3 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a8e54; }
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    r2 = 0x1030u;
    r0 = _cfg_rd32((sp + 0x8u));
    if (N == V) { r3 = 0xau; }
    r1 = 0x1cu;
    r0 = __h18_call_00233804(r0, r1, r2, r3);
L_003a8d68:;
    _cfg_wr8((r5 + 0x56cu), r11);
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
L_003a8d74:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a8dd8; }
    r0 = _cfg_rd16((r0 + 0x16u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003a8dd8; }
    r0 = _cfg_rd16(r6);
    r7 = (r7) + (0x1u);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a8dd8; }
    r1 = _cfg_rd16(r6);
    r2 = 0x0u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0022e310(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = r10;
    _cfg_wr8((sp + 0x28u), r11);
    r0 = __h18_call_0022e2ec(r0, r1, r2, r3);
L_003a8dd8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x500u, N, Z, C, V);
    if (N != V) { goto L_003a8d74; }
    r0 = 0xa5aeu;
    r2 = 0x1u;
    r1 = r2;
    _cfg_wr16((r0 + r5), r7);
    r0 = r5;
    r0 = __h18_call_0022cb88(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r2 = _cfg_rd16s((r8 + 0xa8u));
    r3 = 0x0u;
    r1 = 0xau;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r5) + (0x20u);
    r0 = r0;
    r0 = r10;
    _cfg_wr8((r5 + 0x2du), r11);
    r0 = __h18_call_0022e244(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x94u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a8d1c;
L_003a8e54:;
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    r2 = 0x40eu;
    r0 = _cfg_rd32((sp + 0x8u));
    if (N == V) { r3 = 0xau; }
    r1 = 0x1du;
    r0 = __h18_call_00233804(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a8d68;
    return r0;
}

// DECOMP_FUNC(0x00144ab8, 456)
// Capstone ARM full coverage (114 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00144ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00144ab8");
extern "C" u32 __h18_lift_00144ab8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4729b8u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00144be8; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x4e2cu;
    r4 = 0x0u;
    r0 = (r1) + (0x4e00u);
    r12 = _cfg_rd16s(r0);
    r3 = _cfg_rd16((r0 + 0x2u));
    r6 = ((r12 << 3u)) - (r12);
    r12 = (r6) + ((r12 << 5u));
    r12 = (r1) + ((r12 << 3u));
    _cfg_wr8((r12 + 0x1u), r3);
    r3 = _cfg_rd16s(r0);
    r2 = _cfg_rd32((r2 + r1));
    r12 = ((r3 << 3u)) - (r3);
    r3 = (r12) + ((r3 << 5u));
    r3 = (r1) + ((r3 << 3u));
    _cfg_wr8((r3 + 0x2u), r2);
    r2 = _cfg_rd16s(r0);
    r3 = _cfg_rd32((r5 + 0xcu));
    r12 = ((r2 << 3u)) - (r2);
    r2 = (r12) + ((r2 << 5u));
    r2 = (r1) + ((r2 << 3u));
    _cfg_wr32((r2 + 0x4u), r3);
    r2 = _cfg_rd16s(r0);
    r3 = _cfg_rd32((r5 + 0x10u));
    r12 = ((r2 << 3u)) - (r2);
    r2 = (r12) + ((r2 << 5u));
    r2 = (r1) + ((r2 << 3u));
    _cfg_wr32((r2 + 0x8u), r3);
    _cfg_wr32((r5 + 0xcu), r4);
    _cfg_wr32((r5 + 0x10u), r4);
    r2 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00144bf0; }
    r3 = _cfg_rd16s(r0);
    r12 = ((r3 << 3u)) - (r3);
    r3 = (r12) + ((r3 << 5u));
    r3 = (r1) + ((r3 << 3u));
    _cfg_wr8((r3 + 0x2u), r2);
    r3 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd16((r3 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (!Z) { r3 = (r3) + (0x4u); }
    if (Z) { goto L_00144bb4; }
L_00144b88:;
    r7 = _cfg_rd16s(r0);
    r6 = _cfg_rd16(r3);
    r3 = (r3 + 0x2u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r8 = ((r7 << 3u)) - (r7);
    r7 = (r8) + ((r7 << 5u));
    r7 = (r1) + ((r7 << 3u));
    r7 = (r7) + ((r12 << 1u));
    r7 = (r7) + (0x100u);
    r12 = (r12) + (0x1u);
    _cfg_wr16((r7 + 0x8u), r6);
    if (!Z) { goto L_00144b88; }
L_00144bb4:;
    r2 = _cfg_rd16s(r0);
    r3 = _cfg_rd32((r5 + 0x8u));
    r12 = ((r2 << 3u)) - (r2);
    r3 = _cfg_rd16((r3 + 0x34u));
    r2 = (r12) + ((r2 << 5u));
    r1 = (r1) + ((r2 << 3u));
    r1 = (r1) + ((r3 << 1u));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x8u), r4);
L_00144bd8:;
    r1 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (N != V) { r1 = (r1) + (0x1u); }
    if (N != V) { _cfg_wr16(r0, r1); }
L_00144be8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_00144bf0:;
    r2 = _cfg_rd16s(r0);
    r3 = 0x4eaa1cu;
    r12 = ((r2 << 3u)) - (r2);
    r2 = (r12) + ((r2 << 5u));
    r2 = (r1) + ((r2 << 3u));
    _cfg_wr8((r2 + 0x2u), r4);
    r2 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_00144bd8; }
L_00144c18:;
    r4 = _cfg_rd16s(r0);
    r12 = (r3) + ((r2 << 1u));
    r5 = ((r4 << 3u)) - (r4);
    r4 = (r5) + ((r4 << 5u));
    r5 = _cfg_rd16(r12);
    r4 = (r1) + ((r4 << 3u));
    r4 = (r4) + ((r2 << 1u));
    r4 = (r4) + (0x100u);
    _cfg_wr16((r4 + 0x8u), r5);
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00144bd8; }
    r12 = _cfg_rd16s(r0);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x18u, N, Z, C, V);
    r4 = ((r12 << 3u)) - (r12);
    r12 = (r4) + ((r12 << 5u));
    r12 = (r1) + ((r12 << 3u));
    r4 = _cfg_rd8((r12 + 0x2u));
    r4 = (r4) + (0x1u);
    _cfg_wr8((r12 + 0x2u), r4);
    if (N != V) { goto L_00144c18; }
    goto L_00144bd8;
    return r0;
}

// DECOMP_FUNC(0x00287790, 456)
// Capstone ARM full coverage (114 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00287790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287790");
extern "C" u32 __h18_lift_00287790(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { _cfg_wr32(r4, r0); }
    r0 = 0x235u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002877f0; }
    r0 = __h18_call_002c60ec(r0, r1, r2, r3);
    r6 = 0x535u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (~(0x0u));
    if (!Z && (N == V)) { goto L_00287808; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002877f4; }
    r1 = 0xdu;
    r0 = 0xbu;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = r0;
    r2 = 0x1u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_002877ec:;
    _cfg_wr32(r4, r5);
L_002877f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002877f4:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r2 = 0x1u;
    r1 = r2;
    return __h18_call_002899c4(r0, r1, r2, r3);
L_00287808:;
    r7 = 0x534u;
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N == V) { goto L_0028784c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028782c; }
    r1 = 0xau;
    r0 = 0x6u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = r0;
L_0028782c:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r7;
    goto L_0028789c;
L_0028784c:;
    r8 = 0x533u;
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N == V) { goto L_002878ac; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287870; }
    r1 = 0x4u;
    r0 = 0x3u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = r0;
L_00287870:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r7;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r8;
L_0028789c:;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002877f0; }
    goto L_002877ec;
L_002878ac:;
    r3 = 0x213u;
    (void)_cfg_sub_f(r0, 0x50u, N, Z, C, V);
    if (N == V) { goto L_002878cc; }
    r2 = 0x1u;
    r5 = 0x2u;
    r1 = r2;
    r0 = r3;
    goto L_002878f8;
L_002878cc:;
    r9 = 0x212u;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { goto L_00287900; }
    r5 = 0x1u;
    r2 = r5;
    r1 = r5;
    r0 = r3;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r9;
L_002878f8:;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    goto L_00287870;
L_00287900:;
    r2 = 0x1u;
    r5 = 0x0u;
    r1 = r2;
    r0 = r3;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r9;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = (r2) + (0x210u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00287870;
    return r0;
}

// DECOMP_FUNC(0x00351040, 456)
// Capstone ARM full coverage (114 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00351040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00351040");
extern "C" u32 __h18_lift_00351040(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x158u);
    r0 = __h18_call_0034f058(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00351070; }
L_0035105c:;
    r0 = (r4) + (0x158u);
    r0 = __h18_call_0034ef74(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035105c; }
L_00351070:;
    r0 = 0x0u;
    r2 = (r4) + (0x148u);
    r3 = _cfg_rd32((r4 + 0x1cu));
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_00351084:;
    r1 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r1 + 0x46cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0035111c; }
    r2 = _cfg_rd32((r4 + 0x14cu));
    r12 = _cfg_rd32((r4 + 0x148u));
    r2 = (r2) | (r12); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_003510d0; }
    r2 = _cfg_rd32((r1 + 0x47cu));
    r12 = (r4) + ((r0 << 7u));
    r5 = _cfg_asr32(r2, 31u);
    r5 = (r2) + ((r5 >> 28u));
    r5 = (r5) & ~(0xfu);
    r2 = (r2) - (r5);
    r5 = (r4) + (0x148u);
    r12 = (r12) + ((r2 << 3u));
    r12 = (r12) + (0x30u);
    { u32 _b = r12;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
L_003510d0:;
    r2 = _cfg_rd32((r1 + 0x46cu));
    r2 = (r2) + ((r2 << 2u));
    r2 = (r4) + ((r2 << 3u));
    r2 = _cfg_add_f(r2, 0x30cu, N, Z, C, V);
    if (Z) { goto L_003510f8; }
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x1u; }
L_003510f8:;
    r12 = (r1) + (0x400u);
    r1 = _cfg_rd32((r1 + 0x47cu));
    r12 = (r12) + (0x7cu);
    r1 = (r1) + (r2);
    _cfg_wr32(r12, r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { r1 = (r1) + (r2); }
    if (Z) { _cfg_wr32((r4 + 0x1cu), r1); }
L_0035111c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00351084; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
L_0035113c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003511e8; }
    r0 = _cfg_rd32((r4 + 0x46cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_00351168; }
    r0 = _cfg_rd32((r4 + 0x470u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { goto L_0035113c; }
L_00351168:;
    r1 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r1 + 0x46cu));
    r2 = (r2) + ((r2 << 2u));
    r2 = (r4) + ((r2 << 3u));
    r2 = _cfg_add_f(r2, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00351194; }
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V); }
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x1u; }
L_00351194:;
    r3 = _cfg_rd32((r1 + 0x474u));
    r1 = _cfg_rd32((r1 + 0x47cu));
    r1 = (r3) - (r1);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_003511ec; }
    r1 = (r4) + (0x138u);
    r3 = (r4) + ((r0 << 2u));
    r12 = (r4) + ((r0 << 7u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r3 + 0x47cu));
    r3 = _cfg_asr32(r0, 31u);
    r3 = (r0) + ((r3 >> 28u));
    r3 = (r3) & ~(0xfu);
    r0 = (r0) - (r3);
    r0 = (r12) + ((r0 << 3u));
    r3 = _cfg_rd32((r0 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_add_f(r1, r3, N, Z, C, V);
    _cfg_wr32((r4 + 0x140u), r1);
    r4 = (r4 + 0x140u);
    r0 = (r0) + (r2) + (C ? 1u : 0u);
    _cfg_wr32((r4 + 0x4u), r0);
L_003511e8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003511ec:;
    r0 = 0x7a120u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035113c;
    return r0;
}

// DECOMP_FUNC(0x00124fa8, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00124fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00124fa8");
extern "C" u32 __h18_lift_00124fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43da28u;
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_001250e0; }
L_00124fc4:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00125000; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125000; }
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0xacu));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
L_00125000:;
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00125068; }
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001250d4; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001250d4; }
    r0 = (r5) + ((r4 << 1u));
    r8 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r8 + 0xacu));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
    r0 = _cfg_rd16s((r8 + 0xaeu));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
    r0 = _cfg_rd16s((r8 + 0xb0u));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
L_00125068:;
    r0 = _cfg_rd8((r6 + 0x494u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_001250d4; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x4b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001250d4; }
    r0 = (r5) + ((r4 << 1u));
    r6 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r6 + 0xacu));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
    r0 = _cfg_rd16s((r6 + 0xaeu));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001250cc; }
    r0 = _cfg_rd16s((r6 + 0xb0u));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001250d4; }
L_001250cc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001250d4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00124fc4; }
L_001250e0:;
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

// DECOMP_FUNC(0x0013bae0, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
static __attribute__((always_inline)) inline s32 input_bits_as_s32_0013bae0(u32 bits) {
    return static_cast<s32>(bits);
}

static __attribute__((always_inline)) inline float input_vsqrt_0013bae0(float value) {
    float result;
    
#if defined(__arm__)
    asm volatile("vsqrt.f32 %0, %1" : "=t"(result) : "t"(value));
#else
    result = _cfg_sqrtf(value);
#endif

    return result;
}

extern "C" __attribute__((minsize)) s16* func_0013bae0(
    s16* output_x, s16* output_y, s32 sample_x, s32 sample_y,
    s32 calibration_a, s32 calibration_b) {
    (void)calibration_a;
    const u32 x_bits = static_cast<u32>(sample_x);
    const u32 y_bits = static_cast<u32>(sample_y);
    const u32 x_squared_bits = x_bits * x_bits;
    const u32 y_squared_bits = y_bits * y_bits;
    const u32 radius_squared_bits = y_squared_bits + x_squared_bits;
    const s32 radius_squared_i = input_bits_as_s32_0013bae0(radius_squared_bits);
    const float radius_squared = static_cast<float>(radius_squared_i);
    if (radius_squared == 0.0f) {
        *reinterpret_cast<u16*>(output_x) = 0;
        *reinterpret_cast<u16*>(output_y) = 0;
        return output_x;
    }

    const float boundary_extent = 36.0f;
    float boundary_x;
    float boundary_y;
    if (input_bits_as_s32_0013bae0(y_squared_bits)
        >= input_bits_as_s32_0013bae0(x_squared_bits)) {
        if (sample_y < 0) {
            boundary_x = -boundary_extent;
            boundary_y = (-boundary_extent * static_cast<float>(sample_x))
                       / static_cast<float>(sample_y);
        } else {
            boundary_x = boundary_extent;
            boundary_y = (boundary_extent * static_cast<float>(sample_x))
                       / static_cast<float>(sample_y);
        }
    } else if (sample_x < 0) {
        boundary_x = (-boundary_extent * static_cast<float>(sample_y))
                   / static_cast<float>(sample_x);
        boundary_y = -boundary_extent;
    } else {
        boundary_x = (boundary_extent * static_cast<float>(sample_y))
                   / static_cast<float>(sample_x);
        boundary_y = boundary_extent;
    }

    float boundary_squared = boundary_x * boundary_x;
    boundary_squared = boundary_squared + boundary_y * boundary_y;
    if (!(boundary_squared < 1600.0f)) boundary_squared = 1600.0f;
    if (radius_squared < boundary_squared) {
        *reinterpret_cast<u16*>(output_x) = 0;
        *reinterpret_cast<u16*>(output_y) = 0;
        return output_x;
    }

    const u32 b_bits = static_cast<u32>(calibration_b);
    const s32 b_squared_i = input_bits_as_s32_0013bae0(b_bits * b_bits);
    const s32 b_minus_40_i = input_bits_as_s32_0013bae0(b_bits - 40u);
    const float b_value = static_cast<float>(calibration_b);
    const float b_minus_40 = static_cast<float>(b_minus_40_i);
    const float boundary_radius = input_vsqrt_0013bae0(boundary_squared);
    const float input_radius = input_vsqrt_0013bae0(radius_squared);
    const float b_squared = static_cast<float>(b_squared_i);
    const float denominator = (b_value - boundary_radius) * input_radius;

    float scaled_x;
    float scaled_y;
    if (radius_squared < b_squared) {
        const float radius_delta = input_radius - boundary_radius;
        const float x_component = static_cast<float>(sample_x) * b_minus_40;
        const float y_component = static_cast<float>(sample_y) * b_minus_40;
        scaled_x = (x_component * radius_delta) / denominator;
        scaled_y = (y_component * radius_delta) / denominator;
    } else {
        const float x_component = static_cast<float>(sample_x) * b_minus_40;
        const float y_component = static_cast<float>(sample_y) * b_minus_40;
        scaled_x = x_component / input_radius;
        scaled_y = y_component / input_radius;
    }

    const s32 output_x_value = static_cast<s32>(scaled_x);
    *reinterpret_cast<u16*>(output_x) = static_cast<u16>(output_x_value);
    const s32 output_y_value = static_cast<s32>(scaled_y);
    *reinterpret_cast<u16*>(output_y) = static_cast<u16>(output_y_value);
    return output_x;
}

// DECOMP_FUNC(0x001dcb5c, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001dcb5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dcb5c");
extern "C" u32 __h18_lift_001dcb5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r4 = 0x44ea80u;
    r6 = 0x1u;
    r5 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001dcc1c; }
    r0 = 0x44f858u;
    _cfg_wr8((r4 + 0x6u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dcbac; }
    r1 = 0x3u;
    r0 = __h18_call_00262c1c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_001dcbac:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dcbc4; }
    r1 = 0x3u;
    r0 = __h18_call_00262c1c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_001dcbc4:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dcbdc; }
    r1 = 0x3u;
    r0 = __h18_call_00262bd4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r5);
L_001dcbdc:;
    r0 = (r4) + (0x50u);
    _cfg_wr32((r4 + 0x4cu), r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((r4 + 0x58u), r5);
    _cfg_wr32((r4 + 0x60u), r5);
    _cfg_wr32((r4 + 0x64u), r5);
    _cfg_wr32((r4 + 0x68u), r5);
    _cfg_wr8((r4 + 0x8u), r5);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dcc10; }
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r5);
L_001dcc10:;
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001dcc1c:;
    r0 = 0x1cu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dcc54; }
    r3 = 0x0u;
    r2 = r3;
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r5);
    r0 = 0x0u;
    /* nop */
    /* nop */
    goto L_001dcc60;
L_001dcc54:;
    s[0] = 0x0u;
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
L_001dcc60:;
    s[1] = 0x43000000u;
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[2] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[1] = 0x3dcccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0030ee2c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = 0xbdcccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0030ee44(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0021980c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r5);
    /* nop */
    r0 = __h18_call_00302458(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_002fcd20(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = r0;
    r0 = 0x1cu;
    /* nop */
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dcd04; }
    r0 = 0x1bu;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dcd04; }
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8(r4, r6); }
    if (!Z) { _cfg_wr8(r4, r5); }
L_001dcd04:;
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026e690, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0026e690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026e690");
extern "C" u32 __h18_lift_0026e690(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r4 = r0;
    r5 = r1;
    r7 = r2;
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + (r4 >> 3u)));
    r1 = (r4) & (0x7u);
    r8 = 0x1u;
    _cfg_logic_f((r0) & (((r1 >= 32u) ? 0u : (r8 << (r1 & 31u)))), N, Z);
    if (!Z) { goto L_0026e6dc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026e6e8; }
    r0 = r4;
    r0 = __h18_call_00282c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026e6e8; }
L_0026e6dc:;
    sp = (sp) + (0x48u);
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
L_0026e6e8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026e848; }
    r0 = _cfg_asr32(r0, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r1 = (r4) + ((r0 >> 29u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r1, 3u)) >= 32u ? 31u : (_cfg_asr32(r1, 3u)));
    r1 = (r1) & ~(0x7u);
    r0 = (r0) + (r6);
    r1 = (r4) - (r1);
    r2 = _cfg_rd8(r0);
    r1 = ((r1) >= 32u ? 0u : ((r8) << ((r1) & 31u)));
    r2 = (r2) | (r1);
    _cfg_wr8(r0, r2);
    r2 = _cfg_rd8((r0 + 0x12u));
    r1 = (r1) | (r2);
    _cfg_wr8((r0 + 0x12u), r1);
    r0 = __h18_call_0033522c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r9 = 0x1455dcu;
    r5 = ((r4) & 0xFFFFu);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    r10 = 0x0u;
    if (Z) { goto L_0026e7dc; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    _cfg_wr16((sp + 0x28u), r5);
    r3 = 0x40u;
    r1 = r8;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x26u)); }
    if (Z) { goto L_0026e7dc; }
L_0026e780:;
    /* nop */
    r0 = __h18_call_00215b60(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { r0 = r10; }
    if (Z) { goto L_0026e7cc; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    _cfg_wr16((sp + 0x28u), r5);
    r3 = 0x40u;
    r1 = r8;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0026e7cc:;
    r1 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026e7f8; }
    goto L_0026e7e4;
L_0026e7dc:;
    r0 = r10;
    goto L_0026e780;
L_0026e7e4:;
    r0 = _cfg_rd8((r0 + 0x2au));
    r0 = (r6) + ((r0 << 1u));
    r1 = _cfg_rd16((r0 + 0x24u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x24u), r1);
L_0026e7f8:;
    (void)_cfg_sub_f(r4, 0x2eu, N, Z, C, V);
    if (Z) { goto L_0026e814; }
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (Z) { goto L_0026e824; }
    (void)_cfg_sub_f(r4, 0x76u, N, Z, C, V);
    if (Z) { goto L_0026e838; }
    goto L_0026e848;
L_0026e814:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x520u;
    goto L_0026e830;
L_0026e824:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r2) + (0x520u);
L_0026e830:;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    goto L_0026e848;
L_0026e838:;
    r0 = 0x527u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026e848:;
    sp = (sp) + (0x48u);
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

// DECOMP_FUNC(0x002906a8, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002906a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002906a8");
extern "C" u32 __h18_lift_002906a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd50u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_rd32(r0);
    r5 = (r4) + (0x500u);
    r0 = _cfg_rd8((r4 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002906f4; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1fcu);
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x600u);
    r4 = _cfg_rd16((r0 + 0xc4u));
    goto L_00290718;
L_002906f4:;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r4 = _cfg_rd16((r0 + 0x8au));
L_00290718:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00290768; }
    r0 = _cfg_rd8((r5 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r4;
    if (Z) { goto L_0029076c; }
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00290754; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x6u; }
    if (Z) { goto L_002907f0; }
    goto L_002907f4;
L_00290754:;
    r0 = r4;
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002907c0; }
L_00290768:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0029076c:;
    /* nop */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r4;
    if (Z) { goto L_00290798; }
    r0 = __h18_call_0028f5a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002907c8; }
    goto L_002907dc;
L_00290798:;
    /* nop */
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002907f0; }
    r0 = r4;
    r0 = __h18_call_0029909c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x4u; }
    if (!Z) { goto L_002907f4; }
L_002907c0:;
    r4 = 0x3u;
    goto L_002907f4;
L_002907c8:;
    /* nop */
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00290854; }
L_002907dc:;
    /* nop */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0029083c; }
L_002907f0:;
    r4 = 0x0u;
L_002907f4:;
    r1 = 0x0u;
    r0 = 0x34u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (!C) { r0 = (r0) + ((r4 << 5u)); }
    r1 = 0x323232ffu;
    if (!C) { r0 = (r5) + ((r0 << 1u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = (r0) + (0x1u); }
    return __h18_call_0029f10c(r0, r1, r2, r3);
L_0029083c:;
    r0 = r4;
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (!Z) { r4 = 0x2u; }
    goto L_002907f4;
L_00290854:;
    r0 = r4;
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x5u; }
    if (!Z) { goto L_002907c0; }
    goto L_002907f4;
    return r0;
}

// DECOMP_FUNC(0x002cb854, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002cb854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cb854");
extern "C" u32 __h18_lift_002cb854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[960];
    _cfg_zero_sp(sp_buf, 960u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 960));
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
    sp = (sp) - (0x340u);
    r4 = r0;
    r1 = 0x100u;
    r0 = (sp) + (0x228u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r0 = 0x465040u;
    r5 = (sp) + (0x228u);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cb890; }
    r0 = r4;
    r0 = __h18_call_002b0614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cb8a8; }
L_002cb890:;
    r1 = r4;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002cb8b8;
L_002cb8a8:;
    r1 = 0x409740u;
    r2 = r4;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002cb8b8:;
    r9 = 0x0u;
    r0 = 0x420870u;
    _cfg_wr32((sp + 0x214u), r9);
    _cfg_wr32((sp + 0x218u), r9);
    _cfg_wr32((sp + 0x21cu), r9);
    _cfg_wr32((sp + 0x220u), r9);
    _cfg_wr32((sp + 0x224u), r9);
    r2 = _cfg_rd32(r0);
    r1 = (sp) + (0x210u);
    r6 = (sp) + (0x228u);
    _cfg_wr32((sp + 0x210u), r2);
    r2 = _cfg_rd32((r2 - 0x30u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = 0x1u;
    r7 = (sp) + (0x214u);
    _cfg_wr32((r1 + r2), r0);
    r5 = sp;
    r0 = (sp) + (0x330u);
    _cfg_wr32((sp + 0x330u), r9);
    _cfg_wr32((sp + 0x334u), r9);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9427u)(r0, r1, r2, r3);
    r10 = (r8) + (0x104u);
L_002cb910:;
    r2 = (sp) + (0x330u);
    r1 = r10;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9409u)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_002cb950; }
    r2 = r0;
    r3 = (sp) + (0x330u);
    r1 = r6;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c6389u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x2u); }
    if (!Z) { r6 = (r6) + (r4); }
    if (!Z) { goto L_002cb910; }
L_002cb950:;
    _cfg_wr16(r5, r9);
    _cfg_wr32((r7 + 0xcu), r9);
    _cfg_wr32((r7 + 0x10u), r9);
    _cfg_wr32((r7 + 0x4u), r9);
    r1 = sp;
    r0 = r7;
    r2 = r8;
    _cfg_wr32((r7 + 0x8u), r9);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002cb9a0; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_002cb9a0:;
    r0 = (r4) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    if (N == V) { goto L_002cb9e4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cb9d8; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_002cb9d8:;
    sp = (sp) + (0x340u);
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
L_002cb9e4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cba08; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_002cba08:;
    sp = (sp) + (0x340u);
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

// DECOMP_FUNC(0x003c1470, 460)
// Capstone ARM full coverage (115 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003c1470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c1470");
extern "C" u32 __h18_lift_003c1470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[800];
    _cfg_zero_sp(sp_buf, 800u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 800));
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
    sp = (sp) - (0x29cu);
    r6 = r0;
    r5 = r1;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r8 = r0;
    r11 = 0x0u;
    r10 = (sp) + (0x10u);
    if (Z) { goto L_003c1548; }
    r0 = (r8) + ((r5 << 3u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0xfd0u);
    r0 = _cfg_rd32(r0);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003c1540; }
    r1 = (r10) + (0xccu);
    r0 = r8;
    r0 = __h18_call_0023ed24(r0, r1, r2, r3);
L_003c14c4:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((sp + 0x2a4u));
    r2 = r6;
    r1 = (r10) + (0xccu);
    r0 = r8;
    r0 = __h18_call_00256078(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003c1540; }
    r0 = _cfg_rd32((sp + 0x2a4u));
    r8 = (r8) + (0x1c00u);
    r8 = (r8) + (0x298u);
    r1 = _cfg_rd32(r8);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003c1540; }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (Z) { goto L_003c1540; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_003c1540; }
    r1 = _cfg_rd32((r0 + 0x54u));
    r2 = 0x4u;
    r1 = (r1) & ~(0x6u);
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x54u), r1);
    r0 = (r0) + (0x48u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r11);
    }
L_003c1540:;
    sp = (sp) + (0x2acu);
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
L_003c1548:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r0) + (r5);
    r4 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c1590; }
    r0 = _cfg_rd16((r7 + 0xeu));
    r1 = 0x2u;
    _cfg_wr16((r7 + 0x2au), r0);
    r0 = r7;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_003c1590:;
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r2 = r7;
    r1 = (r10) + (0xccu);
    r0 = r8;
    r0 = __h18_call_00337104(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c14c4; }
    r1 = _cfg_rd32((sp + 0x2a4u));
    r2 = 0x0u;
    r0 = r8;
    r0 = __h18_call_00256418(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x6eu));
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x2a8u));
    r1 = _cfg_rd8((r4 + 0xf0u));
    r7 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r2) - (0x1u);
    r0 = (r0) + (r9);
    r0 = (r0) + (0x9000u);
    _cfg_wr8((r0 + 0x108u), r1);
    if (Z || (N != V)) { goto L_003c1610; }
    r7 = 0x0u;
    r2 = 0x10001cfu;
    r3 = r7;
    r1 = r7;
    r0 = r7;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr32((sp + 0x8u), r11);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003c1610:;
    r0 = 0x439ca8u;
    r2 = _cfg_rd8s((r4 + 0xf0u));
    r1 = _cfg_rd16s((r5 + 0x6eu));
    r3 = r7;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ae4f0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c14c4;
    return r0;
}

// DECOMP_FUNC(0x002a6228, 464)
// Capstone ARM full coverage (116 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002a6228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6228");
extern "C" u32 __h18_lift_002a6228(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[544];
    _cfg_zero_sp(sp_buf, 544u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 544));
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
    r5 = r0;
    sp = (sp) - (0x19cu);
    r8 = r2;
    r7 = r3;
    r6 = r1;
    r0 = r1;
    r0 = __h18_call_002a728c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_002a62f4; }
    r1 = 0x80u;
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x98u);
    r2 = r8;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_002a62f4; }
    r9 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r9);
    r1 = r8;
    r0 = r6;
    _cfg_wr32((r5 + 0x8u), r9);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002a62f4; }
    r6 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_0014ec5c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r0) + (0xcu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { goto L_002a6300; }
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
L_002a62cc:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a6324; }
    r1 = (0x2a62e4u) + (0xfcu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002a6330;
L_002a62f4:;
    sp = (sp) + (0x19cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002a6300:;
    r0 = _cfg_rd8s((r1 + 0x1u));
    r0 = (r4) - ((r0 << 5u));
    r0 = _cfg_rd32((r0 + 0x604u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002a62cc;
L_002a6324:;
    r1 = (0x2a632cu) + (0xbcu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
L_002a6330:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x8u), r9); }
    if (Z) { goto L_002a63d4; }
    r1 = (sp) + (0x98u);
    r0 = (sp) + (0x118u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) & ~(0x10000u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_002a63d4; }
    (void)_cfg_sub_f(r7, 0x20000u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x20u); }
    if (Z) { goto L_002a6374; }
    (void)_cfg_sub_f(r7, 0x30000u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x40u); }
    if (!Z) { goto L_002a6378; }
L_002a6374:;
    _cfg_wr32((r4 + 0x10u), r0);
L_002a6378:;
    r1 = (r0) | (0x1u);
    _cfg_logic_f((r1) & (0x10000u), N, Z);
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x1u;
    if (!Z) { r0 = 0x3u; }
    r1 = _cfg_rd8((r1 + 0xdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a63a8; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = (r0) & ~(0x2u); }
    if (Z) { r0 = (r0) | (0x2u); }
L_002a63a8:;
    r2 = 0x151bdcu;
    r6 = (sp) + (0xcu);
    r1 = 0x80u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r4);
    }
    r3 = 0x0u;
    r0 = 0x433130u;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0x118u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00151a9c(r0, r1, r2, r3);
L_002a63d4:;
    sp = (sp) + (0x19cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    if (!V) { r6 = ((lr >> 6u)) - (sp); }
    if (Z) { r0 = (r0) & (r0); }
    if (V) { r7 = _cfg_rd8((r4 - 0x32eu)); r4 = (r4 - 0x32eu); }
    if (Z) { r0 = (r0) & (_cfg_ror32(r8, r0)); }
    return r0;
}

// DECOMP_FUNC(0x00382014, 464)
// Capstone ARM full coverage (116 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00382014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00382014");
extern "C" u32 __h18_lift_00382014(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r5 = 0x5u;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0038204c; case 1u: goto L_00382078; case 2u: goto L_00382124; case 3u: goto L_00382148; case 4u: goto L_00382178; case 5u: goto L_00382198; default: break; } }
L_00382030:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0038204c:;
    r0 = 0xa3u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = (0x38205cu) + (0x158u);
    r0 = r4;
    r0 = __h18_call_002356ec(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00382138;
L_00382078:;
    r0 = _cfg_rd32((r4 + 0x5c4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00382030; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003820b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00382030; }
    _cfg_wr32((r4 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return __h18_call_0029cee4(r0, r1, r2, r3);
L_003820b8:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = _cfg_rd32(r0);
    /* nop/hint */
    r0 = 0x64u;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00382104; }
    r1 = (0x3820e0u) + (0xe4u);
    r0 = r4;
    r0 = __h18_call_002356ec(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r0 = 0xa3u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00382104:;
    /* nop/hint */
    r0 = 0x64u;
    r0 = (0x0u) - (r0);
    r1 = 0x0u;
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00382138;
L_00382124:;
    /* nop/hint */
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00382030; }
L_00382138:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00382148:;
    r0 = 0x0u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00382030; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = (r4 + 0x8u);
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = 0x64u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (0x0u) - (r0);
    return __h18_call_00295ea8(r0, r1, r2, r3);
L_00382178:;
    r0 = 0xa3u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = (0x382188u) + (0x50u);
    r0 = r4;
    r0 = __h18_call_002356ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00382138;
L_00382198:;
    r0 = _cfg_rd32((r4 + 0x5c4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = (r4) + (0x4u); }
    if (Z) { { u32 _b = r4; _cfg_wr32(_b + 0u, r5); _cfg_wr32(_b + 4u, r6); } }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003962b8, 468)
// Capstone ARM full coverage (117 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003962b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003962b8");
extern "C" u32 __h18_lift_003962b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x70u));
    sp = (sp) - (0x10u);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00396328; }
    r0 = 0x447e88u;
    r1 = (r4) + (0x28u);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32(r0);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1cu);
    r1 = 0x43960000u;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00396328; }
    r0 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) & ~(0x4u);
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x70u), r0);
L_00396328:;
    r0 = _cfg_rd32((r4 + 0x70u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0039636c; }
    s[0] = _cfg_rd32((r4 + 0x94u));
    s[2] = 0x42480000u;
    s[1] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x94u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0039636c; }
    _cfg_wr32((r4 + 0x94u), s[1]);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32((r4 + 0x70u), r0);
    r1 = _cfg_rd8((r4 + 0x8u));
    r1 = (r1) & ~(0x4u);
    _cfg_wr8((r4 + 0x8u), r1);
L_0039636c:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396444; }
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_rd32((r4 + 0x90u));
    r2 = sp;
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x94u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[1] = _cfg_rd32((r4 + 0x98u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = (r4) + (0x40u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = (r4) + (0x4cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x70u));
    r1 = 0x0u;
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00396410; }
    r0 = _cfg_rd32((r4 + 0x6cu));
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_00396444; }
    goto L_00396430;
L_00396410:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x6cu));
    if (Z) { goto L_0039644c; }
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_00396444; }
L_00396430:;
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_00396444:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0039644c:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00396444; }
    r2 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d608, 472)
// Capstone ARM full coverage (118 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0014d608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d608");
extern "C" u32 __h18_lift_0014d608(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x7f800000u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[17] = s[0];
    s[16] = s[1];
    r0 = s[17];
    r0 = (r0) & ~(0x80000000u);
    r0 = (r1) - (r0);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014d664; }
    r0 = s[16];
    r0 = (r0) & ~(0x80000000u);
    r0 = (r1) - (r0);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014d664; }
    r0 = s[17];
    r1 = 0xff000000u;
    s[18] = 0x0u;
    (void)_cfg_sub_f(r1, (r0 << 1u), N, Z, C, V);
    if (Z) { goto L_0014d6c8; }
    r0 = s[16];
    r0 = (r0 << 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0014d6c8; }
L_0014d664:;
    r1 = s[16];
    r0 = s[17];
    r0 = __h18_call_0015258c(r0, r1, r2, r3);
    s[0] = r0;
    r0 = s[0];
    r0 = (~((r0 >> 23u)));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (Z) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u); s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u); sp += 24u; }
    if (Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = s[17];
    r1 = (r0) & (0x80000000u);
    r0 = s[0];
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u); s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u); s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u); sp += 24u; }
    if (Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    r0 = s[16];
    r1 = (r0) & ~(0x80000000u);
    r0 = s[0];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = (r0) & (0x80000000u);
    r0 = (r0) | (r1);
    s[1] = r0;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0014d6c8:;
    r0 = 0x1u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a464fu)(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[18]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x00155030, 472)
// Capstone ARM full coverage (118 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00155030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155030");
extern "C" u32 __h18_lift_00155030(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd8((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015518c; }
    r1 = _cfg_rd16((r5 + 0x20u));
    r6 = 0x1u;
    r0 = 0x0u;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd8((r5 + 0x15u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    r1 = _cfg_rd8((r5 + 0x16u));
    if (Z) { goto L_00155104; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015510c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    s[16] = _cfg_rd32((r5 + 0x28u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001550a4; }
L_00155084:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_002bd46c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00155084; }
L_001550a4:;
    r0 = r5;
    r0 = __h18_call_00157460(r0, r1, r2, r3);
    r0 = 0x4ea168u;
    s[16] = _cfg_rd32((r5 + 0x24u));
    r0 = __h18_call_00158db8(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001550ec; }
L_001550cc:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_00147288(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001550cc; }
L_001550ec:;
    r1 = _cfg_rd16((r5 + 0x20u));
    _cfg_wr8((r5 + 0x16u), r6);
    r0 = 0x1u;
    r1 = (r1) & ~(0xdu);
    _cfg_wr16((r5 + 0x20u), r1);
    goto L_0015510c;
L_00155104:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155144; }
L_0015510c:;
    r1 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r2 = _cfg_rd8((r5 + 0x15u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00155144; }
    r0 = _cfg_rd8((r5 + 0x17u));
    r1 = (r1) & ~(0x2u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (!Z) { _cfg_wr8((r5 + 0x18u), r6); }
    if (Z) { _cfg_wr8((r5 + 0x18u), r2); }
    if (!Z) { r0 = 0x3u; }
    if (Z) { r0 = 0x1u; }
    _cfg_wr16((r5 + 0x20u), r1);
L_00155144:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00155194; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001551cc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0015518c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015518c; }
L_0015516c:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x2u; }
    if (!Z) { r0 = __h18_call_0015a3f4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015516c; }
L_0015518c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00155194:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015518c; }
L_001551a4:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_0015a3f4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001551a4; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001551cc:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015518c; }
L_001551dc:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = __h18_call_0015a3f4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001551dc; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024a9f8, 472)
// Capstone ARM full coverage (118 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0024a9f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("script_vm_func_0024a9f8");
extern "C" u32 __h18_lift_0024a9f8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[4] = _cfg_rd32(r3);
    s[5] = _cfg_rd32(r2);
    s[1] = _cfg_rd32((r3 + 0x8u));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[7] = s[4];
    s[3] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[5] = _cfg_rd32(r0);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r12 = _cfg_rd32(sp);
    s[9] = _cfg_rd32(r0);
    s[11] = _cfg_rd32(r2);
    s[10] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[10] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[10]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[6]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[3]) * _cfg_f32(s[5])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[8]) * _cfg_f32(s[7])));
    s[3] = 0x3f800000u;
    s[6] = _cfg_rd32(r3);
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_rd32(r12);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r12 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r3 + 0x8u));
    s[0] = _cfg_rd32((r12 + 0x8u));
    s[5] = _cfg_rd32((r12 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[9] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[10]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[5] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[6]) * _cfg_f32(s[10])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[8]) * _cfg_f32(s[9])));
    s[8] = _cfg_rd32(r12);
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    r0 = _b + 4u;
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[8]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[8] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[10] = s[4];
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[9] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[11]));
    s[11] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[11]));
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[10]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[5]) * _cfg_f32(s[10])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[8]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_vcmp_f(s[7], s[0], N, Z, C, V); }
    if (!Z && (N == V)) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z || (N != V)) { goto L_0024ab90; }
    _cfg_vcmp_f(s[6], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (!Z && (N == V)) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z && (N == V)) { goto L_0024abb8; }
L_0024ab90:;
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_vcmp_f(s[7], s[0], N, Z, C, V); }
    if (!C) { /* vmrs apsr_nzcv, fpscr */ }
    if (C) { goto L_0024abc0; }
    _cfg_vcmp_f(s[6], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (!C) { /* vmrs apsr_nzcv, fpscr */ }
    if (C) { goto L_0024abc0; }
L_0024abb8:;
    r0 = 0x1u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0024abc0:;
    r0 = 0x0u;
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

// DECOMP_FUNC(0x002b85bc, 472)
extern "C" u32 camp_func_002aea28(u32 index);
extern "C" u32 camp_func_002bf030(u8* slot, u32 selector);
extern "C" u32 ui_func_002a8a8c();
extern "C" u32 camp_func_002bdac0(u8* slot, u32 mode, u32 value);
extern "C" u32 camp_func_002aa268(u8* slot, u32 mode, u32 value);

extern "C" u32 ui_func_002b85bc(u32 request) {
    auto* const manager = reinterpret_cast<volatile u8*>(0x0043DA28u);
    auto* const initial_object = reinterpret_cast<volatile u8*>(
        *reinterpret_cast<volatile const u32*>(manager + 4));
    const u32 old_id = initial_object[0x4C9];
    const u32 old_profile_address = camp_func_002aea28(old_id);
    const u32 new_profile_address = camp_func_002aea28(request);
    if (old_profile_address == 0 || new_profile_address == 0) {
        return new_profile_address;
    }

    auto* const old_profile = reinterpret_cast<volatile const u8*>(old_profile_address);
    auto* const new_profile = reinterpret_cast<volatile const u8*>(new_profile_address);
    const bool clear_status = old_profile[0x0C] == 0 && new_profile[0x0C] != 0;
    auto* const object = reinterpret_cast<volatile u8*>(
        *reinterpret_cast<volatile const u32*>(manager + 4));
    for (u32 slot = 0; slot < 6; ++slot) {
        auto* const slot_record = object + 0x34 + slot * 0x8C;
        camp_func_002bf030(const_cast<u8*>(slot_record), 1);

        const u32 status_offset = 0x494 + slot * 4;
        if (clear_status) {
            if (object[status_offset] != 0) {
                object[status_offset] = 0;
                ui_func_002a8a8c();
            }
            continue;
        }
        if (object[status_offset] == 0) continue;
        if (object[status_offset] == 7 || object[status_offset] == 9) {
            ui_func_002a8a8c();
        }
        // The original reloads the byte after the first service call.
        if (object[status_offset] == 8) {
            ui_func_002a8a8c();
            ui_func_002a8a8c();
            ui_func_002a8a8c();
        } else {
            ui_func_002a8a8c();
        }
    }

    if (clear_status) {
        for (u32 slot = 0; slot < 2; ++slot) {
            auto* const slot_record = object + 0x37C + slot * 0x8C;
            if (object[0x4C8] == 1) {
                camp_func_002bdac0(const_cast<u8*>(slot_record), 3, 0);
            } else {
                camp_func_002aa268(const_cast<u8*>(slot_record), 0, 1);
            }
        }
    }

    auto* const cleanup_object = reinterpret_cast<volatile u8*>(
        *reinterpret_cast<volatile const u32*>(manager + 4));
    *reinterpret_cast<volatile u32*>(cleanup_object + 0x0C) = 0;
    *reinterpret_cast<volatile u32*>(cleanup_object + 0x10) = 3;
    return reinterpret_cast<u32>(cleanup_object + 0x0C);
}

// DECOMP_FUNC(0x00302494, 472)
// Capstone ARM full coverage (118 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00302494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00302494");
extern "C" u32 __h18_lift_00302494(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = _cfg_rd8((r0 + 0x10u));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00302584; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[18] = 0x3f000000u;
    s[20] = 0x40000000u;
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r0 = 0x0u;
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
L_003024ec:;
    r1 = 0x4ea81cu;
    s[1] = s[16];
    r0 = (r1) + (0x108u);
    _cfg_wr32((r1 + 0x100u), s[19]);
    _cfg_wr32((r1 + 0x104u), s[17]);
    s[17] = 0x3f800000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r1) + (0x100u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[4] = s[0];
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    _cfg_vcmp_f(s[5], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00302594; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    r0 = (r1) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0030256c; }
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r0, s[3]);
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[4] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x8u), s[4]);
L_0030256c:;
    r2 = _cfg_rd32((r1 + 0x100u));
    r0 = _cfg_rd32((r1 + 0x104u));
    r1 = _cfg_rd32((r1 + 0x108u));
    _cfg_wr32((r4 + 0x4u), r2);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_003025a0;
L_00302584:;
    s[19] = _cfg_rd32((r5 + 0x14u));
    s[17] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_rd32((r5 + 0x1cu));
    goto L_003024ec;
L_00302594:;
    r0 = (r4) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r4 + 0xcu), s[16]);
L_003025a0:;
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x28u));
    s[3] = _cfg_rd32((r5 + 0x24u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = 0x40c90fdbu;
    r6 = 0xaaaaaaabu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    r0 = _cfg_rd32((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003025f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_00302640; }
    goto L_00302618;
L_003025f4:;
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    { u64 _p = (static_cast<u64>(r6) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 2u)) >= 32u ? 0u : ((r1) >> (((r1 >> 2u)) & 31u)));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + ((r1 << 1u));
    _cfg_wr8((r4 + 0x18u), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00302618:;
    r3 = _cfg_rd32((r5 + 0xa0u));
    r1 = 0x49249249u;
    r0 = 0x0u;
    r3 = (r4) - (r3);
    { u64 _p = ((static_cast<u64>(r0) << 32) | static_cast<u64>(r1)) + (static_cast<u64>(r3) * static_cast<u64>(r1)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
    { u64 _p = (static_cast<u64>(r6) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 2u)) >= 32u ? 0u : ((r1) >> (((r1 >> 2u)) & 31u)));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + ((r1 << 1u));
L_00302640:;
    _cfg_wr8((r4 + 0x18u), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x003d6870, 472)
// Capstone ARM full coverage (118 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003d6870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003d6870");
extern "C" u32 __h18_lift_003d6870(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x338u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = 0x0u;
    r12 = 0x44a8u;
    _cfg_wr32((r3 + 0x8u), s[16]);
    _cfg_wr32((r3 + 0x4u), s[16]);
    _cfg_wr32(r3, s[16]);
    r3 = _cfg_rd32((r0 + 0x634u));
    r3 = (r3) & ~(0x800000u);
    _cfg_wr32((r0 + 0x634u), r3);
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x364u);
    _cfg_wr32((r3 + 0x8u), s[16]);
    _cfg_wr32((r3 + 0x4u), s[16]);
    _cfg_wr32(r3, s[16]);
    r12 = _cfg_rd32((r12 + r1));
    _cfg_logic_f((r12) & (0x40000000u), N, Z);
    r12 = (r1) + (0x4000u);
    r12 = (r12) + (0x4a0u);
    if (Z) { goto L_003d68d4; }
    lr = _cfg_rd32(r12);
    _cfg_logic_f((lr) & (0x4000000u), N, Z);
    if (!Z) { goto L_003d69c4; }
L_003d68d4:;
    lr = _cfg_rd32(r12);
    _cfg_logic_f((lr) & (0x4u), N, Z);
    if (!Z) { goto L_003d69c4; }
    r4 = _cfg_rd32((r1 + 0xe4u));
    _cfg_logic_f((r4) & (0x10u), N, Z);
    if (Z) { _cfg_logic_f((lr) & (0x200u), N, Z); }
    if (!Z) { goto L_003d69c4; }
    lr = 0x4342c8u;
    lr = _cfg_rd32(lr);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d690c; }
    lr = _cfg_rd32((lr + 0x634u));
    _cfg_logic_f((lr) & (0x2000000u), N, Z);
    if (!Z) { goto L_003d69c4; }
L_003d690c:;
    r6 = _cfg_rd32((r0 + 0x760u));
    r4 = (r0) + (0x400u);
    lr = 0x493554u;
    _cfg_wr32((r0 + 0x75cu), r6);
    r0 = (r0 + 0x75cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r2);
    if (Z) { goto L_003d69cc; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d69f0; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d6a04; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003d69c4; }
    s[0] = 0x41400000u;
    _cfg_wr32((r4 + 0x338u), s[0]);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    lr = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, lr);
    }
    r0 = _cfg_rd32(r12);
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (!Z) { s[0] = 0x3fc00000u; }
    if (Z) { goto L_003d6964; }
L_003d6960:;
    _cfg_wr32((r4 + 0x364u), s[0]);
L_003d6964:;
    r1 = (r1) + (0x1fc0u);
    r0 = (r2) + ((r2 << 4u));
    r1 = _cfg_rd32(r1);
    r0 = (r0) + ((r2 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_003d69c4; }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_003d69c4; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = (((r0 << 3u)) >= 32u ? 0u : ((r0) << (((r0 << 3u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { _cfg_wr32((r4 + 0x33cu), s[16]); }
    if (Z) { goto L_003d69c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = 0xc0600000u; }
    if (Z) { goto L_003d69c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[0] = 0x40400000u; }
    if (!Z) { goto L_003d69c4; }
L_003d69c0:;
    _cfg_wr32((r4 + 0x33cu), s[0]);
L_003d69c4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d69cc:;
    s[0] = 0xc1400000u;
    _cfg_wr32((r4 + 0x338u), s[0]);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    lr = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, lr);
    }
    r0 = _cfg_rd32(r12);
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (!Z) { s[0] = 0xbfc00000u; }
    if (!Z) { goto L_003d6960; }
    goto L_003d6964;
L_003d69f0:;
    s[0] = 0xc0c00000u;
    _cfg_wr32((r4 + 0x338u), s[0]);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    lr = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    _cfg_wr32(_b + 8u, lr);
    }
    goto L_003d6964;
L_003d6a04:;
    s[0] = 0x40c00000u;
    _cfg_wr32((r4 + 0x338u), s[0]);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    lr = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    _cfg_wr32(_b + 8u, lr);
    }
    goto L_003d6964;
    return r0;
}

// DECOMP_FUNC(0x00117504, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00117504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00117504");
extern "C" u32 __h18_lift_00117504(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x464af0u;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011769c; }
    r5 = 0x4dad80u;
    r4 = 0x0u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00117540; }
    r0 = (r7) + (0x84u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0011769c; }
L_00117540:;
    r9 = 0x464bb4u;
    r11 = (r9) + (0x8u);
    r0 = _cfg_rd32(r9);
    r10 = (r11) - (0x40u);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32(r11);
    r1 = _cfg_rd32(r10);
    r2 = _cfg_rd32((r7 + 0x20u));
    r0 = __h18_call_001324e8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4u));
    r8 = (r11) - (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117600; }
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00117600; }
    r0 = (r11) - (0x30u);
    r6 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r0);
    r3 = sp;
    _cfg_wr32(sp, r0);
    { u32 _a = (r6 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_0011759c:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001175b8; }
    r2 = _cfg_rd32(r0);
    r12 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_0011759c; }
L_001175b8:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001175cc; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_001175cc:;
    r1 = _cfg_rd32((r6 + 0x1cu));
    _cfg_wr32((r6 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001175f4; }
    r0 = _cfg_rd32(sp);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_001175f4:;
    r1 = _cfg_rd32((r8 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = __h18_call_002abdb0(r0, r1, r2, r3);
L_00117600:;
    r0 = _cfg_rd8((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011761c; }
    r2 = _cfg_rd32((r11 + (r4 << 2u)));
    r1 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = __h18_call_00131bbc(r0, r1, r2, r3);
L_0011761c:;
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117650; }
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00117650; }
    r0 = 0x464b8cu;
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r8 + (r4 << 2u)));
    r0 = __h18_call_002c028c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = __h18_call_002abdb0(r0, r1, r2, r3);
L_00117650:;
    /* nop */
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r3 = 0x0u;
    if (Z) { goto L_001176a4; }
    r1 = _cfg_rd32((r7 + 0x20u));
    r2 = 0x1u;
    r0 = __h18_call_00132240(r0, r1, r2, r3);
L_00117674:;
    /* nop */
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3fffu; }
    if (!Z) { r0 = __h18_call_002bf2cc(r0, r1, r2, r3); }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c3c18(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r7 + 0x10u), r0);
L_0011769c:;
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
L_001176a4:;
    r1 = (r7) + (0x24u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_001325d8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    /* nop */
    r0 = __h18_call_002b77b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00117674;
    return r0;
}

// DECOMP_FUNC(0x00226690, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00226690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226690");
extern "C" u32 __h18_lift_00226690(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_002266b8; }
    r2 = 0x200080u;
    r1 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
L_002266b8:;
    r1 = _cfg_rd8((r3 + 0x1cu));
    r2 = _cfg_rd8((r3 + 0x58u));
    r12 = _cfg_rd8((r3 + 0x7cu));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x1u; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = (r1) | ((r2 << 1u));
    r4 = _cfg_rd8((r3 + 0xa0u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r12 = _cfg_rd8((r3 + 0xa1u));
    r1 = (r1) | ((r2 << 2u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r3 = _cfg_rd8((r3 + 0x7du));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r1 = (r1) | ((r12 << 8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = (r1) | ((r2 << 10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r2 = (r1) | ((r2 << 13u));
    r1 = 0xf0080u;
    r2 = (r2) | (0x11000u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00275e58, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e58");
extern "C" u32 __h18_lift_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r1 = 0x43e278u;
    s[0] = 0x3e800000u;
    s[1] = 0x41a00000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r5 = _cfg_rd32(r1);
    if (Z) { goto L_00275ecc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = 0x1u;
    if (Z) { goto L_00275efc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00275ef0; }
    r0 = 0x100025bu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    s[0] = 0x40e00000u;
    _cfg_wr32((r5 + 0x20u), r4);
    _cfg_wr8((r5 + 0x24u), r6);
    _cfg_wr32((r5 + 0x30u), s[0]);
    sp = (sp) + (0x20u);
    r0 = (r5) + (0xc00u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    r0 = (r0) + (0x174u);
    return __h18_call_002af854(r0, r1, r2, r3);
L_00275ecc:;
    _cfg_wr8((r5 + 0x1cu), r4);
    _cfg_wr32((r5 + 0x20u), r4);
    _cfg_wr8((r5 + 0x24u), r4);
    _cfg_wr32((r5 + 0x28u), s[0]);
    r0 = (r5) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r5 + 0xf28u), r4);
    _cfg_wr8((r5 + 0xf2bu), r4);
    _cfg_wr8((r5 + 0xf2cu), r4);
L_00275ef0:;
    sp = (sp) + (0x20u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00275efc:;
    _cfg_wr8((r5 + 0x1cu), r6);
    _cfg_wr32((r5 + 0x20u), r4);
    _cfg_wr8((r5 + 0x24u), r4);
    _cfg_wr32((r5 + 0x28u), s[0]);
    r0 = (r5) + (0x2cu);
    s[16] = 0x3f800000u;
    r7 = 0xbu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[0] = s[16];
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x174u);
    _cfg_wr8((r5 + 0x25u), r6);
    r3 = (r5) + (0x34u);
    r2 = 0x7d0u;
    r1 = 0x1du;
    r4 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = (r5) + (0x34u);
    r2 = 0x7d0u;
    r1 = 0x1du;
    r0 = (r5) + (0xe00u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r5) + (0xe00u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = (0x275f84u) + (0x98u);
    r8 = (sp) + (0x8u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    r4 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((sp + 0x1cu), r4);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r4 = 0x0u;
L_00275f98:;
    s[0] = s[16];
    r1 = ((r4 << 3u)) - (r4);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd8s((r8 + r4));
    r1 = (r1) + ((r1 << 2u));
    r3 = (r5) + (0x34u);
    r6 = (r5) + ((r1 << 2u));
    r2 = (r0) + (0x700u);
    r2 = (r2) + (0xd1u);
    r0 = (r6) + (0x54u);
    r1 = 0x1du;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r6) + (0x54u);
    r1 = r2;
    r0 = __h18_call_002aa268(r0, r1, r2, r3);
    r2 = (r4) + (0x700u);
    r0 = (r6) + (0x54u);
    r2 = (r2) + (0xd5u);
    r1 = 0x1du;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00275f98; }
    sp = (sp) + (0x20u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027f230, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
// DECOMP_FUNC(0x0027f230, 420)
extern "C" u32 __h18_lift_0027f230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f230");
extern "C" u32 __h18_lift_0027f230(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r0 = 0x1u;
    r10 = r1;
    sp = (sp) - (0x28u);
    r8 = (((r10) & 0xFFu) >= 32u ? 0u : ((r0) << ((r10) & 31u)));
    if (!Z) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    r9 = r2;
    if (!Z) { goto L_0027f2b4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_0027f2b4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_0027f2b4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (r8), N, Z);
    if (!Z) { goto L_0027f2b4; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N == V) { goto L_0027f2b4; }
    (void)_cfg_sub_f(r10, 0x5u, N, Z, C, V);
    if (Z) { goto L_0027f310; }
L_0027f2a0:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x72u));
    r1 = (r1) | (r8);
    _cfg_wr16((r0 + 0x72u), r1);
L_0027f2b4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0027f340; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0027f3a0; }
    r5 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
L_0027f2dc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0027f3a0; }
L_0027f2e8:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027f394; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x400u), N, Z); }
    if (!Z) { goto L_0027f394; }
    goto L_0027f360;
L_0027f310:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_00253fa0(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x16u));
    r0 = (r0 >> 10u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0027f2b4; }
    goto L_0027f2a0;
L_0027f340:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0xf0u);
    goto L_0027f2dc;
L_0027f360:;
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (r8), N, Z); }
    if (!Z) { goto L_0027f394; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0027f394; }
    (void)_cfg_sub_f(r10, 0x5u, N, Z, C, V);
    if (Z) { goto L_0027f3a8; }
L_0027f388:;
    r0 = _cfg_rd16((r7 + 0x44u));
    r0 = (r0) | (r8);
    _cfg_wr16((r7 + 0x44u), r0);
L_0027f394:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_0027f2e8; }
L_0027f3a0:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0027f3a8:;
    r1 = r7;
    r2 = 0xbu;
    r0 = sp;
    r0 = __h18_call_0022e4e8(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r0 = (r0 >> 10u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0027f394; }
    goto L_0027f388;
    return r0;
}

// DECOMP_FUNC(0x0028f938, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0028f938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028f938");
extern "C" u32 __h18_lift_0028f938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r7 = r0;
    r4 = r1;
    r6 = r2;
    r0 = 0x43da90u;
    r5 = _cfg_rd32(r0);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x3ecu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x79u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0x6u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x7eu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x429u;
    r3 = r7;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r6 = 0x42au;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    r1 = 0x83u;
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r3 = r7;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r4);
    if (Z) { goto L_0028fae0; }
    r2 = r6;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0028f9e8:;
    r1 = r6;
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r5) + (0x760u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r5) + (0x760u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r8 = r0;
    r0 = 0x3u;
    r10 = 0x0u;
    r1 = _cfg_rd32(r11);
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0028fa54; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r10);
L_0028fa54:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r6 + 0xau));
    r12 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r1 = (r1) + (r4);
    r0 = (r12) + (r7);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r1 = 0x88u;
    r0 = (r4) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (r1) + (0x3a4u);
    r3 = (r7) + (r9);
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0028fad8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0028fad8:;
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
L_0028fae0:;
    r2 = 0x42bu;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028f9e8;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002937c4, 480)
// Capstone ARM full coverage (120 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002937c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002937c4");
extern "C" u32 __h18_lift_002937c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002937f8; }
L_002937e0:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002937e0; }
L_002937f8:;
    r1 = 0x0u;
    r0 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x6b8u), r1);
    r2 = (~(0x0u));
    r1 = 0x3cu;
    r0 = (r0) + (0x27cu);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    r6 = (r4) + (0x400u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = (r6) + (0x2b8u);
    if (Z) { goto L_002938b4; }
L_0029382c:;
    r1 = (r5) + (0x57u);
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x600u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x7cu), r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    if (N != V) { goto L_0029382c; }
    r5 = 0x0u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002938b0; }
L_00293874:;
    r1 = (r5) + (0x5bu);
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x600u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x84u), r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00293874; }
L_002938b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002938b4:;
    r1 = (r5) + (0x2du);
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x600u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x7cu), r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    if (N != V) { goto L_002938b4; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r7 = 0xcu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293974; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    r7 = (r0) - (0xcu);
L_00293904:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00293940; }
L_00293910:;
    r1 = (r5) + (0x31u);
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x600u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x84u), r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    if (!Z && (N == V)) { goto L_00293910; }
L_00293940:;
    r1 = 0x24u;
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = (r4) + (0x600u);
    r1 = 0x25u;
    _cfg_wr16((r5 + 0xb4u), r0);
    r0 = 0x19u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0xb6u), r0);
    r0 = _cfg_rd32((r4 + 0x6b8u));
    r0 = (r0) + (0x2u);
    _cfg_wr32(r6, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00293974:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (C) { r5 = 0x0u; }
    if (C) { goto L_00293910; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r7 = _cfg_rd8((r0 + 0x10bu));
    goto L_00293904;
    return r0;
}

// DECOMP_FUNC(0x003a3cb8, 480)
// Capstone ARM full coverage (120 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003a3cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a3cb8");
extern "C" u32 __h18_lift_003a3cb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3d04; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a3d00; }
    r0 = _cfg_rd32((r5 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a3d00; }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r5 = (r5) + (0x4u);
    r0 = 0x3u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
L_003a3d00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a3d04:;
    r0 = _cfg_rd32((r5 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_0022fd54(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0022fcf8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x860u));
    r1 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r1);
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x888u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a3d58; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
L_003a3d58:;
    r0 = _cfg_rd32((r5 + 0x860u));
    r1 = (r0) + ((r0 << 1u));
    r1 = ((r0 << 5u)) - (r1);
    r0 = (r0) + ((r0 << 11u));
    r1 = (r5) + ((r1 << 2u));
    r2 = (r5) + ((r0 << 1u));
    r4 = (r2) + (0xc00u);
    r0 = (r1) + (0x880u);
    r4 = (r4) + (0x94u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r5 + 0x860u));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a3db8; }
    r0 = r4;
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r2 = _cfg_rd16(r4);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00230db0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a3dd4; }
L_003a3db8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3dd4; }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0xau;
    return __h18_call_0022e7dc(r0, r1, r2, r3);
L_003a3dd4:;
    /* nop */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a3e6c; }
    r0 = 0x15d60u;
    _cfg_wr32((r0 + r5), r7);
    r0 = 0x0u;
    r0 = __h18_call_00230f84(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r5) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x85cu));
    /* nop */
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    r0 = (r5) + (0x800u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_002339ac(r0, r1, r2, r3);
    r6 = (r5) + (0x10000u);
    r6 = (r6) + (0x5d00u);
    r4 = 0x0u;
    r0 = _cfg_rd16s((r6 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a3e64; }
L_003a3e4c:;
    /* nop */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x50u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a3e4c; }
L_003a3e64:;
    _cfg_wr32((r5 + 0x8u), r8);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a3e6c:;
    /* nop */
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a3d00; }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0022fbc0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b6a98, 488)
// Capstone ARM full coverage (122 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98");
extern "C" u32 __h18_lift_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = r1;
    r8 = _cfg_rd32((sp + 0x40u));
    r5 = r2;
    r4 = r3;
    if (N == V) { goto L_002b6ad8; }
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = r1;
    r2 = 0x3e8u;
    r1 = 0x25u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002b6ad0:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002b6ad8:;
    r0 = ((r6) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = ((r6) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002b6b1c; }
    r3 = r9;
    r2 = 0x7d0u;
    r1 = 0x25u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002b6b1c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b6b58; }
    r0 = ((r6) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b6b58; }
    r0 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_002b6b58; }
    r0 = 0x1u;
    r0 = __h18_call_002b0788(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
L_002b6b58:;
    r6 = 0x433158u;
    r1 = _cfg_rd16((r7 + 0x90u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_00140dac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b6b98; }
    _cfg_wr32(sp, r4);
    r1 = _cfg_rd16((r7 + 0x90u));
    r0 = _cfg_rd32(r6);
    r3 = r5;
    r2 = r9;
    r0 = __h18_call_00140d40(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b6c64;
L_002b6b98:;
    r0 = _cfg_rd16((r7 + 0x90u));
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (N == V) { goto L_002b6c10; }
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u)));
    r3 = r9;
    r1 = (r0) + ((r1 >> 28u));
    r1 = (r1) & ~(0xfu);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = (r1) + (0x10u);
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r2 = 0x0u;
    r1 = (r0) + ((r1 >> 28u));
    r1 = (r1) & ~(0xfu);
    r0 = (r0) - (r1);
    _cfg_wr32(sp, r5);
    r0 = (((r0 << 5u)) >= 32u ? 0u : ((r0) << (((r0 << 5u)) & 31u)));
    _cfg_wr32((sp + 0x18u), r0);
    r1 = _cfg_rd32((sp + 0x18u));
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x4u), r4);
    r1 = (r1) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = 0x25u;
    r0 = 0x2u;
    r0 = __h18_call_002b06a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b6c64;
L_002b6c10:;
    r0 = (r0) - (0x200u);
    r3 = (sp) + (0x10u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r1 = (r0) + ((r1 >> 28u));
    r1 = (r1) & ~(0xfu);
    r2 = (r1) + (0x10u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r0) - (r1);
    r1 = (sp) + (0x10u);
    r0 = (((r0 << 5u)) >= 32u ? 0u : ((r0) << (((r0 << 5u)) & 31u)));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (r0) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0xbb8u;
    r3 = r9;
    r1 = 0x25u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002b06a0(r0, r1, r2, r3);
L_002b6c64:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b6ad0; }
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002bef14(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00273bfc, 492)
// Capstone ARM full coverage (123 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00273bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bfc");
extern "C" u32 __h18_lift_00273bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x104u);
    r7 = 0x3u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00273c30; case 1u: goto L_00273ce4; case 2u: goto L_00273d70; case 3u: goto L_00273d90; case 4u: goto L_00273d9c; default: break; } }
    goto L_00273d84;
L_00273c30:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273cdc; }
    r6 = (r0) + (0x100u);
    r5 = _cfg_rd16((r6 + 0x48u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273cdc; }
    r3 = r5;
    r2 = r5;
    r1 = (0x273c70u) + (0x138u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = r5;
    r2 = r3;
    r1 = (0x273c84u) + (0x13cu);
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0x48u));
    r6 = 0x433158u;
    r2 = 0x1u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_00273d68; }
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r2 = (r4) + (0xcu);
    r1 = r5;
    r0 = __h18_call_0038834c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r2 = (r4) + (0x10u);
    r1 = r5;
    r0 = __h18_call_003882d8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(r4, r0);
    goto L_00273d84;
L_00273cdc:;
    _cfg_wr32(r4, r7);
    goto L_00273d84;
L_00273ce4:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00273d84; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r0 = 0x90u;
    if (Z) { _cfg_wr32(r4, r7); }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = (r5) + (0x100u);
    r1 = (0x273d3cu) + (0xa0u);
    r2 = _cfg_rd16((r0 + 0x48u));
    r3 = _cfg_rd16((r0 + 0x4au));
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = sp;
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x2u;
L_00273d68:;
    _cfg_wr32(r4, r0);
    goto L_00273d84;
L_00273d70:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273cdc; }
L_00273d84:;
    sp = (sp) + (0x104u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00273d90:;
    sp = (sp) + (0x104u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00273d9c:;
    sp = (sp) + (0x104u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036e0cc, 492)
// Capstone ARM full coverage (123 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0036e0cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e0cc");
extern "C" u32 __h18_lift_0036e0cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r4 = r1;
    s[1] = 0x3f000000u;
    r6 = r2;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0xcu);
    r1 = (sp) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x1cu));
    r7 = _cfg_rd8((r5 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[17] = _cfg_rd32((r0 + 0xcu));
    s[16] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x4222f983u;
    s[19] = _cfg_rd32((r0 + 0x8u));
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[18] = s[0];
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    { u32 _b = sp;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[16]));
    s[20] = 0x3f800000u;
    s[21] = 0xbf800000u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[16]));
    s[16] = 0x0u;
    if (!Z) { (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V); }
    _cfg_wr32((r4 + 0x4u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x1cu), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x30u), s[16]);
    _cfg_wr32((r4 + 0x34u), s[16]);
    _cfg_wr32((r4 + 0x38u), s[21]);
    s[1] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x3cu), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[17]));
    _cfg_wr32(r4, s[2]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    _cfg_wr32((r4 + 0x28u), s[1]);
    _cfg_wr32((r4 + 0x2cu), s[3]);
    if (Z) { goto L_0036e1d0; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    s[0] = 0x80000000u;
    if (Z) { goto L_0036e24c; }
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (Z) { goto L_0036e27c; }
    s[1] = s[2];
    r0 = _cfg_rd32((r4 + 0x14u));
    s[2] = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r4, s[2]);
    _cfg_wr32((r4 + 0x4u), r0);
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x10u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[0]);
L_0036e1d0:;
    s[19] = _cfg_rd32((r5 + 0xcu));
    r5 = (r5) + (0x10u);
    s[0] = s[18];
    { u32 _b = r5;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    }
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    s[2] = _cfg_rd32((sp + 0x4u));
    s[3] = _cfg_u32((-_cfg_f32(s[24])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    s[2] = _cfg_u32((-_cfg_f32(s[23])));
    s[0] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    _cfg_wr32(r6, s[1]);
    _cfg_wr32((r6 + 0x4u), s[16]);
    _cfg_wr32((r6 + 0x8u), s[2]);
    _cfg_wr32((r6 + 0xcu), s[16]);
    _cfg_wr32((r6 + 0x10u), s[16]);
    _cfg_wr32((r6 + 0x14u), s[0]);
    _cfg_wr32((r6 + 0x18u), s[3]);
    _cfg_wr32((r6 + 0x1cu), s[16]);
    _cfg_wr32((r6 + 0x20u), s[16]);
    _cfg_wr32((r6 + 0x24u), s[16]);
    _cfg_wr32((r6 + 0x28u), s[21]);
    _cfg_wr32((r6 + 0x2cu), s[16]);
    sp = (sp) + (0xcu);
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
    sp += 20u;
    return r0;
L_0036e24c:;
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x10u);
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r4, s[2]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    goto L_0036e1d0;
L_0036e27c:;
    s[1] = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = s[2];
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0036e1d0;
    return r0;
}

// DECOMP_FUNC(0x00100048, 496)
// Capstone THUMB full coverage (246 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00100048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100048");
extern "C" u32 __h18_lift_00100048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    if (N != V) { { u32 _a = (r8 + 0x770u); u32 _wb = (r8 + 0x770u); r4 = _cfg_rd8(_a); r8 = _wb; } }
    return r0;
}

// DECOMP_FUNC(0x001397b0, 496)
// Capstone ARM full coverage (124 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001397b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001397b0");
extern "C" u32 __h18_lift_001397b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00139268(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r4);
    r3 = 0x14u;
    r2 = r7;
    r1 = sp;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r6 = 0x0u;
    if (!N) { goto L_00139824; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00139814; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_00139814:;
    r0 = r5;
    r1 = 0x139820u;
    r2 = (r5 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_00139824:;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x4f00u, N, Z, C, V);
    if (Z) { goto L_00139910; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00139854; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_00139854:;
    r0 = 0x471b5cu;
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002adb14(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002a882c(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00139894; }
    r1 = (r0 << 22u);
    r1 = (r1 >> 22u);
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00139894; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001398a0; }
L_00139894:;
    r1 = 0x13989cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_001398a0:;
    /* nop/hint */
    r0 = __h18_call_00128098(r0, r1, r2, r3);
    r8 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00139268(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x14u;
    r2 = r7;
    r1 = sp;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00139910; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00139900; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_00139900:;
    r0 = r5;
    r1 = 0x13990cu;
    r2 = (r5 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_00139910:;
    r0 = r8;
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

// DECOMP_FUNC(0x0036ce4c, 496)
// Capstone ARM full coverage (124 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0036ce4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ce4c");
extern "C" u32 __h18_lift_0036ce4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32((r0 + 0x1cu));
    s[4] = 0x3f000000u;
    s[8] = 0x40000000u;
    r3 = _cfg_rd8((r0 + 0x8u));
    s[6] = _cfg_rd32((r4 + 0xcu));
    s[5] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[6] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[3] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((r4 + 0x8u));
    r4 = (r1) + (0x34u);
    s[8] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V); }
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[6] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[11] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[6]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[12] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[1] = 0x0u;
    s[2] = 0xbf800000u;
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0xcu), s[1]);
    _cfg_wr32((r1 + 0x10u), s[1]);
    _cfg_wr32((r1 + 0x1cu), s[1]);
    _cfg_wr32((r1 + 0x20u), s[1]);
    _cfg_wr32((r1 + 0x24u), s[1]);
    s[6] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x30u), s[1]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r4 = (r1) + (0x14u);
    _cfg_wr32((r1 + 0x3cu), s[1]);
    s[3] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    _cfg_wr32(r1, s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[5] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[11]));
    s[4] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[7]));
    _cfg_wr32((r1 + 0x8u), s[4]);
    _cfg_wr32((r1 + 0x28u), s[0]);
    _cfg_wr32((r1 + 0x2cu), s[8]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    if (Z) { goto L_0036cf68; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    s[0] = 0x80000000u;
    if (Z) { goto L_0036cfc0; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { goto L_0036cff0; }
    s[10] = _cfg_u32((-_cfg_f32(s[3])));
    s[11] = _cfg_rd32((r1 + 0x10u));
    s[7] = _cfg_u32((-_cfg_f32(s[4])));
    _cfg_wr32(r1, s[11]);
    r3 = (r1) + (0x4u);
    _cfg_wr32((r1 + 0x10u), s[10]);
    _cfg_wr32((r1 + 0x14u), s[0]);
    _cfg_wr32((r1 + 0x18u), s[7]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
L_0036cf68:;
    r1 = (r2) + (0x8u);
    s[8] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[7] = _cfg_rd32((r0 + 0x10u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[8]));
    s[9] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[6]) * _cfg_f32(s[7])));
    _cfg_wr32(r2, s[3]);
    _cfg_wr32((r2 + 0x4u), s[1]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r2) + (0x24u);
    _cfg_wr32((r2 + 0x10u), s[1]);
    _cfg_wr32((r2 + 0x14u), s[5]);
    _cfg_wr32((r2 + 0x18u), s[9]);
    _cfg_wr32((r2 + 0x1cu), s[1]);
    _cfg_wr32((r2 + 0x20u), s[1]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r2 + 0x2cu), s[1]);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0036cfc0:;
    s[10] = _cfg_u32((-_cfg_f32(s[3])));
    s[9] = _cfg_u32((-_cfg_f32(s[4])));
    s[7] = _cfg_u32((-_cfg_f32(s[5])));
    s[8] = _cfg_u32((-_cfg_f32(s[6])));
    r3 = (r1) + (0x14u);
    _cfg_wr32(r1, s[10]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[9]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    _cfg_wr32((r1 + 0x10u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    goto L_0036d01c;
L_0036cff0:;
    s[9] = _cfg_u32((-_cfg_f32(s[5])));
    s[11] = _cfg_u32((-_cfg_f32(s[6])));
    s[8] = _cfg_rd32((r1 + 0x4u));
    s[10] = s[4];
    s[7] = s[3];
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r1 + 0x4u), s[9]);
    _cfg_wr32((r1 + 0x8u), s[11]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    _cfg_wr32((r1 + 0x18u), s[10]);
    r3 = (r1) + (0x10u);
L_0036d01c:;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    goto L_0036cf68;
    return r0;
}

// DECOMP_FUNC(0x003f5f98, 496)
// Capstone ARM full coverage (124 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003f5f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5f98");
extern "C" u32 __h18_lift_003f5f98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r5 = r2;
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    sp = (sp) - (0x38u);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003f6120; }
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_003f5fd0; }
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_003f6120; }
L_003f5fd0:;
    r1 = 0x1u;
    r6 = r0;
    _cfg_wr32((sp + 0x34u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((sp + 0x2cu), r0);
    if (Z) { goto L_003f6104; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f60e4; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { goto L_003f6120; }
    _cfg_wr32((sp + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) + (0x1u);
    r7 = (r0) * (r1);
L_003f6054:;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_003f6094; }
    r8 = 0x44e948u;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r8 + 0x4u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    _cfg_wr32(r6, r7);
    r1 = _cfg_rd32(r8);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x4u), r0);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_003f6120; }
L_003f6094:;
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r0 + (r1 * r2);
    _cfg_wr32((sp + 0x10u), r0);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r1 >> 1u));
L_003f60b4:;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_0032fc54(r0, r1, r2, r3);
    r1 = (r0) + (0x5u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003f611c; case 1u: goto L_003f611c; case 2u: goto L_003f611c; case 3u: goto L_003f6128; case 4u: goto L_003f6128; default: break; } }
    goto L_003f6134;
L_003f60e4:;
    r0 = 0x3u;
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) + ((r0 >> 1u));
    r0 = (r0) + (r1);
    r7 = (r0) * (r2);
    goto L_003f6054;
L_003f6104:;
    r0 = _cfg_rd32(r4);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    goto L_003f60b4;
L_003f611c:;
    r0 = 0x2u;
L_003f6120:;
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6128:;
    sp = (sp) + (0x38u);
    r0 = 0x6u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6134:;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r4 = (r4) + (0x20u);
    r3 = (r5) + (0x20u);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    if (!Z) { r1 = _cfg_rd32((sp + 0xcu)); }
    if (!Z) { _cfg_wr32(r5, r1); }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003f6170; }
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r5 + 0x8u), r0);
L_003f6170:;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x20u), r0);
    _cfg_wr32((r5 + 0x24u), r0);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035efbc, 500)
// Capstone ARM full coverage (125 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0035efbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035efbc");
extern "C" u32 __h18_lift_0035efbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xacu);
    r5 = r2;
    r6 = _cfg_rd32((sp + 0xe0u));
    r2 = _cfg_rd32((sp + 0xb8u));
    r9 = r0;
    r11 = r1;
    r3 = r6;
    r0 = __h18_call_003e1050(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035f0e4; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { goto L_0035f018; }
    r0 = (r11) - (0x4u);
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { _cfg_wr32((r0 + 0x4u), r4); r0 = (r0 + 0x4u); }
    r1 = (((r6 >> 1u)) >= 32u ? 0u : ((r1) >> (((r6 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035f018; }
L_0035f008:;
    _cfg_wr32((r0 + 0x4u), r4);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r4);
    r0 = (r0 + 0x8u);
    if (!Z) { goto L_0035f008; }
L_0035f018:;
    r3 = r5;
    r2 = (sp) + (0x4u);
    r1 = (sp) + (0xa4u);
    r0 = r9;
    r0 = __h18_call_0035f71c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = (sp) + (0x8u); }
    if (!Z && (N == V)) { r7 = (sp) + (0xa4u); }
    if (Z || (N != V)) { goto L_0035f180; }
L_0035f044:;
    r3 = _cfg_rd8((r7 + r5));
    r2 = (0x35f050u) + (0x13cu);
    r1 = 0x40u;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_00100b88(r0, r1, r2, r3);
    r3 = 0x420870u;
    _cfg_wr32((sp + 0xcu), r4);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0x1cu), r4);
    r8 = _cfg_rd32(r3);
    r12 = (sp) + (0x8u);
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x8u), r8);
    r8 = _cfg_rd32((r8 - 0x30u));
    r3 = _cfg_rd32((r3 + 0xcu));
    r2 = 0x1u;
    r0 = (r10) + (0x4u);
    _cfg_wr32((r12 + r8), r3);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0x1cu), r4);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    /* nop */
    if (Z) { goto L_0035f0ec; }
    r5 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0035f0e0; }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0035f134; }
L_0035f0d0:;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r4);
L_0035f0e0:;
    r0 = r5;
L_0035f0e4:;
    sp = (sp) + (0xbcu);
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
L_0035f0ec:;
    r0 = _cfg_rd8((r7 + r5));
    r2 = (sp) + (0x8u);
    r1 = r11;
    _cfg_wr8((r9 + 0x1bu), r0);
    r3 = _cfg_rd32((sp + 0xb8u));
    r0 = r9;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_0035f1b0(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    /* nop */
    if (Z) { goto L_0035f148; }
    r5 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0035f0e0; }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0035f0d0; }
L_0035f134:;
    /* nop */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0035f0d0;
L_0035f148:;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0035f170; }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r4);
L_0035f170:;
    r0 = _cfg_rd32((sp + 0x4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { goto L_0035f044; }
L_0035f180:;
    sp = (sp) + (0xbcu);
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
    if (Z) { r0 = (((C ? 0x80000000u : 0u) | (lr >> 1u))) - (r7); }
    if (Z) { r0 = (_cfg_ror32(r7, r0)) - (0x35f198u); }
    if (Z) { r0 = (_cfg_ror32(r2, r0)) - (r4); }
    if (Z) { r0 = (0x35f1a0u) ^ (((r0 >= 32u) ? 0u : (r10 >> (r0 & 31u)))); }
    if (Z) { r0 = (0u) - (r4); }
    if (Z) { r0 = _cfg_sub_f(0u, r4, N, Z, C, V); }
    if (Z) { r0 = _cfg_sub_f(_cfg_ror32(r8, r0), r4, N, Z, C, V); }
    if (Z) { r0 = (r0) & (r0); }
    return r0;
}

// DECOMP_FUNC(0x003c997c, 500)
// Capstone ARM full coverage (125 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003c997c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c997c");
extern "C" u32 __h18_lift_003c997c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r3;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r4 + 0x120u));
    r6 = (r4) + (0x100u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c99d0; }
    r0 = 0x2c6e7cu;
    r1 = (r4) + (0x100u);
    r3 = 0x2u;
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x100u);
    r2 = _cfg_rd32((r4 + 0x178u));
    r1 = (r1) + (0x46u);
    r0 = (r0) + (0x22u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9b38; }
    goto L_003c9a18;
L_003c99d0:;
    r0 = _cfg_rd8((r6 + 0x43u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003c9a18; }
L_003c99e0:;
    r0 = (r4) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9b34; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd16((r6 + 0x44u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003c9a18; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003c99e0; }
    goto L_003c9b34;
L_003c9a18:;
    r0 = _cfg_rd8((r6 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9b3c; }
    r2 = _cfg_rd16((r6 + 0x34u));
    r0 = (r2) & ~(0xfc00u);
    r0 = (r7) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x6cu));
    _cfg_logic_f((r0) & (0xfc00u), N, Z);
    if (!Z) { r1 = 0x2u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 10u), N, Z, C, V); }
    if (!Z) { goto L_003c9b3c; }
    r0 = (((r2 << 22u)) >= 32u ? 0u : ((r0) << (((r2 << 22u)) & 31u))); _cfg_logic_f(r0, N, Z);
    r0 = 0x0u;
    r1 = r0;
    if (Z) { r0 = 0x191u; }
    if (Z) { r1 = 0x194u; }
    r3 = 0x400000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x195u; }
    if (Z) { r1 = 0x198u; }
    r3 = 0x800000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x199u; }
    if (Z) { r1 = 0x19cu; }
    r3 = 0xc00000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x19du; }
    if (Z) { r1 = 0x1a0u; }
    r3 = 0x1000000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x1a1u; }
    if (Z) { r1 = 0x1a4u; }
    r3 = 0x1400000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x1a5u; }
    if (Z) { r1 = 0x1a8u; }
    r3 = 0x1800000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x1abu; }
    if (Z) { r1 = 0x1acu; }
    r3 = 0x1c00000u;
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (Z) { r0 = 0x1a9u; }
    r3 = 0x2c00000u;
    if (Z) { r1 = (r0) + (0x1u); }
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (!Z) { r3 = 0x3800000u; }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V); }
    if (!Z) { r3 = 0x3c00000u; }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V); }
    if (Z) { r0 = 0x1aeu; }
    r3 = 0x3000000u;
    if (Z) { r1 = r0; }
    (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V);
    if (!Z) { r3 = 0x3400000u; }
    if (!Z) { (void)_cfg_sub_f(r3, (r2 << 22u), N, Z, C, V); }
    if (Z) { r0 = 0x1adu; }
    r2 = 0x0u;
    if (Z) { r1 = r0; }
L_003c9b04:;
    r3 = (r4) + ((r2 << 1u));
    r3 = (r3) + (0x100u);
    r3 = _cfg_rd16((r3 + 0x46u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9b34; }
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (C && !Z) { goto L_003c9b28; }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_003c9b3c; }
L_003c9b28:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003c9b04; }
L_003c9b34:;
    r0 = 0x0u;
L_003c9b38:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003c9b3c:;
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

// DECOMP_FUNC(0x0014b4c8, 504)
// Capstone ARM full coverage (126 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0014b4c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014b4c8");
extern "C" u32 __h18_lift_0014b4c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r1;
    r7 = r0;
    r0 = _cfg_rd32(r1);
    sp = (sp) - (0x14u);
    r2 = 0x4u;
    r1 = 0x80u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r5) & ~(0xffu);
    r5 = _cfg_rd32((r7 + 0x4u));
    r6 = r0; _cfg_logic_f(r6, N, Z);
    r3 = (r2) | (0x1u);
    r2 = 0x0u;
    if (Z) { r6 = 0x0u; }
    if (Z) { goto L_0014b560; }
    r1 = 0x42149cu;
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x10u), r2);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = (r6) + (0x60u);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x1cu), r2);
    r12 = _cfg_rd32((r0 + 0x20u));
    r12 = (r12) & (0xc0000000u);
    r12 = (r12) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x20u), r12);
    _cfg_wr32((r6 + 0x44u), r1);
    _cfg_wr32((r6 + 0x40u), r2);
    _cfg_wr32((r6 + 0x48u), r1);
    r1 = _cfg_rd32((r6 + 0x4cu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (0x8u);
    r1 = (r1) & ~(0xc0000000u);
    r1 = (r1) | (0x80000000u);
    _cfg_wr32((r6 + 0x4cu), r1);
L_0014b560:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014b62c; }
    r0 = _cfg_rd32(r4);
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = r0;
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r0 = (r6) + (0x14u);
    r1 = sp;
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) | (r5);
    r2 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0xcu), r2);
    if (Z) { goto L_0014b5f0; }
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r0 + 0x8u));
    s[3] = r2;
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r0 + 0xcu));
    s[0] = r4;
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r0);
    _cfg_wr32(sp, s[4]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0014b5f0:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014b620; }
L_0014b60c:;
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0014b620:;
    sp = (sp) + (0x14u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0014b62c:;
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r0 = (r6) + (0x14u);
    r1 = sp;
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0xcu), r2);
    if (Z) { goto L_0014b69c; }
    r1 = (sp) + (0x4u);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[3] = r2;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = r4;
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) + (0x4u);
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r0);
    _cfg_wr32(sp, s[4]);
    _cfg_wr32((r0 + 0xcu), s[3]);
    _cfg_wr32(r0, s[2]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_0014b69c:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014b620; }
    goto L_0014b60c;
    return r0;
}

// DECOMP_FUNC(0x00245be8, 508)
// Capstone ARM full coverage (127 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00245be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00245be8");
extern "C" u32 __h18_lift_00245be8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    sp = (sp) - (0x68u);
    r8 = r1;
    r10 = r0;
    r1 = 0x0u;
    r0 = 0x3eu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r9 = 0x0u;
    r1 = r9;
    r0 = 0x3eu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r7 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00245c4c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00245d50; }
    goto L_00245c94;
L_00245c4c:;
    /* nop/hint */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r7 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00245d50; }
L_00245c64:;
    r0 = (r4) + ((r4 << 2u));
    r2 = 0x50u;
    r1 = (r5) + ((r0 << 4u));
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_00245cc4; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00245c64; }
    goto L_00245d50;
L_00245c94:;
    r0 = (r4) + ((r4 << 2u));
    r2 = 0x50u;
    r1 = (r5) + ((r0 << 4u));
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_00245cc4; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00245c94; }
    goto L_00245d50;
L_00245cc4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00245d50; }
    r0 = (r4) + ((r4 << 2u));
    r2 = 0x50u;
    r1 = (r5) + ((r0 << 4u));
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r3 = (r10) + ((r10 << 1u));
    r1 = (~(0x0u));
    r12 = sp;
    _cfg_wr32((sp + 0x50u), r9);
    r2 = r1;
    r0 = 0x0u;
    r5 = (sp) + (0x50u);
    r12 = (r12) + ((r3 << 3u));
    _cfg_wr32((sp + 0x54u), r9);
    _cfg_wr32((sp + 0x58u), r9);
    _cfg_wr32((sp + 0x5cu), r9);
    _cfg_wr32((sp + 0x60u), r9);
    _cfg_wr32((sp + 0x64u), r9);
L_00245d14:;
    r3 = (r12) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245d48; }
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (Z) { r1 = r0; }
    if (Z) { goto L_00245d3c; }
    r2 = (r2) + (0x1u);
    _cfg_wr32((r5 + (r0 << 2u)), r3);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
L_00245d3c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00245d14; }
L_00245d48:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00245d5c; }
L_00245d50:;
    sp = (sp) + (0x68u);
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
L_00245d5c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00245da4; }
    r3 = (0x5u) - (r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00245da0; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r0 = (r5) + ((r1 << 2u));
    if (Z) { goto L_00245d84; }
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
L_00245d84:;
    r1 = _cfg_asr32(r3, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00245da0; }
L_00245d8c:;
    r3 = (r0) + (0x4u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    r0 = _b + 8u;
    }
    if (!Z) { goto L_00245d8c; }
L_00245da0:;
    _cfg_wr32((sp + 0x64u), r9);
L_00245da4:;
    r0 = ((r2) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    /* nop/hint */
    r0 = __h18_call_002bff9c(r0, r1, r2, r3);
    s[0] = 0x3f34fdf4u;
    r2 = r0;
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    s[1] = s[0];
    r3 = 0x4u;
    r0 = 0x0u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    sp = (sp) + (0x68u);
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

// DECOMP_FUNC(0x0036acd8, 508)
// Capstone ARM full coverage (127 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0036acd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036acd8");
extern "C" u32 __h18_lift_0036acd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32((r0 + 0x1cu));
    s[4] = 0x3f000000u;
    r3 = _cfg_rd8((r0 + 0x8u));
    r12 = (r4) + (0xcu);
    r4 = (r4) + (0x4u);
    s[6] = _cfg_rd32(r12);
    s[5] = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    r4 = (r12) + (0x8u);
    if (!Z) { (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V); }
    { u32 _b = r4;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r4 = (r1) + (0x38u);
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[10] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[6] = 0x40000000u;
    s[1] = 0x0u;
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[1]);
    _cfg_wr32((r1 + 0x10u), s[1]);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[2] = 0x3f800000u;
    s[9] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[10]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[10]));
    _cfg_wr32((r1 + 0x18u), s[1]);
    _cfg_wr32((r1 + 0x20u), s[1]);
    _cfg_wr32((r1 + 0x24u), s[1]);
    _cfg_wr32((r1 + 0x30u), s[1]);
    _cfg_wr32((r1 + 0x34u), s[1]);
    s[4] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[3]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[4]));
    s[10] = _cfg_u32(-(_cfg_f32(s[7]) * _cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[9]));
    s[11] = _cfg_u32(-(_cfg_f32(s[8]) * _cfg_f32(s[4])));
    s[9] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[9]));
    _cfg_wr32(r1, s[5]);
    _cfg_wr32((r1 + 0xcu), s[10]);
    _cfg_wr32((r1 + 0x14u), s[6]);
    _cfg_wr32((r1 + 0x1cu), s[11]);
    _cfg_wr32((r1 + 0x28u), s[9]);
    _cfg_wr32((r1 + 0x2cu), s[0]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (Z) { goto L_0036adec; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    s[0] = 0x80000000u;
    if (Z) { goto L_0036ae4c; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { goto L_0036ae88; }
    s[9] = s[10];
    s[13] = _cfg_rd32((r1 + 0x10u));
    s[12] = _cfg_u32((-_cfg_f32(s[5])));
    _cfg_wr32(r1, s[13]);
    _cfg_wr32((r1 + 0x4u), s[6]);
    _cfg_wr32((r1 + 0x14u), s[0]);
    s[9] = _cfg_u32((-_cfg_f32(s[9])));
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[9]);
    r1 = (r1) + (0xcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
L_0036adec:;
    s[7] = _cfg_u32(-(_cfg_f32(s[7]) * _cfg_f32(s[3])));
    s[3] = _cfg_u32(-(_cfg_f32(s[8]) * _cfg_f32(s[4])));
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[9] = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) + (0xcu);
    r1 = (r2) + (0xcu);
    { u32 _b = r0;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[3]) * _cfg_f32(s[11])));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[11]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    _cfg_wr32(r2, s[4]);
    _cfg_wr32((r2 + 0x4u), s[1]);
    _cfg_wr32((r2 + 0x8u), s[1]);
    _cfg_wr32((r2 + 0x14u), s[3]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r2) + (0x28u);
    _cfg_wr32((r2 + 0x18u), s[1]);
    _cfg_wr32((r2 + 0x1cu), s[9]);
    _cfg_wr32((r2 + 0x20u), s[1]);
    _cfg_wr32((r2 + 0x24u), s[1]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0036ae4c:;
    s[11] = s[10];
    s[12] = _cfg_u32((-_cfg_f32(s[5])));
    s[10] = _cfg_rd32((r1 + 0x1cu));
    s[9] = _cfg_u32((-_cfg_f32(s[6])));
    s[10] = _cfg_u32((-_cfg_f32(s[10])));
    s[11] = _cfg_u32((-_cfg_f32(s[11])));
    _cfg_wr32(r1, s[12]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[11]);
    _cfg_wr32((r1 + 0x10u), s[0]);
    _cfg_wr32((r1 + 0x14u), s[9]);
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[10]);
    goto L_0036adec;
L_0036ae88:;
    s[12] = s[11];
    s[13] = _cfg_u32((-_cfg_f32(s[6])));
    s[10] = _cfg_rd32((r1 + 0x4u));
    s[11] = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32(r1, s[0]);
    s[9] = s[5];
    s[12] = _cfg_u32((-_cfg_f32(s[12])));
    _cfg_wr32((r1 + 0x4u), s[13]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    r3 = (r1) + (0x10u);
    _cfg_wr32((r1 + 0xcu), s[12]);
    _cfg_wr32((r1 + 0x1cu), s[11]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[9]);
    _cfg_wr32(_b + 4u, s[10]);
    }
    goto L_0036adec;
    return r0;
}

// DECOMP_FUNC(0x00248c58, 512)
// Capstone ARM full coverage (128 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00248c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248c58");
extern "C" u32 __h18_lift_00248c58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r1 = 0x4729e0u;
    r0 = 0x4729e4u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00248cc4; }
    r12 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r1);
    r3 = 0x1u;
    _cfg_wr32((r2 + (r12 << 2u)), r3);
    r12 = _cfg_rd32(r0);
    r3 = 0xf0111u;
    r12 = (r2) + ((r12 << 2u));
    _cfg_wr32((r12 + 0x4u), r3);
    r3 = _cfg_rd32(r0);
    r12 = 0x1u;
    r3 = (r3) + (0x2u);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r2 + (r3 << 2u)), r12);
    r12 = _cfg_rd32(r0);
    r3 = 0xf0110u;
    r2 = (r2) + ((r12 << 2u));
    _cfg_wr32((r2 + 0x4u), r3);
    r2 = _cfg_rd32(r0);
    r2 = (r2) + (0x2u);
    _cfg_wr32(r0, r2);
L_00248cc4:;
    r3 = 0x44ea00u;
    r12 = 0x11ecu;
    r4 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32(r3);
    r7 = 0x124cu;
    r6 = 0x1u;
    r2 = (r2) + (0xa0u);
    r12 = _cfg_rd32((r12 + r2));
    r2 = (r2) + ((r12 << 2u));
    r2 = (r2) + (0x1000u);
    r12 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x1f4u));
    lr = (r2) & (0xf00u); _cfg_logic_f(lr, N, Z);
    r2 = r12;
    if (!Z) { r12 = 0xfu; }
    _cfg_wr32((r1 + (r4 << 2u)), r12);
    r4 = _cfg_rd32(r0);
    if (!Z) { r2 = r12; }
    r12 = 0xf0112u;
    r4 = (r1) + ((r4 << 2u));
    _cfg_wr32((r4 + 0x4u), r12);
    r12 = _cfg_rd32(r0);
    r4 = 0x0u;
    r12 = (r12) + (0x2u);
    _cfg_wr32(r0, r12);
    _cfg_wr32((r1 + (r12 << 2u)), r2);
    r12 = _cfg_rd32(r0);
    r2 = 0xf0113u;
    r12 = (r1) + ((r12 << 2u));
    _cfg_wr32((r12 + 0x4u), r2);
    r2 = _cfg_rd32(r0);
    r5 = (r2) + (0x2u);
    _cfg_wr32(r0, r5);
    r2 = _cfg_rd32(r3);
    r12 = (r2) + (0x60u);
    r7 = _cfg_rd32((r7 + r2));
    r2 = (r2) + (0x20u);
    r12 = (r12) + ((r7 << 2u));
    r12 = (r12) + (0x1000u);
    r12 = _cfg_rd32((r12 + 0x1f4u));
    r7 = (r12) & (0x1000u);
    lr = (lr) | (r7); _cfg_logic_f(lr, N, Z);
    lr = 0x11ecu;
    if (!Z) { r4 = 0x1u; }
    lr = _cfg_rd32((lr + r2));
    r2 = (r2) + ((lr << 2u));
    r2 = (r2) + (0x1000u);
    r2 = _cfg_rd32((r2 + 0x1f4u));
    lr = (r2) & (0x1u);
    r7 = (0x0u) - (lr);
    lr = (r7) & (r2);
    _cfg_logic_f((lr) & (0x30u), N, Z);
    if (!Z) { _cfg_logic_f((r2) & (0xf0000000u), N, Z); }
    if (Z) { r6 = 0x0u; }
    lr = (r6) | ((r4 << 1u));
    _cfg_wr32((r1 + (r5 << 2u)), lr);
    r4 = _cfg_rd32(r0);
    lr = 0xf0114u;
    r5 = 0x11ecu;
    _cfg_logic_f((r12) & (0x1000u), N, Z);
    r4 = (r1) + ((r4 << 2u));
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x4u), lr);
    lr = _cfg_rd32(r0);
    if (!Z) { r12 = 0x1u; }
    r4 = (lr) + (0x2u);
    _cfg_wr32(r0, r4);
    r3 = _cfg_rd32(r3);
    lr = 0x1u;
    r3 = (r3) + (0x40u);
    r5 = _cfg_rd32((r5 + r3));
    r3 = (r3) + ((r5 << 2u));
    r3 = (r3) + (0x1000u);
    r3 = _cfg_rd32((r3 + 0x1f4u));
    r2 = (r2) & (r7);
    _cfg_logic_f((r2) & (0xff00u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { lr = 0x0u; }
    r2 = (lr) | ((r12 << 1u));
    _cfg_wr32((r1 + (r4 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r3 = 0xf0115u;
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

// DECOMP_FUNC(0x00379828, 512)
// Capstone ARM full coverage (128 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00379828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379828");
extern "C" u32 __h18_lift_00379828(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[0] = _cfg_rd32((r0 + 0xb0u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r1 = _cfg_rd32((r4 + 0xacu));
    r2 = _cfg_rd32((r4 + 0xa8u));
    s[1] = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r4 + 0xa4u));
    if (N == V) { goto L_0037987c; }
    s[3] = r1;
    s[2] = _cfg_rd32((r4 + 0xa0u));
    s[4] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
L_0037987c:;
    r1 = _cfg_rd32((r4 + 0x70u));
    r2 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x68u));
    if (N == V) { goto L_003798b8; }
    s[3] = r1;
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[4] = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
L_003798b8:;
    r1 = (r4) + (0x7cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0x78u));
    if (N == V) { goto L_003798f4; }
    s[2] = r2;
    s[0] = _cfg_rd32((r4 + 0x74u));
    s[3] = r1;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
L_003798f4:;
    s[2] = _cfg_rd32((r4 + 0xb8u));
    s[14] = _cfg_rd32((r4 + 0x30u));
    s[13] = _cfg_rd32((r4 + 0x34u));
    s[4] = _cfg_rd32((r4 + 0xb4u));
    s[12] = _cfg_rd32((r4 + 0x38u));
    s[11] = _cfg_rd32((r4 + 0x44u));
    s[2] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[4]));
    s[3] = _cfg_rd32((r4 + 0xd0u));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r4 + 0xbcu));
    s[8] = _cfg_rd32((r0 + 0x30u));
    s[7] = _cfg_rd32((r4 + 0x58u));
    s[1] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[1]));
    s[10] = _cfg_rd32((r4 + 0x60u));
    s[9] = _cfg_rd32((r4 + 0x3cu));
    s[6] = _cfg_rd32((r4 + 0x5cu));
    s[19] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    s[20] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[5]));
    s[22] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    r6 = _cfg_rd8((r4 + 0x99u));
    s[0] = 0x0u;
    s[23] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[1]));
    s[24] = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[18] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[5]));
    if (!Z) { goto L_00379978; }
    r6 = _cfg_rd32((r0 + 0x34u));
    s[24] = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = _cfg_rd32((r4 + 0x4cu)); }
    if (Z) { s[24] = _cfg_rd32((r4 + 0x48u)); }
L_00379978:;
    s[1] = _cfg_rd32((r4 + 0xc4u));
    s[2] = _cfg_rd32((r0 + 0x3cu));
    r1 = (r4) + (0xc8u);
    r0 = (r0) + (0x40u);
    s[21] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[1] = _cfg_rd32((r4 + 0x40u));
    s[16] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xfu;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x8u;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    _cfg_wr32((r5 + 0x14u), s[18]);
    _cfg_wr32((r5 + 0x18u), s[22]);
    _cfg_wr32((r5 + 0x24u), s[23]);
    r1 = (r5) + (0x1cu);
    r0 = r7;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r1 = r5;
    _cfg_wr32((r5 + 0x28u), r6);
    _cfg_wr32((r5 + 0x2cu), s[24]);
    _cfg_wr32((r5 + 0x30u), s[21]);
    _cfg_wr32((r5 + 0x34u), s[17]);
    _cfg_wr32((r5 + 0x38u), s[16]);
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
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023a8bc, 516)
// Capstone ARM full coverage (129 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0023a8bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a8bc");
extern "C" u32 __h18_lift_0023a8bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x5cu));
    r5 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0023a910; }
    r0 = _cfg_rd8((r4 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023a8f0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023a900; }
    goto L_0023a90c;
L_0023a8f0:;
    r0 = _cfg_rd8((r4 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023aa9c; }
    goto L_0023a90c;
L_0023a900:;
    r0 = _cfg_rd8((r4 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023aa9c; }
L_0023a90c:;
    r0 = 0x1u;
L_0023a910:;
    r2 = 0xf0040u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    r1 = _b + 8u;
    }
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_003dfc58(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023a960; }
    r2 = 0xe40000u;
    r1 = 0x30100u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r3 = (r2) + (0x1d0000u);
    r2 = 0xf0101u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r1 = (r2) ^ (_cfg_asr32(r1, 16u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0x11u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
L_0023a960:;
    r1 = r0;
    r3 = 0x1u;
    r2 = 0x0u;
    r0 = (r4) + (0x18u);
    r0 = __h18_call_003dff3c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x30u));
    r3 = _cfg_rd8((r4 + 0x32u));
    r12 = _cfg_rd8((r4 + 0x31u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r2 = (r2) | ((r3 << 4u));
    r1 = 0x30104u;
    r2 = (r2) | ((r12 << 8u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r6 = (r4) + (0x40u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd8((r4 + 0x38u));
    r2 = _cfg_rd8((r4 + 0x3cu));
    r3 = _cfg_rd8((r4 + 0x39u));
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    r1 = (r1) | ((r2 << 4u));
    r1 = (r1) | ((r3 << 8u));
    r1 = (r1) | ((r6 << 16u));
    r2 = (r1) | ((r12 << 24u));
    r1 = 0xf0105u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0x49u));
    r3 = _cfg_rd8((r4 + 0x4au));
    r1 = _cfg_rd8((r4 + 0x48u));
    r2 = (r2 << 4u);
    r2 = (r2) | ((r3 << 8u));
    r2 = (r2) | (r1);
    r1 = 0xf0106u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd8((r4 + 0x54u));
    r3 = _cfg_rd8((r4 + 0x56u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r4 + 0x58u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r2 = (r2) | ((r3 << 4u));
    r1 = _cfg_rd8((r1 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r3 = 0x100u; }
    if (Z) { r3 = 0x0u; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    r2 = (r2) | (r3);
    if (!Z) { r3 = 0x200u; }
    if (Z) { r3 = 0x0u; }
    _cfg_logic_f((r1) & (0x4u), N, Z);
    r2 = (r2) | (r3);
    if (!Z) { r3 = 0x400u; }
    if (Z) { r3 = 0x0u; }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    r1 = (r2) | (r3);
    r3 = _cfg_rd8((r4 + 0x55u));
    if (!Z) { r2 = 0x800u; }
    if (Z) { r2 = 0x0u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = (r1) | (r2);
    if (!Z) { r2 = 0x1000u; }
    if (Z) { r2 = 0x0u; }
    r2 = (r2) | (r1);
    r1 = 0xf0107u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = r0;
    r0 = (r4) + (0x64u);
    r0 = __h18_call_003dfd1c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r5;
    r0 = (r4) + (0x7cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0022673c(r0, r1, r2, r3);
L_0023aa9c:;
    r0 = 0x2u;
    goto L_0023a910;
    return r0;
}

// DECOMP_FUNC(0x00291ec4, 520)
// Capstone ARM full coverage (130 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00291ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291ec4");
extern "C" u32 __h18_lift_00291ec4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = 0x446fe8u;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    sp = (sp) - (0x10u);
    if (Z) { goto L_002920a4; }
    r4 = _cfg_rd32((r3 + 0x14u));
    r12 = 0x493c5cu;
    r5 = (r4) + (0x1u);
    r6 = ((r4 << 3u)) - (r4);
    _cfg_wr32((r3 + 0x14u), r5);
    r4 = (r6) + ((r6 << 1u));
L_00291ef4:;
    s[17] = s[0];
    r4 = (r12) + ((r4 << 3u));
    r3 = (r4) + (0xcu);
    s[16] = s[1];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    s[12] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    r3 = (r4) + (0x5cu);
    s[18] = s[2];
    s[25] = s[3];
    s[20] = s[10]; s[21] = s[11];
    s[27] = s[4];
    s[26] = s[5];
    s[24] = s[6];
    s[23] = s[7];
    s[22] = s[8];
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[13]) * _cfg_f32(s[1])));
    s[13] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[19] = s[9];
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[14]) * _cfg_f32(s[2])));
    s[14] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0x18u), s[12]);
    s[12] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    _cfg_wr32(_b + 36u, s[9]);
    _cfg_wr32(_b + 40u, s[10]);
    _cfg_wr32(_b + 44u, s[11]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[14]) + _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[7]));
    r3 = (r4) + (0x8cu);
    s[7] = s[23];
    s[6] = s[24];
    s[5] = s[26];
    _cfg_wr16((r4 + 0x6u), r2);
    _cfg_wr8((r4 + 0x9u), r0);
    s[2] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[8]));
    r0 = 0x4u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[10]));
    _cfg_wr16((r4 + 0xau), r1);
    _cfg_wr8((r4 + 0x5u), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    _cfg_wr8((r4 + 0x8u), r0);
    s[10] = s[20];
    s[3] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[11]));
    s[2] = 0x3e800000u;
    s[11] = s[21];
    s[9] = s[19];
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[8] = s[22];
    s[4] = s[27];
    r1 = sp;
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = s[25];
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[2] = s[18];
    s[1] = s[16];
    s[0] = s[17];
    r0 = __h18_call_0026ea7c(r0, r1, r2, r3);
    s[8] = s[26];
    s[7] = s[27];
    s[6] = s[25];
    s[5] = s[18];
    s[4] = s[16];
    s[3] = s[17];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[22];
    s[7] = s[23];
    s[6] = s[24];
    s[5] = s[26];
    s[4] = s[27];
    s[3] = s[25];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x50u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[21];
    s[7] = s[20];
    s[6] = s[19];
    s[5] = s[22];
    s[4] = s[23];
    s[3] = s[24];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x54u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[18];
    s[7] = s[16];
    s[6] = s[17];
    s[5] = s[21];
    s[4] = s[20];
    s[3] = s[19];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x58u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x40u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002920a4:;
    r4 = _cfg_rd32((r3 + 0x8u));
    r12 = _cfg_rd32((r3 + 0x1cu));
    r5 = (r4) + (0x1u);
    r6 = ((r4 << 3u)) - (r4);
    _cfg_wr32((r3 + 0x8u), r5);
    r4 = (r6) + ((r6 << 1u));
    goto L_00291ef4;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00245678, 528)
// Capstone ARM full coverage (132 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00245678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245678");
extern "C" u32 __h18_lift_00245678(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r9 = (r0) + (0x2c00u);
    r9 = (r9) + (0x398u);
    sp = (sp) - (0x104u);
    r0 = _cfg_rd32(r9);
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002456b4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002457a4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0024585c; }
L_002456a8:;
    r0 = 0x1u;
L_002456ac:;
    sp = (sp) + (0x104u);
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
L_002456b4:;
    r0 = 0x435d00u;
    r10 = 0x400850u;
    r5 = 0x0u;
    r11 = (sp) + (0x80u);
    r7 = _cfg_rd32((r0 + 0x18u));
L_002456c8:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r4 = (r4) + (0x2c00u);
    r4 = (r4) + (0xdcu);
    r0 = 0xffu;
    _cfg_wr8(r4, r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245704; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
L_00245704:;
    r1 = 0x80u;
    r0 = sp;
    _cfg_wr8((r4 + 0x88u), r8);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = (r10) + ((r5 << 5u));
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r6 = sp;
    r0 = r6;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00245790; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_00245790:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_002456c8; }
    r0 = 0x1u;
    _cfg_wr32(r9, r0);
L_002457a4:;
    r0 = 0x435d00u;
    r4 = 0x0u;
    r7 = _cfg_rd32((r0 + 0x18u));
L_002457b0:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x8cu;
    r1 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r1 << 2u));
    r1 = (r0) + (0x2c00u);
    r1 = (r1) + (0xdcu);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002457e8; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002456ac; }
L_002457e8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_002457b0; }
    r4 = 0x0u;
L_002457f8:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r6 = (r0) + (0x2c00u);
    r6 = (r6) + (0xdcu);
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r5 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_00245844; }
    r0 = (r6) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r6, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r6, r0);
L_00245844:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_002457f8; }
    r0 = __h18_call_00246908(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32(r9, r0);
L_0024585c:;
    /* nop */
    r0 = __h18_call_00246874(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (!Z) { _cfg_wr32(r9, r0); }
    if (!Z) { goto L_002456a8; }
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x0025863c, 528)
// Capstone ARM full coverage (132 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0025863c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025863c");
extern "C" u32 __h18_lift_0025863c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp = (sp) - (0x8u);
    r10 = 0x0u;
    r0 = 0x43dd90u;
    r8 = r10;
    r4 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x194u), r10);
    _cfg_wr32((r4 + 0x298u), r10);
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x274u; }
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_0025882c; }
L_00258680:;
    r0 = _cfg_rd32((r4 + 0x84u));
    r7 = 0x3u;
    r5 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x164u));
    { u32 _a = (r0 + 0xb8u); u32 _wb = (r0 + 0xb8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r8 << 2u)); u32 _wb = (r0 + (r8 << 2u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r2) + (r0); }
    if (Z) { r9 = r10; }
    r0 = _cfg_rd32((r9 + 0x1cu));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    r6 = _cfg_rd32((r0 + 0x3cu));
L_002586c8:;
    r0 = (r11) + ((r5 << 2u));
    r2 = (r6) + (r0);
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r10; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00258810; }
    { u32 _a = (r2 + 0x8u); u32 _wb = (r2 + 0x8u); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r2 = r10; }
    if (!Z) { r2 = (r2) + (r3); }
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_00258834; }
L_00258704:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00258810; }
    { u32 _a = (r2 + 0xcu); u32 _wb = (r2 + 0xcu); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r3, r2, N, Z, C, V); }
    if (Z) { goto L_00258810; }
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c4du)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00258810; }
    r3 = _cfg_rd32((r4 + 0x298u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { lr = _cfg_rd32((r9 + 0x1cu)); }
    if (Z || (N != V)) { goto L_0025876c; }
L_00258744:;
    r12 = (r4) + ((r2 << 2u));
    r12 = (r12) + (0x100u);
    r0 = _cfg_rd16s((r12 + 0x98u));
    (void)_cfg_sub_f(r0, lr, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16s((r12 + 0x9au)); }
    if (Z) { (void)_cfg_sub_f(r12, r5, N, Z, C, V); }
    if (Z) { goto L_00258798; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00258744; }
L_0025876c:;
    r2 = _cfg_rd32((r9 + 0x1cu));
    r3 = (r4) + ((r3 << 2u));
    r3 = (r3) + (0x100u);
    _cfg_wr16((r3 + 0x98u), r2);
    r0 = _cfg_rd32((r4 + 0x298u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x9au), r5);
    r0 = _cfg_rd32((r4 + 0x298u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x298u), r0);
L_00258798:;
    r1 = (r5) + ((r5 << 1u));
    r1 = (r1) + ((r5 << 3u));
    r0 = 0x16cu;
    r0 = (r0) + ((r1 << 3u));
    r0 = _cfg_add_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00258810; }
    r12 = _cfg_rd32((r4 + 0x194u));
    r3 = _cfg_rd32(r0);
    r2 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r9 + 0x18u)); }
    if (Z || (N != V)) { goto L_002587ec; }
L_002587c8:;
    lr = (r4) + ((r2 << 2u));
    r1 = _cfg_rd16s((lr + 0x94u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { lr = _cfg_rd16s((lr + 0x96u)); }
    if (Z) { (void)_cfg_sub_f(lr, r3, N, Z, C, V); }
    if (Z) { goto L_00258810; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002587c8; }
L_002587ec:;
    r2 = _cfg_rd32((r9 + 0x18u));
    r12 = (r4) + ((r12 << 2u));
    _cfg_wr16((r12 + 0x94u), r2);
    r0 = _cfg_rd32((r4 + 0x194u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr16((r0 + 0x96u), r3);
    r0 = _cfg_rd32((r4 + 0x194u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x194u), r0);
L_00258810:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_002586c8; }
    r0 = _cfg_rd32(sp);
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (N != V) { goto L_00258680; }
L_0025882c:;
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
L_00258834:;
    { u32 _a = (r2 + 0x1cu); u32 _wb = (r2 + 0x1cu); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r10; }
    goto L_00258704;
    return r0;
}

// DECOMP_FUNC(0x00310914, 528)
// Capstone ARM full coverage (132 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00310914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310914");
extern "C" u32 __h18_lift_00310914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x4u);
    r4 = r0;
    r10 = 0x0u;
    r8 = r10;
    _cfg_wr32((r0 + 0x100u), r10);
    _cfg_wr32((r0 + 0x204u), r10);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x274u; }
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_00310b00; }
L_00310954:;
    r0 = _cfg_rd32((sp + 0x8u));
    r7 = 0x3u;
    r5 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x164u));
    { u32 _a = (r0 + 0xb8u); u32 _wb = (r0 + 0xb8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r8 << 2u)); u32 _wb = (r0 + (r8 << 2u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r2) + (r0); }
    if (Z) { r9 = r10; }
    r0 = _cfg_rd32((r9 + 0x1cu));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    r6 = _cfg_rd32((r0 + 0x3cu));
L_0031099c:;
    r0 = (r11) + ((r5 << 2u));
    r0 = (r0) + (r6);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310ae4; }
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_00310b08; }
L_003109d8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310ae4; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    r1 = (0x3109f8u) + (0x124u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c4du)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00310ae4; }
    r2 = _cfg_rd32((r4 + 0x204u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = _cfg_rd32((r9 + 0x1cu)); }
    if (Z || (N != V)) { goto L_00310a40; }
L_00310a18:;
    r1 = (r4) + ((r0 << 2u));
    r3 = (r1) + (0x100u);
    lr = _cfg_rd16s((r3 + 0x4u));
    (void)_cfg_sub_f(lr, r12, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16s((r3 + 0x6u)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (Z) { goto L_00310a6c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00310a18; }
L_00310a40:;
    r0 = _cfg_rd32((r9 + 0x1cu));
    r1 = (r4) + ((r2 << 2u));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x204u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x6u), r5);
    r0 = _cfg_rd32((r4 + 0x204u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x204u), r0);
L_00310a6c:;
    r1 = (r5) + ((r5 << 1u));
    r1 = (r1) + ((r5 << 3u));
    r0 = 0x16cu;
    r0 = (r0) + ((r1 << 3u));
    r0 = _cfg_add_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00310ae4; }
    r3 = _cfg_rd32((r4 + 0x100u));
    r2 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { lr = _cfg_rd32((r9 + 0x18u)); }
    if (Z || (N != V)) { goto L_00310ac0; }
L_00310a9c:;
    r12 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd16s(r12);
    (void)_cfg_sub_f(r1, lr, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16s((r12 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r12, r2, N, Z, C, V); }
    if (Z) { goto L_00310ae4; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00310a9c; }
L_00310ac0:;
    r0 = _cfg_rd32((r9 + 0x18u));
    r1 = (r4) + ((r3 << 2u));
    _cfg_wr16(r1, r0);
    r0 = _cfg_rd32((r4 + 0x100u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr16((r0 + 0x2u), r2);
    r0 = _cfg_rd32((r4 + 0x100u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x100u), r0);
L_00310ae4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0031099c; }
    r0 = _cfg_rd32(sp);
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (N != V) { goto L_00310954; }
L_00310b00:;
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
L_00310b08:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    goto L_003109d8;
    return r0;
}

// DECOMP_FUNC(0x003d1e48, 528)
// Capstone ARM full coverage (132 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003d1e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d1e48");
extern "C" u32 __h18_lift_003d1e48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4342c8u;
    r5 = r1;
    r1 = _cfg_rd32((r1 + 0x8u));
    r6 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003d1e94; case 1u: goto L_003d1ea8; case 2u: goto L_003d1ed0; case 3u: goto L_003d1f04; case 4u: goto L_003d1f40; case 5u: goto L_003d1f68; case 6u: goto L_003d1f9c; case 7u: goto L_003d1fc0; case 8u: goto L_003d1fe8; default: break; } }
    goto L_003d203c;
L_003d1e94:;
    r1 = 0x4004b4u;
    r0 = __h18_call_003d7200(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r5 + 0x8u), r0);
    goto L_003d203c;
L_003d1ea8:;
    /* nop/hint */
    r0 = __h18_call_003d6d74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003dbc68(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    goto L_003d1efc;
L_003d1ed0:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003dcdc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0024689c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_0033a120(r0, r1, r2, r3);
    r0 = 0x3u;
L_003d1efc:;
    _cfg_wr32((r5 + 0x8u), r0);
    goto L_003d203c;
L_003d1f04:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00339a94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x55u));
    r0 = _cfg_rd32(r4);
    r0 = r0;
    r0 = 0x4u;
    /* nop/hint */
    goto L_003d1efc;
L_003d1f40:;
    r0 = _cfg_rd32(r4);
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00339b18(r0, r1, r2, r3);
    r0 = 0x5u;
    /* nop/hint */
    goto L_003d1efc;
L_003d1f68:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033ae8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00339500(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_0033a1dc(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    goto L_003d1efc;
L_003d1f9c:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0023fc34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033a594(r0, r1, r2, r3);
    r0 = 0x7u;
    _cfg_wr32((r5 + 0x8u), r0);
L_003d1fc0:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033a0c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033a16c(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    goto L_003d1efc;
L_003d1fe8:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033858c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_00294174(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d203c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002946b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(r4);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0xdu;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d203c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_003b3250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b3250"); // 0x003b3250
extern "C" u32 __h18_call_003b2404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b2404"); // 0x003b2404
extern "C" u32 __h18_call_003b3380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b3380"); // 0x003b3380
// DECOMP_FUNC(0x003f691c, 528)
extern "C" u32 __h18_lift_003f691c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f691c");
extern "C" u32 __h18_lift_003f691c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x44e990u;
    r6 = r2;
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x12u; }
    if (Z) { goto L_003f6a74; }
    r0 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003f6b00; }
    r1 = _cfg_rd32(r8);
    r0 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f6974; }
    r1 = 0x42056cu;
    _cfg_wr32(r0, r1);
L_003f6974:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_003f6a64; }
    r1 = _cfg_rd32(r8);
    r0 = 0x1498u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f69ac; }
    r1 = _cfg_rd32(r4);
    r2 = 0x0u;
    r0 = __h18_call_003b3250(r0, r1, r2, r3);
    r1 = 0x148cu;
    r2 = 0x420388u;
    _cfg_wr32((r1 + r0), r2);
L_003f69ac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r0);
    if (Z) { goto L_003f6a78; }
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x94u);
    _cfg_wr32(r0, r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x490u);
    _cfg_wr32(r0, r6);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) + (0x1400u);
    r1 = (r1) + (0x8cu);
    r0 = __h18_call_003b2404(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { _cfg_wr32(r7, r4); }
    if (Z) { goto L_003f6a74; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003b3380(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x46u, N, Z, C, V);
    if (Z) { r0 = 0xcu; }
    if (Z) { goto L_003f6a74; }
    if (!Z && (N == V)) { goto L_003f6acc; }
    (void)_cfg_sub_f(r5, 0x41u, N, Z, C, V);
    if (Z) { goto L_003f6af0; }
    if (!Z && (N == V)) { goto L_003f6aa4; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_003f6a74; }
    if (!Z && (N == V)) { goto L_003f6a88; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003f6a74; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_003f6a74; }
    goto L_003f6af0;
L_003f6a64:;
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x9u;
L_003f6a74:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6a78:;
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32(r4);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_003f6a64;
L_003f6a88:;
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x11u; }
    if (Z) { goto L_003f6a74; }
    (void)_cfg_sub_f(r5, 0x40u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003f6a74; }
    goto L_003f6af0;
L_003f6aa4:;
    (void)_cfg_sub_f(r5, 0x42u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_003f6a74; }
    (void)_cfg_sub_f(r5, 0x43u, N, Z, C, V);
    if (Z) { goto L_003f6af8; }
    (void)_cfg_sub_f(r5, 0x44u, N, Z, C, V);
    if (Z) { goto L_003f6b00; }
    (void)_cfg_sub_f(r5, 0x45u, N, Z, C, V);
    if (!Z) { goto L_003f6af0; }
    goto L_003f6af8;
L_003f6acc:;
    (void)_cfg_sub_f(r5, 0x4cu, N, Z, C, V);
    if (N == V) { goto L_003f6af0; }
    r0 = (r5) - (0x47u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003f6b08; case 1u: goto L_003f6b10; case 2u: goto L_003f6af8; default: break; } }
    goto L_003f6af0;
L_003f6af0:;
    r0 = 0x4u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6af8:;
    r0 = 0x6u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6b00:;
    r0 = 0x9u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6b08:;
    r0 = 0xeu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003f6b10:;
    r0 = 0xfu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x003ca6dc, 532)
// Capstone ARM full coverage (133 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003ca6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ca6dc");
extern "C" u32 __h18_lift_003ca6dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r6 = r1;
    _cfg_wr32((r1 + 0x56cu), r7);
    r1 = _cfg_rd32(r0);
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_003ca72c; }
    r0 = _cfg_rd32((r1 + 0xe0u));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_003ca72c; }
    r2 = 0x0u;
    r3 = 0x5u;
    r1 = r6;
    r0 = r2;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
L_003ca728:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003ca72c:;
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x760u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003ca760; }
    r2 = 0x1u;
    r0 = __h18_call_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca760; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00256b04(r0, r1, r2, r3);
L_003ca760:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00256ad8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r6 + 0x24u));
    r2 = 0xfu;
    r1 = r6;
    r0 = 0x0u;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003bf40c(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x63u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { r5 = 0x1u; }
    r1 = (r1) + (0x4400u);
    r1 = (r1) + (0xb6u);
    if (N == V) { r5 = 0x0u; }
    r0 = _cfg_rd8(r1);
    r0 = (r0) + (0x1u);
    r0 = (r0) & (0xffu);
    _cfg_wr8(r1, r0);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C) { r0 = 0xffu; }
    r1 = (r1) + (0x4400u);
    r1 = (r1) + (0xb6u);
    _cfg_wr8(r1, r0);
    r0 = 0x435d18u;
    r1 = 0x3028u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { r0 = __h18_call_00240744(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r1 = 0x225cu;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    r1 = 0x44a0u;
    if (Z) { r5 = 0x1u; }
    r1 = _cfg_rd32((r1 + r0));
    r0 = _cfg_rd32((r0 + 0x88u));
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_003ca830; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ca8a8; }
L_003ca830:;
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r4 = 0x435d48u;
    r0 = 0x4u;
    _cfg_wr32((r1 + 0x88u), r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ca728; }
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x6u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca88c; }
    r0 = _cfg_rd32(r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0027e5fc(r0, r1, r2, r3);
L_003ca88c:;
    r2 = 0x0u;
    r3 = 0x1u;
    r1 = r6;
    r0 = r2;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003ca8a8:;
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x88u), r7);
    r0 = _cfg_rd32(r4);
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x2000u);
    _cfg_wr32(r1, r2);
    goto L_003ca88c;
    return r0;
}

// DECOMP_FUNC(0x003cfb78, 532)
// Capstone ARM full coverage (133 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003cfb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003cfb78");
extern "C" u32 __h18_lift_003cfb78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = _cfg_rd32(r0);
    r1 = 0x225au;
    r1 = _cfg_rd16s((r1 + r0));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003cfbcc; }
    r0 = _cfg_rd32(r4);
    r2 = 0x44a0u;
    r2 = _cfg_rd32((r2 + r0));
    _cfg_logic_f((r2) & (0x200u), N, Z);
    if (!Z) { goto L_003cfbcc; }
    r0 = (r0) + (0x2000u);
    r2 = (r1) + (0x100u);
    r1 = _cfg_rd32((r0 + 0x26cu));
    r2 = _cfg_rd16((r2 + 0xccu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { r1 = r2; }
    _cfg_wr32((r0 + 0x26cu), r1);
L_003cfbcc:;
    r0 = _cfg_rd32(r4);
    r1 = 0x225cu;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cfc08; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_003cfbf4; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003cfc08; }
    goto L_003cfc28;
L_003cfbf4:;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x400000u);
    _cfg_wr32(r0, r2);
L_003cfc08:;
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    r6 = r5;
    r1 = (r0) + (0x2000u);
    r2 = _cfg_rd32((r1 + 0x25cu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cfc3c; }
    goto L_003cfd18;
L_003cfc28:;
    r1 = _cfg_rd32((r7 + 0x28u));
    r0 = 0x4u;
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4cu), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003cfc3c:;
    r1 = _cfg_rd32((r1 + 0x260u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003cfcbc; case 1u: goto L_003cfc6c; case 2u: goto L_003cfc78; case 3u: goto L_003cfc84; case 4u: goto L_003cfc90; case 5u: goto L_003cfcbc; case 6u: goto L_003cfcbc; case 7u: goto L_003cfc9c; default: break; } }
    goto L_003cfcbc;
L_003cfc6c:;
    r5 = 0x1u;
    r6 = 0xcu;
    goto L_003cfcbc;
L_003cfc78:;
    r5 = 0x1u;
    r6 = 0x5u;
    goto L_003cfcbc;
L_003cfc84:;
    r5 = 0x1u;
    r6 = 0x3u;
    goto L_003cfcbc;
L_003cfc90:;
    r5 = 0x1u;
    r6 = 0xeu;
    goto L_003cfcbc;
L_003cfc9c:;
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x80u);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd32(r7);
    r0 = (r0) | (0x4u);
    _cfg_wr32(r7, r0);
L_003cfcbc:;
    r0 = _cfg_rd32(r4);
    r1 = 0x2264u;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003cfcf4; }
    r1 = 0x225au;
    r1 = _cfg_rd16s((r1 + r0));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_003cfcf4; }
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
L_003cfcf4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cfd18; }
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r7 + 0x24u));
    r2 = r6;
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
L_003cfd18:;
    r12 = _cfg_rd32(r4);
    r0 = 0x1fc0u;
    r1 = 0x0u;
    r2 = 0x32u;
    r0 = _cfg_rd32((r0 + r12));
    r0 = (r0) + (0xa20u);
L_003cfd30:;
    r3 = _cfg_rd32(r0);
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { goto L_003cfd44; }
    _cfg_logic_f((r3) & (0x40u), N, Z);
    if (Z) { r1 = (r1) + (0x1u); }
L_003cfd44:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x288u);
    if (!Z) { goto L_003cfd30; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xau; }
    if (Z) { _cfg_wr32((r12 + 0x88u), r0); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x84u));
    r0 = r4;
    r0 = __h18_call_00256bec(r0, r1, r2, r3);
    r1 = r7;
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00227c48(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001f3658, 536)
// Capstone ARM full coverage (134 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001f3658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f3658");
extern "C" u32 __h18_lift_001f3658(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    s[2] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[19] = 0x3f800000u;
    s[0] = _cfg_rd32((r0 + 0xcu));
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    s[16] = _cfg_rd32((r0 + 0x10u));
    r4 = r0;
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = _cfg_rd32((r4 + 0x4u)); }
    if (N == V) { _cfg_vcmp_f(s[3], s[1], N, Z, C, V); }
    if (N == V) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z || (N != V)) { goto L_001f36ac; }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[1]));
L_001f36ac:;
    s[20] = 0x3f000000u;
    s[17] = 0x42c80000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r1 = s[1];
    r0 = s[0];
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[17]));
    s[18] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[20]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r1 = s[1];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3c23d70au;
    r1 = 0x1u;
    r0 = 0x0u;
    s[17] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r6 = (~(0x0u));
    r5 = (r6) + ((r0 << 1u));
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[16] = 0x0u;
    r6 = (r6) + ((r0 << 1u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_rd32((r4 + 0x18u));
    if (!Z && (N == V)) { r7 = 0x1u; }
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    if (Z || (N != V)) { r7 = (~(0x0u)); }
    /* vmrs apsr_nzcv, fpscr */
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x1u; }
    if (Z || (N != V)) { r8 = (~(0x0u)); }
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[1], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_001f3798; }
    s[1] = r6;
    s[0] = r5;
    r0 = (r4) + (0x14u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_001f37e8;
L_001f3798:;
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001f3838; }
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_001f37c8; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f3838; }
L_001f37c8:;
    s[1] = r6;
    s[0] = r7;
    r0 = (r4) + (0x14u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001f37e8:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32(r1, r0);
    s[0] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    _cfg_wr32(r4, s[0]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_001f3830; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32(r0, s[16]);
    r0 = (~(0x0u));
L_001f3830:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
L_001f3838:;
    s[1] = r8;
    s[0] = r5;
    r0 = (r4) + (0x14u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_001f37e8;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00226188, 536)
// Capstone ARM full coverage (134 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00226188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226188");
extern "C" u32 __h18_lift_00226188(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, lr);
    r0 = 0x20u;
    r4 = r1;
    r6 = r3;
    r5 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    s[17] = 0x3f800000u;
    s[3] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_rd32((sp + 0x30u));
    s[2] = _cfg_rd32((sp + 0x34u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    r3 = (sp) + (0x30u);
    s[16] = 0x0u;
    r7 = (sp) + (0x2cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x2cu), s[3]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002262f0; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r2 = _cfg_rd32((r5 + 0x24u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = sp;
    _cfg_wr32((sp + 0xcu), s[17]);
    _cfg_wr32((sp + 0x10u), s[16]);
    r2 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), s[16]);
    r0 = r1;
    r0 = __h18_call_002263d4(r0, r1, r2, r3);
    r2 = r7;
    r1 = sp;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    r3 = r0;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = _cfg_rd32((r5 + 0x28u));
    lr = (sp) + (0xcu);
    r12 = (sp) + (0xcu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = r3;
    r2 = r12;
    r0 = r1;
    r0 = __h18_call_002263d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r2 = sp; }
    if (Z) { r1 = (sp) + (0x18u); }
    if (Z) { r0 = r7; }
    if (!Z) { r2 = (sp) + (0x18u); }
    if (!Z) { r1 = r7; }
    if (!Z) { r0 = sp; }
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r5 + 0x2cu));
    _cfg_wr32((r4 + 0x2cu), r0);
L_002262e0:;
    sp = (sp) + (0x24u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x20u);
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
L_002262f0:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r2 = r7;
    _cfg_wr32((sp + 0x8u), s[16]);
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), s[17]);
    _cfg_wr32((sp + 0x1cu), s[16]);
    r2 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x20u), s[16]);
    r1 = r0;
    r0 = __h18_call_002263d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (sp) + (0xcu); }
    if (!Z) { r1 = r7; }
    if (!Z) { r0 = sp; }
    if (Z) { r2 = sp; }
    if (Z) { r1 = (sp) + (0xcu); }
    if (Z) { r0 = r7; }
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((r4 + 0x1cu), s[16]);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((r4 + 0x2cu), s[16]);
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_002262e0;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003c5160, 536)
// Capstone ARM full coverage (134 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003c5160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c5160");
extern "C" u32 __h18_lift_003c5160(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4398d4u;
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    r2 = _cfg_rd32(r0);
    r5 = (r2) + (0x90u);
    if (!C) { switch (r1) { case 0u: goto L_003c51cc; case 1u: goto L_003c51e0; case 2u: goto L_003c51f4; case 3u: goto L_003c5208; case 4u: goto L_003c5224; case 5u: goto L_003c5240; case 6u: goto L_003c525c; case 7u: goto L_003c5278; case 8u: goto L_003c5294; case 9u: goto L_003c52b0; case 10u: goto L_003c52cc; case 11u: goto L_003c52e8; case 12u: goto L_003c5304; case 13u: goto L_003c5320; case 14u: goto L_003c533c; case 15u: goto L_003c5358; default: break; } }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c51cc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r5, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c51e0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r5 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c51f4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r5 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5208:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x40u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5224:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x44u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5240:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x48u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c525c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x4cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5278:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x50u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5294:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x54u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c52b0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x58u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c52cc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x5cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c52e8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x60u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5304:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x64u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5320:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x68u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c533c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x6cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c5358:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x70u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d9b0c, 536)
// Capstone ARM full coverage (134 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003d9b0c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_003d9b0c");
extern "C" u32 __h18_lift_003d9b0c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = r0;
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    r10 = r2;
    r8 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x8u);
    r0 = (sp) + (0x38u);
    s[16] = s[0]; s[17] = s[1];
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r7 = r3;
    if (Z) { goto L_003d9cf8; }
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    s[0] = 0x0u;
    r6 = 0x0u;
    _cfg_wr32(sp, s[0]);
    if (Z) { goto L_003d9b68; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d9b68; }
    r1 = r3;
    r0 = sp;
    r0 = __h18_call_002249c0(r0, r1, r2, r3);
    r6 = r0;
L_003d9b68:;
    r3 = r7;
    r2 = r10;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003dd8ac(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[17] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    s[18] = s[2];
    r0 = 0x0u;
L_003d9b8c:;
    r1 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r1 + 0xc8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9c28; }
    r1 = _cfg_rd32((r1 + 0xccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9c34; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9b8c; }
    r7 = 0x0u;
L_003d9bb8:;
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r2 = r5;
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_003949e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    s[3] = 0x3f800000u;
    if (!Z) { (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V); }
    if (Z) { goto L_003d9c40; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V); }
    if (Z) { goto L_003d9c40; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V); }
    if (Z) { goto L_003d9c40; }
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    s[19] = 0x40b33333u;
    if (Z) { s[19] = s[3]; }
    if (Z) { goto L_003d9c14; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[19] = _cfg_rd32(sp); }
L_003d9c14:;
    r5 = (r4) + (0x3000u);
    r0 = _cfg_rd32((r5 + 0x28u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { goto L_003d9cb0; }
    goto L_003d9c88;
L_003d9c28:;
    r0 = (r4) + ((r0 << 2u));
    r7 = (r0) + (0xc8u);
    goto L_003d9bb8;
L_003d9c34:;
    r0 = (r4) + ((r0 << 2u));
    r7 = (r0) + (0xccu);
    goto L_003d9bb8;
L_003d9c40:;
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r3 = 0x3u;
    r2 = 0x1u;
    r1 = r7;
    r0 = r8;
    r0 = __h18_call_00244f88(r0, r1, r2, r3);
    r1 = 0x0u;
L_003d9c64:;
    r2 = _cfg_rd32((r4 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_003d9cfc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9d08; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9c64; }
    goto L_003d9cf8;
L_003d9c88:;
    r0 = r8;
    r0 = __h18_call_00221a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d9cb0; }
    r0 = r8;
    r0 = __h18_call_001c2a48(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r5 + 0x28u), r0);
L_003d9cb0:;
    s[3] = s[19];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r3 = 0x0u;
    r2 = r3;
    r1 = r7;
    r0 = r8;
    r0 = __h18_call_00244f88(r0, r1, r2, r3);
    r1 = 0x0u;
L_003d9cd8:;
    r2 = _cfg_rd32((r4 + (r1 << 2u)));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_003d9cfc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9d08; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9cd8; }
L_003d9cf8:;
    r0 = 0x0u;
L_003d9cfc:;
    sp = (sp) + (0x8u);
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
L_003d9d08:;
    _cfg_wr32((r4 + (r1 << 2u)), r0);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0028d27c, 540)
// Capstone ARM full coverage (135 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0028d27c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d27c");
extern "C" u32 __h18_lift_0028d27c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d2a8; }
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0028d2a8; }
    r0 = _cfg_rd8((r4 + 0x6du));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0028d2b0; }
    goto L_0028d2bc;
L_0028d2a8:;
    r0 = 0x1u;
L_0028d2ac:;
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
L_0028d2b0:;
    r0 = _cfg_rd8((r4 + 0x6bu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0028d2c4; }
L_0028d2bc:;
    r0 = 0x2u;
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
L_0028d2c4:;
    r0 = _cfg_rd16((r4 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d2d8; }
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
    return __h18_call_0028d5c4(r0, r1, r2, r3);
L_0028d2d8:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a8u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0028d2ac; }
    r2 = 0x0u;
    r8 = r2;
    r10 = (r0) + (0x1fc0u);
    r11 = (r2) + (0x4u);
L_0028d304:;
    r1 = _cfg_rd32(r10);
    r0 = (r8) + ((r8 << 4u));
    r0 = (r0) + ((r8 << 6u));
    r7 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0028d424; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0028d424; }
    r0 = _cfg_rd16((r4 + 0x64u));
    r9 = 0x0u;
    r5 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x68u));
    if (!Z) { r5 = 0x1u; }
    r6 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r4 + 0x66u));
    if (!Z) { r5 = (r5) | (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x69u));
    if (!Z) { r5 = (r5) | (0x2u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x6au));
    if (!Z) { r5 = (r5) | (0x2u); }
    _cfg_logic_f((r0) & (0x7fu), N, Z);
    if (!Z) { r5 = (r5) | (0x4u); }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0028d398; }
    r1 = (r7) + (0x100u);
    r2 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_0028d398; }
    r2 = _cfg_rd16s((r1 + 0xb4u));
    r1 = _cfg_rd16s((r1 + 0xb6u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
L_0028d398:;
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_0028d3b4; }
    r1 = (r7) + (0x100u);
    r2 = _cfg_rd16s((r1 + 0xb8u));
    r1 = _cfg_rd16s((r1 + 0xbau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r6 = (r6) | (0x2u); }
L_0028d3b4:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x2u), N, Z); }
    if (Z) { goto L_0028d3e4; }
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (Z) { goto L_0028d3dc; }
    _cfg_logic_f((r6) & (0x2u), N, Z);
    if (!Z) { goto L_0028d3e4; }
    r6 = (r6) | (0x2u);
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (!Z) { goto L_0028d3e4; }
L_0028d3dc:;
    _cfg_logic_f((r6) & (0x2u), N, Z);
    if (!Z) { r6 = (r6) | (0x1u); }
L_0028d3e4:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_0028d414; }
    r1 = (r0) & (0x7fu);
    r0 = 0x0u;
    _cfg_wr16(sp, r0);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r1 = 0x1c6u;
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r1 + r7));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r6 = (r6) | (0x4u); }
L_0028d414:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!Z) { goto L_0028d424; }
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
L_0028d424:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028d304; }
    r0 = _cfg_rd8((r4 + 0x6au));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028d488; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r5 = (~(0x0u));
    r0 = _cfg_rd8((r6 + 0x10bu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028d488; }
L_0028d458:;
    r3 = 0x0u;
    r2 = r4;
    r1 = r3;
    r0 = r5;
    r0 = __h18_call_003400a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028d2ac; }
    r0 = _cfg_rd8((r6 + 0x10bu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028d458; }
L_0028d488:;
    r0 = 0x3u;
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

// DECOMP_FUNC(0x002cbb90, 540)
// Capstone ARM full coverage (135 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002cbb90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cbb90");
extern "C" u32 __h18_lift_002cbb90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[408];
    _cfg_zero_sp(sp_buf, 408u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 408));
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
    r4 = r0;
    r6 = r1;
    r5 = r2;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[19] = s[0];
    s[17] = s[1];
    sp = (sp) - (0x118u);
    s[16] = 0x0u;
    s[22] = s[16];
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r8 = r0;
    if (Z) { goto L_002cbd80; }
    r2 = 0x40u;
    r1 = (sp) + (0x30u);
    r0 = r5;
L_002cbbd4:;
    r0 = __h18_call_002b7af0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = r4;
    r2 = r8;
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = (sp) + (0x100u);
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    s[20] = 0x3f20d97cu;
    s[24] = 0x4222f983u;
    s[23] = 0x3f800000u;
    r4 = (sp) + (0x70u);
    r5 = 0x0u;
    r7 = (sp) + (0xc8u);
L_002cbc1c:;
    s[21] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[24]));
    s[0] = s[21];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = s[21];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[7] = _cfg_rd32((sp + 0x64u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[1] = _cfg_rd32((sp + 0x34u));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[17]));
    s[3] = _cfg_rd32((sp + 0x44u));
    s[5] = _cfg_rd32((sp + 0x54u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[15] = _cfg_rd32((sp + 0x68u));
    s[8] = _cfg_rd32((sp + 0x6cu));
    s[21] = _cfg_rd32((sp + 0x60u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[21]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[15]) * _cfg_f32(s[0])));
    s[9] = _cfg_rd32((sp + 0x38u));
    s[2] = _cfg_rd32((sp + 0x3cu));
    s[10] = _cfg_rd32((sp + 0x30u));
    s[11] = _cfg_rd32((sp + 0x48u));
    s[4] = _cfg_rd32((sp + 0x4cu));
    s[12] = _cfg_rd32((sp + 0x40u));
    s[13] = _cfg_rd32((sp + 0x58u));
    s[6] = _cfg_rd32((sp + 0x5cu));
    s[14] = _cfg_rd32((sp + 0x50u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[10]) * _cfg_f32(s[18])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[12]) * _cfg_f32(s[18])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[14]) * _cfg_f32(s[18])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[13]) * _cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[8]));
    r12 = (sp) + (0x10cu);
    r3 = (sp) + (0x10cu);
    r2 = r8;
    r1 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r0 = (sp) + (0xf4u);
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[23]) / _cfg_f32(s[7]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x114u), s[0]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    r0 = (sp) + (0xf4u);
    r2 = (sp) + (0xf4u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[5] = s[23];
    s[4] = s[22];
    r1 = r6;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    r4 = _b + 8u;
    }
    r0 = r1;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x100u);
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00263254(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[20]));
    _cfg_wr32((r7 + (r5 << 2u)), r6);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (!C) { goto L_002cbc1c; }
    { u32 _a = (sp + 0x70u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0xf0u), r6);
    r7 = (sp) + (0x70u);
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r5 = (sp) + (0xc8u);
    r4 = 0x0u;
    r6 = 0xau;
L_002cbd48:;
    r0 = (r7) + ((r4 << 3u));
    r1 = (r5) + ((r4 << 2u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    s[5] = s[23];
    s[4] = s[22];
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = __h18_call_00263254(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_002cbd48; }
    sp = (sp) + (0x118u);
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
    sp += 24u;
    return r0;
L_002cbd80:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00343550(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = (sp) + (0x30u);
    goto L_002cbbd4;
    return r0;
}

// DECOMP_FUNC(0x001e45bc, 544)
// Capstone ARM full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001e45bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e45bc");
extern "C" u32 __h18_lift_001e45bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44e050u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e4604; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e460c; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e460c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e4604; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001e4604:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e460c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d78bc, 544)
// Capstone ARM full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002d78bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d78bc");
extern "C" u32 __h18_lift_002d78bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r7 = r8;
    r11 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x10u);
    s[15] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((r0 + 0x8u));
    s[16] = 0xc47a0000u;
    s[12] = s[15];
    s[14] = s[17];
    s[13] = _cfg_rd32((r0 + 0x4u));
    s[18] = 0x0u;
L_002d78f0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { goto L_002d7908; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d7918; }
    goto L_002d7924;
L_002d7908:;
    r0 = 0x446fe8u;
    r6 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32((r0 + 0x14u));
    goto L_002d7924;
L_002d7918:;
    r0 = 0x446fe8u;
    r6 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r4 = _cfg_rd32((r0 + 0x14u));
L_002d7924:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_002d7a2c; }
L_002d7930:;
    s[6] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[14]));
    s[4] = _cfg_u32(_cfg_f32(s[15]) - _cfg_f32(s[12]));
    s[5] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[13]));
    r2 = (sp) + (0x4u);
    r1 = (r4) + (0x8cu);
    r0 = (r4) + (0xcu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[0] = _cfg_rd32((r4 + 0x8cu));
    s[7] = _cfg_rd32((r4 + 0x94u));
    s[8] = _cfg_rd32((r4 + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[12]) - _cfg_f32(s[0]));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[11] = _cfg_u32(_cfg_f32(s[14]) - _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[13]) - _cfg_f32(s[8]));
    s[7] = _cfg_u32(_cfg_f32(s[15]) - _cfg_f32(s[1]));
    s[8] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[2]));
    s[9] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[3]));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[11]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[2], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { goto L_002d7a1c; }
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[3] = s[12];
    r0 = (sp) + (0x4u);
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r8 = 0x1u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[4] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    s[3] = s[13];
    _cfg_wr32((sp + 0x8u), s[2]);
    _cfg_wr32((sp + 0xcu), s[0]);
    s[5] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[3] = s[14];
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0xcu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    if (Z) { goto L_002d7a48; }
    r0 = (r4) + (0x74u);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x68u);
    r2 = (r4) + (0x5cu);
    r1 = (r4) + (0xcu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0024a9f8(r0, r1, r2, r3);
L_002d7a10:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32((r11 + 0x4u), r0); }
L_002d7a1c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0xa8u);
    if (N != V) { goto L_002d7930; }
L_002d7a2c:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002d78f0; }
    sp = (sp) + (0x10u);
    r0 = r8;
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
    return r0;
L_002d7a48:;
    r10 = (r4) + (0x80u);
    r3 = (r4) + (0x68u);
    r2 = (r4) + (0x5cu);
    r1 = (r4) + (0xcu);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0024a9f8(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r4) + (0x68u);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x80u);
    r2 = (r4) + (0x5cu);
    r1 = (r4) + (0xcu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0024a9f8(r0, r1, r2, r3);
    r9 = (r9) | (r0);
    r3 = (r4) + (0x74u);
    r2 = (r4) + (0x68u);
    r1 = (r4) + (0xcu);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0024a9f8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x74u);
    r9 = (r9) | (r1);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x80u);
    r2 = (r4) + (0x68u);
    r1 = (r4) + (0xcu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0024a9f8(r0, r1, r2, r3);
    r0 = (r0) | (r9);
    /* nop/hint */
    goto L_002d7a10;
    return r0;
}

// DECOMP_FUNC(0x003ab348, 544)
// Capstone ARM full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003ab348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003ab348");
extern "C" u32 __h18_lift_003ab348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x400u);
    r4 = r0;
    r5 = (r5) + (0x1a8u);
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r1 = (r5) + ((r0 << 5u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003ab3a4; case 1u: goto L_003ab3b8; case 2u: goto L_003ab3dc; case 3u: goto L_003ab438; case 4u: goto L_003ab4a4; case 5u: goto L_003ab528; case 6u: goto L_003ab374; case 7u: goto L_003ab374; case 8u: goto L_003ab374; case 9u: goto L_003ab374; case 10u: goto L_003ab554; default: break; } }
L_003ab374:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ab3a4:;
    r0 = 0x0u;
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ab428;
L_003ab3b8:;
    r1 = 0x1u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = ((r5) & 0xFFFFu);
    r1 = 0x1u;
    r0 = __h18_call_00311494(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ab428;
L_003ab3dc:;
    r5 = (r4) + (0x188u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab374; }
L_003ab428:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
L_003ab430:;
    _cfg_wr32((r4 + 0x18u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ab438:;
    /* nop/hint */
    r0 = __h18_call_0028cd78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab374; }
    r0 = __h18_call_0028cd5c(r0, r1, r2, r3);
    r1 = 0xa5b4u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r1 + r4), r0);
    if (Z) { goto L_003ab480; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0028cd04(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    /* nop/hint */
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
L_003ab480:;
    r1 = 0x0u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x3eu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ab428;
L_003ab4a4:;
    r5 = (r4) + (0xfcu);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab374; }
    r0 = __h18_call_00231318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab374; }
    r0 = 0xa5b4u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x18u)); }
    if (Z) { r0 = 0xau; }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    if (Z) { goto L_003ab430; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ab528:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x5b4u));
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    r0 = 0x7u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ab554:;
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dfd1c, 544)
// Capstone ARM full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003dfd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dfd1c");
extern "C" u32 __h18_lift_003dfd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r12 = 0x1u;
    s[0] = _cfg_rd32(r0);
    s[1] = 0x0u;
    r2 = 0xf006du;
    s[2] = 0x43000000u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    r4 = (r2) - (0x20u);
    r3 = (r2) - (0x1fu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003dfe2c; }
    _cfg_wr32(r1, r12);
    r1 = (r1 + 0x4u);
    r5 = (r0) + (0xcu);
    _cfg_wr32(r1, r2);
    r1 = (r1 + 0x4u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r2 = s[0];
    r5 = (r2) & ~(0x80000000u); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003dfd84; }
    r5 = (r2 << 1u);
    r5 = (r5 >> 24u);
    r5 = (r5) - (0x40u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r2 = (r2 >> 31u); }
    if (N != V) { r2 = (r2 << 23u); }
    if (N != V) { goto L_003dfd98; }
L_003dfd84:;
    r6 = (r2 << 9u);
    r2 = (r2 >> 31u);
    r6 = (r6 >> 16u);
    r5 = (r6) | ((r5 << 16u));
    r2 = (r5) | ((r2 << 23u));
L_003dfd98:;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    r1 = _b + 8u;
    }
    r2 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { goto L_003dfde0; }
    s[3] = _cfg_rd32((r0 + 0x10u));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r0 = ((r0) >= 32u ? 0u : ((r12) << ((r0) & 31u)));
    r0 = (r0) - (0x1u);
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
L_003dfde0:;
    r0 = s[0];
    r2 = (r0) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003dfe08; }
    r2 = (r0 << 1u);
    r2 = (r2 >> 24u);
    r2 = (r2) - (0x40u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0 >> 31u); }
    if (N != V) { r0 = (r0 << 23u); }
    if (N != V) { goto L_003dfe1c; }
L_003dfe08:;
    r12 = (r0 << 9u);
    r0 = (r0 >> 31u);
    r12 = (r12 >> 16u);
    r2 = (r12) | ((r2 << 16u));
    r0 = (r2) | ((r0 << 23u));
L_003dfe1c:;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (r1) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003dfe2c:;
    r5 = 0x0u;
    _cfg_wr32(r1, r5);
    r1 = (r1 + 0x4u);
    _cfg_wr32(r1, r2);
    r1 = (r1 + 0x4u);
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r2 = s[0];
    r5 = (r2) & ~(0x80000000u); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003dfe68; }
    r5 = (r2 << 1u);
    r5 = (r5 >> 24u);
    r5 = (r5) - (0x40u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r2 = (r2 >> 31u); }
    if (N != V) { r2 = (r2 << 23u); }
    if (N != V) { goto L_003dfe7c; }
L_003dfe68:;
    r6 = (r2 << 9u);
    r2 = (r2 >> 31u);
    r6 = (r6 >> 16u);
    r5 = (r6) | ((r5 << 16u));
    r2 = (r5) | ((r2 << 23u));
L_003dfe7c:;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    r1 = _b + 8u;
    }
    r2 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dff20; }
    r2 = _cfg_rd8((r0 + 0x14u));
    (void)_cfg_sub_f(r2, 0x18u, N, Z, C, V);
    if (Z) { goto L_003dfee4; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    r0 = ((r2) >= 32u ? 0u : ((r12) << ((r2) & 31u)));
    r0 = (r0) - (0x1u);
    s[0] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    r0 = s[0];
    r2 = (r0) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003dfecc; }
    r2 = (r0 << 1u);
    r2 = (r2 >> 24u);
    r2 = _cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (N) { goto L_003dff10; }
L_003dfecc:;
    r12 = (r0 << 9u);
    r0 = (r0 >> 31u);
    r12 = (r12 >> 16u);
    r2 = (r12) | ((r2 << 16u));
    r0 = (r2) | ((r0 << 23u));
    goto L_003dff18;
L_003dfee4:;
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = 0x4b7fffffu;
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r0 = s[0];
    r2 = (r0) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003dfecc; }
    r2 = (r0 << 1u);
    r2 = (r2 >> 24u);
    r2 = _cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (!N) { goto L_003dfecc; }
L_003dff10:;
    r0 = (r0 >> 31u);
    r0 = (r0 << 23u);
L_003dff18:;
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
L_003dff20:;
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[0];
    goto L_003dfe1c;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003e2270, 544)
// Capstone ARM full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003e2270(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003e2270");
extern "C" u32 __h18_lift_003e2270(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x20u);
    r12 = (sp) + (0x38u);
    r7 = r0;
    r8 = r1;
    r1 = _cfg_rd32((sp + 0x44u));
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    }
    r6 = r3;
    s[0] = 0x0u;
    s[4] = 0x3f800000u;
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003e2350; case 1u: goto L_003e22c0; case 2u: goto L_003e22e8; case 3u: goto L_003e2320; case 4u: goto L_003e2358; case 5u: goto L_003e2428; case 6u: goto L_003e2450; default: break; } }
    goto L_003e2350;
L_003e22c0:;
    s[0] = _cfg_rd32((r6 + 0x8u));
    s[1] = _cfg_rd32((r6 + 0x18u));
    s[2] = _cfg_rd32((r3 + 0x28u));
    sp = (sp) + (0x20u);
    r2 = r4;
    r1 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r3 = 0x1u;
    return __h18_call_00226188(r0, r1, r2, r3);
L_003e22e8:;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r2 = r4;
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[2] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    sp = (sp) + (0x20u);
    r1 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r3 = 0x1u;
    return __h18_call_00226188(r0, r1, r2, r3);
L_003e2320:;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[4]);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[2] = _cfg_rd32((r5 + 0x24u));
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r2 = r4;
    r1 = r8;
    r0 = r7;
    r0 = __h18_call_003e2048(r0, r1, r2, r3);
L_003e2350:;
    sp = (sp) + (0x20u);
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
L_003e2358:;
    r0 = (r2) + (0x4u);
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[2] = _cfg_rd32((r4 + 0x2cu));
    s[5] = _cfg_rd32((r2 + 0xcu));
    s[8] = _cfg_rd32(r2);
    r1 = (sp) + (0x4u);
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[3])));
    r0 = (r2) + (0x14u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32((-_cfg_f32(s[5])));
    _cfg_wr32((sp + 0x4u), s[5]);
    s[5] = _cfg_rd32((r2 + 0x1cu));
    s[8] = _cfg_rd32((r2 + 0x10u));
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[3])));
    r0 = r1;
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32((-_cfg_f32(s[5])));
    _cfg_wr32((sp + 0x8u), s[5]);
    s[6] = _cfg_rd32((r2 + 0x28u));
    s[5] = _cfg_rd32((r2 + 0x2cu));
    r2 = (r2) + (0x20u);
    { u32 _b = r2;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x10u);
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[7]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((sp + 0xcu), s[1]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x18u), s[4]);
    r0 = __h18_call_002263d4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[2] = _cfg_rd32((r5 + 0x24u));
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r3 = r6;
    r2 = r4;
    r1 = r8;
    r0 = r7;
    r0 = __h18_call_003e2048(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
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
L_003e2428:;
    s[0] = _cfg_rd32((r6 + 0x8u));
    s[1] = _cfg_rd32((r6 + 0x18u));
    s[2] = _cfg_rd32((r3 + 0x28u));
    sp = (sp) + (0x20u);
    r2 = r4;
    r1 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r3 = 0x0u;
    return __h18_call_00226188(r0, r1, r2, r3);
L_003e2450:;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r2 = r4;
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[2] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    sp = (sp) + (0x20u);
    r1 = r8;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r3 = 0x0u;
    return __h18_call_00226188(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0025387c, 548)
// Capstone ARM full coverage (137 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0025387c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025387c");
extern "C" u32 __h18_lift_0025387c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r9 = r2;
    r10 = 0x0u;
    s[1] = 0x41700000u;
    r11 = 0x446fe8u;
    r8 = (~(0x0u));
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0x8u);
    r7 = r10;
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[23] = 0x41c80000u;
    s[24] = 0x42700000u;
    s[18] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[22] = 0x0u;
    s[16] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((r0 + 0x8u));
    goto L_00253a14;
L_002538c0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253a14; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_00253a24; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    s[19] = s[24];
    if (Z) { r4 = _cfg_rd32((r11 + 0x20u)); }
    if (Z) { r6 = _cfg_rd32((r11 + 0xcu)); }
    if (!Z) { r4 = _cfg_rd32((r11 + 0x24u)); }
    if (!Z) { r6 = _cfg_rd32((r11 + 0x10u)); }
L_002538e8:;
    r5 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002539e0; }
L_002538f4:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002539d0; }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[20] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[21] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[20])));
    _cfg_vcmp_f(s[19], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002539d0; }
    s[3] = s[19];
    s[2] = s[17];
    s[1] = s[18];
    s[0] = s[16];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[22], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002539d0; }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd8((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[1] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[3]));
    if (Z) { goto L_00253a34; }
    _cfg_vcmp_f(s[20], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_002539d0; }
    _cfg_vcmp_f(s[21], s[0], N, Z, C, V);
    r0 = (r4) + (0xcu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_wr32(sp, s[21]); }
    s[0] = _cfg_rd32(sp);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[16] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[18] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    if (Z) { goto L_00253a84; }
L_002539d0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0xa8u);
    if (N != V) { goto L_002538f4; }
L_002539e0:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002538c0; }
    s[0] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[23]));
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x8u), s[17]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    sp = (sp) + (0x8u);
    r0 = r10;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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
L_00253a14:;
    s[19] = s[23];
    r4 = _cfg_rd32((r11 + 0x18u));
    r6 = _cfg_rd32((r11 + 0x4u));
    goto L_002538e8;
L_00253a24:;
    s[19] = s[23];
    r4 = _cfg_rd32((r11 + 0x1cu));
    r6 = _cfg_rd32((r11 + 0x8u));
    goto L_002538e8;
L_00253a34:;
    (void)_cfg_add_f(r8, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00253a48; }
    _cfg_vcmp_f(s[0], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr32(sp, s[21]); }
L_00253a48:;
    s[0] = _cfg_rd32(sp);
    s[4] = _cfg_rd32((r4 + 0xcu));
    s[7] = _cfg_rd32((r4 + 0x10u));
    s[5] = _cfg_rd32((r4 + 0x14u));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    s[18] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    if (Z) { r8 = r5; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_002539d0; }
L_00253a84:;
    r10 = 0x1u;
    goto L_002539d0;
    return r0;
}

// DECOMP_FUNC(0x002981b8, 548)
// Capstone ARM full coverage (137 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002981b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002981b8");
extern "C" u32 __h18_lift_002981b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x3000u);
    r5 = r0;
    r8 = r1;
    r0 = _cfg_rd8((r6 + 0x83u));
    r4 = r2;
    r7 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (Z) { goto L_0029824c; }
    r0 = r5;
    _cfg_wr32((r6 + 0x5cu), r9);
    r0 = __h18_call_0028ec90(r0, r1, r2, r3);
    r0 = (r5) + (0x3000u);
    r1 = 0x0u;
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = 0x0u;
L_0029820c:;
    r1 = 0x0u;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029820c; }
    r0 = 0x2du;
    _cfg_wr32((r6 + 0x54u), r0);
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
    r2 = 0x1u;
    r1 = 0x10u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_0029824c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00298364; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_00298364; }
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_002982c8; }
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (Z) { goto L_0029837c; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_00298390; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_002983a4; }
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (Z) { goto L_002983b8; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_002983cc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r1 = 0x1u;
    r2 = r1;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002982c8:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { goto L_00298304; }
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_00298304; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_00298350; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00298334; }
    goto L_00298350;
L_00298304:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r6 + 0x5cu));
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
    return __h18_call_00297e30(r0, r1, r2, r3);
L_00298334:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_00298364; }
L_00298350:;
    r2 = r7;
    r1 = r8;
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
    return __h18_call_0028d1d4(r0, r1, r2, r3);
L_00298364:;
    r3 = r7;
    r1 = r8;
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
    r2 = 0x1u;
    return __h18_call_002cfe24(r0, r1, r2, r3);
L_0029837c:;
    r1 = _cfg_rd32((r6 + 0x4cu));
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
    r2 = 0x1u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_00298390:;
    r0 = (r5) + (0x3400u);
    _cfg_wr32((r0 + 0x70u), r9);
    _cfg_wr32((r0 + 0x74u), r9);
    _cfg_wr32((r0 + 0x78u), r9);
    _cfg_wr32((r0 + 0x7cu), r9);
L_002983a4:;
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
    r1 = 0x8u;
    r2 = 0x1u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002983b8:;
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
    r1 = 0xau;
    r2 = 0x1u;
    return __h18_call_002983dc(r0, r1, r2, r3);
L_002983cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r1 = 0xcu;
    r2 = 0x1u;
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x001cfed0, 552)
// Capstone ARM full coverage (138 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001cfed0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001cfed0");
extern "C" u32 __h18_lift_001cfed0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r8 = 0x0u;
    r9 = (~(0x0u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[17] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x3c23d70au; }
    if (!Z && (N == V)) { s[18] = 0x3f800000u; }
    if (Z || (N != V)) { goto L_001d00e0; }
L_001cfefc:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d0084; }
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d0084; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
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
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (Z) { goto L_001cffe4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cffe4; }
L_001cff9c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cffd4; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r1 = r10;
    /* nop/hint */
    r0 = __h18_call_0026a86c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cffd4; }
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    goto L_001cffe4;
L_001cffd4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cff9c; }
L_001cffe4:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d003c; }
L_001cfff4:;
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
    if (!Z && (N == V)) { goto L_001cfff4; }
L_001d003c:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001d0050; }
L_001d0044:;
    s[17] = s[16];
    r9 = r8;
    goto L_001d0084;
L_001d0050:;
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_001d0084; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_001d0044; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) + ((r8 << 1u));
    r2 = (r0) + ((r9 << 1u));
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001d0044; }
L_001d0084:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cfefc; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001d00e0; }
    r1 = (r4) + (0x1cu);
    r2 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r2 = (r2) + ((r9 << 1u));
    r2 = _cfg_rd16(r2);
    r1 = (r1) + ((r3 << 1u));
    _cfg_wr16(r1, r2);
    r1 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + ((r9 << 1u));
    _cfg_wr16(r1, r0);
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
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001d00e0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
}

extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002673e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002673e8"); // 0x002673e8
extern "C" u32 __h18_call_00267370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00267370"); // 0x00267370
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_0032703c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0032703c"); // 0x0032703c
extern "C" u32 __h18_call_002672f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002672f8"); // 0x002672f8
extern "C" u32 __h18_call_002672a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002672a0"); // 0x002672a0
// DECOMP_FUNC(0x00273fa4, 552)
extern "C" u32 __h18_lift_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4");
extern "C" u32 __h18_lift_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r11 = r0;
    r7 = 0x0u;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
    r1 = 0x10u;
    r9 = r0;
L_00273fcc:;
    r3 = (r0) + ((r0 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r2) + ((r3 << 2u));
    r12 = (r3) + (0xf00u);
    _cfg_wr8((r3 + 0xf20u), r9);
    _cfg_wr16((r12 + 0x24u), r9);
    _cfg_wr8((r3 + 0xf23u), r9);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r12 + 0x28u), r9);
    if (!Z) { goto L_00273fcc; }
    r6 = 0x0u;
    r0 = __h18_call_002673e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_00274140; }
L_00274008:;
    r0 = r6;
    r0 = __h18_call_00267370(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r4 + 0x12u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0027412c; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r4 + 0x12u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0027412c; }
    r0 = _cfg_rd16((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00274148; }
    r0 = (r7) + ((r7 << 2u));
    r0 = (r11) + ((r0 << 2u));
    r8 = r0;
    { u32 _a = (r0 + 0xf20u); u32 _wb = (r0 + 0xf20u); r1 = _cfg_rd8(_a); r0 = _wb; }
    r1 = (r1) & ~(0x4u);
    r1 = (r1) | (0x3u);
    _cfg_wr8(r0, r1);
    r5 = _cfg_rd16s((r4 + 0xcu));
    r4 = 0x0u;
    r0 = __h18_call_0032703c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_002740ac; }
L_0027407c:;
    r0 = r4;
    r0 = __h18_call_002672f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00274098; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_002740b0; }
L_00274098:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_0032703c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0027407c; }
L_002740ac:;
    r4 = r10;
L_002740b0:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r4 = (r8) + (0xf00u);
    _cfg_wr16((r4 + 0x24u), r0);
    r0 = __h18_call_002672f8(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0xf23u), r9);
    r1 = 0x708u;
    r2 = _cfg_rd16((r0 + 0xeu));
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r1))));
    _cfg_wr16((r4 + 0x28u), r1);
    r1 = _cfg_rd8s((r0 + 0x4u));
    _cfg_wr8((r8 + 0xf21u), r1);
    r2 = _cfg_rd8s((r0 + 0x5u));
    _cfg_wr8((r8 + 0xf22u), r2);
    r3 = _cfg_rd16s((r0 + 0x6u));
    _cfg_wr16((r4 + 0x2cu), r3);
    r12 = _cfg_rd16s((r0 + 0x8u));
    _cfg_wr16((r4 + 0x2eu), r12);
    r5 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr16((r4 + 0x30u), r5);
    lr = _cfg_rd16((r0 + 0xcu));
    _cfg_wr16((r4 + 0x32u), lr);
    r4 = _cfg_rd8((r0 + 0x10u));
    _cfg_wr8((r8 + 0xf2au), r4);
    r0 = _cfg_rd8((r0 + 0x11u));
    r4 = (sp) + (0x4u);
    _cfg_wr8((r8 + 0xf2bu), r0);
    _cfg_wr32(sp, r12);
    r0 = r7;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
L_00274124:;
    r0 = __h18_call_002672a0(r0, r1, r2, r3);
L_00274128:;
    r7 = (r7) + (0x1u);
L_0027412c:;
    r6 = (r6) + (0x1u);
    r0 = __h18_call_002673e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00274008; }
L_00274140:;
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
L_00274148:;
    r0 = _cfg_rd8s((r4 + 0xfu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00274128; }
    r0 = (r7) + ((r7 << 2u));
    r0 = (r11) + ((r0 << 2u));
    r12 = (r0) + (0xf00u);
    r2 = _cfg_rd8((r0 + 0xf20u));
    r1 = (r2) & ~(0x6u);
    r2 = (r1) | (0x1u);
    _cfg_wr8((r0 + 0xf20u), r2);
    _cfg_wr16((r12 + 0x24u), r9);
    _cfg_wr8((r0 + 0xf23u), r9);
    _cfg_wr16((r12 + 0x28u), r9);
    r1 = _cfg_rd8s(r4);
    _cfg_wr8((r0 + 0xf21u), r1);
    r2 = _cfg_rd8s((r4 + 0x1u));
    _cfg_wr8((r0 + 0xf22u), r2);
    r3 = _cfg_rd16s((r4 + 0x2u));
    _cfg_wr16((r12 + 0x2cu), r3);
    lr = _cfg_rd16s((r4 + 0x4u));
    _cfg_wr16((r12 + 0x2eu), lr);
    r8 = _cfg_rd16s((r4 + 0x6u));
    _cfg_wr16((r12 + 0x30u), r8);
    r4 = _cfg_rd16((r4 + 0x8u));
    _cfg_wr16((r12 + 0x32u), r4);
    _cfg_wr8((r0 + 0xf2au), r9);
    _cfg_wr8((r0 + 0xf2bu), r9);
    _cfg_wr32(sp, lr);
    r0 = r7;
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    goto L_00274124;
    return r0;
}


// DECOMP_FUNC(0x00340a08, 552)
// Capstone ARM full coverage (138 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00340a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00340a08");
extern "C" u32 __h18_lift_00340a08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x0u;
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32((r5 + 0x10u), s[0]);
    _cfg_wr32((r5 + 0x14u), s[0]);
    s[16] = 0x3f000000u;
    _cfg_wr16((r5 + 0x18u), r0);
    _cfg_wr16((r5 + 0x1au), r0);
    if (Z) { goto L_00340af8; }
    r0 = _cfg_rd16s((r1 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340a94; }
    _cfg_wr16((r5 + 0x18u), r0);
    { u32 _a = (r5 + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r3 = _cfg_rd32((r3 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x10u));
    s[0] = _cfg_rd32((r3 + 0x14u));
    r3 = _cfg_rd16((r2 + 0x24u));
    r2 = _cfg_rd16s((r2 + 0x20u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = r3;
    r2 = (r0) - (r2);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[1];
    r0 = (r0) + (r2);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    _cfg_wr32((r5 + 0x10u), s[1]);
L_00340a94:;
    r0 = _cfg_rd16s((r1 + 0x96u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340c08; }
    r1 = (r5) + (0x4u);
    _cfg_wr16((r5 + 0x1au), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r1 + 0x10u));
    r2 = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r2 + 0x18u));
    r2 = _cfg_rd16((r1 + 0x26u));
    r1 = _cfg_rd16s((r1 + 0x22u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = r2;
    r1 = (r0) - (r1);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[1];
    r0 = (r0) + (r1);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32((-_cfg_f32(s[1])));
    goto L_00340c04;
L_00340af8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = ((r0) & 0xFFFFu);
    r0 = 0x3bu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00340c08; }
L_00340b34:;
    r1 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_00340c10; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340c08; }
    r0 = _cfg_rd16s((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340ba8; }
    r1 = (r5) + (0x4u);
    _cfg_wr16((r5 + 0x18u), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r1 + 0x10u));
    r2 = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r2 + 0x14u));
    r2 = _cfg_rd16((r1 + 0x24u));
    r1 = _cfg_rd16s((r1 + 0x20u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = r2;
    r1 = (r0) - (r1);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[1];
    r0 = (r0) + (r1);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    _cfg_wr32((r5 + 0x10u), s[1]);
L_00340ba8:;
    r0 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340c08; }
    r1 = (r5) + (0x4u);
    _cfg_wr16((r5 + 0x1au), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r1 + 0x10u));
    r2 = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r2 + 0x18u));
    r2 = _cfg_rd16((r1 + 0x26u));
    r1 = _cfg_rd16s((r1 + 0x22u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = r2;
    r1 = (r0) - (r1);
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) + (r1);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
L_00340c04:;
    _cfg_wr32((r5 + 0x14u), s[0]);
L_00340c08:;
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
L_00340c10:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    r4 = (r4) + (0x8u);
    if (!Z && (N == V)) { goto L_00340b34; }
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

// DECOMP_FUNC(0x0037f544, 552)
// Capstone ARM full coverage (138 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0037f544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f544");
extern "C" u32 __h18_lift_0037f544(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x4u);
    r0 = _cfg_rd8((r0 + 0x76u));
    r1 = _cfg_rd16((r5 + 0x78u));
    s[1] = _cfg_rd32((r5 + 0x64u));
    s[16] = 0x378bcf65u;
    s[17] = 0x0u;
    r0 = (r0) * (r1);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_vcmp_f(s[19], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0037f6c8; }
    s[0] = _cfg_rd32((r5 + 0x68u));
    s[18] = 0x4d7fb0ffu;
    r9 = 0x4e200000u;
    r10 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[19]));
    r0 = s[0];
    r0 = __h18_call_0023599c(r0, r1, r2, r3);
    r2 = r9;
    r2 = _cfg_sub_f(r0, r2, N, Z, C, V);
    { u32 _sa = (r1), _sb = (0x0u), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (C) { goto L_0037f6a8; }
L_0037f5b8:;
    r9 = _cfg_sub_f(r9, r0, N, Z, C, V);
    r0 = 0x1u;
    r8 = 0x0u;
    r10 = (r10) - (r1) - (C ? 0u : 1u);
    r4 = r8;
    _cfg_wr32(sp, r0);
L_0037f5d0:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037f644; }
    r7 = (r5) + ((r4 << 2u));
    r6 = _cfg_rd32((r7 + 0x8cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f644; }
    r0 = r6;
    r0 = __h18_call_0037dba8(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = r6;
    r0 = __h18_call_0037d91c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0037f638; }
    r0 = _cfg_rd32((r7 + 0x8cu));
    r11 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f638; }
    r0 = __h18_call_00235938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x80u));
    r1 = _cfg_rd32((r7 + 0x8cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r7 + 0x8cu), r0);
L_0037f638:;
    r0 = _cfg_rd8((r6 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
L_0037f644:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037f5d0; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f6d4; }
    r0 = _cfg_rd32((r5 + 0xecu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0xecu), r0);
    r0 = _cfg_rd8((r5 + 0x76u));
    r1 = _cfg_rd16((r5 + 0x78u));
    s[1] = _cfg_rd32((r5 + 0x64u));
    r0 = (r0) * (r1);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[19], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0037f6c8; }
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[19]));
    r0 = s[0];
    r0 = __h18_call_0023599c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, r9, N, Z, C, V);
    { u32 _sa = (r1), _sb = (r10), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { goto L_0037f5b8; }
L_0037f6a8:;
    r0 = _cfg_sub_f(r0, r9, N, Z, C, V);
    r1 = (r1) - (r10) - (C ? 0u : 1u);
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0x3180278du;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x68u), s[0]);
L_0037f6c8:;
    sp = (sp) + (0x4u);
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
    return r0;
L_0037f6d4:;
    r0 = _cfg_rd8((r5 + 0xdu));
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f6fc; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r5) + (0x50u);
    /* nop/hint */
    r0 = __h18_call_002b7770(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r0);
L_0037f6fc:;
    r4 = 0x0u;
    r8 = r4;
L_0037f704:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    r6 = r5;
    if (!Z && (N == V)) { goto L_0037f73c; }
    r7 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r7 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f73c; }
    r0 = __h18_call_00235938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x80u));
    r1 = _cfg_rd32((r7 + 0x8cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x8cu), r8);
L_0037f73c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037f704; }
    _cfg_wr8((r5 + 0xfu), r9);
    sp = (sp) + (0x4u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039308c, 552)
// Capstone ARM full coverage (138 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0039308c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039308c");
extern "C" u32 __h18_lift_0039308c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = 0x0u;
    r0 = (r0) - (0x4u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (C) { goto L_003931e0; }
    r7 = 0x432fc8u;
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x98u);
    r0 = __h18_call_002ad46c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003931e0; }
    r0 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = (~(0x0u));
    r0 = r5;
    r0 = __h18_call_00233ac0(r0, r1, r2, r3);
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
    if (Z) { goto L_00393148; }
    r0 = (r5) + (0x1400u);
    r0 = (r0) + (0x3acu);
    r1 = _cfg_rd32(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00393130; }
    r1 = (~(0x0u));
    _cfg_wr32(r0, r1);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
L_00393130:;
    r0 = _cfg_rd32(r5);
    r1 = (r0) & ~(0x3000u);
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_00393148:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x210u), r0);
    r4 = (r5) + (0x210u);
    r1 = r6;
    r0 = sp;
    _cfg_wr32((r5 + 0x21cu), r6);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x80u);
    r0 = __h18_call_00126edc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_003931ac; }
    r4 = 0x433158u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0027ec00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002bacec(r0, r1, r2, r3);
L_003931ac:;
    r2 = _cfg_rd32((r5 + 0x208u));
    r1 = (r5) + (0x4u);
    r0 = 0x11u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003931d8; }
    r0 = _cfg_rd32(r2);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x208u), r6);
L_003931d8:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003931e0:;
    r4 = 0x0u;
L_003931e4:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x37cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x19u, N, Z, C, V);
    if (N != V) { goto L_003931e4; }
    r0 = (r5) + (0x1000u);
    r2 = 0x66666667u;
    r1 = _cfg_rd32((r0 + 0x128u));
    r1 = (r1) + (0x1u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r1))); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r2, 3u);
    r2 = (r3) - (_cfg_asr32(r2, 31u));
    r2 = (0x0u) - (r2);
    r3 = 0x88888889u;
    r2 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 2u));
    _cfg_wr32((r0 + 0x128u), r1);
    r1 = _cfg_rd32((r0 + 0x12cu));
    r2 = (r1) + (0x1u);
    r1 = r2;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r6)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r2))); r6 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r1, 4u);
    r1 = (r3) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r1 = (r2) + ((r1 << 1u));
    _cfg_wr32((r0 + 0x12cu), r1);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r5) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00393280; }
    r2 = _cfg_rd32((r0 + 0x14u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003931d8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003931d8; }
L_00393280:;
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = (r5) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_00393298; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r2 + r1));
L_00393298:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003e2048, 552)
// Capstone ARM full coverage (138 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003e2048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e2048");
extern "C" u32 __h18_lift_003e2048(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, lr);
    r0 = 0x20u;
    r4 = r1;
    r6 = r2;
    r7 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r1 = _cfg_rd32((r2 + 0x3cu));
    r5 = _cfg_rd32((sp + 0x58u));
    s[16] = 0x3f800000u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e21a4; }
    s[3] = _cfg_rd32((sp + 0x20u));
    s[2] = _cfg_rd32((sp + 0x24u));
    s[0] = _cfg_rd32((sp + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    r8 = (sp) + (0x20u);
    r2 = r5;
    r1 = r8;
    r0 = sp;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x20u), s[3]);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), s[0]);
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    s[3] = _cfg_rd32(r0);
    r1 = (r0) + (0x4u);
    r2 = sp;
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = r5;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    r0 = _b + 4u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = r8;
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = r4;
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = _cfg_rd32((r6 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((r4 + 0x24u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x28u), r1);
    r1 = _cfg_rd32((r6 + 0x2cu));
    _cfg_wr32((r4 + 0x2cu), r1);
L_003e2170:;
    r1 = r7;
    r2 = r4;
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
    { u32 _a = (r6 + 0xcu); u32 _wb = (r6 + 0xcu); r2 = _cfg_rd32(_a); r6 = _wb; }
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = _cfg_rd32((r6 + 0x20u));
    _cfg_wr32((r4 + 0xcu), r2);
    r4 = (r4 + 0xcu);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x20u), r1);
    sp = (sp) + (0x18u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x20u);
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
L_003e21a4:;
    s[17] = 0x0u;
    r3 = (sp) + (0x4u);
    _cfg_wr32(sp, s[17]);
    r2 = r5;
    r1 = sp;
    r0 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    s[2] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    r2 = (sp) + (0xcu);
    r1 = r5;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = sp;
    r0 = __h18_call_002263a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = r4;
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), s[17]);
    r1 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), s[17]);
    r1 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x24u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr32((r4 + 0x2cu), s[17]);
    goto L_003e2170;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x001d14fc, 556)
// Capstone ARM full coverage (139 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001d14fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001d14fc");
extern "C" u32 __h18_lift_001d14fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dc58u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = 0x0u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd16s((r5 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d1530; }
L_001d1518:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x7eu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d1518; }
L_001d1530:;
    r1 = (~(0x0u));
    r0 = (r5) + (0x76u);
    r0 = __h18_call_0027edf8(r0, r1, r2, r3);
    r6 = 0x555u;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x7eu), r0);
    r0 = r6;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = (r6) | (_cfg_asr32(r6, 9u));
    if (Z) { goto L_001d1570; }
    r0 = r7;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d1584; }
L_001d1570:;
    r0 = r7;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r6; }
    if (Z) { r0 = __h18_call_002c0ba8(r0, r1, r2, r3); }
L_001d1584:;
    r1 = 0x0u;
    r0 = 0x36u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x20u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r5 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1694; }
    r1 = 0x44u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd16((r0 + 0xau));
    r7 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16((r4 + 0xau));
    r6 = _cfg_rd16((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r6) + (r7);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x78u), r0);
    r1 = 0x45u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd16((r0 + 0xau));
    r7 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16((r4 + 0xau));
    r6 = _cfg_rd16((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r6) + (r7);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x7au), r0);
    r1 = 0x46u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0xau));
    r12 = _cfg_rd16((r4 + 0x8u));
    r4 = _cfg_rd16((r0 + 0xau));
    r6 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r12 = (r12) + (r6);
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r4);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x7cu), r0);
    r0 = _cfg_rd16((r5 + 0x7eu));
    r0 = (r0) + (0x3u);
L_001d168c:;
    _cfg_wr16((r5 + 0x7eu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001d1694:;
    r1 = 0x42u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd16((r0 + 0xau));
    r7 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16((r4 + 0xau));
    r6 = _cfg_rd16((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r12);
    r12 = (r6) + (r7);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x78u), r0);
    r1 = 0x43u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0xau));
    r12 = _cfg_rd16((r4 + 0x8u));
    r4 = _cfg_rd16((r0 + 0xau));
    r6 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r12 = (r12) + (r6);
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r4);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x7au), r0);
    r0 = _cfg_rd16((r5 + 0x7eu));
    r0 = (r0) + (0x2u);
    goto L_001d168c;
    return r0;
}

// DECOMP_FUNC(0x0021e128, 556)
// Capstone ARM full coverage (139 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0021e128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0021e128");
extern "C" u32 __h18_lift_0021e128(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e218; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0021e218; }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[16] = s[0];
    s[21] = 0x0u;
    _cfg_vcmp_f(s[16], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x24u));
    if (!C) { s[16] = _cfg_u32((-_cfg_f32(s[16]))); }
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0021e258; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) + (0x1u);
    r3 = (r0) + (0x2u);
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = 0x447e40u;
    r2 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r0);
    r12 = (r2) + ((r2 << 5u));
    r2 = (r12) + ((r2 << 7u));
    r0 = (r0) + ((r2 << 2u));
    r2 = _cfg_rd32((r0 + 0x280u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { goto L_0021e220; }
    r1 = (r2) - (0x1u);
    r2 = 0x1u;
    r3 = (r1) + ((r1 << 2u));
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr8((r4 + 0x1u), r2);
    r2 = (r0) + ((r3 << 3u));
    r2 = (r2) + (0x4u);
    r3 = (r4) + (0x18u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r2 = (r0) + (0x28u);
    r12 = (r4) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r3 = (r4) + (0xcu);
    r2 = (r2) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr8((r4 + 0x1u), r1);
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = (r0) + (0x4u);
    r0 = _cfg_rd32((r0 + 0xcu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = (r4) + (0x18u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_0021e218:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0021e220:;
    r1 = (r1) + ((r1 << 2u));
    r12 = (r4) + (0xcu);
    r0 = (r0) + ((r1 << 3u));
    r2 = (r0) + (0x4u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r0) + (0x2cu);
    r0 = _cfg_rd32((r0 + 0x34u));
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r4 + 0x20u), r0);
    r4 = (r4) + (0x18u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0021e258:;
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[5] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x20u));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[4] = _cfg_rd32((r4 + 0x10u));
    _cfg_vcmp_f(s[16], s[21], N, Z, C, V);
    s[20] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[17] = s[0];
    s[18] = s[1];
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0021e304; }
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = s[19];
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[1] = s[0];
    _cfg_vcmp_f(s[0], s[21], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[2] = 0x3e2aaaabu;
    s[3] = 0x3f800000u;
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = s[2];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { s[2] = s[3]; }
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_0021e2f0; }
    _cfg_vcmp_f(s[21], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x28u));
    if (Z || (N != V)) { s[19] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2])); }
    if (!Z && (N == V)) { s[19] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2])); }
L_0021e2f0:;
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[16]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x28u), s[19]);
L_0021e304:;
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0xcu), s[2]);
    s[2] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00234e70, 556)
// Capstone ARM full coverage (139 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00234e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234e70");
extern "C" u32 __h18_lift_00234e70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r1) + ((r1 << 1u));
    r3 = (r5) + ((r1 << 2u));
    r12 = (r5) + ((r0 << 2u));
    r0 = (r3) + (0x400u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x16cu);
    r6 = (r12) + (0x1400u);
    r4 = (r5) + (0x1400u);
    if (Z) { goto L_00234f5c; }
    r1 = _cfg_rd32((r3 + 0x56cu));
    s[0] = _cfg_rd32((r1 + 0x58u));
    s[1] = _cfg_rd32((r1 + 0x68u));
    s[2] = _cfg_rd32((r1 + 0x78u));
    r1 = (r4) + (0x21cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a8948(r0, r1, r2, r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r2 = (r4) + (0x228u);
    r12 = (r4) + (0x204u);
    r1 = (r5) + (0x400u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = (r4) + (0x21cu);
    r1 = (r1) + (0x16cu);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r4) + (0x210u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = (r4) + (0x204u);
    r0 = _cfg_rd32((r5 + 0x56cu));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r0 + 0x58u), r2);
    _cfg_wr32((r0 + 0x68u), r3);
    _cfg_wr32((r0 + 0x78u), r12);
    r2 = _cfg_rd32((r0 + 0x88u));
    r2 = (r2) | (0x800u);
    _cfg_wr32((r0 + 0x88u), r2);
    r0 = _cfg_rd32(r1);
    r1 = (r5) + (0x1000u);
    r1 = (r1) + (0x610u);
    r0 = __h18_call_0023d51c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235080; }
    r6 = (r6) + (0x270u);
    r3 = (r4) + (0x264u);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x258u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = (r5) + (0x1400u);
    r0 = _cfg_rd32((r5 + 0x20u));
    r2 = (r2) + (0x258u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0028c8a8(r0, r1, r2, r3);
L_00234f5c:;
    r12 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((r5 + 0x10u), r12);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8((r5 + 0x14u), r2);
    if (Z) { goto L_00235084; }
    r1 = _cfg_rd32((r3 + 0x56cu));
    r2 = (r4) + (0x21cu);
    s[0] = _cfg_rd32((r1 + 0x58u));
    s[1] = _cfg_rd32((r1 + 0x68u));
    r1 = _cfg_rd32((r1 + 0x78u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x224u), r1);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a8948(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r12 = (r4) + (0x228u);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x230u), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_00234fac:;
    s[1] = _cfg_rd32((r4 + 0x21cu));
    s[2] = _cfg_rd32((r4 + 0x204u));
    s[0] = 0x3dcccccdu;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1ecu), s[1]);
    s[1] = _cfg_rd32((r4 + 0x220u));
    s[2] = _cfg_rd32((r4 + 0x208u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1f0u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x224u));
    s[2] = _cfg_rd32((r4 + 0x20cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1f4u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x228u));
    s[2] = _cfg_rd32((r4 + 0x210u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1f8u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x22cu));
    s[2] = _cfg_rd32((r4 + 0x214u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1fcu), s[1]);
    s[1] = _cfg_rd32((r4 + 0x230u));
    s[2] = _cfg_rd32((r4 + 0x218u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x200u), s[1]);
    r0 = _cfg_rd8((r5 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235080; }
    r6 = (r6) + (0x270u);
    r3 = (r4) + (0x264u);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[1] = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[2] = _cfg_rd32((r4 + 0x258u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x24cu), s[1]);
    s[1] = r1;
    s[2] = _cfg_rd32((r4 + 0x25cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x250u), s[1]);
    s[1] = r2;
    s[2] = _cfg_rd32((r4 + 0x260u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x254u), s[0]);
L_00235080:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00235084:;
    r0 = (r4) + (0x234u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (r4) + (0x21cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    goto L_00234fac;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00309b8c, 556)
// Capstone ARM full coverage (139 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00309b8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00309b8c");
extern "C" u32 __h18_lift_00309b8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = 0x43da28u;
    sp = (sp) - (0x74u);
    r7 = r0;
    r8 = r1;
    r6 = _cfg_rd32((r9 + 0x4u));
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r6 + 0x4cbu), r0); }
    if (Z) { goto L_00309d50; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x55cu), r0);
    _cfg_wr8((r6 + 0x4cbu), r0);
    r0 = _cfg_rd8((r5 + 0x58u));
    r1 = (r0) & (0xfu);
    (void)_cfg_sub_f(r1, (r0 >> 4u), N, Z, C, V);
    r1 = (r0) & (0xfu);
    if (!Z) { goto L_00309c0c; }
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x25u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    goto L_00309c44;
L_00309c0c:;
    r0 = sp;
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x58u));
    r1 = (((r0 >> 4u)) >= 32u ? 0u : ((r1) >> (((r0 >> 4u)) & 31u)));
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00290a68(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r2 = sp;
    r1 = (0x309c34u) + (0x128u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = 0x25u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_00309c44:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (((r0 >> 20u)) >= 32u ? 0u : ((r1) >> (((r0 >> 20u)) & 31u)));
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0024bfbc(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = 0x26u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x59u));
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0024beac(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = 0x27u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00309c90; }
    r1 = (0x309c8cu) + (0xd8u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309c90:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00309ca8; }
    r1 = (0x309ca4u) + (0xccu);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309ca8:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_00309cc0; }
    r1 = (0x309cbcu) + (0xbcu);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309cc0:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00309cd8; }
    r1 = (0x309cd4u) + (0xb4u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309cd8:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00309cf0; }
    r1 = (0x309cecu) + (0xa8u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309cf0:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00309d08; }
    r1 = (0x309d04u) + (0x9cu);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309d08:;
    r0 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00309d20; }
    r1 = (0x309d1cu) + (0x90u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_00309d20:;
    r1 = (sp) + (0x10u);
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = _cfg_rd32((r9 + 0x8u)); }
    r0 = 0x3u;
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r2 = (~(0x0u));
    r0 = _cfg_rd32((r6 + 0x558u));
    r1 = 0x3u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
L_00309d50:;
    sp = (sp) + (0x74u);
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

// DECOMP_FUNC(0x00294334, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00294334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294334");
extern "C" u32 __h18_lift_00294334(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x47e508u;
    r5 = r0;
    sp = (sp) - (0x44u);
    r9 = r1;
    r0 = 0x0u;
L_0029434c:;
    r2 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00294380; }
    r12 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (!Z) { goto L_00294380; }
    r0 = _cfg_rd32((r1 + 0x40u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r1 + 0x40u), r0);
    r0 = _cfg_rd32((r2 + 0x4u));
    sp = (sp) + (0x44u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00294380:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0029434c; }
    r7 = 0x0u;
L_00294390:;
    r0 = (r4) + ((r7 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002943b8; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029449c; }
    r7 = (r7) + (0x2u);
    (void)_cfg_sub_f(r7, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00294390; }
L_002943b8:;
    r1 = r3;
    r0 = 0x48u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_00294408; }
    r1 = 0x420348u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r0 + 0x10u), r8);
    _cfg_wr32((r0 + 0x14u), r8);
    _cfg_wr32((r0 + 0x18u), r8);
    _cfg_wr32((r0 + 0x1cu), r8);
    _cfg_wr32((r0 + 0x20u), r8);
    _cfg_wr32((r0 + 0x24u), r8);
    _cfg_wr32((r0 + 0x28u), r8);
    _cfg_wr32((r0 + 0x2cu), r8);
    _cfg_wr32((r0 + 0x30u), r8);
    _cfg_wr8((r0 + 0x3cu), r8);
    _cfg_wr8((r0 + 0x3du), r8);
    _cfg_wr32((r0 + 0x44u), r8);
L_00294408:;
    r3 = (r4) + ((r7 << 2u));
    r2 = 0x1u;
    _cfg_wr32((r3 + 0x4u), r0);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r6 = r0;
    r1 = (0x0u) - (r5);
    _cfg_wr32((r0 + 0x40u), r2);
    if (Z) { goto L_00294520; }
    r7 = 0x433158u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002944a4; }
    r4 = r1;
    r0 = (0x0u) - (r4);
    r2 = r1;
    _cfg_wr32((r6 + 0x4u), r0);
    r1 = 0x3ff7d0u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = (r6) + (0x8u);
    r0 = 0x4u;
    _cfg_wr32((r6 + 0x28u), r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32(r7);
    r1 = r4;
    r0 = __h18_call_0023e48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00294504; }
    r0 = _cfg_rd32(r7);
    r3 = sp;
    r2 = (r6) + (0x28u);
    r1 = r4;
    r0 = __h18_call_00389dd8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294548;
L_0029449c:;
    r7 = (r7) + (0x1u);
    goto L_002943b8;
L_002944a4:;
    r1 = 0x3ff7ecu;
    r2 = r5;
    r0 = sp;
    _cfg_wr32((r6 + 0x4u), r5);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = 0xcu;
    r1 = (r5) - (0x1u);
    _cfg_wr32((r6 + 0x28u), r8);
    { u32 _a = (r6 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r7);
    r2 = 0x1u;
    r1 = r5;
    r0 = __h18_call_0023e500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00294504; }
    r0 = _cfg_rd32(r7);
    r3 = sp;
    r2 = (r6) + (0x28u);
    r1 = r5;
    r0 = __h18_call_0038a0e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294548;
L_00294504:;
    r2 = 0x0u;
    r1 = (r6) + (0x28u);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294548;
L_00294520:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0029453c; }
    r0 = r6;
    r0 = __h18_call_0033f4ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294548;
L_0029453c:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0033e9f8(r0, r1, r2, r3);
L_00294548:;
    sp = (sp) + (0x44u);
    r0 = r6;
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

extern "C" u32 __h18_call_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8"); // 0x00292ae8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002116ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002116ac"); // 0x002116ac
extern "C" u32 __h18_call_00310724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00310724"); // 0x00310724
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
// DECOMP_FUNC(0x00298d74, 564)
extern "C" u32 __h18_lift_00298d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298d74");
extern "C" u32 __h18_lift_00298d74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r4 = r8;
    r0 = 0x43da90u;
    r6 = _cfg_rd32(r0);
L_00298d8c:;
    r0 = (r4) & (0xffu);
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00298e30; }
    r0 = _cfg_rd16((r5 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298dbc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298e2c; }
L_00298dbc:;
    r0 = _cfg_rd16((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298dd8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298e2c; }
L_00298dd8:;
    r0 = _cfg_rd16((r5 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298df4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298e2c; }
L_00298df4:;
    r0 = _cfg_rd16((r5 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298e10; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298e2c; }
L_00298e10:;
    r0 = _cfg_rd16((r5 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298e30; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00298e30; }
L_00298e2c:;
    r8 = 0x1u;
L_00298e30:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x35u, N, Z, C, V);
    if (N != V) { goto L_00298d8c; }
    r10 = 0x0u;
    r9 = r10;
    r0 = __h18_call_002116ac(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (C && !Z) { r11 = (r6) + (0x9bu); }
    if (!C || Z) { goto L_00298f68; }
L_00298e58:;
    r0 = r4;
    r0 = __h18_call_00310724(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00298f5c; }
    r0 = _cfg_rd8((r5 + 0x1u));
    r1 = _cfg_rd8s((r6 + 0x98u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00298f5c; }
    r0 = _cfg_rd16((r5 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298e98; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00298f5c; }
L_00298e98:;
    r0 = _cfg_rd16((r5 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298eb4; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00298f5c; }
L_00298eb4:;
    r0 = (r8) & ~(r10); _cfg_logic_f(r0, N, Z);
    r9 = (r9) + (0x1u);
    if (Z) { goto L_00298f5c; }
    r0 = _cfg_rd16((r5 + 0x5au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298edc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298f5c; }
L_00298edc:;
    r0 = _cfg_rd16((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298ef8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298f5c; }
L_00298ef8:;
    r0 = _cfg_rd16((r5 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298f14; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298f5c; }
L_00298f14:;
    r0 = _cfg_rd16((r5 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298f30; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298f5c; }
L_00298f30:;
    r0 = _cfg_rd16((r5 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298f4c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00298f5c; }
L_00298f4c:;
    r1 = _cfg_rd8s((r6 + 0x98u));
    r0 = (r9) - (0x1u);
    r10 = 0x1u;
    _cfg_wr8((r1 + r11), r0);
L_00298f5c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00298e58; }
L_00298f68:;
    r0 = 0x1u;
    r3 = r9;
    r2 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = r3;
    r0 = (r6) + (0x34u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0x98u));
    r1 = (r6) + (0x9bu);
    r1 = _cfg_rd8s((r0 + r1));
    sp = (sp) + (0xcu);
    r0 = (r6) + (0x34u);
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
    return __h18_call_0029eb58(r0, r1, r2, r3);
    return r0;
}


// DECOMP_FUNC(0x002ec288, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002ec288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ec288");
extern "C" u32 __h18_lift_002ec288(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r1 = 0xe0u;
    r0 = 0x39u;
    r9 = r3;
    r3 = (sp) + (0x44u);
    r7 = _cfg_rd32((sp + 0x40u));
    { u32 _b = r3;
    r5 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = (r7) + (0xe6u);
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x1fu;
    r2 = 0x13u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x21u;
    r2 = 0xdfu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x22u;
    r2 = r5;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0xe0u;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r6 = r0;
    r0 = 0x3u;
    r10 = 0x0u;
    r1 = _cfg_rd32(r11);
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002ec370; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r10);
L_002ec370:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    r5 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r6 + 0xau));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r6 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r1 = (r1) + (r3);
    r0 = (r12) + (r5);
    r3 = r6;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x65u;
    r2 = 0xe2u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x39u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r0 = 0x0u;
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ec404; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r10);
L_002ec404:;
    r1 = 0xe4u;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xdu;
    r2 = 0xe3u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = 0x3u;
    r0 = (r0) + (r7);
    r0 = (r0) + (r9);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (~(0x0u));
    r0 = __h18_call_002bda10(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[0] = 0x3f800000u;
    r2 = (r2) + (r0);
    r1 = (r1) + (r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x15u;
    r0 = __h18_call_00259b28(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    sp = (sp) + (0x1cu);
    r1 = 0x320202ffu;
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
    return __h18_call_002bda10(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0032aa84, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0032aa84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032aa84");
extern "C" u32 __h18_lift_0032aa84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0032ac08; }
    r7 = 0x44ea00u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r8 = 0x0u;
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
    if (Z) { goto L_0032ab0c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0032ab0c:;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r7);
    s[0] = 0x3e8a3d71u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r6 = (r4) + (r0);
    r0 = (r5) + (0x34u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x65u;
    r2 = 0xeu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r6;
    r1 = r2;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x10bu;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    s[16] = 0x3f800000u;
    r0 = (r1) + (r4);
    r1 = (r2) + (r6);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[16];
    r2 = (r5) + (0xc0u);
    r1 = (~(0x0u));
    s[3] = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    s[2] = 0x3f110000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_0032ac04; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0032ac04:;
    r0 = 0x0u;
L_0032ac08:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x00397458, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00397458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00397458");
extern "C" u32 __h18_lift_00397458(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r5 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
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
    if (Z) { goto L_003974cc; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_003974cc:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x394u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = s[0];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0xbu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((r4 + 0xacu));
    r2 = 0x0u;
    r1 = 0x2eu;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r5 = _cfg_rd32(r6);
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
    if (Z) { goto L_00397554; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00397554:;
    r0 = _cfg_rd8((r4 + 0x29u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((r4 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00397584; }
    r2 = 0x3fu;
    r1 = 0x2eu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003975ac;
L_00397584:;
    r2 = 0x3du;
    r1 = 0x2eu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((r4 + 0xa4u));
    r2 = 0x3eu;
    r1 = 0x2eu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_003975ac:;
    r5 = _cfg_rd32(r6);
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
    if (Z) { goto L_003975f4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_003975f4:;
    r0 = _cfg_rd8((r4 + 0x28u));
    s[0] = s[16];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r4 + 0x20u));
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    r1 = (r0) & (0xffu);
    r0 = r4;
    r0 = __h18_call_00397fcc(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_00397668; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00397668:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003c0aa8, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003c0aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c0aa8");
extern "C" u32 __h18_lift_003c0aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003c0ad8; case 1u: goto L_003c0aec; case 2u: goto L_003c0b90; case 3u: goto L_003c0c44; case 4u: goto L_003c0c5c; case 5u: goto L_003c0cc0; default: break; } }
    goto L_003c0cc8;
L_003c0ad8:;
    r0 = r4;
    r0 = __h18_call_003c08d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003c0cc8;
L_003c0aec:;
    r0 = _cfg_rd8s((r4 + 0xc4u));
    r5 = 0x435d18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0b50; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c0b74; }
L_003c0b04:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c0cc8; }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x3cu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_003c0b48:;
    r0 = 0x2u;
    goto L_003c0c3c;
L_003c0b50:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003dc368(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c0cc8; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003dc094(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xc4u), r0);
L_003c0b74:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003dce60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r4 + 0xc4u), r0); }
    if (Z) { goto L_003c0cc8; }
    goto L_003c0b04;
L_003c0b90:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c0cc8; }
    r0 = 0x0u;
    r0 = __h18_call_00293074(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0xb8u));
    r0 = (r0) + (0x2000u);
    _cfg_wr32((r0 + 0x25cu), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0xbcu));
    r0 = (r0) + (0x2000u);
    _cfg_wr32((r0 + 0x260u), r1);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r4 + 0xc0u));
    r1 = (r1) + (0x2000u);
    _cfg_wr32((r1 + 0x264u), r0);
    r0 = _cfg_rd32((r4 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x4u; }
    if (!Z) { goto L_003c0c38; }
L_003c0bec:;
    r0 = _cfg_rd32(r4);
    r1 = (r5) + ((r5 << 4u));
    r1 = (r1) + ((r5 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r2);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003c0c2c; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_003c0c2c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0c2c; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
L_003c0c2c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003c0bec; }
L_003c0c38:;
    r0 = 0x4u;
L_003c0c3c:;
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_003c0cc8;
L_003c0c44:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r1 + 0xc0u), r0); }
    if (Z) { goto L_003c0cc8; }
    goto L_003c0b48;
L_003c0c5c:;
    r0 = 0x434290u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003c0cc8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x20000000u), N, Z);
    if (Z) { goto L_003c0cb8; }
    r0 = 0x439ca8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00242a80(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x20000000u);
    _cfg_wr32(r0, r2);
L_003c0cb8:;
    r0 = 0x5u;
    goto L_003c0c3c;
L_003c0cc0:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c0cc8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c5378, 564)
// Capstone ARM full coverage (141 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003c5378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c5378");
extern "C" u32 __h18_lift_003c5378(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    sp = (sp) - (0xcu);
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x4343a8u;
    r2 = 0xfu;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (0x3c53c4u) + (0x1c8u);
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r5 = 0x434388u;
    r7 = 0x0u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c5548; }
    r0 = __h18_call_003bc898(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r3;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8s(r5);
    r1 = 0x1u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
L_003c5408:;
    r0 = 0x4b1u;
    r1 = 0x435dc0u;
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r1);
    r1 = 0x2u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435dd8u;
    r0 = 0x3e8u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r1);
    r3 = 0x0u;
    r1 = 0x3u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r5 = (r6) + (0x4400u);
    r5 = (r5) + (0xa8u);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32(r5);
    r1 = (r1) & (0x4000u);
    r2 = (((r1 >> 14u)) >= 32u ? 0u : ((r2) >> (((r1 >> 14u)) & 31u)));
    r1 = 0x4u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x8000u);
    r2 = (((r1 >> 15u)) >= 32u ? 0u : ((r2) >> (((r1 >> 15u)) & 31u)));
    r1 = 0x5u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x10000u);
    r2 = (((r1 >> 16u)) >= 32u ? 0u : ((r2) >> (((r1 >> 16u)) & 31u)));
    r1 = 0x6u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x20000000u);
    r2 = (((r1 >> 29u)) >= 32u ? 0u : ((r2) >> (((r1 >> 29u)) & 31u)));
    r1 = 0xbu;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r6 = (r6) + (0x4400u);
    r6 = (r6) + (0xacu);
    r1 = 0xcu;
    r0 = _cfg_rd32(r6);
    r0 = (r0) & (0x20u);
    r0 = (r0) | (r7); _cfg_logic_f(r0, N, Z);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x100000u);
    r2 = (((r1 >> 20u)) >= 32u ? 0u : ((r2) >> (((r1 >> 20u)) & 31u)));
    r1 = 0xdu;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = (((r1 >> 31u)) >= 32u ? 0u : ((r2) >> (((r1 >> 31u)) & 31u)));
    r1 = 0xeu;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = r3;
    r1 = 0xau;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003c5548:;
    /* nop */
    r0 = __h18_call_003bc164(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x4u));
    r1 = r3;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8s(r5);
    r1 = 0x1u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c5408;
    return r0;
}

// DECOMP_FUNC(0x0018af6c, 568)
// Capstone ARM full coverage (142 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0018af6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0018af6c");
extern "C" u32 __h18_lift_0018af6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43daa8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    s[17] = 0x3f800000u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(sp, s[17]);
    _cfg_wr32((sp + 0x4u), s[17]);
    _cfg_wr32((sp + 0x8u), s[17]);
    _cfg_wr32((sp + 0xcu), s[17]);
    r1 = _cfg_rd32((r0 + 0xd28u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_0018b0d8; case 1u: goto L_0018b0d8; case 2u: goto L_0018b0d8; case 3u: goto L_0018afbc; case 4u: goto L_0018afbc; case 5u: goto L_0018afbc; default: break; } }
    goto L_0018b0d8;
L_0018afbc:;
    r0 = _cfg_rd8((r0 + 0xd62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018b0d8; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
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
    if (Z) { goto L_0018b02c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0018b02c:;
    s[16] = 0x0u;
    s[0] = 0x3f000000u;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = 0x3eb33333u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = sp;
    r2 = r3;
    s[1] = s[16];
    r1 = r2;
    s[4] = 0x3f750000u;
    r0 = r1;
    s[3] = 0x43700000u;
    s[2] = 0x43c80000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b7a10(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_0018b0d8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0018b0d8:;
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00253ba8, 568)
// Capstone ARM full coverage (142 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00253ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253ba8");
extern "C" u32 __h18_lift_00253ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r5 = 0x49fa1cu;
    r7 = r0;
    r0 = _cfg_rd8((r5 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x92u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00253db0; }
    r8 = 0x49f91cu;
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r8) + (0x180u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r9 = 0x437a0000u;
    r0 = s[0];
    r10 = (r9) - (0xee0000u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00253c2c; }
    r0 = (r4) + (0x20u);
    s[3] = _cfg_rd32((r8 + 0x18cu));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = (r8) + (0x180u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00253cc0; }
L_00253c2c:;
    r0 = _cfg_rd32((r4 + 0x174u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x30u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_00253db0; }
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[20] = 0x3c8efa35u;
    s[16] = _cfg_rd32((r4 + 0x20u));
    s[18] = _cfg_rd32((r4 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[17] = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[19] = 0x42c80000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r0 = (r8) + (0x180u);
    s[4] = s[18];
    s[3] = s[16];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[5] = s[17];
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N == V) { goto L_00253db0; }
    r0 = (r8) + (0x180u);
    s[6] = s[17];
    s[5] = s[18];
    s[4] = s[16];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_00253db0; }
L_00253cc0:;
    r0 = _cfg_rd16((r5 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00253da4; }
    r0 = 0x8u;
    _cfg_wr16((r5 + 0x94u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr16((r5 + 0x96u), r0);
    r0 = (r8) + (0x180u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    s[16] = 0x42dc0000u;
    r9 = 0x0u;
    _cfg_wr32((r8 + 0x1a8u), r0);
    s[1] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[16]));
    _cfg_wr32((r8 + 0x1acu), s[1]);
    r0 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr32((r8 + 0x1b0u), r0);
    r0 = 0x447e88u;
    _cfg_wr32((r8 + 0x1b4u), s[0]);
    _cfg_wr8((r8 + 0x199u), r9);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = _cfg_rd8((r4 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00253d84; }
    r0 = _cfg_rd32((r6 + 0xdc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253d84; }
    r0 = _cfg_rd32((r4 + 0x174u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253d80; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (N == V) { goto L_00253d80; }
    r0 = _cfg_rd32((r4 + 0x170u));
    r1 = _cfg_rd8((r7 + 0x76u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { _cfg_wr8((r8 + 0x199u), r0); }
    if (N != V) { goto L_00253d84; }
L_00253d80:;
    _cfg_wr8((r8 + 0x199u), r9);
L_00253d84:;
    r4 = (r4) + (0x20u);
    r0 = _cfg_rd8((r5 + 0x99u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1000187u; }
    if (Z) { r0 = 0x1000185u; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[16]));
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00253da4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
L_00253db0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x002b94b8, 568)
// Capstone ARM full coverage (142 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002b94b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b94b8");
extern "C" u32 __h18_lift_002b94b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0xcu);
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { goto L_002b9514; }
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
L_002b94ec:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9538; }
    r1 = (0x2b9504u) + (0x1d4u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b9544;
L_002b9514:;
    r0 = _cfg_rd8s((r1 + 0x1u));
    r0 = (r4) - ((r0 << 5u));
    r0 = _cfg_rd32((r0 + 0x604u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b94ec;
L_002b9538:;
    r1 = (0x2b9540u) + (0x1a0u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
L_002b9544:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { _cfg_wr32((r4 + 0x8u), r7); }
    if (Z) { goto L_002b95f8; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) & ~(0x10000u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_002b95f8; }
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x1u;
    if (!Z) { r6 = 0x3u; }
    r2 = r6;
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9594; }
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { r2 = (r6) & ~(0x2u); }
    if (Z) { r2 = (r6) | (0x2u); }
L_002b9594:;
    r3 = 0x80u;
    r1 = (sp) + (0x40u);
    r0 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_002b95f8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b95d4; }
    r2 = 0x80u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00144fbc(r0, r1, r2, r3);
    r5 = r0;
L_002b95d4:;
    r2 = 0x4u;
    r1 = (0x2b95e0u) + (0x108u);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b9604; }
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_002b95f8:;
    sp = (sp) + (0x44u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002b9604:;
    r0 = _cfg_rd32((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r7); }
    if (Z) { goto L_002b9630; }
L_002b9614:;
    _cfg_wr32((r4 + 0xcu), r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
    sp = (sp) + (0x44u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002b9630:;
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
    r2 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((sp + 0x40u));
    r0 = (r1) - (r0);
    _cfg_wr32((r2 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) | (0x10u);
    _cfg_wr32((r0 + 0x2cu), r1);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b96c4; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x40u), r0);
L_002b96c4:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r5);
    _cfg_wr32((r1 + 0x24u), r0);
    goto L_002b9614;
    return r0;
}

// DECOMP_FUNC(0x0037f980, 568)
// Capstone ARM full coverage (142 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0037f980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f980");
extern "C" u32 __h18_lift_0037f980(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4u);
L_0037f994:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037f9c4; }
    r0 = (r6) + ((r4 << 2u));
    r5 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f9c4; }
    r1 = 0x7fu;
    r0 = r5;
    r0 = __h18_call_0037dad8(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0037da34(r0, r1, r2, r3);
L_0037f9c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037f994; }
    r10 = 0x0u;
    s[16] = 0x378bcf65u;
    s[17] = 0x3f800000u;
    r11 = r10;
L_0037f9e0:;
    r0 = _cfg_rd32((r6 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037fa20; }
    r1 = _cfg_rd8((r6 + 0x76u));
    r2 = _cfg_rd16((r6 + 0x78u));
    s[1] = _cfg_rd32((r6 + 0x64u));
    r1 = (r1) * (r2);
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r6 + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (N != V) { goto L_0037fb94; }
L_0037fa20:;
    r1 = 0x472360u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r10, r1, N, Z, C, V);
    if (N == V) { goto L_0037fb88; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1u); }
    if (!Z) { _cfg_wr32((r6 + 0x6cu), r0); }
    if (!Z) { goto L_0037fa70; }
    r0 = _cfg_rd8((r6 + 0x76u));
    r1 = _cfg_rd16((r6 + 0x78u));
    s[1] = _cfg_rd32((r6 + 0x64u));
    s[2] = _cfg_rd32((r6 + 0x70u));
    r0 = (r0) * (r1);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    _cfg_wr32((r6 + 0x70u), s[0]);
L_0037fa70:;
    r0 = 0x0u;
    r8 = r0;
    r4 = r0;
    _cfg_wr32(sp, r0);
L_0037fa80:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037faf0; }
    r7 = (r6) + ((r4 << 2u));
    r5 = _cfg_rd32((r7 + 0x8cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037faf0; }
    r0 = r5;
    r0 = __h18_call_0037dba8(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = r5;
    r0 = __h18_call_0037d91c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0037fae4; }
    r0 = _cfg_rd32((r7 + 0x8cu));
    r9 = r6;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fae4; }
    r0 = __h18_call_00235938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x80u));
    r1 = _cfg_rd32((r7 + 0x8cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x8cu), r11);
L_0037fae4:;
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
L_0037faf0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037fa80; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fb18; }
    r0 = _cfg_rd32((r6 + 0xecu));
    r10 = (r10) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0xecu), r0);
    goto L_0037f9e0;
L_0037fb18:;
    r0 = _cfg_rd8((r6 + 0xdu));
    r8 = 0x1u;
    r5 = r6;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fb40; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r5) + (0x50u);
    /* nop/hint */
    r0 = __h18_call_002b7770(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0xdu), r11);
L_0037fb40:;
    r4 = 0x0u;
L_0037fb44:;
    (void)_cfg_sub_f(r4, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037fb78; }
    r7 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r7 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fb78; }
    r0 = __h18_call_00235938(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x80u));
    r1 = _cfg_rd32((r7 + 0x8cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x8cu), r11);
L_0037fb78:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037fb44; }
    _cfg_wr8((r6 + 0xfu), r8);
L_0037fb88:;
    sp = (sp) + (0x4u);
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
L_0037fb94:;
    s[0] = 0x0u;
    _cfg_wr32((r6 + 0x70u), s[0]);
    sp = (sp) + (0x4u);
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
}

// DECOMP_FUNC(0x001ad3bc, 572)
// Capstone ARM full coverage (143 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001ad3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ad3bc");
extern "C" u32 __h18_lift_001ad3bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = (r1) & (0x7fu);
    (void)_cfg_sub_f(r1, 0xeu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_001ad3d8; }
L_001ad3d0:;
    r0 = 0x0u;
    return r0;
L_001ad3d8:;
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { goto L_001ad3d0; }
    return r0;
    r0 = 0x43df28u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ad5dc; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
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
    if (Z) { goto L_001ad470; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001ad470:;
    r8 = 0x43df40u;
    r0 = 0x3e8u;
    s[0] = _cfg_rd32((r5 + 0x1cu));
    r1 = _cfg_rd32((r8 + 0x4u));
    r4 = (r1) * (r0);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xfau;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    r1 = _cfg_rd32(r8);
    r3 = 0x0u;
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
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
    if (Z) { goto L_001ad4fc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001ad4fc:;
    r0 = _cfg_rd32(r6);
    s[0] = 0x3e800000u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x10u));
    r0 = 0x3e8u;
    s[0] = _cfg_rd32((r5 + 0x20u));
    r4 = (r1) * (r0);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xfbu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    r1 = _cfg_rd32((r8 + 0xcu));
    r3 = 0x0u;
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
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
    if (Z) { goto L_001ad580; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001ad580:;
    /* nop */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_001ad5d8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001ad5d8:;
    r0 = 0x0u;
L_001ad5dc:;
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
