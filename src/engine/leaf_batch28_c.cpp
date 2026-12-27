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

extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_003aecc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aecc4"); // 0x003aecc4
extern "C" u32 __h18_call_003aea70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aea70"); // 0x003aea70
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38


extern "C" u32 __h18_call_0022a018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a018"); // 0x0022a018
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00227c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227c48"); // 0x00227c48
extern "C" u32 __h18_call_00227ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00227ca8"); // 0x00227ca8
extern "C" u32 __h18_call_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227df4"); // 0x00227df4
extern "C" u32 __h18_call_00227eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227eac"); // 0x00227eac
extern "C" u32 __h18_call_00228140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228140"); // 0x00228140
extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_00229aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00229aa8"); // 0x00229aa8
extern "C" u32 __h18_call_0022a76c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a76c"); // 0x0022a76c
extern "C" u32 __h18_call_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c22c"); // 0x0023c22c
extern "C" u32 __h18_call_0023c274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c274"); // 0x0023c274
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318"); // 0x00255318
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_00256bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256bec"); // 0x00256bec
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e1a0"); // 0x0027e1a0
extern "C" u32 __h18_call_0028549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028549c"); // 0x0028549c
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_003c06ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c06ac"); // 0x003c06ac
extern "C" u32 __h18_call_003db108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003db108"); // 0x003db108


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98


extern "C" u32 __h18_call_00229e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00229e28"); // 0x00229e28
extern "C" u32 __h18_call_0022a0ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0ac"); // 0x0022a0ac
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_00311c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00311c48"); // 0x00311c48
extern "C" u32 __h18_call_003c9c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9c2c"); // 0x003c9c2c
extern "C" u32 __h18_call_003c9dbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9dbc"); // 0x003c9dbc


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227df4"); // 0x00227df4
extern "C" u32 __h18_call_00227eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227eac"); // 0x00227eac
extern "C" u32 __h18_call_00228140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228140"); // 0x00228140
extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_00229aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00229aa8"); // 0x00229aa8
extern "C" u32 __h18_call_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c22c"); // 0x0023c22c
extern "C" u32 __h18_call_0023c274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c274"); // 0x0023c274
extern "C" u32 __h18_call_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908"); // 0x00246908
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e1a0"); // 0x0027e1a0
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00337dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337dd4"); // 0x00337dd4
extern "C" u32 __h18_call_00340d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00340d0c"); // 0x00340d0c
extern "C" u32 __h18_call_00340ec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00340ec8"); // 0x00340ec8


extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58


extern "C" u32 __h18_call_00227414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227414"); // 0x00227414
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20


extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_00229bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00229bd0"); // 0x00229bd0
extern "C" u32 __h18_call_0022a498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022a498"); // 0x0022a498
extern "C" u32 __h18_call_00240660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240660"); // 0x00240660
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_003cfeb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cfeb0"); // 0x003cfeb0
extern "C" u32 __h18_call_003d044c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d044c"); // 0x003d044c



extern "C" u32 __h18_call_00221b18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221b18"); // 0x00221b18
extern "C" u32 __h18_call_00227220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00227220"); // 0x00227220
extern "C" u32 __h18_call_00227414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227414"); // 0x00227414
extern "C" u32 __h18_call_002277fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002277fc"); // 0x002277fc
extern "C" u32 __h18_call_00227dc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00227dc4"); // 0x00227dc4
extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_00229aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00229aa8"); // 0x00229aa8
extern "C" u32 __h18_call_0022a028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a028"); // 0x0022a028
extern "C" u32 __h18_call_0022a094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a094"); // 0x0022a094
extern "C" u32 __h18_call_0022a0ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0ac"); // 0x0022a0ac
extern "C" u32 __h18_call_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18"); // 0x00238e18
extern "C" u32 __h18_call_00238ed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00238ed4"); // 0x00238ed4
extern "C" u32 __h18_call_0023953c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023953c"); // 0x0023953c
extern "C" u32 __h18_call_0023963c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023963c"); // 0x0023963c
extern "C" u32 __h18_call_0023abd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abd4"); // 0x0023abd4
extern "C" u32 __h18_call_0023adc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023adc4"); // 0x0023adc4
extern "C" u32 __h18_call_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023af8c"); // 0x0023af8c
extern "C" u32 __h18_call_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c2b0"); // 0x0023c2b0
extern "C" u32 __h18_call_0023c4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c4c4"); // 0x0023c4c4
extern "C" u32 __h18_call_0023de18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de18"); // 0x0023de18
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00241e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241e88"); // 0x00241e88
extern "C" u32 __h18_call_00247214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247214"); // 0x00247214
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_00249f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Shake_func_00249f34"); // 0x00249f34
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca8c"); // 0x0026ca8c
extern "C" u32 __h18_call_00273610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273610"); // 0x00273610
extern "C" u32 __h18_call_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58"); // 0x0027dc58
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080"); // 0x0029e080
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029ed44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed44"); // 0x0029ed44
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0030ab94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030ab94"); // 0x0030ab94
extern "C" u32 __h18_call_00310914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310914"); // 0x00310914
extern "C" u32 __h18_call_0031ef10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031ef10"); // 0x0031ef10
extern "C" u32 __h18_call_00323804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00323804"); // 0x00323804
extern "C" u32 __h18_call_00337dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337dd4"); // 0x00337dd4
extern "C" u32 __h18_call_003385d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003385d8"); // 0x003385d8
extern "C" u32 __h18_call_0034a218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034a218"); // 0x0034a218
extern "C" u32 __h18_call_0034afec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034afec"); // 0x0034afec
extern "C" u32 __h18_call_003590c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003590c4"); // 0x003590c4
extern "C" u32 __h18_call_0035912c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035912c"); // 0x0035912c
extern "C" u32 __h18_call_003596c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003596c4"); // 0x003596c4
extern "C" u32 __h18_call_00359bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359bd0"); // 0x00359bd0
extern "C" u32 __h18_call_003bf08c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf08c"); // 0x003bf08c
extern "C" u32 __h18_call_003c9b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9b70"); // 0x003c9b70
extern "C" u32 __h18_call_003c9c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9c2c"); // 0x003c9c2c
extern "C" u32 __h18_call_003ddd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddd40"); // 0x003ddd40
extern "C" u32 __h18_call_003ddf98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddf98"); // 0x003ddf98
extern "C" u32 __h18_call_003de10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de10c"); // 0x003de10c
extern "C" u32 __h18_call_003e0dbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0dbc"); // 0x003e0dbc


extern "C" u32 btlActionReflect_func_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226b2c


extern "C" void EftLoadFile_func_00249fac();
extern "C" void Shake_func_00249f34();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void battle_func_00229bd0();
extern "C" void battle_func_0022a76c();
extern "C" void battle_func_0023c274();
extern "C" void battle_func_0023c4c4();
extern "C" void battle_func_00240660();
extern "C" void battle_func_00250800();
extern "C" void battle_func_002553ec();
extern "C" void battle_func_0026c120();
extern "C" void battle_func_0027e1a0();
extern "C" void battle_func_002934d4();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_0034afec();
extern "C" void battle_func_003c06ac();
extern "C" void battle_func_003cfeb0();
extern "C" void battle_func_003ddf98();
extern "C" void battle_func_003de10c();
extern "C" void camp_func_00229e28();
extern "C" void camp_func_0022a018();
extern "C" void camp_func_0022a028();
extern "C" void camp_func_0022a094();
extern "C" void camp_func_0022a0ac();
extern "C" void camp_func_00241e88();
extern "C" void camp_func_002475e4();
extern "C" void camp_func_002883bc();
extern "C" void camp_func_0029c56c();
extern "C" void camp_func_0029e080();
extern "C" void camp_func_0029ed08();
extern "C" void camp_func_0029ed44();
extern "C" void camp_func_0029fa74();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002b0824();
extern "C" void camp_func_002b4854();
extern "C" void camp_func_002b9364();
extern "C" void camp_func_002c4450();
extern "C" void camp_func_0030ab94();
extern "C" void camp_func_00311c48();
extern "C" void camp_func_0031ef10();
extern "C" void camp_func_00337dd4();
extern "C" void camp_func_003385d8();
extern "C" void camp_func_003c9b70();
extern "C" void camp_func_003c9c2c();
extern "C" void camp_func_003c9dbc();
extern "C" void engine_func_00238ed4();
extern "C" void engine_func_0023963c();
extern "C" void engine_func_0023abd4();
extern "C" void engine_func_0023adc4();
extern "C" void engine_func_0023af8c();
extern "C" void engine_func_00246908();
extern "C" void engine_func_0024a80c();
extern "C" void engine_func_0027e92c();
extern "C" void engine_func_0028549c();
extern "C" void engine_func_0028c8a8();
extern "C" void engine_func_002aa7f4();
extern "C" void engine_func_002ae16c();
extern "C" void engine_func_002b45f8();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c3b48();
extern "C" void engine_func_002c4360();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_00310914();
extern "C" void engine_func_00323804();
extern "C" void engine_func_00340d0c();
extern "C" void engine_func_0034a218();
extern "C" void engine_func_003d0f48();
extern "C" void engine_func_003e0dbc();
extern "C" void func_00221b18();
extern "C" void func_00227ca8();
extern "C" void func_00227dc4();
extern "C" void func_00229888();
extern "C" void func_00229bb8();
extern "C" void func_0022a498();
extern "C" void func_0023a270();
extern "C" void func_0023c22c();
extern "C" void func_0023c2b0();
extern "C" void func_0033a4f8();
extern "C" void func_003590c4();
extern "C" void func_0035912c();
extern "C" void func_003596c4();
extern "C" void func_00359bd0();
extern "C" void func_003aea70();
extern "C" void func_003aecc4();
extern "C" void func_003af214();
extern "C" void func_003af2a4();
extern "C" void func_003d044c();
extern "C" void script_vm_func_00227220();
extern "C" void script_vm_func_00229ca4();
extern "C" void script_vm_func_0023de18();
extern "C" void script_vm_func_0023ec3c();
extern "C" void script_vm_func_00247214();
extern "C" void script_vm_func_00255318();
extern "C" void script_vm_func_00255398();
extern "C" void script_vm_func_00256bec();
extern "C" void script_vm_func_0026ca8c();
extern "C" void script_vm_func_00273610();
extern "C" void script_vm_func_0027e628();
extern "C" void script_vm_func_0027eb98();
extern "C" void script_vm_func_00295fac();
extern "C" void script_vm_func_002b5f84();
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_003db108();
extern "C" void ui_func_00227414();
extern "C" void ui_func_002277fc();
extern "C" void ui_func_00227c48();
extern "C" void ui_func_00227df4();
extern "C" void ui_func_00227eac();
extern "C" void ui_func_00228140();
extern "C" void ui_func_00229aa8();
extern "C" void ui_func_00238e18();
extern "C" void ui_func_0023953c();
extern "C" void ui_func_00262b60();
extern "C" void ui_func_002637b4();
extern "C" void ui_func_0027dc58();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_0027dd20();
extern "C" void ui_func_00282b94();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_002acd38();
extern "C" u32 ui_func_002adb40(void* destination, const void* source);
extern "C" void ui_func_002bcf58();
extern "C" void ui_func_00337078();
extern "C" void ui_func_00340ec8();
extern "C" void ui_func_003bf08c();

// DECOMP_FUNC(0x003c8df4, 96)
extern "C" u32 __h18_lift_003c8df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8df4");
extern "C" u32 __h18_lift_003c8df4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r4 = r2;
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_003c8e50; }
    r1 = 0x28u;
    r0 = r4;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x1au));
    r2 = 0xcu;
    r1 = (r5) + (0x2u);
    _cfg_wr16(r4, r0);
    r0 = 0x0u;
L_003c8e2c:;
    r3 = _cfg_rd16(r1);
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r4) + ((r0 << 1u)); }
    r0 = (r0) + (0x1u);
    if (!Z) { _cfg_wr16((r12 + 0x2u), r3); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c8e2c; }
    r0 = 0x1u;
L_003c8e50:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c8e54, 372)
extern "C" u32 __h18_lift_003c8e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8e54");
extern "C" u32 __h18_lift_003c8e54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r4 = r2;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r1 = _cfg_rd16(r5);
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003c8f0c; }
    r4 = 0x0u;
    r0 = __h18_call_0022a094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003c8f28; }
L_003c8e98:;
    r0 = r4;
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r12 = r0; _cfg_logic_f(r12, N, Z);
    /* nop */
    if (Z) { goto L_003c8f10; }
    r1 = 0x0u;
    r2 = 0xcu;
    r0 = (r12) + (0x2u);
L_003c8eb8:;
    r3 = _cfg_rd16(r0);
    r0 = (r0 + 0x2u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003c8eb8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c8f10; }
    r0 = _cfg_rd16((r12 + 0x2u));
    r1 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003c8ef4; }
    r2 = _cfg_rd16((r12 + 0x4u));
    r3 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_003c8f08; }
L_003c8ef4:;
    r2 = _cfg_rd16((r12 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16(r6); }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003c8f10; }
L_003c8f08:;
    r0 = 0x5u;
L_003c8f0c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c8f10:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0022a094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (C && !Z) { goto L_003c8e98; }
L_003c8f28:;
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_rd8((r5 + 0x2u));
    r0 = __h18_call_0031ef10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { goto L_003c8f0c; }
    r1 = _cfg_rd16(r6);
    r0 = _cfg_rd8((r5 + 0x2u));
    r0 = __h18_call_0022a028(r0, r1, r2, r3);
    r4 = r0;
    r1 = _cfg_rd16(r5);
    r0 = _cfg_rd8((r6 + 0x2u));
    r0 = __h18_call_0022a028(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r2 = 0x3u;
    if (Z) { goto L_003c8f84; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, (r0 >> 24u), N, Z, C, V);
    if (Z) { goto L_003c8f98; }
    (void)_cfg_sub_f(r2, (r0 >> 24u), N, Z, C, V);
    if (Z) { goto L_003c8fa8; }
    goto L_003c8fb0;
L_003c8f84:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8fb0; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_003c8fa0; }
L_003c8f98:;
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c8fa0:;
    (void)_cfg_sub_f(r2, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_003c8fb0; }
L_003c8fa8:;
    r0 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c8fb0:;
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_rd8((r5 + 0x2u));
    r0 = __h18_call_0030ab94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c8fdc, 420)
extern "C" u32 __h18_lift_003c8fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8fdc");
extern "C" u32 __h18_lift_003c8fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r0 = r3;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r0 + 0x6u));
    r0 = (r0) & (0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003c915c; }
    r4 = (r4) + (0x100u);
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9028; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16((r4 + 0x1au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003c9044; }
    goto L_003c9158;
L_003c9028:;
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9044; }
    r0 = _cfg_rd8((r5 + 0x2u));
    r1 = _cfg_rd16((r4 + 0x1eu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003c9158; }
L_003c9044:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9060; }
    r0 = __h18_call_0029e080(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_003c9158; }
L_003c9060:;
    r0 = _cfg_rd8((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9080; }
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003c9158; }
L_003c9080:;
    r0 = _cfg_rd8((r4 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c90a0; }
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003c9158; }
L_003c90a0:;
    r0 = r6;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9160; }
L_003c90c0:;
    r0 = _cfg_rd8((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c910c; }
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_003c90ec; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_003c9158; }
L_003c90ec:;
    r0 = _cfg_rd16s((r4 + 0x3au));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_003c910c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_003c9158; }
