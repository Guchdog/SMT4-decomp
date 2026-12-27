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

extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_00240660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240660"); // 0x00240660
extern "C" u32 __h18_call_0033c398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c398"); // 0x0033c398
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_003afaf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003afaf0"); // 0x003afaf0
extern "C" u32 __h18_call_003face0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003face0"); // 0x003face0
extern "C" u32 __h18_call_003afce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003afce0"); // 0x003afce0


extern "C" u32 __h18_call_00230ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230ae8"); // 0x00230ae8
extern "C" u32 __h18_call_00233538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233538"); // 0x00233538
extern "C" u32 __h18_call_00233584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233584"); // 0x00233584
extern "C" u32 __h18_call_002335a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002335a4"); // 0x002335a4
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_0023abd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abd4"); // 0x0023abd4
extern "C" u32 __h18_call_0023adc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023adc4"); // 0x0023adc4
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_00310914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310914"); // 0x00310914
extern "C" u32 __h18_call_00323804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00323804"); // 0x00323804
extern "C" u32 __h18_call_003fba74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fba74"); // 0x003fba74
extern "C" u32 __h18_call_003fbe64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fbe64"); // 0x003fbe64


extern "C" u32 __h18_call_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318"); // 0x00245318
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c


extern "C" u32 __h18_call_00245908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245908"); // 0x00245908
extern "C" u32 __h18_call_002459c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002459c0"); // 0x002459c0
extern "C" u32 __h18_call_00247170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00247170"); // 0x00247170
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364


extern "C" u32 __h18_call_0022aa5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022aa5c"); // 0x0022aa5c
extern "C" u32 __h18_call_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c"); // 0x00245e2c
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_0033b3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033b3e0"); // 0x0033b3e0


extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c


extern "C" u32 __h18_call_0023a4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a4e4"); // 0x0023a4e4
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_003f6b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6b44"); // 0x003f6b44


extern "C" u32 __h18_call_00258020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00258020"); // 0x00258020
extern "C" u32 __h18_call_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00269e34"); // 0x00269e34
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_003c8760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c8760"); // 0x003c8760
extern "C" u32 __h18_call_003c8854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c8854"); // 0x003c8854


extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc


extern "C" u32 __h18_call_0023de58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de58"); // 0x0023de58
extern "C" u32 __h18_call_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c"); // 0x00245e2c
extern "C" u32 __h18_call_00247170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00247170"); // 0x00247170
extern "C" u32 __h18_call_00249950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249950"); // 0x00249950
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464



extern "C" u32 AsdCec_func_002eb7b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002eb7b4
extern "C" u32 AsdTMTexTable_func_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4e28
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 Tbb_GetSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac2f4
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002b087c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b087c
extern "C" u32 btlHelp_func_0022a640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a640
extern "C" u32 camp_func_0023e590(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e590
extern "C" u32 camp_func_00249a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249a44
extern "C" u32 camp_func_002840b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002840b8
extern "C" u32 camp_func_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ee4c
extern "C" u32 camp_func_002a6214(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6214
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 engine_func_00248c0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00248c0c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_0029960c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029960c
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_003c23c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c23c4
extern "C" u32 func_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022ad74
extern "C" u32 func_0023a774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a774
extern "C" u32 func_00244f38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f38
extern "C" u32 func_0024c740(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c740
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_0034f058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f058
extern "C" u32 func_0034f0a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034f0a8
extern "C" u32 script_vm_func_0023df18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023df18
extern "C" u32 script_vm_func_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023ec3c
extern "C" u32 script_vm_func_00240b9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00240b9c
extern "C" u32 script_vm_func_00247344(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00247344
extern "C" u32 script_vm_func_00255318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00255318
extern "C" u32 script_vm_func_00258040(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00258040
extern "C" u32 script_vm_func_00258074(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00258074
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 shop_func_0026e8a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026e8a0
extern "C" u32 ui_func_00249da4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249da4
extern "C" u32 ui_func_0026b9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026b9ec
extern "C" u32 ui_func_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dca0
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8
extern "C" u32 ui_func_002c615c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c615c
extern "C" u32 unite_func_00233804(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00233804
extern "C" u32 unite_func_002338c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002338c4


extern "C" u32 func_002baaa4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002baaa4


extern "C" void battle_func_00240660();
extern "C" void battle_func_002459c0();
extern "C" void battle_func_00247170();
extern "C" void battle_func_00249950();
extern "C" void battle_func_00249b0c();
extern "C" void battle_func_002931cc();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002ae464();
extern "C" void battle_func_002b6d94();
extern "C" void battle_func_002b6e10();
extern "C" void battle_func_003c8760();
extern "C" void battle_func_003c8854();
extern "C" void camp_func_00233538();
extern "C" void camp_func_0028fde4();
extern "C" void camp_func_0029ec14();
extern "C" void camp_func_0033c398();
extern "C" void engine_func_0023abd4();
extern "C" void engine_func_0023adc4();
extern "C" void engine_func_0024b990();
extern "C" void engine_func_0028c880();
extern "C" void engine_func_0029a2b0();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c0c74();
extern "C" void engine_func_002c23e4();
extern "C" void engine_func_002c2b1c();
extern "C" void engine_func_002c42fc();
extern "C" void engine_func_00310914();
extern "C" void engine_func_00323804();
extern "C" void func_00238c44();
extern "C" void func_0023a4e4();
extern "C" void func_00245318();
extern "C" void func_00245908();
extern "C" void func_00249b54();
extern "C" void func_003afaf0();
extern "C" void func_003afce0();
extern "C" void func_003f6b44();
extern "C" void func_003face0();
extern "C" void func_003fba74();
extern "C" void func_003fbe64();
extern "C" void script_vm_func_0023de58();
extern "C" void script_vm_func_00245e2c();
extern "C" void script_vm_func_0024f6e4();
extern "C" void script_vm_func_00255398();
extern "C" void script_vm_func_00258020();
extern "C" void script_vm_func_00269e34();
extern "C" void script_vm_func_0027636c();
extern "C" void script_vm_func_0027f10c();
extern "C" void script_vm_func_002c0ba8();
extern "C" void shop_func_00230ae8();
extern "C" void shop_func_00233584();
extern "C" void shop_func_002335a4();
extern "C" void shop_func_002337a0();
extern "C" void ui_func_0022aa5c();
extern "C" void ui_func_0023e4d4();
extern "C" void ui_func_00249bac();
extern "C" void ui_func_00295208();
extern "C" void ui_func_002c0b94();
extern "C" void ui_func_0033b3e0();

// DECOMP_FUNC(0x00300190, 88)
extern "C" u32 engine_func_00300190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003001d8; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003001d8; }
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { r0 = (r0) + ((r4 << 1u)); }
    if (N != V) { r0 = _cfg_rd16s((r0 + 0xaeu)); }
    if (N != V) { goto L_003001dc; }
L_003001d8:;
    r0 = 0x0u;
L_003001dc:;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00300278, 100)
extern "C" u32 engine_func_00300278(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x2u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = r6;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003002d4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003002d4; }
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N == V) { goto L_003002d4; }
    r0 = (r0) + ((r4 << 1u));
    r1 = _cfg_rd16((r0 + 0xaeu));
    r1 = (r1) + (r5);
    _cfg_wr16((r0 + 0xaeu), r1);
L_003002d4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030ae2c, 132)
extern "C" u32 __h18_lift_0030ae2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030ae2c");
extern "C" u32 __h18_lift_0030ae2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r5 = (((r0) & 0xFFu) >= 32u ? 0u : ((r1) << ((r0) & 31u)));
    r4 = 0x0u;
L_0030ae44:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030ae84; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0030ae84; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_0030aea0; }
L_0030ae84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030ae44; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030aea0:;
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

// DECOMP_FUNC(0x0030aeb0, 136)
extern "C" u32 __h18_lift_0030aeb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030aeb0");
extern "C" u32 __h18_lift_0030aeb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0030aec4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030af1c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_0030af1c; }
    r0 = __h18_call_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0030af1c; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030af1c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030aec4; }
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

// DECOMP_FUNC(0x0030af38, 156)
extern "C" u32 __h18_lift_0030af38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030af38");
extern "C" u32 __h18_lift_0030af38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
    r7 = 0x1u;
L_0030af5c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030afb8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_0030afb8; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_0030afb8; }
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
L_0030afb8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030af5c; }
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
    return r0;
}

// DECOMP_FUNC(0x0030afd4, 120)
extern "C" u32 __h18_lift_0030afd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030afd4");
extern "C" u32 __h18_lift_0030afd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0030afdc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030b020; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0030b020; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0030b03c; }
L_0030b020:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030afdc; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0030b03c:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030b04c, 132)
extern "C" u32 __h18_lift_0030b04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b04c");
extern "C" u32 __h18_lift_0030b04c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0030b060:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030b0b4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0030b0b4; }
    r1 = r5;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0030b0b4; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030b0b4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030b060; }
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

// DECOMP_FUNC(0x0030b0d0, 132)
extern "C" u32 __h18_lift_0030b0d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b0d0");
extern "C" u32 __h18_lift_0030b0d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0030b0e4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0030b138; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0030b138; }
    r1 = r5;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0030b138; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030b138:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0030b0e4; }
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

// DECOMP_FUNC(0x0030b2fc, 304)
extern "C" u32 __h18_lift_0030b2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030b2fc");
extern "C" u32 __h18_lift_0030b2fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x1u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0030b3b0; }
L_0030b34c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0030b39c; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0030b39c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_0030b39c; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_0030b404; }
L_0030b39c:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030b34c; }
L_0030b3b0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b418; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0030b418; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0030b418; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_0030b418; }
L_0030b404:;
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
L_0030b418:;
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

// DECOMP_FUNC(0x0030bb90, 112)
extern "C" u32 __h18_lift_0030bb90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030bb90");
extern "C" u32 __h18_lift_0030bb90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x4u;
    r3 = (r0) + (0x1fc0u);
L_0030bbac:;
    r2 = (r1) + ((r1 << 4u));
    r0 = _cfg_rd32(r3);
    r2 = (r2) + ((r1 << 6u));
    { u32 _a = (r0 + (r2 << 3u)); u32 _wb = (r0 + (r2 << 3u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_0030bbec; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_0030bbec; }
    _cfg_logic_f((r2) & (0x10u), N, Z);
    if (Z) { goto L_0030bbec; }
    r2 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0030bbec; }
    r12 = _cfg_rd32(r0);
    r12 = (r12) | (0x400000u);
    _cfg_wr32(r0, r12);
L_0030bbec:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0030bbac; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030bd54, 248)
extern "C" u32 __h18_lift_0030bd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030bd54");
extern "C" u32 __h18_lift_0030bd54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r4 = r1;
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r2 = _cfg_rd16((r5 + 0x26u));
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd16((r1 + 0x26u));
    _cfg_wr32((sp + 0xcu), r0);
    r5 = sp;
    r6 = (sp) + (0x8u);
    r0 = r2;
    _cfg_wr32((sp + 0x8u), r1);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    if (Z) { goto L_0030bdbc; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x22u));
    goto L_0030bdc8;
L_0030bdbc:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x24u));
L_0030bdc8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x8u));
    if (Z) { goto L_0030bdec; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x22u));
    /* nop */
    goto L_0030bdf8;
L_0030bdec:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
L_0030bdf8:;
    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0030be44; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_0030be18; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_0030be18:;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_0030be30; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_0030be30:;
    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0030be44; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00249950(r0, r1, r2, r3);
L_0030be44:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_0024f6e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f6e4"); // 0x0024f6e4
extern "C" u32 __h18_call_0027636c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027636c"); // 0x0027636c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
// DECOMP_FUNC(0x0030f558, 148)
extern "C" u32 __h18_lift_0030f558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f558");
extern "C" u32 __h18_lift_0030f558(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = __h18_call_0024f6e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0030f5dc; }
L_0030f570:;
    r0 = r5;
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0030f5dc; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0030f5c8; }
    r0 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030f5ac; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0030f5c8; }
L_0030f5ac:;
    r0 = _cfg_rd16s((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030f5e4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0030f5e4; }
L_0030f5c8:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_0024f6e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0030f570; }
L_0030f5dc:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030f5e4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
// DECOMP_FUNC(0x00311c48, 216)
extern "C" u32 __h18_lift_00311c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00311c48");
extern "C" u32 __h18_lift_00311c48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x7u;
    r7 = 0x0u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    r4 = 0x0u;
    if (Z) { goto L_00311cc4; }
    _cfg_logic_f((r6) & (0x1u), N, Z);
    r0 = 0x0u;
    if (Z) { goto L_00311c94; }
    r1 = _cfg_rd32(r5);
    r0 = 0x1u;
    r4 = (r4) + ((r1 >> 8u));
