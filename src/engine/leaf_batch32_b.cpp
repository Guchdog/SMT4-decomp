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

extern "C" u32 __h18_call_002533e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002533e4"); // 0x002533e4
extern "C" u32 __h18_call_002d4e80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d4e80"); // 0x002d4e80
extern "C" u32 __h18_call_0025be50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025be50"); // 0x0025be50
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002533cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002533cc"); // 0x002533cc
extern "C" u32 __h18_call_002d4e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d4e48"); // 0x002d4e48
extern "C" u32 __h18_call_002c24e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c24e4"); // 0x002c24e4
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_0024fe64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0024fe64"); // 0x0024fe64
extern "C" u32 __h18_call_0024fda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0024fda4"); // 0x0024fda4
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_0024f7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f7e8"); // 0x0024f7e8
extern "C" u32 __h18_call_0024f7a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024f7a8"); // 0x0024f7a8
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c1de4"); // 0x002c1de4
extern "C" u32 __h18_call_00247414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00247414"); // 0x00247414
extern "C" u32 __h18_call_002473d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002473d8"); // 0x002473d8
extern "C" u32 __h18_call_0039d8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039d8b8"); // 0x0039d8b8
extern "C" u32 __h18_call_0023b538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b538"); // 0x0023b538
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_00269644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269644"); // 0x00269644
extern "C" u32 __h18_call_00269614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269614"); // 0x00269614
extern "C" u32 __h18_call_00207334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_00207334"); // 0x00207334


extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec


extern "C" u32 __h18_call_001dce70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dce70"); // 0x001dce70
extern "C" u32 __h18_call_001dcec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dcec8"); // 0x001dcec8
extern "C" u32 __h18_call_00211b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211b94"); // 0x00211b94
extern "C" u32 __h18_call_002916b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002916b8"); // 0x002916b8
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450


extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44


extern "C" u32 __h18_call_00225dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225dac"); // 0x00225dac
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_003aff38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aff38"); // 0x003aff38
extern "C" u32 __h18_call_003ea54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ea54c"); // 0x003ea54c
extern "C" u32 __h18_call_003eab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003eab5c"); // 0x003eab5c


extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002ba9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ba9d8"); // 0x002ba9d8
extern "C" u32 __h18_call_002baaa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002baaa4"); // 0x002baaa4
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c74"); // 0x002c0c74
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00239c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239c78"); // 0x00239c78
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398


extern "C" u32 __h18_call_0023466c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023466c"); // 0x0023466c
extern "C" u32 __h18_call_00234738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234738"); // 0x00234738
extern "C" u32 __h18_call_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023dd94"); // 0x0023dd94
extern "C" u32 __h18_call_0023de58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de58"); // 0x0023de58
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_0025c888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c888"); // 0x0025c888
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_0033fb24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033fb24"); // 0x0033fb24
extern "C" u32 __h18_call_0033fd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fd64"); // 0x0033fd64
extern "C" u32 __h18_call_0033fe88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fe88"); // 0x0033fe88
extern "C" u32 __h18_call_00353364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353364"); // 0x00353364


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00226c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226c24"); // 0x00226c24
extern "C" u32 __h18_call_00226d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226d54"); // 0x00226d54
extern "C" u32 __h18_call_00226db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226db4"); // 0x00226db4
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_0023ac88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023ac88"); // 0x0023ac88
extern "C" u32 __h18_call_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c2b0"); // 0x0023c2b0
extern "C" u32 __h18_call_0023c85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c85c"); // 0x0023c85c
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_002861f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Task_func_002861f8"); // 0x002861f8
extern "C" u32 __h18_call_002918c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002918c4"); // 0x002918c4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00294334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294334"); // 0x00294334
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002fdd60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002fdd60"); // 0x002fdd60
extern "C" u32 __h18_call_0030a6f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030a6f4"); // 0x0030a6f4
extern "C" u32 __h18_call_00334a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00334a6c"); // 0x00334a6c
extern "C" u32 __h18_call_0033692c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033692c"); // 0x0033692c
extern "C" u32 __h18_call_00336fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336fdc"); // 0x00336fdc
extern "C" u32 __h18_call_0033854c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033854c"); // 0x0033854c
extern "C" u32 __h18_call_003387b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003387b8"); // 0x003387b8
extern "C" u32 __h18_call_00339404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00339404"); // 0x00339404
extern "C" u32 __h18_call_00339444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00339444"); // 0x00339444
extern "C" u32 __h18_call_0034c9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034c9e0"); // 0x0034c9e0


extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_001e1900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1900"); // 0x001e1900
extern "C" u32 __h18_call_001f71dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f71dc"); // 0x001f71dc
extern "C" u32 __h18_call_0021a3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a3e0"); // 0x0021a3e0
extern "C" u32 __h18_call_00246874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246874"); // 0x00246874
extern "C" u32 __h18_call_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908"); // 0x00246908
extern "C" u32 __h18_call_002497d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002497d0"); // 0x002497d0
extern "C" u32 __h18_call_00249824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249824"); // 0x00249824
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_0024c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c584"); // 0x0024c584
extern "C" u32 __h18_call_0024c5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5b0"); // 0x0024c5b0
extern "C" u32 __h18_call_0025cb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cb28"); // 0x0025cb28
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_002a2ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2ea0"); // 0x002a2ea0
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b90a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b90a8"); // 0x002b90a8
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30



extern "C" u32 __h18_call_0015f77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015f77c"); // 0x0015f77c
extern "C" u32 __h18_call_001e192c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e192c"); // 0x001e192c
extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00226c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226c24"); // 0x00226c24
extern "C" u32 __h18_call_00226d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226d54"); // 0x00226d54
extern "C" u32 __h18_call_002278e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002278e4"); // 0x002278e4
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ad74"); // 0x0022ad74
extern "C" u32 __h18_call_00231178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231178"); // 0x00231178
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_0023a308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a308"); // 0x0023a308
extern "C" u32 __h18_call_0023bc5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023bc5c"); // 0x0023bc5c
extern "C" u32 __h18_call_0023bcfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023bcfc"); // 0x0023bcfc
extern "C" u32 __h18_call_0023c318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c318"); // 0x0023c318
extern "C" u32 __h18_call_0023c6c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c6c0"); // 0x0023c6c0
extern "C" u32 __h18_call_0023c85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c85c"); // 0x0023c85c
extern "C" u32 __h18_call_0023d558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d558"); // 0x0023d558
extern "C" u32 __h18_call_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023dd94"); // 0x0023dd94
extern "C" u32 __h18_call_0023ebf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ebf0"); // 0x0023ebf0
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_0023f3d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f3d8"); // 0x0023f3d8
extern "C" u32 __h18_call_00240618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00240618"); // 0x00240618
extern "C" u32 __h18_call_00242964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00242964"); // 0x00242964
extern "C" u32 __h18_call_00243234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243234"); // 0x00243234
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_0024c7b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c7b4"); // 0x0024c7b4
extern "C" u32 __h18_call_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ddb0"); // 0x0024ddb0
extern "C" u32 __h18_call_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ec64"); // 0x0024ec64
extern "C" u32 __h18_call_0024f1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024f1f8"); // 0x0024f1f8
extern "C" u32 __h18_call_0024ff28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ff28"); // 0x0024ff28
extern "C" u32 __h18_call_0024ffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ffbc"); // 0x0024ffbc
extern "C" u32 __h18_call_00250108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250108"); // 0x00250108
extern "C" u32 __h18_call_002502e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002502e8"); // 0x002502e8
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_002508c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002508c0"); // 0x002508c0
extern "C" u32 __h18_call_00250960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250960"); // 0x00250960
extern "C" u32 __h18_call_00253fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253fa0"); // 0x00253fa0
extern "C" u32 __h18_call_002541d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002541d4"); // 0x002541d4
extern "C" u32 __h18_call_002544fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002544fc"); // 0x002544fc
extern "C" u32 __h18_call_00254514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254514"); // 0x00254514
extern "C" u32 __h18_call_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025452c"); // 0x0025452c
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80"); // 0x00256b80
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_002594f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002594f0"); // 0x002594f0
extern "C" u32 __h18_call_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70"); // 0x00259b70
extern "C" u32 __h18_call_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259d6c"); // 0x00259d6c
extern "C" u32 __h18_call_0025cc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0025cc14"); // 0x0025cc14
extern "C" u32 __h18_call_00262664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262664"); // 0x00262664
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026f0d8"); // 0x0026f0d8
extern "C" u32 __h18_call_0026f294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026f294"); // 0x0026f294
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd9c"); // 0x0028cd9c
extern "C" u32 __h18_call_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028efe0"); // 0x0028efe0
extern "C" u32 __h18_call_0028f134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f134"); // 0x0028f134
extern "C" u32 __h18_call_0028f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f15c"); // 0x0028f15c
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00290374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290374"); // 0x00290374
extern "C" u32 __h18_call_00290410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290410"); // 0x00290410
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_002904ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904ec"); // 0x002904ec
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002918c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002918c4"); // 0x002918c4
extern "C" u32 __h18_call_00292e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e88"); // 0x00292e88
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc"); // 0x00295cbc
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297848"); // 0x00297848
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ad98"); // 0x0029ad98
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a30a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a30a8"); // 0x002a30a8
extern "C" u32 __h18_call_002a31a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a31a8"); // 0x002a31a8
extern "C" u32 __h18_call_002a32bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a32bc"); // 0x002a32bc
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002af630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002af630"); // 0x002af630
extern "C" u32 __h18_call_002b2530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2530"); // 0x002b2530
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b49a0"); // 0x002b49a0
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b9100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9100"); // 0x002b9100
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc9d8"); // 0x002bc9d8
extern "C" u32 __h18_call_002bce44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bce44"); // 0x002bce44
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8"); // 0x002bf6c8
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0144"); // 0x002c0144
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3618"); // 0x002c3618
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002cf06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cf06c"); // 0x002cf06c
extern "C" u32 __h18_call_002ebf64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ebf64"); // 0x002ebf64
extern "C" u32 __h18_call_0033832c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033832c"); // 0x0033832c
extern "C" u32 __h18_call_0033fd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fd64"); // 0x0033fd64
extern "C" u32 __h18_call_0033fe88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fe88"); // 0x0033fe88
extern "C" u32 __h18_call_0034cb90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034cb90"); // 0x0034cb90
extern "C" u32 __h18_call_003522ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003522ec"); // 0x003522ec
extern "C" u32 __h18_call_003523d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003523d8"); // 0x003523d8
extern "C" u32 __h18_call_0035256c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035256c"); // 0x0035256c
extern "C" u32 __h18_call_00352b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00352b30"); // 0x00352b30
extern "C" u32 __h18_call_00354d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354d98"); // 0x00354d98
extern "C" u32 __h18_call_00354f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354f64"); // 0x00354f64
extern "C" u32 __h18_call_00387e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00387e88"); // 0x00387e88
extern "C" u32 __h18_call_0039fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fde4"); // 0x0039fde4
extern "C" u32 __h18_call_003ade5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ade5c"); // 0x003ade5c


extern "C" void AsdMemory_func_002c23f8();
extern "C" void AsdSequence_func_002c59b8();
extern "C" void AsdTexture_func_002bd940();
extern "C" void EftLoadFile_func_00249fac();
extern "C" void Task_func_002861f8();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void Tbb_GetSubTable();
extern "C" void battle_func_00226db4();
extern "C" void battle_func_002278e4();
extern "C" void battle_func_0023c318();
extern "C" void battle_func_0023c6c0();
extern "C" void battle_func_0023f3d8();
extern "C" void battle_func_00250800();
extern "C" void battle_func_002508c0();
extern "C" void battle_func_002553ec();
extern "C" void battle_func_00256b80();
extern "C" void battle_func_002934d4();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002ae464();
extern "C" void battle_func_002c45b8();
extern "C" void btlActionReflect_func_00226b2c();
extern "C" void camp_func_00231d60();
extern "C" void camp_func_0023ebf0();
extern "C" void camp_func_002473d8();
extern "C" void camp_func_002475e4();
extern "C" void camp_func_0024ddb0();
extern "C" void camp_func_0024ec64();
extern "C" void camp_func_0024f7a8();
extern "C" void camp_func_00253fa0();
extern "C" void camp_func_002840b8();
extern "C" void camp_func_002883bc();
extern "C" void camp_func_0028cd9c();
extern "C" void camp_func_0028fde4();
extern "C" void camp_func_00298fc4();
extern "C" void camp_func_0029d8c0();
extern "C" void camp_func_0029da10();
extern "C" void camp_func_0029e2f4();
extern "C" void camp_func_0029fae8();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002a8a1c();
extern "C" void camp_func_002b4854();
extern "C" void camp_func_002b88c4();
extern "C" void camp_func_002b8ce4();
extern "C" void camp_func_002b9008();
extern "C" void camp_func_002b9094();
extern "C" void camp_func_002b90a8();
extern "C" void camp_func_002b9100();
extern "C" void camp_func_002b9220();
extern "C" void camp_func_002b9364();
extern "C" void camp_func_002ba9d8();
extern "C" void* camp_func_002bdac0(void* object, u32 mode, u32 selector);
extern "C" void camp_func_002bf030();
extern "C" void camp_func_002bf6c8();
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_002c0144();
extern "C" void camp_func_002c4450();
extern "C" void camp_func_002d4e48();
extern "C" void camp_func_002d4e80();
extern "C" void camp_func_0033fd64();
extern "C" void camp_func_0033fe88();
extern "C" void camp_func_00387e88();
extern "C" void effGeometry_func_00207334();
extern "C" void effParts_func_0024fda4();
extern "C" void effParts_func_0024fe64();
extern "C" void effParts_func_0025cc14();
extern "C" void engine_func_001e1900();
extern "C" void engine_func_001e192c();
extern "C" void engine_func_001f71dc();
extern "C" void engine_func_0021a3e0();
extern "C" void engine_func_0023466c();
extern "C" void engine_func_00234738();
extern "C" void engine_func_00239c78();
extern "C" void engine_func_0023ac88();
extern "C" void engine_func_0023c85c();
extern "C" void engine_func_0023d558();
extern "C" void engine_func_00242964();
extern "C" void engine_func_00246874();
extern "C" void engine_func_00246908();
extern "C" void engine_func_00247414();
extern "C" void engine_func_0024a80c();
extern "C" void engine_func_0024c584();
extern "C" void engine_func_0024c5b0();
extern "C" void engine_func_002502e8();
extern "C" void engine_func_00256c3c();
extern "C" void engine_func_0025be50();
extern "C" void engine_func_0025c888();
extern "C" void engine_func_00269614();
extern "C" void engine_func_00269644();
extern "C" void engine_func_0027e92c();
extern "C" void engine_func_00289640();
extern "C" void engine_func_00294334();
extern "C" void engine_func_00296f60();
extern "C" void engine_func_00299558();
extern "C" void engine_func_002a06c8();
extern "C" void engine_func_002a1578();
extern "C" void engine_func_002a30a8();
extern "C" void engine_func_002a31a8();
extern "C" void engine_func_002a32bc();
extern "C" void engine_func_002aa7f4();
extern "C" void engine_func_002ac350();
extern "C" void engine_func_002ac384();
extern "C" void engine_func_002ac3b8();
extern "C" void engine_func_002b47cc();
extern "C" void engine_func_002b49a0();
extern "C" void engine_func_002bab5c();
extern "C" void engine_func_002bad80();
extern "C" void engine_func_002bb09c();
extern "C" void engine_func_002bc9d8();
extern "C" void engine_func_002bf86c();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c0c74();
extern "C" void engine_func_002c1f28();
extern "C" void engine_func_002c24e4();
extern "C" void engine_func_002c2b1c();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c34a4();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_002c4360();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c5ab8();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_00353364();
extern "C" void engine_func_003ea54c();
extern "C" void func_0015f77c();
extern "C" void func_001dce70();
extern "C" void func_001dcec8();
extern "C" void func_00211b94();
extern "C" void func_00225dac();
extern "C" void func_00226c24();
extern "C" void func_00226d54();
extern "C" void func_0022ad74();
extern "C" void func_00238308();
extern "C" void func_00238c44();
extern "C" void func_0023a308();
extern "C" void func_0023b538();
extern "C" void func_0023bc5c();
extern "C" void func_0023bcfc();
extern "C" void func_0023c2b0();
extern "C" void func_0023dd94();
extern "C" void func_00240618();
extern "C" void func_0024c7b4();
extern "C" void func_0024f1f8();
extern "C" void func_0024ff28();
extern "C" void func_0024ffbc();
extern "C" void func_00250108();
extern "C" void func_00250614();
extern "C" void func_00250960();
extern "C" void func_002541d4();
extern "C" void func_00259b70();
extern "C" void func_00259d6c();
extern "C" void func_00262664();
extern "C" void func_00269e54();
extern "C" void func_0026f294();
extern "C" void func_002916b8();
extern "C" void func_00297848();
extern "C" void func_002af630();
extern "C" void func_002baaa4();
extern "C" void func_002bce44();
extern "C" void func_002c3618();
extern "C" void func_002c3714();
extern "C" void func_002cf06c();
extern "C" void func_002ebf64();
extern "C" void func_0030a6f4();
extern "C" void func_0033692c();
extern "C" void func_00336fdc();
extern "C" void func_0033832c();
extern "C" void func_0034c9e0();
extern "C" void func_0034cb90();
extern "C" void func_003522ec();
extern "C" void func_003523d8();
extern "C" void func_0035256c();
extern "C" void func_00354d98();
extern "C" void func_00354f64();
extern "C" void func_0039fde4();
extern "C" void func_003ade5c();
extern "C" void func_003aff38();
extern "C" void func_003eab5c();
extern "C" void script_vm_func_0023de58();
extern "C" void script_vm_func_0023ec3c();
extern "C" void script_vm_func_0024f7e8();
extern "C" void script_vm_func_002533cc();
extern "C" void script_vm_func_002533e4();
extern "C" void script_vm_func_0025452c();
extern "C" void script_vm_func_0025506c();
extern "C" void script_vm_func_00255398();
extern "C" void script_vm_func_002594f0();
extern "C" void script_vm_func_0027e628();
extern "C" void script_vm_func_0027e668();
extern "C" void script_vm_func_0027eb98();
extern "C" void script_vm_func_00282e6c();
extern "C" void script_vm_func_002899c4();
extern "C" void script_vm_func_0028efe0();
extern "C" void script_vm_func_0028f134();
extern "C" void script_vm_func_0028f15c();
extern "C" void script_vm_func_00290374();
extern "C" void script_vm_func_00290410();
extern "C" void script_vm_func_002904d0();
extern "C" void script_vm_func_002904ec();
extern "C" void script_vm_func_00290694();
extern "C" void script_vm_func_00292e88();
extern "C" void script_vm_func_00295cbc();
extern "C" void script_vm_func_002961cc();
extern "C" void script_vm_func_00296d8c();
extern "C" void script_vm_func_00299000();
extern "C" void script_vm_func_002990bc();
extern "C" void script_vm_func_0029c660();
extern "C" void script_vm_func_002a7aa0();
extern "C" void script_vm_func_002aeb2c();
extern "C" void script_vm_func_002b49d8();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_002b6700();
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void script_vm_func_002b90e0();
extern "C" void script_vm_func_002bd25c();
extern "C" void script_vm_func_002bd3ec();
extern "C" void script_vm_func_002bf9e8();
extern "C" void script_vm_func_002c0128();
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002c1de4();
extern "C" void script_vm_func_003387b8();
extern "C" void script_vm_func_0033fb24();
extern "C" void script_vm_func_0039d8b8();
extern "C" void shop_func_0022a60c();
extern "C" void ui_func_00231178();
extern "C" void ui_func_00243234();
extern "C" void ui_func_002497d0();
extern "C" void ui_func_00249824();
extern "C" void ui_func_002544fc();
extern "C" void ui_func_00254514();
extern "C" void ui_func_0025cb28();
extern "C" void ui_func_00262b60();
extern "C" void ui_func_0026f0d8();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_0027dd20();
extern "C" void ui_func_00282b94();
extern "C" void ui_func_002918c4();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_0029ad98();
extern "C" void ui_func_002a2ea0();
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex);
extern "C" void ui_func_002acd38();
extern "C" void ui_func_002b2530();
extern "C" s32 ui_func_002b902c(u32 id);
extern "C" void ui_func_002bcf58();
extern "C" void ui_func_002bef7c();
extern "C" void ui_func_002bf9f0();
extern "C" s32 ui_func_002bffbc(u32 id);
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_002fdd60();
extern "C" void ui_func_00334a6c();
extern "C" void ui_func_0033854c();
extern "C" void ui_func_00339404();
extern "C" void ui_func_00339444();
extern "C" void ui_func_00352b30();
extern "C" void unite_func_002338ac();

// DECOMP_FUNC(0x002008b4, 248)
extern "C" u32 __h18_lift_002008b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002008b4");
extern "C" u32 __h18_lift_002008b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43e170u;
    r4 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020098c; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_00200900; }
    r4 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(r6, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00200900:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0020099c; }
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0020095c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00200964; }
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0x8u), r1); }
    if (!Z) { _cfg_wr32((r0 + 0xcu), r1); }
    r1 = 0x1u;
    r0 = (r0) + (0x38u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x1000181u;
    /* nop */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0020099c;
L_0020095c:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0020099c; }
L_00200964:;
    r4 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r5 = 0x1u;
    _cfg_wr32(r6, r7);
    goto L_0020099c;
L_0020098c:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
L_0020099c:;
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
// DECOMP_FUNC(0x00202f58, 288)
extern "C" u32 __h18_lift_00202f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00202f58");
extern "C" u32 __h18_lift_00202f58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x200u);
    r5 = r0;
    r0 = _cfg_rd8s((r6 + 0xe7u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = 0x4u; }
    if (N == V) { _cfg_wr8((r5 + 0x2e7u), r0); }
    r0 = _cfg_rd8s((r6 + 0xe7u));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N != V) { r2 = (r0) + ((r0 << 4u)); }
    if (N != V) { r2 = (r1) + ((r2 << 2u)); }
    if (N == V) { goto L_00203060; }
L_00202f90:;
    r12 = (r0) + (r4);
    r3 = _cfg_rd32((r2 + 0x28u));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x28u));
    r3 = (r12) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x32cu), r3);
    if (Z || (N != V)) { goto L_00203064; }
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd16((r0 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00203004; }
    r2 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0xe7u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x48u));
    r1 = s[0];
    r1 = (r2) - (r1);
    _cfg_wr16((r0 + 0x48u), r1);
L_00203004:;
    r0 = _cfg_rd8s((r6 + 0xe7u));
    r1 = (r0) + (r4);
    r2 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r1 << 4u));
    r2 = (r5) + ((r2 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r2 + 0x28u));
    r3 = _cfg_rd16s((r2 + 0x48u));
    r4 = _cfg_rd32((r0 + 0x28u));
    r2 = _cfg_rd16s((r0 + 0x48u));
    r12 = (r4) - (r12);
    r2 = (r2) - (r3);
    s[1] = r12;
    s[0] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x230u), s[2]);
    r0 = _cfg_rd16s((r0 + 0x48u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x25cu), s[0]);
    _cfg_wr8((r5 + 0x2e7u), r1);
L_00203060:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00203064:;
    r4 = (r4) + (0x1u);
    r3 = (r0) + (r4);
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00202f90; }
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
// DECOMP_FUNC(0x00203078, 288)
extern "C" u32 __h18_lift_00203078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203078");
extern "C" u32 __h18_lift_00203078(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x200u);
    r5 = r0;
    r0 = _cfg_rd8s((r6 + 0xe8u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = 0x4u; }
    if (N == V) { _cfg_wr8((r5 + 0x2e8u), r0); }
    r0 = _cfg_rd8s((r6 + 0xe8u));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N != V) { r2 = (r0) + ((r0 << 4u)); }
    if (N != V) { r2 = (r1) + ((r2 << 2u)); }
    if (N == V) { goto L_00203180; }
L_002030b0:;
    r12 = (r0) + (r4);
    r3 = _cfg_rd32((r2 + 0x2cu));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x2cu));
    r3 = (r12) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x330u), r3);
    if (Z || (N != V)) { goto L_00203184; }
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd16((r0 + 0x4au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00203124; }
    r2 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0xe8u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x4au));
    r1 = s[0];
    r1 = (r2) - (r1);
    _cfg_wr16((r0 + 0x4au), r1);
L_00203124:;
    r0 = _cfg_rd8s((r6 + 0xe8u));
    r1 = (r0) + (r4);
    r2 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r1 << 4u));
    r2 = (r5) + ((r2 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r2 + 0x2cu));
    r3 = _cfg_rd16s((r2 + 0x4au));
    r4 = _cfg_rd32((r0 + 0x2cu));
    r2 = _cfg_rd16s((r0 + 0x4au));
    r12 = (r4) - (r12);
    r2 = (r2) - (r3);
    s[1] = r12;
    s[0] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x234u), s[2]);
    r0 = _cfg_rd16s((r0 + 0x4au));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x260u), s[0]);
    _cfg_wr8((r5 + 0x2e8u), r1);