L_003c910c:;
    r0 = _cfg_rd8((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9178; }
    r0 = _cfg_rd16s((r4 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_003c9138; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (Z) { goto L_003c9158; }
L_003c9138:;
    r0 = _cfg_rd16s((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_003c9178; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_003c9178; }
L_003c9158:;
    r0 = 0x0u;
L_003c915c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003c9160:;
    r1 = _cfg_rd8((r5 + 0x2u));
    (void)_cfg_sub_f(r1, 0x26u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V); }
    if (!Z) { goto L_003c90c0; }
    goto L_003c9158;
L_003c9178:;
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
// DECOMP_FUNC(0x003c91dc, 20)
extern "C" u32 __h18_lift_003c91dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c91dc");
extern "C" u32 __h18_lift_003c91dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x11eu;
    _cfg_wr8((r0 + 0x11cu), r1);
    _cfg_wr16((r3 + r0), r2);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c9224, 240)
extern "C" u32 __h18_lift_003c9224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9224");
extern "C" u32 __h18_lift_003c9224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r3;
    r8 = r2;
    r10 = r0;
    r9 = r1;
    r0 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x2u));
    r5 = r0;
    r0 = _cfg_rd8((r4 + 0x2u));
    r0 = __h18_call_0030ab94(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_0022a0ac(r0, r1, r2, r3);
    r1 = _cfg_rd16(r4);
    r2 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c9308; }
    r1 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r5 + 0x3u));
    r0 = _cfg_rd8(r0);
    r3 = _cfg_rd8((r7 + 0x2u));
    r1 = (r1) + (r2);
    _cfg_logic_f((r1) & (0x80000001u), N, Z);
    if (!Z) { r1 = (r1) + (0x1u); }
    r0 = (r0) + ((r1 >> 1u));
    r2 = (r0) & (0xffu);
    r1 = r3;
    r0 = r10;
    r0 = __h18_call_003c9b70(r0, r1, r2, r3);
    r2 = _cfg_rd16(r4);
    r1 = r0;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c9308; }
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r9) & ~(0x8000u);
    r12 = 0x3fff8000u;
    r0 = (((r0 >> 15u)) >= 32u ? 0u : ((r0) >> (((r0 >> 15u)) & 31u)));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    r0 = (r0) | (r3);
    r0 = (r0) & ~(0x3fc00000u);
    r0 = (r0) & ~(0x3f8000u);
    r3 = (r12) & ((r8 << 15u));
    r0 = (r0) | (r3);
    r3 = (~(0x20000u));
    r1 = (r3) & ((r1 << 2u));
    r2 = (r2) & ~(_cfg_asr32(r12, 13u));
    r1 = (r1) | (r2);
    { u32 _a = r6; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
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
L_003c9308:;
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
// DECOMP_FUNC(0x003c9344, 412)
extern "C" u32 __h18_lift_003c9344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9344");
extern "C" u32 __h18_lift_003c9344(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r10 = r2;
    r9 = r3;
    r11 = r1;
    r0 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r10;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16(r0);
    r5 = r0;
    r0 = _cfg_rd8((r4 + 0x2u));
    r0 = __h18_call_0022a028(r0, r1, r2, r3);
    r7 = r0;
    r1 = _cfg_rd16(r4);
    r0 = _cfg_rd8((r5 + 0x2u));
    r0 = __h18_call_0022a028(r0, r1, r2, r3);
    r2 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_003c94d4; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c94c4; }
L_003c93a8:;
    r0 = _cfg_rd32(r7);
    r2 = 0x1u;
    (void)_cfg_sub_f(r2, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_003c9424; }
    r0 = (((r0 << 8u)) >= 32u ? 0u : ((r0) << (((r0 << 8u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 16u), N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x3u)); }
    if (!Z) { r0 = _cfg_rd8((r4 + 0x3u)); }
    if (Z) { r1 = _cfg_rd8((r5 + 0x2u)); }
    if (!Z) { r1 = _cfg_rd8((r4 + 0x2u)); }
    r0 = (r0) + (0x1u);
    r2 = (r0) & (0xffu);
    r0 = (r8) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x38u));
    r3 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C) { goto L_003c9400; }
    r2 = _cfg_rd8((r8 + r1));
    r3 = (~(0x1u));
    r2 = (r3) + ((r2 << 2u));
    r0 = _cfg_rd16((r0 + r2));
    r2 = (r0) & (0xffu);
L_003c9400:;
    r0 = r8;
    r0 = __h18_call_003c9b70(r0, r1, r2, r3);
    r1 = _cfg_rd16(r4);
    r6 = r0;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c94d4; }
L_003c9424:;
    r0 = _cfg_rd32(r7);
    r1 = 0x3u;
    (void)_cfg_sub_f(r1, (r0 >> 24u), N, Z, C, V);
    if (!Z) { goto L_003c9480; }
    r1 = _cfg_rd16(r4);
    r0 = (((r0 << 8u)) >= 32u ? 0u : ((r0) << (((r0 << 8u)) & 31u)));
    r3 = 0x0u;
    (void)_cfg_sub_f(r1, (r0 >> 16u), N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x3u)); }
    if (!Z) { r0 = _cfg_rd8((r4 + 0x3u)); }
    if (Z) { r1 = _cfg_rd8((r5 + 0x2u)); }
    if (!Z) { r1 = _cfg_rd8((r4 + 0x2u)); }
    r0 = (r0) - (0x1u);
    r2 = (r0) & (0xffu);
    r0 = r8;
    r0 = __h18_call_003c9c2c(r0, r1, r2, r3);
    r1 = _cfg_rd16(r4);
    r6 = r0;
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c94d4; }
L_003c9480:;
    { u32 _a = r9; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x3fff8000u;
    r2 = (r11) & ~(0x8000u);
    r0 = (((r0 >> 15u)) >= 32u ? 0u : ((r0) >> (((r0 >> 15u)) & 31u)));
    r1 = (r1) & ~(_cfg_asr32(r3, 13u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0x3fc00000u);
    r0 = (r0) & ~(0x3f8000u);
    r2 = (r3) & ((r10 << 15u));
    r0 = (r0) | (r2);
    r2 = (~(0x20000u));
    r2 = (r2) & ((r6 << 2u));
    r1 = (r1) | (r2);
    { u32 _a = r9; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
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
L_003c94c4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = r0; }
    if (!Z) { goto L_003c93a8; }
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
L_003c94d4:;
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
    return r0;
}
// DECOMP_FUNC(0x003c94e0, 728)
extern "C" u32 __h18_lift_003c94e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c94e0");
extern "C" u32 __h18_lift_003c94e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r9 = r0;
    r0 = 0x0u;
    r11 = r3;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0022a0ac(r0, r1, r2, r3);
    r4 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r11;
    r0 = r9;
    r0 = __h18_call_003c9dbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c97ac; }
    { u32 _a = r11; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (r1 << 15u);
    r0 = (r1) | ((r0 >> 17u));
    r0 = (r0 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_00311c48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0x3u));
    r0 = (r0) + (r1);
    r8 = (r0) & (0xffu);
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (C) { goto L_003c95a0; }
    r0 = 0x218u;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r10 = 0x218u; }
    if (Z) { goto L_003c9788; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r4 = 0x1u;
    if (!C || Z) { goto L_003c95a0; }
L_003c9574:;
    r2 = _cfg_rd16(r7);
    r3 = r4;
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00229e28(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003c9788; }
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!C) { goto L_003c9574; }
L_003c95a0:;
    r5 = 0x19u;
    r4 = 0x0u;
L_003c95a8:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x33u, N, Z, C, V);
    if (!Z) { goto L_003c95d8; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c95d8; }
    r5 = 0xau;
    goto L_003c95e4;
L_003c95d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4b0u, N, Z, C, V);
    if (!C || Z) { goto L_003c95a8; }
L_003c95e4:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C) { r4 = r8; }
    if (C) { goto L_003c96d4; }
L_003c95f8:;
    r3 = 0x1u;
    r2 = r4;
    r1 = 0x33u;
    r0 = r9;
    r0 = __h18_call_003c9c2c(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r1 = _cfg_rd16(r7);
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd32((sp + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_003c96a0; }
    r0 = _cfg_rd8((r6 + 0x3u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_003c96a0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_003c9654:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (C) { goto L_003c968c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16(r6);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003c9698; }
L_003c968c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003c9654; }
L_003c9698:;
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (Z) { goto L_003c96cc; }
L_003c96a0:;
    r1 = _cfg_rd8((r9 + 0x33u));
    r2 = _cfg_rd32((r9 + 0x104u));
    r0 = (~(0x1u));
    r3 = _cfg_rd8((r6 + 0x3u));
    r0 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd16((r2 + r0));
    r1 = (r3) - (0x1u);
    r4 = (r1) & (0xffu);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C) { goto L_003c95f8; }
    goto L_003c96d4;
L_003c96cc:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c9788; }
L_003c96d4:;
    r2 = _cfg_rd16(r7);
    r3 = r8;
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00229e28(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (!Z) { goto L_003c9788; }
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = 0x1u;
    r1 = _cfg_rd8((r1 + 0x7u));
L_003c96fc:;
    r2 = (r8) + (r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003c9738; }
    { u32 _b = r11;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r8);
    r3 = (r0) & (0xffu);
    r0 = (r2 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r2 = (r0 >> 17u);
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00229e28(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (Z) { goto L_003c9748; }
    goto L_003c9788;
L_003c9738:;
    r0 = (r0) + (0x1u);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C || Z) { goto L_003c96fc; }
L_003c9748:;
    r0 = _cfg_rd8((r7 + 0x3u));
    r0 = (r8) - (r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_003c97ac; }
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32(r11);
    r2 = (r8) - (0x1u);
    r3 = (r2) & (0xffu);
    r0 = (r0 << 15u);
    r0 = (r0) | ((r1 >> 17u));
    r2 = (r0 >> 17u);
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00229e28(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (Z) { goto L_003c97ac; }
L_003c9788:;
    { u32 _b = r11;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r3 = (~(0x20000u));
    _cfg_wr32(sp, r1);
    r2 = (r2) & ~(0x1fc00u);
    r1 = (r3) & ((r10 << 2u));
    r2 = (r2) & ~(0x3fcu);
    r1 = (r1) | (r2);
    { u32 _a = r11; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003c97ac:;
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
// DECOMP_FUNC(0x003c97b8, 436)
extern "C" u32 __h18_lift_003c97b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c97b8");
extern "C" u32 __h18_lift_003c97b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x100u);
    r7 = r1;
    sp = (sp) - (0x3cu);
    r1 = _cfg_rd8s((r6 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x1cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003c9914; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    if (Z) { r4 = _cfg_rd16((r6 + 0x1eu)); }
    if (Z) { goto L_003c9834; }
    r0 = _cfg_rd16((r6 + 0x1au));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = _cfg_rd8((r0 + 0x2u));
L_003c9834:;
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r9;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = 0x1u;
    r9 = sp;
    if (!Z) { r1 = (r8) + (0x2u); }
    if (!Z) { r2 = (r8) + (0x1u); }
    if (Z) { goto L_003c98a0; }
L_003c9870:;
    r12 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_003c988c; }
    r12 = _cfg_rd8(r8);
    _cfg_wr8((r9 + r12), r3);
    r12 = _cfg_rd8(r2);
    _cfg_wr8((r9 + r12), r3);
L_003c988c:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x4u);
    r8 = (r8) + (0x4u);
    r2 = (r2) + (0x4u);
    if (!Z) { goto L_003c9870; }
L_003c98a0:;
    r0 = _cfg_rd8((r6 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((sp + 0x26u), r3); }
    if (!Z) { _cfg_wr8((r9 + r4), r3); }
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x8u));
    /* nop/hint */
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c9960; }
L_003c98cc:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c9904; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r9 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9904; }
    r0 = (r7) + ((r5 << 1u));
    r5 = (r5) + (0x1u);
    _cfg_wr16(r0, r4);
L_003c9904:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c98cc; }
    goto L_003c9960;
L_003c9914:;
    /* nop/hint */
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x8u));
    /* nop/hint */
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c9960; }
L_003c9934:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c9954; }
    r0 = (r7) + ((r5 << 1u));
    r5 = (r5) + (0x1u);
    _cfg_wr16(r0, r4);
L_003c9954:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c9934; }
L_003c9960:;
    sp = (sp) + (0x3cu);
    r0 = r5;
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
// DECOMP_FUNC(0x003c9b70, 188)
extern "C" u32 __h18_lift_003c9b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9b70");
extern "C" u32 __h18_lift_003c9b70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r7 = r1;
    r6 = r0;
    r1 = 0x0u;
    r0 = _cfg_rd8((r0 + r7));
    r10 = 0xffu;
    _cfg_wr32(sp, r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9c24; }
    r8 = (r6) + ((r7 << 2u));
    r4 = 0x0u;
    r1 = _cfg_rd32((r8 + 0x38u));
    r1 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!C) { r5 = (r1) & (0xffu); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x2u; }
    if (Z || (N != V)) { goto L_003c9c24; }
L_003c9bbc:;
    r0 = _cfg_rd32((r8 + 0x38u));
    r9 = (r11) + ((r4 << 2u));
    r1 = _cfg_rd16((r0 + r9));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!C) { goto L_003c9c14; }
    r1 = (r1) - (r5);
    (void)_cfg_sub_f(r1, r10, N, Z, C, V);
    if (N == V) { goto L_003c9c14; }
    r0 = (r0) + ((r4 << 2u));
    r1 = _cfg_rd16(r0);
    r0 = r6;
    r0 = __h18_call_0029ed44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c9c14; }
    r0 = _cfg_rd32((r8 + 0x38u));
    r1 = _cfg_rd16((r0 + r9));
    r0 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd16(r0);
    r1 = (r1) - (r5);
    r10 = (r1) & (0xffu);
    _cfg_wr32(sp, r0);
L_003c9c14:;
    r0 = _cfg_rd8((r6 + r7));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c9bbc; }
L_003c9c24:;
    r0 = _cfg_rd32(sp);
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
// DECOMP_FUNC(0x003c9c2c, 400)
extern "C" u32 __h18_lift_003c9c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c9c2c");
extern "C" u32 __h18_lift_003c9c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r6 = r0;
    r7 = r1;
    r1 = 0x0u;
    r5 = r2;
    r0 = _cfg_rd8((r0 + r7));
    r10 = 0xffu;
    _cfg_wr32((sp + 0x38u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9db0; }
    r8 = (r6) + ((r7 << 2u));
    r1 = (~(0x1u));
    r2 = _cfg_rd32((r8 + 0x38u));
    r1 = (r1) + ((r0 << 2u));
    r4 = 0x0u;
    r1 = _cfg_rd16((r2 + r1));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (C && !Z) { r5 = (r1) & (0xffu); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x2u; }
    if (Z || (N != V)) { goto L_003c9db0; }
L_003c9c84:;
    r0 = _cfg_rd32((r8 + 0x38u));
    r9 = (r11) + ((r4 << 2u));
    r1 = _cfg_rd16((r0 + r9));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (C && !Z) { goto L_003c9da0; }
    r1 = (r5) - (r1);
    (void)_cfg_sub_f(r1, r10, N, Z, C, V);
    if (N == V) { goto L_003c9da0; }
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + ((r4 << 2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9cd0; }
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_logic_f((r0) & (0x1c00000u), N, Z);
    if (Z) { goto L_003c9cec; }
    goto L_003c9da0;
L_003c9cd0:;
    r1 = _cfg_rd16(r0);
    r0 = r6;
    r0 = __h18_call_0029ed44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c9da0; }
    goto L_003c9d84;
L_003c9cec:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16((r0 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c9d0c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c9da0; }
L_003c9d0c:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16((r0 + 0x34u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003c9d74; }
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003c9d4c; }
    r0 = (((r0 >> 1u)) >= 32u ? 0u : ((r0) >> (((r0 >> 1u)) & 31u)));
    r1 = sp;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c9da0; }
    r0 = _cfg_rd16((sp + 0x2eu));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_003c9da0; }
    goto L_003c9d74;
L_003c9d4c:;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = sp;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c9da0; }
    r0 = _cfg_rd16((sp + 0x2eu));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_003c9da0; }
L_003c9d74:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16((r0 + 0x6u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003c9da0; }
L_003c9d84:;
    r0 = _cfg_rd32((r8 + 0x38u));
    r1 = _cfg_rd16((r0 + r9));
    r0 = (r0) + ((r4 << 2u));
    r0 = _cfg_rd16(r0);
    r1 = (r5) - (r1);
    r10 = (r1) & (0xffu);
    _cfg_wr32((sp + 0x38u), r0);
L_003c9da0:;
    r0 = _cfg_rd8((r6 + r7));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c9c84; }
L_003c9db0:;
    r0 = _cfg_rd32((sp + 0x38u));
    sp = (sp) + (0x4cu);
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
// DECOMP_FUNC(0x003ca8f0, 1240)
extern "C" u32 __h18_lift_003ca8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ca8f0");
extern "C" u32 __h18_lift_003ca8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r1;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r6); }
    if (!Z) { r0 = (r0) | (0x80u); }
    if (Z) { goto L_003ca980; }