L_00311c94:;
    r1 = (r6 >> 1u); _cfg_logic_f(r1, N, Z);
    r2 = 0x0u;
    if (Z) { goto L_00311cc0; }
L_00311ca0:;
    r12 = (r5) + ((r0 << 2u));
    r3 = _cfg_rd32((r5 + (r0 << 2u)));
    r12 = _cfg_rd32((r12 + 0x4u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x2u);
    r4 = (r4) + ((r3 >> 8u));
    r2 = (r2) + ((r12 >> 8u));
    if (!Z) { goto L_00311ca0; }
L_00311cc0:;
    r4 = (r4) + (r2);
L_00311cc4:;
    r0 = r8;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!C || Z) { goto L_00311d18; }
L_00311cf0:;
    r3 = _cfg_rd32(r5);
    r0 = (r0) + ((r3 >> 8u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { goto L_00311d08; }
    r7 = (r3) & (0xffu);
    goto L_00311d18;
L_00311d08:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    r5 = (r5) + (0x4u);
    if (!C) { goto L_00311cf0; }
L_00311d18:;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00311d70, 132)
extern "C" u32 __h18_lift_00311d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00311d70");
extern "C" u32 __h18_lift_00311d70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x1u;
    r5 = (((r0) & 0xFFu) >= 32u ? 0u : ((r6) << ((r0) & 31u)));
    r4 = 0x0u;
L_00311d88:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00311dc8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00311dc8; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_00311de4; }
L_00311dc8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00311d88; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00311de4:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00311df4, 160)
extern "C" u32 __h18_lift_00311df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00311df4");
extern "C" u32 __h18_lift_00311df4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_00311e24; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_00311e24; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_00311e24:;
    r4 = 0x0u;
L_00311e28:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00311e78; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00311e78; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_00311e78; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00311e78:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00311e28; }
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

// DECOMP_FUNC(0x00311e94, 156)
extern "C" u32 __h18_lift_00311e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00311e94");
extern "C" u32 __h18_lift_00311e94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
    r7 = 0x3u;
L_00311eb8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00311f14; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00311f14; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_00311f14; }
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
L_00311f14:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00311eb8; }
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
    return r0;
}

// DECOMP_FUNC(0x00311f30, 156)
extern "C" u32 __h18_lift_00311f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00311f30");
extern "C" u32 __h18_lift_00311f30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
    r7 = 0x4u;
L_00311f54:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00311fb0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00311fb0; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_00311fb0; }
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
L_00311fb0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00311f54; }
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
    return r0;
}

// DECOMP_FUNC(0x003121ac, 300)
extern "C" u32 __h18_lift_003121ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003121ac");
extern "C" u32 __h18_lift_003121ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_003121e0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_003121e0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_003121e0:;
    r0 = 0x1u;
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
    if (Z || (N != V)) { goto L_0031226c; }
L_00312214:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00312258; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00312258; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00312258; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_003122b0; }
L_00312258:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00312214; }
L_0031226c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003122c4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003122c4; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_003122c4; }
L_003122b0:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003122c4:;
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

// DECOMP_FUNC(0x003122d8, 304)
extern "C" u32 __h18_lift_003122d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003122d8");
extern "C" u32 __h18_lift_003122d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x3u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031238c; }
L_00312328:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00312378; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00312378; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00312378; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_003123e0; }
L_00312378:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00312328; }
L_0031238c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003123f4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003123f4; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_003123f4; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_003123f4; }
L_003123e0:;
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
L_003123f4:;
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

// DECOMP_FUNC(0x00312408, 304)
extern "C" u32 __h18_lift_00312408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312408");
extern "C" u32 __h18_lift_00312408(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x4u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_003124bc; }
L_00312458:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003124a8; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003124a8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003124a8; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_00312510; }
L_003124a8:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00312458; }
L_003124bc:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312524; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00312524; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00312524; }
    r0 = (r0) + ((r6 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r7, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_00312524; }
L_00312510:;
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
L_00312524:;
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

// DECOMP_FUNC(0x00312c74, 92)
extern "C" u32 __h18_lift_00312c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00312c74");
extern "C" u32 __h18_lift_00312c74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0xdu;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { goto L_00312cb8; }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { r0 = r4; }
L_00312cb8:;
    r0 = (r0) - (0x1u);
    r0 = (r6) + ((r0 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312cd0, 248)
extern "C" u32 __h18_lift_00312cd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00312cd0");
extern "C" u32 __h18_lift_00312cd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00312cfc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00312d1c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00312d54; }
    goto L_00312d3c;
L_00312cfc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0xau;
    /* nop/hint */
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_00312d54;
L_00312d1c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_00312d54;
L_00312d3c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0xcu;
    /* nop/hint */
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r5 = r0;
L_00312d54:;
    r0 = r5;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r12 = r1;
    r0 = r1;
    if (Z || (N != V)) { goto L_00312db8; }
L_00312d8c:;
    r3 = (r4) + ((r0 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    if (!Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00312dac; }
    r12 = (r0) + (0x1u);
    goto L_00312db8;
L_00312dac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00312d8c; }
L_00312db8:;
    r0 = r12;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312edc, 156)
extern "C" u32 __h18_lift_00312edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312edc");
extern "C" u32 __h18_lift_00312edc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0 >> 1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    r6 = sp;
    if (!Z && (N == V)) { r2 = (r5) + (0x2u); }
    if (Z || (N != V)) { goto L_00312f54; }
L_00312f28:;
    r3 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00312f44; }
    r12 = _cfg_rd16(r5);
    r3 = (r6) + ((r1 << 1u));
    r1 = (r1) + (0x1u);
    _cfg_wr16(r3, r12);
L_00312f44:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x4u);
    r5 = (r5) + (0x4u);
    if (!Z) { goto L_00312f28; }
L_00312f54:;
    r0 = (r1) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031822c, 160)
extern "C" u32 __h18_lift_0031822c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031822c");
extern "C" u32 __h18_lift_0031822c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_0031825c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031825c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031825c:;
    r4 = 0x0u;
L_00318260:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_003182b0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003182b0; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003182b0; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003182b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00318260; }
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

// DECOMP_FUNC(0x003182cc, 152)
extern "C" u32 __h18_lift_003182cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003182cc");
extern "C" u32 __h18_lift_003182cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r5 = (((r0) & 0xFFu) >= 32u ? 0u : ((r1) << ((r0) & 31u)));
    r4 = 0x0u;
L_003182f0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00318338; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_00318338; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_00318354; }
L_00318338:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003182f0; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00318354:;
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

// DECOMP_FUNC(0x00318364, 152)
extern "C" u32 __h18_lift_00318364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00318364");
extern "C" u32 __h18_lift_00318364(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
L_00318384:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_003183e0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_003183e0; }
    r1 = r6;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003183e0; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003183e0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00318384; }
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

// DECOMP_FUNC(0x003183fc, 152)
extern "C" u32 __h18_lift_003183fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003183fc");
extern "C" u32 __h18_lift_003183fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
L_0031841c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_00318478; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00318478; }
    r1 = r6;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00318478; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00318478:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031841c; }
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

// DECOMP_FUNC(0x003184f8, 300)
extern "C" u32 __h18_lift_003184f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003184f8");
extern "C" u32 __h18_lift_003184f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_0031852c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031852c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031852c:;
    r0 = 0x1u;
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
    if (Z || (N != V)) { goto L_003185b8; }
L_00318560:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_003185a4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003185a4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003185a4; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003185fc; }
L_003185a4:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00318560; }
L_003185b8:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00318610; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00318610; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00318610; }
L_003185fc:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00318610:;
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

// DECOMP_FUNC(0x0031b8ac, 80)
extern "C" u32 __h18_lift_0031b8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031b8ac");
extern "C" u32 __h18_lift_0031b8ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!C || Z) { goto L_0031b8f8; }
L_0031b8c8:;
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
    r4 = (r4) + (0xcu);
    if (C && !Z) { goto L_0031b8c8; }
L_0031b8f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031c0d0, 200)
extern "C" u32 engine_func_0031c0d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = r4;
    r0 = func_00244f38(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = func_00244f38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0031c114; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0031c124; }
    goto L_0031c170;
L_0031c114:;
    /* nop */
    if (Z || (N != V)) { goto L_0031c170; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031c150; }
L_0031c124:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r4;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r5;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0031c190;
L_0031c150:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r4;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = r5;
    goto L_0031c18c;
L_0031c170:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r5;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = r4;
L_0031c18c:;
    r0 = ui_func_00249da4(r0, r1, r2, r3);
L_0031c190:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031c8a0, 152)
extern "C" u32 __h18_lift_0031c8a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031c8a0");
extern "C" u32 __h18_lift_0031c8a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = 0x1u;
    r5 = (((r0) & 0xFFu) >= 32u ? 0u : ((r7) << ((r0) & 31u)));
    r4 = 0x0u;
L_0031c8c4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0031c90c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_0031c90c; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_0031c928; }
L_0031c90c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031c8c4; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0031c928:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031c938, 184)
extern "C" u32 __h18_lift_0031c938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031c938");
extern "C" u32 __h18_lift_0031c938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0031c974; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031c974; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031c974:;
    r4 = 0x0u;
L_0031c978:;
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
    if (Z) { goto L_0031c9d4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_0031c9d4; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_0031c9d4; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031c9d4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031c978; }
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

// DECOMP_FUNC(0x0031c9f0, 248)
extern "C" u32 __h18_lift_0031c9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031c9f0");
extern "C" u32 __h18_lift_0031c9f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z || (N != V)) { goto L_0031ca7c; }
L_0031ca20:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0031ca64; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031ca64; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_0031ca64; }
    r0 = __h18_call_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0031cac0; }
L_0031ca64:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031ca20; }
L_0031ca7c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cad4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031cad4; }
    r0 = __h18_call_00247170(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031cad4; }
L_0031cac0:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031cad4:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031cae8, 336)
extern "C" u32 __h18_lift_0031cae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031cae8");
extern "C" u32 __h18_lift_0031cae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0031cb28; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_0031cb28; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_0031cb28:;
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
    if (Z || (N != V)) { goto L_0031cbc0; }
L_0031cb5c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r1);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_0031cbac; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0031cbac; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r0 = _cfg_rd16((r1 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_0031cbac; }
    r0 = (r1) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_0031cc10; }
L_0031cbac:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0031cb5c; }
L_0031cbc0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cc24; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031cc24; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0031cc24; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_0031cc24; }
L_0031cc10:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0031cc24:;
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