L_00203180:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00203184:;
    r4 = (r4) + (0x1u);
    r3 = (r0) + (r4);
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002030b0; }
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
// DECOMP_FUNC(0x00203198, 288)
extern "C" u32 __h18_lift_00203198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203198");
extern "C" u32 __h18_lift_00203198(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x200u);
    r5 = r0;
    r0 = _cfg_rd8s((r6 + 0xe9u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { r0 = 0x4u; }
    if (N == V) { _cfg_wr8((r5 + 0x2e9u), r0); }
    r0 = _cfg_rd8s((r6 + 0xe9u));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N != V) { r2 = (r0) + ((r0 << 4u)); }
    if (N != V) { r2 = (r1) + ((r2 << 2u)); }
    if (N == V) { goto L_002032a0; }
L_002031d0:;
    r12 = (r0) + (r4);
    r3 = _cfg_rd32((r2 + 0x30u));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x30u));
    r3 = (r12) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x334u), r3);
    if (Z || (N != V)) { goto L_002032a4; }
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00203244; }
    r2 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0xe9u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r0) + (r4);
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x4cu));
    r1 = s[0];
    r1 = (r2) - (r1);
    _cfg_wr16((r0 + 0x4cu), r1);
L_00203244:;
    r0 = _cfg_rd8s((r6 + 0xe9u));
    r1 = (r0) + (r4);
    r2 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r1 << 4u));
    r2 = (r5) + ((r2 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r12 = _cfg_rd32((r2 + 0x30u));
    r3 = _cfg_rd16s((r2 + 0x4cu));
    r4 = _cfg_rd32((r0 + 0x30u));
    r2 = _cfg_rd16s((r0 + 0x4cu));
    r12 = (r4) - (r12);
    r2 = (r2) - (r3);
    s[1] = r12;
    s[0] = r2;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x238u), s[2]);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x264u), s[0]);
    _cfg_wr8((r5 + 0x2e9u), r1);
L_002032a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002032a4:;
    r4 = (r4) + (0x1u);
    r3 = (r0) + (r4);
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002031d0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00205404, 548)
extern "C" u32 __h18_lift_00205404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00205404");
extern "C" u32 __h18_lift_00205404(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r2;
    r9 = r3;
    r4 = 0x0u;
    r2 = 0x4u;
    r0 = (r1) + (0x3au);
L_00205420:;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020543c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r3, r1); }
L_0020543c:;
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205458; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r3, r1); }
L_00205458:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_00205420; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r12 = r0;
    r0 = (r0) + (0x32u);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020548c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r2, r1); }
L_0020548c:;
    r0 = (r0) + (0x2u);
    r2 = 0x3u;
    r1 = _cfg_rd16((r0 + 0x2u));
L_00205498:;
    r3 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002054b4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r6, r1); }
L_002054b4:;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002054d0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r6, r3); }
L_002054d0:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00205498; }
    r0 = _cfg_rd16((r12 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002054f4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r1, r0); }
L_002054f4:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = r0;
    r6 = 0x0u;
    r10 = 0x1u;
L_00205508:;
    r0 = (r7) + (r6);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00205620; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = r0;
    if (Z) { goto L_00205580; }
    r2 = _cfg_rd32(r8);
    r0 = _cfg_rd16((r1 + 0x46u));
    r12 = 0x0u;
    r12 = (r12) ^ (r12);
    r3 = (((r2 << 17u)) >= 32u ? 0u : ((r3) << (((r2 << 17u)) & 31u)));
    r3 = (((r3 >> 17u)) >= 32u ? 0u : ((r3) >> (((r3 >> 17u)) & 31u)));
    r3 = (r3) ^ (r0);
    r3 = (r3) | (r12); _cfg_logic_f(r3, N, Z);
    if (Z) { (void)_cfg_sub_f(r10, (r2 >> 30u), N, Z, C, V); }
    if (Z) { goto L_00205614; }
    r2 = (((r2 << 2u)) >= 32u ? 0u : ((r2) << (((r2 << 2u)) & 31u)));
    r3 = 0x0u;
    r0 = (r0) ^ ((r2 >> 17u));
    r2 = (r3) ^ (r3);
    r0 = (r0) | (r2); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00205580; }
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (((r2 << 30u)) >= 32u ? 0u : ((r2) << (((r2 << 30u)) & 31u)));
    r0 = (r2) | ((r0 >> 2u));
    (void)_cfg_sub_f(r10, (r0 >> 30u), N, Z, C, V);
    if (Z) { goto L_00205614; }
L_00205580:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_002055c8; }
    r11 = _cfg_rd16((r1 + 0x46u));
    r12 = 0x0u;
    r3 = 0xcu;
    r0 = (r9) + (0x2u);
    r2 = (r9) + (0x1au);
L_0020559c:;
    lr = _cfg_rd16(r0);
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(lr, r11, N, Z, C, V);
    if (Z) { lr = _cfg_rd8(r2); }
    r2 = (r2) + (0x1u);
    if (Z) { (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V); }
    if (Z) { r12 = 0x1u; }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020559c; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00205614; }
L_002055c8:;
    r2 = 0x4u;
    r0 = (r1) + (0x32u);
L_002055d0:;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002055ec; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r3, r1); }
L_002055ec:;
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205608; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r5) + ((r4 << 1u)); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr16(r3, r1); }
L_00205608:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_002055d0; }
L_00205614:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00205508; }
L_00205620:;
    r0 = r4;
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
// DECOMP_FUNC(0x0020592c, 356)
extern "C" u32 __h18_lift_0020592c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020592c");
extern "C" u32 __h18_lift_0020592c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd8((r4 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020597c; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = (~(0x0u));
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
L_0020597c:;
    r5 = 0x0u;
L_00205980:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002059b4; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    r0 = (r4) + ((r5 << 2u));
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x6ccu));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
L_002059b4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00205980; }
    r5 = 0x0u;
L_002059c4:;
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002059f4; }
    r1 = _cfg_rd16((r4 + 0x36u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    r0 = (r4) + ((r5 << 2u));
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
L_002059f4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002059c4; }
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_00205a40; }
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r5 = (r5) + (0x2c8u);
    r0 = _cfg_rd32((r0 + 0x44u));
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = r4;
    /* nop */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00205a40:;
    r0 = (r4) + ((r5 << 3u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00205a78; }
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x44u));
    r7 = r0;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = r7;
    /* nop */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
L_00205a78:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00205a40; }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0020d9ac, 548)
extern "C" u32 __h18_lift_0020d9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d9ac");
extern "C" u32 __h18_lift_0020d9ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r5 = 0x0u;
    r0 = __h18_call_002533e4(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0020da0c; }
L_0020d9cc:;
    r0 = r5;
    r0 = __h18_call_002d4e80(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r0);
    r2 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0020d9f8; }
    r1 = _cfg_rd32((r6 + 0x3ecu));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16s((r0 + 0x2u)); }
    _cfg_wr32((r6 + 0x218u), r1);
    goto L_0020da0c;
L_0020d9f8:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_002533e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0020d9cc; }
L_0020da0c:;
    r0 = _cfg_rd32((r6 + 0x3ecu));
    r7 = 0x447e88u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r6 + 0x218u)); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020da40; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0020da5c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0020da78; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0020daac; }
    goto L_0020da94;
L_0020da40:;
    r0 = (r6) + (0x298u);
    r2 = 0x1c0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x164u), r0);
    goto L_0020daac;
L_0020da5c:;
    r0 = (r6) + (0x2a0u);
    r2 = 0x1c0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x164u), r0);
    goto L_0020daac;
L_0020da78:;
    r0 = (r6) + (0x2a8u);
    r2 = 0x1c0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x164u), r0);
    goto L_0020daac;
L_0020da94:;
    r0 = (r6) + (0x2b0u);
    r2 = 0x1c0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x164u), r0);
L_0020daac:;
    r0 = _cfg_rd32(r7);
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x164u));
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r5 = 0x0u;
    r2 = 0x1c0u;
    r0 = _cfg_rd32((r0 + 0x164u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (~(0x0u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32(r7);
    _cfg_wr32((r0 + 0x168u), r5);
    r0 = (r0 + 0x168u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r6) + (0x2b8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x178u), r0);
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r2 = 0x1c0u;
    r0 = _cfg_rd32((r0 + 0x178u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = (r6) + (0x2c0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r1 + 0x17cu), r0);
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x17cu));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = __h18_call_002533cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0020dbac; }
L_0020db80:;
    r0 = r5;
    r0 = __h18_call_002d4e48(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r0);
    r2 = _cfg_rd16((r4 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0020dbb0; }
    r1 = _cfg_rd32((r6 + 0x3f0u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16s((r0 + 0x2u)); }
    if (Z) { _cfg_wr32((r6 + 0x21cu), r0); }
    if (!Z) { _cfg_wr32((r6 + 0x21cu), r1); }
L_0020dbac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0020dbb0:;
    r5 = (r5) + (0x1u);
    r0 = __h18_call_002533cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0020db80; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00210278, 236)
extern "C" u32 __h18_lift_00210278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00210278");
extern "C" u32 __h18_lift_00210278(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x1u;
    r6 = 0x465210u;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { goto L_0021034c; }
    r0 = __h18_call_002c3618(r0, r1, r2, r3);
    r0 = __h18_call_00354d98(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r1 = (r5) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r5;
    if (N == V) { r0 = 0x1u; }
    if (N == V) { _cfg_wr8(r6, r0); }
    if (N == V) { goto L_00210348; }
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_002102e4; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0x154u, N, Z, C, V);
    if (N != V) { goto L_002102e4; }
    (void)_cfg_sub_f(r2, 0x168u, N, Z, C, V);
    if (N != V) { goto L_00210328; }
L_002102e4:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00210308; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0x168u, N, Z, C, V);
    if (N != V) { goto L_00210308; }
    r3 = 0x185u;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00210328; }
L_00210308:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00210350; }
    r2 = 0x186u;
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x190u, N, Z, C, V); }
    if (N == V) { goto L_00210350; }
L_00210328:;
    r0 = (((r0 << 22u)) >= 32u ? 0u : ((r0) << (((r0 << 22u)) & 31u)));
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x154u, N, Z, C, V);
    if (N != V) { goto L_00210344; }
    (void)_cfg_sub_f(r0, 0x168u, N, Z, C, V);
    if (N != V) { r4 = 0x3u; }
    if (N != V) { goto L_00210348; }
L_00210344:;
    r4 = 0x4u;
L_00210348:;
    r0 = r4;
L_0021034c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00210350:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
// DECOMP_FUNC(0x00210640, 280)
extern "C" u32 __h18_lift_00210640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210640");
extern "C" u32 __h18_lift_00210640(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e3f64u;
    r0 = (r4) + (0x0u);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210660; }
L_00210658:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00210658; }
L_00210660:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0021069c; }
    { u32 _a = (r4 + 0x4u); u32 _wb = (r4 + 0x4u); r1 = _cfg_rd32(_a); r4 = _wb; }
    r2 = 0x4u;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r2) + ((r0 << 3u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r1 + r0));
    r1 = r2;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0021069c:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002106bc; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_002106bc:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xcu));
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002106e8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_002106e8:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { _cfg_wr32((r4 + 0xcu), r0); }
    r0 = 0x4u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00210718; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) - (0x19u);
    _cfg_wr32((r4 + 0xcu), r0);
L_00210718:;
    r0 = 0x3u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xcu));
    if (!Z) { r0 = (r0) + (0x19u); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r0); }
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (C) { r0 = (r1) - (0x1u); }
    if (C) { _cfg_wr32((r4 + 0xcu), r0); }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00212024, 260)
extern "C" u32 __h18_lift_00212024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00212024");
extern "C" u32 __h18_lift_00212024(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r9 = 0x43e128u;
    r0 = __h18_call_002cf06c(r0, r1, r2, r3);
    r6 = r0;
    r2 = 0x0u;
    r1 = r5;
    r0 = __h18_call_002b49a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00212118; }
    r4 = _cfg_rd32(r9);
    r10 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = 0x1u;
    r8 = 0x1eu;
    _cfg_wr8((r4 + 0x21u), r10);
    if (Z) { goto L_002120f4; }
    _cfg_wr8((r4 + 0x21u), r7);
    r0 = 0x3u;
    _cfg_wr32((sp + 0x8u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r0 = __h18_call_002594f0(r0, r1, r2, r3);
    r1 = 0x441d8000u;
    r0 = s[0];
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0]))); }
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x22u), r10); }
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0x22u), r7); }
    r1 = 0x2u;
    r0 = (r4) + (0xd0u);
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x14u), s[0]); }
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0xd0u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (r0) + (r1);
    r0 = (r0) + (0x2au);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x1cu), r0);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    _cfg_wr32((r4 + 0x10u), r8);
L_002120f4:;
    r4 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x44u);
    _cfg_wr32((r4 + 0x8u), r7);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x23u), r7);
    _cfg_wr8((r4 + 0x20u), r7);
    _cfg_wr32((r4 + 0x10u), r8);
L_00212118:;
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
// DECOMP_FUNC(0x00215958, 56)
extern "C" u32 __h18_lift_00215958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00215958");
extern "C" u32 __h18_lift_00215958(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x43e0b8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_0021597c; }
    _cfg_wr8(r2, r1);
    r0 = 0x1u;
    _cfg_wr32((r2 + 0x4u), r1);
    _cfg_wr8((r2 + 0x1u), r0);
    return r0;
L_0021597c:;
    _cfg_wr8(r2, r1);
    _cfg_wr32((r2 + 0x4u), r1);
    _cfg_wr8((r2 + 0x1u), r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00219164, 348)
extern "C" u32 __h18_lift_00219164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00219164");
extern "C" u32 __h18_lift_00219164(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r1 << 17u);
    r0 = (r0 >> 17u);
    r5 = (r5 >> 17u);
    r9 = r5;
    r8 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r10 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00219214; }
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r9;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r5 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_00219214; }
    r0 = _cfg_rd8((r5 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_00219214; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_00219214:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002192b8; }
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
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002192b8; }
    r0 = r7;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002192b8; }
    r0 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002192b8; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002192b8:;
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
// DECOMP_FUNC(0x002192c0, 204)
extern "C" u32 __h18_lift_002192c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002192c0");
extern "C" u32 __h18_lift_002192c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r6);
    r4 = 0x0u;
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    r1 = (r0) & ~(r7); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = 0x1u; }
    r0 = (r7) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0021934c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00219384; }
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00219388; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219388; }
    r1 = _cfg_rd8((r4 + 0x6u));
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_00219344; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_00219384; }
    goto L_00219354;
L_00219344:;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_00219354; }
L_0021934c:;
    r4 = (~(0x0u));
    goto L_00219384;
L_00219354:;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    r4 = 0x0u;
    if (Z) { goto L_00219384; }
    r0 = _cfg_rd16((r0 + 0x4u));
    r1 = _cfg_rd16((r5 + 0x4u));
    r4 = (r0) - (r1);
L_00219384:;
    r0 = r4;
L_00219388:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0021a280, 236)
extern "C" u32 __h18_lift_0021a280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParticle_func_0021a280");
extern "C" u32 __h18_lift_0021a280(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x4cu));
    r7 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0x8u)); }
    r0 = _cfg_rd32((r4 + 0x38u));
    if (Z) { r6 = _cfg_rd32(r4); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021a2e4; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!C || Z) { goto L_0021a2d0; }
L_0021a2b8:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = __h18_call_002c24e4(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_0021a2b8; }
L_0021a2d0:;
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
L_0021a2e4:;
    r5 = (r6 << 2u); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0021a35c; }
    r1 = 0x242u;
    r0 = 0x410194u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = r7;
    r0 = __h18_call_0024fe64(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r5 = 0x1u;
    _cfg_wr32(r1, r0);
    if (!C || Z) { goto L_0021a35c; }
L_0021a33c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0024fda4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r1 + (r5 << 2u)), r0);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_0021a33c; }
L_0021a35c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0021df78, 220)
extern "C" u32 __h18_lift_0021df78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021df78");
extern "C" u32 __h18_lift_0021df78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x8u;
    r7 = 0x0u;
    r6 = 0x447e10u;
L_0021df88:;
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 3u));
    r0 = _cfg_rd32(r6);
    r5 = (r0) + ((r1 << 2u));
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x114u);
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021dfc4; }
    r0 = _cfg_rd32((r5 + 0x20u));
    _cfg_wr8(r5, r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021dfc4; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x20u), r7);
L_0021dfc4:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!N) { goto L_0021df88; }
    r4 = 0x2u;
L_0021dfd0:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 3u));
    r5 = (r0) + ((r1 << 2u));
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2a0u);
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e00c; }
    r0 = _cfg_rd32((r5 + 0x20u));
    _cfg_wr8(r5, r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e00c; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x20u), r7);
L_0021e00c:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!N) { goto L_0021dfd0; }
    r2 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = r1;
L_0021e020:;
    r3 = (r1) + ((r1 << 4u));
    r1 = (r1) + (0x1u);
    r3 = (r2) + ((r3 << 2u));
    r12 = (r1) + ((r1 << 4u));
    r0 = (r0) + (0x2u);
    r12 = (r2) + ((r12 << 2u));
    _cfg_wr8((r3 + 0x14u), r7);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr8((r12 + 0x14u), r7);
    if (N != V) { goto L_0021e020; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0021e6f8, 440)
extern "C" u32 __h18_lift_0021e6f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021e6f8");
extern "C" u32 __h18_lift_0021e6f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x20u;
    r11 = r1;
    r10 = 0x44cd88u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r10);
    _cfg_wr8((r2 + 0x14u), r1);
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { goto L_0021e848; }
    r0 = _cfg_add_f(r5, (r4 << 2u), N, Z, C, V);
    if (Z) { goto L_0021e848; }
    r4 = _cfg_rd16(r0);
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00387e88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e818; }
L_0021e75c:;
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0021e848; }
    r9 = 0x0u;
    r7 = r9;
    r4 = r9;
L_0021e770:;
    r6 = (r5) + ((r4 << 3u));
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e7a4; }
    r0 = _cfg_rd16((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e79c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021e7a4; }
L_0021e79c:;
    r0 = _cfg_rd16((r6 + 0x2u));
    r7 = (r7) + (r0);
L_0021e7a4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021e770; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e848; }
    r0 = (r7) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r7 = 0x0u;
    r8 = r0;
    r4 = r7;
L_0021e7d0:;
    r6 = (r5) + ((r4 << 3u));
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e850; }
    r0 = _cfg_rd16((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e7fc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021e850; }
L_0021e7fc:;
    r0 = _cfg_rd16((r6 + 0x2u));
    r7 = (r7) + (r0);
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0021e850; }
    r0 = (r5) + ((r4 << 3u));
    r9 = _cfg_rd16(r0);
    goto L_0021e85c;
L_0021e818:;
    r1 = 0x1u;
    r0 = 0x20u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r5) + ((r4 << 5u)); }
    if (!C) { goto L_0021e75c; }
L_0021e848:;
    r0 = 0x0u;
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
L_0021e850:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0021e7d0; }
L_0021e85c:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e8a0; }
    r0 = r9;
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r4 = r0;
    r0 = r9;
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (N != V) { goto L_0021e894; }
    r1 = _cfg_rd32(r10);
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x14u), r0);
    goto L_0021e8a0;
L_0021e894:;
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00295cbc(r0, r1, r2, r3);
L_0021e8a0:;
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
}
// DECOMP_FUNC(0x0021e96c, 420)
extern "C" u32 __h18_lift_0021e96c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e96c");
extern "C" u32 __h18_lift_0021e96c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0021e9ac; }
    r0 = __h18_call_0024f1f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ea48; }
    r0 = 0x1u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ea70; }
L_0021e9a4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0021e9ac:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021e9dc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0021e9a4; }
    r0 = __h18_call_0024f1f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0021ea2c; }
    goto L_0021ea1c;
L_0021e9dc:;
    /* nop */
    r0 = __h18_call_0024f1f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0021ea00; }
    r2 = 0xffu;
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_0021ea00:;
    r2 = 0xffu;
    r1 = r4;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0021eb08;
L_0021ea1c:;
    r2 = (~(0x0u));
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_0021ea2c:;
    r2 = (~(0x0u));
    r1 = r4;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0021eb08;
L_0021ea48:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021ea70; }
    r0 = 0x1u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0021e9a4; }
L_0021ea70:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021eb08; }
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021eaa4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0021eb08; }
    goto L_0021eadc;
L_0021eaa4:;
    /* nop */
    r0 = __h18_call_0024f1f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0021eac4; }
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_0021eac4:;
    r1 = 0xffu;
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0021eb08;
L_0021eadc:;
    /* nop */
    r0 = __h18_call_0024f1f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0021eafc; }
    r1 = (~(0x0u));
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_0021eafc:;
    r1 = (~(0x0u));
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_0021eb08:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0021f39c, 92)
extern "C" u32 camp_func_0021f39c(u32 value) {
    auto const* const thresholds = reinterpret_cast<volatile u8 const*>(0x004077F6u);
    u32 index = 0;
#pragma clang loop unroll(disable)
    for (; index != 11; ++index) {
        if (value <= thresholds[index]) {
            return index;
        }
    }
    return 0;
}
// DECOMP_FUNC(0x00220394, 196)
extern "C" u32 __h18_lift_00220394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00220394");
extern "C" u32 __h18_lift_00220394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r3 = r4;
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002203c4; }
L_002203ac:;
    r1 = _cfg_rd8s((r0 + r3));
    r3 = (r3) + (0x1u);
    r2 = _cfg_rd8((r0 + r3));
    r4 = (r4) + (r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002203ac; }
L_002203c4:;
    r1 = 0x4e3cf4u;
    r12 = 0x0u;
    r6 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = _cfg_rd32(r1); }
    if (Z || (N != V)) { goto L_0022043c; }
L_002203dc:;
    r2 = _cfg_rd32((r5 + (r12 << 3u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220430; }
L_002203e8:;
    r1 = _cfg_rd32((r2 + 0x18u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00220424; }
    r1 = r3;
    r8 = _cfg_rd8s((r0 + r1));
    r7 = _cfg_rd8s((r2 + r1));
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (!Z) { goto L_00220424; }
L_00220408:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220448; }
    r1 = (r1) - (0x1u);
    r7 = _cfg_rd8s((r0 + r1));
    r8 = _cfg_rd8s((r2 + r1));
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    if (Z) { goto L_00220408; }
L_00220424:;
    r2 = _cfg_rd32((r2 + 0x4cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002203e8; }
L_00220430:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002203dc; }
L_0022043c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x0u;
    return r0;
L_00220448:;
    r0 = _cfg_rd32((r2 + 0x28u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00220888, 880)
extern "C" u32 __h18_lift_00220888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00220888");
extern "C" u32 __h18_lift_00220888(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da28u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x4c7u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002208f8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r9 = 0x1u;
    r10 = 0x0u;
    if (Z) { goto L_002208fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002208fc; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r2 = 0x6u; }
    if (Z) { goto L_00220a78; }
L_002208cc:;
    r0 = (r4) + (r1);
    r3 = (r0) + (0x400u);
    r12 = _cfg_rd8((r0 + 0x4b8u));
    r3 = (r3) + (0xb8u);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) - (0x1u); }
    if (!Z) { _cfg_wr8(r3, r12); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x4beu), r10);
    if (!Z) { goto L_002208cc; }
L_002208f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002208fc:;
    r7 = (r4) + (0x400u);
    r6 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    r5 = 0x0u;
    r7 = (r7) + (0x4u);
    r6 = (r6) + (0x2u);
    r8 = (r8) + (0x6u);
    goto L_00220a20;
L_0022091c:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00220978; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_002209b8; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00220994; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_002209d8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00220a20; }
L_00220944:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x490u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_002209fc; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (Z) { goto L_002209fc; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (!Z) { goto L_00220a20; }
    goto L_002209fc;
L_00220978:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00220994; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002209b0; }
L_00220994:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00220944; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00220944; }
L_002209b0:;
    _cfg_wr8((r4 + 0x4b8u), r9);
    goto L_00220a60;
L_002209b8:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00220944; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00220944; }
    goto L_002209b0;
L_002209d8:;
    r0 = _cfg_rd8((r4 + 0x49cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00220944; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x4bau), r9); }
    if (Z) { goto L_00220a60; }
    goto L_00220944;