L_003ca920:;
    _cfg_wr32(r6, r0);
L_003ca924:;
    r0 = _cfg_rd32(r4);
    r3 = _cfg_rd32((r6 + 0x28u));
    r1 = _cfg_rd16((r6 + 0x2cu));
    r0 = (r0) + (0x1fc0u);
    r5 = 0x1u;
    r2 = _cfg_rd32(r0);
    r0 = (r3) + (0x100u);
    r3 = (r1) + ((r1 << 4u));
    r10 = _cfg_rd16s((r0 + 0x4eu));
    r8 = _cfg_rd16s((r0 + 0x4cu));
    r0 = (r3) + ((r1 << 6u));
    r9 = _cfg_rd32((r2 + (r0 << 3u)));
    r0 = r10;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r7 = r0;
    r0 = r10;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca994; }
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    if (Z) { goto L_003ca9bc; }
    goto L_003ca9fc;
L_003ca980:;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r6); }
    if (!Z) { r0 = (r0) | (0x1000u); }
    if (!Z) { goto L_003ca920; }
    goto L_003ca924;
L_003ca994:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ca9fc; }
    r0 = _cfg_rd32((r7 + 0x28u));
    r0 = (r0 << 23u);
    r0 = (r0 >> 28u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003ca9f8; }
    goto L_003ca9fc;
L_003ca9bc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x62u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ca9fc; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca9f8; }
    r0 = _cfg_rd32((r7 + 0x28u));
    r0 = (r0 << 23u);
    r0 = (r0 >> 28u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_003ca9fc; }
L_003ca9f8:;
    r5 = 0x0u;
L_003ca9fc:;
    r2 = 0x0u;
    r0 = 0x6du;
    r1 = 0x50u;
L_003caa08:;
    r12 = _cfg_rd32(r4);
    r3 = r2;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = (r12) + (0x1c00u);
    r12 = (r12) + (0x298u);
    r7 = (r2) + ((r3 << 2u));
    r12 = _cfg_rd32(r12);
    r3 = (r7) + ((r3 << 6u));
    r2 = (r2) + (0x1u);
    r3 = (r1) + ((r3 << 2u));
    r7 = _cfg_rd32((r12 + r3));
    r7 = (r7) & ~(0x4u);
    _cfg_wr32((r12 + r3), r7);
    r12 = _cfg_rd32(r4);
    r7 = (r7) & ~(0x8u);
    r12 = (r12) + (0x1c00u);
    r12 = (r12) + (0x298u);
    r12 = _cfg_rd32(r12);
    _cfg_wr32((r12 + r3), r7);
    if (!Z) { goto L_003caa08; }
    r11 = (~(0x0u));
    r10 = 0x60u;
    _cfg_wr32((r6 + 0x5a4u), r11);
L_003caa64:;
    r2 = (r0) + ((r0 << 2u));
    r3 = (r2) + ((r0 << 6u));
    r1 = _cfg_rd32(r4);
    r2 = 0x1e98u;
    r12 = (r10) + ((r3 << 2u));
    r2 = _cfg_rd32((r2 + r1));
    r2 = _cfg_rd16s((r2 + r12));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cab34; }
    r1 = (r1) + (0x1fc0u);
    r12 = (r2) + ((r2 << 4u));
    r1 = _cfg_rd32(r1);
    r12 = (r12) + ((r2 << 6u));
    r1 = _cfg_rd32((r1 + (r12 << 3u)));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003cab34; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003cab34; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r12 = (r9) & (0xau);
    if (Z) { goto L_003caae0; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003caacc; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_003cab34; }
    goto L_003cab04;
L_003caacc:;
    _cfg_logic_f((r9) & (0x10u), N, Z);
    if (Z) { goto L_003cab04; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_003cab04; }
    goto L_003cab34;
L_003caae0:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003caaf4; }
    _cfg_logic_f((r1) & (0xau), N, Z);
    if (Z) { goto L_003cab34; }
    goto L_003cab04;
L_003caaf4:;
    _cfg_logic_f((r9) & (0x10u), N, Z);
    if (Z) { goto L_003cab04; }
    _cfg_logic_f((r1) & (0xau), N, Z);
    if (!Z) { goto L_003cab34; }
L_003cab04:;
    r1 = _cfg_rd32((r6 + 0x5a4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32((r6 + 0x5a4u), r2); }
    r2 = _cfg_rd32(r4);
    r1 = 0x50u;
    r1 = (r1) + ((r3 << 2u));
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r2 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + r1));
    r3 = (r3) | (0x4u);
    _cfg_wr32((r2 + r1), r3);
L_003cab34:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003caa64; }
    r2 = (~(0x0u));
    r1 = 0x214u;
    r0 = (r6) + (0x144u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x214u;
    r0 = (r6) + (0x358u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r9 = 0x0u;
    r5 = r9;
L_003cab68:;
    r0 = _cfg_rd32(r4);
    r1 = (r5) + ((r5 << 2u));
    r2 = (r1) + ((r5 << 6u));
    r1 = 0x1e98u;
    r1 = _cfg_rd32((r1 + r0));
    r7 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r7 + 0x50u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { goto L_003cac08; }
    r1 = _cfg_rd16s((r7 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003cac08; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003cabc0; }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd16s((r7 + 0x62u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003cac08; }
L_003cabc0:;
    r0 = (r8) + (0x100u);
    r2 = _cfg_rd16((r0 + 0xc6u));
    r1 = _cfg_rd16s((r0 + 0xbau));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = _cfg_rd16s((r0 + 0xb6u));
    r2 = _cfg_rd8s((r7 + 0x3cu));
    r0 = 0x439ca8u;
    r7 = (r7) + (0xcu);
    r1 = _cfg_rd16((r8 + 0xceu));
    { u32 _b = r7;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003aecc4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + ((r9 << 2u));
    r9 = (r9) + (0x1u);
    _cfg_wr32((r0 + 0x144u), r1);
    r1 = _cfg_rd16s((r8 + 0x6eu));
    _cfg_wr32((r0 + 0x358u), r1);
L_003cac08:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003cab68; }
    r0 = _cfg_rd32(r4);
    r2 = 0x5u;
    r1 = (r0) + (0x1c00u);
    r0 = 0x439ca8u;
    r1 = (r1) + (0x28cu);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003aea70(r0, r1, r2, r3);
    r1 = 0x85u;
    r0 = (r6) + (0x38u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x85u;
    r0 = (r6) + (0xbdu);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = 0x434278u;
    r2 = 0x50u;
    _cfg_wr32(r0, r11);
    r0 = 0x0u;
L_003cac58:;
    r3 = _cfg_rd32(r4);
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r3 = (r3) + (0x1c00u);
    r3 = (r3) + (0x298u);
    r12 = (r2) + ((r1 << 2u));
    r3 = _cfg_rd32(r3);
    r12 = _cfg_rd32((r3 + r12));
    _cfg_logic_f((r12) & (0x4u), N, Z);
    if (Z) { goto L_003cac94; }
    r1 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd16s((r3 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r3 = (r6) + (r1); }
    if (N == V) { _cfg_wr8((r3 + 0xbdu), r1); }
L_003cac94:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003cac58; }
    r0 = 0x0u;
    r1 = 0x6cu;
L_003caca8:;
    r3 = (r6) + (r1);
    r2 = _cfg_rd32(r4);
    r7 = _cfg_rd8((r3 + 0xbcu));
    r12 = 0x1fc0u;
    r8 = _cfg_rd32((r12 + r2));
    r12 = (r7) + ((r7 << 4u));
    r12 = (r12) + ((r7 << 6u));
    r5 = (r8) + ((r12 << 3u));
    r12 = _cfg_rd32(r5);
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_003cad64; }
    _cfg_logic_f((r12) & (0x40u), N, Z);
    if (!Z) { goto L_003cad64; }
    _cfg_logic_f((r12) & (0x10u), N, Z);
    if (Z) { goto L_003cad64; }
    _cfg_logic_f((r12) & (0x100u), N, Z);
    if (!Z) { goto L_003cad64; }
    r12 = _cfg_rd8((r3 + 0xbdu));
    r9 = (r12) + ((r12 << 4u));
    r9 = (r9) + ((r12 << 6u));
    r9 = (r8) + ((r9 << 3u));
    r8 = _cfg_rd32(r9);
    _cfg_logic_f((r8) & (0x1u), N, Z);
    if (Z) { goto L_003cad64; }
    _cfg_logic_f((r8) & (0x40u), N, Z);
    if (!Z) { goto L_003cad64; }
    _cfg_logic_f((r8) & (0x10u), N, Z);
    if (Z) { goto L_003cad64; }
    _cfg_logic_f((r8) & (0x100u), N, Z);
    if (!Z) { goto L_003cad64; }
    r8 = _cfg_rd16s((r5 + 0x8u));
    r5 = _cfg_rd16s((r9 + 0x8u));
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r10 = (r8) + ((r8 << 2u));
    r2 = _cfg_rd32(r2);
    r9 = (r5) + ((r5 << 2u));
    r8 = (r10) + ((r8 << 6u));
    r9 = (r9) + ((r5 << 6u));
    r5 = (r2) + ((r8 << 2u));
    r2 = (r2) + ((r9 << 2u));
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[1] = _cfg_rd32((r2 + 0xcu));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_wr8((r3 + 0xbdu), r7); }
    if (!Z && (N == V)) { _cfg_wr8((r3 + 0xbcu), r12); }
L_003cad64:;
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003caca8; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6cu, N, Z, C, V);
    if (N != V) { r1 = 0x6cu; }
    if (N != V) { goto L_003caca8; }
    r0 = 0x0u;
L_003cad84:;
    r1 = (r6) + (r0);
    r1 = _cfg_rd8((r1 + 0xbdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cada8; }
    r0 = (r0) + (r6);
    r0 = _cfg_rd8((r0 + 0xbdu));
    _cfg_wr32((r6 + 0x5a4u), r0);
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
L_003cada8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003cad84; }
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
extern "C" u32 __h18_call_003af2a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af2a4"); // 0x003af2a4
extern "C" u32 __h18_call_003af214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af214"); // 0x003af214
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_003d0f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d0f48"); // 0x003d0f48
extern "C" u32 __h18_call_0033a4f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a4f8"); // 0x0033a4f8
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_00229bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229bb8"); // 0x00229bb8
extern "C" u32 __h18_call_00229ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00229ca4"); // 0x00229ca4
// DECOMP_FUNC(0x003cb098, 984)
extern "C" u32 __h18_lift_003cb098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cb098");
extern "C" u32 __h18_lift_003cb098(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    sp = (sp) - (0x44u);
    r5 = r1;
    r8 = 0x1u;
    r0 = _cfg_rd32(r0);
    r11 = 0x434278u;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003cb104; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_003cb118; }
    r0 = (r0) | (0x880u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r6);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r8);
    r0 = 0x1u;
L_003cb0fc:;
    sp = (sp) + (0x44u);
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
L_003cb104:;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003cb118; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_003cb1b4; }
L_003cb118:;
    r9 = 0x439ca8u;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_003af2a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb0fc; }
    r0 = 0x0u;
    r1 = r0;
    r2 = r0;
    r3 = r0;
    _cfg_wr8((sp + 0x1cu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r10 = r0;
    r0 = _cfg_rd32(r9);
    r3 = (sp) + (0x8u);
    r2 = sp;
    r1 = (sp) + (0x1cu);
    r0 = __h18_call_003af214(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x1cu));
    r4 = 0x0u;
    r2 = 0x1bu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x28u));
    r7 = r4;
    if (Z) { goto L_003cb1e4; }
    r1 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r1 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003cb270; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_003cb240; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_003cb270; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003cb2a4; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003cb2d4; }
    goto L_003cb39c;
L_003cb1b4:;
    r0 = (r0) | (0x1800u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r6);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r8);
    sp = (sp) + (0x44u);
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
L_003cb1e4:;
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_003cb220; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x800u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r6);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r8);
    goto L_003cb458;
L_003cb220:;
    r1 = _cfg_rd32(r6);
    r0 = 0x3c7u;
    r3 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r2);
    goto L_003cb458;
L_003cb240:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003cb270; }
    r0 = _cfg_rd32(r6);
    r1 = 0x3c7u;
    r3 = _cfg_rd32((r11 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r1);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r2);
    goto L_003cb458;
L_003cb270:;
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r3 = 0x40u;
L_003cb27c:;
    r12 = (((r0) & 0xFFu) >= 32u ? 0u : ((r8) << ((r0) & 31u)));
    r7 = (r12) & (r1);
    r12 = (r2) & (_cfg_asr32(r12, 31u));
    r12 = (r12) | (r7); _cfg_logic_f(r12, N, Z);
    if (!Z) { r12 = (r5) + (r0); }
    r0 = (r0) + (0x1u);
    if (!Z) { _cfg_wr8((r12 + 0x38u), r8); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003cb27c; }
    goto L_003cb384;
L_003cb2a4:;
    r0 = _cfg_rd16s((r1 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb39c; }
    r1 = _cfg_rd8((r0 + 0x23u));
    r0 = _cfg_rd8((r0 + 0x35u));
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003cb314; }
    goto L_003cb310;
L_003cb2d4:;
    r0 = _cfg_rd16s((r1 + 0x4eu));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cb39c; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb39c; }
    r1 = _cfg_rd8((r0 + 0x23u));
    r0 = _cfg_rd8((r0 + 0x35u));
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003cb314; }
L_003cb310:;
    r7 = 0x1u;
L_003cb314:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cb39c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cb354; }
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_003d0f48(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x4000u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { r0 = (r0) | (0x4u); }
    if (!Z) { _cfg_wr32(r5, r0); }
    goto L_003cb444;
L_003cb354:;
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r3 = 0x40u;
L_003cb360:;
    r12 = (((r0) & 0xFFu) >= 32u ? 0u : ((r8) << ((r0) & 31u)));
    r7 = (r12) & (r1);
    r12 = (r2) & (_cfg_asr32(r12, 31u));
    r12 = (r12) | (r7); _cfg_logic_f(r12, N, Z);
    if (!Z) { r12 = (r5) + (r0); }
    r0 = (r0) + (0x1u);
    if (!Z) { _cfg_wr8((r12 + 0x38u), r8); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003cb360; }
L_003cb384:;
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r6);
    r2 = (r2) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_003cb444;
L_003cb39c:;
    r4 = 0x0u;
L_003cb3a0:;
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (((r4) & 0xFFu) >= 32u ? 0u : ((r8) << ((r4) & 31u)));
    r1 = (r1) & (r0);
    r0 = (r3) & (_cfg_asr32(r0, 31u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003cb438; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cb3e4; }
    r7 = (r4) - (0x1u);
    r0 = _cfg_rd32(r6);
    r1 = r7;
    r0 = __h18_call_0033a4f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r7) + (0x6du); }
    r0 = (r0) + (r5);
    _cfg_wr8((r0 + 0x38u), r8);
    goto L_003cb438;
L_003cb3e4:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x38u), r8);
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb438; }
    r2 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32(r6);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003cb434; }
    r0 = _cfg_rd8((sp + 0x33u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V); }
    if (Z) { goto L_003cb438; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_003cb3a0; }
L_003cb434:;
    _cfg_wr8((r5 + 0x38u), r10);
L_003cb438:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_003cb3a0; }
L_003cb444:;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_00229bb8(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00229ca4(r0, r1, r2, r3);
L_003cb458:;
    sp = (sp) + (0x44u);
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

// DECOMP_FUNC(0x003cbf10, 604)
extern "C" u32 __h18_lift_003cbf10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cbf10");
extern "C" u32 __h18_lift_003cbf10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32(r0);
    r1 = 0x44a0u;
    r8 = 0x434278u;
    r9 = 0x434290u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { goto L_003cbf8c; }
    r1 = _cfg_rd32((r0 + 0xe0u));
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (Z) { goto L_003cbf8c; }
    r0 = _cfg_rd32(r9);
    r1 = r4;
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cc148; }
    r0 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r3 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r2);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0022a498(r0, r1, r2, r3);
    goto L_003cc13c;