// DECOMP_FUNC(0x00337980, 436)
extern "C" u32 script_vm_func_00337980(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (~(0x0u));
    r8 = 0x1u;
    r7 = 0x0u;
    _cfg_wr8(r1, r8);
    _cfg_wr16((r1 + 0x8u), r0);
    _cfg_wr16((r1 + 0x2u), r7);
    _cfg_wr16((r1 + 0x4u), r0);
    _cfg_wr16((r1 + 0x6u), r0);
    _cfg_wr8((r1 + 0xd4u), r7);
    r0 = _cfg_rd16((r2 + 0x2au));
    r6 = r1;
    r4 = 0x0u;
    _cfg_wr16((r1 + 0xd6u), r0);
    r0 = _cfg_rd16((r2 + 0x1cu));
    r9 = 0xfc00u;
    _cfg_wr16((r1 + 0xd8u), r0);
    r0 = _cfg_rd16((r2 + 0x2cu));
    _cfg_wr16((r1 + 0xdau), r0);
    r0 = _cfg_rd16((r2 + 0x1eu));
    _cfg_wr16((r6 + 0xdcu), r0);
    r0 = _cfg_rd16((r2 + 0x20u));
    _cfg_wr16((r6 + 0xdeu), r0);
    r0 = _cfg_rd16((r2 + 0x22u));
    _cfg_wr16((r6 + 0xe0u), r0);
    r0 = _cfg_rd16((r2 + 0x24u));
    _cfg_wr16((r6 + 0xe2u), r0);
    r0 = _cfg_rd16((r2 + 0x26u));
    _cfg_wr16((r6 + 0xe4u), r0);
    r0 = _cfg_rd16((r2 + 0x28u));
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
    r0 = _cfg_rd16((r2 + 0x72u));
    _cfg_wr16((r6 + 0xfau), r0);
    _cfg_wr16((r6 + 0xfcu), r7);
    _cfg_wr16((r6 + 0xfeu), r7);
    r1 = _cfg_rd8((r2 + 0x76u));
    r0 = 0x100u;
    _cfg_wr16((r0 + r6), r1);
    _cfg_wr32((r6 + 0x184u), r7);
    _cfg_wr32((r6 + 0x14cu), r7);
    _cfg_wr32((r6 + 0x150u), r7);
    _cfg_wr32((r6 + 0x154u), r7);
    _cfg_wr32((r6 + 0x158u), r7);
    _cfg_wr32((r6 + 0x15cu), r7);
    _cfg_wr32((r6 + 0x160u), r7);
    _cfg_wr32((r6 + 0x164u), r7);
    _cfg_wr32((r6 + 0x168u), r7);
    _cfg_wr32((r6 + 0x16cu), r7);
    _cfg_wr32((r6 + 0x170u), r7);
    _cfg_wr32((r6 + 0x174u), r7);
    _cfg_wr32((r6 + 0x178u), r7);
    _cfg_wr32((r6 + 0x17cu), r7);
    _cfg_wr32((r6 + 0x180u), r7);
L_00337a7c:;
    r0 = (r4) & (0xffu);
    r0 = script_vm_func_00258040(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r5 = (r1) + (0x100u);
    r0 = (r0) & ~(0xfc00u);
    r1 = _cfg_rd16((r5 + 0x2u));
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r0 = (r4) & (0xffu);
    r0 = script_vm_func_00258074(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = (r9) & ((r0 << 10u));
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r0 = (r4) & (0xffu);
    r0 = script_vm_func_00258040(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) & ~(0xfc00u);
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    r0 = (r4) & (0xffu);
    r0 = script_vm_func_00258074(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r9) & ((r0 << 10u));
    r4 = (r4) + (0x1u);
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r4, 0x12u, N, Z, C, V);
    _cfg_wr16((r5 + 0x26u), r0);
    if (N != V) { goto L_00337a7c; }
    r0 = 0x64u;
    _cfg_wr8((r6 + 0x14au), r0);
    r0 = script_vm_func_00247344(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r8); }
    if (Z) { goto L_00337b30; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r7); }
    if (Z) { goto L_00337b30; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr8((r6 + 0x14bu), r0); }
L_00337b30:;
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

// DECOMP_FUNC(0x00337c68, 304)
extern "C" u32 __h18_lift_00337c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00337c68");
extern "C" u32 __h18_lift_00337c68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = (r0) + (0x4400u);
    r8 = (r8) + (0x54u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00337d94; }
    r7 = (r5) + (0x4400u);
    r7 = (r7) + (0x58u);
    r9 = 0x0u;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00337d14; }
L_00337ca0:;
    r0 = (r5) + ((r4 << 2u));
    r6 = (r0) + (0x2000u);
    r3 = _cfg_rd32((r6 + 0x134u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00337d04; }
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r3 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0))); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_00337d04; }
L_00337cd0:;
    r2 = (r5) + ((r0 << 1u));
    r2 = (r2) + (0x2100u);
    r12 = _cfg_rd16s((r2 + 0xdcu));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16s((r2 + 0xdeu)); }
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_00337d04; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00337cd0; }
    r0 = r3;
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x134u), r9);
L_00337d04:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00337ca0; }
    _cfg_wr32(r7, r9);
L_00337d14:;
    r2 = _cfg_rd32(r8);
    r0 = (r5) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r3 = 0x50u;
    r4 = (r2) + ((r2 << 2u));
    r12 = _cfg_rd32(r0);
    r2 = (r4) + ((r2 << 6u));
    r1 = 0x60u;
    r2 = (r3) + ((r2 << 2u));
    r5 = (r5) + (0x1fc0u);
    _cfg_wr32((r12 + r2), r9);
    r4 = _cfg_rd32(r8);
    r6 = _cfg_rd32(r0);
    r5 = _cfg_rd32(r5);
    r3 = 0x0u;
    r7 = (r4) + ((r4 << 2u));
    r4 = (r7) + ((r4 << 6u));
    r12 = r3;
    r4 = (r1) + ((r4 << 2u));
    r2 = (~(0x0u));
    r4 = _cfg_rd16s((r6 + r4));
    r6 = (r4) + ((r4 << 4u));
    r4 = (r6) + ((r4 << 6u));
    r4 = (r5) + ((r4 << 3u));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r0);
    r12 = (r3) + ((r3 << 2u));
    r3 = (r12) + ((r3 << 6u));
    r1 = (r1) + ((r3 << 2u));
    _cfg_wr16((r0 + r1), r2);
    _cfg_wr32(r8, r2);
L_00337d94:;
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

// DECOMP_FUNC(0x00337dd4, 128)
extern "C" u32 __h18_lift_00337dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337dd4");
extern "C" u32 __h18_lift_00337dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x2000u);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x244u));
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00337e3c; }
    r1 = 0x1u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00337e4c; }
L_00337e18:;
    r2 = ((r0 << 3u)) - (r0);
    r2 = (r2) + ((r0 << 5u));
    r2 = (r5) + ((r2 << 2u));
    r3 = _cfg_rd16s(r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r2 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r3, r6, N, Z, C, V); }
    if (!Z) { goto L_00337e40; }
    r0 = r2;
L_00337e3c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00337e40:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_00337e18; }
L_00337e4c:;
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

// DECOMP_FUNC(0x00337f30, 668)
extern "C" u32 __h18_lift_00337f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00337f30");
extern "C" u32 __h18_lift_00337f30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    r3 = _cfg_rd16((r7 + 0x46u));
    r2 = 0x8u;
    r1 = (~(0x0u));
    _cfg_wr16((r6 + 0x2u), r3);
    _cfg_wr8(r6, r2);
    _cfg_wr16((r6 + 0x8u), r1);
    _cfg_wr16((r6 + 0x4u), r1);
    r8 = 0x0u;
    _cfg_wr16((r6 + 0x6u), r1);
    _cfg_wr8((r6 + 0xd4u), r8);
    r2 = _cfg_rd16((r7 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r6) + (0x100u);
    _cfg_wr16((r6 + 0xd6u), r2);
    r0 = _cfg_rd16((r7 + 0xeu));
    r9 = 0xfc00u;
    r4 = r8;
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
    r0 = _cfg_rd8((r7 + 0x48u));
    _cfg_wr16(r1, r0);
    if (Z) { goto L_003380b4; }
    r7 = (r7) + (0x600u);
    r0 = _cfg_rd16((r7 + 0x4u));
    _cfg_wr16((r6 + 0x4u), r0);
    r0 = _cfg_rd16((r7 + 0x6u));
    _cfg_wr16((r6 + 0x6u), r0);
L_00338010:;
    r0 = (r4) & (0xffu);
    r0 = __h18_call_003c8760(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r5 = (r1) + (0x100u);
    r0 = (r0) & ~(0xfc00u);
    r1 = _cfg_rd16((r5 + 0x2u));
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r0 = (r4) & (0xffu);
    r0 = __h18_call_003c8854(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = (r9) & ((r0 << 10u));
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r0 = (r4) & (0xffu);
    r0 = __h18_call_003c8760(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) & ~(0xfc00u);
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    r0 = (r4) & (0xffu);
    r0 = __h18_call_003c8854(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r9) & ((r0 << 10u));
    r4 = (r4) + (0x1u);
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    (void)_cfg_sub_f(r4, 0x12u, N, Z, C, V);
    _cfg_wr16((r5 + 0x26u), r0);
    if (N != V) { goto L_00338010; }
    r1 = _cfg_rd16((r7 + 0x6u));
    r0 = _cfg_rd16s((r7 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 << 2u);
    r0 = (r0 >> 24u);
    _cfg_wr8((r6 + 0x14au), r0);
    goto L_00338184;
L_003380b4:;
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00258020(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r5 = (r1) + (0x100u);
    r0 = (r0) & ~(0xfc00u);
    r1 = _cfg_rd16((r5 + 0x2u));
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = (r9) & ((r0 << 10u));
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x2u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00258020(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) & ~(0xfc00u);
    r1 = (r1) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd16((r5 + 0x26u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x12u, N, Z, C, V);
    r1 = (r0) & ~(0xfc00u);
    r0 = (r9) & ((r2 << 10u));
    r0 = (r0) | (r1);
    _cfg_wr16((r5 + 0x26u), r0);
    if (N != V) { goto L_003380b4; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x33u));
    _cfg_wr8((r6 + 0x14au), r1);
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00338180; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r6 + 0x14bu), r8); }
    if (Z) { goto L_00338184; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_00338184; }
L_00338180:;
    _cfg_wr8((r6 + 0x14bu), r0);
L_00338184:;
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
    _cfg_wr16((r6 + 0xfcu), r8);
    _cfg_wr16((r6 + 0xfeu), r8);
    _cfg_wr32((r6 + 0x184u), r8);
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

// DECOMP_FUNC(0x003384ac, 112)
extern "C" u32 __h18_lift_003384ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003384ac");
extern "C" u32 __h18_lift_003384ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x24cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338504; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00338514; }
L_003384ec:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r5) + ((r2 << 2u));
    r3 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00338508; }
    r0 = r2;
L_00338504:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00338508:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003384ec; }
L_00338514:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003385d8, 96)
extern "C" u32 camp_func_003385d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x244u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338634; }
    r1 = 0x0u;
    r0 = Tbb_GetSubTable(r0, r1, r2, r3);
    r6 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) - (0xfu);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (C) { goto L_00338630; }
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r6;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = ((r4 << 3u)) - (r4); }
    if (Z || (N != V)) { r0 = (r5) + ((r0 << 2u)); }
    if (Z || (N != V)) { goto L_00338634; }
L_00338630:;
    r0 = r5;
L_00338634:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00338e10, 92)
extern "C" u32 __h18_lift_00338e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00338e10");
extern "C" u32 __h18_lift_00338e10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x1fc0u;
    r3 = (r1) + ((r1 << 4u));
    r2 = _cfg_rd32((r2 + r0));
    r1 = (r3) + ((r1 << 6u));
    r12 = 0x8u;
    r1 = (r12) + ((r1 << 3u));
    r1 = _cfg_rd16s((r2 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00338e68; }
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r3 = (r1) + ((r1 << 2u));
    r2 = _cfg_rd32(r0);
    r1 = (r3) + ((r1 << 6u));
    r0 = 0x5u;
    r2 = (r2) + ((r1 << 2u));
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = 0x8u;
    r0 = r1;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
L_00338e68:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003399ec, 112)
extern "C" u32 __h18_lift_003399ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003399ec");
extern "C" u32 __h18_lift_003399ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd32((r0 + 0x244u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00339a44; }
    r1 = 0x2u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00339a54; }
L_00339a2c:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r5) + ((r2 << 2u));
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00339a48; }
    r0 = r2;
L_00339a44:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00339a48:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00339a2c; }
L_00339a54:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c23e4"); // 0x002c23e4
// DECOMP_FUNC(0x0033b6e8, 292)
extern "C" u32 __h18_lift_0033b6e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033b6e8");
extern "C" u32 __h18_lift_0033b6e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r0) + (0x1fc0u);
    _cfg_wr32(sp, r2);
L_0033b6f4:;
    r2 = (r0) + ((r1 << 1u));
    r5 = (r2) + (0x2f00u);
    r2 = _cfg_rd16s((r5 + 0x6u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033b7c4; }
    r2 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (N == V) { goto L_0033b7c4; }
L_0033b714:;
    r3 = (r0) + ((r2 << 1u));
    r7 = (r3) + (0x2f00u);
    r4 = _cfg_rd16s((r7 + 0x6u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033b7b8; }
    r3 = _cfg_rd16s((r5 + 0x6u));
    r12 = _cfg_rd32(sp);
    r8 = (r4) + ((r4 << 4u));
    r9 = (r8) + ((r4 << 6u));
    r8 = (r3) + ((r3 << 4u));
    r8 = (r8) + ((r3 << 6u));
    r12 = _cfg_rd32(r12);
    r6 = 0xccu;
    r10 = (r6) + ((r8 << 3u));
    r6 = (r6) + ((r9 << 3u));
    r10 = (r10) + (r12);
    r6 = (r6) + (r12);
    r11 = (r10) + (0x100u);
    lr = 0x188u;
    r10 = _cfg_rd16((r10 + 0xf6u));
    r11 = _cfg_rd16((r11 + 0x88u));
    lr = _cfg_rd16((lr + r6));
    r6 = _cfg_rd16((r6 + 0xf6u));
    r10 = (r10) + (r11);
    r11 = (r6) + (lr);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r10)));
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r11)));
    (void)_cfg_sub_f(r6, r10, N, Z, C, V);
    if (N == V) { goto L_0033b794; }