L_002209fc:;
    /* nop/hint */
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r1 = _cfg_rd16s((r1 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    if (Z) { _cfg_wr8((r0 + 0x4b7u), r9); }
    if (Z) { goto L_00220a60; }
L_00220a20:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x494u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V); }
    if (Z) { goto L_00220a58; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r1 = _cfg_rd16s((r1 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    if (Z) { _cfg_wr8((r0 + 0x4b8u), r9); }
    if (Z) { goto L_00220a60; }
L_00220a58:;
    r0 = (r4) + (r5);
    _cfg_wr8((r0 + 0x4b8u), r10);
L_00220a60:;
    r0 = (r4) + (r5);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    _cfg_wr8((r0 + 0x4beu), r10);
    if (N != V) { goto L_0022091c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00220a78:;
    r7 = (r4) + (0x400u);
    r6 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    r5 = 0x0u;
    r7 = (r7) + (0x4u);
    r6 = (r6) + (0x2u);
    r8 = (r8) + (0x6u);
    goto L_00220b9c;
L_00220a98:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00220af4; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_00220b34; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_00220b10; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_00220b54; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00220b9c; }
L_00220ac0:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x490u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_00220b78; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (Z) { goto L_00220b78; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (!Z) { goto L_00220b9c; }
    goto L_00220b78;
L_00220af4:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00220b10; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00220b2c; }
L_00220b10:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00220ac0; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00220ac0; }
L_00220b2c:;
    _cfg_wr8((r4 + 0x4beu), r9);
    goto L_00220bdc;
L_00220b34:;
    r0 = _cfg_rd8((r4 + 0x494u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00220ac0; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00220ac0; }
    goto L_00220b2c;
L_00220b54:;
    r0 = _cfg_rd8((r4 + 0x49cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00220ac0; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x4c0u), r9); }
    if (Z) { goto L_00220bdc; }
    goto L_00220ac0;
L_00220b78:;
    /* nop/hint */
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r1 = _cfg_rd16s((r1 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    if (Z) { _cfg_wr8((r0 + 0x4bdu), r9); }
    if (Z) { goto L_00220bdc; }
L_00220b9c:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd8((r0 + 0x494u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V); }
    if (Z) { goto L_00220bd4; }
    r0 = __h18_call_002b90a8(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x400u);
    r1 = _cfg_rd16s((r1 + 0xacu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = (r4) + (r5); }
    if (Z) { _cfg_wr8((r0 + 0x4beu), r9); }
    if (Z) { goto L_00220bdc; }
L_00220bd4:;
    r0 = (r4) + (r5);
    _cfg_wr8((r0 + 0x4beu), r10);
L_00220bdc:;
    r0 = (r4) + (r5);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    _cfg_wr8((r0 + 0x4b8u), r10);
    if (N != V) { goto L_00220a98; }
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
// DECOMP_FUNC(0x00220c5c, 516)
extern "C" u32 __h18_lift_00220c5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00220c5c");
extern "C" u32 __h18_lift_00220c5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    sp = (sp) - (0xcu);
    r7 = r6;
    r1 = 0x97u;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = 0x0u;
    _cfg_wr32(sp, r8);
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0xau));
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220cb8; }
    r0 = _cfg_rd32((r4 + 0x118u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x118u), r0);
    goto L_00220cf8;
L_00220cb8:;
    r0 = 0x3u;
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00220cf4; }
    r0 = _cfg_rd32((r4 + 0x118u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!C || Z) { r7 = 0x1u; }
L_00220cf4:;
    _cfg_wr32((r4 + 0x118u), r8);
L_00220cf8:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    r11 = 0x2u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = (r11) + (0x148u);
    r9 = 0x1u;
    r5 = (r4) + (0x100u);
    if (!Z) { goto L_00220d2c; }
    r0 = 0x1u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00220d50; }
L_00220d2c:;
    r0 = 0x100016du;
    _cfg_wr32((r4 + 0x110u), r11);
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = 0xe2u;
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00220d88;
L_00220d50:;
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00220d78; }
    r0 = 0x2u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00220d90; }
L_00220d78:;
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x110u), r0);
    r0 = 0x100016eu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
L_00220d88:;
    r6 = 0x2u;
    goto L_00220dfc;
L_00220d90:;
    r0 = 0xau;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00220db8; }
    r0 = 0x4u;
    r0 = __h18_call_0026f0d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00220de4; }
L_00220db8:;
    r0 = _cfg_rd8((r5 + 0x27u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x127u), r8); }
    if (Z) { _cfg_wr8((r4 + 0x127u), r9); }
    _cfg_wr32((r4 + 0x20u), r8);
    r0 = 0x100016du;
    _cfg_wr32((r4 + 0x18u), r10);
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00220dfc;
L_00220de4:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220dfc; }
    r0 = 0x100016du;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r6 = 0x2u;
    _cfg_wr32((r4 + 0x110u), r11);
L_00220dfc:;
    r0 = _cfg_rd8((r5 + 0x27u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220e38; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r3 = 0x4u;
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = r10;
    r0 = (r4) + (0x18u);
    r0 = __h18_call_0026f294(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x24u), r9); }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
L_00220e38:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_00297848(r0, r1, r2, r3);
    r0 = (r4) + (0x78u);
    /* nop */
    r0 = __h18_call_002ebf64(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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
// DECOMP_FUNC(0x00221660, 24)
extern "C" u32 __h18_lift_00221660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221660");
extern "C" u32 __h18_lift_00221660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (Z) { sp = (r3) - ((r8 >> 29u)); }
    return r0;
}
// DECOMP_FUNC(0x002216c0, 280)
extern "C" u32 __h18_lift_002216c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002216c0");
extern "C" u32 __h18_lift_002216c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r4 = 0x4332a0u;
    r6 = 0x47e200u;
L_002216d4:;
    r1 = r7;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002217bc; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V);
    r4 = (r4) + (0x4cu);
    if (N != V) { goto L_002216d4; }
    r0 = _cfg_rd32((r6 + 0x300u));
    r4 = 0x47d200u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00221748; }
L_00221710:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221734; }
    r1 = r7;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002217bc; }
L_00221734:;
    r0 = _cfg_rd32((r6 + 0x300u));
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x4cu);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00221710; }
L_00221748:;
    r0 = _cfg_rd32((r6 + 0x300u));
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_002217b8; }
    r4 = 0x47d200u;
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x4cu;
    r0 = (r4) + ((r0 << 2u));
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x300u));
    r2 = 0x40u;
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r1 = r7;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x300u));
    r2 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 4u));
    _cfg_wr32((r4 + (r1 << 2u)), r0);
    r1 = _cfg_rd32((r6 + 0x300u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r6 + 0x300u), r1);
L_002217b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002217bc:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221748; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00221b78, 232)
extern "C" u32 __h18_lift_00221b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221b78");
extern "C" u32 __h18_lift_00221b78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r5 = 0x0u;
    if (Z) { goto L_00221c5c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00221bb0; }
L_00221b94:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x50u));
    r0 = __h18_call_002916b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00221b94; }
L_00221bb0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00221bdc; }
L_00221bc0:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x90u));
    r0 = __h18_call_00211b94(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00221bc0; }
L_00221bdc:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00221c08; }
L_00221bec:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x110u));
    r0 = __h18_call_001dcec8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00221bec; }
L_00221c08:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00221c34; }
L_00221c18:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xd0u));
    r0 = __h18_call_001dce70(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00221c18; }
L_00221c34:;
    r1 = _cfg_rd32(r4);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r0);
    if (!Z) { _cfg_wr32(r1, r0); }
L_00221c5c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00222a64, 1204)
extern "C" u32 __h18_lift_00222a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a64");
extern "C" u32 __h18_lift_00222a64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, r12);
    _cfg_wr32(sp + 44u, lr);
    r10 = r0;
    r0 = 0x43dcf0u;
    r7 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00222efc; }
    r0 = _cfg_rd8((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222ef8; }
    r12 = _cfg_rd32((sp + 0x4u));
    r0 = 0x0u;
    r1 = r0;
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32(r12, r0);
    _cfg_wr32((r12 + 0x4u), r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r7 + 0x35u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222ad8; }
    r0 = 0x0u;
    r12 = _cfg_rd32((sp + 0x4u));
    r2 = r0;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = r0;
    r3 = r0;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_00222ef8;
L_00222ad8:;
    r0 = _cfg_rd8((r7 + 0x66cu));
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00222b18; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00222b18; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    if (Z) { goto L_00222b80; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00222c80; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00222cf0; }
    goto L_00222ef8;
L_00222b18:;
    r0 = _cfg_rd32((r7 + 0x670u));
    r4 = 0x0u;
    r0 = ((r0) >= 32u ? 0u : ((r1) << ((r0) & 31u)));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222b2c:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x674u));
    r0 = (r0) + (r4);
    r2 = (r0) + (0x9000u);
    r0 = (r7) + ((r1 << 3u));
    r1 = _cfg_rd8s((r2 + 0xf0u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00222b70; }
L_00222b54:;
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = (r4) + (0x1u);
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x4u));
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_00222ef8;
L_00222b70:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00222b2c; }
    goto L_00222ef8;
L_00222b80:;
    r0 = (r7) + (r8);
    r0 = (r0) + (0xb00u);
    r11 = 0x0u;
    r0 = _cfg_rd8s((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { r9 = (r7) + ((r8 << 2u)); }
    if (Z) { goto L_00222bb4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r9 = (r7) + ((r8 << 2u)); }
    if (Z) { goto L_00222bf4; }
    goto L_00222c30;
L_00222bb4:;
    r0 = (r6) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00222be4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = _cfg_rd32((r9 + 0xb34u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00222be4; }
    r11 = r4;
    goto L_00222c30;
L_00222be4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00222bb4; }
    goto L_00222c30;
L_00222bf4:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00222c24; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd32((r9 + 0xb34u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00222c24; }
    r11 = r5;
    goto L_00222c30;
L_00222c24:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00222bf4; }
L_00222c30:;
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = (r11) + (0x1u);
    { u32 _a = r10; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r0 = _cfg_add_f(r0, r4, N, Z, C, V);
    r1 = (r1) + (r5) + (C ? 1u : 0u);
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (N != V) { goto L_00222b80; }
    r0 = _cfg_rd32((r7 + 0xb4cu));
    r3 = _cfg_rd32((r7 + 0xb48u));
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    r0 = (r0) | ((r3 >> 17u));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_00222ef8;
L_00222c80:;
    r0 = _cfg_rd32((r7 + 0x670u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00222c98; }
    r0 = ((r0) >= 32u ? 0u : ((r1) << ((r0) & 31u)));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222c98:;
    r4 = 0x0u;
    r5 = (r7) + (0xb00u);
L_00222ca0:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00222ce0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x96u));
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00222b54; }
L_00222ce0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00222ca0; }
    goto L_00222ef8;
L_00222cf0:;
    r0 = _cfg_rd32((r7 + 0x670u));
    r1 = 0x270fu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r7 + 0x674u)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z) { goto L_00222e74; }
    r0 = _cfg_rd8((r7 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222d20; }
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222d20:;
    r0 = _cfg_rd8((r7 + 0x679u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222d6c; }
    r0 = 0x9108u;
    r0 = _cfg_rd8s((r0 + r6));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00222d6c; }
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = r10; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = (r4) & (r0);
    r3 = (r5) & (r1);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_00222d6c; }
    r0 = _cfg_add_f(r0, r4, N, Z, C, V);
    r1 = (r1) + (r5) + (C ? 1u : 0u);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222d6c:;
    r0 = _cfg_rd8((r7 + 0x67au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222db8; }
    r0 = 0x9109u;
    r0 = _cfg_rd8s((r0 + r6));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00222db8; }
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = r10; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = (r4) & (r0);
    r3 = (r5) & (r1);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_00222db8; }
    r0 = _cfg_add_f(r0, r4, N, Z, C, V);
    r1 = (r1) + (r5) + (C ? 1u : 0u);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222db8:;
    r0 = _cfg_rd8((r7 + 0x67bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222e04; }
    r0 = 0x910au;
    r0 = _cfg_rd8s((r0 + r6));
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00222e04; }
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = r10; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = (r4) & (r0);
    r3 = (r5) & (r1);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_00222e04; }
    r0 = _cfg_add_f(r0, r4, N, Z, C, V);
    r1 = (r1) + (r5) + (C ? 1u : 0u);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222e04:;
    r4 = (r7) + (0x400u);
    r5 = (r7) + (0x400u);
    r6 = 0x18u;
    r4 = (r4) + (0x33cu);
    r5 = (r5) + (0x338u);
L_00222e18:;
    r0 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222e60; }
    r0 = _cfg_rd32(r5);
    r2 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00222e60; }
    r0 = 0x1u;
    r1 = 0x0u;
    { u32 _a = r10; r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = (r8) & (r0);
    r3 = (r9) & (r1);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_00222e60; }
    r0 = _cfg_add_f(r0, r8, N, Z, C, V);
    r1 = (r1) + (r9) + (C ? 1u : 0u);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222e60:;
    r6 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r4 = (r4) + (0x8u);
    r5 = (r5) + (0x8u);
    if (!Z) { goto L_00222e18; }
    goto L_00222ee8;
L_00222e74:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r7 + 0x674u)); }
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_00222ee8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    if (N != V) { goto L_00222ec4; }
    if (Z) { goto L_00222ee4; }
    r1 = (r6) + (0x9100u);
    r1 = (r1) + (0x7u);
    r3 = 0x1u;
    r0 = _cfg_rd8s((r0 + r1));
    r1 = 0x0u;
    r2 = (r0) + (0x1u);
    r0 = r3;
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    /* nop */
    goto L_00222ee8;
L_00222ec4:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00222ee8; }
    r1 = (r7) + ((r2 << 3u));
    r0 = 0x1u;
    r2 = _cfg_rd32((r1 + 0x738u));
    r1 = 0x0u;
    r2 = (r2) + (0x1u);
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
L_00222ee4:;
    { u32 _a = r10; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222ee8:;
    r2 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd16((r7 + 0x36u));
    r1 = 0x0u;
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00222ef8:;
    r0 = _cfg_rd8s((r7 + 0x34u));
L_00222efc:;
    sp = (sp) + (0x8u);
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
// DECOMP_FUNC(0x00222f4c, 324)
extern "C" u32 __h18_lift_00222f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00222f4c");
extern "C" u32 __h18_lift_00222f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00222f88; }
    r0 = r5;
    r0 = __h18_call_0028f15c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_00222f88:;
    r0 = 0x1eu;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0022300c; }
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0028efe0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    r3 = 0x6u;
    r0 = r4;
    _cfg_wr32(sp, r1);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00223014; }
L_0022300c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00223014:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00223088; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00223088; }
    r1 = _cfg_rd8((r4 + 0x6u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00223080; }
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223088; }
L_00223080:;
    /* nop */
    r0 = __h18_call_0028f134(r0, r1, r2, r3);
L_00223088:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00223090, 256)
extern "C" u32 __h18_lift_00223090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223090");
extern "C" u32 __h18_lift_00223090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002230c4; }
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223188; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_002230c4:;
    r0 = 0x1eu;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00223150; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r5 = r0;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_0028efe0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = 0x6u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00223158; }
L_00223150:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00223158:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00290410(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002904ec(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00290374(r0, r1, r2, r3);
L_00223188:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00224d74, 264)
extern "C" u32 __h18_lift_00224d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00224d74");
extern "C" u32 __h18_lift_00224d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x54u);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00250960(r0, r1, r2, r3);
    r0 = 0x1u;
    r1 = (sp) + (0x48u);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x44u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x34u), r7);
    _cfg_wr32((sp + 0x38u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x28u), r7);
    _cfg_wr32((sp + 0x2cu), r7);
    _cfg_wr32((sp + 0x24u), r7);
    _cfg_wr32((sp + 0x30u), r7);
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr32((sp + 0x18u), r7);
    r2 = (r4) + (0x100u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (~(0x0u));
    r0 = _cfg_rd16s((r2 + 0xb6u));
    r2 = _cfg_rd16s((r2 + 0xb4u));
    r4 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x0u;
    r2 = r5;
    r1 = r6;
    r0 = r3;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x1000178u;
    r1 = r6;
    r0 = r3;
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r5;
    r1 = r6;
    r0 = 0x19u;
    r0 = __h18_call_002508c0(r0, r1, r2, r3);
    sp = (sp) + (0x54u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00225154, 284)
extern "C" u32 __h18_lift_00225154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00225154");
extern "C" u32 __h18_lift_00225154(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x2100u);
    r7 = r0;
    r3 = _cfg_rd16((r6 + 0x8cu));
    r0 = _cfg_rd16((r6 + 0x8eu));
    r4 = 0x0u;
    r3 = (r3) + (r1);
    r1 = (r0) + (r2);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r6 + 0x8cu), r0);
    if (!Z && (N == V)) { r8 = (r7) + (0x2000u); }
    _cfg_wr16((r6 + 0x8eu), r1);
    if (Z || (N != V)) { goto L_002251f8; }
L_0022518c:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x6u;
    r0 = (r0) + ((r0 << 2u));
    r5 = (r7) + ((r0 << 2u));
    r0 = (r5) + (0xb10u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x88u);
    r1 = 0x4u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x198u);
    r1 = 0x0u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    r1 = 0x2u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x184u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x20u);
    if (Z) { r1 = 0x0u; }
    if (!Z) { r1 = 0x1u; }
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022518c; }
L_002251f8:;
    r0 = _cfg_rd16s((r6 + 0x8eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x0u; }
    if (Z || (N != V)) { goto L_0022526c; }
L_00225208:;
    r0 = _cfg_rd16s((r6 + 0x8cu));
    r1 = 0x6u;
    r0 = (r0) - (r4);
    r0 = (r0) - (0x1u);
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r7) + ((r0 << 2u));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x198u);
    r8 = r0;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r8;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0xb10u);
    r1 = 0x6u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x88u);
    r1 = 0x4u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8eu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00225208; }
L_0022526c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022602c, 268)
extern "C" u32 __h18_lift_0022602c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022602c");
extern "C" u32 __h18_lift_0022602c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r10 = ((r2) & 0xFFFFu);
    r9 = r3;
    r5 = _cfg_rd32((sp + 0x30u));
    r6 = 0x0u;
    r11 = 0x1u;
L_0022604c:;
    (void)_cfg_sub_f(r5, 0x100u, N, Z, C, V);
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    if (C && !Z) { r4 = 0x100u; }
    if (!C || Z) { r4 = r5; }
    r1 = (r4) - (0x1u);
    r1 = (r1) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = 0x0u;
    r0 = (r0) | ((r1 << 20u));
    r0 = (r0) | (r10);
    r0 = (r0) | (0xf0000u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r7) + (0x4u);
    r1 = sp;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x8u;
    r12 = (r0) + (0x8u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (C && !Z) { _cfg_wr8((r7 + 0xcu), r11); }
    if (C && !Z) { goto L_002260ac; }
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4u));
    r1 = (r1) + (0x8u);
    _cfg_wr32((r7 + 0x4u), r1);
L_002260ac:;
    r1 = (r4 << 2u);
    r8 = (r1) - (0x4u);
    r0 = (r9) + ((r6 << 2u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x4u);
    if (Z || (N != V)) { goto L_002260f0; }
    r0 = (r7) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (r8);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { _cfg_wr8((r7 + 0xcu), r11); }
    if (C && !Z) { goto L_002260f0; }
    r2 = r8;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4u));
    r1 = (r1) + (r8);
    _cfg_wr32((r7 + 0x4u), r1);
L_002260f0:;
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { goto L_00226124; }
    r1 = (r7) + (0x4u);
    r0 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C && !Z) { _cfg_wr8((r7 + 0xcu), r11); }
    if (C && !Z) { goto L_00226124; }
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r7 + 0x4u), r0);
L_00226124:;
    r5 = _cfg_sub_f(r5, r4, N, Z, C, V);
    r6 = (r6) + (r4);
    if (!Z) { goto L_0022604c; }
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
// DECOMP_FUNC(0x0022686c, 220)
extern "C" u32 __h18_lift_0022686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022686c");
extern "C" u32 __h18_lift_0022686c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r1;
    r4 = r2;
    r1 = _cfg_rd32((r2 + 0x50u));
    r7 = r3;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002268bc; }
    r1 = 0x434290u;
    r5 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002268cc; }
L_0022689c:;
    r3 = _cfg_rd8((r1 + 0x4u));
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r3, 0x26u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r3, r12, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r1, r4, N, Z, C, V); }
    if (!Z) { goto L_002268c4; }
L_002268bc:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002268c4:;
    r1 = r2; _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0022689c; }
L_002268cc:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = r12;
    r2 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    r1 = 0x26u;
    _cfg_wr8((r5 + 0x4u), r1);
    r0 = (r6) + ((r0 << 2u));
    _cfg_wr32((r5 + 0x14u), r4);
    _cfg_wr32((r5 + 0x28u), r7);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr16((r5 + 0x24u), r0);
    r0 = _cfg_rd16((r4 + 0x62u));
    _cfg_wr16((r5 + 0x26u), r0);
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
// DECOMP_FUNC(0x00226948, 280)
extern "C" u32 __h18_lift_00226948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226948");
extern "C" u32 __h18_lift_00226948(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r4 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    r10 = 0x434290u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r11 = 0x21u;
    r2 = r7;
    r1 = r5;
    r0 = 0x0u;
    if (Z) { goto L_002269dc; }
    r0 = __h18_call_0023c318(r0, r1, r2, r3);
    r8 = 0x0u;
    r0 = _cfg_rd32(r10);
    r7 = r8;
    r9 = r8;
    r3 = r5;
    r2 = r8;
    r1 = r6;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r3 = r5;
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr8((r0 + 0x4u), r11);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r1 = r6;
    _cfg_wr32((r0 + 0x14u), r7);
    r0 = (r0 + 0x14u);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x24u), r8);
    r0 = _cfg_rd32(r10);
    r2 = r7;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    goto L_00226a34;
L_002269dc:;
    /* nop */
    r0 = __h18_call_0023c318(r0, r1, r2, r3);
    r7 = 0x0u;
    r0 = _cfg_rd32(r10);
    r8 = r7;
    r9 = 0x10u;
    r3 = r5;
    r2 = r7;
    r1 = r6;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r3 = r5;
    r2 = r7;
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr8((r0 + 0x4u), r11);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r1 = r6;
    _cfg_wr32((r0 + 0x14u), r8);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r7);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
L_00226a34:;
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    r1 = 0x22u;
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x28u), r9);
    r0 = (r0 + 0x28u);
    _cfg_wr32((r0 + 0x24u), r7);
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
    return r0;
}
// DECOMP_FUNC(0x00226a60, 204)
extern "C" u32 __h18_lift_00226a60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_00226a60");
extern "C" u32 __h18_lift_00226a60(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r5 = r3;
    r6 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r3 = (sp) + (0x3cu);
    s[17] = _cfg_rd32((sp + 0x30u));
    { u32 _b = r3;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x434290u;
    s[16] = _cfg_rd32((sp + 0x34u));
    s[18] = _cfg_rd32((sp + 0x38u));
    r4 = _cfg_rd32(r3);
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00226ac4; }
L_00226a98:;
    r9 = _cfg_rd8((r3 + 0x4u));
    r12 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (Z) { r9 = _cfg_rd32((r3 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r9, r2, N, Z, C, V); }
    if (!Z) { goto L_00226abc; }
    r3 = _cfg_rd32((r3 + 0x14u));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
L_00226abc:;
    r3 = r12; _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_00226a98; }
L_00226ac4:;
    r3 = r2;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r4;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x28u), s[18]);
    _cfg_wr32((r0 + 0x4cu), s[17]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr8((r0 + 0x22u), r7);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr8((r0 + 0x44u), r8);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00226b18; }
    r0 = _cfg_rd16s((r5 + 0x62u));
    r1 = 0x1u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
L_00226b18:;
    _cfg_wr16((r4 + 0x24u), r0);
    r0 = r4;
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
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00226db4, 456)
extern "C" u32 __h18_lift_00226db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226db4");
extern "C" u32 __h18_lift_00226db4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3000u);
    r7 = r0;
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_0034cb90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00226f60; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00226d54(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd16s((r0 + 0x4u));
    r6 = s[0];
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_00226e04; }
    r2 = _cfg_rd16s((r0 + 0x6u));
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002278e4(r0, r1, r2, r3);
L_00226e04:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r8 = 0x3u;
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r1 = _cfg_rd32((r4 + 0x50u));
    if (!Z) { r5 = (r1) + (0x8u); }
    if (Z) { r5 = (r1) + (0x10u); }
    r1 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_00226e64; }
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = _cfg_rd16s((r0 + 0x8au));
    r0 = _cfg_rd16s((r0 + 0x88u));
    r1 = _cfg_rd32((r4 + 0x48u));
    s[1] = r2;
    s[0] = r0;
    r3 = 0x7u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = r7;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = r1;
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
L_00226e64:;
    r0 = _cfg_rd16s((r5 + 0x6u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00226eac; }
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r3 = 0x7u;
    r2 = _cfg_rd16s((r0 + 0x90u));
    r0 = _cfg_rd16s((r0 + 0x92u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    s[0] = r2;
    s[1] = r0;
    r2 = r1;
    r0 = r7;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
L_00226eac:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r9 = (~(0x0u));
    r8 = 0x0u;
    r5 = (r0) + (0xcu);
    r0 = _cfg_rd16s((r0 + 0xeu));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00226ef4; }
    r0 = _cfg_rd16s(r5);
    r1 = (sp) + (0x4u);
    r3 = 0xau;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x0u;
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd16s((r5 + 0x4u));
    r0 = r1;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_00226ef4:;
    r0 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00226f2c; }
    r0 = _cfg_rd16s((r5 + 0x6u));
    r1 = (sp) + (0x4u);
    r3 = 0x9u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x0u;
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd16s((r5 + 0xau));
    r0 = r1;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_00226f2c:;
    r0 = _cfg_rd16s((r5 + 0xcu));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00226f50; }
    r3 = 0x0u;
    _cfg_wr32(sp, r8);
    r2 = _cfg_rd16s((r5 + 0xeu));
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_0023c6c0(r0, r1, r2, r3);
L_00226f50:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r2 = 0x3u;
    r0 = r7;
    r0 = __h18_call_00226c24(r0, r1, r2, r3);
L_00226f60:;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_0034cb90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xdu; }
    if (!Z) { _cfg_wr8((r4 + 0x40u), r0); }
    sp = (sp) + (0x14u);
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
// DECOMP_FUNC(0x00226f7c, 472)
extern "C" u32 __h18_lift_00226f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226f7c");
extern "C" u32 __h18_lift_00226f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = (r0) + (0x3000u);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x4cu));
    sp = (sp) - (0xcu);
    r0 = __h18_call_0034c9e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_002270c0; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_00226d54(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd16s((r4 + 0x42u));
    r0 = s[0];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00226fd4; }
    r2 = _cfg_rd8((r4 + 0x41u));
    _cfg_wr16((r4 + 0x44u), r1);
    _cfg_wr16((r4 + 0x42u), r7);
    r1 = (r2) + (0x1u);
    _cfg_wr8((r4 + 0x41u), r1);