L_003cbf8c:;
    r0 = _cfg_rd32((r0 + 0x88u));
    r6 = (r4) + (0x400u);
    r10 = 0x1bu;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r6 = (r6) + (0x16cu);
    if (Z) { goto L_003cc08c; }
    r2 = 0x0u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003d044c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003cfeb0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (!Z) { goto L_003cbffc; }
    r0 = 0xbu;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r3 = 0x9u;
    r1 = r4;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = _cfg_rd32(r0);
    r0 = 0x0u;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
L_003cbffc:;
    r0 = _cfg_rd32((r4 + 0x56cu));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (!Z) { goto L_003cc024; }
    r2 = 0x0u;
    r3 = 0x2u;
    r1 = r4;
    r0 = r2;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
L_003cc024:;
    r0 = _cfg_rd32((r4 + 0x56cu));
    r1 = r4;
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003cc148; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cc07c; }
    _cfg_wr32((r4 + 0xf04u), r11);
    r1 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r10);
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
L_003cc07c:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_003cc148; }
L_003cc08c:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003cc148; }
    r2 = 0x1u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003d044c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003cfeb0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r4 + 0x56cu));
    r1 = r4;
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003cc148; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cc148; }
    r1 = 0x1eu;
    r0 = 0x11u;
    _cfg_wr32((r4 + 0xf04u), r1);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x0u;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r5;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x3c7u;
    r2 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r1);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r10);
L_003cc13c:;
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
L_003cc148:;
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
    return r0;
}
// DECOMP_FUNC(0x003ccb70, 360)
extern "C" u32 __h18_lift_003ccb70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ccb70");
extern "C" u32 __h18_lift_003ccb70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r5 = 0x0u;
    r10 = 0x2318u;
    r8 = (r1) + (0x38u);
L_003ccb88:;
    r0 = (r5) + ((r5 << 2u));
    r1 = (r0) + ((r5 << 6u));
    r2 = _cfg_rd32(r6);
    r0 = 0x1e98u;
    r0 = _cfg_rd32((r0 + r2));
    r4 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd16s((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cccc0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + r8)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003cccc0; }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (Z) { goto L_003cccc0; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ccbec; }
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003cccc0; }
L_003ccbdc:;
    r0 = _cfg_rd32((r4 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_003cccc0; }
    goto L_003ccbf8;
L_003ccbec:;
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003cccc0; }
    goto L_003ccbdc;
L_003ccbf8:;
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = r2;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    /* nop/hint */
    if (Z) { goto L_003cccc0; }
    r0 = _cfg_rd32(r6);
    r1 = r4;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    r2 = _cfg_rd32(r6);
    r1 = (r9) + ((r1 << 2u));
    r0 = 0x0u;
    r3 = _cfg_rd32((r1 + 0xcu));
L_003ccc34:;
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r10) + ((r1 << 2u));
    r1 = (r1) + (r2);
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_003ccc5c; }
    r1 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (Z) { goto L_003cccc0; }
L_003ccc5c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003ccc34; }
    r1 = 0x0u;
L_003ccc6c:;
    r0 = ((r1 << 3u)) - (r1);
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (r2);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003cccb4; }
    _cfg_wr32(r0, r3);
    r1 = _cfg_rd32((r4 + 0x5cu));
    r9 = (r0) + (0xcu);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = (r4) + (0xcu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd16s((r4 + 0x62u));
    _cfg_wr32((r0 + 0x18u), r1);
    goto L_003cccc0;
L_003cccb4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003ccc6c; }
L_003cccc0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003ccb88; }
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
// DECOMP_FUNC(0x003cf3d4, 128)
extern "C" u32 __h18_lift_003cf3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003cf3d4");
extern "C" u32 __h18_lift_003cf3d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x1b4u);
    r1 = 0x0u;
    r0 = (r0) + (0x1fc0u);
    r3 = 0x6du;
    r0 = _cfg_rd32(r0);
    r5 = sp;
    r2 = (r0) + (0x6eu);
L_003cf3fc:;
    r12 = _cfg_rd32(r0);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (Z) { goto L_003cf414; }
    r12 = _cfg_rd16s(r2);
    _cfg_wr32((r5 + (r1 << 2u)), r12);
    r1 = (r1) + (0x1u);
L_003cf414:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x288u);
    r2 = (r2) + (0x288u);
    if (!Z) { goto L_003cf3fc; }
    r0 = (r1) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r3 = r0;
    r0 = r4;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + (r3 << 2u)));
    r0 = (r0) + (0x38u);
    r2 = 0x1u;
    _cfg_wr8((r1 + r0), r2);
    sp = (sp) + (0x1b4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003cf664, 192)
extern "C" u32 __h18_lift_003cf664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cf664");
extern "C" u32 __h18_lift_003cf664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (!Z) { r0 = 0x1u; }
    r4 = r1;
    if (!Z) { _cfg_wr32((r1 + 0x594u), r0); }
    if (!Z) { goto L_003cf71c; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x594u), r1);
    r1 = _cfg_rd32(r0);
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40u), N, Z); }
    if (!Z) { goto L_003cf71c; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { goto L_003cf71c; }
    r0 = _cfg_rd32((r1 + 0xe0u));
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (!Z) { goto L_003cf71c; }
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (!Z) { r0 = 0x16u; }
    if (!Z) { _cfg_wr32((r4 + 0x594u), r0); }
    if (!Z) { goto L_003cf71c; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x4eu)); }
    if (Z) { goto L_003cf6f8; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { goto L_003cf71c; }
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf71c; }
L_003cf6f8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cf71c; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x57u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003cf71c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x594u), r0); }
L_003cf71c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003cf724, 772)
extern "C" u32 __h18_lift_003cf724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003cf724");
extern "C" u32 __h18_lift_003cf724(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[712];
    _cfg_zero_sp(sp_buf, 712u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 712));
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
    sp = (sp) - (0x244u);
    r6 = r0;
    r5 = r1;
    r10 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r5 + 0x20u));
    r0 = sp;
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r1 = (sp) + (0x24u);
    r0 = r10;
    r4 = 0x85u;
    r2 = (~(0x0u));
    r9 = 0x0u;
L_003cf760:;
    _cfg_wr16(r0, r2);
    _cfg_wr16((r0 + 0x2u), r9);
    _cfg_wr16(r1, r2);
    _cfg_wr16((r1 + 0x2u), r9);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_003cf760; }
    r0 = _cfg_rd32((r5 + 0x570u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cf954; }
    r0 = _cfg_rd16s((sp + 0x16u));
    r7 = 0x0u;
    _cfg_wr32((sp + 0x238u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x23cu), r7);
    _cfg_wr32((sp + 0x240u), r7);
    if (Z) { goto L_003cf7f8; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003cf7f8; }
    r1 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_003cf7f0; }
    r1 = _cfg_rd8((r0 + 0x32u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cf7f0; }
    r1 = _cfg_rd8((r0 + 0x33u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r0 + 0x34u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_003cf7f0; }
    r0 = _cfg_rd8((r0 + 0x35u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003cf7f8; }
L_003cf7f0:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x240u), r0);
L_003cf7f8:;
    r1 = _cfg_rd16(sp);
    r11 = _cfg_rd8s((sp + 0x1fu));
    r0 = _cfg_rd8s((sp + 0x20u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x238u), r1); }
    if (Z) { goto L_003cf820; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0x23cu), r1); }
L_003cf820:;
    r1 = _cfg_rd32(r6);
    r1 = (r1) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (!Z) { r11 = r0; }
    if (Z) { goto L_003cf870; }
L_003cf83c:;
    r8 = (r5) + (r4);
    r0 = _cfg_rd8((r8 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf8b0; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_003cf8ac; }
    goto L_003cf890;
L_003cf870:;
    (void)_cfg_sub_f(r11, r0, N, Z, C, V);
    if (N == V) { goto L_003cf83c; }
    r0 = (r0) - (r11);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r11 = (r11) + (r0);
    /* nop */
    goto L_003cf83c;
L_003cf890:;
    r2 = r4;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003cf8b0; }
L_003cf8ac:;
    _cfg_wr8((r8 + 0x38u), r9);
L_003cf8b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003cf83c; }
    r0 = _cfg_rd32((sp + 0x238u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf95c; }
    r0 = 0x0u;
    r2 = 0x85u;
    r1 = (r5) + (0x38u);
    r4 = (sp) + (0x24u);
L_003cf8d8:;
    r3 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf8f4; }
    r3 = (r4) + ((r7 << 2u));
    r7 = (r7) + (0x1u);
    _cfg_wr16(r3, r0);
    _cfg_wr16((r3 + 0x2u), r9);
L_003cf8f4:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_003cf8d8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf954; }
    r0 = (r7) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd16((r0 + 0x2u));
    r1 = _cfg_rd16s(r0);
    r2 = (r2) + (0x1u);
    _cfg_wr16((r0 + 0x2u), r2);
    r0 = 0x1u;
    _cfg_wr16((r10 + 0x2u), r0);
    _cfg_wr16(r10, r1);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8s((r0 + 0x80u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r0 + 0x80u), r11); }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8s((r0 + 0x81u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r0 + 0x81u), r11); }
L_003cf954:;
    sp = (sp) + (0x244u);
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
L_003cf95c:;
    r2 = (r11) + ((r11 << 1u));
    r1 = 0x0u;
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r11)));
    r0 = r1;
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
L_003cf970:;
    r2 = (r5) + (r0);
    r2 = _cfg_rd8((r2 + 0x38u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cfa10; }
    r2 = _cfg_rd32(r6);
    r8 = 0x1e98u;
    r3 = (r0) + ((r0 << 2u));
    r7 = (r3) + ((r0 << 6u));
    r3 = 0x0u;
    r8 = _cfg_rd32((r8 + r2));
    r7 = (r8) + ((r7 << 2u));
    r7 = _cfg_rd16s((r7 + 0x60u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cf9cc; }
    r2 = (r2) + (0x1fc0u);
    r9 = (r7) + ((r7 << 4u));
    r8 = _cfg_rd32(r2);
    r2 = (r9) + ((r7 << 6u));
    r2 = _cfg_add_f(r8, (r2 << 3u), N, Z, C, V);
    if (Z) { goto L_003cf9cc; }
    r2 = _cfg_rd32(r2);
    _cfg_logic_f((r2) & (0x100u), N, Z);
    if (!Z) { r3 = 0x1u; }
L_003cf9cc:;
    r2 = _cfg_rd32((sp + 0x23cu));
    r3 = (r3) & (r2);
    r2 = _cfg_rd32((sp + 0x240u));
    r3 = (r3) & ~(r2); _cfg_logic_f(r3, N, Z);
    r2 = (r10) + ((r1 << 2u));
    _cfg_wr16(r2, r0);
    _cfg_wr16((r2 + 0x2u), r12);
    if (Z) { goto L_003cfa0c; }
    r2 = _cfg_rd32(r6);
    r3 = _cfg_rd8s((r2 + 0x80u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r2 + 0x80u), r4); }
    r2 = _cfg_rd32(r6);
    r3 = _cfg_rd8s((r2 + 0x81u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r2 + 0x81u), r4); }
L_003cfa0c:;
    r1 = (r1) + (0x1u);
L_003cfa10:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003cf970; }
    sp = (sp) + (0x244u);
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
// DECOMP_FUNC(0x003cfa28, 136)
extern "C" u32 __h18_lift_003cfa28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003cfa28");
extern "C" u32 __h18_lift_003cfa28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x1b4u);
    r3 = 0x0u;
    r1 = _cfg_rd32(r0);
    r2 = r3;
    r5 = 0x6du;
    r1 = (r1) + (0x1fc0u);
    r6 = sp;
    r1 = _cfg_rd32(r1);
    r12 = (r1) + (0x1b4u);
    r4 = (r1) + (0x6eu);
L_003cfa54:;
    r7 = _cfg_rd32(r1);
    _cfg_logic_f((r7) & (0x400u), N, Z);
    if (Z) { goto L_003cfa7c; }
    r7 = _cfg_rd16s(r12);
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003cfa7c; }
    r8 = _cfg_rd16s(r4);
    r2 = r7;
    _cfg_wr32((r6 + (r3 << 2u)), r8);
    r3 = (r3) + (0x1u);
L_003cfa7c:;
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x288u);
    r12 = (r12) + (0x288u);
    r4 = (r4) + (0x288u);
    if (!Z) { goto L_003cfa54; }
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r6) + ((r3 << 2u));
    r0 = (r0) + (0x38u);
    r1 = _cfg_rd32((r1 - 0x4u));
    r2 = 0x1u;
    _cfg_wr8((r1 + r0), r2);
    sp = (sp) + (0x1b4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003cfd8c, 292)
extern "C" u32 __h18_lift_003cfd8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cfd8c");
extern "C" u32 __h18_lift_003cfd8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x435d48u;
    sp = (sp) - (0x8u);
    r4 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003cfe90; }
    r0 = _cfg_rd32(r5);
    r6 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V);
    if (Z) { goto L_003cfdf4; }
    r1 = 0x1fc6u;
    r1 = _cfg_rd16s((r1 + r0));
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { _cfg_wr32((r0 + 0x88u), r1); }
    if (Z || (N != V)) { goto L_003cfdf4; }
    _cfg_wr32((r0 + 0x88u), r6);
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0026ca8c(r0, r1, r2, r3);
L_003cfdf4:;
    r2 = _cfg_rd32((r4 + 0x24u));
    r0 = _cfg_rd32((r2 + 0x64u));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (Z) { goto L_003cfe1c; }
    r3 = 0x0u;
    r1 = r4;
    r0 = r3;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    r0 = __h18_call_003de10c(r0, r1, r2, r3);
L_003cfe1c:;
    r2 = _cfg_rd32((r4 + 0x20u));
    r3 = 0x1u;
    r1 = r4;
    r0 = 0x1eu;
    r0 = __h18_call_003ddd40(r0, r1, r2, r3);
    r0 = 0x1eu;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x0u;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r5;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = 0x4342c8u;
    r2 = 0x434278u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x2000000u);
    _cfg_wr32((r0 + 0x634u), r1);
    r1 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r2 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r1 = 0x1bu;
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r0 = 0x1u;
L_003cfe90:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003cfeb0, 400)
extern "C" u32 __h18_lift_003cfeb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cfeb0");
extern "C" u32 __h18_lift_003cfeb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x56cu));
    sp = (sp) - (0x10u);
    r8 = 0xau;
    r9 = 0x1u;
    r4 = 0x4u;
    r0 = 0x32u;
    if (Z) { goto L_003cff58; }
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (Z) { r10 = 0x2u; }
    if (Z) { r6 = (r4) + (r0); }
    if (!Z) { goto L_003cff48; }
L_003cfeec:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x400u), N, Z); }
    if (Z) { goto L_003cff3c; }
    r12 = (sp) + (0x4u);
    r3 = 0x0u;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0xcu), r9);
    r1 = r7;
    r0 = r3;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_0023c4c4(r0, r1, r2, r3);
L_003cff3c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003cfeec; }
L_003cff48:;
    r0 = _cfg_rd32((r7 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (!C || Z) { goto L_003d0028; }
    goto L_003d0034;
L_003cff58:;
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (Z) { r6 = (r4) + (r0); }
    if (Z) { goto L_003cff78; }
    (void)_cfg_sub_f(r1, 0x1eu, N, Z, C, V);
    if (Z) { r8 = 0x5u; }
    if (Z) { r6 = (r4) + (r0); }
    if (!Z) { goto L_003d001c; }
    goto L_003cffcc;
L_003cff78:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x400u), N, Z); }
    if (Z) { goto L_003cffbc; }
    r3 = 0x0u;
    r1 = r7;
    r0 = r3;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = __h18_call_003ddf98(r0, r1, r2, r3);
L_003cffbc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003cff78; }
    goto L_003d001c;