L_0033b788:;
    _cfg_wr16((r5 + 0x6u), r4);
    _cfg_wr16((r7 + 0x6u), r3);
    goto L_0033b7b8;
L_0033b794:;
    /* nop/hint */
    if (!Z) { goto L_0033b7b8; }
    r6 = 0x8u;
    r8 = (r6) + ((r8 << 3u));
    r6 = (r6) + ((r9 << 3u));
    r8 = _cfg_rd16s((r12 + r8));
    r12 = _cfg_rd16s((r12 + r6));
    (void)_cfg_sub_f(r8, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033b788; }
L_0033b7b8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0033b714; }
L_0033b7c4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (N != V) { goto L_0033b6f4; }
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
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xdcu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r0 = (r0) - (0xdcu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xdcu);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = r0;
    r0 = (r0) - (0x400u);
    r0 = (r0) - (0xdcu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0033c0c4, 560)
extern "C" u32 __h18_lift_0033c0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c0c4");
extern "C" u32 __h18_lift_0033c0c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x24u);
    r8 = r0;
    r9 = r2;
    if (N != V) { goto L_0033c2cc; }
    r0 = (r8) + ((r1 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = (r0) & (0x1fu);
    r6 = r0;
    r0 = __h18_call_0033c398(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = (r0) + (0x1u);
    r4 = r5;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0033c10c:;
    r1 = _cfg_rd8((r7 + r5));
    r1 = (r1) + (r4);
    r4 = (r1) & (0xffu);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C && !Z) { goto L_0033c130; }
    r1 = (r5) + (0x1u);
    r5 = (r1) & (0xffu);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (!C) { goto L_0033c10c; }
L_0033c130:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c15c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033c2d8; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { r0 = (r6) + (0x1u); }
    if (Z) { goto L_0033c168; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (Z) { r0 = (r6) + (0x2u); }
    if (Z) { goto L_0033c168; }
    goto L_0033c16c;
L_0033c15c:;
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (C) { r0 = (r6) - (0x2u); }
    if (!C) { goto L_0033c16c; }
L_0033c168:;
    r6 = (r0) & (0xffu);
L_0033c16c:;
    r0 = 0x5u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x1u); }
    if (!Z) { r6 = (r0) & (0xffu); }
    r0 = _cfg_rd32(r8);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r8 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r9;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x4eu));
    r5 = 0x0u;
    r4 = 0x1u;
    _cfg_wr16((sp + 0x10u), r1);
    r1 = _cfg_rd16((r0 + 0x52u));
    r7 = sp;
    _cfg_wr16((sp + 0x12u), r1);
    r1 = _cfg_rd16((r0 + 0x56u));
    _cfg_wr16((sp + 0x14u), r1);
    r1 = _cfg_rd16((r0 + 0x5au));
    _cfg_wr16((sp + 0x16u), r1);
    r1 = _cfg_rd16((r0 + 0x5eu));
    _cfg_wr16((sp + 0x18u), r1);
    r1 = _cfg_rd16((r0 + 0x62u));
    _cfg_wr16((sp + 0x1au), r1);
    r1 = _cfg_rd16((r0 + 0x66u));
    _cfg_wr16((sp + 0x1cu), r1);
    r0 = _cfg_rd16((r0 + 0x6au));
    _cfg_wr16((sp + 0x1eu), r0);
L_0033c1f4:;
    r0 = r4;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0033c240; }
    r0 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16(r1); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_0033c240; }
L_0033c220:;
    r2 = (r7) + ((r0 << 1u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0033c240; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0033c220; }
    r5 = (r5) + (0x1u);
L_0033c240:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x1f4u, N, Z, C, V);
    if (!C || Z) { goto L_0033c1f4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c2cc; }
    r0 = (r5) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x1u;
L_0033c26c:;
    r0 = r4;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0033c2bc; }
    r0 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16(r2); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_0033c2bc; }
L_0033c298:;
    r3 = (r7) + ((r0 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { goto L_0033c2bc; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0033c298; }
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033c2e8; }
L_0033c2bc:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x1f4u, N, Z, C, V);
    if (!C || Z) { goto L_0033c26c; }
L_0033c2cc:;
    sp = (sp) + (0x24u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_0033c2d8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) - (0x1u); }
    if (!Z) { goto L_0033c168; }
    goto L_0033c16c;
L_0033c2e8:;
    sp = (sp) + (0x24u);
    r0 = ((r1) & 0xFFFFu);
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

// DECOMP_FUNC(0x0033c308, 144)
extern "C" u32 __h18_lift_0033c308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c308");
extern "C" u32 __h18_lift_0033c308(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = 0x0u;
    sp = (sp) - (0xcu);
    r5 = r0;
    r4 = r0;
    r7 = sp;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
L_0033c32c:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c358; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0033c358; }
    r0 = (r5) + (0x1u);
    _cfg_wr8((r7 + r5), r4);
    r5 = (r0) & (0xffu);
L_0033c358:;
    r0 = (r4) + (0x1u);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033c32c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_0033c390; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!C || Z) { r0 = _cfg_rd8s(sp); }
    if (!C || Z) { goto L_0033c390; }
    r0 = (r5) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r7 + r0));
L_0033c390:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033c69c, 340)
extern "C" u32 script_vm_func_0033c69c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32(r0);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c6c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0033c7bc; }
    goto L_0033c758;
L_0033c6c4:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0033c6e4; }
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x72u));
    /* nop */
    goto L_0033c6f0;
L_0033c6e4:;
    /* nop */
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
L_0033c6f0:;
    r0 = 0x1u;
    r2 = 0x0u;
    r3 = 0x5u;
    r12 = r0;
L_0033c700:;
    _cfg_logic_f((r1) & (((r0 >= 32u) ? 0u : (r12 << (r0 & 31u)))), N, Z);
    r0 = (r0) + (0x1u);
    if (!Z) { r5 = (r5) + (0x1u); }
    _cfg_logic_f((r1) & (((r0 >= 32u) ? 0u : (r12 << (r0 & 31u)))), N, Z);
    if (!Z) { r2 = (r2) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_0033c700; }
    r1 = (r5) + (r2);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033c7bc; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r0);
    if (N != V) { goto L_0033c7bc; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x1u);
    r0 = ui_func_002c615c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r6);
    goto L_0033c7bc;
L_0033c758:;
    r0 = (r4) + (0x10u);
    r1 = (r4) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r2) + (r12);
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 12u)) >= 32u ? 31u : (_cfg_asr32(r0, 12u)));
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x2cu);
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 12u)) >= 32u ? 31u : (_cfg_asr32(r1, 12u)));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033c7bc; }
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = r4;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    r0 = camp_func_0023e590(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32(r4, r6);
L_0033c7bc:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c7dc; }
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    _cfg_wr32((r4 + 0x50u), r0);
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0x48u), r6); }
L_0033c7dc:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033fb24, 576)
extern "C" u32 __h18_lift_0033fb24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033fb24");
extern "C" u32 __h18_lift_0033fb24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!Z) { r4 = 0x8u; }
    r11 = r2;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r7 = _cfg_rd32((sp + 0x28u));
    r10 = r3;
    if (!Z) { r4 = (r4) | (0x10u); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x20u); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r8 = r0;
    if (Z) { goto L_0033fb60; }
    r4 = (r4) | (0x38u);
L_0033fb60:;
    _cfg_logic_f((r4) & (0x8u), N, Z);
    r6 = 0x0u;
    if (Z) { goto L_0033fc0c; }
    r9 = r1;
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0x7u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_add_f(r9, 0x7u, N, Z, C, V);
    if (Z) { goto L_0033fbd0; }
    (void)_cfg_add_f(r9, 0x6u, N, Z, C, V);
    if (Z) { goto L_0033fbc4; }
    (void)_cfg_add_f(r9, 0x5u, N, Z, C, V);
    if (Z) { goto L_0033fbb8; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fbdc; }
    r0 = 0x7u;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N == V) { goto L_0033fc0c; }
    goto L_0033fbf8;
L_0033fbb8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fc0c; }
    goto L_0033fbf8;
L_0033fbc4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0033fc0c; }
    goto L_0033fbf8;
L_0033fbd0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033fbf8; }
    goto L_0033fc0c;
L_0033fbdc:;
    /* nop */
    if (N == V) { goto L_0033fbf8; }
    r0 = 0x7u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_0033fc0c; }
L_0033fbf8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fc08; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fc0c; }
L_0033fc08:;
    r6 = 0x8u;
L_0033fc0c:;
    _cfg_logic_f((r4) & (0x10u), N, Z);
    if (Z) { goto L_0033fcb0; }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0xau;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_add_f(r11, 0x7u, N, Z, C, V);
    if (Z) { goto L_0033fc74; }
    (void)_cfg_add_f(r11, 0x6u, N, Z, C, V);
    if (Z) { goto L_0033fc68; }
    (void)_cfg_add_f(r11, 0x5u, N, Z, C, V);
    if (Z) { goto L_0033fc5c; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fc80; }
    r0 = 0xau;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N == V) { goto L_0033fcb0; }
    goto L_0033fc9c;
L_0033fc5c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fcb0; }
    goto L_0033fc9c;
L_0033fc68:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0033fcb0; }
    goto L_0033fc9c;
L_0033fc74:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033fc9c; }
    goto L_0033fcb0;
L_0033fc80:;
    /* nop */
    if (N == V) { goto L_0033fc9c; }
    r0 = 0xau;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_0033fcb0; }
L_0033fc9c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fcac; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fcb0; }
L_0033fcac:;
    r6 = (r6) | (0x10u);
L_0033fcb0:;
    _cfg_logic_f((r4) & (0x20u), N, Z);
    if (Z) { goto L_0033fd54; }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0xbu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_add_f(r10, 0x7u, N, Z, C, V);
    if (Z) { goto L_0033fd18; }
    (void)_cfg_add_f(r10, 0x6u, N, Z, C, V);
    if (Z) { goto L_0033fd0c; }
    (void)_cfg_add_f(r10, 0x5u, N, Z, C, V);
    if (Z) { goto L_0033fd00; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fd24; }
    r0 = 0xbu;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { goto L_0033fd54; }
    goto L_0033fd40;
L_0033fd00:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fd54; }
    goto L_0033fd40;
L_0033fd0c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0033fd54; }
    goto L_0033fd40;
L_0033fd18:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033fd40; }
    goto L_0033fd54;
L_0033fd24:;
    /* nop */
    if (N == V) { goto L_0033fd40; }
    r0 = 0xbu;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { goto L_0033fd54; }
L_0033fd40:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fd50; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fd54; }
L_0033fd50:;
    r6 = (r6) | (0x20u);
L_0033fd54:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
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

// DECOMP_FUNC(0x003406d8, 100)
extern "C" u32 __h18_lift_003406d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003406d8");
extern "C" u32 __h18_lift_003406d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
L_003406f0:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340728; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
L_00340728:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003406f0; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x0034073c, 84)
extern "C" u32 __h18_lift_0034073c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034073c");
extern "C" u32 __h18_lift_0034073c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
L_00340754:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034077c; }
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
L_0034077c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00340754; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x00348c74, 228)
extern "C" u32 engine_func_00348c74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r7 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd8((r7 + 0x200u));
    r7 = (r7 + 0x200u);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00348d54; }
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { goto L_00348d50; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r8 = 0x0u;
    if (Z) { goto L_00348d34; }
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r4 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd8((r4 + 0x200u));
    r4 = (r4 + 0x200u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00348d34; }
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r0 = _cfg_rd16((r0 + 0x40u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r0 = _cfg_rd8(r4);
    r0 = (r0) & ~(0x6u);
    if (!Z) { _cfg_wr8(r4, r0); }
    if (!Z) { goto L_00348d34; }
    r0 = (r0) & ~(0x40u);
    _cfg_wr8(r4, r0);
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r4 = 0x500u;
    r9 = 0x1u;
    _cfg_wr16((r0 + 0x40u), r8);
L_00348cf8:;
    r6 = 0x0u;
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r5 = r0;
    r1 = r6;
    r0 = r4;
    r0 = script_vm_func_0023df18(r0, r1, r2, r3);
    r1 = (r4) & (0x7u);
    r0 = (((r4 >> 3u)) >= 32u ? 0u : ((r0) >> (((r4 >> 3u)) & 31u)));
    r1 = (~(((r1 >= 32u) ? 0u : (r9 << (r1 & 31u)))));
    r2 = _cfg_rd8((r5 + r0));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x520u, N, Z, C, V);
    r1 = (r1) & (r2);
    _cfg_wr8((r5 + r0), r1);
    if (!C) { goto L_00348cf8; }
L_00348d34:;
    r2 = _cfg_rd8((r7 + 0x2u));
    r0 = _cfg_rd8(r7);
    _cfg_wr8((r7 + 0x1u), r8);
    r2 = (r2) & ~(0x5u);
    r0 = (r0) & ~(0xe3u);
    _cfg_wr8((r7 + 0x2u), r2);
    _cfg_wr8(r7, r0);
L_00348d50:;
    r0 = 0x1u;
L_00348d54:;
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

// DECOMP_FUNC(0x00348d84, 80)
extern "C" u32 script_vm_func_00348d84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = 0x64u;
L_00348d90:;
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00348dc0; }
    r5 = ((r4) & 0xFFFFu);
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x200u));
    r0 = (r0) & (0x8u);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r6 = (r6) + (0x1u); }