L_00226fd4:;
    r3 = _cfg_rd16((r4 + 0x44u));
    r1 = _cfg_rd8((r4 + 0x41u));
    r2 = _cfg_rd32((r4 + 0x54u));
    r0 = r0 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r3))) * (static_cast<s32>(static_cast<s16>(r1))));
    r12 = _cfg_rd8((r2 + 0x8u));
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_00227024; }
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = _cfg_rd16s((r0 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00227038; }
    r0 = _cfg_rd32((r4 + 0x28u));
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (!Z) { goto L_00227038; }
    r0 = (r0) | (0x2000u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd8((r2 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00227038; }
L_00227024:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00227038; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) | (0x1000u);
    _cfg_wr32((r4 + 0x28u), r0);
L_00227038:;
    r0 = _cfg_rd8((r2 + 0x8u));
    r1 = r2;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r0 = _cfg_rd32((r4 + 0x50u));
    if (!Z) { r0 = (r0) + (0x8u); }
    if (Z) { r0 = (r0) + (0x10u); }
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00227098; }
    r0 = 0x3u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd16s((r1 + 0x82u));
    r2 = _cfg_rd16s((r1 + 0x80u));
    r1 = _cfg_rd32((r4 + 0x48u));
    s[1] = r0;
    s[0] = r2;
    r3 = 0x7u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = r1;
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
L_00227098:;
    r2 = 0x2u;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00226c24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    /* nop/hint */
    r0 = __h18_call_00226d54(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r4 + 0x42u), r0);
L_002270c0:;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_0034c9e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002270e0; }
    r0 = _cfg_rd32((r4 + 0x28u));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_0022712c; }
L_002270e0:;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = __h18_call_0023ac88(r0, r1, r2, r3);
    r0 = 0xcu;
    _cfg_wr8((r4 + 0x40u), r0);
    r0 = r6;
    r0 = __h18_call_00226db4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r3 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x4u));
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    _cfg_wr32((sp + 0x8u), r7);
    if (Z) { goto L_00227134; }
    r1 = 0x0u;
    r2 = 0x1000109u;
    r0 = r1;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_0022712c:;
    sp = (sp) + (0xcu);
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
L_00227134:;
    r1 = 0x0u;
    r2 = 0x1000107u;
    r0 = r1;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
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
// DECOMP_FUNC(0x00228060, 224)
extern "C" u32 __h18_lift_00228060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00228060");
extern "C" u32 __h18_lift_00228060(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1c00u);
    r5 = (r5) + (0xfcu);
    r7 = 0x0u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022811c; }
    r9 = 0x435d00u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r8 = 0x108u;
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_002280c4; }
L_00228090:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r8) + ((r1 << 1u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((r9 + 0x8u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00228124; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00228090; }
L_002280c4:;
    r4 = 0x0u;
L_002280c8:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 3u));
    r1 = (r8) + ((r1 << 1u));
    r6 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00228110; }
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00228124; }
    r1 = _cfg_rd32((r9 + 0x8u));
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00228124; }
L_00228110:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002280c8; }
L_0022811c:;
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
L_00228124:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r8) + ((r1 << 1u));
    r0 = (r0) + (r1);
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
// DECOMP_FUNC(0x00228140, 260)
extern "C" u32 __h18_lift_00228140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228140");
extern "C" u32 __h18_lift_00228140(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r7 = r0;
    r1 = sp;
    r0 = __h18_call_0022ad74(r0, r1, r2, r3);
    r6 = 0x0u;
    r4 = r6;
    r8 = sp;
L_00228188:;
    r0 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002281d8; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_002281d8; }
    r0 = _cfg_rd32((r5 + 0x38u));
    r0 = (r0) & (0x3u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_002281d8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x38u));
    r2 = (r1) & (0x3u);
    r1 = r7;
    r0 = __h18_call_0033832c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x38u)); }
    if (Z) { r6 = (r0) & (0x3u); }
L_002281d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_00228188; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00228208; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    r0 = __h18_call_0033832c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00228214; }
L_00228208:;
    sp = (sp) + (0x18u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00228214:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r7); }
    if (Z) { r1 = (r1) | (0x2000u); }
    if (Z) { goto L_00228234; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r7); }
    if (Z) { r1 = (r1) | (0x4000u); }
    if (!Z) { goto L_00228238; }
L_00228234:;
    _cfg_wr32(r7, r1);
L_00228238:;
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
// DECOMP_FUNC(0x0022899c, 296)
extern "C" u32 __h18_lift_0022899c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022899c");
extern "C" u32 __h18_lift_0022899c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = 0x44acu;
    r2 = _cfg_rd32((r2 + r0));
    r2 = (r2) & (0x1u);
    r1 = r2; _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00228a84; }
    r4 = 0x28u;
    r1 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00228a70; }
    r6 = _cfg_rd32(r5);
    _cfg_logic_f((r6) & (0xau), N, Z);
    if (Z) { goto L_002289f0; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r4 = 0x1eu;
    if (Z) { r4 = 0x55u; }
    goto L_002289f8;
L_002289f0:;
    _cfg_logic_f((r6) & (0x20u), N, Z);
    if (Z) { goto L_00228a8c; }
L_002289f8:;
    _cfg_logic_f((r6) & (0x10u), N, Z);
    if (Z) { goto L_00228a24; }
L_00228a00:;
    r1 = (r5) + (0x100u);
    r0 = 0x64u;
    r2 = _cfg_rd16((r1 + 0xb4u));
    r1 = _cfg_rd16s((r1 + 0xb6u));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r0))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r4, 0x46u, N, Z, C, V); }
    if (N != V) { r4 = 0x46u; }
L_00228a24:;
    _cfg_logic_f((r6) & (0xau), N, Z);
    if (Z) { goto L_00228a48; }
    r0 = __h18_call_0023ebf0(r0, r1, r2, r3);
    s[0] = r4;
    s[1] = _cfg_rd32((r0 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = s[0];
L_00228a48:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00228a70; }
    r0 = __h18_call_0023ebf0(r0, r1, r2, r3);
    s[0] = r4;
    s[1] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = s[0];
L_00228a70:;
    r0 = 0x63u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (N == V) { goto L_00228ab4; }
L_00228a84:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00228a8c:;
    _cfg_logic_f((r6) & (0x10u), N, Z);
    if (Z) { goto L_00228a70; }
    r1 = 0x206u;
    r0 = 0x1u;
    r1 = _cfg_rd16((r1 + r5));
    (void)_cfg_sub_f(r0, (r1 >> 10u), N, Z, C, V);
    if (Z) { goto L_00228ab4; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0x55u; }
    goto L_00228a00;
L_00228ab4:;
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
// DECOMP_FUNC(0x002298e8, 332)
extern "C" u32 __h18_lift_002298e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002298e8");
extern "C" u32 __h18_lift_002298e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = 0x23u;
    r0 = _cfg_rd32(r0);
    r6 = 0x434278u;
    r1 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z) { goto L_00229944; }
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x10000u), N, Z);
    if (Z) { goto L_00229960; }
    r0 = (r0) + (0x1f00u);
    r0 = _cfg_rd16s((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002299c4; }
L_00229928:;
    r7 = 0x435d48u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002299c4; }
    goto L_0022997c;
L_00229944:;
    r0 = _cfg_rd32((r0 + 0x84u));
    r1 = 0x3c7u;
    r2 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) * (r1);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r8);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00229960:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002299c4; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00229928; }
    goto L_002299c4;
L_0022997c:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r3 = 0x0u;
    r1 = 0x4u;
    r2 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002299c4; }
    r0 = _cfg_rd32(r4);
    r2 = 0x3c7u;
    r3 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x21u;
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r2);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002299c4:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003387b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00229a04; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0033692c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = 0x1e98u;
    r3 = _cfg_rd16s((r1 + 0x6eu));
    r1 = 0x1u;
    r2 = _cfg_rd32((r2 + r0));
    r2 = _cfg_rd16s((r2 + 0x60u));
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0023c2b0(r0, r1, r2, r3);
L_00229a04:;
    r0 = _cfg_rd32(r4);
    r1 = 0x3c7u;
    r2 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r1);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r8);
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
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
// DECOMP_FUNC(0x00229e28, 496)
extern "C" u32 __h18_lift_00229e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00229e28");
extern "C" u32 __h18_lift_00229e28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    sp = (sp) - (0x74u);
    r1 = r0;
    r10 = r2;
    r9 = r3;
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x44u), r0);
    _cfg_wr32((sp + 0x48u), r0);
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x50u), r0);
    r11 = r0;
    _cfg_wr32((sp + 0x54u), r0);
    _cfg_wr32((sp + 0x58u), r0);
    _cfg_wr32((sp + 0x5cu), r0);
    _cfg_wr32((sp + 0x60u), r0);
    _cfg_wr32((sp + 0x64u), r0);
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_0022a00c; }
L_00229e8c:;
    r0 = r7;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00229fcc; }
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    if (Z) { goto L_00229fcc; }
    r0 = _cfg_rd32((sp + 0x74u));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r7, r0, N, Z, C, V); }
    if (Z) { goto L_00229fcc; }
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_logic_f((r0) & (0x1c00000u), N, Z);
    if (!Z) { goto L_00229fcc; }
    r0 = _cfg_rd16((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00229ef4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00229fcc; }
L_00229ef4:;
    r0 = _cfg_rd16((r4 + 0x34u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00229f54; }
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00229f30; }
    r0 = (r0 >> 1u);
    r1 = (sp) + (0x8u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00229fcc; }
    r0 = _cfg_rd16((sp + 0x36u));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_00229fcc; }
    goto L_00229f54;
L_00229f30:;
    r0 = _cfg_rd16(r4);
    r1 = (sp) + (0x8u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00229fcc; }
    r0 = _cfg_rd16((sp + 0x36u));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_00229fcc; }
L_00229f54:;
    r0 = _cfg_rd16((r4 + 0x6u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00229fcc; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_00229f6c:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_00229fa4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16(r6);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00229fb0; }
L_00229fa4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00229f6c; }
L_00229fb0:;
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (!Z) { goto L_00229fcc; }
    r0 = (sp) + (0x40u);
    r0 = (r0) + ((r11 << 1u));
    r1 = (r11) + (0x1u);
    r11 = (r1) & (0xffu);
    _cfg_wr16(r0, r7);
L_00229fcc:;
    r0 = (r7) + (0x1u);
    r7 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (C && !Z) { goto L_00229e8c; }
    (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((sp + 0x40u)); }
    if (Z) { goto L_0022a004; }
    if (!C || Z) { goto L_0022a00c; }
    r0 = (r11) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r0 = (r1) + ((r0 << 1u));
    r0 = _cfg_rd16(r0);
L_0022a004:;
    sp = (sp) + (0x84u);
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
L_0022a00c:;
    sp = (sp) + (0x84u);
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

// DECOMP_FUNC(0x0022a0c4, 332)
extern "C" u32 __h18_lift_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0c4");
extern "C" u32 __h18_lift_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x398u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x394u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0022a15c; }
    r0 = (r3) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (!C || Z) { goto L_0022a11c; }
L_0022a0f8:;
    r12 = (r1) + ((r2 << 4u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_0022a110; }
    r0 = (r1) + ((r2 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022a110:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { goto L_0022a0f8; }
L_0022a11c:;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!C || Z) { goto L_0022a15c; }
L_0022a124:;
    r2 = (r1) + ((r0 << 4u));
    r12 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_0022a13c; }
    r0 = (r1) + ((r0 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022a13c:;
    r2 = _cfg_rd16((r2 + 0x10u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0022a150; }
    r0 = (r1) + ((r0 << 4u));
    goto L_0022a1f0;
L_0022a150:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_0022a124; }
L_0022a15c:;
    r1 = 0x2u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_0022a1c0; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_0022a1c0; }
L_0022a19c:;
    r3 = (r5) + ((r1 << 4u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0022a1b4; }
    r0 = (r5) + ((r1 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022a1b4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022a19c; }
L_0022a1c0:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_0022a204; }
L_0022a1c8:;
    r1 = (r5) + ((r0 << 4u));
    r3 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0022a1e0; }
    r0 = (r5) + ((r0 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022a1e0:;
    r1 = _cfg_rd16((r1 + 0x10u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0022a1f8; }
    r0 = (r5) + ((r0 << 4u));
L_0022a1f0:;
    r0 = (r0) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0022a1f8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_0022a1c8; }
L_0022a204:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022abcc, 208)
extern "C" u32 __h18_lift_0022abcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022abcc");
extern "C" u32 __h18_lift_0022abcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r4 = r0;
    r6 = r1;
    r5 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = r4;
    r0 = (sp) + (0x14u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((sp + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022ac28; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x3cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0022ac28; }
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0022ac28; }
L_0022ac20:;
    r5 = 0x1u;
    goto L_0022ac90;
L_0022ac28:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0022ad74(r0, r1, r2, r3);
    r4 = 0x0u;
    r7 = sp;
L_0022ac54:;
    r0 = (r7) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022ac84; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x32u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0022ac84; }
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_0022ac20; }
L_0022ac84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_0022ac54; }
L_0022ac90:;
    sp = (sp) + (0x3cu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022add0, 328)
extern "C" u32 __h18_lift_0022add0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022add0");
extern "C" u32 __h18_lift_0022add0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022af10; }
L_0022adec:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r10) + ((r10 << 2u));
    r9 = (r0) + ((r1 << 4u));
    r0 = r9;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0022af00; }
    r0 = r9;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r9;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!C || Z) { goto L_0022af00; }
L_0022ae2c:;
    r0 = _cfg_rd8((r7 + (r6 << 6u)));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (!Z) { goto L_0022aef4; }
    r0 = _cfg_rd32((r9 + 0x4cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0022aea4; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_0022aea4; }
L_0022ae7c:;
    r3 = ((r1 << 3u)) - (r1);
    r3 = (r5) + ((r3 << 2u));
    r3 = _cfg_rd16((r3 + 0x6u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0022ae98; }
    r0 = ((r1 << 3u)) - (r1);
    goto L_0022aec4;
L_0022ae98:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022ae7c; }
L_0022aea4:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_0022aef4; }
L_0022aeac:;
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r5) + ((r1 << 2u));
    r3 = _cfg_rd16((r1 + 0x6u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0022aecc; }
    r0 = ((r0 << 3u)) - (r0);
L_0022aec4:;
    r0 = (r5) + ((r0 << 2u));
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
L_0022aecc:;
    r1 = _cfg_rd16((r1 + 0x22u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0022aee8; }
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1cu);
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
L_0022aee8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022aeac; }
L_0022aef4:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (!C) { goto L_0022ae2c; }
L_0022af00:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022adec; }
L_0022af10:;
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
}
// DECOMP_FUNC(0x0022b2e0, 236)
extern "C" u32 __h18_lift_0022b2e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b2e0");
extern "C" u32 __h18_lift_0022b2e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0022b3c4; }
    r1 = _cfg_rd32((r5 + 0xc64u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0022b314; }
    r0 = 0x2au;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b3c4; }
L_0022b314:;
    r0 = r5;
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r7 = (r5) + (0xc00u);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r7 = (r7) + (0x58u);
    if (Z || (N != V)) { goto L_0022b360; }
L_0022b330:;
    r0 = _cfg_rd32((r5 + 0xc58u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N != V) { goto L_0022b354; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x254u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0022b354:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_0022b330; }
L_0022b360:;
    r0 = _cfg_rd32((r5 + 0xc58u));
    r4 = (r5) + (0xc8u);
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r0 = r4;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0xc58u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0022b3bc; }
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1c8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x631u), r0); }
L_0022b3bc:;
    r0 = 0x631u;
    r0 = _cfg_rd8s((r0 + r5));
L_0022b3c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022c000, 408)
extern "C" u32 __h18_lift_0022c000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c000");
extern "C" u32 __h18_lift_0022c000(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    r4 = r0;
    r9 = r1;
    if (!C || Z) { goto L_0022c018; }
    r0 = __h18_call_002bce44(r0, r1, r2, r3);
L_0022c018:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (0x40u) - (r0);
    r1 = (r1) & (0x7u);
    r8 = (0x40u) - (r1);
    (void)_cfg_sub_f(r9, r8, N, Z, C, V);
    if (C && !Z) { goto L_0022c0d0; }
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (C) { goto L_0022c080; }
L_0022c038:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r2 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r2);
    r5 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    { u32 _a = r4; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r2 = (0x38u) - (r5);
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = r0;
    r0 = (r5) + (0x8u);
    r1 = (r1) | (r7);
    _cfg_wr32((r4 + 0x8u), r0);
    r2 = (r2) | (r6);
    _cfg_wr32((r4 + 0x4u), r1);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    _cfg_wr32(r4, r2);
    if (!C) { goto L_0022c038; }
L_0022c080:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r5 = _cfg_rd32(r4);
    r2 = (0x40u) - (r9);
    r6 = r1;
    r0 = r5;
    r0 = __h18_call_0015f77c(r0, r1, r2, r3);
    r7 = r0;
    r8 = r1;
    r2 = r9;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r2 = r0;
    r3 = r1;
    r12 = (r12) - (r9);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = r7;
    r1 = r8;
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
L_0022c0d0:;
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    r9 = (r9) - (r8);
    if (!C || Z) { goto L_0022c124; }
L_0022c0dc:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r2 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r2);
    r5 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8(r0);
    { u32 _a = r4; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r2 = (0x38u) - (r5);
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = r0;
    r0 = (r5) + (0x8u);
    r1 = (r1) | (r7);
    _cfg_wr32((r4 + 0x8u), r0);
    r2 = (r2) | (r6);
    _cfg_wr32((r4 + 0x4u), r1);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    _cfg_wr32(r4, r2);
    if (!C) { goto L_0022c0dc; }
L_0022c124:;
    r2 = (0x40u) - (r8);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0015f77c(r0, r1, r2, r3);
    r2 = r9;
    /* nop */
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    r7 = r0;
    r6 = 0x0u;
    r0 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    r5 = _cfg_rd8(r3);
    r2 = (0x8u) - (r9);
    r10 = r1;
    r11 = r2;
    r0 = r5;
    r1 = r6;
    r0 = __h18_call_0015f77c(r0, r1, r2, r3);
    r3 = r0;
    r8 = (r3) | (r7);
    r7 = (r1) | (r10);
    r2 = (r9) + (0x38u);
    r0 = r5;
    r1 = r6;
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r11);
    }
    r1 = r7;
    r0 = r8;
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
// DECOMP_FUNC(0x0022de40, 292)
extern "C" u32 __h18_lift_0022de40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022de40");
extern "C" u32 __h18_lift_0022de40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r2;
    r9 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r5 = _cfg_rd32((sp + 0x30u));
    s[16] = _cfg_rd32((sp + 0x34u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022df08; }
    r1 = (r3) + (0x400u);
    r1 = (r1) + (0x2fu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
L_0022de78:;
    r7 = _cfg_rd16s((r0 + 0x8u));
    r8 = _cfg_rd16s((r0 + 0xau));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022df24; }
    r1 = 0x495u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
L_0022de94:;
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr32(sp, s[16]);
    r2 = (r1) + (r7);
    r3 = (r0) + (r8);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_0039fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0022defc; }
    r0 = ((r6) & 0xFFFFu);
    r0 = __h18_call_0024ec64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0022defc; }
    r0 = 0x1u;
    _cfg_wr32(sp, s[16]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = r8;
    r2 = r7;
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { goto L_0022df3c; }
    r1 = 0x494u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
L_0022defc:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_0022df08:;
    r1 = (r3) + (0x400u);
    r1 = (r1) + (0xeu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0022de78;
L_0022df24:;
    r1 = 0x487u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0022de94;
L_0022df3c:;
    r1 = 0x486u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
// DECOMP_FUNC(0x0022e310, 384)
extern "C" u32 __h18_lift_0022e310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e310");
extern "C" u32 __h18_lift_0022e310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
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
    sp = (sp) - (0x610u);
    r6 = r2;
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16(r0);
    _cfg_wr16(r4, r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr8((r4 + 0x2u), r1);
    r1 = _cfg_rd8((r0 + 0x4u));
    _cfg_wr8((r4 + 0x3u), r1);
    r1 = _cfg_rd8((r0 + 0x5u));
    _cfg_wr8((r4 + 0x4u), r1);
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r4 + 0x1cu), r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr16((r4 + 0x6u), r7);
    if (Z) { goto L_0022e43c; }
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x48u));
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = _cfg_rd16((sp + 0xeu));
    _cfg_wr16((r4 + 0xeu), r0);
    r0 = _cfg_rd16((sp + 0x10u));
    _cfg_wr16((r4 + 0x12u), r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0) + (0x9000u);
    r2 = 0x0u;
    r3 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0022e3e8; }
L_0022e3a8:;
    r0 = (r1) + (r2);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0022e3d8; }
    r12 = (r0) + ((r0 << 7u));
    r0 = (r12) + ((r0 << 8u));
    r0 = (r1) + ((r0 << 2u));
    r0 = (r0) + (0x90u);
    r12 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (Z) { goto L_0022e3ec; }
L_0022e3d8:;
    r0 = (r2) + (0x1u);
    r2 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_0022e3a8; }
L_0022e3e8:;
    r0 = r7;
L_0022e3ec:;
    r1 = _cfg_rd8((r0 + 0x48u));
    _cfg_wr8((r4 + 0xdu), r1);
    r1 = _cfg_rd16((r0 + 0xeu));
    _cfg_wr16((r4 + 0x10u), r1);
    r1 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((r4 + 0x14u), r1);
    r1 = 0x0u;
L_0022e408:;
    r3 = (r0) + (r1);
    r2 = _cfg_rd16((r4 + 0x6u));
    r12 = _cfg_rd8((r3 + 0x8cu));
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x500u, N, Z, C, V);
    r2 = (r2) + (r12);
    _cfg_wr16((r4 + 0x6u), r2);
    r3 = _cfg_rd8((r3 + 0x8du));
    r2 = (r2) + (r3);
    _cfg_wr16((r4 + 0x6u), r2);
    if (N != V) { goto L_0022e408; }
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0022e43c:;
    r6 = sp;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x48u));
    r1 = r6;
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = _cfg_rd16((sp + 0xeu));
    _cfg_wr16((r4 + 0xeu), r0);
    r0 = _cfg_rd16((sp + 0x10u));
    _cfg_wr16((r4 + 0x12u), r0);
    r0 = r5;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x48u));
    _cfg_wr8((r4 + 0xdu), r0);
    r0 = _cfg_rd16((sp + 0xeu));
    _cfg_wr16((r4 + 0x10u), r0);
    r0 = _cfg_rd16((sp + 0x10u));
    _cfg_wr16((r4 + 0x14u), r0);
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0022e6cc, 248)
extern "C" u32 __h18_lift_0022e6cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e6cc");
extern "C" u32 __h18_lift_0022e6cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r0) + (0x4fu);
    r0 = 0x2bu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = _cfg_rd16((r0 + 0x8u));
    r6 = _cfg_rd16((r0 + 0xau));
    r1 = 0xc8u;
    r0 = 0x2bu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd16((r0 + 0xau));
    r7 = (r1) + (r5);
    r8 = (r0) + (r6);
    r1 = 0xc2u;
    r0 = 0x2bu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0xau));
    r2 = _cfg_rd16((r0 + 0x8u));
    r3 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r10 = (r1) + (r8);
    r5 = (r3) & ~(0x8000u);
    r6 = (r0) & ~(0x8000u);
    r9 = (r2) + (r7);
    r1 = 0xc3u;
    r0 = 0x2bu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd16((r0 + 0x8u));
    r2 = _cfg_rd16((r0 + 0xau));
    r1 = _cfg_rd16((r0 + 0x4u));
    r7 = (r7) + (r3);
    r3 = (r2) + (r8);
    r2 = (r5) + ((r5 >> 31u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r12 = (r9) - (_cfg_asr32(r2, 1u));
    r2 = (r6) + ((r6 >> 31u));
    r1 = (r1) & ~(0x8000u);
    r9 = (r10) - (_cfg_asr32(r2, 1u));
    r2 = (((r5 << 1u)) >= 32u ? 0u : ((r2) << (((r5 << 1u)) & 31u)));
    r5 = (((r6 << 1u)) >= 32u ? 0u : ((r5) << (((r6 << 1u)) & 31u)));
    r6 = (r1) + ((r1 >> 31u));
    r0 = (r0) & ~(0x8000u);
    r8 = (r7) - (_cfg_asr32(r6, 1u));
    r6 = (r0) + ((r0 >> 31u));
    r7 = (((r0 << 1u)) >= 32u ? 0u : ((r7) << (((r0 << 1u)) & 31u)));
    r6 = (r3) - (_cfg_asr32(r6, 1u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r5 = (((r1 << 1u)) >= 32u ? 0u : ((r5) << (((r1 << 1u)) & 31u)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r9)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x12u), r0);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x14u), r0);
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
// DECOMP_FUNC(0x002316a0, 476)
extern "C" u32 __h18_lift_002316a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002316a0");
extern "C" u32 __h18_lift_002316a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = (r0) + (0x800u);
    r1 = _cfg_rd32((r0 + 0xb7cu));
    r8 = 0x0u;
    r7 = (r7) + (0x37cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002316d0; }
    r0 = 0x33u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    _cfg_wr32(r7, r8);
L_002316d0:;
    r4 = 0x0u;
    r0 = __h18_call_0024f7e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00231724; }
L_002316e4:;
    r0 = r4;
    r0 = __h18_call_0024f7a8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x20u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00231724; }
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_00231710; }
    r0 = _cfg_rd16s((r0 + 0x2au));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0xb7cu), r0);
    goto L_00231724;