L_003cffcc:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x400u), N, Z); }
    if (Z) { goto L_003d0010; }
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r3 = _cfg_rd32((r2 + 0x68u));
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_003ddf98(r0, r1, r2, r3);
L_003d0010:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003cffcc; }
L_003d001c:;
    r0 = _cfg_rd32((r7 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (C && !Z) { goto L_003d0034; }
L_003d0028:;
    sp = (sp) + (0x10u);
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
L_003d0034:;
    sp = (sp) + (0x10u);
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
// DECOMP_FUNC(0x003d0040, 844)
extern "C" u32 __h18_lift_003d0040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d0040");
extern "C" u32 __h18_lift_003d0040(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x58u);
    r4 = r1;
    r7 = r2;
    r5 = (~(0x0u));
    r11 = 0x0u;
    r0 = _cfg_rd32((r1 + 0x20u));
    r6 = r11;
    _cfg_wr32((r0 + 0xc8u), r11);
    r0 = _cfg_rd32((r1 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00228140(r0, r1, r2, r3);
    r3 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003d00ec; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    r1 = _cfg_rd16((r0 + 0xd4u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003d00ec; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d00b0; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d00c8; }
    goto L_003d00cc;
L_003d00b0:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) + (0x100u);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { r5 = _cfg_rd16((r0 + 0xd6u)); }
    if (Z) { goto L_003d00cc; }
L_003d00c8:;
    r5 = 0x1u;
L_003d00cc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x6eu));
    r0 = 0x1eu;
    r0 = __h18_call_0023c274(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227eac(r0, r1, r2, r3);
L_003d00ec:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = (0x0u) - (r7);
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x0u; }
    if (!Z && (N == V)) { goto L_003d015c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d015c; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003d015c; }
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0xdu; }
    if (Z) { _cfg_wr32((r0 + 0x88u), r1); }
L_003d015c:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r8 = (~(0x0u));
    r9 = r8;
    r10 = r8;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = _cfg_rd32((sp + 0x58u));
    if (Z) { r8 = 0x0u; }
    if (Z) { r9 = 0xbu; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (sp) + (0x44u);
    lr = (sp) + (0x24u);
    r0 = _cfg_rd16s((r12 + 0x62u));
    r3 = 0x1eu;
    if (Z) { r10 = 0x0u; }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    r2 = _cfg_rd16((r0 + 0xd4u));
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = (~(0x0u));
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x40u), r1);
    _cfg_wr32((sp + 0x3cu), r9);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x2cu);
    lr = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0x14u), r11);
    _cfg_wr32((sp + 0x18u), r11);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x34u);
    r3 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd16s((r0 + 0xeau));
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r12;
    r1 = r4;
    r0 = 0xau;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r2 = 0x1000185u;
    r3 = 0x0u;
    r1 = r4;
    r0 = 0xau;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr32((sp + 0x8u), r11);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d02ac; }
    r7 = 0x1u;
    r0 = (~(0x0u));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x20u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = (sp) + (0x8u);
    _cfg_wr32(sp, r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x10u);
    r3 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = r4;
    r2 = _cfg_rd32((r4 + 0x24u));
    r0 = 0x1eu;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x10001c5u;
    r3 = 0x0u;
    r1 = r4;
    r0 = 0x1eu;
    _cfg_wr32((sp + 0x8u), r11);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003d02ac:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d0354; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_003d030c; }
    r1 = 0x3cu;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = 0xau;
    r1 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x46u;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_00227df4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d0378;
L_003d030c:;
    r1 = 0x1eu;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = 0xau;
    r1 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x28u;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_00227df4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d0378;
L_003d0354:;
    r0 = 0x1eu;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0xau;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_00229888(r0, r1, r2, r3);
L_003d0378:;
    sp = (sp) + (0x64u);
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
// DECOMP_FUNC(0x003d0590, 148)
extern "C" u32 __h18_lift_003d0590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d0590");
extern "C" u32 __h18_lift_003d0590(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r8 = 0x0u;
    r6 = r0;
    r4 = r8;
L_003d05a8:;
    r5 = (r6) + ((r4 << 3u));
    r0 = _cfg_rd32((r5 + 0x5a8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003d05c4; }
    r1 = _cfg_rd32((r5 + 0x5acu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d0610; }
L_003d05c4:;
    r1 = _cfg_rd32(r7);
    r2 = (r0) + ((r0 << 4u));
    r0 = (r2) + ((r0 << 6u));
    r1 = (r1) + (0x1fc0u);
    r1 = _cfg_rd32(r1);
    r0 = (r1) + ((r0 << 3u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003d0610; }
    r2 = _cfg_rd16s((r0 + 0x8u));
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d0610; }
    r0 = _cfg_rd32((r5 + 0x5acu));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { r8 = r0; }
L_003d0610:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003d05a8; }
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d0624, 748)
extern "C" u32 __h18_lift_003d0624(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003d0624");
extern "C" u32 __h18_lift_003d0624(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x54u);
    r5 = r2;
    r7 = r1;
    r1 = (sp) + (0x88u);
    r8 = 0x0u;
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r11 = (~(0x0u));
    r0 = _cfg_rd16s((r4 + 0x62u));
    r0 = __h18_call_00228140(r0, r1, r2, r3);
    r3 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x100u);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_003d06b4; }
    r0 = _cfg_rd16s((r4 + 0x62u));
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    r1 = _cfg_rd16((r0 + 0xd4u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003d06b4; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r5 = (r1) - (0x1u);
    if (!Z) { goto L_003d0698; }
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { r11 = _cfg_rd16((r0 + 0xd6u)); }
L_003d0698:;
    r2 = _cfg_rd16s((r6 + 0x6eu));
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_0023c274(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_00227eac(r0, r1, r2, r3);
L_003d06b4:;
    r2 = _cfg_rd16s((r4 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r3 = (0x0u) - (r5);
    r1 = r7;
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r4 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r1 = r7;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d070c; }
    r0 = _cfg_rd32(r6);
    r8 = 0x1u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003d070c; }
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0xdu; }
    if (Z) { _cfg_wr32((r0 + 0x88u), r1); }
L_003d070c:;
    r0 = _cfg_rd32(r6);
    r6 = (~(0x0u));
    r9 = r6;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = _cfg_rd32((sp + 0x54u));
    r10 = r6;
    if (Z) { r6 = 0x0u; }
    if (Z) { r9 = 0xbu; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r4 + 0x62u));
    r1 = 0x1u;
    lr = (sp) + (0x28u);
    r2 = 0x1eu;
    r0 = (r0) + ((r0 << 2u));
    if (Z) { r10 = 0x0u; }
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    r12 = (~(0x0u));
    r3 = _cfg_rd16((r0 + 0xd4u));
    r0 = 0x0u;
    { u32 _a = (sp + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x44u), r1);
    _cfg_wr32((sp + 0x50u), r1);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (sp) + (0x30u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r10);
    }
    r2 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x14u), r0);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = r4;
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x3cu);
    r1 = r7;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd16s((r0 + 0xb6u));
    _cfg_wr32((sp + 0xcu), r3);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x60u));
    _cfg_wr32((sp + 0x4u), r12);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r12);
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r0 = 0x0u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = 0x1000185u;
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = r7;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d0830; }
    r0 = 0x0u;
    r1 = (~(0x0u));
    r5 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r11);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = r0;
    r0 = _cfg_rd32((sp + 0x60u));
    r2 = r4;
    r1 = r7;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
L_003d0830:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d08e0; }
    r0 = _cfg_rd32((r7 + 0x24u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_003d0898; }
    r1 = 0x3cu;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r3 = _cfg_rd32((sp + 0x60u));
    r1 = r7;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r7 + 0x24u));
    r1 = r7;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x60u));
    r3 = (r0) + (0x3cu);
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_00227df4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d0900;
L_003d0898:;
    r0 = 0x1eu;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd16s((r4 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r3 = _cfg_rd32((sp + 0x60u));
    r1 = r7;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = r7;
    _cfg_wr32(sp, r0);
    r3 = (r0) + (0x1eu);
    r2 = _cfg_rd16s((r4 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = __h18_call_00227df4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d0900;
L_003d08e0:;
    r0 = 0x1eu;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd16s((r4 + 0x62u));
    r0 = _cfg_rd32((sp + 0x54u));
    r3 = _cfg_rd32((sp + 0x60u));
    r1 = r7;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
L_003d0900:;
    sp = (sp) + (0x64u);
    r0 = r8;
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
// DECOMP_FUNC(0x003d0cf4, 292)
extern "C" u32 __h18_lift_003d0cf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d0cf4");
extern "C" u32 __h18_lift_003d0cf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r6 = r3;
    r2 = r3;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d0d38; }
    r0 = _cfg_rd32(r5);
    r1 = r7;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003d0d40; }
    r0 = __h18_call_0023de18(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d0d40; }
L_003d0d38:;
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
L_003d0d40:;
    r0 = (r6) + ((r6 << 2u));
    r0 = (r0) + ((r6 << 6u));
    r8 = 0x0u;
    r10 = 0x60u;
    r4 = r8;
    r11 = 0x4u;
    r9 = (r10) + ((r0 << 2u));
L_003d0d5c:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 2u));
    r6 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (!Z) { (void)_cfg_sub_f(r4, r7, N, Z, C, V); }
    if (Z) { goto L_003d0e00; }
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_00227dc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003d0e00; }
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (0x1c0u), N, Z);
    if (!Z) { goto L_003d0e00; }
    r0 = r4;
    r0 = __h18_call_003bf08c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003d0e00; }
    r12 = _cfg_rd32(r5);
    r1 = 0x1e98u;
    r2 = (r10) + ((r6 << 2u));
    r1 = _cfg_rd32((r1 + r12));
    r2 = _cfg_rd16s((r1 + r2));
    r3 = _cfg_rd16s((r1 + r9));
    _cfg_wr32(sp, r0);
    r1 = r11;
    r0 = r12;
    r0 = __h18_call_0023c2b0(r0, r1, r2, r3);
    r8 = 0x1u;
L_003d0e00:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d0d5c; }
    r0 = r8;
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
// DECOMP_FUNC(0x003d11f8, 212)
extern "C" u32 __h18_lift_003d11f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d11f8");
extern "C" u32 __h18_lift_003d11f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r3 = r0;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    r4 = 0x1u;
    if (Z) { goto L_003d1268; }
    r1 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    r1 = (r1) + (0x1fc0u);
    if (Z) { r3 = 0x32u; }
    r1 = _cfg_rd32(r1);
    if (!Z) { r3 = 0x6du; }
    if (Z) { r1 = (r1) + (0xa20u); }
    if (Z) { goto L_003d12a8; }
L_003d123c:;
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (Z) { goto L_003d1254; }
    _cfg_logic_f((r12) & (0x20u), N, Z);
    if (Z) { r12 = (r0) + (r2); }
    if (Z) { _cfg_wr8((r12 + 0x38u), r4); }
L_003d1254:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x288u);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003d123c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d1268:;
    r1 = _cfg_rd32(r3);
    r2 = 0x0u;
    r3 = 0x6du;
    r1 = (r1) + (0x1fc0u);
    r1 = _cfg_rd32(r1);
L_003d127c:;
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_003d1294; }
    _cfg_logic_f((r12) & (0x40u), N, Z);
    if (Z) { r12 = (r0) + (r2); }
    if (Z) { _cfg_wr8((r12 + 0x38u), r4); }
L_003d1294:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x288u);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003d127c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d12a8:;
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x288u);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r12 = (r0) + (r2); }
    r2 = (r2) + (0x1u);
    if (!Z) { _cfg_wr8((r12 + 0x3cu), r4); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003d12a8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d15b4, 76)
extern "C" u32 __h18_lift_003d15b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d15b4");
extern "C" u32 __h18_lift_003d15b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r2 = r0;
    r1 = (r2) + (0x400u);
    r2 = (r2) + (0x400u);
    r0 = 0x0u;
    r3 = 0x85u;
    r1 = (r1) + (0x1a8u);
    r2 = (r2) + (0x1acu);
L_003d15d8:;
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N == V) { r12 = _cfg_rd32(r2); }
    r2 = (r2) + (0x8u);
    if (N == V) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = (r0) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003d15d8; }
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d30cc, 732)
extern "C" u32 __h18_lift_003d30cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d30cc");
extern "C" u32 __h18_lift_003d30cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x84u));
    r0 = r5;
    r0 = __h18_call_00256bec(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_00227c48(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x28u));
    r8 = 0x434278u;
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    r0 = 0x439ca8u;
    r1 = _cfg_rd16((r1 + 0xfau));
    if (Z) { r6 = 0x32u; }
    if (!Z) { r6 = 0x0u; }
    _cfg_logic_f((r1) & (0x80u), N, Z);
    r9 = 0x1u;
    r7 = 0x1eu;
    r10 = 0x1bu;
    if (Z) { goto L_003d3160; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x30u), N, Z);
    if (!Z) { goto L_003d3150; }
    r3 = 0x0u;
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = _cfg_rd32(r0);
    r2 = r3;
    r0 = __h18_call_00227ca8(r0, r1, r2, r3);
L_003d3150:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x1u;
    r0 = 0xbu;
    goto L_003d3198;
L_003d3160:;
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (Z) { goto L_003d31a0; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x30u), N, Z);
    if (!Z) { goto L_003d318c; }
    r3 = 0x0u;
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = _cfg_rd32(r0);
    r2 = r3;
    r0 = __h18_call_00227ca8(r0, r1, r2, r3);
L_003d318c:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x1u;
    r0 = 0xcu;
L_003d3198:;
    r0 = __h18_call_0022a76c(r0, r1, r2, r3);
    goto L_003d31f8;
L_003d31a0:;
    r2 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd32(r2);
    _cfg_logic_f((r2) & (0x60000u), N, Z);
    if (Z) { goto L_003d3264; }
    _cfg_logic_f((r2) & (0x30u), N, Z);
    if (!Z) { goto L_003d31cc; }
    r3 = 0x0u;
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = _cfg_rd32(r0);
    r2 = r3;
    r0 = __h18_call_00227ca8(r0, r1, r2, r3);
L_003d31cc:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x15u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x20000u), N, Z);
    if (Z) { goto L_003d3250; }
    r2 = 0x1u;
    r0 = 0xdu;
    r0 = __h18_call_0022a76c(r0, r1, r2, r3);
L_003d31f8:;
    _cfg_wr32(sp, r9);
    r3 = _cfg_rd32((r4 + 0x24u));
    r2 = 0x0u;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x0u;
    r1 = r4;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r5;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x3c7u;
    r2 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r1);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r10);
    goto L_003d3320;
L_003d3250:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r2 = 0x1u;
    if (!Z) { r0 = 0xfu; }
    if (Z) { r0 = 0xeu; }
    goto L_003d3198;
L_003d3264:;
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_003d3388; }
    r0 = 0x63u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r2 = 0x44a0u;
    r2 = _cfg_rd32((r2 + r1));
    _cfg_logic_f((r2) & (0x40000u), N, Z);
    if (!Z) { goto L_003d3304; }
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N == V) { goto L_003d3304; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_003c06ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x30u), N, Z);
    if (Z) { goto L_003d32e4; }
    r0 = _cfg_rd32(r5);
    r1 = 0x49c8u;
    r2 = 0x3c7u;
    r3 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32((r1 + r0));
    r0 = _cfg_rd32((r0 + 0x84u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    r0 = (r0) * (r2);
    if (!Z) { r1 = 0x3u; }
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    goto L_003d3320;
L_003d32e4:;
    r1 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r2 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x84u));
    r0 = (r1) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r9);
    goto L_003d3320;
L_003d3304:;
    r0 = _cfg_rd32((r1 + 0x84u));
    r2 = 0x3c7u;
    r3 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x11u;
    r0 = (r0) * (r2);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
L_003d3320:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x60000u), N, Z);
    if (Z) { goto L_003d3388; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x15u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x15u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d3388; }
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32((r2 + 0x4u));
    r1 = (r1) & ~(0x20000u);
    _cfg_wr32(r2, r1);
    r2 = (r1) & ~(0x40000u);
    r1 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32(r1, r2);