L_00348dc0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_00348d90; }
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00349068, 120)
extern "C" u32 script_vm_func_00349068(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = func_002bbd40(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r5 = 0x0u;
    r7 = (r0) + (0x25cu);
    r4 = r5;
L_00349084:;
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003490c4; }
    r1 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_003490c4; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003490c4; }
    r0 = ((r4) & 0xFFFFu);
    r0 = script_vm_func_00240b9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
L_003490c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (N != V) { goto L_00349084; }
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8(r7, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003490e0, 232)
extern "C" u32 __h18_lift_003490e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003490e0");
extern "C" u32 __h18_lift_003490e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r7 = 0x0u;
    r11 = (r0) + (0x1000u);
    _cfg_wr32(sp, r1);
L_00349100:;
    r4 = ((r7) & 0xFFFFu);
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd8((r0 + 0x200u));
    r0 = (r0) & (0x2u);
    r0 = (r0 >> 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003491b4; }
    r0 = ((r7) & 0xFFFFu);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_003491b4; }
    r0 = _cfg_rd8((r6 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003491b4; }
L_00349140:;
    r5 = (r6) + ((r4 << 3u));
    r0 = (r5) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r0 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (!Z) { goto L_003491a8; }
    r0 = r8;
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((r5 + 0x170u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!C || Z) { goto L_003491a8; }
    r10 = ((r7) & 0xFFFFu);
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r10 << 2u));
    r1 = _cfg_rd8((r0 + 0x202u));
    r1 = (r1) | (0x2u);
    _cfg_wr8((r0 + 0x202u), r1);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((r5 + 0x170u));
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    if (!C || Z) { _cfg_wr16((r11 + 0x62u), r0); }
    if (C && !Z) { _cfg_wr16((r11 + 0x60u), r0); }
L_003491a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00349140; }
L_003491b4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x190u, N, Z, C, V);
    if (N != V) { goto L_00349100; }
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

extern "C" u32 __h18_call_0023e4d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023e4d4"); // 0x0023e4d4
// DECOMP_FUNC(0x0034bec0, 128)
extern "C" u32 __h18_lift_0034bec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034bec0");
extern "C" u32 __h18_lift_0034bec0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x1u;
    r4 = 0x0u;
    r8 = r7;
    r9 = 0x40u;
    r10 = 0x2u;
L_0034bedc:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r4) + ((r4 << 4u));
    r6 = (r9) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + r6));
    r0 = __h18_call_0023e4d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_0034bf2c; }
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + r6));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x3cu), r8);
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + r6));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x40u), r8);
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + r6));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x38u), r10);
L_0034bf2c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0034bedc; }
    r0 = r7;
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


// DECOMP_FUNC(0x0034c9f4, 196)
extern "C" u32 __h18_lift_0034c9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034c9f4");
extern "C" u32 __h18_lift_0034c9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    sp = (sp) - (0x10u);
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cab0; }
    s[0] = _cfg_rd32((r4 + 0x30u));
    r1 = sp;
    r0 = __h18_call_0023adc4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[2] = _cfg_rd32((r4 + 0x38u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[2] = _cfg_rd32((r4 + 0x3cu));
    s[1] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x8u), s[1]);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0034cab0; }
L_0034ca70:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = (sp) + (0x4u);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    r0 = (r0) + (0x4cu);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x2cu), s[2]);
    r2 = _cfg_rd32((r0 + 0x3cu));
    r2 = (r2) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r2);
    if (N != V) { goto L_0034ca70; }
L_0034cab0:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0034d67c, 212)
extern "C" u32 __h18_lift_0034d67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034d67c");
extern "C" u32 __h18_lift_0034d67c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1008];
    _cfg_zero_sp(sp_buf, 1008u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1008));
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
    r5 = r0;
    sp = (sp) - (0x36cu);
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = r1;
    _cfg_wr32((r5 + 0x30u), s[0]);
    r1 = (sp) + (0x358u);
    r0 = __h18_call_0023abd4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d73c; }
    r4 = 0x0u;
    r6 = (sp) + (0x2b0u);
    r7 = (sp) + (0x208u);
L_0034d6b4:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r12 = (sp) + (0x358u);
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = (r0) + (0x4cu);
    r12 = (r0) + (0x30u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = (sp) + (0x208u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((sp + 0x210u), r6);
    _cfg_wr32((sp + 0x2dcu), r0);
    r0 = sp;
    r0 = __h18_call_00310914(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = sp;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((sp + 0x2bcu), r7);
    _cfg_wr32((sp + 0x234u), r0);
    r0 = (sp) + (0x2b4u);
    r0 = __h18_call_00323804(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0034d6b4; }
L_0034d73c:;
    sp = (sp) + (0x36cu);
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
    r1 = (r1) + (0x24u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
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

// DECOMP_FUNC(0x00350844, 544)
extern "C" u32 __h18_lift_00350844(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350844");
extern "C" u32 __h18_lift_00350844(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r1 = (sp) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a4e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r7 = (r4) + (0x400u);
    r7 = (r7) + (0x84u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = (r4) + (0x550u);
    if (!Z) { r5 = 0x0u; }
    if (C && !Z) { r9 = 0x0u; }
    if (C && !Z) { r8 = 0x7u; }
    if (Z) { goto L_00350a5c; }
    if (!C || Z) { goto L_003508d8; }
L_00350888:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = r5;
    r2 = (sp) + (0x8u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003f6b44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003508e8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035095c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003509c4; }
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x40u);
    _cfg_wr32(r6, r0);
L_003508c8:;
    r0 = _cfg_rd32((sp + 0x4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_00350888; }
L_003508d8:;
    r0 = _cfg_rd32((r4 + 0x2e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350a24; }
    goto L_00350a18;
L_003508e8:;
    r0 = _cfg_rd32((r4 + 0x2e8u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00350948; }
    if (N == V) { goto L_00350938; }
    r0 = (r4) + ((r0 << 2u));
    r1 = (sp) + (0x8u);
    _cfg_wr32((r0 + 0x2ecu), r9);
    r0 = _cfg_rd32((r4 + 0x2e8u));
    r3 = (sp) + (0x28u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 3u));
    r1 = (r0) + (0x30cu);
    r0 = (r0) + (0x32cu);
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
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x2e8u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x44cu), r5);
L_00350938:;
    r0 = _cfg_rd32((r4 + 0x2e8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x2e8u), r0);
    goto L_003508c8;
L_00350948:;
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x2u);
    _cfg_wr32(r6, r0);
    goto L_00350938;
L_0035095c:;
    r0 = _cfg_rd32((r4 + 0x484u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003509b0; }
    if (N == V) { goto L_003509a0; }
    r0 = (r4) + ((r0 << 2u));
    lr = (sp) + (0x8u);
    _cfg_wr32((r0 + 0x488u), r9);
    r12 = _cfg_rd32(r7);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r10 = (r4) + ((r12 << 4u));
    r12 = (r10) + (0x400u);
    r12 = (r12) + (0xacu);
    _cfg_wr32((r10 + 0x4a8u), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32(r7);
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x528u), r5);
L_003509a0:;
    r0 = _cfg_rd32((r4 + 0x484u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    goto L_003508c8;
L_003509b0:;
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x8u);
    _cfg_wr32(r6, r0);
    goto L_003509a0;
L_003509c4:;
    r0 = _cfg_rd32((r4 + 0x1c4u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00350a04; }
    if (N == V) { goto L_003509f4; }
    r10 = (sp) + (0x8u);
    r0 = (r4) + ((r0 << 3u));
    { u32 _b = r10;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x288u), r1);
    _cfg_wr32((r0 + 0x28cu), r2);
    r0 = _cfg_rd32((r4 + 0x1c4u));
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x2c8u), r5);
L_003509f4:;
    r0 = _cfg_rd32((r4 + 0x1c4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1c4u), r0);
    goto L_003508c8;
L_00350a04:;
    _cfg_wr32((r4 + 0xcu), r8);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x20u);
    _cfg_wr32(r6, r0);
    goto L_003509f4;
L_00350a18:;
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x1u);
    _cfg_wr32(r6, r0);
L_00350a24:;
    r0 = _cfg_rd32((r4 + 0x484u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350a3c; }
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x4u);
    _cfg_wr32(r6, r0);
L_00350a3c:;
    r0 = _cfg_rd32((r4 + 0x1c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00350a54; }
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) | (0x10u);
    _cfg_wr32(r6, r0);
L_00350a54:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x11u), r0);
L_00350a5c:;
    sp = (sp) + (0x38u);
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

// DECOMP_FUNC(0x00350a64, 96)
extern "C" u32 func_00350a64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x158u);
    r0 = func_0034f0a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350ab4; }
    r0 = (r4) + (0x158u);
    r0 = func_0023a774(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350aac; }
    r0 = (r4) + (0x158u);
    r0 = func_0023a774(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x158u);
    r0 = func_0034f058(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C || Z) { r0 = 0x1u; }
    if (!C || Z) { goto L_00350ab0; }
L_00350aac:;
    r0 = 0x0u;
L_00350ab0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00350ab4:;
    r0 = 0x7u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00357838, 176)
extern "C" u32 __h18_lift_00357838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00357838");
extern "C" u32 __h18_lift_00357838(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_0035786c; }
    r2 = (r2) & (0x1u);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0035786c; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r3);
    r3 = _cfg_rd32(r3);
    _cfg_wr32(r1, r3);
L_0035786c:;
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x4u; }
    if (Z || (N != V)) { goto L_003578b4; }
L_0035787c:;
    r12 = _cfg_rd32((r0 + 0x4u));
    r3 = (r1) + ((r2 << 2u));
    r5 = (r4) + ((r2 << 2u));
    r12 = _cfg_rd32((r12 + (r2 << 2u)));
    r2 = (r2) + (0x2u);
    r12 = _cfg_rd32(r12);
    _cfg_wr32(r3, r12);
    r12 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r12 + r5));
    r12 = _cfg_rd32(r12);
    _cfg_wr32((r3 + 0x4u), r12);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035787c; }
L_003578b4:;
    r2 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_rd32(r0);
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = r3;
    r3 = _cfg_rd8s((r0 + 0xcu));
    r0 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c260, 152)
extern "C" u32 __h18_lift_0035c260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c260");
extern "C" u32 __h18_lift_0035c260(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = (r2) + (0xfu);
    _cfg_wr32((r4 + 0x18u), r0);
    r5 = r2;
    r6 = r3;
    r1 = (r1 >> 4u);
    _cfg_wr32((r4 + 0x20u), r2);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    _cfg_wr32((r4 + 0x1cu), r0);
    if (Z) { goto L_0035c2f4; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0035c2e4; }
    r3 = 0x0u;
    r0 = (r5) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = r3;
    if (Z) { r3 = 0x1u; }
    if (Z) { _cfg_wr8(r1, r2); }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C) { goto L_0035c2e4; }
L_0035c2c0:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    _cfg_wr8((r1 + r3), r2);
    r1 = (r3) + (0x1u);
    r3 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr8((r3 + r1), r2);
    r3 = (r1) + (0x1u);
    if (!C) { goto L_0035c2c0; }