L_00231710:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_0024f7e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002316e4; }
L_00231724:;
    r1 = _cfg_rd32((r5 + 0xb7cu));
    r0 = 0x33u;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = 0x33u;
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r7 = 0x1u;
    r1 = 0x0u;
    r4 = 0x20u;
    _cfg_wr32((r0 + 0x3cu), r7);
L_0023174c:;
    r0 = (r5) + ((r1 << 3u));
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0xb88u), r8);
    _cfg_wr32((r0 + 0xb8cu), r8);
    _cfg_wr32((r0 + 0xc88u), r8);
    _cfg_wr32((r0 + 0xc8cu), r8);
    _cfg_wr32((r0 + 0xd88u), r8);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0xd8cu), r8);
    if (!Z) { goto L_0023174c; }
    r0 = sp;
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00231860; }
L_00231788:;
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002473d8(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_00231848; }
    r2 = _cfg_rd16s((r0 + 0x2u));
    r1 = _cfg_rd16s((r0 + 0xcu));
    r3 = _cfg_rd16s((r0 + 0x10u));
    r2 = (r5) + ((r2 << 3u));
    r1 = (r1) + (r3);
    _cfg_wr32((r2 + 0xb88u), r1);
    r2 = _cfg_rd16s((r0 + 0x2u));
    r1 = _cfg_rd16s((r0 + 0xeu));
    r3 = _cfg_rd16s((r0 + 0x12u));
    r2 = (r5) + ((r2 << 3u));
    r1 = (r1) + (r3);
    _cfg_wr32((r2 + 0xb8cu), r1);
    r1 = _cfg_rd8s((r0 + 0x8u));
    r3 = _cfg_rd8s((r0 + 0x6u));
    r2 = _cfg_rd8s((r0 + 0x9u));
    r12 = _cfg_rd8s((r0 + 0x7u));
    r1 = (r1) - (r3);
    r3 = _cfg_rd16s((r0 + 0x2u));
    r1 = (r1) + ((r1 << 1u));
    r2 = (r2) - (r12);
    r1 = (r1 << 2u);
    r12 = _cfg_rd16s((r0 + 0xcu));
    r1 = (r1) + ((r1 >> 31u));
    r2 = (r2) + ((r2 << 1u));
    r12 = (r12) + (_cfg_asr32(r1, 1u));
    r1 = (r5) + ((r3 << 3u));
    r2 = (r2 << 2u);
    _cfg_wr32((r1 + 0xc88u), r12);
    r1 = _cfg_rd16s((r0 + 0x2u));
    r3 = _cfg_rd16s((r0 + 0xeu));
    r2 = (r2) + ((r2 >> 31u));
    r1 = (r5) + ((r1 << 3u));
    r2 = (r3) + (_cfg_asr32(r2, 1u));
    _cfg_wr32((r1 + 0xc8cu), r2);
    r2 = _cfg_rd16s((r0 + 0x2u));
    r1 = _cfg_rd8s((r0 + 0x6u));
    r2 = (r5) + ((r2 << 3u));
    _cfg_wr32((r2 + 0xd88u), r1);
    r1 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd8s((r0 + 0x7u));
    r1 = (r5) + ((r1 << 3u));
    _cfg_wr32((r1 + 0xd8cu), r0);
L_00231848:;
    r4 = (r4) + (0x1u);
    r0 = sp;
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00231788; }
L_00231860:;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0039d8b8(r0, r1, r2, r3);
    r5 = (r5) + (0x5a00u);
    r5 = (r5) + (0x8du);
    _cfg_wr8(r5, r7);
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
// DECOMP_FUNC(0x00231b74, 244)
extern "C" u32 __h18_lift_00231b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00231b74");
extern "C" u32 __h18_lift_00231b74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = (r5) + ((r5 << 2u));
    r1 = (r1) + (r4);
    (void)_cfg_sub_f(r6, 0x65u, N, Z, C, V);
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r3 = 0x1u;
    r2 = (r1) + ((r2 >> 29u));
    r12 = (r2) & ~(0x7u);
    r1 = (r1) - (r12);
    if (Z) { goto L_00231bc0; }
    (void)_cfg_sub_f(r6, 0x66u, N, Z, C, V);
    if (Z) { goto L_00231bf4; }
    (void)_cfg_sub_f(r6, 0x67u, N, Z, C, V);
    if (Z) { goto L_00231c28; }
    goto L_00231c60;
L_00231bc0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r0 = _cfg_rd8((r0 + 0xd7cu));
    r0 = (r0) & (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00231c5c; }
    goto L_00231c58;
L_00231bf4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r0 = _cfg_rd8((r0 + 0xd84u));
    r0 = (r0) & (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00231c5c; }
    goto L_00231c58;
L_00231c28:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231c60; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231c60; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r0 = _cfg_rd8((r0 + 0xd8cu));
    r0 = (r0) & (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00231c5c; }
L_00231c58:;
    r0 = 0x1u;
L_00231c5c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00231c60:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00231c68, 228)
extern "C" u32 __h18_lift_00231c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00231c68");
extern "C" u32 __h18_lift_00231c68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = (r5) + ((r5 << 2u));
    r1 = (r1) + (r4);
    (void)_cfg_sub_f(r6, 0x65u, N, Z, C, V);
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r3 = 0x1u;
    r2 = (r1) + ((r2 >> 29u));
    r12 = (r2) & ~(0x7u);
    r1 = (r1) - (r12);
    if (Z) { goto L_00231ce4; }
    (void)_cfg_sub_f(r6, 0x66u, N, Z, C, V);
    if (Z) { goto L_00231d18; }
    (void)_cfg_sub_f(r6, 0x67u, N, Z, C, V);
    if (!Z) { goto L_00231ce0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r2 = _cfg_rd8((r0 + 0xd8cu));
    r1 = (r2) | (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8((r0 + 0xd8cu), r1);
L_00231ce0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00231ce4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r2 = _cfg_rd8((r0 + 0xd7cu));
    r1 = (r2) | (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8((r0 + 0xd7cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00231d18:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00231ce0; }
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N == V) { goto L_00231ce0; }
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r2 = _cfg_rd8((r0 + 0xd84u));
    r1 = (r2) | (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8((r0 + 0xd84u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00231d60, 216)
extern "C" u32 __h18_lift_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60");
extern "C" u32 __h18_lift_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r6 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x14u);
    r0 = (sp) + (0x38u);
    r7 = r3;
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[0] = r6;
    s[4] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r4 + 0x8u));
    s[1] = r7;
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r6 = s[0];
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00231df4; }
    r2 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd16s(r1); }
    if (Z) { r0 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { goto L_00231e04; }
L_00231df4:;
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r2 = (r1) & ~(0x8000u);
    r0 = (r0) & ~(0x8000u);
L_00231e04:;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, s[16]);
    r1 = (sp) + (0xcu);
    r3 = r6;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    }
    r2 = r5;
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = 0x2u;
    r0 = __h18_call_00231178(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0023282c, 328)
extern "C" u32 __h18_lift_0023282c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023282c");
extern "C" u32 __h18_lift_0023282c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x900u);
    r6 = r0;
    r0 = _cfg_rd16s((r4 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_00232878; }
L_00232848:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x3eu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00232848; }
    r1 = 0x11eu;
    r2 = (~(0x0u));
    r0 = (r6) + (0x820u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((r4 + 0x3eu), r0);
L_00232878:;
    r0 = _cfg_rd8((r6 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00232900; }
    r1 = 0x14cu;
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = (r6) + (0x800u);
    r1 = 0x14du;
    _cfg_wr16((r5 + 0x20u), r0);
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x22u), r0);
    r1 = 0x14eu;
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x24u), r0);
    r0 = _cfg_rd16((r4 + 0x3eu));
    r5 = 0x0u;
    r0 = (r0) + (0x3u);
    _cfg_wr16((r4 + 0x3eu), r0);
L_002328cc:;
    r1 = (r5) + (0xceu);
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r6) + ((r5 << 1u));
    r1 = (r1) + (0x800u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x26u), r0);
    r0 = _cfg_rd16((r4 + 0x3eu));
    (void)_cfg_sub_f(r5, 0x7eu, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x3eu), r0);
    if (N != V) { goto L_002328cc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00232900:;
    r1 = (r5) + (0x56u);
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r6) + ((r5 << 1u));
    r1 = (r1) + (0x800u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x26u), r0);
    r0 = _cfg_rd16((r4 + 0x3eu));
    (void)_cfg_sub_f(r5, 0x5au, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x3eu), r0);
    if (N != V) { goto L_00232900; }
    r5 = 0x0u;
L_00232934:;
    r1 = (r5) + (0xc6u);
    r0 = 0x2eu;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r6) + ((r5 << 1u));
    r1 = (r1) + (0x900u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x36u), r0);
    r0 = _cfg_rd16((r4 + 0x3eu));
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x3eu), r0);
    if (N != V) { goto L_00232934; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002338c4, 216)
extern "C" u32 __h18_lift_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4");
extern "C" u32 __h18_lift_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((sp + 0x24u));
    r6 = r1;
    r5 = r3; _cfg_logic_f(r5, N, Z);
    r7 = r2;
    r1 = 0x1u;
    if (Z) { goto L_002338f4; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023391c; }
    goto L_00233938;
L_002338f4:;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x1u;
    r2 = r6;
    r1 = r7;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00233938;
L_0023391c:;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r6;
    r2 = 0x1u;
    r1 = r7;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_00233938:;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_logic_f((r5) & (0xffu), N, Z);
    _cfg_wr8(r4, r5);
    r5 = 0x0u;
    r6 = r5;
    if (!Z) { goto L_00233968; }
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_00233968:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0023398c; }
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0022a60c(r0, r1, r2, r3);
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299558(r0, r1, r2, r3);
L_0023398c:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xcu), r0);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00234368, 332)
extern "C" u32 __h18_lift_00234368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234368");
extern "C" u32 __h18_lift_00234368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[448];
    _cfg_zero_sp(sp_buf, 448u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 448));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x13cu);
    r5 = r0;
    r4 = r1;
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r2 = (sp) + (0x108u);
    r1 = (r4) + (0x84u);
    r0 = (sp) + (0x130u);
    r0 = __h18_call_00353364(r0, r1, r2, r3);
    r2 = (sp) + (0x130u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0023442c; }
    r3 = (sp) + (0x108u);
    r2 = (sp) + (0x80u);
    r1 = (r4) + (0x84u);
    r0 = (sp) + (0x130u);
    r0 = __h18_call_00234738(r0, r1, r2, r3);
    r2 = (sp) + (0x130u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0023442c; }
    r0 = (r4) + (0x400u);
    r2 = 0x40u;
    r1 = (sp) + (0xa0u);
    r0 = (r0) + (0x238u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r3 = (sp) + (0x108u);
    r2 = sp;
    r1 = (r4) + (0x84u);
    r0 = (sp) + (0x130u);
    r0 = __h18_call_00234738(r0, r1, r2, r3);
    r2 = (sp) + (0x130u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00234440; }
L_0023442c:;
    r2 = (sp) + (0x100u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x13cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00234440:;
    r1 = (r4) + (0x400u);
    r3 = sp;
    r2 = 0x20u;
    r1 = (r1) + (0x1b8u);
    r0 = r4;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x128u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = (sp) + (0x60u);
    r2 = 0x20u;
    _cfg_wr32((sp + 0x104u), r1);
    r1 = (r4) + (0x400u);
    _cfg_wr32((sp + 0x100u), r0);
    r1 = (r1) + (0x1f8u);
    r0 = r4;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x128u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x100u), r0);
    _cfg_wr32((sp + 0x104u), r1);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x13cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00234b30, 376)
extern "C" u32 __h18_lift_00234b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234b30");
extern "C" u32 __h18_lift_00234b30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x34u);
    r7 = r0;
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = r2;
    r4 = 0x0u;
    r2 = (r0) | (r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00234b60; }
    r0 = __h18_call_0023a308(r0, r1, r2, r3);
    _cfg_wr32(r5, r4);
    _cfg_wr32((r5 + 0x4u), r4);
L_00234b60:;
    r0 = _cfg_rd8((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00234b80; }
    r1 = 0xe0e13883u;
    r0 = r7;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00234b80:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd8((r6 + 0x5u));
    r9 = 0x4008cu;
    r1 = (r1) & ~(0xf00000u);
    r2 = 0x1u;
    r8 = (r0) | ((r1 << 8u));
    r1 = (sp) + (0x18u);
    r0 = (sp) + (0x30u);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_003522ec(r0, r1, r2, r3);
    r1 = 0xd8a083fau;
    r6 = 0xd881388au;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00234bd0; }
L_00234bbc:;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00234bd0:;
    r1 = r0;
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00234c4c; }
    r3 = (sp) + (0x8u);
    r1 = (r5) + (0x8u);
    r0 = 0x1u;
    r2 = 0x40u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r4);
    }
    r1 = r0;
    r2 = r8;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r9;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00354f64(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00234c40; }
    r1 = (((r0 << 22u)) >= 32u ? 0u : ((r1) << (((r0 << 22u)) & 31u)));
    r1 = (((r1 >> 22u)) >= 32u ? 0u : ((r1) >> (((r1 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00234c40; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00234c40; }
L_00234c34:;
    _cfg_wr32(r5, r4);
    _cfg_wr32((r5 + 0x4u), r4);
    goto L_00234bbc;
L_00234c40:;
    r1 = r0;
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00234c5c; }
L_00234c4c:;
    r0 = r7;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00234c5c:;
    r0 = r5;
    r0 = __h18_call_00352b30(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00234c84; }
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0023a308(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00234c34;
L_00234c84:;
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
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
// DECOMP_FUNC(0x00234d4c, 292)
extern "C" u32 __h18_lift_00234d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234d4c");
extern "C" u32 __h18_lift_00234d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[512];
    _cfg_zero_sp(sp_buf, 512u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 512));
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
    r6 = r2; _cfg_logic_f(r6, N, Z);
    r7 = r0;
    r5 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x180u);
    r0 = (sp) + (0x1a8u);
    r4 = r3;
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r8 = 0x0u;
    if (Z) { goto L_00234dfc; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = (sp) + (0xb8u);
    r0 = __h18_call_002a32bc(r0, r1, r2, r3);
    r1 = r5;
    r2 = 0x40u;
    r5 = (sp) + (0xb8u);
    r0 = (sp) + (0xe8u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = r6;
    r0 = (r5) + (0x70u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r2 = (sp) + (0xe0u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (sp) + (0xb8u);
    _cfg_wr32((sp + 0xd0u), r4);
    _cfg_wr32((sp + 0x16cu), s[18]);
    r0 = _cfg_rd32((sp + 0xbcu));
    r0 = (r0) | (0x2u);
    r0 = (r0) | (0x1u);
    _cfg_wr32((sp + 0xbcu), r0);
    r0 = r7;
    if (!Z) { _cfg_wr32(r4, r8); }
    r0 = __h18_call_002a31a8(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002a30a8(r0, r1, r2, r3);
    sp = (sp) + (0x180u);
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
L_00234dfc:;
    r6 = r1;
    r5 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002a32bc(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r2 = (sp) + (0x28u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = sp;
    _cfg_wr32((sp + 0x18u), r4);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0xb4u), r5);
    r0 = (r0) | (0x1u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = r7;
    if (!Z) { _cfg_wr32(r4, r8); }
    r0 = __h18_call_002a31a8(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = __h18_call_002a30a8(r0, r1, r2, r3);
    sp = (sp) + (0x180u);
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
// DECOMP_FUNC(0x002353e8, 280)
extern "C" u32 __h18_lift_002353e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002353e8");
extern "C" u32 __h18_lift_002353e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr8((r4 + 0x14u), r0);
    _cfg_wr8((r4 + 0x15u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = (r4) + (0x400u);
    r1 = 0x80u;
    r0 = (r0) + (0x16cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0xa0u;
    r0 = (r0) + (0x1ecu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1400u);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x1f4u), r0);
    r0 = (r4) + (0x1ecu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x200u), r0);
    r0 = (r4) + (0x1f8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x20cu), r0);
    r0 = (r4) + (0x204u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x218u), r0);
    r0 = (r4) + (0x210u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x224u), r0);
    r0 = (r4) + (0x21cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x230u), r0);
    r0 = (r4) + (0x228u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x23cu), r0);
    r0 = (r4) + (0x234u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0023d558(r0, r1, r2, r3);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x248u), r0);
    r4 = (r4) + (0x240u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00237f9c, 876)
extern "C" u32 __h18_lift_00237f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f9c");
extern "C" u32 __h18_lift_00237f9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0xcu);
    r6 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r7 = 0xffffu;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_00237ff8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002381b0; }
    r1 = _cfg_rd32(r4);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr16((r0 + 0x8u), r6);
    _cfg_wr16((r0 + 0xau), r7);
    goto L_002381ac;
L_00237ff8:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    r3 = r4;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_00237ff8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0023802c; }
    r0 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023802c; }
    r0 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002381b8; }
L_0023802c:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    _cfg_wr32(sp, sp);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd16((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238094; }
    r0 = _cfg_rd32((sp + 0x8u));
    r8 = sp;
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002381e0; }
    r1 = _cfg_rd32(r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd16((r5 + 0x8u));
    _cfg_wr16((r0 + 0x8u), r6);
    r1 = (r1) - (0x1u);
L_00238090:;
    _cfg_wr16((r0 + 0xau), r1);
L_00238094:;
    r9 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r9, r4, N, Z, C, V);
    if (!Z) { goto L_0023822c; }
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { goto L_002380ec; }
    r0 = _cfg_rd32((sp + 0x8u));
    r8 = sp;
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002382b8; }
    r1 = _cfg_rd32(r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd16((r5 + 0xau));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r1);
    _cfg_wr16((r0 + 0xau), r7);
L_002380ec:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r7 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238134; }
    r5 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z) { goto L_00238128; }
L_00238108:;
    r1 = r5;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238108; }
L_00238128:;
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32(r4, r4);
    _cfg_wr32((r4 + 0x4u), r4);
L_00238134:;
    r0 = _cfg_rd32((sp + 0x4u));
    r5 = sp;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r0, r4);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r7);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002381ac; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_002381a0; }
L_00238180:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238180; }
L_002381a0:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
L_002381ac:;
    r0 = 0x1u;
L_002381b0:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002381b8:;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x4u), r2);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r2, r0);
    r0 = _cfg_rd32((r3 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002381ac;
L_002381e0:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002382f8; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023821c; }
L_002381fc:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002381fc; }
L_0023821c:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_002382f8;
L_0023822c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r8 = sp;
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238278; }
    r1 = _cfg_rd32(r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r2 = _cfg_rd16((r5 + 0xau));
    r1 = _cfg_rd16((r9 + 0x8u));
    r5 = r9;
    r2 = (r2) + (0x1u);
    r1 = (r1) - (0x1u);
    _cfg_wr16((r0 + 0x8u), r2);
    goto L_00238090;
L_00238278:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002382f8; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023821c; }
L_00238294:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238294; }
    goto L_0023821c;
L_002382b8:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002382f8; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023821c; }
L_002382d4:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002382d4; }
    goto L_0023821c;
L_002382f8:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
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
// DECOMP_FUNC(0x00238be8, 92)
extern "C" u32 __h18_lift_00238be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238be8");
extern "C" u32 __h18_lift_00238be8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x575u;
    r12 = 0x473908u;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_00238bf8:;
    r2 = (r3) - (r1);
    r2 = (r2) + ((r2 >> 31u));
    r2 = (r1) + (_cfg_asr32(r2, 1u));
    r4 = (r12) + ((r2 << 3u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C && !Z) { r3 = (r2) - (0x1u); }
    if (!C) { r1 = (r2) + (0x1u); }
    if (!Z) { goto L_00238c28; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (r12) + ((r2 << 3u));
    return r0;
L_00238c28:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00238bf8; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00239d2c, 192)
extern "C" u32 __h18_lift_00239d2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00239d2c");
extern "C" u32 __h18_lift_00239d2c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0x20u);
    r8 = r0;
    r7 = r2;
    r0 = _cfg_rd32((sp + 0x44u));
    r4 = _cfg_rd32((r8 + 0x10u));
    r2 = _cfg_rd32((r8 + 0x14u));
    r6 = r1;
    r4 = _cfg_add_f(r4, r0, N, Z, C, V);
    r9 = r3;
    r10 = _cfg_rd32((sp + 0x40u));
    r1 = (sp) + (0x8u);
    r12 = 0x18u;
    r3 = (r2) + (0x0u) + (C ? 1u : 0u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32((r8 + 0x1cu));
    r5 = r3;
    r2 = r4;
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00239dc4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00239dc0; }
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239dc0; }
    r2 = _cfg_add_f(r4, 0x18u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32((r8 + 0x1cu));
    r3 = (r5) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00239dc4; }
L_00239dc0:;
    r0 = 0x0u;
L_00239dc4:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00239de4; }
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = (sp) + (0xcu);
    _cfg_wr32(r6, r0);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x0u;
L_00239de4:;
    sp = (sp) + (0x20u);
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
// DECOMP_FUNC(0x0023a15c, 240)
extern "C" u32 __h18_lift_0023a15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a15c");
extern "C" u32 __h18_lift_0023a15c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r6 = r0;
    r5 = r1;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0035256c(r0, r1, r2, r3);
    r1 = _cfg_rd8s((sp + 0x8u));
    r1 = (r1) - (0x1u);
    r0 = (r1) | ((r0 >> 31u)); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0023a238; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0023a238; }
    r8 = 0xd8a083fau;
    r7 = 0xe0a13899u;
    r9 = 0x10u;
L_0023a19c:;
    r1 = (r6) + ((r4 << 3u));
    r0 = _cfg_rd8((r1 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_0023a1d4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_0023a1d4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023a1d0; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0023a1d4; }
L_0023a1d0:;
    r0 = 0x0u;
L_0023a1d4:;
    r2 = _cfg_rd32(r1);
    r3 = (r0) | (0x40000u);
    r1 = _cfg_rd8((r1 + 0x5u));
    r0 = (r2) & ~(0xf00000u);
    (void)_cfg_sub_f(r9, (r3 >> 14u), N, Z, C, V);
    r2 = (r1) | ((r0 << 8u));
    if (Z) { r0 = ((r3) & 0xFFFFu); }
    if (Z) { (void)_cfg_sub_f(r0, 0x8cu, N, Z, C, V); }
    if (!Z) { goto L_0023a22c; }
    r1 = 0x1u;
    r0 = sp;
    r0 = __h18_call_003523d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0023a224; }
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0023a224; }
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r7; }
L_0023a224:;
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0023a23c; }
L_0023a22c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_0023a19c; }
L_0023a238:;
    r0 = 0x0u;
L_0023a23c:;
    sp = (sp) + (0x14u);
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
// DECOMP_FUNC(0x0023a3dc, 156)
extern "C" u32 __h18_lift_0023a3dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a3dc");
extern "C" u32 __h18_lift_0023a3dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4e6cd0u;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r5 = 0x471b10u;
    r7 = 0x0u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023a428; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023a43c; }