L_003d3388:;
    sp = (sp) + (0x8u);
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
// DECOMP_FUNC(0x003d64cc, 324)
extern "C" u32 __h18_lift_003d64cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d64cc");
extern "C" u32 __h18_lift_003d64cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = r1;
    r1 = _cfg_rd32((r0 + 0x638u));
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = (r4) + (0x400u);
    s[1] = _cfg_rd32((r0 + 0x1ecu));
    s[2] = _cfg_rd32((r0 + 0x230u));
    r2 = (r2) + (0x1c4u);
    r1 = (r4) + (0x400u);
    s[10] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[5] = _cfg_rd32(r2);
    s[4] = _cfg_rd32((r2 + 0x4u));
    r3 = (r4) + (0x400u);
    r1 = (r1) + (0x208u);
    s[1] = _cfg_rd32((r2 + 0x8u));
    r3 = (r3) + (0x20cu);
    s[6] = _cfg_rd32(r1);
    r2 = (r4) + (0x5f0u);
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[6]));
    r3 = (r4) + (0x400u);
    s[9] = _cfg_rd32(r2);
    s[5] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    r3 = (r3) + (0x1acu);
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x1f4u);
    s[4] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    { u32 _b = r2;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r3);
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r3 + 0x8u));
    r3 = (r0) + (0x1dcu);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[9]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[8]));
    { u32 _b = r3;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    s[9] = _cfg_rd32(_b + 8u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[11] = _cfg_rd32((r0 + 0x228u));
    s[13] = _cfg_rd32((r0 + 0x220u));
    s[12] = _cfg_rd32((r0 + 0x224u));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[11]));
    s[11] = _cfg_rd32((r0 + 0x230u));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[13]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[12]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r4 = (r4) + (0x5f0u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x1a8u), s[10]);
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    { u32 _b = r1;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[9]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[10]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[11]));
    _cfg_wr32((r0 + 0x180u), s[6]);
    _cfg_wr32((r0 + 0x184u), s[5]);
    _cfg_wr32((r0 + 0x188u), s[4]);
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    _cfg_wr32((r0 + 0x168u), s[3]);
    _cfg_wr32((r0 + 0x16cu), s[2]);
    _cfg_wr32((r0 + 0x170u), s[1]);
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[13]));
    _cfg_wr32((r0 + 0x198u), s[1]);
    s[1] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[12]));
    _cfg_wr32((r0 + 0x19cu), s[1]);
    s[1] = _cfg_rd32((r0 + 0x228u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x1a0u), s[0]);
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
// DECOMP_FUNC(0x003d6838, 56)
extern "C" u32 __h18_lift_003d6838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003d6838");
extern "C" u32 __h18_lift_003d6838(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x730u);
    r0 = _cfg_rd32((r0 + 0x730u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d686c; }
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r5 + 0x734u), r0);
L_003d686c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d6a48, 284)
extern "C" u32 __h18_lift_003d6a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6a48");
extern "C" u32 __h18_lift_003d6a48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x400u);
    r6 = (r4) + (0x400u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = (r0) + (0x344u);
    r6 = (r6) + (0x338u);
    s[4] = _cfg_rd32(r0);
    s[5] = _cfg_rd32(r6);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32((r6 + 0x8u));
    s[16] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r7 = (r4) + (0x750u);
    r5 = (r4) + (0x400u);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x354u);
    r0 = _cfg_rd32((r4 + 0x758u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = (r4) + (0x400u);
    s[1] = _cfg_rd32((r0 + 0x338u));
    r2 = (r4) + (0x770u);
    r1 = (r1) + (0x364u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x338u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x33cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x33cu), s[1]);
    s[1] = _cfg_rd32((r0 + 0x340u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[18]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x340u), s[1]);
    s[3] = _cfg_rd32(r2);
    s[4] = _cfg_rd32(r1);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r0 + 0x364u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[6] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x364u), s[4]);
    s[3] = _cfg_rd32((r0 + 0x368u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x368u), s[3]);
    s[2] = _cfg_rd32((r0 + 0x36cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x36cu), s[2]);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r2 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d6b5c; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x344u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x770u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r4 + 0x634u));
    r1 = (r1) & ~(0x800000u);
    _cfg_wr32((r4 + 0x634u), r1);
L_003d6b5c:;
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
// DECOMP_FUNC(0x003d6b64, 528)
extern "C" u32 __h18_lift_003d6b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6b64");
extern "C" u32 __h18_lift_003d6b64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r4) + (0x400u);
    r9 = (r4) + (0x400u);
    r0 = 0x4342c8u;
    r9 = (r9) + (0x3e8u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r7 = (r7) + (0x1c4u);
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d6c10; }
    r8 = (r4) + (0x400u);
    r6 = (r4) + (0x800u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r8 = (r8) + (0x18cu);
    r5 = (r4) + (0x800u);
    r6 = (r6) + (0x18u);
    if (Z) { goto L_003d6c88; }
    { u32 _b = r6;
    s[5] = _cfg_rd32(_b + 0u);
    r6 = _b + 4u;
    }
    s[2] = _cfg_rd32(r8);
    s[1] = _cfg_rd32((r8 + 0x4u));
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    { u32 _b = r6;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x844u));
    r4 = (r4) + (0x800u);
    r4 = (r4) + (0x3cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    { u32 _b = r7;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[18] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[17] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[0]));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x20u), s[0]);
    r5 = (r5) + (0x18u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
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
L_003d6c10:;
    r0 = 0x493548u;
    s[4] = _cfg_rd32(r7);
    s[2] = _cfg_rd32((r7 + 0x4u));
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[5] = _cfg_rd32(r0);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[18] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x3cu);
    r0 = _cfg_rd32((r4 + 0x844u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    r4 = (r4) + (0x5f0u);
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r9, s[1]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r9 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x8u), s[0]);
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
L_003d6c88:;
    r10 = 0x49353cu;
    { u32 _b = r10;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x3cu);
    r0 = _cfg_rd32((r4 + 0x844u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r6) + (0x4u);
    s[2] = _cfg_rd32(r8);
    s[6] = _cfg_rd32(r6);
    s[1] = _cfg_rd32((r8 + 0x4u));
    s[3] = _cfg_rd32((r8 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x18u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    { u32 _b = r7;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x18u), s[2]);
    _cfg_wr32((r5 + 0x1cu), s[1]);
    _cfg_wr32((r5 + 0x20u), s[3]);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r10) - (0xcu);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r4) + (0x5f0u);
    s[1] = _cfg_rd32(r10);
    s[2] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32(r9, s[1]);
    s[1] = _cfg_rd32((r10 + 0x4u));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r9 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r10 + 0x8u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x400u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r9 + 0x8u), s[1]);
    s[3] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r0 + 0x1ccu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x2d4u), s[0]);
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
// DECOMP_FUNC(0x003d9a94, 56)
extern "C" u32 __h18_lift_003d9a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d9a94");
extern "C" u32 __h18_lift_003d9a94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r5 + 0x214u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d9ac4; }
    r0 = 0x439ad4u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d9ac4; }
    r0 = r4;
    r0 = __h18_call_00273610(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x214u), r4);
L_003d9ac4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d9acc, 64)
extern "C" u32 __h18_lift_003d9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9acc");
extern "C" u32 __h18_lift_003d9acc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003d9b00; }
    r5 = 0x435d00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r5);
    r0 = r4;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003d9b04; }
L_003d9b00:;
    r0 = 0x0u;
L_003d9b04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003d9d24, 168)
extern "C" u32 __h18_lift_003d9d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d9d24");
extern "C" u32 __h18_lift_003d9d24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
L_003d9d2c:;
    r3 = (r2) + ((r2 << 2u));
    r3 = (r0) + ((r3 << 3u));
    r4 = (r3) + (0x190u);
    r3 = _cfg_rd32((r3 + 0x1acu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_003d9d6c; }
    r3 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9d6c; }
    r0 = r3;
    r0 = __h18_call_0034afec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9dc8; }
    goto L_003d9dc4;
L_003d9d6c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9d2c; }
    r2 = 0x0u;
L_003d9d7c:;
    r3 = (r0) + ((r2 << 4u));
    r4 = (r3) + (0x960u);
    r3 = _cfg_rd32((r3 + 0x964u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_003d9db8; }
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9db8; }
    r0 = r3;
    r0 = __h18_call_0034afec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9dc8; }
    goto L_003d9dc4;
L_003d9db8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d9d7c; }
L_003d9dc4:;
    r0 = 0x1u;
L_003d9dc8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003da0b4, 44)
extern "C" u32 __h18_lift_003da0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003da0b4");
extern "C" u32 __h18_lift_003da0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r4 + 0x28u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003da0dc; }
    r0 = __h18_call_00221b18(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) & ~(0x4u);
    r0 = (r0) | (0x8u);
    _cfg_wr32((r4 + 0x28u), r0);
L_003da0dc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003da0e0, 160)
extern "C" u32 __h18_lift_003da0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003da0e0");
extern "C" u32 __h18_lift_003da0e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r4 = r0;
    r0 = __h18_call_00227220(r0, r1, r2, r3);
    r4 = (r4) + (0x3000u);
    r0 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr16((r4 + 0x3cu), r5);
    _cfg_wr16((r4 + 0x3eu), r6);
    r0 = (r0) | (0x4000u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = r0;
    r2 = r6;
    r1 = r5;
    r0 = __h18_call_00337dd4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { r0 = 0xdu; }
    if (Z) { _cfg_wr8((r4 + 0x40u), r0); }
    if (Z) { goto L_003da17c; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x40u), r0);
    r1 = _cfg_rd16s((r5 + 0x4u));
    r0 = r7;
    _cfg_wr16((r4 + 0x3au), r1);
    r0 = __h18_call_003385d8(r0, r1, r2, r3);
    r1 = (r4) + (0x50u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd8((r5 + 0x8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003da164; }
    r0 = __h18_call_00249f34(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x58u), r0);
L_003da164:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003da17c; }
    r0 = __h18_call_00249f34(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r0);
L_003da17c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003da1a0, 156)
extern "C" u32 __h18_lift_003da1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003da1a0");
extern "C" u32 __h18_lift_003da1a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x1c00u);
    r2 = 0x0u;
    r3 = (r3) + (0xf8u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
L_003da1b0:;
    r12 = (r2) + ((r2 << 2u));
    r12 = (r0) + ((r12 << 3u));
    r4 = (r12) + (0x190u);
    r12 = _cfg_rd32((r12 + 0x1acu));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003da1e8; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003da1e4; }
    r0 = _cfg_rd32(r3);
    r1 = _cfg_rd32(r4);
    r0 = __h18_call_0034a218(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r0);
L_003da1e4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003da1e8:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003da1b0; }
    r2 = 0x0u;
L_003da1f8:;
    r12 = (r0) + ((r2 << 4u));
    r4 = (r12) + (0x960u);
    r12 = _cfg_rd32((r12 + 0x964u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003da22c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003da1e4; }
    r0 = _cfg_rd32(r3);
    r1 = _cfg_rd32(r4);
    r0 = __h18_call_0034a218(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003da22c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003da1f8; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003daa74, 72)
extern "C" u32 __h18_lift_003daa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003daa74");
extern "C" u32 __h18_lift_003daa74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r4;
    r8 = (~(0x0u));
L_003daa88:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r6) + ((r0 << 4u));
    r5 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    _cfg_wr32((r5 + 0x39cu), r7);
    r0 = (r0) + (0x3a0u);
    _cfg_wr32((r5 + 0x398u), r8);
    r0 = __h18_call_00241e88(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    _cfg_wr32((r5 + 0x3c4u), r7);
    if (N != V) { goto L_003daa88; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003daabc, 668)
extern "C" u32 __h18_lift_003daabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003daabc");
extern "C" u32 __h18_lift_003daabc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c00u);
    r10 = 0x0u;
    r0 = (r0) + (0xfcu);
    r9 = r10;
    r11 = 0xffu;
    _cfg_wr32(r0, r10);
L_003daadc:;
    r0 = ((r9 << 3u)) - (r9);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r8 = (r4) + ((r0 << 2u));
    r5 = (r8) + (0x1d00u);
    r0 = (r8) + (0x1c00u);
    r0 = (r0) + (0x108u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dab14; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dab14:;
    r6 = (r8) + (0x1000u);
    r6 = (r6) + (0xf30u);
    r0 = (r8) + (0x1c00u);
    _cfg_wr8((r5 + 0x88u), r10);
    r1 = 0x80u;
    r0 = (r0) + (0x338u);
    _cfg_wr8(r6, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dab48; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r10);
L_003dab48:;
    r7 = (r8) + (0x2000u);
    r7 = (r7) + (0x160u);
    r0 = (r8) + (0x2000u);
    _cfg_wr8((r6 + 0x88u), r10);
    r1 = 0x80u;
    r0 = (r0) + (0x168u);
    _cfg_wr8(r7, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dab7c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x4u), r10);
L_003dab7c:;
    r8 = (r8) + (0x2000u);
    r8 = (r8) + (0x390u);
    _cfg_wr8((r7 + 0x88u), r10);
    r1 = 0x80u;
    r0 = (r8) + (0x8u);
    _cfg_wr8(r8, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dabac; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r10);
L_003dabac:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, 0x4u, N, Z, C, V);
    _cfg_wr8((r8 + 0x88u), r10);
    if (N != V) { goto L_003daadc; }
    r6 = 0x0u;
L_003dabc0:;
    r1 = 0x80u;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r4) + ((r0 << 2u));
    r5 = (r5) + (0x2800u);
    r5 = (r5) + (0x3c4u);
    r0 = (r5) + (0x8u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dabf8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dabf8:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    _cfg_wr8((r5 + 0x88u), r10);
    if (N != V) { goto L_003dabc0; }
    r6 = 0x0u;
L_003dac0c:;
    r1 = 0x80u;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r4) + ((r0 << 2u));
    r5 = (r5) + (0x2c00u);
    r5 = (r5) + (0xdcu);
    r0 = (r5) + (0x8u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dac44; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dac44:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x5u, N, Z, C, V);
    _cfg_wr8((r5 + 0x88u), r10);
    if (N != V) { goto L_003dac0c; }
    r6 = 0x0u;
L_003dac58:;
    r1 = 0x80u;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r4) + ((r0 << 2u));
    r5 = (r5) + (0x3000u);
    r5 = (r5) + (0x70u);
    r0 = (r5) + (0x8u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dac90; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dac90:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    _cfg_wr8((r5 + 0x88u), r10);
    if (N != V) { goto L_003dac58; }
    r5 = (r4) + (0x2c00u);
    r5 = (r5) + (0x39cu);
    r0 = (r4) + (0x2c00u);
    r1 = 0x80u;
    r0 = (r0) + (0x3a4u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dacd0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dacd0:;
    _cfg_wr8((r5 + 0x88u), r10);
    r5 = (r4) + (0x3000u);
    r5 = (r5) + (0x218u);
    r0 = (r4) + (0x3000u);
    r1 = 0x80u;
    r0 = (r0) + (0x220u);
    _cfg_wr8(r5, r11);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dad04; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
L_003dad04:;
    r2 = 0x25c0u;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x88u), r10);
    r1 = r0;
    _cfg_wr8((r2 + r4), r11);
L_003dad18:;
    r2 = ((r0 << 3u)) - (r0);
    r0 = (r0) + (0x1u);
    r2 = (r2) + ((r2 << 2u));
    r3 = ((r0 << 3u)) - (r0);
    r2 = (r4) + ((r2 << 2u));
    r3 = (r3) + ((r3 << 2u));
    r2 = (r2) + (0x25c0u);
    r3 = (r4) + ((r3 << 2u));
    r3 = (r3) + (0x25c0u);
    r1 = (r1) + (0x2u);
    _cfg_wr8(r2, r11);
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r3, r11);
    if (N != V) { goto L_003dad18; }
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
// DECOMP_FUNC(0x003db198, 340)
extern "C" u32 __h18_lift_003db198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db198");
extern "C" u32 __h18_lift_003db198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[680];
    _cfg_zero_sp(sp_buf, 680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 680));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x224u);
    r5 = r0;
    r6 = 0x0u;