L_0035c2e4:;
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x1u;
L_0035c2f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acb64, 100)
extern "C" u32 battle_func_003acb64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acbc4; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acbc4; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003acbc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acbc8, 100)
extern "C" u32 camp_func_003acbc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16((r6 + 0x16u));
    r0 = _cfg_rd16((r0 + 0x16u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acc28; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acc28; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003acc28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acdbc, 76)
extern "C" u32 func_003acdbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = func_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z) { goto L_003ace04; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003ace04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ace3c, 100)
extern "C" u32 battle_func_003ace3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003ace9c; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003ace9c; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003ace9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acea0, 100)
extern "C" u32 camp_func_003acea0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x14u));
    r1 = _cfg_rd16((r6 + 0x14u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acf00; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acf00; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003acf00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acf04, 64)
extern "C" u32 camp_func_003acf04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acf40; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003acf40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acf44, 100)
extern "C" u32 battle_func_003acf44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003acfa4; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003acfa4; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003acfa4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad084, 80)
extern "C" u32 camp_func_003ad084(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r1 + 0x2u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003ad0d0; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003ad0d0; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003ad0d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad2b0, 80)
extern "C" u32 camp_func_003ad2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r1 + 0x2u));
    r5 = r1;
    r1 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003ad2fc; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003ad2fc; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003ad2fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad900, 116)
extern "C" u32 camp_func_003ad900(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r2 = (r0) + (0x9000u);
    r1 = r0;
    r3 = _cfg_rd8((r2 + 0x10bu));
    r0 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003ad96c; }
L_003ad924:;
    r2 = (r1) + (r0);
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd8s((r2 + 0xf0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003ad95c; }
    r12 = (r2) + ((r2 << 7u));
    r2 = (r12) + ((r2 << 8u));
    r2 = (r1) + ((r2 << 2u));
    r2 = (r2) + (0x90u);
    r12 = _cfg_rd16((r2 + 0x46u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_003ad95c; }
    r0 = r2;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003ad95c:;
    r0 = (r0) + (0x1u);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_003ad924; }
L_003ad96c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003af380, 100)
extern "C" u32 engine_func_003af380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = AsdTMTexTable_func_002c4e28(r0, r1, r2, r3);
    r0 = 0x14u;
    r0 = AsdTMTexTable_func_002c4e28(r0, r1, r2, r3);
    r0 = 0x15u;
    r0 = AsdTMTexTable_func_002c4e28(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x8u;
    r0 = camp_func_002a6214(r0, r1, r2, r3);
    r4 = 0x0u;
L_003af3ac:;
    r1 = r4;
    r0 = 0x14u;
    r0 = camp_func_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003af3ac; }
    r4 = 0x0u;
L_003af3c8:;
    r1 = r4;
    r0 = 0x15u;
    r0 = camp_func_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003af3c8; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003af4c4, 96)
extern "C" u32 ui_func_003af4c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = r5;
L_003af4d0:;
    r1 = r4;
    r0 = 0x14u;
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003af4d0; }
    r4 = 0x0u;
L_003af4f4:;
    r1 = r4;
    r0 = 0x15u;
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003af4f4; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aff38, 256)
extern "C" u32 __h18_lift_003aff38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aff38");
extern "C" u32 __h18_lift_003aff38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x48u));
    sp = (sp) - (0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0030; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x34u));
    r1 = (r1) + ((r0 << 4u));
    r0 = (r4) + (0x20u);
    r0 = __h18_call_003fbe64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0030; }
    r3 = _cfg_rd32((r4 + 0x2cu));
    r12 = _cfg_rd32((r4 + 0x24u));
    r5 = (~(0xfu));
    r1 = _cfg_rd32((r4 + 0x1cu));
    r3 = (r5) + ((r3 << 4u));
    r3 = (r3) + (r12);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x4u));
    r0 = (r4) + (0x4u);
    r1 = _cfg_rd32((r4 + 0x14u));
    if (!Z) { r2 = _cfg_rd32((r0 + 0x4u)); }
    r3 = _cfg_rd32((r3 + 0xcu));
    if (Z) { r2 = 0x0u; }
    if (!Z) { r2 = (r2) + (r1); }
    r12 = (r2) + (r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r5 = _cfg_rd32((r0 + 0x4u));
    lr = (sp) + (0x4u);
    r5 = (r5) + (r2);
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r5 = (r1) + (r3);
    r1 = _cfg_rd32((r0 + 0x18u));
    if (!C || Z) { r12 = (r12) - (r2); }
    r2 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x10u));
    if (!Z) { r3 = _cfg_rd32((r2 + 0x4u)); }
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32(sp, r1);
    if (!Z) { r3 = (r3) + (r1); }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    if (Z) { r3 = 0x0u; }
    r1 = r2;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_003fba74(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = 0x0u;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x48u), r1);
    if (Z) { _cfg_wr32((r4 + 0x44u), r0); }
    if (Z) { _cfg_wr32((r4 + 0x40u), r0); }
    if (Z) { goto L_003b002c; }
    r1 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x3cu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32((r4 + 0x40u), r1);
    if (Z) { _cfg_wr32((r4 + 0x40u), r0); }
L_003b002c:;
    r0 = 0x1u;
L_003b0030:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0b84, 172)
extern "C" u32 __h18_lift_003b0b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0b84");
extern "C" u32 __h18_lift_003b0b84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x1400u);
    r6 = (r6) + (0x14u);
    r7 = 0x1u;
    r0 = _cfg_rd32((r6 + 0x14u));
    r4 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
    if (Z) { goto L_003b0c28; }
L_003b0ba8:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = __h18_call_003afaf0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_003b0bcc; }
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_wr8((r0 + 0x14u), r8);
L_003b0bcc:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0bec; }
L_003b0bd8:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b0bd8; }
    goto L_003b0c1c;
L_003b0bec:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_003b0c10; }
L_003b0bfc:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { goto L_003b0bfc; }
L_003b0c10:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r4 = r0; }
L_003b0c1c:;
    r0 = _cfg_rd32((r6 + 0x14u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_003b0ba8; }
L_003b0c28:;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0f14, 196)
extern "C" u32 __h18_lift_003b0f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0f14");
extern "C" u32 __h18_lift_003b0f14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1400u);
    r5 = (r5) + (0x14u);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r5 + 0x14u));
    r6 = 0x0u;
    r4 = _cfg_rd32((r0 + 0x8u));
L_003b0f30:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r4;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_003b0fd0; }
    r0 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b0f60; }
L_003b0f4c:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b0f4c; }
    goto L_003b0f90;
L_003b0f60:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z) { goto L_003b0f84; }
L_003b0f70:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (Z) { goto L_003b0f70; }
L_003b0f84:;
    r2 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { r4 = r0; }
L_003b0f90:;
    r0 = _cfg_rd32((r1 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd8((r0 + 0x70u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x48u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { _cfg_wr8((r0 + 0x70u), r6); }
    if (!Z) { goto L_003b0f30; }
    _cfg_wr32(sp, r1);
    r2 = sp;
    r1 = r5;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_003face0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b0f30;
L_003b0fd0:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b236c, 152)
extern "C" u32 __h18_lift_003b236c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b236c");
extern "C" u32 __h18_lift_003b236c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1400u);
    r5 = (r5) + (0x14u);
    r6 = 0x1u;
    r0 = _cfg_rd32((r5 + 0x14u));
    r4 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_003b23fc; }
L_003b238c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_003afce0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xcu));
    if (Z) { r6 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b23c0; }
L_003b23ac:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003b23ac; }
    goto L_003b23f0;
L_003b23c0:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_003b23e4; }
L_003b23d0:;
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { goto L_003b23d0; }
L_003b23e4:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r4 = r0; }
L_003b23f0:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_003b238c; }
L_003b23fc:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bb58c, 144)
extern "C" u32 ui_func_003bb58c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = r0;
    r7 = r4;
L_003bb59c:;
    r6 = (r5) + (r4);
    r0 = _cfg_rd8((r6 + 0xc78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bb5d4; }
    r1 = r4;
    r0 = 0x2au;
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bb5d4; }
    r1 = r4;
    r0 = 0x2au;
    r0 = script_vm_func_002aeb2c(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0xc78u), r7);
L_003bb5d4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_003bb59c; }
    r0 = 0x0u;
L_003bb5e4:;
    r1 = (r5) + (r0);
    r1 = (r1) + (0xc00u);
    r2 = _cfg_rd8((r1 + 0x78u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r1 + 0x79u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bb608; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003bb608:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (N != V) { goto L_003bb5e4; }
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

// DECOMP_FUNC(0x003bb840, 320)
extern "C" u32 __h18_lift_003bb840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003bb840");
extern "C" u32 __h18_lift_003bb840(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r4 + 0x632u));
    r7 = (r4) + (0x600u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bb878; }
    r1 = r4;
    r0 = (r4) + (0x74u);
    r0 = __h18_call_00230ae8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002335a4(r0, r1, r2, r3);
L_003bb878:;
    r0 = r4;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xb8u);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0xcb8u), r0); }
    if (!Z) { goto L_003bb92c; }
    r1 = _cfg_rd32((r4 + 0xcb8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (N != V) { r1 = 0x0u; }
    if (N != V) { goto L_003bb8c8; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (Z || (N != V)) { r1 = (r1) + (0x1u); }
    if (!Z && (N == V)) { r1 = 0x100u; }
    if (Z || (N != V)) { _cfg_wr32(r0, r1); }
L_003bb8c8:;
    (void)_cfg_sub_f(r1, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0xcb8u), r1);
    if (Z || (N != V)) { goto L_003bb92c; }
    r0 = r4;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x530u));
    r1 = _cfg_rd16((r0 + 0x5au));
    r0 = (r1) + (0x1u);
    r6 = (r4) + (r0);
    r2 = (r1) + (0x2u);
    r3 = _cfg_rd8((r6 + 0xc78u));
    r1 = (r6) + (0xc00u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bb92c; }
    _cfg_wr32((r4 + 0xc74u), r0);
    _cfg_wr32((r4 + 0xc70u), r2);
    r0 = _cfg_rd8((r1 + 0x78u));
    r1 = _cfg_rd32((r4 + 0xc74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bb92c; }
    r0 = 0x2au;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0xc78u), r0);
L_003bb92c:;
    r0 = _cfg_rd8((r7 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bb978; }
    r0 = (r4) + (0x74u);
    r0 = _cfg_rd8s((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bb968; }
    r0 = (r4) + (0x74u);
    r0 = __h18_call_00233584(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_00233538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
L_003bb968:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
L_003bb978:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bbbf4, 88)
extern "C" u32 unite_func_003bbbf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x1u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r2 = _cfg_rd32((r0 + 0x52cu));
    r4 = r0;
    r3 = 0x0u;
    r1 = 0xau;
    r0 = unite_func_002338c4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = r0;
    r3 = 0xau;
    r2 = 0x5u;
    r1 = 0x2au;
    r0 = (r4) + (0x74u);
    _cfg_wr8((r4 + 0xdu), r5);
    r0 = unite_func_00233804(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x84u), r5);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bbc4c, 60)
extern "C" u32 camp_func_003bbc4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x33u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x4u))) : (t2);
    u32 t4 = (a1 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a1 < t2) ? ((t1 + (t4 << 0x3u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x003bbc88, 64)
extern "C" u32 camp_func_003bbc88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + 0x1u);
    u32 t1 = Tbb_GetGlobalSubTable(0x33u, t0, a2, a3);
    u32 t2 = Tbb_GetPayloadData(t1, 0u, 0u, 0u);
    u32 t3 = Tbb_GetRowCount(t1, 0u, 0u, 0u);
    u32 t4 = (a2 < t3) ? ((a2 + (a2 << 0x2u))) : (t3);
    u32 t5 = (a2 < t3) ? ((t4 + (a2 << 0x3u))) : (t4);
    u32 t6 = (a2 >= t3) ? (0x0u) : (t5);
    u32 t7 = (a2 < t3) ? ((t2 + (t6 << 0x4u))) : (t6);
    return t7;
}

// DECOMP_FUNC(0x003bbd24, 80)
extern "C" u32 engine_func_003bbd24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r8 = r1;
    r7 = r3;
    r0 = engine_func_00248c0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = r0;
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003bbd70; }
L_003bbd48:;
    r0 = (r4) + (r5);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003bbd70; }
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r1 = (r8) + ((r1 << 2u));
    r0 = AsdCec_func_002eb7b4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003bbd48; }