L_0023a408:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) - (0x1u);
    _cfg_wr32(r5, r0);
    r5 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0023a428:;
    r5 = 0xc8a06bf8u;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0023a43c:;
    r6 = 0x472ad8u;
    r0 = _cfg_rd32(r6);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { _cfg_wr32(r6, r7); }
    if (Z) { goto L_0023a408; }
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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
// DECOMP_FUNC(0x0023a558, 200)
extern "C" u32 __h18_lift_0023a558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0023a558");
extern "C" u32 __h18_lift_0023a558(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r7 = r2;
    r8 = r3;
    { u32 _a = (sp + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_00225dac(r0, r1, r2, r3);
    r9 = _cfg_rd32((r0 + 0x10u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + 0x48u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0023a5cc; }
    r0 = r9;
    r0 = __h18_call_003eab5c(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0023a5ac; }
    r0 = _cfg_rd8((r6 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023a5ec; }
    r0 = r9;
    r0 = __h18_call_003aff38(r0, r1, r2, r3);
L_0023a5ac:;
    _cfg_wr32(r7, r10);
    r0 = (~(0x0u));
    _cfg_wr32(r8, r10);
    r1 = r0;
    _cfg_wr32(r4, r10);
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x14u;
L_0023a5c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0023a5cc:;
    _cfg_wr32(r7, r10);
    r0 = (~(0x0u));
    _cfg_wr32(r8, r10);
    r1 = r0;
    _cfg_wr32(r4, r10);
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0xeu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0023a5ec:;
    r2 = r8;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_003ea54c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { goto L_0023a5c8; }
    r0 = _cfg_rd32((r6 + 0x10u));
    _cfg_wr32(r4, r0);
    { u32 _a = r6; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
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
// DECOMP_FUNC(0x0023a784, 64)
extern "C" u32 __h18_lift_0023a784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a784");
extern "C" u32 __h18_lift_0023a784(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0023a79c; }
    r1 = 0x44d0f8u;
    r2 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C) { goto L_0023a7a8; }
L_0023a79c:;
    r0 = 0x0u;
    r1 = r0;
    return r0;
L_0023a7a8:;
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x60u);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0023b260, 348)
extern "C" u32 __h18_lift_0023b260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b260");
extern "C" u32 __h18_lift_0023b260(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r3;
    r5 = r1;
    r8 = r2;
    { u32 _a = r7; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0023b538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r6 = r0;
    if (Z) { goto L_0023b3a4; }
    r0 = _cfg_rd32((r7 + 0x20u));
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0023b314; }
    r8 = _cfg_asr32(r8, 1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = (r8) * (r8);
    if (Z) { goto L_0023b330; }
    r3 = r7;
    r9 = (r9) * (r6);
    r2 = r8;
    r0 = (r9 << 1u);
    r1 = (r5) + ((r0 >> 3u));
    r0 = r4;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r6 = (r8) * (r6);
    r0 = (r9) + ((r9 << 1u));
    r3 = r7;
    r1 = (r5) + ((r0 >> 3u));
    r0 = (r4) + ((r6 >> 3u));
    r2 = r8;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r0 = (r6 << 3u);
    r3 = r7;
    r0 = (r4) + ((r0 >> 3u));
    r2 = r8;
    r1 = r5;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r0 = (r6) + ((r6 << 3u));
    r1 = (r5) + ((r9 >> 3u));
    r0 = (r4) + ((r0 >> 3u));
    r3 = r7;
    r2 = r8;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    goto L_0023b3b4;
L_0023b314:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023b3b4; }
    r1 = _cfg_rd8(r4);
    _cfg_wr8(r5, r1);
    r1 = _cfg_rd8((r4 + 0x4u));
    _cfg_wr8((r5 + 0x1u), r1);
    goto L_0023b3b4;
L_0023b330:;
    r3 = r7;
    r2 = r8;
    r1 = r5;
    r0 = r4;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r9 = (r9) * (r6);
    r6 = (r8) * (r6);
    r3 = r7;
    r1 = (r5) + ((r9 >> 3u));
    r2 = r8;
    r0 = (r4) + ((r6 >> 3u));
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r1 = (r9 << 1u);
    r0 = (r6 << 3u);
    r1 = (r5) + ((r1 >> 3u));
    r0 = (r4) + ((r0 >> 3u));
    r3 = r7;
    r2 = r8;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    r1 = (r9) + ((r9 << 1u));
    r0 = (r6) + ((r6 << 3u));
    r1 = (r5) + ((r1 >> 3u));
    r0 = (r4) + ((r0 >> 3u));
    r3 = r7;
    r2 = r8;
    r0 = __h18_lift_0023b260(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0023b3b4;
L_0023b3a4:;
    r2 = (r0 >> 3u);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_0023b3b4:;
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
// DECOMP_FUNC(0x0023b3bc, 380)
extern "C" u32 __h18_lift_0023b3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b3bc");
extern "C" u32 __h18_lift_0023b3bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r3;
    r5 = r0;
    r6 = r1;
    r8 = r2;
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_0023b538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r7 = r0;
    if (Z) { goto L_0023b520; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0023b47c; }
    r8 = _cfg_asr32(r8, 1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = (r8) * (r8);
    if (Z) { goto L_0023b4a0; }
    r10 = (r8) * (r7);
    r0 = _cfg_rd32((r4 + 0x18u));
    r3 = r4;
    r2 = r8;
    r0 = (r0) * (r10);
    r1 = (r6) + ((r0 >> 3u));
    r0 = r5;
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r9 = (r9) * (r7);
    r3 = r4;
    r0 = r8 + (r0 * r8);
    r2 = r8;
    r1 = (r0) * (r7);
    r0 = (r5) + ((r9 >> 3u));
    r1 = (r6) + ((r1 >> 3u));
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r0 = (r9 << 1u);
    r3 = r4;
    r0 = (r5) + ((r0 >> 3u));
    r2 = r8;
    r1 = r6;
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r0 = (r9) + ((r9 << 1u));
    r1 = (r6) + ((r10 >> 3u));
    r0 = (r5) + ((r0 >> 3u));
    r3 = r4;
    r2 = r8;
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    goto L_0023b530;
L_0023b47c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023b530; }
    r0 = _cfg_rd8(r5);
    _cfg_wr8(r6, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd8((r5 + 0x1u));
    r0 = (r0 << 2u);
    _cfg_wr8((r6 + (r0 >> 3u)), r1);
    goto L_0023b530;
L_0023b4a0:;
    r3 = r4;
    r2 = r8;
    r1 = r6;
    r0 = r5;
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r10 = (r8) * (r7);
    r9 = (r9) * (r7);
    r3 = r4;
    r1 = (r6) + ((r10 >> 3u));
    r2 = r8;
    r0 = (r5) + ((r9 >> 3u));
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r9 << 1u);
    r3 = r4;
    r0 = (r5) + ((r0 >> 3u));
    r1 = (r1) * (r10);
    r2 = r8;
    r1 = (r6) + ((r1 >> 3u));
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r3 = r4;
    r2 = r8;
    r1 = r8 + (r0 * r8);
    r0 = (r9) + ((r9 << 1u));
    r0 = (r5) + ((r0 >> 3u));
    r1 = (r1) * (r7);
    r1 = (r6) + ((r1 >> 3u));
    r0 = __h18_lift_0023b3bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0023b530;
L_0023b520:;
    r2 = (r0 >> 3u);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_0023b530:;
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
// DECOMP_FUNC(0x0023b538, 192)
extern "C" u32 __h18_lift_0023b538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b538");
extern "C" u32 __h18_lift_0023b538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x1401u;
    r3 = (r0) - (0x6700u);
    r3 = _cfg_sub_f(r3, 0x52u, N, Z, C, V);
    if (!Z) { goto L_0023b56c; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r0 = 0x20u; }
    if (Z) { goto L_0023b5ac; }
    r0 = (r1) - (0x8000u);
    r0 = _cfg_sub_f(r0, 0x33u, N, Z, C, V);
    if (!Z) { r0 = (r1) - (0x8000u); }
    if (!Z) { r0 = _cfg_sub_f(r0, 0x34u, N, Z, C, V); }
    if (Z) { goto L_0023b5a8; }
    goto L_0023b5ec;
L_0023b56c:;
    r3 = (r0) - (0x6400u);
    r3 = _cfg_sub_f(r3, 0x354u, N, Z, C, V);
    if (!Z) { goto L_0023b594; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r0 = 0x18u; }
    if (Z) { goto L_0023b5ac; }
    r0 = (r1) - (0x8300u);
    r0 = _cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (Z) { goto L_0023b5a8; }
    goto L_0023b5ec;
L_0023b594:;
    r3 = (r0) - (0x6400u);
    r3 = _cfg_sub_f(r3, 0x358u, N, Z, C, V);
    if (!Z) { goto L_0023b5c0; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0023b5b0; }
L_0023b5a8:;
    r0 = 0x10u;
L_0023b5ac:;
    return r0;
L_0023b5b0:;
    r0 = (r1) - (0x6000u);
    r0 = _cfg_sub_f(r0, 0x760u, N, Z, C, V);
    if (Z) { goto L_0023b5d4; }
    goto L_0023b5ec;
L_0023b5c0:;
    r3 = (r0) - (0x6700u);
    r3 = _cfg_sub_f(r3, 0x56u, N, Z, C, V);
    if (!Z) { goto L_0023b5ec; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0023b5dc; }
L_0023b5d4:;
    r0 = 0x8u;
    return r0;
L_0023b5dc:;
    r0 = (r1) - (0x6700u);
    r0 = _cfg_sub_f(r0, 0x61u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_0023b5ac; }
L_0023b5ec:;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0023b934, 504)
extern "C" u32 __h18_lift_0023b934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023b934");
extern "C" u32 __h18_lift_0023b934(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r7 = r2;
    r1 = sp;
    r0 = 0x208u;
    r0 = __h18_call_002bc9d8(r0, r1, r2, r3);
    r5 = _cfg_rd32(sp);
    r1 = 0x20229u;
    r0 = 0x100u;
    r6 = r5;
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r5 = (r5 + 0x8u);
    r2 = 0x300u;
    _cfg_wr32(r5, r2);
    r5 = (r5 + 0x4u);
    r1 = (r1) + (0x35u);
    _cfg_wr32(r5, r1);
    r5 = (r5 + 0x4u);
    r1 = 0xf025fu;
    r2 = 0x1u;
    _cfg_wr32(r5, r2);
    r5 = (r5 + 0x4u);
    r9 = 0x803f0232u;
    _cfg_wr32(r5, r1);
    r5 = (r5 + 0x4u);
    r1 = 0x30253u;
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r5 = (r5 + 0x8u);
    r0 = 0x0u;
    r8 = r0;
    _cfg_wr32(sp, r5);
L_0023b998:;
    r2 = ((r0 << 3u)) - (r0);
    r1 = (r4) + ((r2 << 4u));
    r1 = _cfg_rd32((r1 + 0x160u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r0) + ((r0 << 1u));
    if (Z) { goto L_0023b9d4; }
    r1 = (r1) + (0x200u);
    r1 = (r1) + (0x3u);
    r1 = (r1) | (0x80000000u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    r1 = (r1) | (0x2f0000u);
    _cfg_wr32(r5, r1);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r5, r8);
    goto L_0023b9e8;
L_0023b9d4:;
    r1 = (r1) + (0x200u);
    r1 = (r1) + (0x5u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    r1 = (r1) | (0xf0000u);
    _cfg_wr32(r5, r1);
L_0023b9e8:;
    r2 = (r0) + ((r0 << 2u));
    r5 = (r5) + (0x4u);
    r1 = (r4) + ((r2 << 2u));
    r1 = _cfg_rd8((r1 + 0x6a0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023ba14; }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    r5 = _b + 8u;
    }
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
    _cfg_wr32(r5, r8);
    r5 = (r5 + 0x4u);
L_0023ba14:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0023b998; }
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023ba4c; }
    r0 = r4;
    r1 = (r4) + (0x4u);
    r0 = __h18_call_0023bcfc(r0, r1, r2, r3);
    r0 = (r0) - (r4);
    r0 = (r0) - (0x4u);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    _cfg_wr32(r4, r1);
L_0023ba4c:;
    r0 = _cfg_rd32(r4);
    r1 = (r4) + (0x4u);
    r2 = (((r0 << 2u)) >= 32u ? 0u : ((r2) << (((r0 << 2u)) & 31u)));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r7;
    r1 = (r5) + ((r0 << 2u));
    r0 = r4;
    _cfg_wr32(sp, r1);
    r0 = __h18_call_0023bc5c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
L_0023ba80:;
    r2 = ((r1 << 3u)) - (r1);
    r2 = (r4) + ((r2 << 4u));
    r2 = _cfg_rd32((r2 + 0x160u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = (r1) + ((r1 << 1u));
    if (Z) { goto L_0023babc; }
    r2 = (r2) + (0x200u);
    r2 = (r2) + (0x3u);
    r2 = (r2) | (0x80000000u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    r2 = (r2) | (0x2f0000u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r8);
    goto L_0023bad0;
L_0023babc:;
    r2 = (r2) + (0x200u);
    r2 = (r2) + (0x5u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    r2 = (r2) | (0xf0000u);
    _cfg_wr32(r0, r2);
L_0023bad0:;
    r2 = (r1) + ((r1 << 2u));
    r0 = (r0) + (0x4u);
    r2 = (r4) + ((r2 << 2u));
    r2 = _cfg_rd8((r2 + 0x6a0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023bafc; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    r0 = _b + 8u;
    }
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r8);
    r0 = (r0 + 0x4u);
L_0023bafc:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0023ba80; }
    _cfg_wr32(sp, r0);
    r0 = (r0) - (r6);
    r0 = (r0) & ~(0x3u);
    r0 = __h18_call_002af630(r0, r1, r2, r3);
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
// DECOMP_FUNC(0x0023d04c, 316)
extern "C" u32 __h18_lift_0023d04c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0023d04c");
extern "C" u32 __h18_lift_0023d04c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r0 = _cfg_rd32((sp + 0x10u));
    r5 = r2;
    r6 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023d070; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x8u));
L_0023d070:;
    /* nop/hint */
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r2 = (r5) + ((r5 << 1u));
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    r2 = ((r5 << 7u)) - (r2);
    r12 = 0x44d35cu;
    r2 = (r6) + ((r2 << 3u));
    r3 = 0xfu;
    r4 = ((r2) & 0xFFFFu);
    if (Z) { r12 = (r12) + (0xb4u); }
    if (Z) { r3 = 0x3eu; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_0023d0d8; }
L_0023d0ac:;
    r5 = (r2) + ((r2 << 1u));
    r5 = (r12) + ((r5 << 2u));
    r5 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { goto L_0023d0cc; }
    r1 = (r2) + ((r2 << 1u));
    r1 = (r12) + ((r1 << 2u));
    goto L_0023d0d8;
L_0023d0cc:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023d0ac; }
L_0023d0d8:;
    r2 = _cfg_rd16((r0 + 0x70u));
    r0 = _cfg_rd16((r0 + 0x72u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = (r2) + ((r2 << 1u));
    r2 = ((r2 << 7u)) - (r3);
    r0 = (r0) + ((r2 << 3u));
    r12 = ((r0) & 0xFFFFu);
    if (Z) { goto L_0023d17c; }
    r3 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0023d138; }
    r0 = (r3) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = _cfg_rd32((r1 + 0x4u)); }
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_0023d138; }
L_0023d11c:;
    r5 = (r4) + ((r2 << 1u));
    r5 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    if (Z) { goto L_0023d168; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023d11c; }
L_0023d138:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (N != V) { r2 = 0x2u; }
    if (N == V) { goto L_0023d17c; }
L_0023d148:;
    r4 = (r1) + ((r0 << 1u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (Z) { goto L_0023d168; }
    r4 = (r2) + ((r0 << 1u));
    r4 = _cfg_rd16((r1 + r4));
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_0023d170; }
L_0023d168:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0023d170:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023d148; }
L_0023d17c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0023d5e4, 1328)
extern "C" u32 __h18_lift_0023d5e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023d5e4");
extern "C" u32 __h18_lift_0023d5e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r9 = 0x0u;
    r3 = _cfg_rd16((r1 + 0x36u));
    r1 = _cfg_rd8((r7 + 0x35u));
    r4 = r9;
    r5 = r9;
    r0 = (r3 << 20u); _cfg_logic_f(r0, N, Z);
    r0 = _cfg_rd32((r7 + 0x38u));
    if (!Z) { r4 = 0x1u; }
    _cfg_logic_f((r0) & (0x7fu), N, Z);
    if (Z) { goto L_0023d620; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { r4 = (r4) | (0x4u); }
L_0023d620:;
    r12 = _cfg_rd8((r7 + 0x32u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r12 = _cfg_rd8((r7 + 0x33u)); }
    if (Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0023d644; }
    r12 = _cfg_rd8((r7 + 0x34u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_0023d648; }
L_0023d644:;
    r4 = (r4) | (0x80u);
L_0023d648:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_logic_f((r0) & (0x4000u), N, Z); }
    if (!Z) { r4 = (r4) | (0x40u); }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r4 = (r4) | (0x100u); }
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { r4 = (r4) | (0x200u); }
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { r4 = (r4) | (0x400u); }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { r4 = (r4) | (0x800u); }
    r2 = (r1 >> 7u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r4 = (r4) | (0x1000u); }
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (!Z) { r4 = (r4) | (0x2000u); }
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (!Z) { r4 = (r4) | (0x4000u); }
    _cfg_logic_f((r0) & (0x10000000u), N, Z);
    if (!Z) { r4 = (r4) | (0x8000u); }
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r4 = (r4) | (0x10000u); }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    r2 = _cfg_rd8((r7 + 0x4fu));
    if (!Z) { r4 = (r4) | (0x20000u); }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r4 = (r4) | (0x80000u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x100000u); }
    _cfg_logic_f((r3) & (0x1000u), N, Z);
    if (!Z) { r4 = (r4) | (0x800000u); }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { r4 = (r4) | (0x2000000u); }
    if (Z) { goto L_0023d6fc; }
L_0023d6cc:;
    r1 = _cfg_rd8((r7 + 0x2fu));
    r8 = (r6) + (0x100u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    r1 = _cfg_rd8((r7 + 0x56u));
    if (Z) { r4 = (r4) | (0x4000000u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x8000000u); }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0023d730; }
    _cfg_logic_f((r4) & (0x1000000u), N, Z);
    if (!Z) { goto L_0023d72c; }
    goto L_0023d710;
L_0023d6fc:;
    r1 = _cfg_rd8((r7 + 0x23u));
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V); }
    if (Z) { r4 = (r4) | (0x1000000u); }
    goto L_0023d6cc;
L_0023d710:;
    r1 = _cfg_rd16((r8 + 0xc6u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0023d730; }
    r2 = _cfg_rd16s((r8 + 0xb4u));
    r1 = _cfg_rd16s((r8 + 0xb6u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0023d730; }
L_0023d72c:;
    r5 = 0x1u;
L_0023d730:;
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (Z) { goto L_0023d748; }
    r1 = _cfg_rd16s((r8 + 0xbau));
    r2 = _cfg_rd16s((r8 + 0xb8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r5 = (r5) | (0x2u); }
L_0023d748:;
    _cfg_logic_f((r4) & (0x4u), N, Z);
    r10 = 0x0u;
    if (Z) { goto L_0023d7e0; }
    _cfg_logic_f((r4) & (0x1000000u), N, Z);
    if (!Z) { goto L_0023d7dc; }
    r1 = (r0) & (0x7fu);
    r0 = sp;
    _cfg_wr16(sp, r10);
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r8 + 0xc6u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r5 = (r5) | (0x4u); }
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_0023d790; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { r5 = (r5) | (0x1u); }
    goto L_0023d7e0;
L_0023d790:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0023d7e0; }
    r0 = _cfg_rd32((r7 + 0x38u));
    _cfg_wr16(sp, r10);
    r1 = (r0) & (0x7fu);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0023d7cc; }
L_0023d7b8:;
    r0 = _cfg_rd32((r7 + 0x38u));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0023d7e0; }
    goto L_0023d7dc;
L_0023d7cc:;
    r5 = (r5) | (0x4u);
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { goto L_0023d7b8; }
    goto L_0023d7e0;
L_0023d7dc:;
    r5 = (r5) | (0x4u);
L_0023d7e0:;
    _cfg_logic_f((r4) & (0x100u), N, Z);
    if (Z) { goto L_0023d7fc; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xdu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x100u); }
L_0023d7fc:;
    _cfg_logic_f((r4) & (0x200u), N, Z);
    if (Z) { goto L_0023d818; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x12u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x200u); }
L_0023d818:;
    _cfg_logic_f((r4) & (0x400u), N, Z);
    if (Z) { goto L_0023d834; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x13u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x400u); }
L_0023d834:;
    _cfg_logic_f((r4) & (0x800u), N, Z);
    if (Z) { goto L_0023d850; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x12u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r5) | (0x800u); }
L_0023d850:;
    _cfg_logic_f((r4) & (0x1000u), N, Z);
    if (Z) { goto L_0023d86c; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x13u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r5) | (0x1000u); }
L_0023d86c:;
    _cfg_logic_f((r4) & (0x2000u), N, Z);
    if (Z) { goto L_0023d888; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x14u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x2000u); }
L_0023d888:;
    _cfg_logic_f((r4) & (0x4000u), N, Z);
    if (Z) { goto L_0023d8a4; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xeu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x4000u); }
L_0023d8a4:;
    _cfg_logic_f((r4) & (0x8000u), N, Z);
    if (Z) { goto L_0023d8c0; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xfu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x8000u); }
L_0023d8c0:;
    _cfg_logic_f((r4) & (0x10000u), N, Z);
    if (Z) { goto L_0023d8dc; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x10u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x10000u); }
L_0023d8dc:;
    _cfg_logic_f((r4) & (0x20000u), N, Z);
    if (Z) { goto L_0023d8f8; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x11u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x20000u); }
L_0023d8f8:;
    _cfg_logic_f((r4) & (0x80000u), N, Z);
    if (Z) { goto L_0023d918; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { r5 = (r5) | (0x80000u); }
L_0023d918:;
    _cfg_logic_f((r4) & (0x100000u), N, Z);
    if (Z) { goto L_0023d964; }
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0023d944; }
    r1 = _cfg_rd32((r6 + 0x278u));
    r0 = _cfg_rd16s((r8 + 0xb6u));
    r1 = _cfg_rd16s((r1 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023d964; }
    goto L_0023d960;
L_0023d944:;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0023d960; }
    r0 = _cfg_rd32((r6 + 0x27cu));
    r1 = _cfg_rd16s((r8 + 0xb6u));
    r0 = _cfg_rd16s((r0 + 0xeu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023d964; }
L_0023d960:;
    r5 = (r5) | (0x100000u);
L_0023d964:;
    _cfg_logic_f((r4) & (0x200000u), N, Z);
    if (Z) { goto L_0023d980; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x1bu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x200000u); }
L_0023d980:;
    _cfg_logic_f((r4) & (0x400000u), N, Z);
    if (Z) { goto L_0023d99c; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x1cu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r5 = (r5) | (0x400000u); }
L_0023d99c:;
    _cfg_logic_f((r4) & (0x800000u), N, Z);
    if (Z) { goto L_0023d9c8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { goto L_0023d9c4; }
    r0 = _cfg_rd32((r0 + 0xe0u));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0023d9c8; }
L_0023d9c4:;
    r5 = (r5) | (0x800000u);
L_0023d9c8:;
    _cfg_logic_f((r4) & (0x1000000u), N, Z);
    if (Z) { goto L_0023d9e0; }
    r0 = r6;
    r0 = __h18_call_0033fd64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) | (0x1000000u); }
L_0023d9e0:;
    _cfg_logic_f((r4) & (0x2000000u), N, Z);
    if (Z) { goto L_0023d9f4; }
    r0 = __h18_call_0033fe88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) | (0x2000000u); }
L_0023d9f4:;
    _cfg_logic_f((r4) & (0x4000000u), N, Z);
    if (Z) { goto L_0023da08; }
    r0 = _cfg_rd16((r8 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x4000000u); }
L_0023da08:;
    _cfg_logic_f((r4) & (0x8000000u), N, Z);
    if (Z) { goto L_0023da30; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r1 = _cfg_rd16s((r0 + 0x6au));
    r0 = _cfg_rd16s((r0 + 0x68u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { r5 = (r5) | (0x8000000u); }
L_0023da30:;
    _cfg_logic_f((r4) & (0x80u), N, Z);
    if (Z) { goto L_0023da8c; }
    r0 = _cfg_rd8((r7 + 0x35u));
    r0 = (r0) & (0x1u);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd8s((r7 + 0x34u));
    r2 = _cfg_rd8s((r7 + 0x33u));
    r1 = _cfg_rd8s((r7 + 0x32u));
    r0 = r6;
    r0 = __h18_call_0033fb24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x80u); }
    _cfg_logic_f((r5) & (0x80u), N, Z);
    if (Z) { goto L_0023da80; }
    r0 = (r4) & ~(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0023da8c; }
    r5 = (r5) | (0x1u);
    _cfg_logic_f((r5) & (0x80u), N, Z);
    if (!Z) { goto L_0023da8c; }
L_0023da80:;
    r0 = (r4) & (r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r5 = (r5) | (0x80u); }
L_0023da8c:;
    _cfg_logic_f((r4) & (0x40u), N, Z);
    if (Z) { goto L_0023db00; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xbu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0xbu;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z) { goto L_0023db00; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xau;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0xau;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z) { goto L_0023db00; }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x7u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x7u;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { r5 = (r5) | (0x40u); }
L_0023db00:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r9 = 0x3u; }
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
// DECOMP_FUNC(0x0023db14, 640)
extern "C" u32 __h18_lift_0023db14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023db14");
extern "C" u32 __h18_lift_0023db14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r8 = 0x0u;
    r5 = r8;
    r2 = _cfg_rd16((r2 + 0x36u));
    sp = (sp) - (0xcu);
    r4 = r8;
    r2 = (((r2 << 20u)) >= 32u ? 0u : ((r2) << (((r2 << 20u)) & 31u))); _cfg_logic_f(r2, N, Z);
    r2 = _cfg_rd32((r6 + 0x38u));
    if (!Z) { r5 = 0x1u; }
    _cfg_logic_f((r2) & (0x7fu), N, Z);
    r2 = _cfg_rd8((r6 + 0x35u));
    if (!Z) { r5 = (r5) | (0x4u); }
    _cfg_logic_f((r2) & (0x8u), N, Z);
    if (!Z) { r5 = (r5) | (0x2000000u); }
    if (Z) { goto L_0023db8c; }
L_0023db54:;
    r2 = _cfg_rd8((r6 + 0x2fu));
    r9 = 0x0u;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x4000000u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0023dc54; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r7 = r0;
    if (Z) { goto L_0023dbb4; }
    r0 = _cfg_rd16((r7 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0023dba0; }
    goto L_0023dbb4;
L_0023db8c:;
    r2 = _cfg_rd8((r6 + 0x23u));
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V); }
    if (Z) { r5 = (r5) | (0x1000000u); }
    goto L_0023db54;
L_0023dba0:;
    r0 = r7;
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_0023dbb4:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_0023dc2c; }
    _cfg_wr16(sp, r9);
    r0 = _cfg_rd32((r6 + 0x38u));
    r1 = (r0) & (0x7fu);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r7 + 0x72u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r4 = (r4) | (0x4u); }
    _cfg_logic_f((r4) & (0x4u), N, Z);
    if (Z) { goto L_0023dbf4; }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { r4 = (r4) | (0x1u); }
    goto L_0023dc2c;
L_0023dbf4:;
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0023dc2c; }
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_wr16((sp + 0x4u), r9);
    r1 = (r0) & (0x7fu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0023dc44; }
L_0023dc1c:;
    r0 = _cfg_rd32((r6 + 0x38u));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x4u); }