L_003db1a8:;
    r0 = (r6) + ((r6 << 2u));
    r0 = (r5) + ((r0 << 3u));
    r7 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r1 = _cfg_rd32((r7 + 0x4u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_003db2d4; }
L_003db1c8:;
    r3 = (r0) + ((r0 << 1u));
    r2 = (r5) + ((r3 << 4u));
    r2 = (r2) + (0x1000u);
    r12 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003db1f4; }
    r2 = _cfg_rd32((r2 + 0x3c4u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003db1f4; }
    r0 = 0x0u;
    goto L_003db20c;
L_003db1f4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db1c8; }
    sp = (sp) + (0x224u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003db20c:;
    r2 = (r0) + ((r0 << 1u));
    r4 = (r5) + ((r2 << 4u));
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x398u);
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003db2c8; }
    s[0] = _cfg_rd32((r7 + 0xcu));
    r1 = (sp) + (0x214u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0023abd4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r2 = (sp) + (0x214u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023af8c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r7 + 0xcu));
    r1 = (sp) + (0x208u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0023adc4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x208u));
    s[1] = _cfg_rd32((r7 + 0x10u));
    r2 = (sp) + (0x208u);
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x208u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x14u));
    s[0] = _cfg_rd32((sp + 0x20cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x20cu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x18u));
    s[0] = _cfg_rd32((sp + 0x210u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x210u), s[0]);
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = sp;
    r0 = __h18_call_00310914(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r2 = sp;
    r1 = (r4) + (0x8u);
    r0 = __h18_call_00323804(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003db2d4;
L_003db2c8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db20c; }
L_003db2d4:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db1a8; }
    sp = (sp) + (0x224u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003db2ec, 308)
extern "C" u32 __h18_lift_003db2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db2ec");
extern "C" u32 __h18_lift_003db2ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (!Z) { goto L_003db35c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = r0;
    r1 = r6;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r6 + 0x62u));
    if (N != V) { r5 = 0x0u; }
    r0 = r7;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = (r0) + ((r5 << 2u));
    r5 = _cfg_rd16((r0 + 0x2u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = 0x0u;
L_003db338:;
    r3 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r3 << 4u));
    r2 = (r2) + (0x1000u);
    r12 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003db364; }
    r2 = _cfg_rd32((r2 + 0x3c4u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003db364; }
L_003db35c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003db364:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db338; }
    r3 = 0x0u;
    r0 = r3;
L_003db378:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r2 << 4u));
    r2 = (r2) + (0x1000u);
    r2 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003db40c; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r4 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r4 + 0x39cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db3f8; }
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x3a0u);
    r6 = r0;
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r7 + 0xc4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003db3d8; }
    r2 = ((r5) & 0xFFFFu);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = r7;
    r0 = __h18_call_00337dd4(r0, r1, r2, r3);
L_003db3d8:;
    r3 = r0;
    r2 = 0x20000u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_00340d0c(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_00340ec8(r0, r1, r2, r3);
L_003db3f8:;
    r0 = _cfg_rd32((r4 + 0x3c4u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x3c4u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003db40c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db378; }
    r0 = r3;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003db420, 100)
extern "C" u32 __h18_lift_003db420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db420");
extern "C" u32 __h18_lift_003db420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    if (!Z) { (void)_cfg_sub_f(r1, 0x16u, N, Z, C, V); }
    r6 = r0;
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003db47c; }
L_003db438:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r6) + ((r0 << 3u));
    r5 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003db470; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db480; }
    r0 = _cfg_rd32((r5 + 0x24u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r5 + 0x24u), r0);
L_003db470:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db438; }
L_003db47c:;
    r0 = 0x1u;
L_003db480:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003db7a8, 64)
extern "C" u32 __h18_lift_003db7a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003db7a8");
extern "C" u32 __h18_lift_003db7a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r5 = r3;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = r6;
    r0 = __h18_call_00247214(r0, r1, r2, r3);
    r4 = (r4) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003db814, 108)
extern "C" u32 __h18_lift_003db814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db814");
extern "C" u32 __h18_lift_003db814(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x50u));
    r6 = r2;
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003db86c; }
L_003db830:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 4u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x398u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003db870; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop */
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r5) + ((r1 << 4u));
    r1 = (r1) + (0x1000u);
    _cfg_wr32((r1 + 0x398u), r6);
    r1 = (r1 + 0x398u);
    _cfg_wr32((r1 + 0x4u), r0);
L_003db86c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003db870:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003db830; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dc094, 112)
extern "C" u32 __h18_lift_003dc094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003dc094");
extern "C" u32 __h18_lift_003dc094(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
L_003dc0a0:;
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
    if (!Z) { goto L_003dc0ec; }
    r0 = (r6) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r6, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r6, r0);
L_003dc0ec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003dc0a0; }
    r0 = __h18_call_00246908(r0, r1, r2, r3);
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
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00337078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00337078"); // 0x00337078
extern "C" u32 __h18_call_00241e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241e88"); // 0x00241e88
// DECOMP_FUNC(0x003dc258, 220)
extern "C" u32 __h18_lift_003dc258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dc258");
extern "C" u32 __h18_lift_003dc258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r8 = (r0) + (0x1c00u);
    r9 = r0;
    r6 = 0x43u;
    r10 = 0x0u;
    r11 = (~(0x0u));
    r8 = (r8) + (0x298u);
L_003dc27c:;
    r1 = (r6) + ((r6 << 2u));
    r0 = _cfg_rd32(r8);
    r1 = (r1) + ((r6 << 6u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003dc324; }
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r9;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc324; }
L_003dc2b0:;
    r1 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003dc318; }
    r0 = r9;
    r0 = __h18_call_00337078(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003dc318; }
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = (r7) + ((r1 << 4u));
    r1 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r1 + 0x398u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003dc318; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r7) + ((r0 << 4u));
    r4 = (r0) + (0x1000u);
    r0 = (r0) + (0x1000u);
    _cfg_wr32((r4 + 0x39cu), r10);
    r0 = (r0) + (0x3a0u);
    _cfg_wr32((r4 + 0x398u), r11);
    r0 = __h18_call_00241e88(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3c4u), r10);
    /* nop/hint */
    goto L_003dc324;
L_003dc318:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dc2b0; }
L_003dc324:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003dc27c; }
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

// DECOMP_FUNC(0x003dc368, 96)
extern "C" u32 __h18_lift_003dc368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dc368");
extern "C" u32 __h18_lift_003dc368(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8cu);
    r5 = r0;
    r4 = 0x0u;
L_003dc378:;
    r2 = 0x8cu;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r1 = (r0) + (0x2c00u);
    r1 = (r1) + (0xdcu);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dc3b0; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc3c0; }
L_003dc3b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003dc378; }
    r0 = 0x1u;
L_003dc3c0:;
    sp = (sp) + (0x8cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dc6dc, 84)
extern "C" u32 __h18_lift_003dc6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003dc6dc");
extern "C" u32 __h18_lift_003dc6dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x2c00u);
    r4 = (r4) + (0x39cu);
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r5 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003dc720; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r4, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r4, r0);
L_003dc720:;
    /* nop/hint */
    r0 = __h18_call_00246908(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dcb50, 392)
extern "C" u32 __h18_lift_003dcb50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dcb50");
extern "C" u32 __h18_lift_003dcb50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r11 = (r0) + (0x1c00u);
    r8 = 0x0u;
    r11 = (r11) + (0x298u);
    goto L_003dccc4;
L_003dcb6c:;
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dccc4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r0) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r2 = (r8) + ((r8 << 2u));
    r1 = _cfg_rd32(r1);
    r9 = (r2) + ((r8 << 6u));
    r0 = 0x50u;
    r0 = (r0) + ((r9 << 2u));
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003dccc4; }
    r1 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r11);
    r0 = _cfg_rd32((r1 + r0));
    if (Z) { goto L_003dccac; }
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003dccc4; }
L_003dcbbc:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (Z) { goto L_003dccc4; }
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_003db108(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r6) + ((r8 << 3u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + (0x1000u);
    r4 = (r0) + ((r9 << 2u));
    r1 = _cfg_rd32((r1 + 0x34u));
    r10 = _cfg_rd16s((r4 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003dccc4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r10;
    /* nop/hint */
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dccc4; }
    r1 = 0x5cu;
    r4 = 0x0u;
    r7 = (r0) + ((r5 << 2u));
    r9 = (r1) + ((r9 << 2u));
L_003dcc50:;
    r2 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = (r6) + ((r2 << 3u));
    r5 = (r1) + (0x190u);
    r1 = _cfg_rd32((r1 + 0x194u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003dccb8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + r9));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003dccb8; }
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + ((r8 << 4u));
    r0 = (r0) + (0x960u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    goto L_003dccc4;
L_003dccac:;
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003dccc4; }
    goto L_003dcbbc;
L_003dccb8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dcc50; }
L_003dccc4:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003dcb6c; }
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
// DECOMP_FUNC(0x003dccfc, 196)
extern "C" u32 __h18_lift_003dccfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dccfc");
extern "C" u32 __h18_lift_003dccfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_003dcdb8; }
    r5 = (r7) + (0x1c00u);
    r5 = (r5) + (0xfcu);
    r6 = 0x0u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dcda8; }
    r9 = 0x435d00u;
    r4 = 0x0u;
    r8 = 0xb0u;
L_003dcd3c:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r8) + ((r1 << 1u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003dcd68; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcd78; }
L_003dcd68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dcd3c; }
    goto L_003dcda0;
L_003dcd78:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r8) + ((r1 << 1u));
    r4 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003dcda8; }
    r0 = r7;
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x10u));
    r6 = (r0) + (r1);
L_003dcda0:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003dcdb4; }
L_003dcda8:;
    r0 = r7;
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    r6 = r0;
L_003dcdb4:;
    r0 = r6;
L_003dcdb8:;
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
// DECOMP_FUNC(0x003dcdc0, 96)
extern "C" u32 __h18_lift_003dcdc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dcdc0");
extern "C" u32 __h18_lift_003dcdc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8cu);
    r5 = r0;
    r4 = 0x0u;
L_003dcdd0:;
    r2 = 0x8cu;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r1 = (r0) + (0x2800u);
    r1 = (r1) + (0x3c4u);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dce08; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dce18; }
L_003dce08:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003dcdd0; }
    r0 = 0x1u;
L_003dce18:;
    sp = (sp) + (0x8cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dce20, 64)
extern "C" u32 __h18_lift_003dce20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dce20");
extern "C" u32 __h18_lift_003dce20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x2c00u);
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x8cu);
    r2 = 0x8cu;
    r1 = (r1) + (0x39cu);
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x88u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003dce54; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dce58; }
L_003dce54:;
    r0 = 0x1u;
L_003dce58:;
    sp = (sp) + (0x8cu);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dce74, 200)
extern "C" u32 __h18_lift_003dce74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dce74");
extern "C" u32 __h18_lift_003dce74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_003dcf34; }
    r6 = (r8) + (0x1c00u);
    r6 = (r6) + (0xfcu);
    r7 = 0x0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dcf24; }
    r9 = 0x435d00u;
    r4 = 0x0u;
    r10 = 0x108u;
L_003dceb4:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r10) + ((r1 << 1u));
    r5 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003dcef0; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcf08; }
L_003dcef0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dceb4; }
L_003dcefc:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003dcf30; }
    goto L_003dcf24;
L_003dcf08:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r10) + ((r1 << 1u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd16s((r0 + 0x10u)); }
    if (!Z) { goto L_003dcefc; }
L_003dcf24:;
    r0 = r8;
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    r7 = r0;
L_003dcf30:;
    r0 = r7;
L_003dcf34:;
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
// DECOMP_FUNC(0x003ddc00, 76)
extern "C" u32 __h18_lift_003ddc00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_003ddc00");
extern "C" u32 __h18_lift_003ddc00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1cu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x4cu), r5);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ddc4c, 52)
extern "C" u32 battle_func_003ddc4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x2fu);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    return t2;
}
// DECOMP_FUNC(0x003ddc80, 148)
extern "C" u32 __h18_lift_003ddc80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_003ddc80");
extern "C" u32 __h18_lift_003ddc80(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r6 = r1;
    r7 = r3;
    r3 = r1;
    r9 = 0x434290u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    { u32 _a = (sp + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r8 = r2;
    r0 = _cfg_rd32(r9);
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x2bu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r7);
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x14u), r8);
    if (N != V) { goto L_003ddd08; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ddd08; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003ddd08; }
    r7 = r0;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = _cfg_rd32(r9);
    r3 = r6;
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x6u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x18u), r7);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x10u), r5);
L_003ddd08:;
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
// DECOMP_FUNC(0x003ddd14, 44)
extern "C" u32 battle_func_003ddd14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x3u);
    return t2;
}
// DECOMP_FUNC(0x003ddd40, 60)
extern "C" u32 battle_func_003ddd40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x24u);
    *reinterpret_cast<u32*>((t2 + 0x18u)) = static_cast<u32>(a2);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a3);
    return t2;
}
// DECOMP_FUNC(0x003dddf8, 120)
extern "C" u32 __h18_lift_003dddf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003dddf8");
extern "C" u32 __h18_lift_003dddf8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r2;
    r5 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = (sp) + (0x18u);
    r4 = _cfg_rd32((sp + 0x20u));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r2 = 0x434290u;
    r12 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dde34; }
L_003dde28:;
    r2 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003dde28; }
L_003dde34:;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = 0x0u;
    r0 = r12;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0xcu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x26u), r4);
    _cfg_wr16((r0 + 0x24u), r5);
    _cfg_wr32((r0 + 0x28u), r6);
    _cfg_wr32((r0 + 0x4cu), s[17]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003dde70, 44)
extern "C" u32 battle_func_003dde70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x30u);
    return t2;
}
// DECOMP_FUNC(0x003dde9c, 132)
extern "C" u32 __h18_lift_003dde9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003dde9c");
extern "C" u32 __h18_lift_003dde9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r2 = 0x434290u;
    r3 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r5 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ddef0; }
L_003ddec4:;
    r6 = _cfg_rd8((r2 + 0x4u));
    r12 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r6, 0xdu, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { r3 = 0x1u; }
    r2 = r12; _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_003ddec4; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003ddf14; }
L_003ddef0:;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0xdu;
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x30u), s[16]);
L_003ddf14:;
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
// DECOMP_FUNC(0x003ddf20, 60)
extern "C" u32 battle_func_003ddf20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x10u);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    *reinterpret_cast<u32*>((t2 + 0x4cu)) = static_cast<u32>(a3);
    return t2;
}
// DECOMP_FUNC(0x003ddf5c, 60)
extern "C" u32 battle_func_003ddf5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    *reinterpret_cast<u32*>((t2 + 0x18u)) = static_cast<u32>(a3);
    return t2;
}
// DECOMP_FUNC(0x003ddf98, 100)
extern "C" u32 __h18_lift_003ddf98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_003ddf98");
extern "C" u32 __h18_lift_003ddf98(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r5 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x0u;
    r4 = _cfg_rd32((sp + 0x1cu));
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ddfdc; }
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
L_003ddfdc:;
    r1 = 0x21u;
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x4cu), r6);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ddffc, 212)
extern "C" u32 __h18_lift_003ddffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddffc");
extern "C" u32 __h18_lift_003ddffc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_003de04c; }
    r1 = 0x434290u;
    r5 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de05c; }
L_003de02c:;
    r3 = _cfg_rd8((r1 + 0x4u));
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r3, 0x25u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r3, r12, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r1, r4, N, Z, C, V); }
    if (!Z) { goto L_003de054; }
L_003de04c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003de054:;
    r1 = r2; _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003de02c; }
L_003de05c:;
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
    r1 = 0x25u;
    _cfg_wr8((r5 + 0x4u), r1);
    r0 = (r6) + ((r0 << 2u));
    _cfg_wr32((r5 + 0x14u), r4);
    _cfg_wr32((r5 + 0x28u), r7);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr16((r5 + 0x24u), r0);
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
// DECOMP_FUNC(0x003de0d0, 60)
extern "C" u32 battle_func_003de0d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x2au);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a3);
    *reinterpret_cast<u32*>((t2 + 0x18u)) = static_cast<u32>(a2);
    return t2;
}
// DECOMP_FUNC(0x003de7fc, 60)
extern "C" u32 battle_func_003de7fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x2du);
    *reinterpret_cast<u32*>((t2 + 0x14u)) = static_cast<u32>(a2);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a3);
    return t2;
}
// DECOMP_FUNC(0x003deaa0, 80)
extern "C" u32 __h18_lift_003deaa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_003deaa0");
extern "C" u32 __h18_lift_003deaa0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r3 = (sp) + (0x18u);
    { u32 _b = r3;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r3 = r2;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x28u), s[18]);
    _cfg_wr32((r0 + 0x4cu), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[17]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003deaf0, 180)