L_003bbd70:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c0c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c74"); // 0x002c0c74
// DECOMP_FUNC(0x003bc17c, 136)
extern "C" u32 __h18_lift_003bc17c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc17c");
extern "C" u32 __h18_lift_003bc17c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    r4 = 0x0u;
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (Z || (N != V)) { goto L_003bc200; }
L_003bc1bc:;
    r0 = (r6) + ((r4 << 2u));
    r1 = (r0) + (0x1ec00u);
    r1 = (r1) + (0x56u);
    r0 = (r0) + (0x1ec00u);
    r0 = (r0) + (0x57u);
    _cfg_wr8(r1, r8);
    r1 = _cfg_rd8(r0);
    r2 = 0x1u;
    r1 = (r1) & ~(0x7fu);
    _cfg_wr8(r0, r1);
    r0 = (r7) + ((r4 << 1u));
    r1 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8(r0);
    r0 = __h18_call_002c0c74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003bc1bc; }
L_003bc200:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x003bc2d4, 136)
extern "C" u32 __h18_lift_003bc2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc2d4");
extern "C" u32 __h18_lift_003bc2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    r0 = r3;
    if (Z || (N != V)) { goto L_003bc354; }
L_003bc314:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r4) + ((r2 << 5u));
    r12 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (Z) { r2 = _cfg_rd8((r2 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r2, r6, N, Z, C, V); }
    if (!Z) { goto L_003bc348; }
    (void)_cfg_sub_f(r3, r7, N, Z, C, V);
    if (!Z) { r3 = (r3) + (0x1u); }
    if (!Z) { goto L_003bc348; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 5u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003bc348:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003bc314; }
L_003bc354:;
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


// DECOMP_FUNC(0x003bcb00, 32)
extern "C" u32 func_003bcb00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002baaa4(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x3u)));
    u32 t2 = (t1 & ~(0x40u));
    u32 t3 = (t2 | (a2 << 0x6u));
    *reinterpret_cast<u8*>((t0 + 0x3u)) = static_cast<u8>(t3);
    return t0;
}

// DECOMP_FUNC(0x003bcfd8, 824)
extern "C" u32 __h18_lift_003bcfd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bcfd8");
extern "C" u32 __h18_lift_003bcfd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r5 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r8 = r0;
    r1 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003bd028; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_003bd0a4; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd190; }
    r0 = (r5) & ~(0x10u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (!Z) { goto L_003bd0d0; }
    goto L_003bd0a8;
L_003bd028:;
    r0 = _cfg_sub_f(r6, 0x6du, N, Z, C, V);
    if (N) { goto L_003bd0a4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_003bd0a4; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r4 + 0x44u)); }
    if (Z) { r0 = (r0) & ~(r5); }
    if (Z) { goto L_003bd0a0; }
    r0 = (r5) & ~(0x10u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (!Z) { goto L_003bd088; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (!Z) { goto L_003bd088; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x200u), N, Z); }
    if (!Z) { goto L_003bd088; }
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (Z) { goto L_003bd094; }
L_003bd088:;
    r0 = _cfg_rd16((r4 + 0x44u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr16((r4 + 0x44u), r0);
L_003bd094:;
    r0 = _cfg_rd16((r4 + 0x44u));
    r1 = ((r5) & 0xFFFFu);
    r0 = (r0) | (r1);
L_003bd0a0:;
    _cfg_wr16((r4 + 0x44u), r0);
L_003bd0a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003bd0a8:;
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (!Z) { goto L_003bd0d0; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x200u), N, Z); }
    if (!Z) { goto L_003bd0d0; }
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (Z) { goto L_003bd0e0; }
L_003bd0d0:;
    r2 = 0x0u;
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003bd0e0:;
    r6 = (r4) + (0x100u);
    r1 = ((r5) & 0xFFFFu);
    r0 = _cfg_rd16((r6 + 0xc6u));
    r0 = (r0) | (r1);
    _cfg_wr16((r6 + 0xc6u), r0);
    r0 = _cfg_rd32((r4 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd120; }
    r0 = _cfg_rd16((r0 + 0x72u));
    r1 = ((r5) & 0xFFFFu);
    r0 = (r0) | (r1);
    r2 = _cfg_rd32((r4 + 0x278u));
    r1 = (r0) & ~(0x400u);
    _cfg_wr16((r2 + 0x72u), r0);
    r0 = _cfg_rd32((r4 + 0x278u));
    _cfg_wr16((r0 + 0x72u), r1);
L_003bd120:;
    r0 = _cfg_rd32((r4 + 0x27cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd140; }
    r0 = _cfg_rd16((r0 + 0x44u));
    r1 = ((r5) & 0xFFFFu);
    r0 = (r0) | (r1);
    r1 = _cfg_rd32((r4 + 0x27cu));
    _cfg_wr16((r1 + 0x44u), r0);
L_003bd140:;
    r0 = _cfg_rd32((r4 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd160; }
    r0 = _cfg_rd16((r0 + 0x44u));
    r1 = ((r5) & 0xFFFFu);
    r0 = (r0) | (r1);
    r1 = _cfg_rd32((r4 + 0x280u));
    _cfg_wr16((r1 + 0x44u), r0);
L_003bd160:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003bd178; }
    r1 = _cfg_rd16((r6 + 0xc6u));
    r1 = (r1) & ~(0x400u);
    _cfg_wr16((r6 + 0xc6u), r1);
L_003bd178:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003bd0a4; }
    r0 = _cfg_rd16((r6 + 0xc6u));
    r0 = (r0) & ~(0x400u);
    _cfg_wr16((r6 + 0xc6u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003bd190:;
    r0 = (r4) + (0x100u);
    r1 = _cfg_rd16((r0 + 0xc6u));
    r1 = (r1) & ~(r5);
    _cfg_wr16((r0 + 0xc6u), r1);
    r0 = _cfg_rd32((r4 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd1b8; }
    r1 = _cfg_rd16((r0 + 0x72u));
    r1 = (r1) & ~(r5);
    _cfg_wr16((r0 + 0x72u), r1);
L_003bd1b8:;
    r0 = _cfg_rd32((r4 + 0x27cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd1d0; }
    r1 = _cfg_rd16((r0 + 0x44u));
    r1 = (r1) & ~(r5);
    _cfg_wr16((r0 + 0x44u), r1);
L_003bd1d0:;
    r0 = _cfg_rd32((r4 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd1e8; }
    r1 = _cfg_rd16((r0 + 0x44u));
    r1 = (r1) & ~(r5);
    _cfg_wr16((r0 + 0x44u), r1);
L_003bd1e8:;
    _cfg_logic_f((r5) & (0x80u), N, Z);
    if (Z) { goto L_003bd218; }
    r0 = 0x16u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x9eu), r7); }
L_003bd218:;
    _cfg_logic_f((r5) & (0x40u), N, Z);
    if (Z) { goto L_003bd248; }
    r0 = 0x17u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0xa0u), r7); }
L_003bd248:;
    _cfg_logic_f((r5) & (0x100u), N, Z);
    if (Z) { goto L_003bd278; }
    r0 = 0x18u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0xa2u), r7); }
L_003bd278:;
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_003bd2a8; }
    r0 = 0x19u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0xa4u), r7); }
L_003bd2a8:;
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_003bd0a4; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003bd0a4; }
    r1 = _cfg_rd32(r4);
    r1 = (r1) | (0x1u);
    _cfg_wr32(r4, r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r6) + ((r6 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    r1 = (r1) | (0x81u);
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r8;
    r0 = __h18_call_0033b3e0(r0, r1, r2, r3);
    r0 = (r8) + (0x1f00u);
    r1 = _cfg_rd16((r0 + 0xc4u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0xc4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bd34c, 180)
extern "C" u32 ui_func_003bd34c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r5 = r0;
    r1 = r4;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = sp;
    r0 = func_0022ad74(r0, r1, r2, r3);
    r6 = 0x0u;
    r7 = (r5) + (0x4000u);
    r4 = r6;
    r8 = sp;
    r7 = (r7) + (0x4a0u);
L_003bd39c:;
    r0 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bd3e8; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd8((r0 + 0x26u)); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bd3e8; }
    r0 = 0x63u;
    r0 = script_vm_func_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003bd3e8; }
    r0 = (r8) + ((r4 << 1u));
    r6 = _cfg_rd16(r0);
    goto L_003bd3f4;
L_003bd3e8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003bd39c; }
L_003bd3f4:;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x003be980, 120)
extern "C" u32 camp_func_003be980(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r0; _cfg_logic_f(r2, N, Z);
    sp = (sp) - (0x18u);
    r5 = 0x0u;
    if (Z) { goto L_003be9ec; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r1 = sp;
    r0 = r2;
    r0 = func_0022ad74(r0, r1, r2, r3);
    r4 = 0x0u;
    r6 = sp;
L_003be9c0:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003be9e0; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x31u)); }
    if (!Z) { r5 = (r5) + (r0); }
L_003be9e0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003be9c0; }
L_003be9ec:;
    sp = (sp) + (0x18u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003be9f8, 248)
extern "C" u32 ui_func_003be9f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r4 = (r0) + (0x174u);
    r0 = _cfg_rd16((r9 + 0xceu));
    r0 = battle_func_002b087c(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_003beaec; }
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = _cfg_rd32((r7 + 0x6cu));
    r8 = 0x0u;
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r7 + 0x78u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = _cfg_rd8((r7 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r0 = r1; }
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xb7u);
    r5 = 0x0u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x32u; }
L_003bea6c:;
    r0 = (r5) + ((r5 << 1u));
    r6 = (r7) + ((r0 << 1u));
    r0 = _cfg_rd16((r6 + 0x58u));
    r6 = (r6 + 0x58u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003beae0; }
    r0 = 0x63u;
    r0 = script_vm_func_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0x2u));
    r1 = (r1) + (r8);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003beaa4; }
    r0 = _cfg_rd32(r9);
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (Z) { goto L_003beae0; }
L_003beaa4:;
    r1 = _cfg_rd16(r6);
    r0 = 0x0u;
L_003beaac:;
    r2 = _cfg_rd32((r4 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z) { goto L_003bead4; }
    _cfg_wr32((r4 + (r0 << 2u)), r1);
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    goto L_003beae0;
L_003bead4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003beaac; }
L_003beae0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003bea6c; }
L_003beaec:;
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

// DECOMP_FUNC(0x003bf08c, 180)
extern "C" u32 ui_func_003bf08c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r0;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r5 = r0;
    r1 = r4;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = sp;
    r0 = func_0022ad74(r0, r1, r2, r3);
    r6 = 0x0u;
    r7 = (r5) + (0x4000u);
    r4 = r6;
    r8 = sp;
    r7 = (r7) + (0x4a0u);
L_003bf0dc:;
    r0 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bf128; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd8((r0 + 0x27u)); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bf128; }
    r0 = 0x63u;
    r0 = script_vm_func_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003bf128; }
    r0 = (r8) + ((r4 << 1u));
    r6 = _cfg_rd16(r0);
    goto L_003bf134;
L_003bf128:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003bf0dc; }
L_003bf134:;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x003bf140, 120)
extern "C" u32 script_vm_func_003bf140(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r5 = r0;
    r0 = _cfg_rd8((r6 + 0x10bu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (Z || (N != V)) { goto L_003bf1b0; }
L_003bf164:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003bf1a0; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xau;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r7 + 0x600u), r8); }
    if (Z) { goto L_003bf1a0; }
    r1 = _cfg_rd8((r7 + 0x600u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r7 + 0x600u), r1);
L_003bf1a0:;
    r0 = _cfg_rd8((r6 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003bf164; }
L_003bf1b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf1b8, 276)
extern "C" u32 script_vm_func_003bf1b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf2c4; }
    r8 = 0x0u;
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r5 = r0;
    r0 = _cfg_rd8((r6 + 0x10bu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003bf2c4; }
L_003bf1ec:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003bf28c; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r9 = r0;
    r1 = 0xau;
    r0 = camp_func_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bf28c; }
    r0 = _cfg_rd8((r9 + 0x600u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r7 = 0x19u; }
    if (Z) { goto L_003bf248; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r7 = 0x4bu; }
    if (Z) { goto L_003bf248; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r7 = 0x63u; }
    if (Z) { r7 = 0x5au; }
L_003bf248:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r7 = 0x64u; }
    r0 = 0x63u;
    r0 = script_vm_func_0023ec3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N != V) { (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V); }
    if (N == V) { goto L_003bf28c; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16((r9 + 0x46u));
    r0 = (r0) + ((r8 << 2u));
    r8 = (r8) + (0x1u);
    _cfg_wr32((r0 + 0x158u), r1);
L_003bf28c:;
    r0 = _cfg_rd8((r6 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003bf1ec; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003bf2c4; }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x200u);
    _cfg_wr32(r0, r2);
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
L_003bf2c4:;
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

// DECOMP_FUNC(0x003c0234, 368)
extern "C" u32 ui_func_003c0234(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x6du, N, Z, C, V);
    r8 = r0;
    if (N == V) { goto L_003c0338; }
    r1 = r6;
    r0 = ui_func_0027dca0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003c02c8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0278; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c02cc; }
    goto L_003c029c;