L_0023dc2c:;
    _cfg_logic_f((r5) & (0x4000000u), N, Z);
    if (Z) { goto L_0023dd54; }
    r0 = _cfg_rd16((r7 + 0x72u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023dd50; }
    goto L_0023dd54;
L_0023dc44:;
    r4 = (r4) | (0x4u);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { goto L_0023dc1c; }
    goto L_0023dc2c;
L_0023dc54:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023dc88; }
    r0 = __h18_call_0025452c(r0, r1, r2, r3);
L_0023dc60:;
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_0023dd8c; }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0023dcb0; }
    r0 = _cfg_rd16((r7 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xf9u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0023dc9c; }
    goto L_0023dcb0;
L_0023dc88:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0023dc60;
L_0023dc9c:;
    r0 = r7;
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_0023dcb0:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_0023dd28; }
    _cfg_wr16(sp, r9);
    r0 = _cfg_rd32((r6 + 0x38u));
    r1 = (r0) & (0x7fu);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r7 + 0x44u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r4 = (r4) | (0x4u); }
    _cfg_logic_f((r4) & (0x4u), N, Z);
    if (Z) { goto L_0023dcf0; }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { r4 = (r4) | (0x1u); }
    goto L_0023dd28;
L_0023dcf0:;
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0023dd28; }
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_wr16((sp + 0x4u), r9);
    r1 = (r0) & (0x7fu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0023dd40; }
L_0023dd18:;
    r0 = _cfg_rd32((r6 + 0x38u));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x4u); }
L_0023dd28:;
    _cfg_logic_f((r5) & (0x4000000u), N, Z);
    if (Z) { goto L_0023dd54; }
    r0 = _cfg_rd16((r7 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023dd50; }
    goto L_0023dd54;
L_0023dd40:;
    r4 = (r4) | (0x4u);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { goto L_0023dd18; }
    goto L_0023dd28;
L_0023dd50:;
    r4 = (r4) | (0x4000000u);
L_0023dd54:;
    _cfg_logic_f((r5) & (0x1000000u), N, Z);
    if (Z) { goto L_0023dd6c; }
    r0 = 0x0u;
    r0 = __h18_call_0033fd64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x1000000u); }
L_0023dd6c:;
    _cfg_logic_f((r5) & (0x2000000u), N, Z);
    if (Z) { goto L_0023dd80; }
    r0 = __h18_call_0033fe88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x2000000u); }
L_0023dd80:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { r8 = 0x3u; }
    r0 = r8;
L_0023dd8c:;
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
// DECOMP_FUNC(0x0023df18, 280)
extern "C" u32 __h18_lift_0023df18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023df18");
extern "C" u32 __h18_lift_0023df18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0023df38; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023e02c; }
    goto L_0023df4c;
L_0023df38:;
    /* nop/hint */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0023e02c; }
L_0023df4c:;
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r9 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0023e02c; }
L_0023df7c:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r9) + ((r0 << 5u));
    r1 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r0 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_0023e020; }
    r11 = _cfg_rd8(r0);
    r0 = _cfg_rd8((r0 + 0x1u));
    r1 = r0;
    _cfg_wr32(sp, r0);
    r0 = r11;
    r0 = __h18_call_002baaa4(r0, r1, r2, r3);
    r7 = r0;
    r1 = _cfg_rd32(sp);
    r0 = r11;
    r0 = __h18_call_002ba9d8(r0, r1, r2, r3);
    r10 = r0;
    r2 = 0x0u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = r11;
    r0 = __h18_call_002ba9d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0023e010; }
    r1 = _cfg_rd8((r7 + 0x3u));
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x2u), r0);
    r1 = (r1) & ~(0x1fu);
    r2 = r0;
    _cfg_wr8((r7 + 0x3u), r1);
    r1 = _cfg_rd32(sp);
    r0 = r11;
    r0 = __h18_call_002c0c74(r0, r1, r2, r3);
L_0023e010:;
    r1 = (r6) ^ (0x1u);
    r2 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0023e020:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_0023df7c; }
L_0023e02c:;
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
// DECOMP_FUNC(0x0023ed24, 412)
extern "C" u32 __h18_lift_0023ed24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ed24");
extern "C" u32 __h18_lift_0023ed24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x4u;
    r0 = (~(0x0u));
    _cfg_wr8(r4, r1);
    _cfg_wr16((r4 + 0x8u), r0);
    r1 = _cfg_rd16(r2);
    r5 = r2;
    _cfg_wr16((r4 + 0x2u), r1);
    _cfg_wr16((r4 + 0x4u), r0);
    _cfg_wr16((r4 + 0x6u), r0);
    r1 = 0xc8u;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x88u));
    r7 = 0x1u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd8((r5 + 0x3u));
    r1 = 0x100u;
    r0 = (r0) & (0x1u);
    _cfg_wr8((r4 + 0xd4u), r0);
    r0 = _cfg_rd8((r5 + 0x9eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x9fu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { _cfg_wr8((r4 + 0xd4u), r7); }
    if (Z) { _cfg_wr8((r4 + 0xd4u), r6); }
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr16((r4 + 0xd6u), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr16((r4 + 0xd8u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr16((r4 + 0xdau), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr16((r4 + 0xdcu), r0);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr16((r4 + 0xdeu), r0);
    r0 = _cfg_rd16((r5 + 0xeu));
    _cfg_wr16((r4 + 0xe0u), r0);
    r0 = _cfg_rd16((r5 + 0x10u));
    _cfg_wr16((r4 + 0xe2u), r0);
    r0 = _cfg_rd16((r5 + 0x12u));
    _cfg_wr16((r4 + 0xe4u), r0);
    r0 = _cfg_rd16((r5 + 0x14u));
    _cfg_wr16((r4 + 0xe6u), r0);
    r0 = _cfg_rd32((r4 + 0xd6u));
    _cfg_wr32((r4 + 0xe8u), r0);
    r0 = _cfg_rd32((r4 + 0xdau));
    _cfg_wr32((r4 + 0xecu), r0);
    r0 = _cfg_rd32((r4 + 0xdeu));
    _cfg_wr32((r4 + 0xf0u), r0);
    r0 = _cfg_rd32((r4 + 0xe2u));
    _cfg_wr32((r4 + 0xf4u), r0);
    r0 = _cfg_rd16((r4 + 0xe6u));
    _cfg_wr16((r4 + 0xf8u), r0);
    _cfg_wr16((r4 + 0xfau), r6);
    _cfg_wr16((r4 + 0xfcu), r6);
    _cfg_wr16((r4 + 0xfeu), r6);
    r0 = _cfg_rd8((r5 + 0x2u));
    _cfg_wr16((r1 + r4), r0);
    _cfg_wr32((r4 + 0x184u), r6);
    _cfg_wr32((r4 + 0x14cu), r6);
    _cfg_wr32((r4 + 0x150u), r6);
    _cfg_wr32((r4 + 0x154u), r6);
    _cfg_wr32((r4 + 0x158u), r6);
    _cfg_wr32((r4 + 0x15cu), r6);
    _cfg_wr32((r4 + 0x160u), r6);
    _cfg_wr32((r4 + 0x164u), r6);
    _cfg_wr32((r4 + 0x168u), r6);
    _cfg_wr32((r4 + 0x16cu), r6);
    _cfg_wr32((r4 + 0x170u), r6);
    _cfg_wr32((r4 + 0x174u), r6);
    _cfg_wr32((r4 + 0x178u), r6);
    _cfg_wr32((r4 + 0x17cu), r6);
    r0 = 0x0u;
    r1 = 0x12u;
    _cfg_wr32((r4 + 0x180u), r6);
L_0023ee5c:;
    r2 = (r5) + ((r0 << 1u));
    r3 = (r4) + ((r0 << 1u));
    r12 = _cfg_rd16((r2 + 0x24u));
    r3 = (r3) + (0x100u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr16((r3 + 0x2u), r12);
    r2 = _cfg_rd16((r2 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r3 + 0x26u), r2);
    if (!Z) { goto L_0023ee5c; }
    r0 = _cfg_rd8((r5 + 0x6bu));
    _cfg_wr8((r4 + 0x14au), r0);
    r0 = _cfg_rd16((r4 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x14bu), r7); }
    if (Z) { goto L_0023eebc; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x14bu), r6); }
    if (Z) { goto L_0023eebc; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr8((r4 + 0x14bu), r0); }
L_0023eebc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002406f8, 76)
extern "C" u32 __h18_lift_002406f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002406f8");
extern "C" u32 __h18_lift_002406f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
L_002406fc:;
    r12 = 0x48bcu;
    r3 = (r0) + ((r2 << 2u));
    r12 = _cfg_rd32((r12 + r3));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_00240724; }
    r3 = (r3) + (0x4000u);
    r3 = (r3) + (0x8c0u);
    r3 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0024072c; }
L_00240724:;
    r0 = 0x1u;
    return r0;
L_0024072c:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_002406fc; }
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002407a8, 436)
extern "C" u32 __h18_lift_002407a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002407a8");
extern "C" u32 __h18_lift_002407a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44b7u;
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002407dc; }
    r0 = 0x434290u;
    r1 = r5;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00240938; }
L_002407dc:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00240618(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024093c; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0024081c; }
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ade5c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024093c; }
L_0024081c:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (Z) { goto L_002408bc; }
    r1 = 0x4u;
    r0 = r1;
    r6 = (r4) + (0x1fc0u);
    r3 = (r1) + (0x32u);
L_00240838:;
    r2 = _cfg_rd32(r6);
    r12 = (r0) + ((r0 << 4u));
    r12 = (r12) + ((r0 << 6u));
    r12 = _cfg_rd32((r2 + (r12 << 3u)));
    r2 = (r2 + (r12 << 3u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_0024086c; }
    _cfg_logic_f((r12) & (0x40u), N, Z);
    if (!Z) { goto L_0024086c; }
    _cfg_logic_f((r12) & (0x10u), N, Z);
    if (Z) { goto L_0024086c; }
    r7 = _cfg_rd32(r2);
    r7 = (r7) | (0x800000u);
    _cfg_wr32(r2, r7);
L_0024086c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00240838; }
    r12 = (r4) + (0x1c00u);
    r12 = (r12) + (0x298u);
L_00240880:;
    r2 = (r1) + ((r1 << 2u));
    r0 = _cfg_rd32(r12);
    r2 = (r2) + ((r1 << 6u));
    r2 = (r0) + ((r2 << 2u));
    r0 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002408b0; }
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_002408b0; }
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { r0 = (r0) | (0x40000u); }
    if (!Z) { _cfg_wr32((r2 + 0x50u), r0); }
L_002408b0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00240880; }
L_002408bc:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = 0x4342c8u;
    r2 = 0x1u;
    r0 = (r0) | (0x4u);
    _cfg_wr32((r5 + 0xcu), r0);
    r0 = _cfg_rd32(r6);
    r1 = r4;
    r0 = __h18_call_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00240928; }
    r0 = 0x1fc8u;
    r1 = _cfg_rd16s((r0 + r4));
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00240920; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00240920; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_00240920; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
L_00240920:;
    r1 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0x760u), r0);
L_00240928:;
    r0 = 0x10u;
    _cfg_wr32(r5, r0);
    r0 = 0x1u;
    _cfg_wr32((r5 + 0x10u), r0);
L_00240938:;
    r0 = 0x0u;
L_0024093c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00240ac0, 220)
extern "C" u32 __h18_lift_00240ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00240ac0");
extern "C" u32 __h18_lift_00240ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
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
    sp = (sp) - (0xacu);
    r8 = r0;
    r7 = r1;
    r0 = r1;
    r0 = __h18_call_00336fdc(r0, r1, r2, r3);
    r0 = 0x1e88u;
    r2 = (~(0x0u));
    r1 = 0xa8u;
    r4 = _cfg_rd32((r0 + r7));
    r0 = sp;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x2au;
    r0 = sp;
    r0 = __h18_call_0030a6f4(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    r4 = r5;
    if (!Z && (N == V)) { r9 = sp; }
    if (Z || (N != V)) { goto L_00240b78; }
L_00240b14:;
    r1 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = r7;
    r0 = __h18_call_00339404(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00240b6c; }
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r1 = 0x1u;
    r0 = __h18_call_00294334(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_00339444(r0, r1, r2, r3);
    r0 = (r7) + ((r5 << 3u));
    r1 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x3e8u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r7;
    r0 = __h18_call_0033854c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
L_00240b6c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00240b14; }
L_00240b78:;
    r0 = 0x5u;
    _cfg_wr32(r8, r0);
    r1 = r7;
    r0 = r8;
    _cfg_wr32((r8 + 0x8u), r5);
    r0 = __h18_call_00334a6c(r0, r1, r2, r3);
    sp = (sp) + (0xacu);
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
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x00241b94, 220)
extern "C" u32 __h18_lift_00241b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b94");
extern "C" u32 __h18_lift_00241b94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x15u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00241c00; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00241c00; }
L_00241bd4:;
    r3 = (r1) + ((r1 << 3u));
    r3 = (r3) + ((r1 << 4u));
    r3 = _cfg_rd8((r4 + (r3 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_00241bf4; }
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    goto L_00241c24;
L_00241bf4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00241bd4; }
L_00241c00:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_00241c68; }
L_00241c08:;
    r1 = (r0) + ((r0 << 3u));
    r1 = (r1) + ((r0 << 4u));
    r3 = _cfg_rd8((r4 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_00241c2c; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
L_00241c24:;
    r0 = (r4) + ((r0 << 2u));
    goto L_00241c4c;
L_00241c2c:;
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd8((r1 + 0x64u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00241c5c; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x64u);
L_00241c4c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_00241c6c; }
    goto L_00241c68;
L_00241c5c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_00241c08; }
L_00241c68:;
    r0 = 0x0u;
L_00241c6c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00242364, 264)
extern "C" u32 __h18_lift_00242364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00242364");
extern "C" u32 __h18_lift_00242364(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x108u);
    r4 = 0x600001u;
    r2 = sp;
    r0 = __h18_call_00243234(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x400000u; }
    if (Z) { goto L_00242454; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00242454; }
    r4 = 0x44ea80u;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = __h18_call_00242964(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xfcu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0024243c; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { r2 = 0x6u; }
    if (Z) { goto L_00242424; }
    if (!Z && (N == V)) { goto L_002423f0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0x2u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r2 = 0x3u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r2 = 0x4u; }
    if (Z) { goto L_00242424; }
    goto L_00242420;
L_002423f0:;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { r2 = 0x5u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (Z) { r2 = 0x7u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    if (Z) { r2 = 0x8u; }
    if (Z) { goto L_00242424; }
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (Z) { r2 = 0x9u; }
    if (Z) { goto L_00242424; }
L_00242420:;
    r2 = 0x0u;
L_00242424:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = sp;
    r0 = __h18_call_001e192c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00242450;
L_0024243c:;
    r3 = 0x4u;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = r3;
    r1 = (sp) + (0x104u);
    r0 = __h18_call_0025cc14(r0, r1, r2, r3);
L_00242450:;
    r4 = 0x400002u;
L_00242454:;
    sp = (sp) + (0x108u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00242964, 284)
extern "C" u32 __h18_lift_00242964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00242964");
extern "C" u32 __h18_lift_00242964(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x98u));
    r7 = 0x0u;
    r0 = (r0) & ~(0x2u);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    _cfg_wr32((r4 + 0x98u), r0);
    if (!Z) { goto L_00242a78; }
    r6 = _cfg_rd32((r5 + 0x8cu));
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00242a78; }
L_00242998:;
    r1 = _cfg_rd32((r6 + 0x98u));
    r1 = (r1) & (0x3u);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r6 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!Z) { goto L_00242a0c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00242a78; }
    r0 = _cfg_rd32((r6 + 0x98u));
    r2 = r6;
    r1 = r2;
    r0 = (r0) & ~(0x2u);
    _cfg_wr32((r6 + 0x98u), r0);
    r0 = r5;
    _cfg_wr32((r6 + 0x94u), r7);
    r0 = __h18_call_0025c888(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8cu));
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00242a78; }
L_002429e8:;
    r2 = _cfg_rd32((r1 + 0x98u));
    r2 = (r2) & (0x3u);
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r1 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_00242a1c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00242a2c; }
    goto L_00242a78;
L_00242a0c:;
    r6 = _cfg_rd32((r6 + 0xacu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00242998; }
    goto L_00242a78;
L_00242a1c:;
    r1 = _cfg_rd32((r1 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002429e8; }
    goto L_00242a78;
L_00242a2c:;
    r2 = r6;
    r0 = r5;
    r0 = __h18_call_0025c888(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8cu));
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00242a78; }
L_00242a48:;
    r2 = _cfg_rd32((r1 + 0x98u));
    r2 = (r2) & (0x3u);
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r1 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_00242a6c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00242a2c; }
    goto L_00242a78;
L_00242a6c:;
    r1 = _cfg_rd32((r1 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00242a48; }
L_00242a78:;
    _cfg_wr32((r4 + 0x94u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00244f88, 196)
extern "C" u32 __h18_lift_00244f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00244f88");
extern "C" u32 __h18_lift_00244f88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = 0x0u;
    r5 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x18u);
    r1 = 0x3u;
    r7 = r2;
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0x168u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    s[17] = s[0];
    s[18] = s[1];
    s[19] = s[2];
    s[16] = s[3];
    r8 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = 0x200b38u;
    r0 = __h18_call_002861f8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00245038; }
    r1 = 0x168u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002fdd60(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32(r4, r5);
    if (!Z) { _cfg_wr32(r5, r0); }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x30u), r6);
    _cfg_wr8((r4 + 0x150u), r7);
    _cfg_wr8((r4 + 0x45u), r8);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    _cfg_wr32((r4 + 0x48u), s[16]);
    _cfg_wr32((r4 + 0x15cu), r0);
    _cfg_wr32((r4 + 0x164u), r0);
L_00245038:;
    sp = (sp) + (0x18u);
    r0 = r4;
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
// DECOMP_FUNC(0x002451c8, 336)
extern "C" u32 __h18_lift_002451c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002451c8");
extern "C" u32 __h18_lift_002451c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r2 << 1u);
    r0 = (r0) - (0x2u);
    r7 = r1;
    r4 = r2;
    r1 = (r5) + (0x1u);
    r11 = (r5) * (r0);
    sp = (sp) - (0xcu);
    r8 = (r1) * (r4);
    r0 = (r0) + ((r0 << 1u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x4145a8u;
    r9 = r3;
    r1 = 0x70u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x58u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x7e8u;
    r1 = r4;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r10 = 0x0u; }
    if (Z) { goto L_0024524c; }
    r0 = __h18_call_00269644(r0, r1, r2, r3);
    r10 = r0;
L_0024524c:;
    r2 = (r11) + ((r11 << 1u));
    r3 = r8;
    r1 = 0x25u;
    r0 = r10;
    r0 = __h18_call_00269614(r0, r1, r2, r3);
    _cfg_wr16(r6, r9);
    _cfg_wr32((r6 + 0x8u), r10);
    r0 = 0xa5u;
    _cfg_wr16((r6 + 0x2u), r8);
    _cfg_wr32((r6 + 0x54u), r0);
    r8 = _cfg_rd32((r10 + 0x48u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00245300; }
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = 0x55555556u;
    r2 = (r2) + (0x2u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r9 = (r1) - (_cfg_asr32(r1, 31u));
    r12 = (r9) + ((r9 << 1u));
L_0024529c:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002452f4; }
    r2 = (r9) * (r0);
    _cfg_logic_f((r9) & (0x1u), N, Z);
    r1 = (r7) - (0x2u);
    r2 = (r2) + ((r2 << 1u));
    r2 = (r8) + ((r2 << 1u));
    r2 = (r2) - (0x2u);
    if (Z) { goto L_002452cc; }
    { u32 _a = (r1 + 0x2u); u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    r3 = r3 + (r4 * r0);
    _cfg_wr16((r2 + 0x2u), r3);
    r2 = (r2 + 0x2u);
L_002452cc:;
    r3 = _cfg_asr32(r12, 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002452f4; }
L_002452d4:;
    r10 = _cfg_rd16((r1 + 0x2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r10 = r10 + (r4 * r0);
    _cfg_wr16((r2 + 0x2u), r10);
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r10 = _cfg_rd16(_a); r1 = _wb; }
    r10 = r10 + (r4 * r0);
    _cfg_wr16((r2 + 0x4u), r10);
    r2 = (r2 + 0x4u);
    if (!Z) { goto L_002452d4; }
L_002452f4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0024529c; }
L_00245300:;
    sp = (sp) + (0xcu);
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
// DECOMP_FUNC(0x002459c0, 388)
extern "C" u32 __h18_lift_002459c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002459c0");
extern "C" u32 __h18_lift_002459c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00245a60; }
    r4 = (r6) + (0x200u);
    r0 = _cfg_rd16s((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00245a10; }
    r0 = _cfg_rd16s((r4 + 0x22u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245a10; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    (void)_cfg_sub_f(r7, (r0 >> 27u), N, Z, C, V);
    if (Z) { goto L_00245b28; }
L_00245a10:;
    r0 = _cfg_rd16((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00245b3c; }
    r0 = _cfg_rd16s((r4 + 0x22u));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245b3c; }
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245b3c; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245b3c; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    (void)_cfg_sub_f(r7, (r0 >> 27u), N, Z, C, V);
    if (Z) { goto L_00245b28; }
    goto L_00245b3c;
L_00245a60:;
    r0 = (r6) + ((r5 << 3u));
    r4 = (r0) + (0x200u);
    r0 = _cfg_rd16s((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00245a9c; }
    r0 = _cfg_rd16s((r4 + 0x2au));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245a9c; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    (void)_cfg_sub_f(r7, (r0 >> 27u), N, Z, C, V);
    if (Z) { goto L_00245b28; }
L_00245a9c:;
    r0 = _cfg_rd16((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00245ae8; }
    r0 = _cfg_rd16s((r4 + 0x2au));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245ae8; }
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245ae8; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245ae8; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    (void)_cfg_sub_f(r7, (r0 >> 27u), N, Z, C, V);
    if (Z) { goto L_00245b28; }
L_00245ae8:;
    r0 = _cfg_rd16((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r4 + 0x2au)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_00245b30; }
    r0 = _cfg_rd32((r6 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245b30; }
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00245b30; }
    r0 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r7, (r0 >> 20u), N, Z, C, V);
    if (!Z) { goto L_00245b30; }
L_00245b28:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00245b30:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00245a60; }
L_00245b3c:;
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
// DECOMP_FUNC(0x002465c0, 284)
extern "C" u32 __h18_lift_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002465c0");
extern "C" u32 __h18_lift_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r9 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r8 = r1;
    r10 = 0x434290u;
    r6 = r2;
    r4 = 0x0u;
    r11 = 0x22u;
L_002465e4:;
    r5 = _cfg_rd16s((r6 + 0x6eu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00246688; }
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    if (N == V) { goto L_00246688; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_00246688; }
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x2u), N, Z); }
    if (Z) { goto L_00246688; }
    r2 = _cfg_rd16s((r0 + 0x60u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_00246688; }
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_00246688; }
    r5 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = 0x14u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r10);
    r3 = r8;
    r2 = 0x0u;
    r1 = r9;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r11);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x4cu), r1);
L_00246688:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_002465e4; }
    r1 = _cfg_rd32(r6);
    r0 = (r7) + (0x14u);
    r4 = 0x0u;
    r1 = (r1) | (0x40u);
    _cfg_wr32(r6, r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r3 = r8;
    r2 = r4;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x24u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x18u), r6);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x10u), r4);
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
    return r0;
}
// DECOMP_FUNC(0x00246908, 184)
extern "C" u32 __h18_lift_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908");
extern "C" u32 __h18_lift_00246908(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x47e200u;
    r0 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = (r12) - (0x1000u);
    _cfg_wr32((r12 + 0x304u), r0);
    r3 = _cfg_rd32((r12 + 0x300u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0024695c; }
    r0 = (r3) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_0024695c; }
L_00246938:;
    r4 = (r2) + ((r2 << 1u));
    r4 = (r4) + ((r2 << 4u));
    r4 = _cfg_rd32((r1 + (r4 << 2u)));
    r4 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002469b0; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00246938; }
L_0024695c:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N == V) { goto L_0024699c; }
L_00246964:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r2) + ((r0 << 4u));
    r4 = _cfg_rd32((r1 + (r2 << 2u)));
    r4 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002469b0; }
    r2 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x4cu));
    r2 = _cfg_rd32((r2 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002469b0; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00246964; }
L_0024699c:;
    r0 = 0x4u;
    _cfg_wr32((r12 + 0x304u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
L_002469b0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002469c0, 140)
extern "C" u32 __h18_lift_002469c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002469c0");
extern "C" u32 __h18_lift_002469c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0xdu;
    r0 = _cfg_rd32((r0 + 0x90u));
    r5 = 0x44f4d4u;
    r2 = 0x0u;
    r3 = _cfg_rd16((r0 + 0x4u));
    r4 = _cfg_rd16((r0 + 0xcu));
L_002469dc:;
    r0 = _cfg_rd32((r5 + (r2 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00246a28; }
L_002469f0:;
    r12 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r12, 0x1bu, N, Z, C, V);
    if (Z) { goto L_00246a1c; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00246a1c; }
    r1 = _cfg_rd16((r1 + 0x8u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00246a1c; }
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00246a1c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002469f0; }
L_00246a28:;
    r0 = (r2) + (0x1u);
    r2 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C) { goto L_002469dc; }
    r0 = 0x44eb38u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00246b58, 272)
extern "C" u32 __h18_lift_00246b58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_00246b58");
extern "C" u32 __h18_lift_00246b58(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    r2 = (r1) + (0x1u);
    r4 = r1;
    r5 = r3;
    sp = (sp) - (0xcu);
    r0 = (r5 << 1u);
    r0 = (r0) - (0x2u);
    r12 = (r2) * (r5);
    r1 = (r1) * (r0);
    r6 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = _cfg_rd32((sp + 0x40u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_00207334(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((r1 + 0x48u));
    r12 = r0;
    if (Z || (N != V)) { goto L_00246c58; }
    r0 = 0x55555556u;
    r3 = (r6) + (0x2u);
    r1 = (r4) * (r5);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r3))); r3 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (r1) - (r5);
    r3 = (r0) - (_cfg_asr32(r0, 31u));
    r0 = (r1) + (r5);
    lr = (r3) + ((r3 << 1u));
    r11 = (r0) + (r5);
    _cfg_wr32((sp + 0x8u), r3);
L_00246be0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r4) * (r12); }
    r10 = 0x0u;
    r9 = r10;
    if (!Z && (N == V)) { r0 = (r0) + ((r0 << 1u)); }
    if (Z || (N != V)) { goto L_00246c48; }