extern "C" u32 __h18_lift_003deaf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003deaf0");
extern "C" u32 __h18_lift_003deaf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = _cfg_rd32((r2 + 0x50u));
    r4 = r2;
    r0 = (r0) & (0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003deb44; }
    r8 = 0x434290u;
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003deb50; }
L_003deb20:;
    r2 = _cfg_rd8((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x27u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r2, r5, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003deb48; }
    r0 = 0x0u;
L_003deb44:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003deb48:;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003deb20; }
L_003deb50:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = r0;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r0 = _cfg_rd32(r8);
    r3 = r5;
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r5 = r0;
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = r7;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r2 = 0x27u;
    r1 = r0;
    _cfg_wr8((r5 + 0x4u), r2);
    _cfg_wr32((r5 + 0x14u), r4);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = r5;
    _cfg_wr16((r5 + 0x24u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003deba4, 56)
extern "C" u32 battle_func_003deba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x1au);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    return 0x1u;
}
// DECOMP_FUNC(0x003debdc, 52)
extern "C" u32 battle_func_003debdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x20u);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    return t2;
}
// DECOMP_FUNC(0x003dec10, 148)
extern "C" u32 __h18_lift_003dec10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003dec10");
extern "C" u32 __h18_lift_003dec10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r9 = r1;
    r4 = 0x43u;
    r10 = 0x434290u;
    r11 = 0x22u;
L_003dec2c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003dec8c; }
    r0 = _cfg_rd32(r10);
    r3 = r9;
    r7 = 0xffu;
    r2 = 0x0u;
    r1 = r8;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r11);
    _cfg_wr32((r0 + 0x28u), r6);
    r0 = (r0 + 0x28u);
    _cfg_wr32((r0 + 0x24u), r7);
L_003dec8c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003dec2c; }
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
// DECOMP_FUNC(0x003deca4, 44)
extern "C" u32 battle_func_003deca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x29u);
    return t2;
}
// DECOMP_FUNC(0x003df108, 72)
extern "C" u32 __h18_lift_003df108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df108");
extern "C" u32 __h18_lift_003df108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r12 + 0x28u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { goto L_003df14c; }
    r0 = (r0) - (r3);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { r0 = r2; }
    r4 = r0;
    r0 = _cfg_rd32((r12 + 0x24u));
    r2 = (((r4 << 1u)) >= 32u ? 0u : ((r2) << (((r4 << 1u)) & 31u)));
    r1 = (r0) + ((r3 << 1u));
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r4;
L_003df14c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003df400, 112)
extern "C" u32 __h18_lift_003df400(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003df400");
extern "C" u32 __h18_lift_003df400(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r1 = _cfg_rd32(r1);
    r4 = 0x0u;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x8u), r4);
    r5 = r0;
    _cfg_wr32((sp + 0xcu), r4);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0x1cu), r4);
    r0 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003df458; }
    r0 = _cfg_rd32((r1 + 0x10u));
    r2 = 0x20u;
    r1 = (r0) + (0x4u);
    r0 = sp;
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    _cfg_wr8((sp + 0x1fu), r4);
L_003df458:;
    r2 = 0x20u;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003df5a8, 56)
extern "C" u32 __h18_lift_003df5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5a8");
extern "C" u32 __h18_lift_003df5a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003df5dc; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_003df5dc:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003df5e0, 196)
extern "C" u32 __h18_lift_003df5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5e0");
extern "C" u32 __h18_lift_003df5e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = r3;
    r9 = r1;
    r8 = r2;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003df688; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (C && !Z) { r10 = _cfg_rd32(sp); }
    r3 = 0x0u;
    if (!C || Z) { goto L_003df684; }
L_003df61c:;
    r2 = _cfg_rd32((r10 + 0x8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003df698; }
    r5 = (r8) + ((r3 << 3u));
    r6 = _cfg_rd32(r10);
    r1 = _cfg_rd8((r5 + 0x4u));
L_003df638:;
    r12 = (r6) + ((r0 << 3u));
    r4 = _cfg_rd8((r12 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_003df68c; }
    r4 = _cfg_rd32(r5);
    r11 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r4, r11, N, Z, C, V);
    if (!Z) { goto L_003df68c; }
    r4 = _cfg_rd8((r5 + 0x5u));
    r12 = _cfg_rd8((r12 + 0x5u));
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_003df68c; }
    r0 = (r6) + ((r0 << 3u));
    r1 = (r9) + ((r3 << 3u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r7, N, Z, C, V);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!C) { goto L_003df61c; }
L_003df684:;
    r0 = 0x0u;
L_003df688:;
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
L_003df68c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_003df638; }
L_003df698:;
    r0 = 0xc8813890u;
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
// DECOMP_FUNC(0x003df6a4, 100)
extern "C" u32 __h18_lift_003df6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003df6a4");
extern "C" u32 __h18_lift_003df6a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r3;
    r6 = r1;
    r8 = r0;
    r5 = _cfg_rd32((sp + 0x20u));
    r7 = r2;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r8);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003df704; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) - (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r4 = r0; }
    r0 = _cfg_rd32(r1);
    r2 = (r4 << 3u);
    r1 = (r0) + ((r5 << 3u));
    r0 = r7;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r4);
L_003df704:;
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
// DECOMP_FUNC(0x003e0860, 184)
extern "C" u32 __h18_lift_003e0860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0860");
extern "C" u32 __h18_lift_003e0860(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r5 = r1; _cfg_logic_f(r5, N, Z);
    sp = (sp) - (0x14u);
    if (Z) { r7 = _cfg_rd32((r6 + 0x210u)); }
    if (!Z) { r7 = _cfg_rd32((r6 + 0x3c0u)); }
    r9 = r2;
    r4 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e0908; }
L_003e0888:;
    r8 = (sp) + (0x8u);
    r0 = r6;
    r1 = r5;
    r2 = r4;
    r0 = __h18_call_0023963c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x20u, N, Z, C, V); }
    if (Z) { goto L_003e08e4; }
    r1 = (r0) + (0x20u);
    r0 = r8;
    r0 = __h18_call_00238e18(r0, r1, r2, r3);
L_003e08b4:;
    r1 = (sp) + (0x8u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = sp;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r9;
    r0 = __h18_call_003e0dbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003e08fc; }
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003e08e4:;
    r1 = 0x4656f1u;
    r0 = r8;
    r0 = __h18_call_0023953c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003e08b4;
L_003e08fc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003e0888; }
L_003e0908:;
    sp = (sp) + (0x14u);
    r0 = (~(0x0u));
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
// DECOMP_FUNC(0x003e0918, 120)
extern "C" u32 __h18_lift_003e0918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0918");
extern "C" u32 __h18_lift_003e0918(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = 0x0u;
    r8 = 0x1u;
    r10 = r1;
    r11 = _cfg_rd32((sp + 0x40u));
    r5 = 0xc8a10bf0u;
    r9 = 0x4656d0u;
    { u32 _a = (sp + 0x44u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
L_003e093c:;
    r12 = (sp) + (0x14u);
    r3 = r11;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r10;
    r0 = __h18_call_003590c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { goto L_003e097c; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    _cfg_wr8((r9 + 0x1u), r8);
    if (N != V) { goto L_003e093c; }
L_003e097c:;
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
// DECOMP_FUNC(0x003e0990, 124)
extern "C" u32 __h18_lift_003e0990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0990");
extern "C" u32 __h18_lift_003e0990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x4u);
    r4 = 0x0u;
    r7 = 0x1u;
    r9 = r1;
    r10 = r2;
    r6 = _cfg_rd32((sp + 0x3cu));
    r11 = _cfg_rd32((sp + 0x38u));
    r5 = 0xc8a10bf0u;
    r8 = 0x4656d0u;
L_003e09b8:;
    r2 = _cfg_rd32((sp + 0x10u));
    r3 = r11;
    r1 = r10;
    r0 = r9;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_0035912c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { goto L_003e09f8; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    _cfg_wr8((r8 + 0x1u), r7);
    if (N != V) { goto L_003e09b8; }
L_003e09f8:;
    r0 = _cfg_rd32(sp);
    sp = (sp) + (0x14u);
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
// DECOMP_FUNC(0x003e0b70, 128)
extern "C" u32 __h18_lift_003e0b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0b70");
extern "C" u32 __h18_lift_003e0b70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r6 = 0x1u;
    r8 = r1;
    r9 = r2;
    r11 = _cfg_rd32((sp + 0x28u));
    r5 = 0xc8a10bf0u;
    r7 = 0x4656d0u;
    r10 = r3;
L_003e0b94:;
    r3 = r11;
    r2 = r10;
    r1 = r9;
    r0 = r8;
    r0 = __h18_call_003596c4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (N == V) { goto L_003e0be0; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_003e0be0; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    _cfg_wr8((r7 + 0x1u), r6);
    if (N != V) { goto L_003e0b94; }
L_003e0be0:;
    r0 = _cfg_rd32(sp);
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
// DECOMP_FUNC(0x003e0bf0, 132)
extern "C" u32 __h18_lift_003e0bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0bf0");
extern "C" u32 __h18_lift_003e0bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r4 = _cfg_rd32((sp + 0x24u));
    r8 = _cfg_rd32((sp + 0x20u));
    r2 = r7;
    r1 = r6;
    r3 = r8;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00359bd0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r2 = r0;
    if (!N) { goto L_003e0c68; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003e0c68; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00238ed4(r0, r1, r2, r3);
    r1 = 0x4656d0u;
    r0 = 0x1u;
    r3 = r8;
    r2 = r7;
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = r6;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00359bd0(r0, r1, r2, r3);
L_003e0c68:;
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
// DECOMP_FUNC(0x003e0c74, 124)
extern "C" u32 __h18_lift_003e0c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0c74");
extern "C" u32 __h18_lift_003e0c74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x130u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r4 = _cfg_rd8s((r12 + r0));
    r6 = 0xc8810befu;
    r7 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (Z || (N != V)) { goto L_003e0cdc; }
L_003e0c94:;
    r5 = (r12) + ((r12 << 1u));
    r5 = (r0) + ((r5 << 2u));
    r5 = _cfg_rd32((r5 + 0x70u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_003e0cd0; }
    r12 = (r12) + ((r12 << 1u));
    r1 = 0x0u;
    r12 = (r0) + ((r12 << 2u));
    r0 = r1;
    r4 = _cfg_rd32((r12 + 0x74u));
    _cfg_wr32(r2, r4);
    r1 = _cfg_rd32((r12 + 0x78u));
    _cfg_wr32(r3, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_003e0cd0:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e0c94; }
L_003e0cdc:;
    r0 = r6;
    _cfg_wr32(r2, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e0cf0, 184)
extern "C" u32 __h18_lift_003e0cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0cf0");
extern "C" u32 __h18_lift_003e0cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r5 = r1;
    r2 = 0x70u;
    r1 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = 0x130u;
    r5 = (r5) + (0x70u);
    r8 = _cfg_rd8s((r1 + r4));
    r6 = 0x0u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e0d68; }
L_003e0d24:;
    r0 = (r6) + ((r6 << 1u));
    r7 = (r4) + ((r0 << 2u));
    r1 = (r7) + (0x70u);
    r0 = r5;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r5 = (r5) + (0x8u);
    r1 = _cfg_rd32((r7 + 0x78u));
    r2 = _cfg_rd32((r7 + 0x74u));
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x74u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r8, r6, N, Z, C, V);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r5 = (r5) + (r0);
    if (C && !Z) { goto L_003e0d24; }
L_003e0d68:;
    r1 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e0d88; }
    r2 = _cfg_rd32((r4 + 0x134u));
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    r5 = (r5) + (r0);
L_003e0d88:;
    r1 = _cfg_rd32((r4 + 0x13cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e0da0; }
    r2 = 0x20u;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_003e0da0:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e111c, 12)
extern "C" u32 __h18_lift_003e111c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e111c");
extern "C" u32 __h18_lift_003e111c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471f30u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1128, 12)
extern "C" u32 __h18_lift_003e1128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1128");
extern "C" u32 __h18_lift_003e1128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x473380u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1134, 12)
extern "C" u32 __h18_lift_003e1134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1134");
extern "C" u32 __h18_lift_003e1134(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4722d0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1140, 12)
extern "C" u32 __h18_lift_003e1140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1140");
extern "C" u32 __h18_lift_003e1140(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471f18u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e114c, 36)
extern "C" u32 __h18_lift_003e114c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e114c");
extern "C" u32 __h18_lift_003e114c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x14u));
    r2 = 0x4091f4u;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e1304, 12)
extern "C" u32 __h18_lift_003e1304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1304");
extern "C" u32 __h18_lift_003e1304(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472048u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1310, 12)
extern "C" u32 __h18_lift_003e1310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1310");
extern "C" u32 __h18_lift_003e1310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4721e0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e131c, 12)
extern "C" u32 __h18_lift_003e131c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e131c");
extern "C" u32 __h18_lift_003e131c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x473398u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1328, 12)
extern "C" u32 __h18_lift_003e1328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1328");
extern "C" u32 __h18_lift_003e1328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472288u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1334, 12)
extern "C" u32 __h18_lift_003e1334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1334");
extern "C" u32 __h18_lift_003e1334(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4722b8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1358, 12)
extern "C" u32 __h18_lift_003e1358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1358");
extern "C" u32 __h18_lift_003e1358(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e888u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1364, 12)
extern "C" u32 __h18_lift_003e1364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1364");
extern "C" u32 __h18_lift_003e1364(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472110u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1380, 12)
extern "C" u32 __h18_lift_003e1380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1380");
extern "C" u32 __h18_lift_003e1380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4721b0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1af8, 12)
extern "C" u32 __h18_lift_003e1af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1af8");
extern "C" u32 __h18_lift_003e1af8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471fe0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2ba0, 388)
extern "C" u32 __h18_lift_003e2ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e2ba0");
extern "C" u32 __h18_lift_003e2ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + ((r2 << 2u));
    r7 = r1;
    r1 = 0x2c0u;
    r8 = (r1) - (0xfu);
    r5 = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0x1cu);
    r4 = 0x0u;
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x18u));
    if (!Z) { r1 = 0x290u; }
    if (!Z) { r8 = (r1) - (0xfu); }
    r6 = (r0) + (r5);
    r0 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003e2d1c; }
    r0 = ((r1) & 0xFFFFu);
    r9 = (r0) | (0x80000000u);
    r11 = 0x0u;
    r10 = 0x1u;
    r9 = (r9) | (0x300000u);
L_003e2bf8:;
    r0 = (r4) + ((r4 << 2u));
    r1 = (r6) + ((r0 << 2u));
    r0 = (r1) + (0x4u);
    r2 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e2d0c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e2c24; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003e2d0c; }
    goto L_003e2c6c;
L_003e2c24:;
    r0 = _cfg_rd32(r0);
    r2 = 0x8u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16((r1 + 0x2u));
    r1 = sp;
    r0 = (r0) + (r8);
    r0 = ((r0) & 0xFFFFu);
    r0 = (r0) | (0xf0000u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r7) + (0x4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = (r0) + (0x8u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (C && !Z) { goto L_003e2d08; }
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4u));
    r1 = (r1) + (0x8u);
    goto L_003e2d00;
L_003e2c6c:;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    _cfg_wr32((sp + 0x8u), r11);
    _cfg_wr32((sp + 0xcu), r11);
    _cfg_wr32((sp + 0x10u), r11);
    _cfg_wr32((sp + 0x14u), r11);
    r1 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr32(sp, r1);
    r1 = (r9) | (0xf0000u);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2 << 8u);
    r2 = (r2 >> 24u);
    r1 = (r2) | ((r1 << 8u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1 << 16u);
    r2 = (r2 >> 8u);
    r1 = ((r2) & 0xFFFFu) | ((r1) & 0xFFFF0000u);
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x18u;
    r1 = (r1) & ~(0xff000000u);
    r0 = (r1) | ((r0 << 24u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r7) + (0x4u);
    r1 = sp;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = (r0) + (0x18u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (C && !Z) { goto L_003e2d08; }
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4u));
    r1 = (r1) + (0x18u);
L_003e2d00:;
    _cfg_wr32((r7 + 0x4u), r1);
    goto L_003e2d0c;
L_003e2d08:;
    _cfg_wr8((r7 + 0xcu), r10);
L_003e2d0c:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_003e2bf8; }
L_003e2d1c:;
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