L_003c0278:;
    r0 = _cfg_rd16s((r4 + 0xe8u));
    r1 = _cfg_rd16s((r4 + 0xeau));
    r2 = (r4) + (0xe8u);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c02ec; }
L_003c0298:;
    _cfg_wr16(r2, r0);
L_003c029c:;
    r1 = r6;
    r0 = r8;
    r0 = ui_func_00282b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x278u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c02f4; }
    r2 = _cfg_rd16((r4 + 0xe8u));
    _cfg_wr16((r1 + 0x2au), r2);
    r0 = _cfg_rd32((r0 + 0x278u));
    r1 = _cfg_rd16((r4 + 0xecu));
    _cfg_wr16((r0 + 0x2cu), r1);
L_003c02c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003c02cc:;
    r0 = _cfg_rd16s((r4 + 0xecu));
    r1 = _cfg_rd16s((r4 + 0xeeu));
    r2 = (r4) + (0xecu);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c0298; }
L_003c02ec:;
    r0 = r1;
    goto L_003c0298;
L_003c02f4:;
    r1 = _cfg_rd32((r0 + 0x27cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0314; }
    r2 = _cfg_rd16((r4 + 0xe8u));
    _cfg_wr16((r1 + 0x2au), r2);
    r1 = _cfg_rd16((r4 + 0xecu));
    r0 = _cfg_rd32((r0 + 0x27cu));
    goto L_003c0330;
L_003c0314:;
    r1 = _cfg_rd32((r0 + 0x280u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c02c8; }
    r2 = _cfg_rd16((r4 + 0xe8u));
    _cfg_wr16((r1 + 0x2au), r2);
    r1 = _cfg_rd16((r4 + 0xecu));
    r0 = _cfg_rd32((r0 + 0x280u));
L_003c0330:;
    _cfg_wr16((r0 + 0x2cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003c0338:;
    r0 = (r6) - (0x6du);
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c037c; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c02c8; }
    r2 = _cfg_rd16s((r0 + 0x10u));
    r3 = (r0) + (0x2cu);
    r0 = _cfg_rd16s((r0 + 0x2cu));
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r2; }
    _cfg_wr16(r3, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003c037c:;
    r2 = _cfg_rd16s((r0 + 0xeu));
    r3 = (r0) + (0x2au);
    r0 = _cfg_rd16s((r0 + 0x2au));
    r1 = (r0) + (r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r2; }
    _cfg_wr16(r3, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c03a4, 188)
extern "C" u32 script_vm_func_003c03a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    r6 = r0;
    r7 = r2;
    r8 = r3;
    r5 = 0x0u;
    if (!Z) { goto L_003c03ec; }
    r1 = 0x7u;
    r0 = script_vm_func_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = r0;
    r3 = r8;
    r2 = r7;
    r1 = 0x8u;
    r0 = r6;
    r0 = script_vm_func_00255318(r0, r1, r2, r3);
L_003c03ec:;
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_003c0418; }
    r3 = r8;
    r2 = r7;
    r1 = 0xau;
    r0 = r6;
    r0 = script_vm_func_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c0418:;
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_003c0458; }
    r3 = r8;
    r2 = r7;
    r1 = 0xbu;
    r0 = r6;
    r0 = script_vm_func_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
    r3 = r8;
    r2 = r7;
    r1 = 0x9u;
    r0 = r6;
    r0 = script_vm_func_00255318(r0, r1, r2, r3);
L_003c0458:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c0564, 84)
extern "C" u32 battle_func_003c0564(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = r0;
    r5 = r1;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2000u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r0 + 0x230u));
    r0 = (~(0x0u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    if (!Z) { r2 = 0x7u; }
    if (Z) { r2 = 0x6u; }
    r0 = r1;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = btlHelp_func_0022a640(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x6u));
    r1 = (r1) | (0x1u);
    _cfg_wr16((r0 + 0x6u), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c0644, 104)
extern "C" u32 battle_func_003c0644(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r5 = r0;
    r4 = r1;
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x100u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003c06a4; }
    r1 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = (~(0x0u));
    if (!Z) { r0 = 0xdu; }
    r3 = r1;
    r2 = r1;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = btlHelp_func_0022a640(r0, r1, r2, r3);
L_003c06a4:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c1d48, 292)
extern "C" u32 camp_func_003c1d48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = r1;
    sp = (sp) - (0x10u);
    r8 = r2;
    r1 = 0x0u;
    r0 = 0x9u;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r4 = r0;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r0 = r4;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r4 = _cfg_rd8((r0 + 0x6u));
    r12 = r0;
    r1 = _cfg_rd8((r0 + 0x5u));
    r9 = 0x0u;
    r6 = (((r4 << 8u)) >= 32u ? 0u : ((r6) << (((r4 << 8u)) & 31u)));
    r10 = (r6) & (0xff00u);
    r3 = _cfg_rd8((r12 + 0x7u));
    r1 = (r1) | (r9);
    r2 = _cfg_rd8((r12 + 0xcu));
    r1 = (r1) | (r10);
    r4 = _cfg_rd8((r12 + 0xau));
    r6 = (((r3 << 16u)) >= 32u ? 0u : ((r6) << (((r3 << 16u)) & 31u)));
    r10 = (((r2 << 16u)) >= 32u ? 0u : ((r10) << (((r2 << 16u)) & 31u)));
    r3 = _cfg_rd8((r12 + 0x8u));
    r2 = _cfg_rd8((r12 + 0x9u));
    r0 = _cfg_rd8((r0 + 0xbu));
    r6 = (r6) & (0xff0000u);
    r12 = _cfg_rd8((r12 + 0xdu));
    r1 = (r1) | (r6);
    r0 = (r0) | (r9);
    r10 = (r10) & (0xff0000u);
    r1 = (r1) | ((r3 << 24u));
    r0 = (r0) | (r10);
    r3 = (sp) + (0x8u);
    r4 = (r9) | ((r4 << 16u));
    r0 = (r0) | ((r12 << 24u));
    r4 = (r4) & ~(0xffu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = (r2) | (r4);
    r6 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_003c1df4:;
    r0 = _cfg_rd8((r5 + 0x76u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (Z) { goto L_003c1e48; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003c1e28; }
L_003c1e0c:;
    r2 = 0x0u;
    r1 = sp;
    r0 = (r5) + (0xeu);
    r0 = engine_func_003c23c4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003c1e0c; }
L_003c1e28:;
    r0 = _cfg_rd8((r5 + 0x76u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r5 + 0x76u), r0);
    r0 = 0xau;
    r0 = shop_func_0026e8a0(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (N != V) { goto L_003c1df4; }
L_003c1e48:;
    r0 = 0x0u;
    r0 = engine_func_0029960c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x1cu));
    r1 = _cfg_rd16((r5 + 0x1eu));
    _cfg_wr16((r5 + 0x2au), r0);
    _cfg_wr16((r5 + 0x2cu), r1);
    _cfg_wr16((r5 + 0x72u), r9);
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
}

// DECOMP_FUNC(0x003c2010, 104)
extern "C" u32 __h18_lift_003c2010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c2010");
extern "C" u32 __h18_lift_003c2010(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = r0;
    r7 = 0x0u;
L_003c2024:;
    (void)_cfg_sub_f(r4, 0x63u, N, Z, C, V);
    if (Z) { goto L_003c2070; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + ((r4 << 2u)); }
    r1 = _cfg_rd32(r5);
    if (N != V) { r0 = _cfg_rd32((r0 - 0x4u)); }
    if (N == V) { r0 = r7; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { goto L_003c2070; }
    r0 = (r1) - (r0);
    r4 = (r4) + (0x1u);
    _cfg_wr32(r5, r0);
    goto L_003c2024;
L_003c2070:;
    r0 = (r4) - (r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c2078, 164)
extern "C" u32 __h18_lift_003c2078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2078");
extern "C" u32 __h18_lift_003c2078(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = 0x0u;
    r0 = 0x9u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r12 = _cfg_rd8((r0 + 0x6u));
    r3 = _cfg_rd8((r0 + 0x5u));
    r5 = _cfg_rd8((r0 + 0xcu));
    r1 = 0x0u;
    r7 = (r12 << 8u);
    r3 = (r3) | (r1);
    r7 = (r7) & (0xff00u);
    r6 = _cfg_rd8((r0 + 0x7u));
    r3 = (r3) | (r7);
    r7 = (r5 << 16u);
    r2 = _cfg_rd8((r0 + 0xbu));
    r12 = _cfg_rd8((r0 + 0xau));
    r8 = _cfg_rd8((r0 + 0x8u));
    r5 = _cfg_rd8((r0 + 0x9u));
    r0 = _cfg_rd8((r0 + 0xdu));
    r6 = (r6 << 16u);
    r6 = (r6) & (0xff0000u);
    r12 = (r1) | ((r12 << 16u));
    r9 = (r0 << 24u);
    r0 = (r3) | (r6);
    r2 = (r2) | (r1);
    r7 = (r7) & (0xff0000u);
    r3 = (r12) & ~(0xffu);
    r0 = (r0) | ((r8 << 24u));
    r2 = (r2) | (r7);
    r3 = (r3) | (r5);
    _cfg_wr32(r4, r0);
    r2 = (r2) | (r9);
    _cfg_wr32((r4 + 0x4u), r3);
    _cfg_wr32((r4 + 0x8u), r2);
    _cfg_wr32((r4 + 0xcu), r1);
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

// DECOMP_FUNC(0x003c2254, 368)
extern "C" u32 script_vm_func_003c2254(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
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
    sp = (sp) - (0x20u);
    r7 = r0;
    r9 = r1;
    r0 = _cfg_rd8((r0 + 0x4bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003c23bc; }
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r10 = r0;
    r11 = 0x1u;
    r6 = r0;
    r5 = r0;
    r4 = r0;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
L_003c22b8:;
    r0 = (r8) + ((r4 << 2u));
    r1 = _cfg_rd16((r0 + 0x4eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2310; }
    r0 = _cfg_rd16((r0 + 0x4cu));
    r2 = _cfg_rd8((r7 + 0x48u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C || Z) { goto L_003c2310; }
    r0 = r7;
    r0 = ui_func_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    if (!Z) { goto L_003c2318; }
    r1 = (r8) + ((r6 << 2u));
    r0 = sp;
    r1 = _cfg_rd16((r1 + 0x4cu));
    r0 = (r0) + ((r10 << 2u));
    r2 = (r8) + ((r5 << 2u));
    _cfg_wr16(r0, r1);
    r1 = _cfg_rd16((r2 + 0x4eu));
    r10 = (r10) + (0x1u);
    _cfg_wr16((r0 + 0x2u), r1);
L_003c2310:;
    r5 = (r5) + (0x1u);
    r6 = (r6) + (0x1u);
L_003c2318:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_003c22b8; }
    r6 = 0x0u;
    r4 = r6;
    r8 = sp;
L_003c2330:;
    r5 = (r8) + ((r4 << 2u));
    r1 = _cfg_rd16((r5 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c23ac; }
    r2 = _cfg_rd16(r5);
    r0 = _cfg_rd8((r7 + 0x48u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C || Z) { goto L_003c2384; }
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c2384; }
    r0 = r7;
    r0 = ui_func_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003c2384; }
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = (r0) + ((r6 << 1u));
    r6 = (r6) + (0x1u);
    _cfg_wr16(r0, r1);
L_003c2384:;
    r0 = _cfg_rd8((r7 + 0x48u));
    r1 = _cfg_rd16(r5);
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c23ac; }
    r1 = _cfg_rd16((r5 + 0x2u));
    r0 = r7;
    r0 = ui_func_0026b9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r11 = 0x0u; }
L_003c23ac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_003c2330; }
    r0 = r11;
L_003c23bc:;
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
    return r0;
}