L_00246bf8:;
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00246c38; }
    r7 = _cfg_rd32((sp + 0x8u));
    r6 = (r0) + (r10);
    r1 = _cfg_rd32((sp + 0x14u));
    r3 = lr;
    r6 = (r7) * (r6);
    r7 = _cfg_rd32((sp + 0x4u));
    r7 = r7 + (r5 * r9);
    r6 = (r2) + ((r6 << 1u));
L_00246c20:;
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r8 = _cfg_rd16(_a); r1 = _wb; }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r8 = r8 + (r11 * r12);
    r8 = (r8) + (r7);
    _cfg_wr16(r6, r8);
    r6 = (r6 + 0x2u);
    if (!Z) { goto L_00246c20; }
L_00246c38:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    r10 = (r10) + (0x3u);
    if (!Z && (N == V)) { goto L_00246bf8; }
L_00246c48:;
    r0 = _cfg_rd32((sp + 0xcu));
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00246be0; }
L_00246c58:;
    r0 = _cfg_rd32(sp);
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
    return r0;
}
// DECOMP_FUNC(0x00246c68, 216)
extern "C" u32 __h18_lift_00246c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246c68");
extern "C" u32 __h18_lift_00246c68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[352];
    _cfg_zero_sp(sp_buf, 352u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xdcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r6 = r0;
    r7 = (sp) + (0x50u);
    r4 = r1;
    r5 = r2;
    if (Z) { goto L_00246cb4; }
    r0 = _cfg_rd32(r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00250108(r0, r1, r2, r3);
    goto L_00246cbc;
L_00246cb4:;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
L_00246cbc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00246cec; }
    r1 = r5;
    r0 = (sp) + (0x90u);
    r0 = __h18_call_002502e8(r0, r1, r2, r3);
    r2 = (sp) + (0x90u);
    r1 = (sp) + (0x10u);
    r0 = r7;
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00246cf8;
L_00246cec:;
    r1 = (sp) + (0x10u);
    r0 = r7;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
L_00246cf8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00246d28; }
    r0 = _cfg_rd32(r4);
    r2 = 0x2u;
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r7;
    r0 = __h18_call_0024ffbc(r0, r1, r2, r3);
L_00246d28:;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    r0 = (r6) + (0x10u);
    r0 = __h18_call_0024ff28(r0, r1, r2, r3);
    sp = (sp) + (0xdcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00246ea4, 236)
extern "C" u32 __h18_lift_00246ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00246ea4");
extern "C" u32 __h18_lift_00246ea4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r8 = 0x0u;
    r9 = r0;
    r7 = r1;
    r0 = _cfg_rd16s((r2 + 0x62u));
    r6 = r3;
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { r8 = 0x1u; }
    if (N == V) { goto L_00246ee4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd16((r0 + 0xfau)); }
L_00246ee4:;
    r11 = 0x434290u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00246f20; }
    r10 = 0x0u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r9)));
    r0 = _cfg_rd32(r11);
    r3 = r7;
    r2 = r10;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1du;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    r4 = (r4) & ~(r6);
    _cfg_wr32((r0 + 0x14u), r10);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r6);
L_00246f20:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00246f80; }
    r0 = 0x586u;
    _cfg_logic_f((r0) & (r4), N, Z);
    if (!Z) { goto L_00246f80; }
    r0 = (r9) + (0x1u);
    r3 = r7;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r11);
    r2 = 0x0u;
    r4 = r1;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x14u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = _cfg_rd32(r11);
    r3 = r7;
    r2 = 0x0u;
    r1 = r4;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0xau;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r6);
L_00246f80:;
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
    return r0;
}
// DECOMP_FUNC(0x00246f90, 244)
extern "C" u32 __h18_lift_00246f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00246f90");
extern "C" u32 __h18_lift_00246f90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r3;
    r8 = r0;
    r0 = (r0) + (0x1u);
    r5 = r1;
    r10 = 0x434290u;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r4 = r2;
    r0 = _cfg_rd32(r10);
    r2 = 0x0u;
    r7 = r1;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r3 = r5;
    _cfg_wr32((r0 + 0x38u), r6);
    r0 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = r7;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x8u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    _cfg_wr32((r0 + 0x14u), r6);
    r0 = _cfg_rd32(r10);
    r3 = r5;
    r9 = 0x1u;
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r11 = 0x1du;
    _cfg_wr8((r0 + 0x4u), r11);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r9);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r6);
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00247078; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00247078; }
    r6 = 0x0u;
    r0 = _cfg_rd32(r10);
    r3 = r5;
    r8 = 0x10u;
    r2 = r6;
    r1 = r7;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x4u), r11);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r6);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r8);
L_00247078:;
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
    return r0;
}
// DECOMP_FUNC(0x00247084, 236)
extern "C" u32 __h18_lift_00247084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247084");
extern "C" u32 __h18_lift_00247084(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x3000u);
    sp = (sp) - (0x90u);
    r6 = _cfg_rd32((r5 + 0x28u));
    _cfg_logic_f((r6) & (0x10000u), N, Z);
    if (Z) { goto L_002470b0; }
    _cfg_logic_f((r6) & (0x20000u), N, Z);
    if (Z) { goto L_00247134; }
L_002470a4:;
    sp = (sp) + (0x90u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002470b0:;
    r1 = (r0) + (0x3000u);
    r1 = (r1) + (0x218u);
    r2 = 0x8cu;
    r4 = r1;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002470e0; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00247164; }
L_002470e0:;
    r0 = (r6) | (0x10000u);
    _cfg_wr32((r5 + 0x28u), r0);
    r6 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r6 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_00247120; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r6;
    _cfg_wr8(r4, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r4, r0);
L_00247120:;
    /* nop/hint */
    r0 = __h18_call_00246908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00247154;
L_00247134:;
    /* nop/hint */
    r0 = __h18_call_00246874(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00247154; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = (r0) | (0x20000u);
    _cfg_wr32((r5 + 0x28u), r0);
L_00247154:;
    r0 = _cfg_rd32((r5 + 0x28u));
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x20000u), N, Z); }
    if (!Z) { goto L_002470a4; }
L_00247164:;
    sp = (sp) + (0x90u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002474a0, 324)
extern "C" u32 __h18_lift_002474a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("effGeometry_func_002474a0");
extern "C" u32 __h18_lift_002474a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = r2;
    sp = (sp) - (0xcu);
    r8 = (r0) * (r4);
    r10 = (r0) * (r1);
    r5 = r0;
    r0 = (r1) + ((r1 << 1u));
    r11 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x4145a8u;
    r7 = r3;
    r1 = 0x70u;
    r0 = r0;
    r0 = 0x10u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x58u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x7e8u;
    r1 = r4;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_00247518; }
    r0 = __h18_call_00269644(r0, r1, r2, r3);
    r9 = r0;
L_00247518:;
    r2 = (r10) + ((r10 << 1u));
    r3 = r8;
    r1 = 0x25u;
    r0 = r9;
    r0 = __h18_call_00269614(r0, r1, r2, r3);
    _cfg_wr16(r6, r11);
    _cfg_wr32((r6 + 0x8u), r9);
    r0 = 0xa5u;
    _cfg_wr16((r6 + 0x2u), r8);
    _cfg_wr32((r6 + 0x54u), r0);
    r8 = _cfg_rd32((r9 + 0x48u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_002475cc; }
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = 0x55555556u;
    r2 = (r2) + (0x2u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r9 = (r1) - (_cfg_asr32(r1, 31u));
    r12 = (r9) + ((r9 << 1u));
L_00247568:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002475c0; }
    r2 = (r9) * (r0);
    _cfg_logic_f((r9) & (0x1u), N, Z);
    r1 = (r7) - (0x2u);
    r2 = (r2) + ((r2 << 1u));
    r2 = (r8) + ((r2 << 1u));
    r2 = (r2) - (0x2u);
    if (Z) { goto L_00247598; }
    { u32 _a = (r1 + 0x2u); u32 _wb = (r1 + 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    r3 = r3 + (r4 * r0);
    _cfg_wr16((r2 + 0x2u), r3);
    r2 = (r2 + 0x2u);
L_00247598:;
    r3 = _cfg_asr32(r12, 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002475c0; }
L_002475a0:;
    r10 = _cfg_rd16((r1 + 0x2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r10 = r10 + (r4 * r0);
    _cfg_wr16((r2 + 0x2u), r10);
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r10 = _cfg_rd16(_a); r1 = _wb; }
    r10 = r10 + (r4 * r0);
    _cfg_wr16((r2 + 0x4u), r10);
    r2 = (r2 + 0x4u);
    if (!Z) { goto L_002475a0; }
L_002475c0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00247568; }
L_002475cc:;
    sp = (sp) + (0xcu);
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
// DECOMP_FUNC(0x00248444, 428)
extern "C" u32 __h18_lift_00248444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248444");
extern "C" u32 __h18_lift_00248444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4ea81cu;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    r1 = (r0) + (0x180u);
    r0 = (r0) + (0x140u);
    r2 = (r1) + (0x8u);
    s[9] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_rd32(r1);
    s[2] = _cfg_rd32(r0);
    s[10] = _cfg_rd32((r0 + 0x20u));
    s[17] = _cfg_rd32((r0 + 0x30u));
    s[4] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[10]));
    s[23] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[2]));
    s[11] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[6]));
    s[8] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[10]));
    s[12] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[17]));
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[10]));
    s[19] = _cfg_rd32((r1 + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[2]));
    s[20] = _cfg_rd32((r1 + 0x10u));
    s[24] = _cfg_rd32((r1 + 0x14u));
    s[6] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[6]));
    s[25] = _cfg_rd32((r1 + 0x1cu));
    s[16] = _cfg_rd32((r0 + 0x14u));
    s[10] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[10]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[17]));
    s[15] = _cfg_rd32((r0 + 0x4u));
    s[14] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[17]));
    s[18] = _cfg_rd32((r0 + 0x34u));
    s[21] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[20]) * _cfg_f32(s[15])));
    s[23] = _cfg_u32(_cfg_f32(s[23]) + (_cfg_f32(s[24]) * _cfg_f32(s[15])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[19]) * _cfg_f32(s[15])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[25]) * _cfg_f32(s[15])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[20]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[20]) * _cfg_f32(s[21])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[24]) * _cfg_f32(s[16])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[19]) * _cfg_f32(s[16])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[16])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[24]) * _cfg_f32(s[21])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[20]) * _cfg_f32(s[18])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[19]) * _cfg_f32(s[18])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[15] = _cfg_rd32((r1 + 0x20u));
    s[16] = _cfg_rd32((r0 + 0x8u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[19]) * _cfg_f32(s[21])));
    s[18] = _cfg_rd32((r0 + 0x18u));
    s[22] = _cfg_rd32((r1 + 0x24u));
    s[17] = _cfg_rd32((r1 + 0x28u));
    s[20] = _cfg_rd32((r1 + 0x2cu));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[25]) * _cfg_f32(s[21])));
    s[19] = _cfg_rd32((r0 + 0x28u));
    s[21] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    s[23] = _cfg_u32(_cfg_f32(s[23]) + (_cfg_f32(s[22]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[17]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[20]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[15]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[15]) * _cfg_f32(s[19])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[22]) * _cfg_f32(s[18])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[18])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[20]) * _cfg_f32(s[18])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[22]) * _cfg_f32(s[19])));
    s[16] = _cfg_rd32((r1 + 0x30u));
    s[18] = _cfg_rd32((r0 + 0xcu));
    s[15] = _cfg_rd32((r1 + 0x34u));
    r1 = (r1) + (0x38u);
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[20]) * _cfg_f32(s[21])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[17]) * _cfg_f32(s[19])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[20]) * _cfg_f32(s[19])));
    { u32 _b = r1;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[18])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[17]) * _cfg_f32(s[21])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[22]) * _cfg_f32(s[21])));
    s[20] = _cfg_rd32((r0 + 0x3cu));
    s[23] = _cfg_u32(_cfg_f32(s[23]) + (_cfg_f32(s[15]) * _cfg_f32(s[18])));
    s[17] = _cfg_rd32((r0 + 0x1cu));
    s[19] = _cfg_rd32((r0 + 0x2cu));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[25]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[24]) * _cfg_f32(s[18])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[25]) * _cfg_f32(s[18])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[16]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[15]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[24]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[25]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[16]) * _cfg_f32(s[19])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[15]) * _cfg_f32(s[19])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[24]) * _cfg_f32(s[19])));
    _cfg_wr32(r0, s[0]);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[25]) * _cfg_f32(s[19])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    _cfg_wr32((r0 + 0x4u), s[23]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[15]) * _cfg_f32(s[20])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[24]) * _cfg_f32(s[20])));
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    _cfg_wr32(_b + 16u, s[5]);
    _cfg_wr32(_b + 20u, s[6]);
    _cfg_wr32(_b + 24u, s[7]);
    _cfg_wr32(_b + 28u, s[8]);
    _cfg_wr32(_b + 32u, s[9]);
    _cfg_wr32(_b + 36u, s[10]);
    _cfg_wr32(_b + 40u, s[11]);
    _cfg_wr32(_b + 44u, s[12]);
    _cfg_wr32(_b + 48u, s[13]);
    _cfg_wr32(_b + 52u, s[14]);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00248ffc, 228)
extern "C" u32 __h18_lift_00248ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248ffc");
extern "C" u32 __h18_lift_00248ffc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = 0x23u;
    r1 = r4;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = 0x433158u;
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x3e4u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_002490d4; }
L_00249034:;
    r1 = 0x0u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r6) + ((r4 << 5u)); }
    if (!C) { goto L_00249084; }
    r1 = _cfg_rd32(r8);
    r2 = _cfg_rd32((r1 + 0x3e4u));
    r1 = _cfg_rd32((r1 + 0x3e8u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!C) { r0 = (r4) - (r0); }
    if (!C) { r0 = (r1) + ((r0 << 5u)); }
    if (C) { r0 = r9; }
L_00249084:;
    r1 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002490d4; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002490a4; }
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
L_002490a4:;
    r4 = (r4) + (0x1u);
    r0 = 0x23u;
    r1 = 0x0u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x3e4u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00249034; }
L_002490d4:;
    r0 = (~(0x0u));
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
// DECOMP_FUNC(0x00249950, 244)
extern "C" u32 __h18_lift_00249950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249950");
extern "C" u32 __h18_lift_00249950(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024997c; }
    r8 = 0x63u;
    r10 = r8;
    r6 = 0x0u;
    goto L_002499a0;
L_0024997c:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0024c7b4(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
L_002499a0:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002499c4; }
    r7 = 0x63u;
    r9 = r7;
    r1 = 0x0u;
    goto L_002499e8;
L_002499c4:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0024c7b4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2cu));
L_002499e8:;
    r0 = _cfg_sub_f(r7, r8, N, Z, C, V);
    if (Z) { r0 = _cfg_sub_f(r9, r10, N, Z, C, V); }
    if (!Z) { goto L_00249a40; }
    r0 = _cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_00249a40; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00249a40; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_00249a24; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_00249a24:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00249a3c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_00249a3c:;
    r0 = (r0) - (r4);
L_00249a40:;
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
// DECOMP_FUNC(0x00249bac, 196)
extern "C" u32 __h18_lift_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac");
extern "C" u32 __h18_lift_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r5 = 0x0u;
    if (C && !Z) { goto L_00249bdc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = (r0) + (0xc5u);
    _cfg_wr8(r0, r5);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00249bdc:;
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_00249bf0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249c20; }
    goto L_00249c68;
L_00249bf0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = (r0) + (0xc5u);
    _cfg_wr8(r0, r5);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x9c0u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { goto L_00249c68; }
    goto L_00249c50;
L_00249c20:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = (r0) + (0xc5u);
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x9c0u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { goto L_00249c68; }
L_00249c50:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x9c0u);
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00249c68:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00249c70, 308)
extern "C" u32 __h18_lift_00249c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00249c70");
extern "C" u32 __h18_lift_00249c70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    r7 = r1;
    r8 = 0x0u;
    if (!Z) { goto L_00249ce8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00249ca4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00249ce8; }
L_00249ca4:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_00249ce8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    _cfg_wr16((r0 + 0x72u), r8);
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x1cu));
    _cfg_wr16((r0 + 0x2au), r1);
    r1 = _cfg_rd16((r0 + 0x1eu));
    _cfg_wr16((r0 + 0x2cu), r1);
    r0 = _cfg_rd16((r4 + 0x1cu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x1eu));
    _cfg_wr16((r4 + 0x2cu), r0);
L_00249ce8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00249d3c; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00249da0; }
    r5 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
L_00249d10:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00249da0; }
L_00249d1c:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00249d94; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00249d68; }
    goto L_00249d5c;
L_00249d3c:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0xf0u);
    goto L_00249d10;
L_00249d5c:;
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00249d94; }
L_00249d68:;
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_00249d94; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249d94; }
    _cfg_wr16((r0 + 0x44u), r8);
    r1 = _cfg_rd16((r0 + 0xeu));
    r2 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((r0 + 0x2au), r1);
    _cfg_wr16((r0 + 0x2cu), r2);
L_00249d94:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_00249d1c; }
L_00249da0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0024bb80, 216)
extern "C" u32 __h18_lift_0024bb80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024bb80");
extern "C" u32 __h18_lift_0024bb80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024bc38; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = 0x225au;
    r4 = _cfg_rd16s((r0 + r4));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024bc38; }
    r5 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = 0x1e84u;
    r6 = 0x0u;
    r4 = r6;
    r7 = _cfg_rd16s((r0 + r7));
L_0024bbc8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r1) & (0x10u), N, Z); }
    if (Z) { goto L_0024bc08; }
    r0 = _cfg_rd32((r0 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { r6 = (r6) + (0x1u); }
L_0024bc08:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0024bbc8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024bc40; }
    r0 = 0x64u;
    r1 = r7;
    r0 = (r6) * (r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x46u, N, Z, C, V);
    r5 = r0;
    if (N != V) { goto L_0024bc40; }
L_0024bc38:;
    r0 = 0x5u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0024bc40:;
    (void)_cfg_sub_f(r5, 0x27u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3u; }
    if (!Z && (N == V)) { r0 = 0x4u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0024db60, 592)
extern "C" u32 __h18_lift_0024db60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024db60");
extern "C" u32 __h18_lift_0024db60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r4 = r0;
    r1 = 0x5b0u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x76u));
    r6 = (~(0x0u));
    _cfg_wr16(r4, r6);
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = _cfg_rd8((r5 + 0x76u));
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0x30u));
    r1 = _cfg_rd16((r5 + 0x2au));
    r2 = _cfg_rd16((r5 + 0x2cu));
    r0 = (r0) - (r3);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr16((r4 + 0x8u), r1);
    r0 = r5;
    _cfg_wr16((r4 + 0xau), r2);
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r2 = _cfg_rd16((r5 + 0x1eu));
    r1 = _cfg_rd16((r5 + 0x72u));
    _cfg_wr16((r4 + 0xcu), r0);
    _cfg_wr16((r4 + 0xeu), r2);
    _cfg_wr32((r4 + 0x598u), r6);
    _cfg_wr16((r4 + 0x14u), r1);
    r0 = _cfg_rd32((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x16u), r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    _cfg_wr32((r4 + 0x1au), r0);
    r0 = _cfg_rd32((r5 + 0x24u));
    _cfg_wr32((r4 + 0x1eu), r0);
    r0 = _cfg_rd16((r5 + 0x28u));
    _cfg_wr16((r4 + 0x22u), r0);
    r0 = _cfg_rd32((r5 + 0xeu));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd32((r5 + 0x12u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r5 + 0x16u));
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = _cfg_rd16((r5 + 0x1au));
    _cfg_wr16((r4 + 0x30u), r0);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x3au), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x3eu), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x42u), r0);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr16((r4 + 0x46u), r0);
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r1 = (r5) + (0x34u);
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x19cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x1au));
    r0 = (r6) + (0x3e8u);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r4 + 0x1au), r0); }
    r1 = _cfg_rd16s((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r4 + 0x1cu), r0); }
    r1 = _cfg_rd16s((r4 + 0x1eu));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r4 + 0x1eu), r0); }
    r1 = _cfg_rd16s((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r4 + 0x20u), r0); }
    r1 = _cfg_rd16s((r4 + 0x22u));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r4 + 0x22u), r0); }
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024dcac; }
    r0 = __h18_call_002541d4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x10u), r0);
L_0024dcac:;
    r0 = _cfg_rd16((r5 + 0x2u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024dcc8; }
    r0 = __h18_call_002541d4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x12u), r0);
L_0024dcc8:;
    r0 = _cfg_rd16((r5 + 0x4u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024dcec; }
    r0 = __h18_call_002541d4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x12u));
    r0 = (r0) + (r1);
    _cfg_wr16((r4 + 0x12u), r0);
L_0024dcec:;
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_00253fa0(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = 0x500u;
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x32u), r0);
    r0 = _cfg_rd16((sp + 0x2u));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x33u), r0);
    r0 = _cfg_rd16((sp + 0x4u));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = _cfg_rd16((sp + 0x6u));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x35u), r0);
    r0 = _cfg_rd16((sp + 0x8u));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x36u), r0);
    r0 = _cfg_rd16((sp + 0xau));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x37u), r0);
    r0 = _cfg_rd16((sp + 0xcu));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = _cfg_rd16((sp + 0xeu));
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    _cfg_wr8((r4 + 0x39u), r0);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x64u), r0);
    _cfg_wr32((r4 + 0x68u), r0);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr32((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x78u), r0);
    _cfg_wr32((r4 + 0x7cu), r0);
    _cfg_wr32((r4 + 0x80u), r0);
    _cfg_wr32((r4 + 0x84u), r0);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0x8cu), r0);
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x94u), r0);
    r0 = (r4) + (0x98u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00250440, 468)
extern "C" u32 __h18_lift_00250440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00250440");
extern "C" u32 __h18_lift_00250440(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x50u);
    r0 = 0x4d8ca0u;
    r0 = __h18_call_00249824(r0, r1, r2, r3);
    r6 = 0x4ea81cu;
    r4 = (sp) + (0x20u);
    r0 = (r6) + (0x100u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((sp + 0x2cu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (sp) + (0x20u);
    r0 = r5;
    r0 = __h18_call_0024c584(r0, r1, r2, r3);
    r4 = 0x4d8ca0u;
    r7 = 0x44ea80u;
    r8 = (r4) - (0x160u);
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x60u), N, Z);
    if (Z) { goto L_0025050c; }
    r2 = (r8) + (0xd0u);
    r0 = (r6) + (0x100u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x110u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r7 + 0x14u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_002497d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x108u));
    r0 = (r6) + (0x100u);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((sp + 0x18u), r1);
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((sp + 0x1cu), r0);
    r2 = sp;
    r1 = (sp) + (0x10u);
    r0 = r4;
    r0 = __h18_call_0025cb28(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x14u));
    r1 = (r6) + (0x100u);
    r2 = (r6) + (0x110u);
    r0 = (r0) + (0x50u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002a2ea0(r0, r1, r2, r3);
    goto L_00250534;
L_0025050c:;
    r1 = _cfg_rd32((r7 + 0x14u));
    r0 = (r6) + (0x100u);
    r4 = (r4) + (0x50u);
    r1 = (r1) + (0x50u);
    r2 = (r6) + (0x110u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002a2ea0(r0, r1, r2, r3);
L_00250534:;
    r0 = (r6) + (0x100u);
    r4 = (sp) + (0x30u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((sp + 0x3cu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (sp) + (0x30u);
    r0 = r5;
    r0 = __h18_call_001f71dc(r0, r1, r2, r3);
    r4 = 0x4d8ca0u;
    r0 = _cfg_rd32((r7 + 0x14u));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r0 + 0x74u));
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0024c5b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_002505f4; }
    r8 = (r8) + (0x180u);
    r0 = (r6) + (0x100u);
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r12 = (sp) + (0x40u);
    r0 = _cfg_rd32((r7 + 0x14u));
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r0 + 0x74u));
    r0 = (r6) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r6 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r6 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r6 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r6 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r6 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r6 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r6 + 0x10cu), s[0]);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((sp + 0x4cu), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (sp) + (0x40u);
    r0 = r5;
    r0 = __h18_call_0021a3e0(r0, r1, r2, r3);
L_002505f4:;
    r1 = _cfg_rd32((r4 + 0x64u));
    r0 = r5;
    r0 = __h18_call_001e1900(r0, r1, r2, r3);
    sp = (sp) + (0x50u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
