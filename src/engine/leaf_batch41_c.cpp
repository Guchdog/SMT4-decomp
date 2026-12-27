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

extern "C" u32 __h18_call_00296de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_00296de0"); // 0x00296de0
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0"); // 0x002bd1b0
extern "C" u32 __h18_call_0024f060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f060"); // 0x0024f060
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_00153918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153918"); // 0x00153918

extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002a32bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a32bc"); // 0x002a32bc
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002a31a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a31a8"); // 0x002a31a8
extern "C" u32 __h18_call_002a30a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a30a8"); // 0x002a30a8
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808
extern "C" u32 __h18_call_0015b33c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b33c"); // 0x0015b33c
extern "C" u32 __h18_call_0015aa90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015aa90"); // 0x0015aa90
extern "C" u32 __h18_call_0015b1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b1a4"); // 0x0015b1a4
extern "C" u32 __h18_call_0015a7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015a7c0"); // 0x0015a7c0
extern "C" u32 __h18_call_0015a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a620"); // 0x0015a620
extern "C" u32 __h18_call_0021c598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_StatusEffectCalc"); // 0x0021c598
extern "C" u32 __h18_call_002526fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002526fc"); // 0x002526fc
extern "C" u32 __h18_call_0035ecb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ecb8"); // 0x0035ecb8
extern "C" u32 __h18_call_0035ec98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ec98"); // 0x0035ec98
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0035c23c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c23c"); // 0x0035c23c
extern "C" u32 __h18_call_0035c64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c64c"); // 0x0035c64c
extern "C" u32 __h18_call_0035d9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d9d0"); // 0x0035d9d0
extern "C" u32 __h18_call_0035e794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e794"); // 0x0035e794
extern "C" u32 __h18_call_0035b364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b364"); // 0x0035b364
extern "C" u32 __h18_call_0035c32c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0035c32c"); // 0x0035c32c
extern "C" u32 __h18_call_0035d914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d914"); // 0x0035d914
extern "C" u32 __h18_call_0035e548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e548"); // 0x0035e548
extern "C" u32 __h18_call_0035b0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b0c4"); // 0x0035b0c4
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_002a69b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a69b0"); // 0x002a69b0
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38


extern "C" u32 __h18_call_0023b880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b880"); // 0x0023b880
extern "C" u32 __h18_call_0025741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025741c"); // 0x0025741c
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_003434d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003434d0"); // 0x003434d0
extern "C" u32 __h18_call_003439b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003439b0"); // 0x003439b0
extern "C" u32 __h18_call_00347190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00347190"); // 0x00347190
extern "C" u32 __h18_call_003473fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003473fc"); // 0x003473fc


extern "C" u32 __h18_call_00210758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00210758"); // 0x00210758
extern "C" u32 __h18_call_0022c238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c238"); // 0x0022c238
extern "C" u32 __h18_call_002333ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002333ac"); // 0x002333ac
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b217c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b217c"); // 0x002b217c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_002b5a04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002b5a04"); // 0x002b5a04
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a3788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3788"); // 0x002a3788
extern "C" u32 __h18_call_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4"); // 0x002a37a4
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0



extern "C" u32 __h18_call_00118fd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00118fd0"); // 0x00118fd0
extern "C" u32 __h18_call_00128ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128ff0"); // 0x00128ff0
extern "C" u32 __h18_call_0013861c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0013861c"); // 0x0013861c
extern "C" u32 __h18_call_00147288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147288"); // 0x00147288
extern "C" u32 __h18_call_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001537c4"); // 0x001537c4
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_00233598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00233598"); // 0x00233598
extern "C" u32 __h18_call_00234920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234920"); // 0x00234920
extern "C" u32 __h18_call_0023494c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023494c"); // 0x0023494c
extern "C" u32 __h18_call_0023e548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e548"); // 0x0023e548
extern "C" u32 __h18_call_002526bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002526bc"); // 0x002526bc
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a6228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6228"); // 0x002a6228
extern "C" u32 __h18_call_002a6444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6444"); // 0x002a6444
extern "C" u32 __h18_call_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04"); // 0x002a7f04
extern "C" u32 __h18_call_002ae394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ae394"); // 0x002ae394
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002ae54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae54c"); // 0x002ae54c
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002af894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af894"); // 0x002af894
extern "C" u32 __h18_call_002b22fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b22fc"); // 0x002b22fc
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd94"); // 0x002bcd94
extern "C" u32 __h18_call_002bd448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd448"); // 0x002bd448
extern "C" u32 __h18_call_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd46c"); // 0x002bd46c
extern "C" u32 __h18_call_002bd48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd48c"); // 0x002bd48c
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c8698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c8698"); // 0x002c8698
extern "C" u32 __h18_call_003a0274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a0274"); // 0x003a0274
extern "C" u32 __h18_call_003c2c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2c7c"); // 0x003c2c7c
extern "C" u32 __h18_call_003c2cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2cac"); // 0x003c2cac
extern "C" u32 __h18_call_003c2cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2cdc"); // 0x003c2cdc
extern "C" u32 __h18_call_003c2d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2d0c"); // 0x003c2d0c
extern "C" u32 __h18_call_003c2d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2d3c"); // 0x003c2d3c
extern "C" u32 __h18_call_003c2d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c2d6c"); // 0x003c2d6c


// Batch 41 C: Capstone-validated ARM encodings preserved as exact raw words; semantics are not reconstructed.

// DECOMP_FUNC(0x0025a004, 160)
// 34 ARM instructions through unconditional bx; 24 trailing data bytes.
extern "C" u32 __h18_lift_0025a004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025a004");
extern "C" u32 __h18_lift_0025a004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0025a088; }
    r3 = 0x4e1f68u;
    r0 = (r3) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a088; }
    (void)_cfg_sub_f(r1, 0x7fu, N, Z, C, V);
    _cfg_wr8((r0 + 0xdu), r1);
    if (C && !Z) { r1 = 0x7fu; }
    if (C && !Z) { _cfg_wr8((r0 + 0xdu), r1); }
    if (C && !Z) { goto L_0025a048; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x0u; }
    if (Z) { goto L_0025a074; }
L_0025a048:;
    r1 = (r1) & (0xffu);
    s[1] = r1;
    s[3] = 0x42800000u;
    s[2] = 0x3c810204u;
    s[0] = 0x3f800000u;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x40000000u; }
L_0025a074:;
    r0 = _cfg_rd32(r0);
    r1 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a088; }
    return __h18_call_002bcd94(r0, r1, r2, r3);
L_0025a088:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026f17c, 224)
// 49 ARM instructions through unconditional pop; 28 trailing data bytes.
// DECOMP_FUNC(0x0026f17c, 196)
extern "C" u32 __h18_lift_0026f17c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026f17c");
extern "C" u32 __h18_lift_0026f17c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x4cu);
    r4 = r0;
    r7 = 0x0u;
    r0 = (r1) + (0xeu);
    r5 = r1;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r4);
    r3 = r7;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x48u));
    r6 = (sp) + (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f1d0; }
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    goto L_0026f1dc;
L_0026f1d0:;
    r0 = r6;
    r1 = (0x26f1dcu) + (0x64u);
    r0 = __h18_call_0024f060(r0, r1, r2, r3);
L_0026f1dc:;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0026f230; }
    r2 = 0x13u;
    r1 = (0x26f210u) + (0x38u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32((r4 + 0x8u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
L_0026f230:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xcu), r0);
    sp = (sp) + (0x4cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002819f8, 228)
// 53 ARM instructions through unconditional bx; 16 trailing data bytes.
extern "C" u32 __h18_lift_002819f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f8");
extern "C" u32 __h18_lift_002819f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r4 = 0x0u;
    r6 = 0x447a28u;
    r5 = 0x4a1264u;
    s[0] = 0x0u;
    r12 = r4;
    _cfg_wr32(r6, r4);
L_00281a14:;
    r0 = ((r12 << 4u)) - (r12);
    r0 = (r0) + ((r12 << 5u));
    r1 = 0x0u;
    r2 = 0x8u;
    r0 = (r5) + ((r0 << 3u));
L_00281a28:;
    r3 = (r1) + ((r1 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r3 = (r0) + ((r3 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr32(r3, s[0]);
    _cfg_wr32((r3 + 0x4u), s[0]);
    _cfg_wr32((r3 + 0x8u), s[0]);
    if (!Z) { goto L_00281a28; }
    _cfg_wr32((r0 + 0x6cu), s[0]);
    _cfg_wr32((r0 + 0x70u), s[0]);
    r1 = 0x0u;
    r2 = 0x6u;
    _cfg_wr32((r0 + 0x74u), s[0]);
L_00281a5c:;
    r3 = (r1) + ((r1 << 1u));
    r7 = (r0) + ((r1 << 2u));
    r3 = (r0) + ((r3 << 2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r3 + 0x7cu), s[0]);
    _cfg_wr32((r3 + 0x80u), s[0]);
    _cfg_wr32((r3 + 0x84u), s[0]);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r7 + 0xc4u), s[0]);
    if (!Z) { goto L_00281a5c; }
    r1 = (r0) + (0x100u);
    r12 = (r12) + (0x1u);
    _cfg_wr16((r1 + 0x74u), r4);
    _cfg_wr16((r1 + 0x76u), r4);
    _cfg_wr16((r1 + 0x5cu), r4);
    _cfg_wr16((r1 + 0x66u), r4);
    _cfg_wr16((r1 + 0x68u), r4);
    _cfg_wr16((r1 + 0x6au), r4);
    _cfg_wr8((r0 + 0x16cu), r4);
    (void)_cfg_sub_f(r12, 0xa0u, N, Z, C, V);
    _cfg_wr8((r0 + 0x16du), r4);
    if (N != V) { goto L_00281a14; }
    r1 = 0x49f91cu;
    r0 = (~(0x0u));
    _cfg_wr32((r6 + 0x4u), r4);
    _cfg_wr32((r1 + 0x38u), r0);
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

// DECOMP_FUNC(0x002b67f8, 228)
// 56 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002b67f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b67f8");
extern "C" u32 __h18_lift_002b67f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x30cu);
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
    if (Z) { goto L_002b6848; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002b6848:;
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x34cu);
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
    if (Z) { goto L_002b688c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002b688c:;
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x32cu);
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
    if (Z) { goto L_002b68d0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002b68d0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028674c, 232)
// 57 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0028674c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028674c");
extern "C" u32 __h18_lift_0028674c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r7 = 0x4c5830u;
L_0028675c:;
    r0 = (r5) & (0xffu);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = _cfg_rd32((r7 + (r0 << 4u)));
    if (Z) { goto L_00286788; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_002867bc; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_00286820; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { goto L_002867f0; }
    goto L_00286820;
L_00286788:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286820; }
L_00286790:;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002867ac; }
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
L_002867ac:;
    r4 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00286790; }
    goto L_00286820;
L_002867bc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286820; }
L_002867c4:;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002867e0; }
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
L_002867e0:;
    r4 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002867c4; }
    goto L_00286820;
L_002867f0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286820; }
L_002867f8:;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00286814; }
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
L_00286814:;
    r4 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002867f8; }
L_00286820:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0028675c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029423c, 248)
// 61 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c");
extern "C" u32 __h18_lift_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029432c; }
    r5 = 0x433158u;
    _cfg_logic_f((r1) & (0x8u), N, Z);
    r0 = _cfg_rd32(r5);
    if (Z) { goto L_0029429c; }
    r1 = (r4) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00294290; }
    r4 = (r4) + (0x8u);
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x20000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a6228(r0, r1, r2, r3);
L_00294290:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023e548(r0, r1, r2, r3);
L_0029429c:;
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_002942e4; }
    r1 = (r4) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002942d8; }
    r4 = (r4) + (0x8u);
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x30000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a6228(r0, r1, r2, r3);
L_002942d8:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a6444(r0, r1, r2, r3);
L_002942e4:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0029432c; }
    r1 = (r4) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00294320; }
    r4 = (r4) + (0x8u);
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x10000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a6228(r0, r1, r2, r3);
L_00294320:;
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a6214(r0, r1, r2, r3);
L_0029432c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00286604, 252)
// 61 ARM instructions through unconditional bx; 8 trailing data bytes.
extern "C" u32 __h18_lift_00286604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00286604");
extern "C" u32 __h18_lift_00286604(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (0x10u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r1 = (r1) + (0x10u);
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[12] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[14] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[15] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[6]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[14]) * _cfg_f32(s[8])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) - (_cfg_f32(s[15]) * _cfg_f32(s[5])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    s[15] = 0x3f800000u;
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[12]));
    r2 = s[10];
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[15] = _cfg_u32(_cfg_f32(s[15]) / _cfg_f32(s[10]));
    s[16] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[8]));
    s[18] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[19] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[8]));
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[22] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[23] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[24] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[7]) * _cfg_f32(s[5])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) - (_cfg_f32(s[6]) * _cfg_f32(s[5])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) - (_cfg_f32(s[6]) * _cfg_f32(s[4])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) - (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) - (_cfg_f32(s[6]) * _cfg_f32(s[2])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) - (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) - (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[23] = _cfg_u32(_cfg_f32(s[23]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[24] = _cfg_u32(_cfg_f32(s[24]) - (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[15]));
    s[1] = _cfg_u32(-(_cfg_f32(s[17]) * _cfg_f32(s[15])));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[15]));
    s[4] = _cfg_u32(-(_cfg_f32(s[19]) * _cfg_f32(s[15])));
    s[5] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[15]));
    s[6] = _cfg_u32(-(_cfg_f32(s[21]) * _cfg_f32(s[15])));
    s[8] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[15]));
    s[9] = _cfg_u32(-(_cfg_f32(s[23]) * _cfg_f32(s[15])));
    s[10] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[15]));
    s[3] = 0x0u;
    s[7] = 0x0u;
    s[11] = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    { u32 _b = r0;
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
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4cb4, 252)
// 60 ARM instructions through unconditional pop; 12 trailing data bytes.
// DECOMP_FUNC(0x002a4cb4, 252)
extern "C" u32 __h18_lift_002a4cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4cb4");
extern "C" u32 __h18_lift_002a4cb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd8a02bf8u; }
    if (Z) { goto L_002a4da0; }
    r3 = _cfg_rd8((r2 + 0x1u));
    (void)_cfg_sub_f(r3, 0xfu, N, Z, C, V);
    if (C) { r0 = 0xd8a02a02u; }
    if (C) { goto L_002a4da0; }
    r3 = _cfg_rd32(r2);
    r2 = (r3 << 16u);
    lr = 0x88888889u;
    r12 = (r3) & (0xffu);
    r2 = (r2 >> 24u);
    r12 = (r12) + (r2);
    r8 = 0x20u;
    { u64 _p = (static_cast<u64>(lr) * static_cast<u64>(r12)); r4 = static_cast<u32>(_p); lr = static_cast<u32>(_p >> 32); }
    r9 = _cfg_rd32((r1 + 0x18u));
    lr = (lr >> 3u);
    lr = (lr) - ((lr << 4u));
    r12 = (r12) + (lr);
    lr = _cfg_rd32(r0);
    r12 = (r8) + ((r12 << 5u));
    r12 = (r12) + (lr);
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    lr = _cfg_rd32(_b + 20u);
    }
    r1 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r12 + 0x1cu), r1);
    _cfg_wr32((r12 + 0x18u), r9);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, lr);
    }
    r1 = 0x0u;
    __sync_synchronize();
    r1 = (r2) + (0x1u);
    r2 = (r3) & ~(0xff00u);
    r1 = (r1 << 8u);
    r1 = (r1) & (0xff00u);
    r1 = (r1) | (r2);
L_002a4d44:;
    r3 = _cfg_rd32(r0);
    _cfg_wr32(r3, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a4d7c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r3 = (r1 << 16u);
    r2 = (r1) & ~(0xff00u);
    r1 = (r3 >> 24u);
    r1 = (r1) + (0x1u);
    r1 = (r1 << 8u);
    r1 = (r1) & (0xff00u);
    r1 = (r1) | (r2);
    goto L_002a4d44;
L_002a4d7c:;
    r0 = (r1 << 16u);
    r0 = (r0 >> 24u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002a4d9c; }
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00153918(r0, r1, r2, r3);
L_002a4d9c:;
    r0 = 0x0u;
L_002a4da0:;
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

extern "C" u32 __h18_call_0014ef80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014ef80"); // 0x0014ef80
// DECOMP_FUNC(0x0020fe98, 264)
extern "C" u32 __h18_lift_0020fe98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020fe98");
extern "C" u32 __h18_lift_0020fe98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0020ff90; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r6 = _cfg_rd32((r4 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020fefc; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x50u), r0);
L_0020fefc:;
    r0 = _cfg_rd32(r4);
    s[18] = 0x0u;
    r0 = (r0) | (0x1u);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x38u), r5);
    _cfg_wr32((r4 + 0x40u), s[18]);
    _cfg_wr32((r4 + 0x44u), s[17]);
    r2 = _cfg_rd32((r4 + 0x3cu));
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + (r5 << 2u)));
    r0 = __h18_call_0014ef80(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = _cfg_rd32((r4 + 0x48u));
    s[0] = 0x3f800000u;
    _cfg_vcmp_f(s[16], s[18], N, Z, C, V);
    r5 = 0x1u;
    r2 = _cfg_rd32((r0 + 0x14u));
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr32((r2 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32(r1, s[0]);
    r1 = _cfg_rd32((r0 + 0x34u));
    _cfg_wr32(r1, s[0]);
    _cfg_wr8((r0 + 0x41u), r5);
    if (Z) { goto L_0020ff90; }
    r4 = _cfg_rd32((r4 + 0x50u));
    s[2] = s[16];
    r1 = (r4) + (0x44u);
    r0 = _cfg_rd32((r4 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr8((r4 + 0x58u), r5);
L_0020ff90:;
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


// DECOMP_FUNC(0x002a4828, 332)
// 82 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002a4828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_002a4828");
extern "C" u32 __h18_lift_002a4828(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[544];
    _cfg_zero_sp(sp_buf, 544u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 512));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r6 = r2; _cfg_logic_f(r6, N, Z);
    r7 = r0;
    r4 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x17cu);
    r5 = r3;
    s[17] = _cfg_rd32((sp + 0x1a0u));
    s[16] = _cfg_rd32((sp + 0x1a4u));
    s[18] = _cfg_rd32((sp + 0x1a8u));
    if (Z) { goto L_002a48e4; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = (sp) + (0xb8u);
    r0 = __h18_call_002a32bc(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x40u;
    r4 = (sp) + (0xb8u);
    r0 = (sp) + (0xe8u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = r6;
    r0 = (r4) + (0x70u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xe0u), s[17]);
    _cfg_wr32((sp + 0xe4u), s[16]);
    _cfg_wr32((sp + 0x16cu), s[18]);
    r0 = _cfg_rd32((sp + 0xbcu));
    r1 = (sp) + (0xb8u);
    r0 = (r0) | (0x2u);
    _cfg_wr32((sp + 0xbcu), r0);
    r0 = r7;
    r0 = __h18_call_002a31a8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_002a30a8(r0, r1, r2, r3);
L_002a48c0:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002a4958; }
    r0 = 0x2dc6c0u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a48c0;
L_002a48e4:;
    r6 = r1;
    r4 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002a32bc(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), s[17]);
    _cfg_wr32((sp + 0x2cu), s[16]);
    r1 = sp;
    r0 = r7;
    _cfg_wr32((sp + 0xb4u), r4);
    r0 = __h18_call_002a31a8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_002a30a8(r0, r1, r2, r3);
L_002a4934:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002a4958; }
    r0 = 0x2dc6c0u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a4934;
L_002a4958:;
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    sp = (sp) + (0x17cu);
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

// DECOMP_FUNC(0x00118fd8, 356)
// 84 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_00118fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00118fd8");
extern "C" u32 __h18_lift_00118fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r2 = 0x202u;
    r8 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = s[0];
    s[16] = s[1];
    r1 = _cfg_rd32((r0 + 0x90u));
    r0 = 0x4e3154u;
    sp = (sp) - (0x8u);
    _cfg_logic_f((r2) & (r1), N, Z);
    if (Z) { goto L_001190b4; }
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0011911c; }
    r6 = (r0) + (0x8u);
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r0 = __h18_call_002bd620(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = 0x7fffu;
    r1 = r2;
    r0 = __h18_call_002bd48c(r0, r1, r2, r3);
    r1 = (r5) + (0x3cu);
    _cfg_wr32((r5 + 0x38u), r0);
    r0 = __h18_call_001537c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bd46c(r0, r1, r2, r3);
    r4 = 0x0u;
    _cfg_wr32((r5 + 0x90u), r8);
L_00119058:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002bd448(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00119058; }
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x6cu));
    r3 = (r5) + (0x20u);
    r2 = (r5) + (0x8u);
    r0 = __h18_call_00128ff0(r0, r1, r2, r3);
    s[1] = s[16];
    s[0] = _cfg_rd32((r5 + 0x94u));
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_00118fd0(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r6;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_001190b4:;
    r4 = (r0) + (0x8u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    s[0] = s[17];
    _cfg_wr32((r5 + 0x78u), r7);
    _cfg_wr32((r5 + 0x84u), r8);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x94u), s[0]);
    r0 = _cfg_rd32((r5 + 0x38u));
    if (!Z && (N == V)) { s[0] = 0x0u; }
    r0 = __h18_call_00147288(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = 0x0u;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x90u));
    r1 = _cfg_rd32((r5 + 0x78u));
    r0 = (r0) | (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x90u), r0);
    if (!Z && (N == V)) { r0 = (r0) | (0x20u); }
    if (!Z && (N == V)) { _cfg_wr32((r5 + 0x90u), r0); }
    sp = (sp) + (0x8u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0011911c:;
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
    return r0;
}

// DECOMP_FUNC(0x0019feac, 368)
// 87 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0019feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019feac");
extern "C" u32 __h18_lift_0019feac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x18u);
    r7 = 0x44ea00u;
    r6 = r1;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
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
    if (Z) { goto L_0019ff20; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0019ff20:;
    s[0] = _cfg_rd32(r6);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = 0x4028d4u;
    r4 = (sp) + (0x8u);
    s[0] = 0x3eb33333u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = 0xbu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd8((r5 + 0x37u));
    r4 = (sp) + (0x8u);
    r1 = 0x39u;
    r2 = _cfg_rd32((r4 + (r0 << 3u)));
    r3 = s[0];
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    s[0] = 0x3ea8f5c3u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = 0xcu;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd8((r5 + 0x37u));
    r1 = 0x39u;
    r0 = (r4) + ((r0 << 3u));
    r3 = s[0];
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_0019ffec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0019ffec:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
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
    if (Z) { r0 = (r0) & (r0); }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x001e9728, 372)
// 86 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_001e9728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e9728");
extern "C" u32 __h18_lift_001e9728(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r0 = 0x446d78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e9874; }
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
    if (Z) { goto L_001e97ac; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e97ac:;
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = 0x0u;
    r3 = 0xffu;
    r2 = r3;
    s[4] = s[0];
    s[1] = s[0];
    r1 = r3;
    r0 = r3;
    s[3] = 0x43700000u;
    s[2] = 0x43c80000u;
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { goto L_001e9824; }
    r0 = 0xbu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x18au;
    r3 = 0x0u;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001e9824:;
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
    if (Z) { goto L_001e9868; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e9868:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x0u;
L_001e9874:;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002b6f74, 380)
// 87 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74");
extern "C" u32 __h18_lift_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = (sp) + (0x30u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r7 = r0;
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r6 = r2;
    if (Z) { r0 = 0x3efu; }
    r8 = r3;
    if (Z) { goto L_002b6fe8; }
    (void)_cfg_add_f(r7, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x3f0u; }
    if (Z) { goto L_002b6fe8; }
    (void)_cfg_add_f(r7, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x3f6u; }
    if (Z) { goto L_002b6fe8; }
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x419u; }
    if (!Z) { goto L_002b6fe8; }
    r0 = r7;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3e8u; }
    if (Z) { goto L_002b6fe8; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0) & (0x1fu);
    r0 = __h18_call_002ae54c(r0, r1, r2, r3);
L_002b6fe8:;
    r2 = r0;
    r3 = r5;
    r1 = 0x13u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002b70c8; }
    r0 = r7;
    r0 = __h18_call_002ae394(r0, r1, r2, r3);
    r0 = (r0) + (r9);
    r4 = (r0) & (0xffu);
    r0 = r7;
    r0 = __h18_call_0013861c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { r4 = (r0) & (0xffu); }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!C || Z) { goto L_002b70c8; }
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { r0 = 0xfbeb39ffu; }
    if (N != V) { r0 = 0x72e027ffu; }
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r1 = 0x402u;
    r0 = 0x13u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = (0x2b7058u) + (0x90u);
    r7 = 0x1u;
    r9 = (r8) + (0x1u);
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x0u;
    r2 = (r1) + (r6);
    r1 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = (r7) | ((r7 << 10u));
    r0 = 0x13u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r1 = (0x2b7098u) + (0x54u);
    r2 = (r4) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r6);
    r1 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002bef14(r0, r1, r2, r3);
L_002b70c8:;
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

// DECOMP_FUNC(0x002b8e8c, 380)
// 93 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002b8e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8e8c");
extern "C" u32 __h18_lift_002b8e8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x9u));
    sp = (sp) - (0x2cu);
    r5 = r6;
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_002b8edc; }
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { goto L_002b8ff8; }
L_002b8eb4:;
    r2 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r0 = (r4) + (0x268u);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    sp = (sp) + (0x2cu);
    r0 = (r4) + (0x380u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002b2808(r0, r1, r2, r3);
L_002b8edc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002b8f54; }
    r7 = 0x40417cu;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002b8fa0; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_002b8eb4; }
    r0 = (r7) + (0x70u);
    r5 = (sp) + (0x18u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = (sp) + (0x18u);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = (r7) + (0x80u);
    r6 = r0;
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r5 = (sp) + (0x8u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_002b8eb4;
L_002b8f54:;
    r5 = 0x403d7cu;
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (sp) + (0x10u);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    { u32 _a = (r5 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (sp) + (0x8u);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_002b8eb4;
L_002b8fa0:;
    r0 = (r7) + (0x58u);
    r3 = (sp) + (0x14u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (sp) + (0x14u);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = (r7) + (0x64u);
    r6 = r0;
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (sp) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_002b8eb4;
L_002b8ff8:;
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d31c, 384)
// 88 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0011d31c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d31c");
extern "C" u32 __h18_lift_0011d31c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r0;
    r6 = 0x4e5290u;
    r9 = r1;
    r8 = r2;
    r5 = (r6) + (0x4u);
    r1 = r4;
    r0 = sp;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0011d360; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r5, r1);
L_0011d360:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x4u));
    r5 = (r6) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011d380; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r4);
L_0011d380:;
    _cfg_wr32((r6 + 0x4u), r9);
    r1 = r4;
    r0 = sp;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0011d3ac; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r6, r1);
L_0011d3ac:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r5 = 0x4e5290u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011d3cc; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r4);
L_0011d3cc:;
    r0 = 0x4e5290u;
    r5 = (r6) + (0x8u);
    r1 = r4;
    _cfg_wr32(r0, r8);
    r0 = sp;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002b5a04(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0011d400; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r5, r1);
L_0011d400:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x465644u;
    r1 = 0x1u;
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r0 = 0x465630u;
    r12 = 0x4u;
    r5 = (sp) + (0x8u);
    r3 = (~(0x1u));
    _cfg_wr8(r0, r4);
    _cfg_wr32((sp + 0x10u), r12);
    r12 = 0x138254u;
    _cfg_wr32((sp + 0x20u), r4);
    r1 = 0x42c000u;
    _cfg_wr32((sp + 0x14u), r12);
    r12 = 0x138270u;
    r2 = 0x12a2a0u;
    r0 = (r0) + (0xcu);
    _cfg_wr32((sp + 0x18u), r12);
    r12 = 0x138264u;
    _cfg_wr32((sp + 0x1cu), r12);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (sp) + (0x20u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x00231178, 392)
// 97 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00231178(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_00231178");
extern "C" u32 __h18_lift_00231178(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = r1;
    r8 = r0;
    r7 = r2;
    r9 = r3;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x8cu);
    r0 = (sp) + (0xc0u);
    r5 = _cfg_rd32((sp + 0xd0u));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    s[20] = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_002333ac(r0, r1, r2, r3);
    s[16] = s[0];
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002311d0; }
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002312d8; }
L_002311d0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002312a4; }
    r1 = 0x14144cu;
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (sp) + (0x38u);
    r5 = (sp) + (0x28u);
    r0 = (r0) + (0x10u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x40u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = (sp) + (0x48u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r5 = (sp) + (0x58u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r5 = (sp) + (0x18u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r5 = (sp) + (0x68u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r5 = (sp) + (0x8u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r5 = (sp) + (0x78u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (sp) + (0x48u);
    r2 = (sp) + (0x58u);
    r1 = (sp) + (0x68u);
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002b217c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002312a4:;
    r3 = r9;
    r2 = r7;
    r1 = r6;
    r0 = r8;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    r0 = __h18_call_00210758(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002bef14(r0, r1, r2, r3);
L_002312d8:;
    r3 = r9;
    r2 = r7;
    r1 = r6;
    r0 = r8;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x002805d4, 392)
// 95 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_002805d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002805d4");
extern "C" u32 __h18_lift_002805d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (~(0x0u));
    r6 = 0x0u;
    r8 = 0x49f91cu;
    r7 = 0x4c14a0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x10u);
    s[20] = s[0]; s[21] = s[1];
    _cfg_wr8((r8 + 0x2fu), r0);
    _cfg_wr8((r8 + 0x31u), r0);
    r0 = _cfg_rd32((r7 + 0xf80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x0u; }
    if (Z || (N != V)) { goto L_00280744; }
L_0028060c:;
    s[22] = s[19];
    r0 = ((r6 << 5u)) - (r6);
    r4 = 0x0u;
    r5 = (r7) + ((r0 << 2u));
L_0028061c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00280640; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_00280670; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_002806a0; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002806f4; }
    goto L_002806d0;
L_00280640:;
    r1 = (r5) + (0x1cu);
    s[5] = s[21];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r5) + (0x28u);
    s[4] = s[19];
    s[3] = s[20];
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = sp;
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002806f4;
L_00280670:;
    r1 = (r5) + (0x34u);
    s[5] = s[21];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r5) + (0x40u);
    s[4] = s[19];
    s[3] = s[20];
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = sp;
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002806f4;
L_002806a0:;
    r1 = (r5) + (0x4cu);
    s[5] = s[21];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r5) + (0x58u);
    s[4] = s[19];
    s[3] = s[20];
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = sp;
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002806f4;
L_002806d0:;
    r1 = (r5) + (0x64u);
    s[5] = s[21];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r5) + (0x70u);
    s[4] = s[19];
    s[3] = s[20];
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = sp;
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
L_002806f4:;
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = sp;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002c8698(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00280734; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028061c; }
    r0 = _cfg_rd16((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r5 + 0x1au));
    if (Z) { _cfg_wr8((r8 + 0x2fu), r0); }
    if (!Z) { _cfg_wr8((r8 + 0x31u), r0); }
L_00280734:;
    r0 = _cfg_rd32((r7 + 0xf80u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028060c; }
L_00280744:;
    sp = (sp) + (0x10u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00156594, 396)
// 93 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00156594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156594");
extern "C" u32 __h18_lift_00156594(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = 0x4u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00156704; }
    r0 = _cfg_rd32((r5 + 0x20u));
    r7 = _cfg_rd32((r0 + 0x54u));
    r0 = (r5) + (0x40u);
    r1 = _cfg_rd32((r7 + 0x298u));
    r0 = __h18_call_0015b33c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0xe8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156654; }
    r2 = 0x472100u;
    r8 = 0x472104u;
    r9 = 0x472108u;
    r10 = 0x47210cu;
    r1 = 0xffu;
    _cfg_wr32(r2, r0);
    _cfg_wr32(r8, r1);
    _cfg_wr32(r9, r1);
    _cfg_wr32(r10, r1);
    r6 = _cfg_rd32((r5 + 0xe4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156624; }
L_00156604:;
    r0 = _cfg_rd32((r5 + 0x64u));
    r1 = r4;
    r2 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = r5;
    r0 = __h18_call_0015aa90(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00156604; }
L_00156624:;
    r2 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r8);
    r3 = _cfg_rd32(r10);
    r0 = 0xb01c4u;
    r1 = (r1) | ((r2 << 8u));
    r2 = 0x4652a0u;
    r1 = (r1) | ((r3 << 24u));
    r3 = _cfg_rd32(r2);
    r12 = (r3) + (0x8u);
    _cfg_wr32((r3 + 0x4u), r0);
    _cfg_wr32(r3, r1);
    _cfg_wr32(r2, r12);
L_00156654:;
    r0 = _cfg_rd8((r5 + 0xebu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { r0 = __h18_call_0015b1a4(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r5 + 0xeau));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r5 + 0xe0u)); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001566d0; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001566ac; }
    r2 = (r6) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (N == V) { r1 = r2; }
    r1 = (r1) & (0xffu);
    r1 = (r1) | (0x10000u);
    _cfg_wr32((r0 + 0x1cu), r1);
L_001566ac:;
    r4 = 0x0u;
L_001566b0:;
    r0 = _cfg_rd32((r5 + 0x4cu));
    r1 = r4;
    r2 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = r5;
    r0 = __h18_call_0015a7c0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_001566b0; }
L_001566d0:;
    r0 = _cfg_rd32((r7 + 0x29cu));
    r2 = _cfg_rd32((r5 + 0xc0u));
    r1 = _cfg_rd32((r5 + 0xa0u));
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0xa0u), r0); }
    if (!Z) { _cfg_wr8((r5 + 0xecu), r8); }
    r0 = _cfg_rd8((r5 + 0xecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156704; }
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
    return __h18_call_0015a620(r0, r1, r2, r3);
L_00156704:;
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

// DECOMP_FUNC(0x0024f460, 396)
// 95 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0024f460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("script_vm_func_0024f460");
extern "C" u32 __h18_lift_0024f460(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r9 = 0x447a28u;
    r11 = 0x4afd64u;
    lr = 0x1u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    _cfg_wr32(sp + 16u, s[4]); _cfg_wr32(sp + 20u, s[5]);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r4 = (sp) + (0x68u);
    s[17] = s[0];
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x70u);
    s[16] = s[5];
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r10 = _cfg_rd32(_b + 16u);
    }
    r4 = (sp) + (0x8cu);
    s[19] = s[2];
    s[0] = 0x0u;
    s[18] = s[1];
    { u32 _b = r4;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_rd32((r9 + 0x4u));
    r1 = ((r4 << 3u)) - (r4);
    r1 = (r1) + ((r1 << 2u));
    r11 = (r11) + ((r1 << 2u));
    r1 = (r11) + (0x18u);
    _cfg_wr32((r11 + 0x18u), lr);
    _cfg_wr32((r11 + 0x20u), s[3]);
    _cfg_wr32((r11 + 0x1cu), s[4]);
    _cfg_wr32((r11 + 0x28u), r3);
    _cfg_wr32((r11 + 0x24u), lr);
    _cfg_wr32((r11 + 0x2cu), s[6]);
    _cfg_wr32((r11 + 0x30u), s[7]);
    _cfg_wr32((r11 + 0x34u), s[8]);
    _cfg_wr8((r11 + 0x38u), r0);
    _cfg_wr8((r11 + 0x39u), r12);
    _cfg_wr8((r11 + 0x3au), r5);
    _cfg_wr8((r11 + 0x3bu), r6);
    _cfg_wr8((r11 + 0x3cu), r7);
    _cfg_wr8((r11 + 0x3du), r8);
    _cfg_wr16((r11 + 0x3eu), lr);
    r2 = (r11) + (0x24u);
    _cfg_wr32((r11 + 0x40u), r1);
    r0 = (r11) + (0x44u);
    _cfg_wr32((r11 + 0x70u), r2);
    _cfg_wr32((r11 + 0x68u), r0);
    _cfg_wr32((r11 + 0x44u), s[17]);
    _cfg_wr32((r11 + 0x50u), s[0]);
    _cfg_wr32((r11 + 0x54u), s[16]);
    _cfg_wr32((r11 + 0x58u), s[0]);
    r0 = (r11) + (0x48u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((r11 + 0x64u), r0);
    r0 = (r11) + (0x5cu);
    r0 = __h18_call_0021c598(r0, r1, r2, r3);
    r11 = (sp) + (0x60u);
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r5 = r0;
    { u32 _b = r11;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0x28u));
    r3 = _cfg_rd32((sp + 0x98u));
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
    r2 = ((r4 << 4u)) - (r4);
    r3 = 0x4a1264u;
    r4 = (r2) + ((r4 << 5u));
    r1 = ((r5 << 4u)) - (r5);
    r5 = (r1) + ((r5 << 5u));
    r4 = (r3) + ((r4 << 3u));
    r3 = (r3) + ((r5 << 3u));
    r6 = _cfg_rd32((sp + 0x84u));
    _cfg_wr32((r3 + 0x124u), r0);
    _cfg_wr8((r3 + 0x16cu), r10);
    _cfg_wr8((r4 + 0x16du), r6);
    r0 = _cfg_rd32((sp + 0x28u));
    r4 = (r3) + (0x130u);
    r12 = (~(0x0u));
    _cfg_wr32((r3 + 0x12cu), r0);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = (r3) + (0x100u);
    r2 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr16((r0 + 0x5cu), r2);
    _cfg_wr16((r0 + 0x5eu), r12);
    _cfg_wr8((r3 + 0x164u), r2);
    r1 = _cfg_rd32((sp + 0x88u));
    _cfg_wr8((r3 + 0x128u), r1);
    _cfg_wr8((r3 + 0x16eu), r2);
    _cfg_wr16((r0 + 0x60u), r2);
    _cfg_wr16((r0 + 0x62u), r2);
    r0 = _cfg_rd32((r9 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x4u), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    sp = (sp) + (0x28u);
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

// DECOMP_FUNC(0x0033b3e0, 400)
//
// Inserts one battle unit into the twelve-slot, key-ordered unit list of the
// UI context and then forwards the shared UI buffer to 0x0025508c.
//
// Recovered contract (ARM 0x0033B3E0..0x0033B564):
//   * `context` is the UI object, `id` a battle-unit index (s32).
//   * The unit flag word lives in the 0x114-byte record table whose base
//     pointer sits at context+0x1E98, at record offset +0x50.  Bits 0x01 and
//     0x80 must both be set; otherwise the flag word is returned unchanged
//     (the caller at 0x003BD2EC raises exactly 0x81 in that word first).
//   * The value to insert is the s16 at +0x6E of the 0x288-byte actor record
//     that 0x00282b94(context, id) finds.  The helper result is dereferenced
//     without a null check, exactly like `ldrsh r0,[r0,#0x6e]` (0x0033B420).
//   * The slot array is twelve s16 at context+0x2F06; context+0x2F1E holds the
//     cursor (read signed).  Insertion starts at cursor+1, is skipped entirely
//     when that index is >= 12, and otherwise lands in the first slot whose
//     value is negative (the scan only advances over slots >= 0).
//   * When the start index is <= 10 the window [start, 11] is re-ordered by an
//     exchange pass: for j < i, when both slots are non-negative, slot j and
//     slot i swap if the primary key of slot j is smaller than the primary key
//     of slot i; on equal primary keys they swap if the secondary key of slot j
//     is greater.  The primary key is the s16 truncation of the sum of the two
//     zero-extended u16 fields at actor+0x1C2 and actor+0x254; the secondary
//     key is the s16 at actor+0x008.
//   * Return: the flag word on the early exit, otherwise the value returned by
//     the tail call 0x0025508c(*0x00439CA8).
//
// The sort starts at cursor+1 rather than at the slot the value was written to;
// both indices are kept separately below because an occupied prefix makes them
// differ (original `mov r2,r1` at 0x0033B430 versus the scan on r1).
namespace ui_b3e0 {

// UI context fields (offsets from the r0/`context` register).
constexpr u32 kFlagTablePointer = 0x1E98;    // 0x0033B3E4..0x0033B3F4
constexpr u32 kFlagFieldOffset = 0x50;       // 0x0033B3FC..0x0033B404
constexpr u32 kFlagRecordStride = 0x114;     // 0x0033B3EC/0x0033B3F8/0x0033B400
constexpr u32 kFlagBit0 = 0x00000001;        // `tst r0,#1` (0x0033B408)
constexpr u32 kFlagBit7 = 0x00000080;        // `tstne r0,#0x80` (0x0033B40C)

constexpr u32 kActorTablePointer = 0x1FC0;   // 0x0033B45C..0x0033B4B4
constexpr u32 kSlotArrayOffset = 0x2F06;     // ctx+0x2F00, `ldrsh [.,#6]`
constexpr u32 kCursorOffset = 0x2F1E;        // literal 0x2F1E + r4 (0x0033B41C)
constexpr s32 kSlotCount = 12;               // `cmp #0xc` (0x0033B42C/0x0033B530)
constexpr s32 kSortOuterLimit = 11;          // `cmp r2,#0xb` (0x0033B454/0x0033B53C)

// 0x288-byte actor record reached through context+0x1FC0.
constexpr u32 kActorStride = 0x288;          // ip*17 + ip*64, then lsl #3
constexpr u32 kInsertValueOffset = 0x6E;     // 0x0033B420
constexpr u32 kSecondaryKeyOffset = 0x008;   // `mov r5,#8` (0x0033B510)
constexpr u32 kPrimaryKeyLowOffset = 0x1C2;  // 0xCC+0xF6 (0x0033B4DC)
constexpr u32 kPrimaryKeyHighOffset = 0x254; // 0xCC+0x188 (0x0033B4D8)

constexpr u32 kSharedUiBuffer = 0x00439CA8;  // literal 0x00439CA8 (0x0033B554)

}  // namespace ui_b3e0

extern "C" u8* ui_func_00282b94(void* context, s32 id);
extern "C" u32 script_vm_func_0025508c(void* buffer);

namespace {

// s16 slot accessor; a negative index addresses the words just before the
// array, which is what the original `add r3,r4,r1,lsl #1` also does.
s16* SlotAt(u8* ui, s32 index) {
    return reinterpret_cast<s16*>(ui + ui_b3e0::kSlotArrayOffset) + index;
}

const u8* ActorAt(const u8* actors, s32 index) {
    return actors + static_cast<u32>(index) * ui_b3e0::kActorStride;
}

// `ldrh`/`ldrh`/`add`/`sxth` (0x0033B4D4..0x0033B4F0): both u16 fields are
// zero-extended, summed modulo 2^32 and truncated to s16.
s32 PrimaryKey(const u8* actors, s32 index) {
    const u8* const record = ActorAt(actors, index);
    const u32 low =
        *reinterpret_cast<const u16*>(record + ui_b3e0::kPrimaryKeyLowOffset);
    const u32 high =
        *reinterpret_cast<const u16*>(record + ui_b3e0::kPrimaryKeyHighOffset);
    return static_cast<s16>(static_cast<u16>(low + high));
}

s32 SecondaryKey(const u8* actors, s32 index) {
    return *reinterpret_cast<const s16*>(
        ActorAt(actors, index) + ui_b3e0::kSecondaryKeyOffset);
}

}  // namespace

extern "C" u32 ui_func_0033b3e0(void* context, s32 id) {
    u8* const ui = static_cast<u8*>(context);

    // 0x0033B3E4..0x0033B410: unit flag gate.
    const u8* const flag_table =
        *reinterpret_cast<u8* const*>(ui + ui_b3e0::kFlagTablePointer);
    const u32 flags = *reinterpret_cast<const u32*>(
        flag_table + ui_b3e0::kFlagFieldOffset +
        static_cast<u32>(id) * ui_b3e0::kFlagRecordStride);
    if ((flags & ui_b3e0::kFlagBit0) == 0 ||
        (flags & ui_b3e0::kFlagBit7) == 0) {
        return flags;
    }

    // 0x0033B414..0x0033B42C: helper result and cursor, in this order.  The
    // +0x6E read is volatile so it stays on every path after the call, as in
    // the original: when the cursor already saturates the slot list the value
    // is still loaded (and a bad helper pointer still faults there).
    const s32 value = *reinterpret_cast<const volatile s16*>(
        reinterpret_cast<const u8*>(ui_func_00282b94(context, id)) +
        ui_b3e0::kInsertValueOffset);
    const s32 start =
        static_cast<s32>(*reinterpret_cast<const s16*>(
            ui + ui_b3e0::kCursorOffset)) + 1;

    // 0x0033B42C..0x0033B460: find the first free (negative) slot.
    s32 free_index = start;
    while (free_index < ui_b3e0::kSlotCount &&
           *SlotAt(ui, free_index) >= 0) {
        ++free_index;
    }

    if (free_index < ui_b3e0::kSlotCount) {
        *SlotAt(ui, free_index) = static_cast<s16>(value);

        // 0x0033B464..0x0033B544: exchange pass over [start, 11].
        if (start < ui_b3e0::kSortOuterLimit) {
            const u8* const actors = *reinterpret_cast<u8* const*>(
                ui + ui_b3e0::kActorTablePointer);
            for (s32 j = start; j < ui_b3e0::kSortOuterLimit; ++j) {
                if (*SlotAt(ui, j) < 0) {
                    continue;
                }
                for (s32 i = j + 1; i < ui_b3e0::kSlotCount; ++i) {
                    const s32 slot_i = *SlotAt(ui, i);
                    if (slot_i < 0) {
                        continue;
                    }
                    const s32 slot_j = *SlotAt(ui, j);
                    const s32 key_j = PrimaryKey(actors, slot_j);
                    const s32 key_i = PrimaryKey(actors, slot_i);
                    const bool swap =
                        key_j != key_i
                            ? key_j < key_i
                            : SecondaryKey(actors, slot_j) >
                                  SecondaryKey(actors, slot_i);
                    if (swap) {
                        *SlotAt(ui, j) = static_cast<s16>(slot_i);
                        *SlotAt(ui, i) = static_cast<s16>(slot_j);
                    }
                }
            }
        }
    }

    // 0x0033B554..0x0033B560: return 0x0025508c(*0x00439CA8).
    return script_vm_func_0025508c(
        *reinterpret_cast<void* const*>(ui_b3e0::kSharedUiBuffer));
}

// DECOMP_FUNC(0x003d9e10, 400)
//
// Teardown of the script-VM context object.  It clears two scalar words,
// drains three fixed arrays of owned subobjects, releases the optional
// reference-counted subobject at +0x1CF8, drops one global graphics flag and
// then runs three global cleanup helpers.
//
// Recovered contract (ARM 0x003D9E10..0x003D9FA0):
//   * `object = r0`; r1-r3 and the stack are not read.  The 97 return-path
//     instructions end in `pop {r4,r5,r6,r7,r8,pc}`; the last 12 bytes are the
//     literal pool 0x00003048, 0x00002F98, 0x004342C8.
//   * 0x003D9E10..0x003D9E2C: `*(u32*)(object+0x3048) = 0`, then
//     0x00227220(object) and 0x003DAABC(object), in that order.
//   * 0x003D9E30..0x003D9E78: 11 entries of 0x8C bytes at object+0x25C0.
//     Per entry: byte +0x00 = 0xFF; 0x002C4B30(entry+0x08, 0x80) zeroes the
//     0x80-byte block; a non-null pointer at +0x04 is passed to 0x002C4360 and
//     cleared; byte +0x88 = 0.  The bound is signed `cmp r5,#0xb` / `blt`.
//   * 0x003D9E7C..0x003D9E9C: if object+0x1CF8 is non-null, call its virtual
//     slot 1 (`*[obj]` is the vtable, `[vtable+4]` the target, receiver = obj)
//     and clear the slot.  The concrete target is unresolved; the call is
//     reproduced through the observed vtable offset.
//   * 0x003D9EA0..0x003D9EE0: 0x0022788C(object),
//     `*(u32*)(object+0x2F98) = 0`, 0x0024DE78(), 0x00262C64(), then if the
//     global pointer at 0x004342C8 is non-null clear bit 27 (0x08000000) of
//     its u32 at +0x634, and finally 0x0027E094(object).
//     The two no-argument helpers ignore r0: at their call sites r0 still
//     holds 0x2F98 (0x003D9EAC) and the return of 0x0024DE78 respectively.
//   * 0x003D9EE4..0x003D9F58: 50 entries of 40 bytes at object+0x190.
//     Load +0x20 first (virtual object), then store +0x04 = -1,
//     +0x24 = 0, +0x08 = -1, +0x1C = 0.  If +0x20 is non-null call its
//     virtual slot 1 and then set +0x20 = 0.  Re-load +0x00 (the virtual call
//     may have rewritten it); when non-null, read `[[ptr+8]+0x0C]` as a signed
//     word and, when it is >= 0, call 0x00152AF8(ptr), then re-load +0x00 again
//     and call 0x002A7AA0(ptr), and finally set +0x00 = 0.
//   * 0x003D9F5C..0x003D9F90: 50 entries of 48 bytes at object+0x1398.
//     Store +0x00 = -1, +0x04 = 0, call 0x00241E88(entry+0x08), then store
//     +0x2C = 0 (the original increments the index before that store, but the
//     entry base register is unchanged).  Bound 0x32.
//
// Return value: none.  The caller (e.g. 0x002C9F7C) frees `object` itself after
// this body returns, so this is the destructor/clear body, not a deallocator.
namespace func_3d9e10 {

// Scalar words cleared at the start and in the middle of the teardown.
constexpr u32 kTopZeroWord = 0x3048;    // literal 0x00003048 (0x003D9F94)
constexpr u32 kLowZeroWord = 0x2F98;    // literal 0x00002F98 (0x003D9F98)

// First owned array: 11 entries of 0x8C bytes at +0x25C0 (0x003D9E38..E78).
constexpr u32 kPoolOffset = 0x25C0;     // `add r4,r6,#0x25c0`
constexpr u32 kPoolStride = 0x8C;       // 7*i + 28*i = 35*i, then lsl #2
constexpr s32 kPoolCount = 11;          // `cmp r5,#0xb`
constexpr u32 kPoolStateByte = 0x00;    // `strb r8,[r4]`
constexpr u8 kPoolStateDead = 0xFF;     // r8 = 0xFF at 0x003D9E34
constexpr u32 kPoolPointerOffset = 0x04;  // `ldr/str [r4,#4]`
constexpr u32 kPoolBlockOffset = 0x08;    // `add r0,r4,#8`
constexpr u32 kPoolBlockSize = 0x80;      // r1 = 0x80 at 0x003D9E3C
constexpr u32 kPoolTailByte = 0x88;       // `strb r7,[r4,#0x88]`

// Optional reference-counted subobject released through its vtable.
constexpr u32 kMidSubobjectSlot = 0x1CF8;  // `add r4,r6,#0x1c00; add #0xf8`

// Global graphics pointer and the controlled flag at +0x634 (0x003D9EC0).
constexpr u32 kGlobalPointer = 0x004342C8;  // literal 0x004342C8 (0x003D9F9C)
constexpr u32 kGlobalFlagsOffset = 0x634;   // `ldr r1,[r0,#0x634]`
constexpr u32 kGlobalClearBit = 0x08000000; // `bic r1,r1,#0x8000000`

// Second owned array: 50 entries of 40 bytes at +0x190 (0x003D9EEC..F58).
constexpr u32 kObjectOffset = 0x190;
constexpr u32 kObjectStride = 40;        // 5*i, then lsl #3
constexpr s32 kObjectCount = 50;         // `cmp r5,#0x32`
constexpr u32 kObjectPrimaryOffset = 0x00;
constexpr u32 kObjectMinusOneA = 0x04;
constexpr u32 kObjectMinusOneB = 0x08;
constexpr u32 kObjectZeroA = 0x1C;
constexpr u32 kObjectSecondaryOffset = 0x20;  // `ldr r0,[r0,#0x1b0]`
constexpr u32 kObjectZeroB = 0x24;
constexpr u32 kObjectLinkOffset = 0x08;       // `ldr r1,[r0,#8]`
constexpr u32 kObjectLinkStateOffset = 0x0C;  // `ldr r1,[r1,#0xc]`
constexpr u32 kAllOnes = 0xFFFFFFFF;     // `mvn r8,#0` at 0x003D9EE8

// Third owned array: 50 entries of 48 bytes at +0x1398 (0x003D9F60..F8C).
constexpr u32 kTailOffset = 0x1398;      // `add r0,r6,#0x1000; add #0x3a0`
constexpr u32 kTailStride = 48;          // 3*i, then lsl #4
constexpr s32 kTailCount = 50;           // `cmp r4,#0x32`
constexpr u32 kTailMinusOne = 0x00;
constexpr u32 kTailZeroA = 0x04;
constexpr u32 kTailSubobject = 0x08;     // r0 = entry + 0x13A0 - 0x1398
constexpr u32 kTailZeroB = 0x2C;         // entry + 0x13C4 - 0x1398

}  // namespace func_3d9e10

// Direct callees.  Every one is an existing raw-ARM body in this repository.
extern "C" void script_vm_func_00227220(void* object);
extern "C" void engine_func_003daabc(void* object);
extern "C" void engine_func_002c4b30(void* destination, u32 size);
extern "C" void engine_func_002c4360(void* block);
extern "C" void engine_func_0022788c(void* object);
extern "C" void engine_func_0024de78(void);
extern "C" void ui_func_00262c64(void);
extern "C" void script_vm_func_0027e094(void* object);
extern "C" void script_vm_func_00152af8(void* object);
extern "C" void script_vm_func_002a7aa0(void* object);
extern "C" void camp_func_00241e88(void* object);

namespace {

// `ldr r1,[r0]; ldr r1,[r1,#4]; blx r1` (0x003D9E90 and 0x003D9F14): virtual
// slot 1.  The concrete target lives in the object's vtable and is not
// resolvable statically; the test installs a deterministic slot.
void CallVirtualSlot1(void* object) {
    using VirtualFn = void (*)(void*);
    VirtualFn* const vtable = *reinterpret_cast<VirtualFn**>(object);
    vtable[1](object);
}

// `ldr r1,[r0,#8]; ldr r1,[r1,#0xc]; cmp r1,#0` (0x003D9F30..F3C): the
// second-level word is compared as signed.  A null link word faults exactly
// like the original.
bool ReleaseStateIsNonNegative(void* object) {
    const u32* const link = *reinterpret_cast<u32* const*>(
        static_cast<u8*>(object) + func_3d9e10::kObjectLinkOffset);
    const s32 state = *reinterpret_cast<const s32*>(
        reinterpret_cast<const u8*>(link) +
        func_3d9e10::kObjectLinkStateOffset);
    return state >= 0;
}

}  // namespace

extern "C" void script_vm_func_003d9e10(void* object) {
    u8* const base = static_cast<u8*>(object);

    // 0x003D9E10..0x003D9E2C: top-level word and two context resets.
    *reinterpret_cast<u32*>(base + func_3d9e10::kTopZeroWord) = 0;
    script_vm_func_00227220(base);
    engine_func_003daabc(base);

    // 0x003D9E30..0x003D9E78: 11-entry owned-block array at +0x25C0.
    for (u32 i = 0; i < static_cast<u32>(func_3d9e10::kPoolCount); ++i) {
        u8* const entry =
            base + func_3d9e10::kPoolOffset + i * func_3d9e10::kPoolStride;
        entry[func_3d9e10::kPoolStateByte] = func_3d9e10::kPoolStateDead;
        engine_func_002c4b30(entry + func_3d9e10::kPoolBlockOffset,
                            func_3d9e10::kPoolBlockSize);

        void* const block = *reinterpret_cast<void**>(
            entry + func_3d9e10::kPoolPointerOffset);
        if (block != nullptr) {
            engine_func_002c4360(block);
            *reinterpret_cast<void**>(
                entry + func_3d9e10::kPoolPointerOffset) = nullptr;
        }
        entry[func_3d9e10::kPoolTailByte] = 0;
    }

    // 0x003D9E7C..0x003D9E9C: optional virtual subobject at +0x1CF8.
    u8* const mid_slot = base + func_3d9e10::kMidSubobjectSlot;
    void* const mid = *reinterpret_cast<void**>(mid_slot);
    if (mid != nullptr) {
        CallVirtualSlot1(mid);
        *reinterpret_cast<void**>(mid_slot) = nullptr;
    }

    // 0x003D9EA0..0x003D9EE0: context reset, global cleanups, global flag.
    engine_func_0022788c(base);
    *reinterpret_cast<u32*>(base + func_3d9e10::kLowZeroWord) = 0;
    engine_func_0024de78();
    ui_func_00262c64();

    void* const global =
        *reinterpret_cast<void* const*>(func_3d9e10::kGlobalPointer);
    if (global != nullptr) {
        u32* const flags = reinterpret_cast<u32*>(
            static_cast<u8*>(global) + func_3d9e10::kGlobalFlagsOffset);
        *flags &= ~func_3d9e10::kGlobalClearBit;
    }
    script_vm_func_0027e094(base);

    // 0x003D9EE4..0x003D9F58: 50-entry 40-byte array at +0x190.  The +0x20
    // pointer is loaded before the field stores; the +0x00 pointer is loaded
    // only after the +0x20 virtual call, and re-loaded again after the
    // conditional 0x00152AF8 call.
    for (u32 i = 0; i < static_cast<u32>(func_3d9e10::kObjectCount); ++i) {
        u8* const entry =
            base + func_3d9e10::kObjectOffset + i * func_3d9e10::kObjectStride;
        void* const secondary = *reinterpret_cast<void**>(
            entry + func_3d9e10::kObjectSecondaryOffset);

        *reinterpret_cast<u32*>(entry + func_3d9e10::kObjectMinusOneA) =
            func_3d9e10::kAllOnes;
        *reinterpret_cast<u32*>(entry + func_3d9e10::kObjectZeroB) = 0;
        *reinterpret_cast<u32*>(entry + func_3d9e10::kObjectMinusOneB) =
            func_3d9e10::kAllOnes;
        *reinterpret_cast<u32*>(entry + func_3d9e10::kObjectZeroA) = 0;

        if (secondary != nullptr) {
            CallVirtualSlot1(secondary);
            *reinterpret_cast<void**>(
                entry + func_3d9e10::kObjectSecondaryOffset) = nullptr;
        }

        void* const primary = *reinterpret_cast<void**>(
            entry + func_3d9e10::kObjectPrimaryOffset);
        if (primary != nullptr) {
            if (ReleaseStateIsNonNegative(primary)) {
                script_vm_func_00152af8(primary);
            }
            void* const reloaded = *reinterpret_cast<void**>(
                entry + func_3d9e10::kObjectPrimaryOffset);
            script_vm_func_002a7aa0(reloaded);
            *reinterpret_cast<void**>(
                entry + func_3d9e10::kObjectPrimaryOffset) = nullptr;
        }
    }

    // 0x003D9F5C..0x003D9F90: 50-entry 48-byte array at +0x1398.
    for (u32 i = 0; i < static_cast<u32>(func_3d9e10::kTailCount); ++i) {
        u8* const entry =
            base + func_3d9e10::kTailOffset + i * func_3d9e10::kTailStride;
        *reinterpret_cast<u32*>(entry + func_3d9e10::kTailMinusOne) =
            func_3d9e10::kAllOnes;
        *reinterpret_cast<u32*>(entry + func_3d9e10::kTailZeroA) = 0;
        camp_func_00241e88(entry + func_3d9e10::kTailSubobject);
        *reinterpret_cast<u32*>(entry + func_3d9e10::kTailZeroB) = 0;
    }
}

// DECOMP_FUNC(0x003dff3c, 400)
//
// Emits a ten- or fourteen-word rendering record from a small source structure
// and optionally hands it to the shared continuation at 0x0022673C.
//
// Recovered contract (ARM 0x003DFF3C..0x003E00AB, literal pool 0x003E00AC):
//   * `object` is the source structure (kept in r12 for the whole body),
//     `out` is the word cursor, `submit` (r2) selects the tail call and
//     `extra` (r3) selects four additional leading words.
//   * `object[0]` gates the complete packing block: when zero no word is
//     written, but the tail call still happens.
//   * The fixed leading words are 0x00E40103 then 0x00010100.  When
//     `extra != 0` four more words follow: 0, 0x00200080, 0, 0.
//   * `object+0x04` is converted to a 24-bit truncating fixed-point value
//     (see ToFixed24): the original tests `v > 0.0f` with VCMPE, rejects
//     float exponents of 0xFF (infinity/NaN), scales by 2^24 with VMUL,
//     saturates to 0x00FFFFFF when the scaled bit pattern is >= 0x4B800000
//     and otherwise uses VCVT.U32.F32 (round towards zero).  Every rejected
//     input yields 0.  Bit 0 of the value is then replaced by
//     `object[1] == 0 ? 1 : 0`; the word 0x000F008B follows.
//   * The word after that packs two IEEE binary16 halves produced by the
//     truncating conversion in ToHalf: bits 0..15 hold
//     `object+0x0C + object+0x10`, bits 16..31 hold `-(object+0x0C)`.
//     The final word is 0x000F0130.
//   * `submit == 0` returns the advanced cursor; otherwise the routine tail
//     calls 0x0022673C with (*(u32*)(object+0x14) + 0x7C, cursor, 1) and
//     forwards its return value.
//
// 0x0022673C is a separate entry point that the ledger folds into
// func_00226690 (its prologue/`bx lr` pair at 0x22673C/0x22679C is distinct
// from 0x00226690's own return at 0x226730); it is declared below.
namespace record_dff3c {

// Source-structure offsets (all reached through the r12 copy of `object`).
constexpr u32 kGateByte = 0x00;              // ldrb [ip] (0x003DFF44)
constexpr u32 kHalfFlagByte = 0x01;          // ldrb [ip,#1] (0x003DFFC4)
constexpr u32 kFixedValue = 0x04;            // vldr s0,[ip,#4] (0x003DFF7C)
constexpr u32 kSecondValue = 0x0C;           // vldr s1,[ip,#0xc] (0x003DFFEC)
constexpr u32 kThirdValue = 0x10;            // vldr s0,[ip,#0x10] (0x003DFFE8)
constexpr u32 kObjectPointer = 0x14;         // ldr r0,[ip,#0x14] (0x003E0094)
constexpr u32 kTailBias = 0x7C;              // add r0,r0,#0x7c (0x003E00A0)

// Fixed output words (literal pool 0x003E00AC..0x003E00C8).
constexpr u32 kHeaderWord0 = 0x00E40103;     // 0x003E00AC
constexpr u32 kHeaderWord1 = 0x00010100;     // 0x003E00B0
constexpr u32 kExtraWord = 0x00200080;       // 0x003E00B4
constexpr u32 kFixedWord0 = 0x000F008B;      // 0x003E00C4
constexpr u32 kFixedWord1 = 0x000F0130;      // 0x003E00C8

// 0x003DFF80/0x003E00B8 compare against +0.0f; 0x003DFFA8/0x003E00BC
// multiply by 2^24; 0x003DFFA4/0x003E00C0 is the raw bit pattern of 2^24.
constexpr f32 kPositiveZero = 0.0f;
constexpr f32 kFixedScale = 16777216.0f;
constexpr u32 kFixedScaleBits = 0x4B800000u;

// `mvnle r0,#0xff000000` (0x003DFFBC) saturates to the 24-bit maximum.
constexpr u32 kFixedSaturated = 0x00FFFFFFu;

// ToHalf exponent rebase/bias: `sub r3,r3,#0x70` (0x003E0008/0x003E004C).
constexpr u32 kHalfBias = 0x70;

// The parenthesised low bit is the only rounding the original performs.
constexpr u32 kFixedMask = ~1u;
constexpr u32 kHalfMantissaMask = 0x3FFu;

}  // namespace record_dff3c

// Tail continuation at 0x0022673C (see the comment above).
extern "C" u32 func_0022673c(u32 object, u32* out, u32 mode);

namespace {

inline u32 FloatBits(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline f32 ReadF32(const u8* base, u32 offset) {
    f32 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

inline u32 ReadU32(const u8* base, u32 offset) {
    u32 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

// 0x003DFF7C..0x003DFFC0: VCMPE/VMUL/VCVT.U32.F32 24-bit conversion.
u32 ToFixed24(f32 value) {
    const u32 bits = FloatBits(value);

    // `vcmpe.f32 s0,#0.0` + `bls`: false for every value <= 0 and for NaN,
    // while the unordered case is caught by the exponent test below.
    if (!(value > record_dff3c::kPositiveZero)) {
        return 0;
    }
    if (((bits << 1) >> 24) == 0xFFu) {  // `cmp #0xff,r3,lsr #24`
        return 0;
    }

    const f32 scaled = value * record_dff3c::kFixedScale;
    // `cmp r3,r0` is a signed compare of the two raw bit patterns; both
    // operands are non-negative here, so the ordering is the same.
    if (!(FloatBits(scaled) < record_dff3c::kFixedScaleBits)) {
        return record_dff3c::kFixedSaturated;
    }
    return static_cast<u32>(scaled);  // VCVT.U32.F32 (round towards zero)
}

// 0x003DFFDC..0x003E0030 and 0x003E0034..0x003E0074: the shared, unrounded
// binary16 conversion.  `+/-0` and every value whose biased exponent is below
// 0x70 collapse to a signed zero; larger values keep the top 10 mantissa bits
// and lose the excess exponent bits through the final `uxth`.
u16 ToHalf(f32 value) {
    const u32 bits = FloatBits(value);
    const u32 sign = (bits >> 31) << 15;
    if ((bits & 0x7FFFFFFFu) == 0) {  // `bics r3,r0,#0x80000000`
        return static_cast<u16>(sign);
    }
    const u32 exponent = (bits << 1) >> 24;
    const s32 rebased = static_cast<s32>(exponent) -
                        static_cast<s32>(record_dff3c::kHalfBias);
    if (rebased < 0) {  // `cmp r3,#0` + `blt`
        return static_cast<u16>(sign);
    }
    return static_cast<u16>(
        (static_cast<u32>(rebased) << 10) |
        ((bits >> 13) & record_dff3c::kHalfMantissaMask) | sign);
}

}  // namespace

extern "C" u32 func_003dff3c(const u8* object, u32* out, u32 submit, u32 extra) {
    u32* cursor = out;

    // 0x003DFF3C..0x003DFF4C: byte-0 gate.
    if (object[record_dff3c::kGateByte] != 0) {
        // 0x003DFF50..0x003DFF60: fixed header words.
        *cursor++ = record_dff3c::kHeaderWord0;
        *cursor++ = record_dff3c::kHeaderWord1;

        // 0x003DFF64..0x003DFF78: optional four-word extension.
        if (extra != 0) {
            *cursor++ = 0;
            *cursor++ = record_dff3c::kExtraWord;
            *cursor++ = 0;
            *cursor++ = 0;
        }

        // 0x003DFF7C..0x003DFFDC: 24-bit value, flag bit, fixed word.
        const u32 fixed = ToFixed24(ReadF32(object, record_dff3c::kFixedValue));
        const u32 low_bit = (object[record_dff3c::kHalfFlagByte] == 0) ? 1u : 0u;
        *cursor++ = (fixed & record_dff3c::kFixedMask) | low_bit;
        *cursor++ = record_dff3c::kFixedWord0;

        // 0x003DFFE8..0x003E0084: packed half pair and closing word.  The
        // two VFP loads happen before the add, exactly as in the original.
        const f32 second = ReadF32(object, record_dff3c::kSecondValue);
        const f32 third = ReadF32(object, record_dff3c::kThirdValue);
        const u32 sum_half = ToHalf(second + third);
        const u32 negated_half = ToHalf(-second);
        *cursor++ = sum_half | (negated_half << 16);
        *cursor++ = record_dff3c::kFixedWord1;
    }

    // 0x003E0088..0x003E00A8: return the cursor or forward to 0x0022673C.
    if (submit == 0) {
        return reinterpret_cast<u32>(cursor);
    }
    const u32 continuation =
        ReadU32(object, record_dff3c::kObjectPointer) + record_dff3c::kTailBias;
    return func_0022673c(continuation, cursor, 1);
}

// ---------------------------------------------------------------------------
// 0x00297C9C -- preset the map-interface record block owned by the object
// published through 0x00447A78 (`g_MapIfWork` in include/engine/map_runtime.h).
//
// ARM 0x00297C9C..0x00297E2F: 92 instructions, 36 trailing constant-pool bytes.
// No calls, no indirect branches, no stack arguments.
//
// Record contract recovered from the addressing (`add r0, r2, r0, lsl #2` after
// `mul r0, r0, #0x65`, then `strb r1, [r0, #0x1d0]!`):
//   * 0x00447A78 holds a pointer.  The routine dereferences it once and never
//     reads the incoming r0, so the caller's argument is dead.
//   * A record is 0x194 (404) bytes.  Record i of the sweep lives at
//     base + i*404 + 0x1D0; the `cmp r3,#0x80` / `blt` loop runs i = 0..0x7F,
//     covering +0x1D0..+0xCBD0.
//   * The element at +0x03C is also exactly 0x194 bytes long (+0x3C + 0x194 =
//     +0x1D0) and receives the same field offsets with different values, so the
//     region is 129 contiguous records whose first element is a distinct preset.
//   * Widths: +0x00, +0x40, +0x41, +0x42 and +0x4C are byte stores, +0x0C,
//     +0x28, +0x2A and +0x2C are halfword stores, +0x30/+0x34/+0x38/+0x3C,
//     +0x48, +0x5C..+0x80 and +0x8C..+0xBC are VFP singles, everything else is
//     a 32-bit word store.
//   * The 128 swept records receive 700/300/2500 at +0x34/+0x38/+0x3C,
//     1150 at +0x5C and +0x68, 150 at +0x60 and +0x6C, 25 at +0x78/+0x7C,
//     0xFFFFFFFF at +0x18 and +0x80, and 0 everywhere else it touches.
//   * The +0x3C element instead receives 50 at +0x78/+0x7C, 0 at +0x5C..+0x74
//     and +0x30, 0xFFFFFFFF at +0x18 and +0x80, and leaves the remaining record
//     fields at their previous contents (only the listed fields are written).
//   * The `stm` at 0x00297E00 copies the just-stored zero bits of +0x5C/+0x60
//     (and a VFP zero) into +0x68/+0x6C/+0x70; the three stores are plain zero.
//   * Only r4 is callee-saved (`str r4, [sp, #-4]!` / `pop {r4}`).  The final
//     `ldm r0, {r0, r3}` reloads the zeroed +0x5C word, so the register image
//     returns r0 = 0; no reconstructed caller consumes that value.
// ---------------------------------------------------------------------------
namespace func_297c9c {

constexpr u32 kMapIfWork = 0x00447A78;  // pointer to the host block (0x00297C9C)
constexpr u32 kRecordCount = 0x80;      // `mov r4,#0x65`, `cmp r3,#0x80`
constexpr u32 kRecordSize = 0x194;      // 0x65 words; +0x3C + 0x194 = +0x1D0
constexpr u32 kRecordBase = 0x1D0;      // `strb r1, [r0, #0x1d0]!`
constexpr u32 kPresetBase = 0x03C;      // `strb r1, [r2, #0x3c]!`

constexpr f32 kZero = 0.0f;             // literal 0x00000000 (0x00297E1C)
constexpr f32 kValue25 = 25.0f;         // literal 0x41C80000 (0x00297E20)
constexpr f32 kValue50 = 50.0f;         // literal 0x42480000 (0x00297E2C)
constexpr f32 kValue150 = 150.0f;       // literal 0x43160000 (0x00297E28)
constexpr f32 kValue300 = 300.0f;       // literal 0x43960000 (0x00297E14)
constexpr f32 kValue700 = 700.0f;       // literal 0x442F0000 (0x00297E10)
constexpr f32 kValue1150 = 1150.0f;     // literal 0x448FC000 (0x00297E24)
constexpr f32 kValue2500 = 2500.0f;     // literal 0x451C4000 (0x00297E18)
constexpr u32 kUnset = 0xFFFFFFFFu;     // `mvn ip, #0` (0x00297CCC)

// 0x194-byte record.  Only the offsets the init code proves are named.
struct MapIfRecord {
    u8  field_000;           // +0x000: strb 0 (sweep and preset)
    u8  pad_001[0x03];
    u32 field_004;           // +0x004: str 0 (sweep only)
    u32 field_008;           // +0x008: str 0 (sweep only)
    u16 field_00c;           // +0x00C: strh 0 (sweep only)
    u8  pad_00e[0x02];
    u32 field_010;           // +0x010: str 0 (sweep and preset)
    u32 field_014;           // +0x014: str 0 (sweep and preset)
    u32 field_018;           // +0x018: str 0xFFFFFFFF (sweep and preset)
    u32 field_01c;           // +0x01C: str 0 (sweep and preset)
    u8  pad_020[0x08];
    u16 field_028;           // +0x028: strh 0 (sweep only)
    u16 field_02a;           // +0x02A: strh 0 (sweep only)
    u16 field_02c;           // +0x02C: strh 0 (sweep only)
    u8  pad_02e[0x02];
    f32 field_030;           // +0x030: 0 (sweep and preset)
    f32 field_034;           // +0x034: 700 (sweep only)
    f32 field_038;           // +0x038: 300 (sweep only)
    f32 field_03c;           // +0x03C: 2500 (sweep only)
    u8  field_040;           // +0x040: strb 0 (sweep and preset)
    u8  field_041;           // +0x041: strb 0 (sweep and preset)
    u8  field_042;           // +0x042: strb 0 (sweep only)
    u8  pad_043[0x01];
    u32 field_044;           // +0x044: str 0 (sweep only)
    f32 field_048;           // +0x048: 0 (sweep only)
    u8  field_04c;           // +0x04C: strb 0 (sweep only)
    u8  pad_04d[0x0f];
    f32 field_05c;           // +0x05C: 1150 sweep, 0 preset
    f32 field_060;           // +0x060: 150 sweep, 0 preset
    f32 field_064;           // +0x064: 0 (sweep and preset)
    f32 field_068;           // +0x068: 1150 sweep, 0 preset
    f32 field_06c;           // +0x06C: 150 sweep, 0 preset
    f32 field_070;           // +0x070: 0 (sweep and preset)
    f32 field_074;           // +0x074: 0 (sweep and preset)
    f32 field_078;           // +0x078: 25 sweep, 50 preset
    f32 field_07c;           // +0x07C: 25 sweep, 50 preset
    u32 field_080;           // +0x080: 0xFFFFFFFF (sweep and preset)
    u8  pad_084[0x08];
    f32 field_08c;           // +0x08C: 0 (sweep only)
    f32 field_090;           // +0x090: 0 (sweep only)
    f32 field_094;           // +0x094: 0 (sweep only)
    f32 field_098;           // +0x098: 0 (sweep only)
    f32 field_09c;           // +0x09C: 0 (sweep only)
    f32 field_0a0;           // +0x0A0: 0 (sweep only)
    f32 field_0a4;           // +0x0A4: 0 (sweep only)
    f32 field_0a8;           // +0x0A8: 0 (sweep only)
    f32 field_0ac;           // +0x0AC: 0 (sweep only)
    f32 field_0b0;           // +0x0B0: 0 (sweep only)
    f32 field_0b4;           // +0x0B4: 0 (sweep only)
    f32 field_0b8;           // +0x0B8: 0 (sweep only)
    f32 field_0bc;           // +0x0BC: 0 (sweep only)
    u8  pad_0c0[0xc4];
    u32 field_184;           // +0x184: str 0 (sweep only)
    u32 field_188;           // +0x188: str 0 (sweep only)
    u32 field_18c;           // +0x18C: str 0 (sweep only)
    u32 field_190;           // +0x190: str 0 (sweep and preset)
};
static_assert(offsetof(MapIfRecord, field_004) == 0x004);
static_assert(offsetof(MapIfRecord, field_00c) == 0x00C);
static_assert(offsetof(MapIfRecord, field_010) == 0x010);
static_assert(offsetof(MapIfRecord, field_018) == 0x018);
static_assert(offsetof(MapIfRecord, field_028) == 0x028);
static_assert(offsetof(MapIfRecord, field_030) == 0x030);
static_assert(offsetof(MapIfRecord, field_034) == 0x034);
static_assert(offsetof(MapIfRecord, field_040) == 0x040);
static_assert(offsetof(MapIfRecord, field_042) == 0x042);
static_assert(offsetof(MapIfRecord, field_044) == 0x044);
static_assert(offsetof(MapIfRecord, field_048) == 0x048);
static_assert(offsetof(MapIfRecord, field_04c) == 0x04C);
static_assert(offsetof(MapIfRecord, field_05c) == 0x05C);
static_assert(offsetof(MapIfRecord, field_080) == 0x080);
static_assert(offsetof(MapIfRecord, field_08c) == 0x08C);
static_assert(offsetof(MapIfRecord, field_0bc) == 0x0BC);
static_assert(offsetof(MapIfRecord, field_184) == 0x184);
static_assert(offsetof(MapIfRecord, field_190) == 0x190);
static_assert(sizeof(MapIfRecord) == kRecordSize);

// Observed prefix of the host object: one 0x194-byte preset element at +0x3C
// followed by the 0x80 swept elements at +0x1D0 (ending at +0xCBD0, the
// `field_cbd0` marker in include/engine/map_runtime.h).
struct MapIfRecordBlock {
    u8 pad_000[kPresetBase];
    MapIfRecord preset;
    MapIfRecord records[kRecordCount];
};
static_assert(offsetof(MapIfRecordBlock, preset) == kPresetBase);
static_assert(offsetof(MapIfRecordBlock, records) == kRecordBase);
static_assert(sizeof(MapIfRecordBlock) == 0xCBD0);

}  // namespace func_297c9c

// DECOMP_FUNC(0x00297c9c, 404)
extern "C" u32 script_vm_func_00297c9c() {
    using namespace func_297c9c;

    MapIfRecordBlock* const host =
        *reinterpret_cast<MapIfRecordBlock**>(kMapIfWork);

    // 0x00297CD0..0x00297DA8: the 0x80 swept records.  Store order follows the
    // listing; the fields of one record never overlap, so the final image is
    // independent of that order.
    for (s32 index = 0; index < static_cast<s32>(kRecordCount); ++index) {
        MapIfRecord& record = host->records[index];
        record.field_000 = 0;                    // 0x00297CE8
        record.field_004 = 0;                    // 0x00297CF0
        record.field_008 = 0;                    // 0x00297CF4
        record.field_00c = 0;                    // 0x00297CF8
        record.field_028 = 0;                    // 0x00297CFC
        record.field_02a = 0;                    // 0x00297D00
        record.field_02c = 0;                    // 0x00297D04
        record.field_034 = kValue700;             // 0x00297D08
        record.field_038 = kValue300;             // 0x00297D0C
        record.field_03c = kValue2500;            // 0x00297D10
        record.field_040 = 0;                    // 0x00297D14
        record.field_010 = 0;                    // 0x00297D18
        record.field_190 = 0;                    // 0x00297D1C
        record.field_014 = 0;                    // 0x00297D20
        record.field_018 = kUnset;               // 0x00297D20
        record.field_01c = 0;                    // 0x00297D24
        record.field_030 = kZero;                // 0x00297D28
        record.field_078 = kValue25;              // 0x00297D2C
        record.field_07c = kValue25;              // 0x00297D30
        record.field_080 = kUnset;               // 0x00297D34
        record.field_08c = kZero;                // 0x00297D38
        record.field_041 = 0;                    // 0x00297D3C
        record.field_05c = kValue1150;            // 0x00297D40
        record.field_042 = 0;                    // 0x00297D44
        record.field_044 = 0;                    // 0x00297D48
        record.field_048 = kZero;                // 0x00297D4C
        record.field_060 = kValue150;             // 0x00297D50
        record.field_064 = kZero;                // 0x00297D54
        record.field_04c = 0;                    // 0x00297D58
        record.field_074 = kZero;                // 0x00297D5C
        record.field_090 = kZero;                // 0x00297D60
        record.field_094 = kZero;                // 0x00297D64
        record.field_098 = kZero;                // 0x00297D68
        record.field_09c = kZero;                // 0x00297D6C
        record.field_0a0 = kZero;                // 0x00297D70
        record.field_0a4 = kZero;                // 0x00297D74
        record.field_0a8 = kZero;                // 0x00297D78
        record.field_0ac = kZero;                // 0x00297D7C
        record.field_0b0 = kZero;                // 0x00297D80
        record.field_0b4 = kZero;                // 0x00297D84
        record.field_0b8 = kZero;                // 0x00297D88
        record.field_0bc = kZero;                // 0x00297D8C
        record.field_184 = 0;                    // 0x00297D94
        record.field_188 = 0;                    // 0x00297D98
        record.field_18c = 0;                    // 0x00297D9C
        record.field_068 = kValue1150;            // 0x00297DA4
        record.field_06c = kValue150;             // 0x00297DA4
        record.field_070 = kZero;                // 0x00297DA4
    }

    // 0x00297DAC..0x00297E00: the single +0x3C element.  Only the fields named
    // here are touched; the rest of the element keeps its prior contents.
    MapIfRecord& preset = host->preset;
    preset.field_000 = 0;                        // 0x00297DAC
    preset.field_040 = 0;                        // 0x00297DB4
    preset.field_018 = kUnset;                   // 0x00297DB8
    preset.field_05c = kZero;                    // 0x00297DBC
    preset.field_010 = 0;                        // 0x00297DC0
    preset.field_190 = 0;                        // 0x00297DC4
    preset.field_060 = kZero;                    // 0x00297DC8
    preset.field_064 = kZero;                    // 0x00297DCC
    preset.field_01c = 0;                        // 0x00297DD8
    preset.field_014 = 0;                        // 0x00297DE0
    preset.field_030 = kZero;                    // 0x00297DE4
    preset.field_078 = kValue50;                 // 0x00297DE8
    preset.field_07c = kValue50;                 // 0x00297DEC
    preset.field_080 = kUnset;                   // 0x00297DF0
    preset.field_041 = 0;                        // 0x00297DF4
    preset.field_074 = kZero;                    // 0x00297DF8
    preset.field_068 = kZero;                    // 0x00297E00
    preset.field_06c = kZero;                    // 0x00297E00
    preset.field_070 = kZero;                    // 0x00297E00

    return 0;
}

// DECOMP_FUNC(0x0032bc14, 404)
//
// Engine wait/step loop over the two global engine objects at 0x004C3AF8 and
// 0x004C3B20.  Each iteration probes the context object, compares the 64-bit
// value returned by 0x00351208 with the baseline stored at 0x0044D020+0x08
// (and with six times that baseline), runs the matching transition helpers,
// sleeps through 0x00351698 and exits when the accumulated flags are set or
// the context state is 1 or 7.
//
// Recovered contract (ARM 0x0032BC14..0x0032BDA7):
//   * r0 is caller-supplied and never read: the original overwrites it with
//     0x004C3AF8 before the first call.  The only caller (0x001DD5A8) passes
//     an unrelated per-frame counter in r0.
//   * r4 means "the byte at 0x0044D020 was nonzero in some iteration"; r5
//     means "the six-times-baseline check took its overdue (non-negative
//     high-word) path".  Both flags persist across loop iterations, and the
//     loop ends when either is set or the state word is 1 or 7.
//   * Return 1 only when r5 is set.  Otherwise 0x00350530 is called and 0 is
//     returned; r4 alone still forces the 0x00350530 call.
//   * All callee-saved registers are preserved; there are no stack arguments
//     and no indirect calls.
//
// The 12 trailing bytes at 0x0032BD9C are the literal pool read by `ldr`
// (0x0044D020, 0x004C3AF8, 0x004C3B20).

namespace engine_0032bc14 {

// Literal-pool constants (0x0032BD9C..0x0032BDA4).
constexpr u32 kStatusAddress = 0x0044D020;    // `ldrb r0, [r6]`
constexpr u32 kTaskObjectAddress = 0x004C3AF8;  // first/second stage object
constexpr u32 kContextAddress = 0x004C3B20;   // engine task context
constexpr u32 kBaselineOffset = 0x08;         // `ldrd r2, r3, [r6, #8]`
constexpr u32 kStateOffset = 0x0C;            // `ldr r0, [r0, #0xc]`
constexpr u32 kBaselineScale = 6;             // `mov r7, #6`

// The two globals are instruction literals, not parameters.
inline u8* Global(u32 address) {
    return reinterpret_cast<u8*>(static_cast<std::uintptr_t>(address));
}

// 64-bit baseline owned by the status block.  The original re-reads it with
// `ldrd` for each comparison; volatile keeps both loads distinct.
inline u64 LoadBaseline() {
    return *reinterpret_cast<const volatile u64*>(
        Global(kStatusAddress + kBaselineOffset));
}

// Context state word read after the per-iteration sleep call.
inline u32 LoadContextState() {
    return *reinterpret_cast<const volatile u32*>(
        Global(kContextAddress + kStateOffset));
}

}  // namespace engine_0032bc14

// Direct calls.  Return types record what the callees produce when the
// contract is known; results this caller ignores are left as void.
// 0x0034F878: nonzero when the task object's phase/timestamp state is ready.
// 0x00351028: nonzero when the context probe says the clock is suspended.
// 0x00351208: u64 remaining-time value, 0xFFFFFFFFFFFFFFFF when inactive.
// 0x00350EA8 / 0x00350A64: step-state predicates returning 0 or 1.
// 0x00351698: 16-byte sleeper wrapper; ignores r0, loads 0x0007A120 and
//             tail-calls 0x002BB490 with r1 = 0.
extern "C" s32 func_0034f878(void* object);
extern "C" void func_0011b558(void* object);
extern "C" s32 engine_func_0011b5e8(void* object);
extern "C" s32 engine_func_0011b6a8(void* object);
extern "C" void func_0011b590(void* object);
extern "C" s32 func_00351028(void* object);
extern "C" u64 func_00351208(void* object);
extern "C" void func_0034fe60(void* object);
extern "C" s32 func_00350ea8(void* object);
extern "C" s32 func_00350024(void* object);
extern "C" s32 func_00350a64(void* object);
extern "C" void func_0034f808(void* object);
extern "C" u32 engine_func_0034fc14(void* object);
extern "C" void engine_func_0034fdd8(void* object);
extern "C" void camp_func_00351040(void* object);
extern "C" void func_0034f840(void* object);
extern "C" void nn_sdk_func_00351698(void* object);
extern "C" void func_00350530(void* object);

extern "C" s32 engine_func_0032bc14(void) {
    namespace detail = engine_0032bc14;

    u8* const task_object = detail::Global(detail::kTaskObjectAddress);
    u8* const context = detail::Global(detail::kContextAddress);
    volatile u8* const status_byte = reinterpret_cast<volatile u8*>(
        detail::Global(detail::kStatusAddress));

    // r4 and r5; both survive loop iterations.
    bool status_seen = false;
    bool overdue = false;

    for (;;) {
        // 0x0032BC24..0x0032BC60: one-shot or repeated task-object start.
        if (func_0034f878(task_object) != 0) {
            func_0011b558(task_object);
            engine_func_0011b5e8(context);
            engine_func_0011b6a8(context);
            func_0011b590(task_object);
        }

        // 0x0032BC64..0x0032BCB4: suspended-context handling.  A nonzero
        // probe result skips the whole clock block.
        if (func_00351028(context) == 0) {
            const u64 now = func_00351208(context);
            const u64 baseline = detail::LoadBaseline();

            // Signed 64-bit `now < baseline` (subs/sbcs + blt).
            if (static_cast<s64>(now) < static_cast<s64>(baseline)) {
                if (func_00350ea8(context) != 0) {
                    func_00350024(context);
                }
            } else {
                func_0034fe60(context);
            }
        }

        // 0x0032BCC0..0x0032BD40: overdue check against baseline * 6.
        if (func_00350a64(context) != 0) {
            const u64 now = func_00351208(context);
            const u64 scaled =
                detail::LoadBaseline() * detail::kBaselineScale;

            // `umull`/`mla` build (baseline * 6) modulo 2^64 and the
            // following subs/sbcs/blt is a signed 64-bit comparison.
            if (static_cast<s64>(now) < static_cast<s64>(scaled)) {
                // 0x0032BD24 still tests r1, the high word of the time
                // value returned by 0x00351208: `sbcs r0, r1, r2` wrote the
                // difference into r0, so r1 keeps now's high word.
                if (static_cast<s32>(static_cast<u32>(now >> 32)) >= 0) {
                    overdue = true;
                    camp_func_00351040(context);
                    func_0034f840(task_object);
                }
            } else {
                func_0034f808(task_object);
                engine_func_0034fc14(context);
                engine_func_0034fdd8(context);
            }
        }

        // 0x0032BD44..0x0032BD60: latch the status byte, then sleep.
        if (*status_byte != 0) {
            status_seen = true;
        }
        nn_sdk_func_00351698(context);

        // 0x0032BD60..0x0032BD7C: state read after the sleep.
        const u32 state = detail::LoadContextState();
        if (overdue || status_seen || state == 7 || state == 1) {
            break;
        }
    }

    if (overdue) {
        return 1;
    }
    func_00350530(context);
    return 0;
}

// DECOMP_FUNC(0x00239dec, 408)
//
// Hashes a halfword-keyed record and submits the hash with the record to two
// UI lookup helpers.  The record at r3 holds {u32 seed; u32 count;
// const u16* values}: the hash starts at `seed ^ 0x075BCD15` and then mixes
// every halfword in ascending order with `hash = value ^ ror(hash, 5)`.
//
// Recovered contract (ARM 0x00239DEC..0x00239F77):
//   * r0-r2 are forwarded unchanged to 0x003FC300; r3 is the record pointer.
//   * The element count is materialised as `(s32)(count << 1) >> 1`: the
//     original computes `values + count*2 - values` at 0x00239E0C..0x00239E18
//     and then keeps that doubled value in r11/fp.  A non-positive derived
//     count mixes no elements; a positive count c mixes values[0..c-1].
//   * Each element is a zero-extended `ldrh`.  The halfword buffer and
//     `count*2` (the byte length) are passed in stack arguments 5 and 6, the
//     hash in stack argument 7 (r0-r3 stay context, arg1, arg2, record).
//   * A first-call result whose bit 31 is clear is returned unchanged.  A
//     negative result is returned unchanged unless its bits 10..17 equal 0x11
//     and its bits 0..9 equal 0x6F (the 0xC880446F status: level bit 31,
//     module 0x11, description 0x6F).
//   * Only for that distinguished status is the record hashed again (the
//     fields are re-read after the first call) and 0x003FC46C called with
//     context+0x28, a u32 scratch output, a 0x14-byte scratch output, the
//     record, and the same three stack arguments.
//   * Second-call result bit 31 clear => return 0xE0C04702.  Otherwise the
//     distinguished status => return 0xC8804471, and any other result is
//     returned unchanged.
namespace func_239dec {

constexpr u32 kSeedXor = 0x075BCD15;          // literal at 0x00239F78
constexpr u32 kContextOffset = 0x28;          // `add r0, sl, #0x28`
constexpr u32 kResultAfterSecondSuccess = 0xE0C04702;  // 0x00239F7C
constexpr u32 kResultAfterSecondFailure = 0xC8804471;  // 0x00239F80

// Status layout tested at 0x00239E98..0x00239EB0 and 0x00239F50..0x00239F68.
constexpr u32 kFailureLevel = 0x80000000;     // `ands r1, r0, #0x80000000`
constexpr u32 kModuleMask = 0x0003FC00;       // `and r1, r0, #0x3FC00`
constexpr u32 kModule11 = 0x00004400;         // `cmp r1, #0x11` after `lsr #0xA`
constexpr u32 kDescriptionMask = 0x000003FF;  // lsl #22 / lsr #22
constexpr u32 kDescription6F = 0x0000006F;    // `cmp r1, #0x6F`

// 12-byte record reached through r3 (0x00239E00..0x00239E0C).
struct Record {
    u32 seed;          // +0x00 (r3 from `ldm r3, {r3, lr}`)
    u32 count;         // +0x04 (lr / r5 on the second pass)
    const u16* values; // +0x08 (`ldr r6, [r3, #8]`)
};

}  // namespace func_239dec

// Direct calls; the callees are existing raw-ARM leaf bodies
// (src/engine/leaf_batch38_b.cpp).  Both take seven arguments: the three stack
// words are the hash, the halfword buffer and the byte length.
extern "C" u32 ui_func_003fc300(u32 context, u32 arg1, u32 arg2,
                                func_239dec::Record* record, u32 hash,
                                const u16* values, u32 byte_length);
extern "C" u32 ui_func_003fc46c(u32 context, u32* out_word, void* out_block,
                                func_239dec::Record* record, u32 hash,
                                const u16* values, u32 byte_length);

namespace {

// `add r0, r6, lr, lsl #1; sub fp, r0, r6; add/asr r0, r8, fp, asr #1`
// (0x00239E0C..0x00239E20 and 0x00239E5C): the doubled count is kept modulo
// 2^32 and then sign-shifted back, so only the low 31 bits of `count` decide
// how many elements are mixed.
s32 ElementCount(u32 count) {
    return static_cast<s32>(count << 1) >> 1;
}

// `lsl r0, lr, #1` / `lsl r1, r5, #1` (0x00239E70 and 0x00239F20).
u32 RecordByteLength(const func_239dec::Record& record) {
    return record.count << 1;
}

// Mix loop at 0x00239E24..0x00239E6C (first pass) and
// 0x00239ED4..0x00239F1C (second pass).  `ror #5` is `hash >> 5 | hash << 27`.
u32 HashRecord(const func_239dec::Record& record) {
    u32 hash = record.seed ^ func_239dec::kSeedXor;
    const s32 count = ElementCount(record.count);
    for (s32 i = 0; i < count; ++i) {
        const u32 value = record.values[i];  // zero-extended ldrh
        hash = value ^ ((hash >> 5) | (hash << 27));
    }
    return hash;
}

// Status test: `(r0 >> 10) & 0xFF == 0x11` followed by
// `(r0 << 22) >> 22 == 0x6F`, reached only when bit 31 is set.
bool IsDistinguishedFailure(u32 status) {
    return (status & func_239dec::kFailureLevel) != 0 &&
           (status & func_239dec::kModuleMask) == func_239dec::kModule11 &&
           (status & func_239dec::kDescriptionMask) ==
               func_239dec::kDescription6F;
}

}  // namespace

extern "C" u32 func_00239dec(u32 context, u32 arg1, u32 arg2,
                             func_239dec::Record* record) {
    // 0x00239E00..0x00239E8C: hash, then report context/arg1/arg2 plus the
    // record and the three stack arguments.
    const u32 first_hash = HashRecord(*record);
    const u32 first = ui_func_003fc300(
        context, arg1, arg2, record, first_hash, record->values,
        RecordByteLength(*record));

    // 0x00239E8C..0x00239EB0: success and every non-distinguished failure
    // return the helper result unchanged.
    if ((first & func_239dec::kFailureLevel) == 0) {
        return first;
    }
    if (!IsDistinguishedFailure(first)) {
        return first;
    }

    // 0x00239EB4..0x00239F3C: re-read the record, hash it again and call the
    // second helper with context+0x28 and two stack scratch outputs.
    const u32 second_hash = HashRecord(*record);
    u32 scratch_word;
    u32 scratch_block[5];
    const u32 second = ui_func_003fc46c(
        context + func_239dec::kContextOffset, &scratch_word, scratch_block,
        record, second_hash, record->values, RecordByteLength(*record));

    // 0x00239F40..0x00239F6C.
    if ((second & func_239dec::kFailureLevel) == 0) {
        return func_239dec::kResultAfterSecondSuccess;
    }
    if (!IsDistinguishedFailure(second)) {
        return second;
    }
    return func_239dec::kResultAfterSecondFailure;
}

// DECOMP_FUNC(0x00263ee4, 408)
//
// Builds one script-effect work record and registers its table slot.  Reached
// from the battle effect emitter 0x0027B8CC on the "BOX" path (0x0027C1F4)
// and on the remapped-type "NA" path (0x0027C0EC), and from several battle
// effect helpers.
//
// Recovered contract (ARM 0x00263EE4..0x00264068; the four literal words
// 0x00447A28, 0x004AFD64, +0.0f and 0x004A1264 follow at 0x0026406C):
//   * ABI: r0 = id, r1 = handle, r2 = kind pointer, r3 = type, then fifteen
//     stack words and seven VFP arguments s0..s6.  The prologue spills
//     r0-r3 and d0-d3, then re-reads r0/r1/r2 from the register save area
//     (0x00263FAC..0x00263FD8) while r3 is used directly.  Stack word n is
//     read at the entry value of r13 + 4*n; word 14 is at 0x002640A0.
//   * The work-record index is the pre-call value of the global count at
//     0x00447A2C.  Records are 0x8C bytes at 0x004AFD64 (140*index).
//   * 0x0021C598 (Btl_StatusEffectCalc) receives work+0x5C in r0 and, in the
//     original register image, work+0x08 in r1 and work+0x24 in r2.  Its body
//     overwrites r1-r3 before any read, so only r0 is an argument.  Its return
//     value indexes the 0x178-byte slot array at 0x004A1264 (47*index*8).
//   * The init order into the work record is exactly the store order below:
//     +0x08 = 2; +0x10/+0x0C/+0x14 = s3/s4/s5; +0x28 = type; +0x24 = 1;
//     +0x2C/+0x30/+0x34 = stack words 11/12/13 (raw s7/s8/s9 bits);
//     +0x38..+0x3D = bytes of stack words 2..7; +0x3E = u16 1;
//     +0x40 = work+0x08; +0x70 = work+0x24; +0x68 = work+0x44;
//     +0x44/+0x48/+0x4C = s0/s1/s2; +0x50/+0x58 = +0.0f; +0x54 = s6;
//     +0x64 = kind.
//   * 0x002526FC (slot allocator) receives r0 = id, r1 = stack word 0,
//     r2 = stack word 1, r3 = stack word 14 and s0..s3 = s0,s1,s2,s6.
//     The original leaves s4..s7 untouched; the callee reads only s0..s3.
//   * Slot stores, in original order: +0x124 = allocator return;
//     +0x16C = byte of stack word 8; the *previous* slot's +0x16D = byte of
//     stack word 9; +0x12C = id; +0x130 = handle; +0x134 = -1 (u32);
//     +0x15C = u16 0; +0x15E = u16 0xFFFF; +0x164 = 0;
//     +0x128 = byte of stack word 10; +0x16E = 0; +0x160 = u16 0;
//     +0x162 = u16 0.
//   * The global count is re-read after both calls, incremented by one and
//     stored back (0x00264050..0x00264058).
//   * Return: the first helper's result, both success and failure (r7).
namespace func_263ee4 {

constexpr u32 kEffectTable = 0x00447A28;  // literal 0x00447A28 (0x0026406C)
constexpr u32 kEffectCount = 0x00447A2C;  // `ldr/str [sb,#4]`
constexpr u32 kWorkBase = 0x004AFD64;     // literal 0x004AFD64 (0x00264070)
constexpr u32 kSlotBase = 0x004A1264;     // literal 0x004A1264 (0x00264078)
constexpr u32 kWorkStride = 0x8C;         // 7*index + 28*index, lsl #2
constexpr u32 kSlotStride = 0x178;        // 15*index + 32*index, lsl #3
constexpr f32 kZero = 0.0f;               // literal 0x00000000 (0x00264074)
constexpr u32 kSlotUnset = 0xFFFFFFFFu;   // `mvn ip,#0` (0x00264004)

// 0x8C-byte work record at 0x004AFD64 + 140*index.  Offsets are the only
// names the ARM evidence supports.
struct WorkRecord {
    u8 pad_000[0x08];
    u32 field_08;        // +0x08: constant 2
    f32 field_0C;        // +0x0C: s4
    f32 field_10;        // +0x10: s3
    f32 field_14;        // +0x14: s5
    u8 pad_018[0x0C];
    u32 field_24;        // +0x24: constant 1
    u32 field_28;        // +0x28: type (r3)
    f32 field_2C;        // +0x2C: stack word 11 bits
    f32 field_30;        // +0x30: stack word 12 bits
    f32 field_34;        // +0x34: stack word 13 bits
    u8 field_38;         // +0x38..+0x3D: stack words 2..7, one byte each
    u8 field_39;
    u8 field_3A;
    u8 field_3B;
    u8 field_3C;
    u8 field_3D;
    u16 field_3E;        // +0x3E: constant 1
    u32 field_40;        // +0x40: address of +0x08
    f32 field_44;        // +0x44: s0
    f32 field_48;        // +0x48: s1
    f32 field_4C;        // +0x4C: s2
    f32 field_50;        // +0x50: +0.0f
    f32 field_54;        // +0x54: s6
    f32 field_58;        // +0x58: +0.0f
    u8 pad_05C[0x08];
    u32 field_64;        // +0x64: kind (r2)
    u32 field_68;        // +0x68: address of +0x44
    u8 pad_06C[0x04];
    u32 field_70;        // +0x70: address of +0x24
    u8 pad_074[0x18];
};
static_assert(offsetof(WorkRecord, field_08) == 0x08);
static_assert(offsetof(WorkRecord, field_0C) == 0x0C);
static_assert(offsetof(WorkRecord, field_10) == 0x10);
static_assert(offsetof(WorkRecord, field_14) == 0x14);
static_assert(offsetof(WorkRecord, field_24) == 0x24);
static_assert(offsetof(WorkRecord, field_2C) == 0x2C);
static_assert(offsetof(WorkRecord, field_38) == 0x38);
static_assert(offsetof(WorkRecord, field_3E) == 0x3E);
static_assert(offsetof(WorkRecord, field_40) == 0x40);
static_assert(offsetof(WorkRecord, field_44) == 0x44);
static_assert(offsetof(WorkRecord, field_64) == 0x64);
static_assert(offsetof(WorkRecord, field_68) == 0x68);
static_assert(offsetof(WorkRecord, field_70) == 0x70);
static_assert(sizeof(WorkRecord) == 0x8C);

// 0x178-byte slot at 0x004A1264 + 376*index.
struct SlotRecord {
    u8 pad_000[0x124];
    u32 field_124;       // +0x124: allocator result
    u8 field_128;        // +0x128: stack word 10, low byte
    u8 pad_129[0x03];
    u32 field_12C;       // +0x12C: id
    u32 field_130;       // +0x130: handle
    u32 field_134;       // +0x134: 0xFFFFFFFF
    u8 pad_138[0x24];
    u16 field_15C;       // +0x15C: 0
    u16 field_15E;       // +0x15E: 0xFFFF
    u16 field_160;       // +0x160: 0
    u16 field_162;       // +0x162: 0
    u8 field_164;        // +0x164: 0
    u8 pad_165[0x07];
    u8 field_16C;        // +0x16C: stack word 8, low byte
    u8 field_16D;        // +0x16D: stack word 9, low byte (previous slot)
    u8 field_16E;        // +0x16E: 0
    u8 pad_16F[0x09];
};
static_assert(offsetof(SlotRecord, field_124) == 0x124);
static_assert(offsetof(SlotRecord, field_128) == 0x128);
static_assert(offsetof(SlotRecord, field_12C) == 0x12C);
static_assert(offsetof(SlotRecord, field_134) == 0x134);
static_assert(offsetof(SlotRecord, field_15C) == 0x15C);
static_assert(offsetof(SlotRecord, field_164) == 0x164);
static_assert(offsetof(SlotRecord, field_16C) == 0x16C);
static_assert(sizeof(SlotRecord) == 0x178);

// 0x00447A28: only the +0x04 count is touched here.
struct EffectTable {
    u32 reserved_00;
    u32 count_04;
};
static_assert(offsetof(EffectTable, count_04) == 0x04);

inline WorkRecord* WorkAt(u32 index) {
    return reinterpret_cast<WorkRecord*>(kWorkBase + index * kWorkStride);
}

inline SlotRecord* SlotAt(u32 index) {
    return reinterpret_cast<SlotRecord*>(kSlotBase + index * kSlotStride);
}

inline EffectTable* Table() {
    return reinterpret_cast<EffectTable*>(kEffectTable);
}

inline u32 AddressOf(const void* pointer) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(pointer));
}

}  // namespace func_263ee4

// 0x0021C598 = smt4::battle::Btl_StatusEffectCalc.  The established 3-argument
// declaration is kept so the reference resolves to the reconstructed body in
// src/battle/battle_ailment.cpp; its ARM body overwrites r1 and r2 before any
// read, so the two pointer values are register-image fidelity only.
namespace smt4::battle {
struct StatusAilmentWork;
s32 Btl_StatusEffectCalc(StatusAilmentWork* work, u32 incoming_ailment,
                         u32 luck_stat);
}  // namespace smt4::battle

// 0x002526FC: slot allocator; four core-register and four VFP arguments.
extern "C" s32 script_vm_func_002526fc(u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                                       f32 f0, f32 f1, f32 f2, f32 f3);

extern "C" u32 script_vm_func_00263ee4(
    u32 id, u32 handle, u32 kind, u32 type,
    u32 stack0, u32 stack1, u32 stack2, u32 stack3, u32 stack4,
    u32 stack5, u32 stack6, u32 stack7, u32 stack8, u32 stack9,
    u32 stack10, u32 stack11, u32 stack12, u32 stack13, u32 stack14,
    f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6) {
    using namespace func_263ee4;

    // 0x00263F2C..0x00263F38: index the new work record with the count that
    // was live before either helper ran.
    const u32 old_count = Table()->count_04;
    WorkRecord* const work = WorkAt(old_count);

    // 0x00263F3C..0x00263FB0: field initialization, in store order.
    work->field_08 = 2;
    work->field_10 = f3;
    work->field_0C = f4;
    work->field_14 = f5;
    work->field_28 = type;
    work->field_24 = 1;
    work->field_2C = __builtin_bit_cast(f32, stack11);
    work->field_30 = __builtin_bit_cast(f32, stack12);
    work->field_34 = __builtin_bit_cast(f32, stack13);
    work->field_38 = static_cast<u8>(stack2);
    work->field_39 = static_cast<u8>(stack3);
    work->field_3A = static_cast<u8>(stack4);
    work->field_3B = static_cast<u8>(stack5);
    work->field_3C = static_cast<u8>(stack6);
    work->field_3D = static_cast<u8>(stack7);
    work->field_3E = 1;
    work->field_40 = AddressOf(&work->field_08);
    work->field_70 = AddressOf(&work->field_24);
    work->field_68 = AddressOf(&work->field_44);
    work->field_44 = f0;
    work->field_50 = kZero;
    work->field_54 = f6;
    work->field_58 = kZero;
    work->field_48 = f1;
    work->field_4C = f2;
    work->field_64 = kind;

    // 0x00263FB4..0x00263FE0: status-effect calculation on work+0x5C.  r1 and
    // r2 receive work+0x08 and work+0x24 exactly as the original leaves them.
    u8* const work_bytes = reinterpret_cast<u8*>(work);
    const s32 slot_index = smt4::battle::Btl_StatusEffectCalc(
        reinterpret_cast<smt4::battle::StatusAilmentWork*>(work_bytes + 0x5C),
        AddressOf(work_bytes + 0x08), AddressOf(work_bytes + 0x24));

    // 0x00263FE4..0x00264000: index the new and previous slot records.
    SlotRecord* const slot = SlotAt(static_cast<u32>(slot_index));
    SlotRecord* const previous = SlotAt(old_count);

    // 0x00263FD0..0x00263FE0: r0 = id, r1 = stack0, r2 = stack1,
    // r3 = stack14, s0..s3 = s0,s1,s2,s6.
    const s32 allocated = script_vm_func_002526fc(
        id, stack0, stack1, stack14, f0, f1, f2, f6);

    // 0x00264008..0x0026404C: slot stores, in original order.
    slot->field_124 = static_cast<u32>(allocated);
    slot->field_16C = static_cast<u8>(stack8);
    previous->field_16D = static_cast<u8>(stack9);
    slot->field_12C = id;
    slot->field_130 = handle;
    slot->field_134 = kSlotUnset;
    slot->field_15C = 0;
    slot->field_15E = 0xFFFFu;
    slot->field_164 = 0;
    slot->field_128 = static_cast<u8>(stack10);
    slot->field_16E = 0;
    slot->field_160 = 0;
    slot->field_162 = 0;

    // 0x00264050..0x00264058: re-read the count (a helper may have changed it)
    // and advance it modulo 2^32.
    ++Table()->count_04;
    return static_cast<u32>(slot_index);
}

// DECOMP_FUNC(0x0026a62c, 408)
//
// Rebuilds one of the three camp identifier lists selected by `mode` and hands
// the halfword count to the shared page/cursor setup helper.
//
// Recovered contract (ARM 0x0026A62C..0x0026A7AC):
//   * r0 is `mode`.  Only 0xB, 0xC and 0xD select a list; every other value
//     jumps to the epilogue at 0x0026A7A4.  r0 then still holds the work
//     pointer loaded at 0x0026A640, because that epilogue restores only
//     r4-r8/sb/pc.
//   * The work pointer is `*(void**)0x0043DA90`, the canonical
//     smt4::camp::g_CampWork.  The table/page bases are:
//       0xB: table = work + 0x147C, page = work + 0x00B0
//       0xC: table = work + 0x14F4, page = work + 0x0114
//       0xD: table = work + 0x1CC4, page = work + 0x0178
//   * 0x0026A66C..0x0026A674 rejects the derived pair when either 32-bit
//     address wrapped to zero (`cmp r6,#0` / `cmpne r8,#0`).
//   * Entries are zero-extended `strh` stores of the enumerated id at
//     table[count++], performed only after the mode-specific predicate passes.
//   * 0xB: ids 1..0x3C inclusive, predicate 0x0028EC78(id) != 0.  The bound is
//     the signed `ble` at 0x0026A6AC.
//   * 0xC: ids 0x3B7..0x47E inclusive, then 0x47F..0x79E inclusive.  Both
//     passes test 0x0028EC78(id) != 0; the first loop uses the signed `ble`
//     at 0x0026A6AC, the second the unsigned `bls` at 0x0026A72C.
//   * 0xD: ids 0x33F..0x3B6 inclusive, then 0x79F..0x802 inclusive.  The first
//     pass tests 0x0028EC78(id) != 0.  The second pass first calls 0x0028EC78
//     and, only when its result is non-zero, calls 0x0028FDE4(id) and stores
//     the id when that signed result is > 0 (`ble` at 0x0026A758).  The extra
//     call is kept even though 0x0028EC78 is normally its >0 normalization.
//   * A selected list always calls
//     0x0029FAE8(page, count, 0xB, 1, 1, 1): four register arguments and the
//     two stack words 1, 1 (0x0026A774..0x0026A790).
//   * The original then loads r0 = mode and tail-branches to 0x002831F0
//     (0x0026A798..0x0026A7A0).  We return that callee's r0 so the register
//     passthrough stays observable; callers of this routine ignore it.
namespace func_26a62c {

constexpr u32 kModeB = 0x0B;              // `cmp r0,#0xb` (0x0026A630)
constexpr u32 kModeC = 0x0C;              // `cmp sb,#0xc` (0x0026A648)
constexpr u32 kModeD = 0x0D;              // `cmp sb,#0xd` (0x0026A650)

constexpr u32 kTableB = 0x147C;           // 0x1400 + 0x7C (0x0026A6D4..E0)
constexpr u32 kPageB = 0x00B0;            // 0x0026A6E4
constexpr s32 kFirstB = 0x01;             // `mov r5,#1` (0x0026A6D8)
constexpr s32 kLastB = 0x3C;              // `mov r7,#0x3c` (0x0026A6DC)

constexpr u32 kTableC = 0x14F4;           // 0x1400 + 0xF4 (0x0026A6F0..F4)
constexpr u32 kPageC = 0x0114;            // 0x0026A6FC
constexpr u32 kFirstC = 0x3B7;            // literal 0x3B7 (0x0026A6EC)
constexpr u32 kLastCFirstPass = 0x47E;    // firstC + 0xC7 (0x0026A6F8)
constexpr u32 kFirstCSecondPass = 0x47F;  // literal 0x47F (0x0026A6B4)
constexpr u32 kLastCSecondPass = 0x79E;   // literal 0x79E (0x0026A6B8)

constexpr u32 kTableD = 0x1CC4;           // 0x1C00 + 0xC4 (0x0026A65C..60)
constexpr u32 kPageD = 0x0178;            // 0x178 (0x0026A668)
constexpr u32 kFirstD = 0x33F;            // literal 0x33F (0x0026A658)
constexpr u32 kLastDFirstPass = 0x3B6;    // firstD + 0x77 (0x0026A664)
constexpr u32 kFirstDSecondPass = 0x79F;  // literal 0x79F (0x0026A6C4)
constexpr u32 kLastDSecondPass = 0x802;   // firstD + 0x63 (0x0026A6C8)

constexpr s32 kPageRows = 0x0B;           // `mov r2,#0xb` (0x0026A784)
constexpr s32 kPageColumns = 1;           // `mov r3,#1` / r0=1 (0x0026A774..778)
constexpr s32 kPageWrapRow = 1;           // `str r0,[sp]` (0x0026A77C)
constexpr s32 kPageRepeat = 1;            // `str r0,[sp,#4]` (0x0026A780)

}  // namespace func_26a62c

// The canonical work object (defined in src/camp/camp.cpp); only its address
// is used here.  The forward declaration keeps this translation unit free of
// the camp header's heavier UI dependencies.
namespace smt4 {
namespace camp {
struct CampWork;
extern CampWork* g_CampWork;
}  // namespace camp
}  // namespace smt4

// Direct calls.  0x0028EC78 returns a normalized non-zero result, 0x0028FDE4
// is its signed predicate, 0x0029FAE8 is the shared page/cursor setup and
// 0x002831F0 is the camp layout interpreter (canonically void; its r0 is
// forwarded by the original tail branch).
extern "C" u32 battle_func_0028ec78(u32 id);
extern "C" s32 camp_func_0028fde4(u32 id);
extern "C" u32 camp_func_0029fae8(volatile u8* cursor, s32 total_items,
                                  s32 visible_rows, s32 columns,
                                  s32 wrap_row, s32 repeat);
extern "C" u32 camp_func_002831f0(u32 layout_opcode);

extern "C" u32 camp_func_0026a62c(u32 mode) {
    const u32 work_address = reinterpret_cast<u32>(
        reinterpret_cast<uintptr_t>(smt4::camp::g_CampWork));
    u8* const work = reinterpret_cast<u8*>(work_address);

    // 0x0026A630..0x0026A654: dispatch.  The derived addresses are compared
    // before any table access, exactly like the r6/r8 zero test.
    u32 table_offset;
    u32 page_offset;
    switch (mode) {
    case func_26a62c::kModeB:
        table_offset = func_26a62c::kTableB;
        page_offset = func_26a62c::kPageB;
        break;
    case func_26a62c::kModeC:
        table_offset = func_26a62c::kTableC;
        page_offset = func_26a62c::kPageC;
        break;
    case func_26a62c::kModeD:
        table_offset = func_26a62c::kTableD;
        page_offset = func_26a62c::kPageD;
        break;
    default:
        return work_address;
    }

    const u32 table_address = work_address + table_offset;
    const u32 page_address = work_address + page_offset;
    if (table_address == 0 || page_address == 0) {
        return work_address;
    }

    u16* const table = reinterpret_cast<u16*>(work + table_offset);
    s32 count = 0;

    // 0x0026A678..0x0026A6AC: first pass.  Signed `ble` bound.
    if (mode == func_26a62c::kModeB) {
        for (s32 id = func_26a62c::kFirstB;
             id <= func_26a62c::kLastB; ++id) {
            if (battle_func_0028ec78(static_cast<u32>(id)) != 0) {
                table[count++] = static_cast<u16>(id);
            }
        }
    } else {
        const s32 first = static_cast<s32>(
            mode == func_26a62c::kModeC ? func_26a62c::kFirstC
                                        : func_26a62c::kFirstD);
        const s32 last = static_cast<s32>(
            mode == func_26a62c::kModeC ? func_26a62c::kLastCFirstPass
                                        : func_26a62c::kLastDFirstPass);
        for (s32 id = first; id <= last; ++id) {
            if (battle_func_0028ec78(static_cast<u32>(id)) != 0) {
                table[count++] = static_cast<u16>(id);
            }
        }
    }

    // 0x0026A6B0..0x0026A6D0: select the optional second pass.  0xB has none.
    if (mode == func_26a62c::kModeC) {
        // 0x0026A704..0x0026A72C: unsigned `bls` bound.
        for (u32 id = func_26a62c::kFirstCSecondPass;
             id <= func_26a62c::kLastCSecondPass; ++id) {
            if (battle_func_0028ec78(id) != 0) {
                table[count++] = static_cast<u16>(id);
            }
        }
    } else if (mode == func_26a62c::kModeD) {
        // 0x0026A734..0x0026A770: second predicate is gated by the first.
        for (u32 id = func_26a62c::kFirstDSecondPass;
             id <= func_26a62c::kLastDSecondPass; ++id) {
            if (battle_func_0028ec78(id) != 0 &&
                camp_func_0028fde4(id) > 0) {
                table[count++] = static_cast<u16>(id);
            }
        }
    }

    // 0x0026A774..0x0026A790: page/cursor setup with six arguments.
    camp_func_0029fae8(reinterpret_cast<volatile u8*>(page_address), count,
                       func_26a62c::kPageRows, func_26a62c::kPageColumns,
                       func_26a62c::kPageWrapRow, func_26a62c::kPageRepeat);

    // 0x0026A798..0x0026A7A0: r0 = mode, then tail branch to 0x002831F0.
    return camp_func_002831f0(mode);
}

// DECOMP_FUNC(0x00275ca0, 408)
//
// Applies the map-navi/player target's active flag to its two model slots and
// forwards the matching volume scale to both audio helpers.
//
// Recovered contract (ARM 0x00275CA0..0x00275E2B; the 12 literal bytes
// 0x004474D8, 1.0f, 0.0f follow at 0x00275E2C):
//   * `work = *(void**)0x004474D8`.  The global, the model pointer and the
//     model backend are re-read after every helper call, so a helper that
//     rewrites the chain is observed by the following accesses.
//   * For `work->model_0c` (+0x0C) and then `work->model_10` (+0x10):
//       - null model: nothing happens.
//       - `work->active` (+0x0A) != 0 and `model->flags` (+0x00) bit 1 set:
//         clear bit 1, store `model->backend->visual_node->visible` (+0x1F6)
//         = 1 and call 0x0029BDB4(backend, 1.0f), 0x0028C8D0(backend, 1.0f).
//       - `work->active` == 0 and bit 1 clear: set bit 1, store visible = 0
//         and call both helpers with 0.0f.
//       - a model already in the requested state is skipped without any store
//         or call (`cmp r2,#0` plus a conditional skip).
//   * The second model's final helper call is reached after `vpop {d8}` and
//     `pop {r4,r5,r6,lr}`, i.e. the original tail-branches to 0x0028C8D0.
//   * No arguments, `void` result.  r0 on return is incidental: all four static
//     callers overwrite it immediately, so it is not part of the contract.
namespace func_275ca0 {

constexpr u32 kRootPointerAddress = 0x004474D8;  // literal at 0x00275E2C
constexpr u32 kActiveOffset = 0x0A;              // `ldrb r1, [r1, #0xa]`
constexpr u32 kModelAOffset = 0x0C;              // `ldr r0, [r1, #0xc]`
constexpr u32 kModelBOffset = 0x10;              // `ldr r0, [r1, #0x10]`
constexpr u32 kModelFlagsOffset = 0x00;          // `ldr r1, [r0]`
constexpr u32 kModelBackendOffset = 0x08;        // `ldr r0, [r0, #8]`
constexpr u32 kBackendVisualNodeOffset = 0x2C;   // `ldr r0, [r0, #0x2c]`
constexpr u32 kVisualNodeVisibleOffset = 0x1F6;  // `strb r5, [r0, #0x1f6]`
constexpr u32 kHiddenFlag = 2;                   // `and r2, r1, #2`
constexpr float kShownVolume = 1.0f;             // s16, literal at 0x00275E30
constexpr float kHiddenVolume = 0.0f;            // s17, literal at 0x00275E34

struct VisualNode {
    u8 pad_000[kVisualNodeVisibleOffset];
    u8 visible_1f6;                              // +0x1F6: 1 shown, 0 hidden
};

struct ModelBackend {
    u8 pad_000[kBackendVisualNodeOffset];
    VisualNode* visual_node;                     // +0x2C
};

struct Model {
    u32 flags;                                   // +0x00, bit 1 = hidden
    u8 pad_004[4];
    ModelBackend* backend;                       // +0x08
};

struct Work {
    u8 pad_000[kActiveOffset];
    u8 active;                                   // +0x0A
    Model* model_0c;                             // +0x0C
    Model* model_10;                             // +0x10
};

inline Work* current_work() {
    return *reinterpret_cast<Work* const*>(kRootPointerAddress);
}

}  // namespace func_275ca0

// Direct calls: r0 = model backend, s0 = 1.0f/0.0f; both return void.
extern "C" void ui_func_0029bdb4(func_275ca0::ModelBackend* backend,
                                 float volume);
extern "C" void script_vm_func_0028c8d0(func_275ca0::ModelBackend* backend,
                                        float volume);

extern "C" void script_vm_func_00275ca0() {
    using namespace func_275ca0;

    // 0x00275CB8..0x00275D64: first model.
    {
        Work* const work = current_work();
        Model* const model = work->model_0c;
        if (model != nullptr) {
            const u8 active = work->active;
            const u32 flags = model->flags;
            if (active != 0) {
                if ((flags & kHiddenFlag) != 0) {
                    model->flags = flags & ~kHiddenFlag;
                    model->backend->visual_node->visible_1f6 = 1;
                    ui_func_0029bdb4(current_work()->model_0c->backend,
                                     kShownVolume);
                    script_vm_func_0028c8d0(current_work()->model_0c->backend,
                                            kShownVolume);
                }
            } else if ((flags & kHiddenFlag) == 0) {
                model->flags = flags | kHiddenFlag;
                model->backend->visual_node->visible_1f6 = 0;
                ui_func_0029bdb4(current_work()->model_0c->backend,
                                 kHiddenVolume);
                script_vm_func_0028c8d0(current_work()->model_0c->backend,
                                        kHiddenVolume);
            }
        }
    }

    // 0x00275D68..0x00275E20: second model; its last helper call is a tail
    // branch in the original.
    {
        Work* const work = current_work();
        Model* const model = work->model_10;
        if (model != nullptr) {
            const u8 active = work->active;
            const u32 flags = model->flags;
            if (active != 0) {
                if ((flags & kHiddenFlag) != 0) {
                    model->flags = flags & ~kHiddenFlag;
                    model->backend->visual_node->visible_1f6 = 1;
                    ui_func_0029bdb4(current_work()->model_10->backend,
                                     kShownVolume);
                    script_vm_func_0028c8d0(current_work()->model_10->backend,
                                            kShownVolume);
                    return;
                }
            } else if ((flags & kHiddenFlag) == 0) {
                model->flags = flags | kHiddenFlag;
                model->backend->visual_node->visible_1f6 = 0;
                ui_func_0029bdb4(current_work()->model_10->backend,
                                 kHiddenVolume);
                script_vm_func_0028c8d0(current_work()->model_10->backend,
                                        kHiddenVolume);
                return;
            }
        }
    }
}

// DECOMP_FUNC(0x003d58c4, 408)
//
// Recovered contract (ARM 0x003D58C4..0x003D5A50; the two literal words
// 0x00493524 and 0x0049353C follow at 0x003D5A54):
//   * `flags = self->field_634`; bit 20 (0x100000) gates the whole update.
//     When set the routine returns immediately: no store, no helper call and
//     no tail call.
//   * `t = ui_func_00227414(0, self->field_680, value)` (0x003D58E0).
//     0x00227414 mode 0 returns `(f32)value / (f32)denominator`, or +0.0f
//     when denominator == 0; the divide is signed 32-bit.  `field_680` is
//     re-read immediately before every one of the five calls.
//   * Every write is `base + (target - base) * t`, i.e. VFP `vsub.f32`
//     followed by `vmla.f32` (non-fused, two roundings), in this order:
//       0x00493518 -> 0x00493524                    -> self+0x658
//       self+0x5AC..0x5B4 <- self+0x5F0..0x5F8      -> self+0x6CC..0x6D4
//       0x00493530..0x00493538 -> 0x0049353C..0x00493544
//                                                   -> self+0x6E4..0x6EC
//     then, with a fresh `t` for each triple:
//       self+0x5E8 <- self+0x62C (base re-read after the call) -> +0x5A4
//       self+0x5EC <- self+0x630 (base re-read after the call) -> +0x6A8
//       self+0x5DC <- self+0x620 (base re-read after the call) -> +0x698
//   * The fifth 0x00227414 result (0x003D5A30) is discarded.
//   * Epilogue: `vpop {d8}`, `pop {r4,r5,r6,r7,r8,lr}` and an unconditional
//     tail branch to 0x003D74C4(self, value).  `r8` is saved but unused.
namespace func_3d58c4 {

constexpr u32 kFlagsOffset = 0x634;        // `ldr r0, [r0, #0x634]`
constexpr u32 kUpdateBlockedFlag = 0x100000;  // `tst r0, #0x100000`
constexpr u32 kDenominatorOffset = 0x680;  // `ldr r1, [r5, #0x680]`

// Literal-pool addresses of the four BSS tracks.  The pool words at
// 0x003D5A54/0x003D5A58 hold 0x00493524 and 0x0049353C; the "from" values
// are the same pointers minus 0xC.
constexpr u32 kTrackAScalarFrom = 0x00493518;
constexpr u32 kTrackAScalarTo = 0x00493524;
constexpr u32 kTrackBVectorFrom = 0x00493530;
constexpr u32 kTrackBVectorTo = 0x0049353C;

struct SceneState {
    u8 pad_000[0x5A4];
    f32 out_5a4;                 // interpolated from 0x5E8 toward 0x62C
    u8 pad_5a8[4];
    f32 from_5ac[3];             // three-lane target of the first vector lerp
    u8 pad_5b8[0x24];
    f32 to_5dc;                  // scalar target for +0x698
    u8 pad_5e0[8];
    f32 to_5e8;                  // scalar target for +0x5A4
    f32 to_5ec;                  // scalar target for +0x6A8
    f32 base_5f0[3];             // base of the first vector lerp
    u8 pad_5fc[0x24];
    f32 base_620;                // scalar base for +0x698
    u8 pad_624[8];
    f32 base_62c;                // scalar base for +0x5A4
    f32 base_630;                // scalar base for +0x6A8
    u32 flags_634;
    u8 pad_638[0x20];
    f32 out_658;                 // BSS scalar lerp result
    u8 pad_65c[0x24];
    s32 denominator_680;
    u8 pad_684[0x14];
    f32 out_698;
    u8 pad_69c[0xC];
    f32 out_6a8;
    u8 pad_6ac[0x20];
    f32 out_6cc;
    f32 out_6d0;
    f32 out_6d4;
    u8 pad_6d8[0xC];
    f32 out_6e4;                 // BSS three-lane lerp result
    f32 out_6e8;
    f32 out_6ec;
};

inline f32 read_global_f32(u32 address) {
    return *reinterpret_cast<const f32*>(address);
}

// The original uses the non-fused `vmla.f32` (multiply, round, add, round).
// Clang expands `base + delta * fraction` into `vmul` + `vadd`, which agrees
// for finite inputs but can select a different NaN payload when a signalling
// NaN is involved.  Emitting the instruction explicitly keeps the candidate
// bit-identical for every input, including NaNs.
__attribute__((always_inline)) inline f32 vmla_f32(f32 base, f32 addend,
                                                   f32 factor) {
#if defined(__arm__)
    __asm__("vmla.f32 %0, %1, %2" : "+t"(base) : "t"(addend), "t"(factor));
#else
    base = base + addend * factor;
#endif
    return base;
}

}  // namespace func_3d58c4

// 0x00227414: mode 0 computes (f32)value / (f32)denominator as a single
// precision quotient; a zero denominator yields +0.0f.  The routine also has
// modes 1 and 2, which this caller never selects.
extern "C" f32 ui_func_00227414(s32 mode, s32 denominator, s32 value);

// 0x003D74C4: tail continuation of the update.  Its result is not part of the
// caller-visible contract; the original reaches it with `b` after restoring
// every callee-saved register.
extern "C" void func_003d74c4(func_3d58c4::SceneState* self, s32 value);

extern "C" void func_003d58c4(func_3d58c4::SceneState* self, s32 value) {
    using namespace func_3d58c4;

    // 0x003D58D4..0x003D58DC: blocked updates perform no work at all.
    if ((self->flags_634 & kUpdateBlockedFlag) != 0) {
        return;
    }

    // 0x003D58E0..0x003D5920: BSS scalar track A, single lane.
    const f32 t0 = ui_func_00227414(0, self->denominator_680, value);
    const f32 track_a_from = read_global_f32(kTrackAScalarFrom);
    const f32 track_a_to = read_global_f32(kTrackAScalarTo);
    self->out_658 = vmla_f32(track_a_from, track_a_to - track_a_from, t0);

    // 0x003D5924..0x003D5970: three-lane lerp from +0x5AC toward +0x5F0.
    self->out_6cc =
        vmla_f32(self->base_5f0[0], self->from_5ac[0] - self->base_5f0[0], t0);
    self->out_6d0 =
        vmla_f32(self->base_5f0[1], self->from_5ac[1] - self->base_5f0[1], t0);
    self->out_6d4 =
        vmla_f32(self->base_5f0[2], self->from_5ac[2] - self->base_5f0[2], t0);

    // 0x003D5974..0x003D59B4: three-lane BSS track B.
    const f32 track_b_from_x = read_global_f32(kTrackBVectorFrom + 0x0);
    const f32 track_b_from_y = read_global_f32(kTrackBVectorFrom + 0x4);
    const f32 track_b_from_z = read_global_f32(kTrackBVectorFrom + 0x8);
    const f32 track_b_to_x = read_global_f32(kTrackBVectorTo + 0x0);
    const f32 track_b_to_y = read_global_f32(kTrackBVectorTo + 0x4);
    const f32 track_b_to_z = read_global_f32(kTrackBVectorTo + 0x8);
    self->out_6e4 = vmla_f32(track_b_from_x, track_b_to_x - track_b_from_x, t0);
    self->out_6e8 = vmla_f32(track_b_from_y, track_b_to_y - track_b_from_y, t0);
    self->out_6ec = vmla_f32(track_b_from_z, track_b_to_z - track_b_from_z, t0);

    // 0x003D59B8..0x003D59DC: the base at +0x62C is loaded after the call.
    {
        const f32 delta = self->to_5e8 - self->base_62c;
        const f32 t = ui_func_00227414(0, self->denominator_680, value);
        self->out_5a4 = vmla_f32(self->base_62c, delta, t);
    }

    // 0x003D59E0..0x003D5A04: the base at +0x630 is loaded after the call.
    {
        const f32 delta = self->to_5ec - self->base_630;
        const f32 t = ui_func_00227414(0, self->denominator_680, value);
        self->out_6a8 = vmla_f32(self->base_630, delta, t);
    }

    // 0x003D5A08..0x003D5A2C: the base at +0x620 is loaded after the call.
    {
        const f32 delta = self->to_5dc - self->base_620;
        const f32 t = ui_func_00227414(0, self->denominator_680, value);
        self->out_698 = vmla_f32(self->base_620, delta, t);
    }

    // 0x003D5A30..0x003D5A34: fifth fraction; the result is discarded.
    ui_func_00227414(0, self->denominator_680, value);

    // 0x003D5A38..0x003D5A48: restore and tail-branch to 0x003D74C4.
    func_003d74c4(self, value);
}

// DECOMP_FUNC(0x0015a620, 416)
//
// Recovered contract (ARM 0x0015A620..0x0015A79C plus seven literal words at
// 0x0015A7A4..0x0015A7BC: 1.0f, 0.0f, 255.0f, 0.5f, 0x000400E0, 0x000F00E1
// and the address of g_GpuCommandCursor):
//   * `state = *(GpuState**)(self + 0xA0)`; a null state returns immediately
//     without reading the entry, writing memory or calling anything.
//   * `entry = *(Entry**)(state + 0x08)`.  One 16-byte GPU command record is
//     appended at `g_GpuCommandCursor` (0x004652A0):
//         +0x0 = (entry->flags_18 & 2) ? 0x00010000 : 0
//         +0x4 = 0x000400E0
//         +0x8 = R | G << 8 | B << 16
//         +0xC = 0x000F00E1
//     The original stores +0xC first (`str r2, [ip, #0xc]`), then +0x0/+0x4/
//     +0x8 with one `stm ip, {r1, r3, lr}`, and finally stores cursor+0x10
//     back to 0x004652A0.  Every source word is loaded before the first store,
//     so a cursor aliasing the entry still observes the original values.
//   * The channels at `entry+0xB4/+0xB8/+0xBC/+0xC0` are each clamped to
//     [0.0f, 1.0f] with NaN passing through unchanged (`vcmpe`, `vmovgt`,
//     `vmovlo`) and converted by `vcvt.u32.f32` of
//     `vmla.f32(0.5f, channel, 255.0f)`, i.e. truncation of
//     `0.5 + 255 * channel`, then masked to a byte.  The fourth channel is
//     converted the same way but its byte is cleared again
//     (`bic lr, ip, #0xff000000`), so the record carries only the RGB bytes.
//     Its conversion is dead apart from VFP status-flag side effects.
//   * `ui_func_002a20a8(list, 0x17)` is a tail call: the original restores
//     r4-r6/lr and branches with r0 = `list` and r1 = 0x17.  `list` is the
//     self-relative pointer held at `entry+0xC4`,
//     `(u8*)&entry->rel_c4 + entry->rel_c4`, or null when that offset is zero.
//     0x002A20A8 records the pointer for slot 0x17 in the table at 0x004E9DC8
//     and appends a call-list command to the same command stream.
namespace func_15a620 {

constexpr u32 kStateOffset = 0xA0;  // `ldr r0, [r0, #0xa0]`
constexpr u32 kEntryOffset = 0x08;  // `ldr r1, [r0, #8]`

// Literal pool 0x0015A7A4..0x0015A7B0.
constexpr f32 kChannelMax = 1.0f;    // 0x3F800000
constexpr f32 kChannelMin = 0.0f;    // 0x00000000
constexpr f32 kChannelSpan = 255.0f; // 0x437F0000
constexpr f32 kRoundBias = 0.5f;     // 0x3F000000

// Literal pool 0x0015A7B4/0x0015A7B8 and the `ands`/`movne` pair at
// 0x0015A764..0x0015A768.
constexpr u32 kCommandHeaderRgb = 0x000400E0;
constexpr u32 kCommandHeaderEnd = 0x000F00E1;
constexpr u32 kEntryFlagBit = 2;
constexpr u32 kFlaggedLeadWord = 0x00010000;

// `mov r1, #0x17` before the tail branch.
constexpr u32 kCommandSlot = 0x17;

// `add r5, ip, #0x10`, stored back to 0x004652A0.
constexpr u32 kCommandWords = 4;

// `[self+0xA0]` points at a state object whose `+0x08` word is the entry.
struct GpuState {
    u8 pad_000[0x08];
    u8* entry_08;
};

// The entry fields read by this routine (all other bytes are untouched).
struct Entry {
    u8 pad_000[0x18];
    u32 flags_18;
    u8 pad_01c[0xB4 - 0x1C];
    f32 channel_b4;
    f32 channel_b8;
    f32 channel_bc;
    f32 channel_c0;
    u32 rel_c4;  // self-relative pointer, zero means null
};

// The object this routine is invoked with; only `+0xA0` is read.
struct Object {
    u8 pad_000[0xA0];
    GpuState* state_a0;
};

static_assert(offsetof(Object, state_a0) == kStateOffset);
static_assert(offsetof(GpuState, entry_08) == kEntryOffset);
static_assert(offsetof(Entry, flags_18) == 0x18);
static_assert(offsetof(Entry, channel_b4) == 0xB4);
static_assert(offsetof(Entry, rel_c4) == 0xC4);

// The original converts `0.5f + clamp(entry->channel) * 255.0f` with a single
// VMLA and `vcvt.u32.f32`.  Clang expands the plain expression into `vmul` +
// `vadd` (two roundings).  The intermediate value differs in the low bit for
// some inputs, but an enumeration of every float in the reachable [0, 1]
// clamp domain (plus the differential boundary cases in the test) shows the
// truncated byte is identical, so no inline assembly is needed.
inline u32 channel_to_byte(f32 value) {
    f32 clamped = value;
    if (clamped > kChannelMax) {
        clamped = kChannelMax;
    } else if (clamped < kChannelMin) {
        clamped = kChannelMin;
    }
    // NaN survives the clamp and converts to zero, exactly like VCVT.
    return static_cast<u8>(
        static_cast<u32>(kRoundBias + clamped * kChannelSpan));
}

}  // namespace func_15a620

// 0x004652A0: bump-allocated GPU command-stream cursor shared with
// 0x0015B1A4 and 0x002A20A8.
extern u32* g_GpuCommandCursor;

// 0x002A20A8: registers the command list for a slot and appends the call-list
// command.  Reached by a tail branch after every callee-saved register has
// been restored.
extern "C" void ui_func_002a20a8(void* list, u32 slot);

extern "C" void func_0015a620(void* self) {
    using namespace func_15a620;

    GpuState* const state = static_cast<Object*>(self)->state_a0;
    if (state == nullptr) {
        return;
    }

    Entry* const entry = reinterpret_cast<Entry*>(state->entry_08);

    // All loads precede the record stores in the original.
    const u32 lead =
        (entry->flags_18 & kEntryFlagBit) != 0 ? kFlaggedLeadWord : 0;
    const u32 red = channel_to_byte(entry->channel_b4);
    const u32 green = channel_to_byte(entry->channel_b8);
    const u32 blue = channel_to_byte(entry->channel_bc);
    const u32 alpha = channel_to_byte(entry->channel_c0);
    const u32 rgba = red | (green << 8) | (blue << 16) | (alpha << 24);
    const u32 offset = entry->rel_c4;
    void* const list =
        offset != 0
            ? reinterpret_cast<u8*>(&entry->rel_c4) + offset
            : nullptr;

    u32* const cursor = g_GpuCommandCursor;
    cursor[3] = kCommandHeaderEnd;
    cursor[0] = lead;
    cursor[1] = kCommandHeaderRgb;
    cursor[2] = rgba & 0x00FFFFFFu;
    g_GpuCommandCursor = cursor + kCommandWords;

    ui_func_002a20a8(list, kCommandSlot);
}

// DECOMP_FUNC(0x002f4804, 416)
//
// Recovered contract (ARM 0x002F4804..0x002F498C plus the five literal words
// at 0x002F4990..0x002F49A0: record base 0x004BE698, the twelve-entry color
// table 0x004049B4, the render-register global 0x0044EA00, 100.0f and the
// divide-by-twelve magic 0x2AAAAAAB):
//   * `count = *(s32*)0x004BF898` (base + 0x1200, the producer at 0x00277F9C
//     appends 0x20-byte records at 0x004BE698 and increments this counter).
//     A zero count returns without touching the render stack or calling
//     anything.
//   * Push a viewport command onto the render stack node at
//     `*0x0044EA00 + 0x124C`: `slot[count]` is the previous top, `count` is
//     incremented and `slot[count]` receives `ui_func_002c5f7c(5, 1)`
//     (0x1F51).  If the node's dirty byte is non-zero, or the previous top
//     differs from the new value, the node's flush callback at `+0x1C` is
//     invoked with the new value in r0 and the dirty byte is cleared.
//   * `ui_func_002c1d3c(*0x0044EA00, 0)` selects the render mode.
//   * For every record `i` while `i < *(s32*)0x004BF898` (signed bound,
//     re-read every iteration) draw one element with `func_0029705c`:
//       - the color word is `kColorTable[i % 12] | 0x70`, passed in r0..r3;
//       - the four vec3 arguments are
//         (rec+0x00, s16, rec+0x08), (rec+0x00, s16, rec+0x14),
//         (rec+0x0C, s16, rec+0x08), (rec+0x0C, s16, rec+0x14)
//         with `s16 = incoming_s0 + 100.0f`.
//   * Pop the render stack node: the same callback rule applies, and the
//     function leaves the popped value (or the callback result) in r0.
// Only the incoming float register s0 is live; r0..r3 are overwritten before
// they are read.  The single caller at 0x001FDD98 reaches this routine from a
// dispatcher with `s0 = *(f32*)(*r6 + 0x20)`.
namespace func_2f4804 {

// Absolute addresses in the pinned image.
constexpr u32 kRecordBaseAddress = 0x004BE698;   // 0x20-byte draw records
constexpr u32 kRecordCountAddress = 0x004BF898;  // kRecordBaseAddress + 0x1200
constexpr u32 kRecordStride = 0x20;

// 0x0044EA00 points at the render-register block; the viewport stack node
// starts at +0x124C.
constexpr u32 kRenderStackOffset = 0x124C;

// Literal pool 0x002F499C/0x002F49A0 and the `orr r0, r0, #0x70`.
constexpr f32 kVerticalStep = 100.0f;  // 0x42C80000
constexpr u32 kColorCommandBits = 0x70;

// 0x004049B4..0x004049E0: one color/format word per draw slot.
constexpr u32 kColorCount = 12;
constexpr u32 kColorTable[kColorCount] = {
    0xFF000000, 0x00FF0000, 0xFFFF0000, 0x0000FF00,
    0xFF00FF00, 0x00FFFF00, 0x80000000, 0x00800000,
    0xFF800000, 0x00008000, 0xFF008000, 0x00FF8000,
};

// `mov r0, #5` / `mov r1, #1` before the 0x002C5F7C call.
constexpr u32 kViewportCommand = 5;
constexpr u32 kViewportEnabled = 1;

// `mov r1, #0` before the 0x002C1D3C call.
constexpr u32 kRenderMode = 0;

// Render-stack node at render_base + 0x124C.  `slots` is addressed as a flat
// word array (`node + 8 + count*4`); the original has no bounds check, so the
// reconstruction indexes past the four visible slots exactly like the ARM code.
struct RenderStackNode {
    u32 count;          // +0x00
    u32 pad_004;        // +0x04
    u32 slots[4];       // +0x08..+0x17
    u8 dirty;           // +0x18
    u8 pad_019[3];
    u32 flush_cb;       // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(RenderStackNode, count) == 0x00);
static_assert(offsetof(RenderStackNode, slots) == 0x08);
static_assert(offsetof(RenderStackNode, dirty) == 0x18);
static_assert(offsetof(RenderStackNode, flush_cb) == 0x1C);

// `blx r1` with no null check: the original requires a non-null callback.
using FlushCallback = u32 (*)(u32 value);

inline RenderStackNode* render_stack(void* base) {
    return reinterpret_cast<RenderStackNode*>(
        static_cast<u8*>(base) + kRenderStackOffset);
}

inline s32 load_record_count() {
    return *reinterpret_cast<const s32*>(kRecordCountAddress);
}

}  // namespace func_2f4804

namespace smt4::engine {
extern void* g_RenderRegisterBase;  // 0x0044EA00
}

// 0x002C5F7C: builds the 0x1F51 viewport command word for (5, 1).
extern "C" u32 ui_func_002c5f7c(u32 kind, u32 enabled);

// 0x002C1D3C: selects the render mode on the render-register block.
extern "C" void ui_func_002c1d3c(void* base, u32 mode);

// 0x0029705C: submits one four-corner element.  r0..r3 carry the same color
// word; s0..s11 carry four vec3 corners.
extern "C" void func_0029705c(u32 color_a, u32 color_b, u32 color_c,
                              u32 color_d, f32 x0, f32 y0, f32 z0, f32 x1,
                              f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 x3,
                              f32 y3, f32 z3);

extern "C" u32 ui_func_002f4804(f32 vertical_offset) {
    using namespace func_2f4804;

    if (load_record_count() == 0) {
        return 0;
    }

    // The original captures the base before the viewport-command helper runs,
    // then re-reads the global for the render-mode call and again for the pop.
    void* const push_base = smt4::engine::g_RenderRegisterBase;
    const u32 pushed = ui_func_002c5f7c(kViewportCommand, kViewportEnabled);
    RenderStackNode* const push_node = render_stack(push_base);
    u32* const push_slots = push_node->slots;
    const u32 push_previous = push_slots[push_node->count];
    push_node->count = push_node->count + 1;
    push_slots[push_node->count] = pushed;
    if (push_node->dirty != 0 || push_previous != pushed) {
        reinterpret_cast<FlushCallback>(push_node->flush_cb)(pushed);
        push_node->dirty = 0;
    }

    ui_func_002c1d3c(smt4::engine::g_RenderRegisterBase, kRenderMode);

    const f32 draw_y = vertical_offset + kVerticalStep;

    // The count is re-read from 0x004BF898 every iteration, exactly like the
    // `ldr r0, [r6, #0x200]` in the loop tail, so a helper that grows the
    // record list extends the loop.
    for (s32 index = 0; index < load_record_count(); ++index) {
        const u8* const record = reinterpret_cast<const u8*>(
            kRecordBaseAddress + static_cast<u32>(index) * kRecordStride);
        const f32 x_lo = *reinterpret_cast<const f32*>(record + 0x00);
        const f32 z_lo = *reinterpret_cast<const f32*>(record + 0x08);
        const f32 z_hi = *reinterpret_cast<const f32*>(record + 0x0C);
        const f32 x_hi = *reinterpret_cast<const f32*>(record + 0x14);
        const u32 color =
            kColorTable[static_cast<u32>(index) % kColorCount] |
            kColorCommandBits;

        func_0029705c(color, color, color, color,
                      x_lo, draw_y, z_lo,
                      x_lo, draw_y, x_hi,
                      z_hi, draw_y, z_lo,
                      z_hi, draw_y, x_hi);
    }

    RenderStackNode* const pop_node =
        render_stack(smt4::engine::g_RenderRegisterBase);
    u32* const pop_slots = pop_node->slots;
    const u32 pop_count = pop_node->count;
    const u32 pop_previous = pop_slots[pop_count];
    pop_node->count = pop_count - 1;
    const u32 new_top = pop_slots[pop_count - 1];
    if (pop_node->dirty != 0 || pop_previous != new_top) {
        const u32 result =
            reinterpret_cast<FlushCallback>(pop_node->flush_cb)(new_top);
        pop_node->dirty = 0;
        return result;
    }
    return new_top;
}

// DECOMP_FUNC(0x001e2af0, 420)
//
// Recovered contract (ARM 0x001E2AF0..0x001E2C74 plus the seven literal words
// at 0x001E2C78..0x001E2C90: 0x0049F91C, 0x00447A98, 0x00000D5B, 0x00000708,
// 0x00001C20, 0x00447AB0 and 0.707f = 0x3F34FDF4):
//   * `context = engine_func_002c2b1c()` is the engine context; this routine
//     owns exactly one field of it, the signed advice index at `+0xD5B`.
//   * `script_vm_func_002bffac()` returns a profile byte.  Its value `| 4` is
//     forwarded to the final `script_vm_func_002bfdfc` call; the unmodified
//     byte is what the early-exit path leaves in r0.
//   * Three gates suppress the update entirely: the byte at
//     `0x0049F91C + 0x18` must be zero, the word reached through
//     `*(u32*)0x00447A98` must be zero, and event flag 0x16 must be set.
//     The first two checks happen before the flag lookup; the second one
//     re-reads `0x00447A98` later for the command writes, so a helper that
//     rewrites that global is observed.
//   * The nine 0x60-byte entries at 0x00447AB0 are `{u32 message_id,
//     Shift-JIS text[0x5C]}`; `entry[0]` is forwarded as the message id and
//     `entry+4` is stored into the pending command array.  The selected index
//     is never bounds-checked, exactly like the original's flat `index*0x60`.
//   * The index state machine advances one step per invocation, wrapping to 0
//     after entry 8.  Index 1 stays put while `camp_func_002a8a1c()` (a
//     populated-entry count) is non-zero.  Indices 5, 6 and 7 are gated by
//     `func_0025c1dc()` (elapsed seconds) around 1800 s, 3600 s and 7200 s;
//     the comparisons are unsigned, so a value below a gate wraps and falls
//     through to the next stage.  Index 8 compares two signed 16-bit record
//     fields and resets to 0 when the second is at least half the first.
//   * The pending command array receives `[0] = 2`, `[1] = 0`,
//     `[5] = entry+4`; words `[2..4]` are left untouched.
//   * No stack arguments, no indirect calls, no floating-point input.  The
//     epilogue is `pop {r4, r5, r6, r7, r8, pc}`.
//
// Callers ignore r0, but the original leaves a defined value there on every
// path (the 0x2BFFAC byte, the non-zero pending word, 0, or the next index).
// The reconstruction returns it so register-level differential tests are
// exact.
namespace func_1e2af0 {

// 0x0049F91C: shared map/script word block.  Only `+0x18` is read here.
constexpr u32 kUiBlockAddress = 0x0049F91C;
constexpr u32 kUiBlockHoldOffset = 0x18;

// 0x00447A98: pointer to the pending command word array.
constexpr u32 kCommandArrayPointerAddress = 0x00447A98;

// `str r2, [r0]`; `str r1, [r0, #4]`; `str r3, [r0, #0x14]`.
constexpr u32 kCommandKindIndex = 0;
constexpr u32 kCommandKind = 2;
constexpr u32 kCommandArgumentIndex = 1;
constexpr u32 kCommandDataIndex = 5;

// 0x00447AB0: nine advice entries, each a u32 message id followed by 0x5C
// bytes of Shift-JIS text.
constexpr u32 kAdviceTableAddress = 0x00447AB0;
constexpr u32 kAdviceEntryStride = 0x60;
constexpr u32 kAdviceEntryCount = 9;
constexpr u32 kAdviceTextOffset = 4;

// Engine context field owned by this routine (`ldrsb r4, [context, #0xD5B]`).
constexpr u32 kAdviceIndexOffset = 0xD5B;

// Elapsed-second gates: `ldr r1, =0x708` + `sub r0, r0, r1` + `cmp r0, r1`
// (state 5), `sub r0, r0, #0xE10` + `cmp r0, #0xE10` (state 6) and
// `ldr r1, =0x1C20` + `cmp r1, r0` (state 7).
constexpr u32 kSaveGateWindow = 0x0708;   // 1800 s
constexpr u32 kSaveGateSecond = 0x0E10;   // 3600 s
constexpr u32 kSaveGateThird = 0x1C20;    // 7200 s

// `mov r0, #0x20` before each camp_func_00290a38 call.
constexpr u32 kSaveDataEntryId = 0x20;

// `mov r0, #0x16` before the event-flag test.
constexpr u32 kAdviceEventFlag = 0x16;

// `mov r0, #1` before the 0x2BFDFC call.
constexpr u32 kAdviceMessageKind = 1;

// `orr r7, r0, #4`.
constexpr u32 kAdviceFlagsOr = 4;

// 0x3F34FDF4, loaded into s0 and copied to s1 for the 0x2BFDFC call.
constexpr f32 kAdviceCoefficient = 0.707f;

}  // namespace func_1e2af0

// 0x002C2B1C: engine context singleton (`*(*(0x0043E2A8 + 4)) + 0xAC8C`).
extern "C" u8* engine_func_002c2b1c(void);

// 0x002BFFAC: profile byte at `0x004C5634 + 0x1E4`.
extern "C" u32 script_vm_func_002bffac(void);

// 0x002BFF9C: profile byte at `0x004C5634 + 0x1E5`.
extern "C" u32 script_vm_func_002bff9c(void);

// 0x002C0BA8: event-flag test, non-zero when the flag bit is set.
extern "C" u32 script_vm_func_002c0ba8(u32 flag_id);

// 0x002A8A1C: count of leading non-negative s8 entries in a 24-entry table.
extern "C" u32 camp_func_002a8a1c(void);

// 0x00290A38: save-data entry word for `id`.
extern "C" u32 camp_func_00290a38(u32 id);

// 0x0025C1DC: elapsed seconds since the save timestamp (0 when in the future,
// -1 when no timestamp is armed).
extern "C" s32 func_0025c1dc(void);

// 0x0033426C: signed 16-bit field at `+0x1C` of the shared record.
extern "C" s32 script_vm_func_0033426c(void);

// 0x0028D5B4: signed 16-bit field at `+0x2A` of the shared record.
extern "C" s32 camp_func_0028d5b4(void);

// 0x002BFDFC: queues one script message record (kind, message id, byte, flags,
// two floats).
extern "C" u32 script_vm_func_002bfdfc(u32 kind, u32 message_id,
                                       u32 byte_argument, u32 flags,
                                       f32 coefficient_a, f32 coefficient_b);

extern "C" u32 script_vm_func_001e2af0(void) {
    using namespace func_1e2af0;

    u8* const context = engine_func_002c2b1c();

    // The profile byte is read before the suppression checks and its `| 4`
    // form is kept live across the whole body for the final message call.
    const u32 profile_byte = script_vm_func_002bffac();
    const u32 profile_flags = profile_byte | kAdviceFlagsOr;

    if (*reinterpret_cast<const u8*>(kUiBlockAddress + kUiBlockHoldOffset) !=
        0) {
        return profile_byte;
    }

    const u32 command_array_address =
        *reinterpret_cast<const u32*>(kCommandArrayPointerAddress);
    const u32 pending_command =
        *reinterpret_cast<const u32*>(command_array_address);
    if (pending_command != 0) {
        return pending_command;
    }

    if (script_vm_func_002c0ba8(kAdviceEventFlag) == 0) {
        return 0;
    }

    s32 index = *reinterpret_cast<const s8*>(context + kAdviceIndexOffset);

    switch (index) {
    case 1: {
        // `cmp r0, #1` / `movlt r4, #2`: an empty roster advances to entry 2,
        // otherwise entry 1 is shown and the state simply moves on.
        const s32 populated = static_cast<s32>(camp_func_002a8a1c());
        if (populated < 1) {
            index = 2;
        }
        break;
    }
    case 5:
        // The unsigned window `elapsed - 1800 <= 1800` keeps entry 5.
        if (camp_func_00290a38(kSaveDataEntryId) != 0) {
            const u32 elapsed = static_cast<u32>(func_0025c1dc());
            if (elapsed - kSaveGateWindow <= kSaveGateWindow) {
                break;
            }
        }
        index = 6;
        [[fallthrough]];
    case 6:
        // The unsigned window `elapsed - 3600 <= 3600` keeps entry 6.
        if (camp_func_00290a38(kSaveDataEntryId) != 0) {
            const u32 elapsed = static_cast<u32>(func_0025c1dc());
            if (elapsed - kSaveGateSecond <= kSaveGateSecond) {
                break;
            }
        }
        index = 7;
        [[fallthrough]];
    case 7:
        // `cmp r1, r0` with r1 = 0x1C20: entry 7 stays while elapsed >= 7200 s.
        if (camp_func_00290a38(kSaveDataEntryId) != 0) {
            const u32 elapsed = static_cast<u32>(func_0025c1dc());
            if (kSaveGateThird <= elapsed) {
                break;
            }
        }
        index = 8;
        [[fallthrough]];
    case 8: {
        // `add r2, r6, r6, lsr #31` / `cmp r0, r2, asr #1` is a signed
        // division of the first field by two, truncated toward zero.
        const s32 half_value = script_vm_func_0033426c();
        const s32 current_value = camp_func_0028d5b4();
        if (current_value >= half_value / 2) {
            index = 0;
        }
        break;
    }
    default:
        // Entries 0, 2, 3, 4 and out-of-range indices are emitted as-is.
        break;
    }

    // The pointer is re-read here; the earlier suppression check used a
    // separate load, so helper side effects on 0x00447A98 are observed.
    u32* const command_array = reinterpret_cast<u32*>(
        *reinterpret_cast<const u32*>(kCommandArrayPointerAddress));
    const u32 entry_address =
        kAdviceTableAddress + static_cast<u32>(index) * kAdviceEntryStride;
    const u32* const entry = reinterpret_cast<const u32*>(entry_address);

    command_array[kCommandKindIndex] = kCommandKind;
    command_array[kCommandArgumentIndex] = 0;
    command_array[kCommandDataIndex] = entry_address + kAdviceTextOffset;

    const u32 coefficient_argument = script_vm_func_002bff9c();
    script_vm_func_002bfdfc(kAdviceMessageKind, entry[0], coefficient_argument,
                            profile_flags, kAdviceCoefficient,
                            kAdviceCoefficient);

    s32 next_index = index + 1;
    if (next_index >= static_cast<s32>(kAdviceEntryCount)) {
        next_index = 0;
    }
    context[kAdviceIndexOffset] = static_cast<u8>(next_index);
    return static_cast<u32>(next_index);
}

// DECOMP_FUNC(0x001f6704, 420)
//
// Recovered contract (ARM 0x001F6704..0x001F688F plus the six literal words at
// 0x001F6890..0x001F68A7: 0.0f, 0x0044EA00, 0.5f, 2*pi = 0x40C90FDB,
// 1/18 = 0x3D638E39 and 128/pi = 0x4222F983):
//   * `object` is the sub-object selected by the only caller (0x002C7288):
//     `r0 = *(u32*)(parent + 0x24) + 0xC0` when the byte at `+0xCF` is set.
//     Only five fields are read:
//       - `+0x0C..+0x0F` is a four-byte RGBA quad.  The word is read with
//         `ldr`, byte-swapped with `rev`, its low byte cleared and the fourth
//         byte `l`d`r`b`'d from `+0x0F` OR'd back in.  After `rev` that byte
//         already *is* the low byte, so the value is `bswap32(word)` =
//         `R << 24 | G << 16 | B << 8 | A`.  The `bic`+`orr` pair is kept
//         verbatim below because it is what the caller's producer
//         (0x002C7090) and this reader agree on.
//       - `+0x14`/`+0x18` and `+0x1C`/`+0x20` are the two xy endpoints.
//     The ring uses the same colour with the alpha byte (the low byte of the
//     byte-swapped value) masked off.
//   * Three separate reads of the render-register global 0x0044EA00: the value
//     forwarded to `ui_func_002c1d3c(base, 0)`, the base used for the
//     render-stack *push* (read after that call and before the
//     `ui_func_002c5f7c(1, 0)` call) and the base used for the *pop* (read at
//     the end of the body).
//   * The push mirrors 0x002F4804: `slots[count]` is captured, `count` is
//     incremented, `slots[count]` receives the `ui_func_002c5f7c(1, 0)` word,
//     and when the node's dirty byte is set *or* the captured value differs
//     from the new one, the node's `+0x1C` callback runs with the new value in
//     r0 and the dirty byte is cleared.  The callback result is dead here
//     (r0 is overwritten by the next instruction).
//   * `dx = to_x - from_x`, `dy = to_y - from_y`, `mid = from + d * 0.5`,
//     `radius = dx * 0.5` (VSUB/VMLA/VMUL, each rounded separately).
//   * `func_0025760c()` flushes the queued sprite batch (`mov r0, #2` then a
//     tail branch to 0x002B03B8); it has no live arguments and its result is
//     not used.
//   * `ui_func_002575fc(rgba, x, y, z)` draws one point sprite: r0 carries the
//     colour and s0..s2 the position (the wrapper supplies s3 = s4 = 0.0f
//     before its tail branch to 0x002B0208).  The centre point is drawn with
//     the full colour at the midpoint, then a closed 19-vertex ring
//     (`i = 0..18`, signed bound 0x13) is drawn with the alpha-cleared colour:
//     `angle = i * 2*pi * (1/18) * (128/pi)`, x = `mid_x + radius*sin(angle)`,
//     y = `mid_y + radius*cos(angle)`, z = 0.  `ui_func_002b73a4` is the table
//     sine and `ui_func_002b740c` the table cosine; both take the angle in
//     units of one 256-entry table step, which is why the caller multiplies by
//     128/pi before the call.  The product chain is kept in the original order
//     (multiply, not a single combined constant) so every intermediate rounds
//     exactly like the ARM code.
//   * `ui_func_0025b988()` flushes the batch again (four-byte tail branch to
//     0x002B80D4 inside ui_func_002b8070); it also takes no arguments and its
//     result is discarded.
//   * Pop: `previous = slots[count]`, `count` is decremented, the new top is
//     `slots[count - 1]` (flat, unchecked like the ARM), and the same callback
//     rule applies.  The callback result, or the new top when no callback ran,
//     is left in r0 and returned.
//
// No stack arguments, no preserved-register surprises: the prologue saves
// r4-r8 plus s16-s23 (d8-d11) and the epilogue restores them, so `SP` at the
// pop is the entry `SP`.  The indirect calls are the render-stack callback
// (`blx r1`) only; it is never null-checked by the original.
namespace func_1f6704 {

// Literal pool 0x001F6890..0x001F68A7.
constexpr f32 kHalf = 0.5f;                 // 0x3F000000
constexpr f32 kZero = 0.0f;                 // 0x00000000
constexpr f32 kFullTurn = 6.2831855f;       // 0x40C90FDB, 2*pi
constexpr f32 kRingFraction = 0.055555556f; // 0x3D638E39, 1/18
constexpr f32 kTableScale = 40.743664f;     // 0x4222F983, 128/pi

// `cmp r4, #0x13` / `blt`: i = 0..18 closes the 18-segment ring.
constexpr s32 kRingSegments = 19;

// `add r4, r4, #0x1000` + `add r4, r4, #0x24C`: render-stack node offset.
constexpr u32 kRenderStackOffset = 0x124C;

// `bic r7, r6, #0xff`: the ring colour drops the alpha byte.
constexpr u32 kAlphaByteMask = 0xFFFFFF00u;

// `mov r0, #1` / `mov r1, #0` before the 0x002C5F7C call.
constexpr u32 kPushKind = 1;
constexpr u32 kPushEnabled = 0;

// `mov r1, #0` before the 0x002C1D3C call.
constexpr u32 kRenderMode = 0;

// The sub-object handed to this routine by 0x002C7288 (`parent + 0x24`, then
// `+0xC0`).  Only the fields read below are named.
struct BillboardParams {
    u8 pad_000[0x0C];
    u32 rgba_word_0c;  // `ldr r0, [r0, #0xc]`
    u8 pad_010[0x04];
    f32 from_x_14;  // `vldmia r5, {s16, s17}` with r5 = object + 0x14
    f32 from_y_18;
    f32 to_x_1c;  // `vldmia r0, {s1, s2}` with r0 = object + 0x1C
    f32 to_y_20;
};

static_assert(offsetof(BillboardParams, rgba_word_0c) == 0x0C);
static_assert(offsetof(BillboardParams, from_x_14) == 0x14);
static_assert(offsetof(BillboardParams, from_y_18) == 0x18);
static_assert(offsetof(BillboardParams, to_x_1c) == 0x1C);
static_assert(offsetof(BillboardParams, to_y_20) == 0x20);

// Render-stack node at 0x0044EA00 + 0x124C, same layout as the node consumed
// by 0x002F4804.  `slots` is a flat word array (`node + 8 + count*4`); the
// original has no bounds check, so the reconstruction indexes past the four
// visible slots exactly like the ARM code.
struct RenderStackNode {
    u32 count;       // +0x00
    u32 pad_004;     // +0x04
    u32 slots[4];    // +0x08..+0x17
    u8 dirty;        // +0x18
    u8 pad_019[3];
    u32 flush_cb;    // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(RenderStackNode, count) == 0x00);
static_assert(offsetof(RenderStackNode, slots) == 0x08);
static_assert(offsetof(RenderStackNode, dirty) == 0x18);
static_assert(offsetof(RenderStackNode, flush_cb) == 0x1C);

// `blx r1` with no null check: the original requires a non-null callback.
using FlushCallback = u32 (*)(u32 value);

inline RenderStackNode* render_stack(void* base) {
    return reinterpret_cast<RenderStackNode*>(
        static_cast<u8*>(base) + kRenderStackOffset);
}

// The closure of the ring in table steps: i * 2*pi * (1/18) * (128/pi).  The
// three multiplications happen in this order in the original (they appear
// twice, once before the sine call and once before the cosine call); one
// variable is enough because the sequence and its rounding are identical.
inline f32 ring_angle(s32 index) {
    return ((static_cast<f32>(index) * kFullTurn) * kRingFraction) *
           kTableScale;
}

}  // namespace func_1f6704

// 0x002C1D3C: selects the render mode (declared with 0x002F4804 above as
// `void ui_func_002c1d3c(void* base, u32 mode)`).
// 0x002C5F7C: builds the render-stack command word (declared above as
// `u32 ui_func_002c5f7c(u32 kind, u32 enabled)`).

// 0x0025760C: `mov r0, #2` then a tail branch to 0x002B03B8, which builds a
// 0x34-byte packet (first word = 2 << 8) and submits it through 0x002ADE34.
// It reads no caller register: r0 is set inside the wrapper and r1 = r0 << 8
// is derived from that constant, so the prototype takes no arguments.
extern "C" void func_0025760c(void);

// 0x002575FC: loads s3 = s4 = 0.0f and tail-branches to 0x002B0208 with the
// caller's r0 and s0..s2.  r0 is the colour, s0..s2 the position.
extern "C" void ui_func_002575fc(u32 rgba, f32 x, f32 y, f32 z);

// 0x002B73A4: table sine over 256 entries per turn; the argument is the turn
// angle scaled by 128/pi (one unit per table step).  Returns s0.
extern "C" f32 ui_func_002b73a4(f32 table_angle);

// 0x002B740C: table cosine with the same argument convention.  Returns s0.
extern "C" f32 ui_func_002b740c(f32 table_angle);

// 0x0025B988: four-byte tail branch to 0x002B80D4, a no-argument batch
// submit/flush path inside ui_func_002b8070.
extern "C" void ui_func_0025b988(void);

extern "C" u32 ui_func_001f6704(void* object) {
    using namespace func_1f6704;

    BillboardParams* const params =
        static_cast<BillboardParams*>(object);

    // The colour and the two endpoints are read before any helper runs.  The
    // byte at +0x0F is fetched separately (`ldrb r1, [r5, #3]`, r5 = object +
    // 0xC) and merged into the byte-swapped word.
    const u32 rgba_word = params->rgba_word_0c;
    const u32 rgba_byte_0f = static_cast<const u8*>(object)[0x0F];
    const u32 color = (__builtin_bswap32(rgba_word) & kAlphaByteMask) |
                      rgba_byte_0f;
    const u32 ring_color = color & kAlphaByteMask;

    ui_func_002c1d3c(smt4::engine::g_RenderRegisterBase, kRenderMode);

    // The push base is captured here, after the render-mode call and before
    // the command-word helper, which may itself rewrite 0x0044EA00.
    void* const push_base = smt4::engine::g_RenderRegisterBase;
    const u32 pushed = ui_func_002c5f7c(kPushKind, kPushEnabled);

    RenderStackNode* const push_node = render_stack(push_base);
    u32* const push_slots = push_node->slots;
    const u32 push_previous = push_slots[push_node->count];
    push_node->count = push_node->count + 1;
    push_slots[push_node->count] = pushed;
    if (push_node->dirty != 0 || push_previous != pushed) {
        reinterpret_cast<FlushCallback>(push_node->flush_cb)(pushed);
        push_node->dirty = 0;
    }

    // The two endpoints are only loaded here, after the push callback: a
    // helper that rewrites the object is observed, exactly like the ARM loads
    // at 0x001F6798 (`object + 0x1C`) and 0x001F67A0 (`object + 0x14`).
    const f32 to_x = params->to_x_1c;
    const f32 to_y = params->to_y_20;
    const f32 from_x = params->from_x_14;
    const f32 from_y = params->from_y_18;

    const f32 delta_x = to_x - from_x;
    const f32 delta_y = to_y - from_y;
    const f32 mid_x = from_x + delta_x * kHalf;
    const f32 mid_y = from_y + delta_y * kHalf;
    const f32 radius = delta_x * kHalf;

    func_0025760c();

    ui_func_002575fc(color, mid_x, mid_y, kZero);

    for (s32 index = 0; index < kRingSegments; ++index) {
        const f32 angle = ring_angle(index);
        const f32 sine = ui_func_002b73a4(angle);
        const f32 cosine = ui_func_002b740c(angle);
        ui_func_002575fc(ring_color, mid_x + radius * sine,
                         mid_y + radius * cosine, kZero);
    }

    ui_func_0025b988();

    // The pop re-reads 0x0044EA00; the node captured for the callback is the
    // one addressed by *this* read even if the callback switches the global.
    RenderStackNode* const pop_node =
        render_stack(smt4::engine::g_RenderRegisterBase);
    u32* const pop_slots = pop_node->slots;
    const u32 pop_count = pop_node->count;
    const u32 pop_previous = pop_slots[pop_count];
    pop_node->count = pop_count - 1;
    const u32 new_top = pop_slots[pop_count - 1];
    if (pop_node->dirty != 0 || pop_previous != new_top) {
        const u32 result =
            reinterpret_cast<FlushCallback>(pop_node->flush_cb)(new_top);
        pop_node->dirty = 0;
        return result;
    }
    return new_top;
}

// DECOMP_FUNC(0x002d8fac, 420)
//
// Recovered contract (ARM 0x002D8FAC..0x002D914F; the last four bytes are the
// literal 0x0044DE28, the save/load UI manager):
//   * `manager = (void*)0x0044DE28`; `work = manager->work` is read once and
//     kept in r4 for the whole body.  `manager->selected` is read three times:
//     for the equality/active-page test, again after the three state helpers
//     to address the slot page for the copy block, and a third time after
//     0x0029A384 to re-address the page for the 0x0026B810 flag test.  The
//     re-reads are observable: any helper that rewrites the manager field
//     changes which page is used.
//   * Three early exits return the initially loaded selection in r0 without
//     touching the manager: `work->applied_selection_18 == selected`, then a
//     non-zero `work->busy_28`, then a non-zero `work->transition_355`.
//   * The active-page byte is `work[selected + 0x34C]` (a byte index, no
//     stride).  Zero takes the deactivate path: 0x0029E260(0),
//     0x0029EB14(1), then a tail branch to 0x00299974(0).
//   * Otherwise the routine sets `work->transition_355 = 1`, calls
//     0x0029E260(1), 0x0029EB14(1), 0x00299974(0), then copies the selected
//     0x80-byte page at `work + 0x24C + selected*0x80` into the profile object
//     addressed by `work->profile_350`.  The page is re-addressed after the
//     three helpers; the profile pointer is re-loaded before every later use
//     (`+0x350` is writable by the helpers).
//   * The copy block is fixed-order and mixes word, halfword and byte
//     accesses, including unaligned words at page +0x3E and profile +0x0E.
//     0x002BCF58 copies 14 bytes (page +0x30 -> profile +0x1C), 0x002BF86C
//     copies the page's NUL-terminated text to profile +0x4C and to
//     `0x002C0B94() + 0x54`.  The 0x002C0B94 result is `[0x0043E2A8]+4 + 0x88`.
//   * 0x0029A384(work->profile_350) hands the profile to the status manager
//     (it copies it to status work +0x1300 and sets status flags).  The page
//     is re-addressed from the manager; when the resulting pointer is null the
//     0x0026B810 call is skipped.  Otherwise 0x0026B810 receives 1 when the
//     page byte at +0x64 is non-zero and 0 otherwise.
//   * 0x0029C768(0) runs next, then 0x002B66EC() (which returns
//     `[0x0043E2A8]+4 + 0x90`) is used as the destination of a 14-byte copy
//     from the current `work->profile_350`.  Finally the halfwords at profile
//     +8 and +0xA are dispatched through 0x002998D8(1, ...) and
//     (2, ...), and the halfword at profile +6 is passed to
//     0x002998D8(0, ...) as the tail branch whose r0 becomes this function's
//     return value.  All three profile addresses are re-loaded from
//     `work->profile_350` immediately before use.
//   * No stack arguments and no indirect calls.  The prologue saves r4-r8 plus
//     lr (r8 is not otherwise used) and every exit restores the entry SP.  No
//     helper argument or the profile pointer is null-checked by the original.
//
// The state dispatchers 0x00299974 and 0x002998D8 are declared returning u32
// only so the two tail branches can forward the r0 value the ARM leaves in the
// caller; the real callers ignore this function's result.

extern "C" void camp_func_0029e260(u32 mode);
extern "C" void ui_func_0029eb14(u32 mode);
extern "C" u32 ui_func_00299974(u32 mode);
extern "C" void ui_func_002bcf58(void* dst, const void* src, u32 count);
extern "C" void engine_func_002bf86c(char* dst, const char* src);
extern "C" void* ui_func_002c0b94(void);
extern "C" void engine_func_0029a384(void* profile);
extern "C" void script_vm_func_0029c768(u32 mode);
extern "C" void* script_vm_func_002b66ec(void);
extern "C" u32 ui_func_002998d8(u32 mode, u32 id);

namespace smt4::ui {
void Status_SetMode1EB9(u8 mode);  // 0x0026B810
}

namespace func_2d8fac {

constexpr u32 kManagerAddress = 0x0044DE28;

constexpr u32 kActiveByteOffset = 0x34C;
constexpr u32 kSlotPageOffset = 0x24C;
constexpr u32 kSlotPageStride = 0x80;
constexpr u32 kCopyLength = 0x0E;

struct Work;

struct __attribute__((packed)) Manager {
    u8 pad_00[0x04];
    Work* work;       // +0x04: `ldr r4, [r7, #4]`
    u32 selected;     // +0x08: `ldr r0, [r7, #8]`
};

struct __attribute__((packed)) Work {
    u8 pad_00[0x18];
    u32 applied_selection;  // +0x18: `ldr/str [r4, #0x18]`
    u8 pad_1c[0x0C];
    u8 busy;                // +0x28: `ldrb [r4, #0x28]`
    u8 pad_29[0x323];
    u8 active[2];           // +0x34C: indexed as work[selected + 0x34C]
    u8 pad_34e[0x02];
    u32 profile;            // +0x350: profile object pointer
    u8 pad_354;
    u8 transition;          // +0x355: `ldrb/strb [r4, #0x355]`
    u8 pad_356[0x32];
};

// One 0x80-byte save/load slot page.  Only the fields this routine touches are
// named; the text at +0x00 is copied as a NUL-terminated string and the fields
// from +0x12 onward follow it in memory.
struct __attribute__((packed, may_alias)) SlotPage {
    char text_00[0x12];     // +0x00: strcpy source
    u32 word_12;            // +0x12 -> profile +0x00
    u32 word_16;            // +0x16 -> profile +0x04
    u32 word_1a;            // +0x1A -> profile +0x08
    u16 half_1e;            // +0x1E -> profile +0x0C
    u32 word_20;            // +0x20 -> profile +0x30
    u16 half_24;            // +0x24 -> profile +0x2A
    u16 half_26;            // +0x26 -> profile +0x2C
    u8 pad_28[0x08];
    u8 data_30[0x0E];       // +0x30 -> profile +0x1C (0x002BCF58, 14 bytes)
    u32 word_3e;            // +0x3E -> profile +0x0E (unaligned word)
    u32 word_42;            // +0x42 -> profile +0x12
    u32 word_46;            // +0x46 -> profile +0x16
    u16 half_4a;            // +0x4A -> profile +0x1A
    u8 byte_4c;             // +0x4C -> profile +0x76
    u8 pad_4d[0x17];
    u8 byte_64;             // +0x64: status mode source
    u8 pad_65[0x1B];
};

// Profile object addressed by work +0x350.  The original has no null check and
// no known total size; this view covers every byte the routine reads or writes.
struct __attribute__((packed, may_alias)) Profile {
    u32 word_00;            // +0x00
    u32 word_04;            // +0x04
    u32 word_08;            // +0x08
    u16 half_0c;            // +0x0C
    u32 word_0e;            // +0x0E (unaligned word)
    u32 word_12;            // +0x12
    u32 word_16;            // +0x16
    u16 half_1a;            // +0x1A
    u8 data_1c[0x0E];       // +0x1C..+0x29
    u16 half_2a;            // +0x2A
    u16 half_2c;            // +0x2C
    u8 pad_2e[0x02];
    u32 word_30;            // +0x30
    u8 pad_34[0x18];
    char text_4c[0x2A];     // +0x4C: strcpy destination
    u8 byte_76;             // +0x76
};

static_assert(offsetof(Manager, work) == 0x04);
static_assert(offsetof(Manager, selected) == 0x08);
static_assert(offsetof(Work, applied_selection) == 0x18);
static_assert(offsetof(Work, busy) == 0x28);
static_assert(offsetof(Work, active) == 0x34C);
static_assert(offsetof(Work, profile) == 0x350);
static_assert(offsetof(Work, transition) == 0x355);
static_assert(sizeof(Work) == 0x388);
static_assert(offsetof(SlotPage, word_12) == 0x12);
static_assert(offsetof(SlotPage, word_16) == 0x16);
static_assert(offsetof(SlotPage, word_1a) == 0x1A);
static_assert(offsetof(SlotPage, half_1e) == 0x1E);
static_assert(offsetof(SlotPage, word_20) == 0x20);
static_assert(offsetof(SlotPage, half_24) == 0x24);
static_assert(offsetof(SlotPage, half_26) == 0x26);
static_assert(offsetof(SlotPage, data_30) == 0x30);
static_assert(offsetof(SlotPage, word_3e) == 0x3E);
static_assert(offsetof(SlotPage, word_42) == 0x42);
static_assert(offsetof(SlotPage, word_46) == 0x46);
static_assert(offsetof(SlotPage, half_4a) == 0x4A);
static_assert(offsetof(SlotPage, byte_4c) == 0x4C);
static_assert(offsetof(SlotPage, byte_64) == 0x64);
static_assert(sizeof(SlotPage) == 0x80);
static_assert(offsetof(Profile, word_00) == 0x00);
static_assert(offsetof(Profile, word_04) == 0x04);
static_assert(offsetof(Profile, word_08) == 0x08);
static_assert(offsetof(Profile, half_0c) == 0x0C);
static_assert(offsetof(Profile, word_0e) == 0x0E);
static_assert(offsetof(Profile, word_12) == 0x12);
static_assert(offsetof(Profile, word_16) == 0x16);
static_assert(offsetof(Profile, half_1a) == 0x1A);
static_assert(offsetof(Profile, data_1c) == 0x1C);
static_assert(offsetof(Profile, half_2a) == 0x2A);
static_assert(offsetof(Profile, half_2c) == 0x2C);
static_assert(offsetof(Profile, word_30) == 0x30);
static_assert(offsetof(Profile, text_4c) == 0x4C);
static_assert(offsetof(Profile, byte_76) == 0x76);
static_assert(sizeof(Profile) == 0x77);

// The ARM forms these addresses with 32-bit adds, so the index arithmetic is
// kept in u32 and the byte address is computed explicitly.
inline u8* byte_at(void* base, u32 offset) {
    return reinterpret_cast<u8*>(reinterpret_cast<u32>(base) + offset);
}

inline SlotPage* slot_page(Work* work, u32 selected) {
    return reinterpret_cast<SlotPage*>(
        byte_at(work, kSlotPageOffset + selected * kSlotPageStride));
}

inline u8 active_byte(Work* work, u32 selected) {
    return *byte_at(work, kActiveByteOffset + selected);
}

inline Profile* profile_view(Work* work) {
    return reinterpret_cast<Profile*>(work->profile);
}

}  // namespace func_2d8fac

extern "C" u32 ui_func_002d8fac(void) {
    using namespace func_2d8fac;

    Manager* const manager = reinterpret_cast<Manager*>(kManagerAddress);
    Work* const work = manager->work;
    const u32 selected = manager->selected;

    if (work->applied_selection == selected) {
        return selected;
    }
    if (work->busy != 0) {
        return selected;
    }
    if (work->transition != 0) {
        return selected;
    }
    work->applied_selection = selected;

    if (active_byte(work, selected) == 0) {
        camp_func_0029e260(0);
        ui_func_0029eb14(1);
        return ui_func_00299974(0);
    }

    work->transition = 1;
    camp_func_0029e260(1);
    ui_func_0029eb14(1);
    ui_func_00299974(0);

    // Re-read the manager: the three helpers may have changed the selection.
    SlotPage* const page = slot_page(work, manager->selected);
    Profile* const profile = profile_view(work);

    profile->word_00 = page->word_12;
    profile->word_04 = page->word_16;
    profile->word_08 = page->word_1a;
    profile->half_0c = page->half_1e;
    profile->word_0e = page->word_3e;
    profile->word_12 = page->word_42;
    profile->word_16 = page->word_46;
    profile->half_1a = page->half_4a;

    ui_func_002bcf58(byte_at(profile, 0x1C), byte_at(page, 0x30),
                     kCopyLength);

    profile->half_2a = page->half_24;
    profile->half_2c = page->half_26;
    profile->word_30 = page->word_20;

    engine_func_002bf86c(profile->text_4c, page->text_00);
    profile->byte_76 = page->byte_4c;

    u8* const game_work_88 = static_cast<u8*>(ui_func_002c0b94());
    engine_func_002bf86c(reinterpret_cast<char*>(game_work_88 + 0x54),
                         page->text_00);

    engine_func_0029a384(reinterpret_cast<void*>(work->profile));

    // The flag test re-addresses the page from the manager after 0x0029A384.
    SlotPage* const refresh_page = slot_page(work, manager->selected);
    if (refresh_page != nullptr) {
        smt4::ui::Status_SetMode1EB9(refresh_page->byte_64 != 0 ? 1 : 0);
    }

    script_vm_func_0029c768(0);

    void* const game_work_90 = script_vm_func_002b66ec();
    ui_func_002bcf58(game_work_90,
                     reinterpret_cast<void*>(work->profile), kCopyLength);

    ui_func_002998d8(1, static_cast<u16>(profile_view(work)->word_08));
    ui_func_002998d8(2, static_cast<u16>(profile_view(work)->word_08 >> 16));
    return ui_func_002998d8(
        0, static_cast<u16>(profile_view(work)->word_04 >> 16));
}

// DECOMP_FUNC(0x0030f760, 420)
//
// Recovered contract (ARM 0x0030F760..0x0030F8EC plus the five literal words
// at 0x0030F8F0..0x0030F900: record base 0x004C2424, base 0x004049B4, the
// render-register global 0x0044EA00, 100.0f and the divide-by-twelve magic
// 0x2AAAAAAB):
//   * The twelve words at 0x004049B4 + 0x90 = 0x00404A44 (the second copy of
//     the 12-entry color table) are copied to the stack before anything else.
//     `ldm r1, {r1,r2,r3,r4,r6,r7,r8,ip}` plus
//     `add r1, r0, #0xB0; ldm r1, {r1,r2,r3}` and `ldr r0, [r0, #0xBC]` read
//     the contiguous words 0x00404A44..0x00404A70.
//   * `count = *(s32*)0x004C3224` (0x004C2424 + 0xE00).  Exactly zero returns
//     0 without touching the render stack; a negative count still pushes and
//     pops and draws nothing (the loop bound is `bgt`).
//   * Push a viewport command onto the render stack node at
//     `*0x0044EA00 + 0x124C`: `slot[count]` is the previous top, `count` is
//     incremented and `slot[count]` receives `ui_func_002c5f7c(5, 1)`.  If the
//     node's dirty byte is non-zero, or the previous top differs from the new
//     value, the node's flush callback at `+0x1C` is invoked with the new value
//     in r0 and the dirty byte is cleared.  The base is captured before the
//     helper runs.
//   * `ui_func_002c1d3c(*0x0044EA00, 0)` selects the render mode (the global is
//     re-read here).
//   * For every 0x1C-byte record `i` while `i < *(s32*)0x004C3224` (signed
//     bound, re-read every iteration) draw one element with func_0029705c:
//       - the color word is `table[i % 12] | 0x70`, passed in r0..r3;
//       - the four vec3 arguments are
//         (rec+0x00, s16, rec+0x08), (rec+0x00, s16, rec+0x14),
//         (rec+0x0C, s16, rec+0x08), (rec+0x0C, s16, rec+0x14)
//         with `s16 = incoming_s0 + 100.0f`.
//   * Pop the render stack node (the global is re-read a third time): the same
//     callback rule applies, and the function returns the popped value or the
//     callback result.
// Only the incoming float register s0 is live; r0..r3 are ignored.  The table
// is read through its absolute address, so a modified global table is honoured
// exactly like the original copy.  The record layout matches the documented
// 0x1C-byte entries of func_002d4ef4 (+0x00/+0x08/+0x0C/+0x14 are the four
// bounding-box floats).
namespace func_30f760 {

constexpr u32 kRecordBase = 0x004C2424;
constexpr u32 kRecordCountAddress = 0x004C3224;  // kRecordBase + 0xE00
constexpr u32 kRecordStride = 0x1C;

// 0x004049B4 + 0x90: the twelve color/format words copied to the stack.
constexpr u32 kColorTableAddress = 0x00404A44;
constexpr u32 kColorCount = 12;
constexpr u32 kColorCommandBits = 0x70;

constexpr u32 kRenderStackOffset = 0x124C;  // *0x0044EA00 + 0x124C
constexpr f32 kVerticalStep = 100.0f;       // 0x42C80000

// `mov r0, #5` / `mov r1, #1` before the 0x002C5F7C call and `mov r1, #0`
// before the 0x002C1D3C call.
constexpr u32 kViewportCommand = 5;
constexpr u32 kViewportEnabled = 1;
constexpr u32 kRenderMode = 0;

// Render-stack node at render_base + 0x124C.  `slots` is addressed as a flat
// word array (`node + 8 + count*4`); the original has no bounds check, so the
// reconstruction indexes past the four visible slots exactly like the ARM.
struct RenderStackNode {
    u32 count;      // +0x00
    u32 pad_004;    // +0x04
    u32 slots[4];   // +0x08..+0x17
    u8 dirty;       // +0x18
    u8 pad_019[3];
    u32 flush_cb;   // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(RenderStackNode, count) == 0x00);
static_assert(offsetof(RenderStackNode, slots) == 0x08);
static_assert(offsetof(RenderStackNode, dirty) == 0x18);
static_assert(offsetof(RenderStackNode, flush_cb) == 0x1C);

// `blx r1` with no null check: the original requires a non-null callback.
using FlushCallback = u32 (*)(u32 value);

inline RenderStackNode* render_stack(void* base) {
    return reinterpret_cast<RenderStackNode*>(
        static_cast<u8*>(base) + kRenderStackOffset);
}

inline s32 load_record_count() {
    return *reinterpret_cast<const s32*>(kRecordCountAddress);
}

}  // namespace func_30f760

// 0x002C5F7C: builds the 0x1F51 viewport command word for (5, 1).
extern "C" u32 ui_func_002c5f7c(u32 kind, u32 enabled);

// 0x002C1D3C: selects the render mode on the render-register block.
extern "C" void ui_func_002c1d3c(void* base, u32 mode);

// 0x0029705C: submits one four-corner element.  r0..r3 carry the same color
// word; s0..s11 carry four vec3 corners.
extern "C" void func_0029705c(u32 color_a, u32 color_b, u32 color_c,
                              u32 color_d, f32 x0, f32 y0, f32 z0, f32 x1,
                              f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 x3,
                              f32 y3, f32 z3);

extern "C" u32 ui_func_0030f760(f32 vertical_offset) {
    using namespace func_30f760;

    // The twelve words are copied before any helper runs and the loop reads the
    // copy, so a helper that rewrites 0x00404A44 cannot affect this call.
    u32 color_table[kColorCount];
    {
        const u32* const source =
            reinterpret_cast<const u32*>(kColorTableAddress);
        for (u32 index = 0; index < kColorCount; ++index) {
            color_table[index] = source[index];
        }
    }

    if (load_record_count() == 0) {
        return 0;
    }

    // The original captures the base before the viewport-command helper runs,
    // then re-reads the global for the render-mode call and again for the pop.
    void* const push_base = smt4::engine::g_RenderRegisterBase;
    const u32 pushed = ui_func_002c5f7c(kViewportCommand, kViewportEnabled);
    RenderStackNode* const push_node = render_stack(push_base);
    u32* const push_slots = push_node->slots;
    const u32 push_count = push_node->count;
    const u32 push_previous = push_slots[push_count];
    push_node->count = push_count + 1;
    push_slots[push_count + 1] = pushed;
    if (push_node->dirty != 0 || push_previous != pushed) {
        reinterpret_cast<FlushCallback>(push_node->flush_cb)(pushed);
        push_node->dirty = 0;
    }

    ui_func_002c1d3c(smt4::engine::g_RenderRegisterBase, kRenderMode);

    const f32 draw_y = vertical_offset + kVerticalStep;

    // The count is re-read from 0x004C3224 every iteration, exactly like the
    // `ldr r0, [r5, #0xE00]` in the loop tail, so a helper that grows or
    // shrinks the record list changes the trip count.
    for (s32 index = 0; index < load_record_count(); ++index) {
        const u8* const record = reinterpret_cast<const u8*>(
            kRecordBase + static_cast<u32>(index) * kRecordStride);
        const f32 value_00 = *reinterpret_cast<const f32*>(record + 0x00);
        const f32 value_08 = *reinterpret_cast<const f32*>(record + 0x08);
        const f32 value_0c = *reinterpret_cast<const f32*>(record + 0x0C);
        const f32 value_14 = *reinterpret_cast<const f32*>(record + 0x14);
        const u32 color =
            color_table[static_cast<u32>(index) % kColorCount] |
            kColorCommandBits;

        func_0029705c(color, color, color, color,
                      value_00, draw_y, value_08,
                      value_00, draw_y, value_14,
                      value_0c, draw_y, value_08,
                      value_0c, draw_y, value_14);
    }

    RenderStackNode* const pop_node =
        render_stack(smt4::engine::g_RenderRegisterBase);
    u32* const pop_slots = pop_node->slots;
    const u32 pop_count = pop_node->count;
    const u32 pop_previous = pop_slots[pop_count];
    pop_node->count = pop_count - 1;
    const u32 new_top = pop_slots[pop_count - 1];
    if (pop_node->dirty != 0 || pop_previous != new_top) {
        const u32 result =
            reinterpret_cast<FlushCallback>(pop_node->flush_cb)(new_top);
        pop_node->dirty = 0;
        return result;
    }
    return new_top;
}

// DECOMP_FUNC(0x00126480, 424)
//
// Claims the first free voice pointer in the active stream slot, asks the
// +0x184 manager virtual to allocate the voice, then seeds and retargets its
// envelope.  Integer arguments arrive in r0/r1/r2 and the two float arguments
// in s0/s1; the s32 result is returned in r0.
//
// Direct call targets (all BL in the original):
//   0x002BF85C  engine_func_002bf85c   tests AsdSoundSystem.field_004
//   0x00141940  engine_func_00141940   nested system/object state test
//   0x002C1F44  func_002c1f44          registers the object with +0x250
//   0x002BCDF8  func_002bcdf8          manager virtual -> voice slot
//   0x002BCD94  func_002bcd94          envelope retarget (r1 mode, s0 target)
extern "C" u32 engine_func_002bf85c(const void* system);
extern "C" u32 engine_func_00141940(const void* system, const void* object);
extern "C" u32 func_002c1f44(const void* object);
extern "C" u32 func_002bcdf8(void* registry, void** slot, const void* object,
                             u32 arg3);
extern "C" void func_002bcd94(void* voice, u32 mode, f32 target);

namespace func_126480 {

constexpr u32 kSoundSystemAddress = 0x004E1F68;
constexpr u32 kActiveStreamOffset = 0x1204;  // SoundSystem.field_1204
constexpr u32 kRegistryOffset = 0x0184;      // manager sub-object for 2BCDF8
constexpr u32 kLevelBiasBits = 0x42800000;   // 64.0f
constexpr u32 kLevelStepBits = 0x3C810204;   // 0x1.020408p-6
constexpr u32 kClampBits = 0x40000000;       // 2.0f
constexpr u32 kVoiceSlotCount = 8;
constexpr u32 kAllocationSuccessMask = 0xFF;

// The eight voice pointers of the active stream slot start at +0x20.  The rest
// of the slot belongs to other routines and is not modelled here.
struct StreamVoiceTable {
    u8 pad_00[0x20];
    void* voices[kVoiceSlotCount];      // +0x20..+0x3C
};
static_assert(offsetof(StreamVoiceTable, voices) == 0x20);
static_assert(sizeof(StreamVoiceTable) == 0x40);

struct SoundSystemView {
    u8 pad_00[kActiveStreamOffset];
    StreamVoiceTable* active_stream;    // +0x1204
};
static_assert(offsetof(SoundSystemView, active_stream) ==
              kActiveStreamOffset);

// Voice fields written here; 0x002BCD94 also rewrites +0xA0..+0xAC.
struct VoiceView {
    u8 pad_00[0xB4];
    f32 field_b4;                       // +0xB4
    f32 field_b8;                       // +0xB8
};
static_assert(offsetof(VoiceView, field_b4) == 0xB4);
static_assert(offsetof(VoiceView, field_b8) == 0xB8);

inline VoiceView* voice_at(StreamVoiceTable* table, s32 slot) {
    return reinterpret_cast<VoiceView*>(table->voices[slot]);
}

// 0x126554..0x126588.  Level 0 maps to 0.0f; otherwise the unsigned level is
// converted to float, biased by 64.0f and scaled.  The default is 1.0f and the
// result is clamped to 2.0f by comparing the *bit pattern* as a signed integer
// against 0x40000000, not by a floating-point comparison.
f32 level_scale(u32 level) {
    if (level == 0) {
        return 0.0f;
    }
    const f32 bias = __builtin_bit_cast(f32, kLevelBiasBits);
    const f32 step = __builtin_bit_cast(f32, kLevelStepBits);
    f32 scale = 1.0f + (static_cast<f32>(level) - bias) * step;
    const u32 bits = __builtin_bit_cast(u32, scale);
    if (static_cast<s32>(bits) > static_cast<s32>(kClampBits)) {
        scale = __builtin_bit_cast(f32, kClampBits);
    }
    return scale;
}

}  // namespace func_126480

extern "C" s32 engine_func_00126480(void* object, u32 level, u32 target,
                                    f32 fade_a, f32 fade_b) {
    using namespace func_126480;

    SoundSystemView* const system =
        reinterpret_cast<SoundSystemView*>(kSoundSystemAddress);
    StreamVoiceTable* const table = system->active_stream;
    if (table == nullptr) {
        return -1;
    }

    // 0x1264B8..0x1264DC: first free slot, scanned 0..7.  All eight occupied
    // returns the -1 sentinel.
    s32 slot = -1;
    for (u32 index = 0; index < kVoiceSlotCount; ++index) {
        if (table->voices[index] == nullptr) {
            slot = static_cast<s32>(index);
            break;
        }
    }
    if (slot == -1) {
        return -1;
    }

    // 0x1264E8..0x126528: manager gates.  The first two return the claimed slot
    // index directly; the third returns -1.
    if (engine_func_002bf85c(system) == 0) {
        return slot;
    }
    if (engine_func_00141940(system, object) == 0) {
        return slot;
    }
    if (func_002c1f44(object) == 0) {
        return -1;
    }

    // 0x12652C..0x126544: the manager virtual receives the slot address and is
    // expected to publish the allocated voice through it.
    void** const slot_pointer = &table->voices[slot];
    void* const registry = reinterpret_cast<void*>(
        kSoundSystemAddress + kRegistryOffset);
    const u32 allocation = func_002bcdf8(registry, slot_pointer, object, 0);
    const bool allocated = (allocation & kAllocationSuccessMask) == 0;
    const f32 scale = level_scale(level);

    // 0x12658C..0x1265BC: seed the voice, then write the 0.0f/1.0f endpoints.
    if (voice_at(table, slot) != nullptr) {
        func_002bcd94(voice_at(table, slot), 0, 0.0f);
        voice_at(table, slot)->field_b8 = 1.0f;
        voice_at(table, slot)->field_b4 = 0.0f;
    }

    // 0x1265C0..0x1265D0: retarget to the requested mode with the level scale.
    if (voice_at(table, slot) != nullptr) {
        func_002bcd94(voice_at(table, slot), target, scale);
    }

    // 0x1265D4..0x1265F0: final endpoints from the two float arguments.
    if (voice_at(table, slot) != nullptr) {
        voice_at(table, slot)->field_b8 = fade_a;
    }
    if (voice_at(table, slot) != nullptr) {
        voice_at(table, slot)->field_b4 = fade_b;
    }

    return allocated ? slot : -1;
}

// DECOMP_FUNC(0x002bc3c8, 424)
//
// Closes the current command-buffer segment of the active render node and
// appends one 28-byte replay entry for it.
//
//   node = *(RenderNode**)(0x004C6290 + 0x9C)   (never null-checked)
//   offset = g_GpuCommandCursor - node->buffer_04
//   node->cursor_0C = offset
//
// If node->committed_14 already equals offset the routine returns without
// emitting anything.  Otherwise the segment length is rounded to
// offset + 0x18 when bit 3 of offset is set, or offset + 0x20 when it is
// clear.  In the clear case an extra 8-byte marker record is appended first:
//
//     {0x00000000, 0x0008025E}   (only when (offset & 8) == 0)
//     {0x00000001, 0x000F0111}
//     {0x00000001, 0x000F0110}
//     {0x12345678, 0x000F0010}
//
// Each record is appended only while g_GpuCommandCursor is below
// g_GpuCommandEnd (unsigned `bhs` on the cursor), and the bound is re-read for
// every record.
//
// The entry at node->entries_18 + node->count_20 * 28 receives:
//     +0x00 u8   1
//     +0x04 u32  node->buffer_04 + node->committed_14
//     +0x08 u32  node->cursor_0C - node->committed_14
//     +0x0C u32  (existing word & ~2) | (node->enabled_3D ? 1 : 0)
// node->writer_34, when non-null, is called as writer(node, entry) through
// 0x002AA8B0 before the flags word is read back, so its update to entry+0x0C
// is observed.  Afterwards node->committed_14 is reloaded from node->cursor_0C,
// the 0x004E6C5C lock is acquired (0x0013AF78 -> 0x002C3AA8), the count is
// re-read from node->count_20 and incremented, and the same lock is released
// (0x0013AF88 -> 0x002C3A24) as a tail branch.
//
// When 0x004C6290+0xA0 equals this node and byte +0x12 is non-zero, byte +0x11
// is tested: when clear it is set to 1 and 0x002BA5F8 flushes the pending
// entry list.
//
// Direct call targets:
//   0x002AA8B0  battle_func_002aa8b0  pending-entry writer
//   0x0013AF78  battle_func_0013af78  lock acquire thunk (r0 overwritten)
//   0x002BA5F8  battle_func_002ba5f8  pending-entry flush
//   0x0013AF88  battle_func_0013af88  lock release thunk (r0 overwritten)
//
// Both lock thunks load 0x004E6C5C into r0 themselves, so the r0 values at
// those calls are dead; they are still forwarded so the differential runner can
// compare the register state exactly.  r0 is equally dead on the early return
// (the original leaves 0x004652A0 there).
extern "C" void battle_func_002aa8b0(void* node, void* entry);
extern "C" void battle_func_0013af78(u32 dead_r0);
extern "C" u32  battle_func_002ba5f8(u32 dead_r0);
extern "C" void battle_func_0013af88(u32 dead_r0);

// 0x004652A0 / 0x004652A4: bump-allocated GPU command-stream cursor and end.
extern u32* g_GpuCommandCursor;
extern u32* g_GpuCommandEnd;

namespace func_2bc3c8 {

constexpr u32 kRenderStateAddress = 0x004C6290;
constexpr u32 kNodeSlot = 0x9C;
constexpr u32 kOwnerSlot = 0xA0;
constexpr u32 kFlushByte = 0x11;
constexpr u32 kGateByte = 0x12;

constexpr u32 kEntryStride = 28;
constexpr u8  kEntryKind = 1;
constexpr u32 kEntryFlagClearMask = ~2u;
constexpr u32 kEntryEnabledBit = 1u;

constexpr u32 kAlignmentProbeBit = 8;
constexpr u32 kOffsetAddAligned = 0x18;
constexpr u32 kOffsetAddUnaligned = 0x20;

// Literal words at 0x002BC558..0x002BC56C.
constexpr u32 kMarkerWord = 0x0008025E;
constexpr u32 kRecordWordA = 0x000F0111;
constexpr u32 kRecordWordB = 0x000F0110;
constexpr u32 kRecordLeadC = 0x12345678;
constexpr u32 kRecordWordC = 0x000F0010;

// 28-byte replay entry.  The final four bytes are not touched by this routine.
struct RenderEntry {
    u8  kind_00;        // +0x00
    u8  pad_01[3];
    u32 start_04;       // +0x04  absolute command-buffer address
    u32 length_08;      // +0x08  segment length in bytes
    u32 flags_0C;       // +0x0C  bit 0 enabled, bit 1 cleared here, bit 2 writer
    u8  pad_10[0x0C];   // +0x10..+0x1B left untouched
};
static_assert(offsetof(RenderEntry, start_04) == 0x04);
static_assert(offsetof(RenderEntry, length_08) == 0x08);
static_assert(offsetof(RenderEntry, flags_0C) == 0x0C);
static_assert(sizeof(RenderEntry) == kEntryStride);

struct RenderNode {
    u8  pad_00[0x04];
    u8* buffer_04;      // +0x04  command-buffer base
    u32 buffer_size_08; // +0x08
    u32 cursor_0C;      // +0x0C  bytes currently used in the buffer
    u32 field_10;       // +0x10
    u32 committed_14;   // +0x14  cursor value of the last committed segment
    RenderEntry* entries_18;  // +0x18
    u32 field_1C;       // +0x1C
    u32 count_20;       // +0x20  number of valid entries
    u8  pad_24[0x10];
    void* writer_34;    // +0x34  optional pending-entry writer
    u32 field_38;       // +0x38
    u8  field_3C;       // +0x3C
    u8  enabled_3D;     // +0x3D  copied into the entry flags bit 0
};
static_assert(offsetof(RenderNode, buffer_04) == 0x04);
static_assert(offsetof(RenderNode, cursor_0C) == 0x0C);
static_assert(offsetof(RenderNode, committed_14) == 0x14);
static_assert(offsetof(RenderNode, entries_18) == 0x18);
static_assert(offsetof(RenderNode, count_20) == 0x20);
static_assert(offsetof(RenderNode, writer_34) == 0x34);
static_assert(offsetof(RenderNode, enabled_3D) == 0x3D);

struct RenderState {
    u8 pad_00[kFlushByte];
    u8 flush_11;        // +0x11  set to 1 once a flush has been requested
    u8 gate_12;         // +0x12  non-zero enables the flush check
    u8 pad_13[kNodeSlot - 0x13];
    RenderNode* node_9C;   // +0x9C active node
    RenderNode* owner_A0;  // +0xA0 node compared against the active node
};
static_assert(offsetof(RenderState, flush_11) == 0x11);
static_assert(offsetof(RenderState, gate_12) == 0x12);
static_assert(offsetof(RenderState, node_9C) == kNodeSlot);
static_assert(offsetof(RenderState, owner_A0) == kOwnerSlot);

// Appends one 8-byte record when the command stream has room.  The original
// reloads both globals for every record.
inline void append_record(u32 first, u32 second) {
    u32* const cursor = g_GpuCommandCursor;
    if (cursor < g_GpuCommandEnd) {
        cursor[0] = first;
        cursor[1] = second;
        g_GpuCommandCursor = cursor + 2;
    }
}

}  // namespace func_2bc3c8

extern "C" void battle_func_002bc3c8() {
    using namespace func_2bc3c8;

    RenderState* const state =
        reinterpret_cast<RenderState*>(kRenderStateAddress);
    RenderNode* const node = state->node_9C;

    // 0x002BC3D4..0x002BC3F0: segment length and the unchanged guard.
    const u32 offset = reinterpret_cast<u32>(g_GpuCommandCursor) -
                       reinterpret_cast<u32>(node->buffer_04);
    node->cursor_0C = offset;
    if (node->committed_14 == offset) {
        return;
    }

    // The original keeps the entry-time cursor in r1 and uses it for the
    // optional marker record only.
    u32* const segment_start = g_GpuCommandCursor;

    // 0x002BC3F8..0x002BC434: round the segment and emit the marker.
    if ((offset & kAlignmentProbeBit) != 0) {
        node->cursor_0C = offset + kOffsetAddAligned;
    } else {
        node->cursor_0C = offset + kOffsetAddUnaligned;
        if (segment_start < g_GpuCommandEnd) {
            segment_start[0] = 0;
            segment_start[1] = kMarkerWord;
            g_GpuCommandCursor = segment_start + 2;
        }
    }

    append_record(1u, kRecordWordA);
    append_record(1u, kRecordWordB);
    append_record(kRecordLeadC, kRecordWordC);

    // 0x002BC49C..0x002BC4D0: fill the replay entry.
    RenderEntry* const entry = reinterpret_cast<RenderEntry*>(
        reinterpret_cast<u8*>(node->entries_18) +
        node->count_20 * kEntryStride);
    entry->kind_00 = kEntryKind;
    entry->start_04 =
        reinterpret_cast<u32>(node->buffer_04) + node->committed_14;
    entry->length_08 = node->cursor_0C - node->committed_14;

    if (node->writer_34 != nullptr) {
        battle_func_002aa8b0(node, entry);
    }

    // 0x002BC4E8..0x002BC500: the flags word is re-read after the writer call.
    u32 flags = entry->flags_0C & kEntryFlagClearMask;
    if (node->enabled_3D != 0) {
        flags |= kEntryEnabledBit;
    }
    entry->flags_0C = flags;

    // 0x002BC504..0x002BC510: commit, acquire the 0x004E6C5C lock, bump count.
    const u32 committed = node->cursor_0C;
    node->committed_14 = committed;
    battle_func_0013af78(committed);
    node->count_20 = node->count_20 + 1;

    // 0x002BC51C..0x002BC540: optional flush request for the active node.
    u32 release_r0;
    if (state->owner_A0 != node) {
        release_r0 = reinterpret_cast<u32>(state->owner_A0);
    } else if (state->gate_12 == 0) {
        release_r0 = 0;
    } else if (state->flush_11 != 0) {
        release_r0 = state->flush_11;
    } else {
        state->flush_11 = 1;
        release_r0 = battle_func_002ba5f8(0);
    }

    // 0x002BC544..0x002BC548: restore and tail-branch into the lock release.
    battle_func_0013af88(release_r0);
}

// DECOMP_FUNC(0x002e03ec, 424)
//
// Recovered contract (ARM 0x002E03EC..0x002E0580 plus the five literal words
// at 0x002E0584..0x002E0594: 0x004BF89C, 0x004049B4, 0x0044EA00, 100.0f and
// the divide-by-twelve magic 0x2AAAAAAB):
//   * The twelve words at 0x004049B4 + 0x30 = 0x004049E4 (a copy of the 12-entry
//     color table) are copied to the private stack frame before anything else;
//     the loop reads that copy, so a helper that rewrites the global table
//     cannot affect this invocation.
//   * `count = *(s32*)0x004C149C` (0x004BF89C + 0x1C00, the type-7 record count
//     seeded by FlowScript_InitRuntimeMemory at 0x00277F9C).  Only an exactly
//     zero count returns immediately (with 0); a negative count still pushes,
//     pops, and draws nothing because the loop bound uses `bgt`.
//   * Push a viewport command onto the render stack node at
//     `*0x0044EA00 + 0x124C`: `slot[count]` is the previous top, `count` is
//     incremented, and `slot[count]` receives `ui_func_002c5f7c(5, 1)`.  If the
//     node's dirty byte at +0x18 is non-zero, or the previous top differs from
//     the new value, the flush callback at +0x1C is invoked with the new value
//     in r0 and the dirty byte is cleared.  The base is captured before the
//     helper runs.
//   * `ui_func_002c1d3c(*0x0044EA00, 0)` selects the render mode (the global is
//     re-read here).
//   * For every 0x1C-byte record `i` while `i < *(s32*)0x004C149C` (signed
//     bound, re-read every iteration) draw one element with func_0029705c:
//       - the color word is `table[i % 12] | 0x70`, passed identically in r0..r3;
//       - s0..s11 carry the four vec3 corners
//         (rec+0x00, s16, rec+0x08), (rec+0x00, s16, rec+0x14),
//         (rec+0x0C, s16, rec+0x08), (rec+0x0C, s16, rec+0x14)
//         with `s16 = incoming_s0 + 100.0f`.
//   * Pop the render stack node (the global is re-read a third time): the same
//     dirty/previous rule applies and the function returns the popped value or
//     the callback result.
// Only the incoming float register s0 is live; r0..r3 are overwritten before
// they are read.  Direct call targets: 0x002C5F7C, 0x002C1D3C, 0x0029705C.
namespace func_2e03ec {

constexpr u32 kType7RecordBase = 0x004BF89C;         // 0x1C-byte records
constexpr u32 kType7RecordCountAddress = 0x004C149C; // kType7RecordBase + 0x1C00
constexpr u32 kType7RecordStride = 0x1C;

// 0x004049B4 + 0x30: the twelve color/format words copied to the stack.
constexpr u32 kPaletteAddress = 0x004049E4;
constexpr u32 kPaletteEntryCount = 12;
constexpr u32 kPaletteCommandBits = 0x70;

constexpr u32 kRenderStackNodeOffset = 0x124C;  // *0x0044EA00 + 0x124C
constexpr f32 kPaletteVerticalStep = 100.0f;    // 0x42C80000

// `mov r0, #5` / `mov r1, #1` before the 0x002C5F7C call and `mov r1, #0`
// before the 0x002C1D3C call.
constexpr u32 kViewportPushCommand = 5;
constexpr u32 kViewportPushEnabled = 1;
constexpr u32 kRenderModeSelect = 0;

// Render-stack node at render_base + 0x124C.  `slots` is addressed as a flat
// word array (`node + 8 + count*4`); the original has no bounds check, so the
// reconstruction indexes past the four visible slots exactly like the ARM.
struct RenderStackNode {
    u32 count_00;      // +0x00
    u32 pad_004;       // +0x04
    u32 slots_08[4];   // +0x08..+0x17
    u8 dirty_18;       // +0x18
    u8 pad_019[3];
    u32 flush_cb_1C;   // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(RenderStackNode, count_00) == 0x00);
static_assert(offsetof(RenderStackNode, slots_08) == 0x08);
static_assert(offsetof(RenderStackNode, dirty_18) == 0x18);
static_assert(offsetof(RenderStackNode, flush_cb_1C) == 0x1C);

// `blx r1` with no null check: the original requires a non-null callback.
using FlushCallback = u32 (*)(u32 value);

inline RenderStackNode* render_stack(void* base) {
    return reinterpret_cast<RenderStackNode*>(
        static_cast<u8*>(base) + kRenderStackNodeOffset);
}

inline s32 load_record_count() {
    return *reinterpret_cast<const s32*>(kType7RecordCountAddress);
}

}  // namespace func_2e03ec

namespace smt4::engine {
extern void* g_RenderRegisterBase;  // 0x0044EA00
}

// 0x002C5F7C: builds the 0x1F51 viewport command word for (5, 1).
extern "C" u32 ui_func_002c5f7c(u32 kind, u32 enabled);

// 0x002C1D3C: selects the render mode on the render-register block.
extern "C" void ui_func_002c1d3c(void* base, u32 mode);

// 0x0029705C: submits one four-corner element.  r0..r3 carry the same color
// word; s0..s11 carry four vec3 corners.
extern "C" void func_0029705c(u32 color_a, u32 color_b, u32 color_c,
                              u32 color_d, f32 x0, f32 y0, f32 z0, f32 x1,
                              f32 y1, f32 z1, f32 x2, f32 y2, f32 z2, f32 x3,
                              f32 y3, f32 z3);

extern "C" u32 ui_func_002e03ec(f32 vertical_offset) {
    using namespace func_2e03ec;

    // The twelve words are copied before any helper runs and the loop reads the
    // copy, so a helper that rewrites 0x004049E4 cannot affect this call.
    u32 palette[kPaletteEntryCount];
    {
        const u32* const source = reinterpret_cast<const u32*>(kPaletteAddress);
        for (u32 index = 0; index < kPaletteEntryCount; ++index) {
            palette[index] = source[index];
        }
    }

    if (load_record_count() == 0) {
        return 0;
    }

    // The original captures the base before the viewport-command helper runs,
    // then re-reads the global for the render-mode call and again for the pop.
    void* const push_base = smt4::engine::g_RenderRegisterBase;
    const u32 pushed =
        ui_func_002c5f7c(kViewportPushCommand, kViewportPushEnabled);
    RenderStackNode* const push_node = render_stack(push_base);
    u32* const push_slots = push_node->slots_08;
    const u32 push_count = push_node->count_00;
    const u32 push_previous = push_slots[push_count];
    push_node->count_00 = push_count + 1;
    push_slots[push_count + 1] = pushed;
    if (push_node->dirty_18 != 0 || push_previous != pushed) {
        reinterpret_cast<FlushCallback>(push_node->flush_cb_1C)(pushed);
        push_node->dirty_18 = 0;
    }

    ui_func_002c1d3c(smt4::engine::g_RenderRegisterBase, kRenderModeSelect);

    const f32 draw_y = vertical_offset + kPaletteVerticalStep;

    // The count is re-read from 0x004C149C every iteration, exactly like the
    // `ldr r0, [r5]` in the loop tail, so a helper that grows or shrinks the
    // record list changes the trip count.
    for (s32 index = 0; index < load_record_count(); ++index) {
        const u8* const record = reinterpret_cast<const u8*>(
            kType7RecordBase + static_cast<u32>(index) * kType7RecordStride);
        const f32 value_00 = *reinterpret_cast<const f32*>(record + 0x00);
        const f32 value_08 = *reinterpret_cast<const f32*>(record + 0x08);
        const f32 value_0c = *reinterpret_cast<const f32*>(record + 0x0C);
        const f32 value_14 = *reinterpret_cast<const f32*>(record + 0x14);
        const u32 color =
            palette[static_cast<u32>(index) % kPaletteEntryCount] |
            kPaletteCommandBits;

        func_0029705c(color, color, color, color,
                      value_00, draw_y, value_08,
                      value_00, draw_y, value_14,
                      value_0c, draw_y, value_08,
                      value_0c, draw_y, value_14);
    }

    RenderStackNode* const pop_node =
        render_stack(smt4::engine::g_RenderRegisterBase);
    u32* const pop_slots = pop_node->slots_08;
    const u32 pop_count = pop_node->count_00;
    const u32 pop_previous = pop_slots[pop_count];
    pop_node->count_00 = pop_count - 1;
    const u32 new_top = pop_slots[pop_count - 1];
    if (pop_node->dirty_18 != 0 || pop_previous != new_top) {
        const u32 result =
            reinterpret_cast<FlushCallback>(pop_node->flush_cb_1C)(new_top);
        pop_node->dirty_18 = 0;
        return result;
    }
    return new_top;
}

// DECOMP_FUNC(0x001182dc, 428)
//
// Recovered contract (ARM 0x001182DC..0x00118473 plus the five literal words
// at 0x00118474..0x00118487: 0x00464AF0, 0x004DAD80, 0x00464BB4, 0x00003FFF
// and 0x0044EA00):
//   * Release/teardown pass for the second render slot (index 1) of the
//     process-wide model manager.  No arguments; returns a u32.
//   * 0x00464AF0 is the AsdModel manager (`g_AsdModelManager`).  Its +0x00 byte
//     is the master enable: zero returns 0 (the loaded byte) before any other
//     global is touched.
//   * 0x004DAD80 is an array of 0x18-byte frame-sync slots (`r8 = base +
//     index * 0x18` in 0x00132240).  This routine owns slot 1, so its base is
//     0x004DAD98, folded into the `ldr r0,[r5,#0x18]!` pre-index write-back.
//     A signed `count_00` > 0 enters the body.  Otherwise the word at
//     manager+0x88 is tested: bit 0 set keeps the routine alive, bit 0 clear
//     returns the *whole* tested word (`tst`/`beq` leaves it in r0), which is
//     not necessarily 0.
//   * Four two-entry tables hold the per-slot pointers, all taken at index 1
//     (`table + 4`): 0x00464B80 work object, 0x00464B88 registry object,
//     0x00464B90 token and 0x00464BB8 view object.  0x00117504 / 0x00118848 are
//     the index-0 counterparts and use the +0 entries.  Every entry is re-read
//     at each use site; none is cached across a helper call.
//   * 0x001324E8(view, work, manager+0x2C, 1) registers the slot.  The view's
//     second word (`*(u32*)(view + 4)`) is captured *before* that call into the
//     `[sp,#4]` stack word and is handed to 0x002B77B8 at the very end.
//   * When the slot is registered (`+0x04 != 0`) and not initialised
//     (`+0x05 == 0`) the token is removed from the pointer vector embedded in
//     the registry object at +0x14 (begin +0x18 / end +0x1C): the first
//     occurrence is located, 0x002B780C(found + 1, end, found, &token) compacts
//     every later duplicate away and returns the new end, the end word is
//     re-read *after* the helper (`ldr r1,[r6,#0x1c]` at 0x001183A0) and stored,
//     and when the end moved the token's +0x0C word is cleared to 0.  Then
//     0x002ABDB0(work, registry) runs inside the same nested block.
//   * If the slot byte at +0x14 is zero, 0x00131BBC(view, work, 1) runs.
//   * The registered/not-initialised pair is then re-read from memory and, when
//     still true, raises 0x002C028C(registry, token) and a second
//     0x002ABDB0(work, registry).
//   * Finally 0x00132240(view, manager+0x2C, 2, 0) — inside that helper `r2 == 1`
//     selects table slot 0 and any other value selects slot 1, so `2` is the
//     slot-1 selector — then 0x002B77B8(captured view payload), then
//     0x002C3C18(*0x0044EA00) with the global GPU state block, then
//     manager+0x18 is set to 0 and the routine returns 0.
//   * Every call is a direct `bl`; this routine performs no indirect call of
//     its own (0x002ABDB0 and 0x001324E8 dispatch through vtables internally).
//     The `mov r0,#0 / cmp r0,#0 / ldrne r0,=0x3FFF / blne 0x002BF2CC` sequence
//     at 0x00118448..0x00118454 is statically dead in the pinned image (the
//     guard is a constant zero), so it is documented rather than emitted.
//   * All four per-slot pointers are dereferenced without null checks; a null
//     entry faults in the original exactly as it would here.
namespace engine_1182dc {

// Process-wide AsdModel manager (0x00464AF0).
constexpr u32 kManagerAddress = 0x00464AF0;
constexpr u32 kManagerFlag00 = 0x00;        // u8: master enable
constexpr u32 kManagerReleaseWord18 = 0x18; // u32 cleared at 0x00118468
constexpr u32 kManagerSlotValue2C = 0x2C;   // u32 handed to 0x001324E8 / 0x00132240
constexpr u32 kManagerActiveWord88 = 0x88;  // u32, only bit 0 is tested
constexpr u32 kManagerActiveBit = 0x01;

// Two-entry per-slot pointer tables (0x00117504 / 0x00118848 use index 0).
constexpr u32 kWorkTableAddress = 0x00464B7C;      // slot work object
constexpr u32 kRegistryTableAddress = 0x00464B84;  // slot registry object
constexpr u32 kTokenTableAddress = 0x00464B8C;     // slot token value
constexpr u32 kViewTableAddress = 0x00464BB4;      // slot view object

// Frame-sync block at 0x004DAD80: 0x18-byte slots, this routine owns slot 1.
constexpr u32 kFrameSyncBaseAddress = 0x004DAD80;
constexpr u32 kFrameSyncStride = 0x18;
constexpr u32 kFrameSyncSlotIndex = 1;
constexpr u32 kFrameSyncSlotAddress =
    kFrameSyncBaseAddress + kFrameSyncStride * kFrameSyncSlotIndex;

// Global GPU state block pointer (`g_AsdGpuState`, 0x0044EA00).
constexpr u32 kGpuStatePointerAddress = 0x0044EA00;

// `mov r4,#1`: doubles as the table index and as the third/fourth argument
// handed to 0x001324E8 and 0x00131BBC.  `mov r2,#2` is the 0x00132240 selector.
constexpr u32 kSlotIndex = 1;
constexpr u32 kSyncSelector = 2;
constexpr u32 kSyncDumpDisabled = 0;

// Word at token+0x0C cleared when the registry vector shrank.
constexpr u32 kTokenClearOffset = 0x0C;

// Frame-sync slot layout.  Fields +0x04/+0x05/+0x08/+0x14 are also touched by
// 0x00132240; +0x00 is the signed count read here.
struct FrameSyncSlot {
    s32 count_00;       // +0x00
    u8 registered_04;   // +0x04
    u8 inited_05;       // +0x05
    u8 pad_06[0x02];    // +0x06..+0x08
    u32 field_08;       // +0x08: lock handle used by 0x002C50D0 / 0x002C52F0
    u32 field_0c;       // +0x0C
    u32 field_10;       // +0x10
    u8 flag_14;         // +0x14
    u8 pad_15[0x03];    // +0x15..+0x18
};
static_assert(sizeof(FrameSyncSlot) == kFrameSyncStride, "frame-sync slot stride");

// Pointer vector embedded at registry+0x14 (context, begin, end, capacity).
struct RegistryVector {
    void* context;      // +0x14
    void** begin_18;    // +0x18
    void** end_1c;      // +0x1C
    u32 capacity;       // +0x20
};

struct RegistryObject {
    u8 pad_00[0x14];
    RegistryVector vector_14;
};
static_assert(offsetof(RegistryObject, vector_14) == 0x14, "registry vector");
static_assert(offsetof(RegistryVector, begin_18) == 0x04, "vector begin at +0x18");
static_assert(offsetof(RegistryVector, end_1c) == 0x08, "vector end at +0x1C");

inline u8 load_byte(u32 address) {
    return *reinterpret_cast<const u8*>(address);
}

inline u32 load_word(u32 address) {
    return *reinterpret_cast<const u32*>(address);
}

inline void store_word(u32 address, u32 value) {
    *reinterpret_cast<u32*>(address) = value;
}

// Word at `table + kSlotIndex * 4`, i.e. `ldr rX,[table, r4, lsl #2]`.
inline void* slot_entry(u32 table_address) {
    return reinterpret_cast<void*>(load_word(table_address + kSlotIndex * 4));
}

inline FrameSyncSlot* frame_slot() {
    return reinterpret_cast<FrameSyncSlot*>(kFrameSyncSlotAddress);
}

}  // namespace engine_1182dc

// Direct call targets.  Names and addresses follow config/functions.csv.
extern "C" void func_001324e8(void* view, void* work, u32 value, u32 index);
extern "C" void** script_vm_func_002b780c(void** first, void** last,
                                          void** result, const void* value);
extern "C" void engine_func_002abdb0(void* work, void* registry);
extern "C" void func_00131bbc(void* view, void* work, u32 mode);
extern "C" void engine_func_002c028c(void* registry, u32 token);
extern "C" void engine_func_00132240(void* view, u32 value, u32 selector,
                                     u32 dump);
extern "C" void func_002b77b8(void* payload);
extern "C" void engine_func_002c3c18(void* gpu_state);

extern "C" u32 engine_func_001182dc() {
    using namespace engine_1182dc;

    // 0x001182E4..0x001182F0: byte-wide master enable.
    if (load_byte(kManagerAddress + kManagerFlag00) == 0) {
        return 0;
    }

    FrameSyncSlot* const slot = frame_slot();

    // 0x001182FC..0x00118314: signed count, then the activity bit.
    if (slot->count_00 <= 0) {
        const u32 active = load_word(kManagerAddress + kManagerActiveWord88);
        if ((active & kManagerActiveBit) == 0) {
            return active;
        }
    }

    // 0x00118318..0x00118338: register the slot.  The view payload is captured
    // before the helper runs and lives in the `[sp,#4]` word until 0x0011843C.
    void* const view = slot_entry(kViewTableAddress);
    const u32 view_payload = load_word(reinterpret_cast<u32>(view) + 4);
    func_001324e8(view, slot_entry(kWorkTableAddress),
                  load_word(kManagerAddress + kManagerSlotValue2C), kSlotIndex);

    // 0x0011833C..0x001183D0: detach the token from the registry vector.
    if (slot->registered_04 != 0 && slot->inited_05 == 0) {
        void* const token = slot_entry(kTokenTableAddress);
        RegistryObject* const registry = static_cast<RegistryObject*>(
            slot_entry(kRegistryTableAddress));
        void** const end = registry->vector_14.end_1c;
        void** found = registry->vector_14.begin_18;
        while (found != end && *found != token) {
            ++found;
        }

        void** new_end = found;
        if (found != end) {
            new_end = script_vm_func_002b780c(found + 1, end, found, &token);
        }

        // The end word is re-read after the helper, exactly like 0x001183A0.
        void** const previous_end = registry->vector_14.end_1c;
        registry->vector_14.end_1c = new_end;
        if (previous_end != new_end) {
            *reinterpret_cast<u32*>(static_cast<u8*>(token) + kTokenClearOffset) =
                0;
        }

        engine_func_002abdb0(slot_entry(kWorkTableAddress),
                             slot_entry(kRegistryTableAddress));
    }

    // 0x001183D4..0x001183EC
    if (slot->flag_14 == 0) {
        func_00131bbc(slot_entry(kViewTableAddress),
                      slot_entry(kWorkTableAddress), kSlotIndex);
    }

    // 0x001183F0..0x0011841C: the gate bytes are read again from memory.
    if (slot->registered_04 != 0 && slot->inited_05 == 0) {
        engine_func_002c028c(slot_entry(kRegistryTableAddress),
                             load_word(kTokenTableAddress + kSlotIndex * 4));
        engine_func_002abdb0(slot_entry(kWorkTableAddress),
                             slot_entry(kRegistryTableAddress));
    }

    // 0x00118420..0x00118468
    engine_func_00132240(slot_entry(kViewTableAddress),
                         load_word(kManagerAddress + kManagerSlotValue2C),
                         kSyncSelector, kSyncDumpDisabled);
    func_002b77b8(reinterpret_cast<void*>(view_payload));
    engine_func_002c3c18(
        reinterpret_cast<void*>(load_word(kGpuStatePointerAddress)));
    store_word(kManagerAddress + kManagerReleaseWord18, 0);
    return 0;
}

// DECOMP_FUNC(0x00126774, 428)
//
// Starts a voice on the active stream slot: claims the first free entry of the
// four-pointer voice table, gates the request on the sound-system state, and
// asks the manager virtual at AsdSoundSystem + 0x184 to publish the voice into
// that slot.  On success the voice envelope is seeded twice through
// 0x002BCD94 with the level-derived scale.  Integer arguments arrive in
// r0/r1/r2 and the s32 result returns in r0.
//
// Direct call targets (all BL in the original):
//   0x002BF85C  engine_func_002bf85c   tests AsdSoundSystem.field_004
//   0x00141940  engine_func_00141940   nested system/object kind lookup
//   0x00138800  func_00138800          object-list membership gate
//   0x002BCDF8  func_002bcdf8          manager virtual -> voice slot
//   0x002BCD94  func_002bcd94          envelope retarget (r1 mode, s0 target)
//
// The single literal at 0x00126908 (0x004E1F68) is loaded into both r7 and sl,
// so 0x00141940 is issued twice with identical arguments; the second result is
// the kind that selects the gate.  Kind 2 proceeds directly; kind 3 proceeds
// only when the stream slot's +0x3B byte is non-zero and 0x00138800(object)
// returns non-zero.  Every other kind returns the claimed slot index.
extern "C" u32 engine_func_002bf85c(const void* system);
extern "C" u32 engine_func_00141940(const void* system, const void* object);
extern "C" u32 func_00138800(const void* object);
extern "C" u32 func_002bcdf8(void* registry, void** slot, const void* object,
                             u32 arg3);
extern "C" void func_002bcd94(void* voice, u32 mode, f32 target);

namespace func_126774 {

constexpr u32 kSoundSystemAddress = 0x004E1F68;
constexpr u32 kActiveStreamOffset = 0x1218;  // SoundSystem.field_1218
constexpr u32 kRegistryOffset = 0x0184;      // manager sub-object for 2BCDF8
constexpr u32 kLevelBiasBits = 0x42800000;   // 64.0f
constexpr u32 kLevelStepBits = 0x3C810204;   // 0x1.020408p-6
constexpr u32 kClampBits = 0x40000000;       // 2.0f
constexpr u32 kMaxLevel = 0x7F;
constexpr u32 kVoiceSlotCount = 4;
constexpr u32 kAllocationSuccessMask = 0xFF;
constexpr u32 kDirectKind = 2;
constexpr u32 kForwardKind = 3;
constexpr u32 kStreamGateOffset = 0x3B;

// The four voice pointers of the active stream slot start at +0x20; the byte
// at +0x3B gates the kind-3 lookup.  The remaining slot bytes are left opaque.
struct StreamVoiceTable {
    u8 pad_00[0x20];
    void* voices[kVoiceSlotCount];       // +0x20..+0x2C
    u8 pad_30[kStreamGateOffset - 0x30]; // +0x30..+0x3A
    u8 gate_3b;                          // +0x3B
};
static_assert(offsetof(StreamVoiceTable, voices) == 0x20);
static_assert(offsetof(StreamVoiceTable, gate_3b) == kStreamGateOffset);
static_assert(sizeof(StreamVoiceTable) == 0x3C);

struct SoundSystemView {
    u8 pad_00[kActiveStreamOffset];
    StreamVoiceTable* active_stream;     // +0x1218
};
static_assert(offsetof(SoundSystemView, active_stream) ==
              kActiveStreamOffset);

// 0x1268A8..0x1268CC.  Level 0 maps to 0.0f; otherwise the unsigned level is
// converted to float, biased by 64.0f and scaled from 1.0f.  The result is
// clamped to 2.0f by comparing the *bit pattern* as a signed integer against
// 0x40000000, not through a floating-point comparison.  Levels above 0x7F are
// clamped first with an unsigned `bhi`.
f32 level_scale(u32 level) {
    u32 value = level;
    if (value > kMaxLevel) {
        value = kMaxLevel;
    }
    if (value == 0) {
        return 0.0f;
    }
    const f32 bias = __builtin_bit_cast(f32, kLevelBiasBits);
    const f32 step = __builtin_bit_cast(f32, kLevelStepBits);
    f32 scale = 1.0f + (static_cast<f32>(value) - bias) * step;
    const u32 bits = __builtin_bit_cast(u32, scale);
    if (static_cast<s32>(bits) > static_cast<s32>(kClampBits)) {
        scale = __builtin_bit_cast(f32, kClampBits);
    }
    return scale;
}

}  // namespace func_126774

extern "C" s32 engine_func_00126774(void* object, u32 level, u32 target) {
    using namespace func_126774;

    SoundSystemView* const system =
        reinterpret_cast<SoundSystemView*>(kSoundSystemAddress);
    StreamVoiceTable* const table = system->active_stream;
    if (table == nullptr) {
        return -1;
    }

    // 0x1267A0..0x1267E0: first free voice pointer, scanned over four slots.
    // All four occupied returns the -1 sentinel.
    s32 slot = -1;
    for (u32 index = 0; index < kVoiceSlotCount; ++index) {
        if (table->voices[index] == nullptr) {
            slot = static_cast<s32>(index);
            break;
        }
    }
    if (slot == -1) {
        return -1;
    }

    // 0x1267E4..0x1267F8: the state gate returns the claimed slot on failure.
    if (engine_func_002bf85c(system) == 0) {
        return slot;
    }

    // 0x1267FC..0x126810: the first kind lookup only gates.
    if (engine_func_00141940(system, object) == 0) {
        return slot;
    }

    // 0x126814..0x12681C: identical second lookup; its result is switched on.
    const u32 kind = engine_func_00141940(system, object);

    // 0x126820..0x126864: keep the gate byte read before the kind tests; only
    // kind 3 consults 0x00138800, and only when that byte is non-zero.
    const bool forward_allowed =
        table->gate_3b != 0 && kind == kForwardKind &&
        func_00138800(object) != 0;
    if (kind != kDirectKind && !forward_allowed) {
        return slot;
    }

    // 0x126868..0x12687C: publish the voice through the manager virtual.
    void** const slot_pointer = &table->voices[slot];
    void* const registry =
        reinterpret_cast<void*>(kSoundSystemAddress + kRegistryOffset);
    const u32 allocation = func_002bcdf8(registry, slot_pointer, object, 0);
    const bool allocated = (allocation & kAllocationSuccessMask) == 0;
    const f32 scale = level_scale(level);

    // 0x1268D0..0x1268F0: seed with 0.0f (the value vldr'd into s0 at
    // 0x126890 and never overwritten before the first call), then retarget to
    // (target, scale) after 0x1268E0 moves the scale into s0.  The slot pointer
    // is re-read before each retarget.
    if (table->voices[slot] != nullptr) {
        func_002bcd94(table->voices[slot], 0, 0.0f);
    }
    if (table->voices[slot] != nullptr) {
        func_002bcd94(table->voices[slot], target, scale);
    }

    return allocated ? slot : -1;
}

// DECOMP_FUNC(0x003a8b14, 428)
//
// Camp/shop "counter list" screen update callback.  The object passed in r0 is
// the screen work page; r1-r3 are unused.  The routine has no explicit result:
// its only pinned reference is the callback pointer at 0x004022A4 (there is no
// direct BL/B to this entry), and either path simply leaves the register state
// produced by the last helper:
//   * the sprite helper at 0x002334D8 decides whether the update continues;
//   * the final path is a tail branch to 0x00233804, so its r0 is forwarded.
//
// Direct call targets (all BL/BLX in the original):
//   0x002334D8  shop_func_002334d8    switch the cursor sprite group, returns
//                                     the gate value (zero means "no update")
//   0x002BEF70  shop_func_002bef70    record +0x10 as s32 >> 12 (Y)
//   0x002BEF7C  ui_func_002bef7c      record +0x0C as s32 >> 12 (X)
//   0x002313D4  shop_func_002313d4    store (X, Y) as two f32 at work+0xC8
//   0x002B8B78  script_vm_func_002b8b78  fixed sound/profile request
//   0x0022CC38  func_0022cc38         id -> resource payload (first arg dead)
//   0x002BE7FC  ui_func_002be7fc      Thumb variadic "%s%s" formatter
//   0x0029F10C  camp_func_0029f10c    publish the help/message text + colour
//   0x002337A0  shop_func_002337a0    current list index
//   0x0029DCD4  camp_func_0029dcd4    skill/info panel formatter
//   0x002A0F68  camp_func_002a0f68    byte notification (receives 0)
//   0x00233804  unite_func_00233804  rebuild the result-row list (tail call)
//
// The literal pool at 0x003A8CA4 holds the fallback "＞＞＞" string
// (0x004022BC), the id field displacement 0xA5B4, the label-pointer table at
// 0x0043D990 whose third word supplies the second "%s" (the
// "カウンターリスト" label), the "%s%s" format (0x004022C4), the text colour
// 0x323232FF, and the two 0x00233804 selector pairs (0x001C/0x1030 for
// mode != 0, 0x001D/0x040E for mode == 0).
namespace shop_3a8b14 {

// Work-page fields observed in the original body.
constexpr u32 kStateOffset = 0x14;             // u32 state, then u32 zero
constexpr u32 kListPanelOffset = 0x20;         // list panel / first virtual arg
constexpr u32 kRowCountOffset = 0x28;          // s32 visible row count
constexpr u32 kRowsOffset = 0x55C;             // 0x00233804 result-row header
constexpr u32 kSubObjectOffset = 0x590;        // sub-object with the vtable
constexpr u32 kModeOffset = 0x5A4;             // u8 mode byte
constexpr u32 kEntryBaseOffset = 0x5A8;        // 0x20-byte entry array
constexpr u32 kEntryStride = 0x20;
constexpr u32 kEntryIdOffset = 0x04;           // u16 skill/entry id
constexpr u32 kCursorOffset = 0xA5B2;          // s16 cursor sprite index
constexpr u32 kTargetIdOffset = 0xA5B4;        // u32/s32 resource id
constexpr u32 kSpriteGroupOffset = 0xDC;       // cursor sprite group
constexpr u32 kCursorRecordBaseOffset = 0xFC;  // 140-byte cursor records
constexpr u32 kCursorRecordStride = 140;       // (idx*7)*5*4 in the original
constexpr u32 kCoordinateOffset = 0xC8;        // two f32 screen coordinates

// Sub-object at work+0x590.  Its vtable entry 2 refreshes the list; bit 0x1000
// in the +0x04 halfword is raised afterwards.
struct SubObject {
    void** vtable_00;
    u16 flag_04;
};
constexpr u32 kSubFlagOffset = 0x04;
constexpr u16 kSubFlagBit = 0x1000;
constexpr u32 kSubRefreshIndex = 2;

// Global label-pointer table at 0x0043D990.  Its third word (absolute
// 0x0043D998) supplies the second "%s"; the static image points it at
// 0x00423251, the "カウンターリスト" label.
constexpr u32 kLabelTableAddress = 0x0043D990;
constexpr u32 kLabelPointerAddress = kLabelTableAddress + 8;

// Pinned rodata referenced by the original literal pool.
constexpr char kMissingNameText[] = "\x81\x9b\x81\x9b\x81\x9b";  // "＞＞＞"
constexpr char kNameFormat[] = "%s%s";
constexpr u32 kTextColor = 0x323232FF;

constexpr u32 kSoundModeZero = 0x2E;
constexpr u32 kSoundModeNonZero = 0x46;
constexpr u32 kRowKindModeZero = 0x040E;
constexpr u32 kRowKindModeNonZero = 0x1030;
constexpr u32 kRowTagModeZero = 0x1D;
constexpr u32 kRowTagModeNonZero = 0x1C;
constexpr u32 kInfoPanelArg1 = 1;
constexpr u32 kMaxRowCount = 10;
constexpr u32 kStateAfterUpdate = 2;
constexpr u32 kTextBufferSize = 0x44;
constexpr u32 kResourceScratchOffset = 0x40;

inline const char* text_at(u32 address) {
    return *reinterpret_cast<const char* const*>(address);
}

}  // namespace shop_3a8b14

// Direct call declarations.  Names and addresses follow config/functions.csv.
extern "C" s32 shop_func_002334d8(void* sprite_group, s32 cursor);
extern "C" s32 shop_func_002bef70(const void* record);
extern "C" s32 ui_func_002bef7c(const void* record);
extern "C" void shop_func_002313d4(void* destination, s32 x, s32 y);
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void* func_0022cc38(void* scratch, s32 target_id);
extern "C" void ui_func_002be7fc(char* destination, const char* format, ...);
extern "C" void camp_func_0029f10c(const char* text, u32 color);
extern "C" u32 shop_func_002337a0(const void* panel);
extern "C" void camp_func_0029dcd4(void* target, u32 arg1, u32 skill_id,
                                     u32 sub_id);
extern "C" void camp_func_002a0f68(u8 value);
extern "C" void unite_func_00233804(void* rows, u32 arg1, u32 arg2,
                                     s32 count);

extern "C" void shop_func_003a8b14(void* work_pointer) {
    using namespace shop_3a8b14;

    u8* const work = static_cast<u8*>(work_pointer);
    char text[kTextBufferSize];

    // 0x003A8B18..0x003A8B68: cursor sprite selection, then the cursor record's
    // screen coordinates.  The cursor field is deliberately reloaded after
    // 0x002334D8, which may advance it.
    const s16 initial_cursor =
        *reinterpret_cast<const s16*>(work + kCursorOffset);
    const bool continue_update =
        shop_func_002334d8(work + kSpriteGroupOffset, initial_cursor) != 0;

    const s16 cursor = *reinterpret_cast<const s16*>(work + kCursorOffset);
    u8* const record = work + kCursorRecordBaseOffset +
                       static_cast<u32>(cursor) * kCursorRecordStride;

    const s32 y = shop_func_002bef70(record);
    const s32 x = ui_func_002bef7c(record);
    shop_func_002313d4(work + kCoordinateOffset, x, y);

    // 0x003A8B70: zero from the sprite helper ends the update after the
    // coordinate store (the helper leaves r0 = work+0xC8).
    if (!continue_update) {
        return;
    }

    // 0x003A8B74..0x003A8B94: the mode byte is read before the sound request
    // and re-read afterwards, so a helper-side change is observed.
    const u32 request = (work[kModeOffset] == 0) ? kSoundModeZero
                                                 : kSoundModeNonZero;
    script_vm_func_002b8b78(request);

    if (work[kModeOffset] == 0) {
        // 0x003A8BD8..0x003A8C00: mode 0 shows the info panel for the id in
        // the current 0x20-byte list entry.  The lookup result is shifted by
        // five and the entry id is a zero-extended halfword.
        const u32 entry_index = shop_func_002337a0(work + kListPanelOffset);
        const u16 entry_id = *reinterpret_cast<const u16*>(
            work + kEntryBaseOffset + entry_index * kEntryStride +
            kEntryIdOffset);
        camp_func_0029dcd4(nullptr, kInfoPanelArg1, entry_id, 0);
    } else {
        // 0x003A8B98..0x003A8BD4: mode != 0 formats the target resource name
        // followed by the global list label.  A null resource result uses the
        // pinned "＞＞＞" fallback.  The first 0x0022CC38 argument is unused by
        // the callee but is still the scratch tail of the local buffer.
        const s32 target_id =
            *reinterpret_cast<const s32*>(work + kTargetIdOffset);
        void* const resource =
            func_0022cc38(text + kResourceScratchOffset, target_id);
        const char* const name =
            resource != nullptr ? static_cast<const char*>(resource)
                                : kMissingNameText;
        const char* const label = text_at(kLabelPointerAddress);
        ui_func_002be7fc(text, kNameFormat, name, label);
        camp_func_0029f10c(text, kTextColor);
    }

    // 0x003A8C04..0x003A8C24: publish the new state and clear the coordinates.
    camp_func_002a0f68(0);
    *reinterpret_cast<u32*>(work + kStateOffset) = kStateAfterUpdate;
    *reinterpret_cast<u32*>(work + kStateOffset + 4) = 0;
    shop_func_002313d4(work + kCoordinateOffset, 0, 0);

    // 0x003A8C24..0x003A8C48: the refresh virtual is invoked on the sub-object
    // and the pointer is then reloaded before raising the +0x04 flag bit.
    SubObject* sub =
        *reinterpret_cast<SubObject**>(work + kSubObjectOffset);
    using SubRefresh = void (*)(SubObject*, void*);
    const SubRefresh refresh =
        reinterpret_cast<SubRefresh>(sub->vtable_00[kSubRefreshIndex]);
    refresh(sub, work + kListPanelOffset);

    sub = *reinterpret_cast<SubObject**>(work + kSubObjectOffset);
    const u16 flags =
        *reinterpret_cast<const u16*>(
            reinterpret_cast<u8*>(sub) + kSubFlagOffset);
    *reinterpret_cast<u16*>(reinterpret_cast<u8*>(sub) + kSubFlagOffset) =
        static_cast<u16>(flags | kSubFlagBit);

    // 0x003A8C4C..0x003A8C98: select the result-row kind from the re-read mode
    // byte and clamp the signed row count to ten before the tail call.
    s32 row_count = *reinterpret_cast<const s32*>(work + kRowCountOffset);
    if (row_count >= static_cast<s32>(kMaxRowCount)) {
        row_count = static_cast<s32>(kMaxRowCount);
    }

    if (work[kModeOffset] == 0) {
        unite_func_00233804(work + kRowsOffset, kRowTagModeZero,
                            kRowKindModeZero, row_count);
    } else {
        unite_func_00233804(work + kRowsOffset, kRowTagModeNonZero,
                            kRowKindModeNonZero, row_count);
    }
}

// DECOMP_FUNC(0x0019f99c, 432)
//
// Builds the two AsdCamera default entries used by the camera manager.  The
// bare-metal body is ARM 0x0019F99C..0x0019FB10 followed by a 56-byte literal
// pool.  The corresponding fixed constants are the literal words at
// 0x0019FB14..0x0019FB48.
//
// Recovered contract:
//   * Arguments: r0 (u32 header word), r1 (selector byte), s0 (f32 value).
//     r2/r3 are not read.  The selector is stored as one byte at 0x004D4948;
//     the two entries start at 0x004D494C and are 0x544 bytes apart.
//   * Each entry receives the header pair (r0, 0) and the value plus value *
//     3600.0f, a zeroed 3-float vector at +0x10, the three default words from
//     0x004D4924 at +0x1C, -0.08726646f at +0x28, and the 20.0f/25600.0f
//     near/far pair at +0x34/+0x38.
//   * The camera sub-object at entry+0x3C is constructed by 0x002C2210(obj, 1)
//     and configured by 0x002C20A8(obj, entry+0x1C, entry+0x10,
//     0x004D493C).  Both helpers are called with the exact original argument
//     order; their contracts are listed below.
//   * The near/far pair is copied to +0x68/+0x6C, the fixed reference distance
//     18.267f is stored at +0x64, and the aspect ratio is 5/3 for entry 0 and
//     4/3 for entry 1.
//   * Two perspective matrices are built: the first from the literal
//     0.31881928f angle, the second from 18.267f * pi/180 (0x3EA33C48 and
//     0x3C8EFA35) evaluated with a single VFP multiply.  Each matrix is passed
//     through 0x002BC0B4 with mode 1 and 0 respectively.  The first result is
//     also copied to camera+0x158 by 0x002B7AA8.
//   * Only when the constructor's byte at entry+0x3C is non-zero does
//     0x002B7584(camera+0x4A0, camera+0xE8) run.  The original obtains that
//     byte with `ldrb` after the constructor, so its result is observable.
//   * Finally the per-entry pointer entry+0x3C is published to the manager
//     object obtained from `[0x0044EA5C]`: entry 0 to +0x80, entry 1 to +0x84.
//     Both the manager word and slot selection are re-evaluated per iteration.
//   * There are no indirect calls.  All six callees are direct BL targets.
//     The original leaves r0 = entry[1] + 0x3C at the pop, which is returned
//     here; no caller in this repository consumes it.
//
// Direct callees (addresses from config/functions.csv):
//   0x002C2210  engine_func_002c2210  camera constructor, (this, mode)
//   0x002C20A8  engine_func_002c20a8  transform/orientation initializer
//   0x002B761C  ui_func_002b761c      perspective-matrix builder
//   0x002BC0B4  engine_func_002bc0b4  matrix rotation/transpose selector
//   0x002B7AA8  ui_func_002b7aa8      0x40-byte matrix copy
//   0x002B7584  func_002b7584        derived projection from a matrix
namespace cam_19f99c {

// Global storage observed through the original literal loads.
constexpr u32 kDefaultVectorAddress = 0x004D4924;  // ldm r7-0x24
constexpr u32 kExtraDefaultAddress = 0x004D493C;   // r3 for 0x002C20A8
constexpr u32 kHeaderAddress = 0x004D4948;         // r7; selector byte
constexpr u32 kManagerGlobal = 0x0044EA58;         // fp; [fp+4] is the table
constexpr u32 kManagerTableOffset = 0x04;

// `add r5, r7, i*0x151 << 2; add r5, #4`.
constexpr u32 kEntryArrayOffset = 0x04;
constexpr u32 kEntryStride = 0x544;
constexpr s32 kEntryCount = 2;

// Entry fields observed in 0x0019F9F0..0x0019FB00.
constexpr u32 kHeaderWordOffset = 0x00;       // strd r8, sb
constexpr u32 kHeaderZeroOffset = 0x04;
constexpr u32 kValueOffset = 0x08;            // vstmia {s16,s17}
constexpr u32 kScaledValueOffset = 0x0C;
constexpr u32 kVectorAOffset = 0x10;          // three zero floats
constexpr u32 kDefaultVectorOffset = 0x1C;    // three words from 0x004D4924
constexpr u32 kTiltOffset = 0x28;             // 0xBDB2B8C2
constexpr u32 kZero2COffset = 0x2C;
constexpr u32 kZero30Offset = 0x30;
constexpr u32 kNearOffset = 0x34;             // 20.0f
constexpr u32 kFarOffset = 0x38;              // 25600.0f

// Camera sub-object and its derived fields, relative to camera (entry+0x3C).
constexpr u32 kCameraOffset = 0x3C;
constexpr u32 kConstructorFlagOffset = 0x00;  // `ldrb r0,[r4]`
constexpr u32 kReferenceDistanceOffset = 0x28;  // entry+0x64
constexpr u32 kNearCopyOffset = 0x2C;          // entry+0x68
constexpr u32 kFarCopyOffset = 0x30;           // entry+0x6C
constexpr u32 kAspectOffset = 0x34;            // entry+0x70
constexpr u32 kFovMatrixOffset = 0xA8;         // entry+0xE4
constexpr u32 kProjectionMatrixOffset = 0xE8;  // entry+0x124
constexpr u32 kProjectionCopyOffset = 0x158;   // entry+0x194
constexpr u32 kDerivedProjectionOffset = 0x4A0;  // entry+0x4DC

constexpr u32 kManagerFirstSlot = 0x80;
constexpr u32 kManagerSecondSlot = 0x84;

// Literal-pool values from the original body.
constexpr f32 kSecondsPerHour = __builtin_bit_cast(f32, 0x45610000u);  // 3600.0f
constexpr f32 kZero = __builtin_bit_cast(f32, 0x00000000u);            // 0.0f
constexpr f32 kMinusFiveDegrees =
    __builtin_bit_cast(f32, 0xBDB2B8C2u);  // -0.08726646f
constexpr f32 kNearPlane = __builtin_bit_cast(f32, 0x41A00000u);  // 20.0f
constexpr f32 kFarPlane = __builtin_bit_cast(f32, 0x46C80000u);   // 25600.0f
constexpr f32 kReferenceDistance =
    __builtin_bit_cast(f32, 0x419222D1u);  // 18.267f
constexpr f32 kWideAspect = __builtin_bit_cast(f32, 0x3FD55555u);  // 5/3
constexpr f32 kTallAspect = __builtin_bit_cast(f32, 0x3FAAAAABu);  // 4/3
constexpr f32 kDegreesToRadians =
    __builtin_bit_cast(f32, 0x3C8EFA35u);  // pi/180
constexpr f32 kInitialFovRadians =
    __builtin_bit_cast(f32, 0x3EA33C48u);  // 0.31881928f

}  // namespace cam_19f99c

// Direct callees.  Every target is an existing body in this repository.
// 0x002C2210 also has a raw no-argument definition later in this translation
// unit, so its call-site signature is expressed as a fixed-address function
// pointer instead of a conflicting C-linkage declaration.
using CameraConstructor = void (*)(void* camera, u32 mode);
constexpr u32 kCameraConstructorAddress = 0x002C2210;
extern "C" void engine_func_002c20a8(void* camera, const void* vector_a,
                                     const void* vector_b, const void* extra);
extern "C" void ui_func_002b761c(void* matrix, f32 fov_radians, f32 aspect,
                                 f32 near_plane, f32 far_plane);
extern "C" void engine_func_002bc0b4(void* matrix, u32 mode);
extern "C" void ui_func_002b7aa8(void* destination, const void* source);
extern "C" void func_002b7584(void* destination, const void* matrix);

extern "C" void* engine_func_0019f99c(u32 header_word, u32 selector,
                                       f32 value) {
    using namespace cam_19f99c;

    // 0x0019F9EC: the selector occupies exactly one byte at the entry header.
    *reinterpret_cast<u8*>(kHeaderAddress) = static_cast<u8>(selector);

    u8* last_camera = nullptr;
    for (s32 index = 0; index < kEntryCount; ++index) {
        // 0x0019F9F0..0x0019FA00: entry = header + 4 + index * 0x544.
        u8* const entry =
            reinterpret_cast<u8*>(kHeaderAddress + kEntryArrayOffset) +
            static_cast<u32>(index) * kEntryStride;
        u8* const camera = entry + kCameraOffset;

        // 0x0019FA04..0x0019FA2C: header words, value pair, zero vector,
        // default vector, tilt and near/far pair, in original order.
        *reinterpret_cast<u32*>(entry + kHeaderWordOffset) = header_word;
        *reinterpret_cast<u32*>(entry + kHeaderZeroOffset) = 0;
        *reinterpret_cast<f32*>(entry + kValueOffset) = value;
        *reinterpret_cast<f32*>(entry + kScaledValueOffset) =
            value * kSecondsPerHour;
        *reinterpret_cast<f32*>(entry + kVectorAOffset) = kZero;
        *reinterpret_cast<f32*>(entry + kVectorAOffset + 4) = kZero;
        *reinterpret_cast<f32*>(entry + kVectorAOffset + 8) = kZero;
        *reinterpret_cast<f32*>(entry + kTiltOffset) = kMinusFiveDegrees;
        *reinterpret_cast<f32*>(entry + kZero2COffset) = kZero;
        *reinterpret_cast<f32*>(entry + kZero30Offset) = kZero;
        *reinterpret_cast<f32*>(entry + kNearOffset) = kNearPlane;
        *reinterpret_cast<f32*>(entry + kFarOffset) = kFarPlane;

        // 0x0019FA30..0x0019FA34: three words copied verbatim.
        const u32* const defaults =
            reinterpret_cast<const u32*>(kDefaultVectorAddress);
        u32* const entry_defaults =
            reinterpret_cast<u32*>(entry + kDefaultVectorOffset);
        entry_defaults[0] = defaults[0];
        entry_defaults[1] = defaults[1];
        entry_defaults[2] = defaults[2];

        // 0x0019FA38..0x0019FA54: construct and configure the camera.
        reinterpret_cast<CameraConstructor>(kCameraConstructorAddress)(
            camera, 1);
        engine_func_002c20a8(
            camera, entry + kDefaultVectorOffset, entry + kVectorAOffset,
            reinterpret_cast<const void*>(kExtraDefaultAddress));

        // 0x0019FA58..0x0019FA7C: copy near/far to +0x68/+0x6C, store the
        // reference distance, then choose the aspect ratio from the signed
        // `tst r6,#0xFF` result.
        const f32 near_value =
            *reinterpret_cast<const f32*>(entry + kNearOffset);
        const f32 far_value =
            *reinterpret_cast<const f32*>(entry + kFarOffset);
        *reinterpret_cast<f32*>(camera + kReferenceDistanceOffset) =
            kReferenceDistance;
        *reinterpret_cast<f32*>(camera + kNearCopyOffset) = near_value;
        *reinterpret_cast<f32*>(camera + kFarCopyOffset) = far_value;

        const f32 aspect =
            (index & 0xFF) == 0 ? kWideAspect : kTallAspect;
        *reinterpret_cast<f32*>(camera + kAspectOffset) = aspect;

        // 0x0019FA80..0x0019FA9C: first perspective matrix from the literal
        // angle, then matrix selector mode 1.  The caller re-reads the copied
        // near/far words and the aspect word from memory before the call.
        ui_func_002b761c(
            camera + kFovMatrixOffset, kInitialFovRadians,
            *reinterpret_cast<const f32*>(camera + kAspectOffset),
            *reinterpret_cast<const f32*>(camera + kNearCopyOffset),
            *reinterpret_cast<const f32*>(camera + kFarCopyOffset));
        engine_func_002bc0b4(camera + kFovMatrixOffset, 1);

        // 0x0019FAA0..0x0019FAA8: copy that matrix into camera+0x158.
        ui_func_002b7aa8(camera + kProjectionCopyOffset,
                         camera + kFovMatrixOffset);

        // 0x0019FAAC..0x0019FAD0: second perspective matrix from
        // 18.267f * pi/180, then selector mode 0.
        ui_func_002b761c(
            camera + kProjectionMatrixOffset,
            kReferenceDistance * kDegreesToRadians,
            *reinterpret_cast<const f32*>(camera + kAspectOffset),
            *reinterpret_cast<const f32*>(camera + kNearCopyOffset),
            *reinterpret_cast<const f32*>(camera + kFarCopyOffset));
        engine_func_002bc0b4(camera + kProjectionMatrixOffset, 0);

        // 0x0019FAD4..0x0019FAE8: the constructor's flag byte gates the
        // derived projection; the byte is re-read from memory (ldrb).
        if (camera[kConstructorFlagOffset] != 0) {
            func_002b7584(camera + kDerivedProjectionOffset,
                          camera + kProjectionMatrixOffset);
        }

        // 0x0019FAEC..0x0019FB00: publish the camera pointer in the manager
        // table.  The manager word and the slot are both re-evaluated for
        // each entry.
        u8* const manager = *reinterpret_cast<u8* const*>(
            kManagerGlobal + kManagerTableOffset);
        if ((index & 0xFF) == 0) {
            *reinterpret_cast<u8**>(manager + kManagerFirstSlot) = camera;
        } else {
            *reinterpret_cast<u8**>(manager + kManagerSecondSlot) = camera;
        }

        last_camera = camera;
    }

    // 0x0019FB10 pop: r0 still holds the final entry's camera pointer.
    return last_camera;
}

// Direct callees of camp_func_00262498 (addresses from config/functions.csv).
// 0x002B66EC returns the script-VM interaction table; 0x002841A0 copies four
// table words (plus an optional u16) into the caller's entry buffer;
// 0x002AE394 maps the self u16 id; 0x0028412C sums the matching sub-counts;
// 0x002A89E4 and 0x002840B8 return indexed records; 0x003BF764 and 0x003BF7AC
// are the two float scalers.  0x003BF764 reads its operands from s0 and s3,
// so the declaration keeps all four VFP argument slots explicit.
extern "C" void* script_vm_func_002b66ec();
extern "C" void script_vm_func_002841a0(void* destination, s32 flag);
extern "C" s32 script_vm_func_002ae394(u32 id);
extern "C" s32 func_0028412c(void* object, s32 count, s32 flag);
extern "C" void* camp_func_002a89e4(u32 index);
extern "C" void* camp_func_002840b8(u32 id);
extern "C" s32 func_003bf764(s32 unused, s32 addend, s32 zero, f32 value,
                             f32 one_a, f32 one_b, f32 scale);
extern "C" s32 func_003bf7ac(s32 value, f32 scale);

namespace camp_262498 {

// Self fields observed in 0x002624A8..0x00262620.
constexpr u32 kStateFlagsOffset = 0x36;  // ldrh self+0x36
constexpr u32 kStateByteOffset = 0x43;   // ldrb self+0x43
constexpr u32 kLookupIdOffset = 0x20;    // ldrh self+0x20 -> 0x002AE394

// Indirect records reached through the two pointer helpers.
constexpr u32 kTableSignOffset = 0x24;    // ldrsh [0x002B66EC()+0x24]
constexpr u32 kObjectSignOffset = 0x16;   // ldrsh [0x002A89E4(index)+0x16]
constexpr u32 kObjectWordsOffset = 0x34;  // ldm [object+0x34], four words

// Entry loop bounds and record decoding in 0x00262540..0x002625A0.
constexpr u32 kEntryCount = 9;         // cmp r4,#9 / blt
constexpr u32 kEntryWordCount = 5;     // five zeroed words == ten u16 slots
constexpr u32 kRecordFieldOffset = 0x38;  // ldr r0,[record+0x38]
constexpr u32 kRecordKindShift = 11;      // (field<<16)>>27
constexpr u32 kRecordKindMask = 0x1F;
constexpr u32 kRecordKindValue = 0x14;
constexpr u32 kRecordSelectShift = 16;  // (field<<12)>>28
constexpr u32 kRecordSelectMask = 0x0F;
constexpr u32 kSelectAddOne = 5;
constexpr u32 kSelectAddTwo = 6;

// Tail dispatch: `lsl #20` keeps only the low twelve state-flag bits, so the
// 0xFA000000 comparison is (flags & 0xFFF) == 0xFA0.
constexpr u32 kLowFlagsMask = 0x0FFF;
constexpr u32 kSpecialLowFlags = 0x0FA0;
constexpr u32 kScaleTableAddress = 0x00446D30;  // pc-relative literal
constexpr f32 kOne = 1.0f;
constexpr f32 kPercentScale =
    __builtin_bit_cast(f32, 0x3C23D70Au);  // 0.01f

// The original copies four 32-bit words with ldm/stm and reads the buffer as
// nine little-endian u16 entries; a fifth word stays zero unless 0x002841A0
// fills its low half.  The union keeps that exact layout.
union EntryWords {
    u32 words[kEntryWordCount];
    u16 halves[kEntryWordCount * 2];
};

}  // namespace camp_262498

// DECOMP_FUNC(0x00262498, 432)
//
// Camp-battle weight selector.  It rejects an inactive self (zero low twelve
// flag bits and a zero byte at +0x43), gathers up to nine u16 entry ids either
// from the script-VM interaction table (arg2 < 0) or from an indexed record
// (arg2 >= 0), decodes a per-entry multiplier from record+0x38, and applies it
// through one of two float scalers.  A special low-flag value 0xFA0 returns
// arg1 unchanged.  The 432-byte body is 105 ARM instructions plus three
// literal words; the final literal pool values are 1.0f and 0.01f.
extern "C" s32 camp_func_00262498(u8* const self, u32 arg1, s32 arg2) {
    using namespace camp_262498;

    // 0x002624A8..0x002624BC: inactive self gate.  The shift result and the
    // conditional byte load are both re-evaluated only when the low bits clear.
    const u16 initial_flags =
        *reinterpret_cast<const u16*>(self + kStateFlagsOffset);
    if ((static_cast<u32>(initial_flags) << 20) == 0 &&
        self[kStateByteOffset] == 0) {
        return 0;
    }

    // 0x002624C0..0x002624E4: five zeroed words and the two accumulators.
    EntryWords entries = {};
    s32 sign_value = 0;
    u32 weight = 0;
    s32 bonus = 0;

    if (arg2 < 0) {
        // 0x002624E8..0x00262518: table sign, four copied words, id lookup.
        const u8* const table =
            static_cast<const u8*>(script_vm_func_002b66ec());
        sign_value =
            *reinterpret_cast<const s16*>(table + kTableSignOffset);
        script_vm_func_002841a0(entries.halves, 1);
        bonus = func_0028412c(
            self,
            script_vm_func_002ae394(
                *reinterpret_cast<const u16*>(self + kLookupIdOffset)),
            2);
    } else {
        // 0x0026251C..0x0026253C: indexed object; a null object returns 0 and
        // the four words at +0x34..+0x40 replace the first four zeroed words.
        const u8* const object = static_cast<const u8*>(
            camp_func_002a89e4(static_cast<u32>(arg2)));
        if (object == nullptr) {
            return 0;
        }
        sign_value =
            *reinterpret_cast<const s16*>(object + kObjectSignOffset);
        const u32* const words =
            reinterpret_cast<const u32*>(object + kObjectWordsOffset);
        entries.words[0] = words[0];
        entries.words[1] = words[1];
        entries.words[2] = words[2];
        entries.words[3] = words[3];
    }

    // 0x00262540..0x002625A0: fixed nine-entry scan.  Only records whose
    // bits 11..15 equal 0x14 contribute; bits 16..19 add one or two.
    for (u32 index = 0; index < kEntryCount; ++index) {
        const u16 entry = entries.halves[index];
        if (entry == 0) {
            continue;
        }
        const u8* const record =
            static_cast<const u8*>(camp_func_002840b8(entry));
        if (record == nullptr) {
            continue;
        }
        const u32 field =
            *reinterpret_cast<const u32*>(record + kRecordFieldOffset);
        if (((field >> kRecordKindShift) & kRecordKindMask) !=
            kRecordKindValue) {
            continue;
        }
        const u32 selection =
            (field >> kRecordSelectShift) & kRecordSelectMask;
        if (selection == kSelectAddOne) {
            weight += 1;
            continue;
        }
        if (selection == kSelectAddTwo) {
            weight += 2;
        }
    }

    // 0x002625A4..0x002625B8: the special low-flag value forwards arg1.
    const u16 flags = *reinterpret_cast<const u16*>(self + kStateFlagsOffset);
    const u32 low_flags = flags & kLowFlagsMask;
    if (low_flags == kSpecialLowFlags) {
        return static_cast<s32>(arg1);
    }

    if (low_flags != 0) {
        // 0x002625C4..0x002625F0: scaled weight path.  s0 = float(low flags),
        // s1 = s2 = 1.0f, s3 = scale_table[weight].
        const f32 scale =
            reinterpret_cast<const f32*>(kScaleTableAddress)[weight];
        return func_003bf764(sign_value, bonus, 0,
                             static_cast<f32>(low_flags), kOne, kOne, scale);
    }

    // 0x00262600..0x00262628: percent path, gated by the +0x43 byte.
    const u8 percent = self[kStateByteOffset];
    if (percent == 0) {
        return 0;
    }
    return func_003bf7ac(
        static_cast<s32>(arg1),
        static_cast<f32>(percent) * kPercentScale);
}

// DECOMP_FUNC(0x002f7f18, 432)
//
// Recovered contract (ARM 0x002F7F18..0x002F80BB = 105 instructions through
// the unconditional `pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`; the three
// literal words at 0x002F80BC..0x002F80C7 are 0x0043427C, 0x51EB851F and
// 0x010001C1):
//
//   * ABI: r0..r3 are never read; the routine takes no arguments and always
//     leaves r0 = 1.  The prologue saves {r4-r8, sb, sl, fp, lr} and reserves
//     0x34 bytes, so every callee-saved register and SP survive unchanged.
//     [sp+0x00..0x20] are the nine outgoing stack arguments of the 0x0027E1A0
//     call, [sp+0x24] caches the 0x0027EB98 result and [sp+0x28]/[sp+0x2C]
//     cache the first two 0x00296F60 results.
//   * Three selectors are resolved up front, before the +0x1FC0 table:
//         scale_a        = engine_func_00296f60(0)
//         scale_b        = engine_func_00296f60(1)
//         limit_selector = engine_func_00296f60(2)
//     limit = (s32)limit_selector > 0 ? 0x3E0 : 0   (`cmp r4, #0` / `movgt`).
//   * The handle is script_vm_func_0027eb98(*0x0043427C); 0x0043427C is the
//     canonical script::g_ScriptVmContext_43427c slot and 0x0027EB98
//     dereferences it once more.  It is resolved a single time and the result
//     is forwarded to both per-actor calls.
//   * Exactly four actors are visited, i = 0..3 (`cmp r4, #4` / `blt`).  The
//     actor array base is re-read every iteration as `*[ui_state + 0x1FC0]`,
//     where ui_state = ui_func_00293c98() = *0x00435D90.  The stride is 648
//     bytes, built as `i + i<<4 + i<<6` then `<<3` (i.e. i*81*8).
//   * An actor is skipped when bit0 of [actor+0x00] is clear, bit6 of the same
//     word is set, or the s16 at [actor+0x08] is negative (signed `ldrsh`).
//     Otherwise:
//         raw_a   = (s16)[actor+0x1B6]      (via `add r0, r5, #0x100`)
//         clamp   = (u16)[actor+0x1C6]      (only bit3 is examined)
//         raw_b   = (s16)[actor+0x1BA]
//         v       = (s32)(low32(raw * scale)) / 100      (truncating)
//         if ((clamp & 8) != 0 && v > 1) v = 1;
//         if (v == 0) v = -1;
//     value_a uses raw_a/scale_a, value_b uses raw_b/scale_b.  The
//     `cmpne r7, #1` / `movgt r7, #1` pair clamps only from above, and the
//     `cmp r7, #0` / `mvneq r7, #0` pair (0x2F7FE0 and 0x2F8014) rewrites a
//     zero result to -1 (`mvn`, i.e. bitwise NOT of 0, not `mov`).
//     `mul` keeps only the low 32-bit word of the product and the following
//     `smull`/`asr #5`/sign-fixup sequence divides that signed word by 100.
//   * The record handed to 0x0027E1A0 is `*[ui2 + 0x1E98] + id*276`
//     (0x1C00+0x298 then `id + id<<2 + id<<6`, `<<2`), where ui2 is a second
//     ui_func_00293c98() call and id is the same s16 at [actor+0x08].
//   * Emit per surviving actor, with slot = emitted*5:
//         0x0027E1A0(0, handle, record, 0, value_a, value_b, -1, limit,
//                    slot, slot, 9, 0.0f, 0, 0);
//         0x00250800(slot, handle, 0x010001C1, 0, 0, 0.0f, 0);
//     Both 0.0f arguments are *stack words* in the original (0x0027E1A0 loads
//     its copy with `vldr s16, [sp, #0x64]`, 0x00250800 with `vldr s16,
//     [sp, #0x24]`); the source models them as raw u32 words so a hard-float
//     build keeps the same outgoing frame (see kZeroFloatBits).
//     `emitted` starts at 0 and is incremented only after both calls, so the
//     slot values are 0, 5, 10 and 15.  The second call's third argument is the
//     literal 0x010001C1 (a constant, not a pointer).
//   * No static caller exists in the pinned image (`bl` scan), so the return
//     value's consumer cannot be observed; it is modelled as u32 to keep the
//     register-level differential exact.
namespace func_2f7f18 {

// 0x0043427C: the script VM context slot (canonical
// script::g_ScriptVmContext_43427c).  0x0027EB98 dereferences it again.
constexpr u32 kScriptVmContextSlot = 0x0043427C;

// [ui_state + 0x1FC0] = actor array base; entries are 648 bytes apart.
constexpr u32 kActorArrayOffset = 0x1FC0;
constexpr u32 kActorStride = 648;  // 81 * 8
constexpr u32 kActorCount = 4;

// [ui_state + 0x1E98] = record array base; entries are 276 bytes apart.
constexpr u32 kRecordArrayOffset = 0x1E98;  // 0x1C00 + 0x298
constexpr u32 kRecordStride = 276;          // 0x114

// Actor field offsets reached from the actor pointer.
constexpr u32 kActorFlagsOffset = 0x000;
constexpr u32 kActorIdOffset = 0x008;
constexpr u32 kActorValueAOffset = 0x1B6;
constexpr u32 kActorValueBOffset = 0x1BA;
constexpr u32 kActorClampOffset = 0x1C6;

constexpr u32 kActorEnabledBit = 0x01;  // `tst r0, #1` / `beq` skip
constexpr u32 kActorHiddenBit = 0x40;   // `tst r0, #0x40` / `bne` skip
constexpr u16 kClampBit = 0x0008;       // bit3 of the u16 at +0x1C6

constexpr s32 kScaleDivisor = 100;      // 0x51EB851F magic division
constexpr s32 kScaledMaximum = 1;       // `movgt r7, #1`
constexpr s32 kUnsetValue = -1;         // `mvn r7, #0`
constexpr s32 kLimitEnabled = 0x3E0;
constexpr s32 kLimitDisabled = 0;
constexpr s32 kSlotStride = 5;          // `emitted + emitted<<2`
constexpr s32 kRowStart = 9;            // 11th argument, `mov r0, #9`
constexpr u32 kSubCallFlags = 0x010001C1;
constexpr s32 kUnusedArgument = -1;     // `mvn r3, #0`

// 0.0f as a raw word.  Both float-shaped argument slots of the two callees are
// passed as *stack words* by the original (`str fp, [sp, ...]`), and the
// callees load them back with `vldr`.  This translation unit is built with
// -mfloat-abi=hard, so declaring these parameters as f32 would move them into
// s0 and shrink the outgoing frame; the integer declaration reproduces the
// original softfp-style layout.  The payload is still exactly 0.0f.
constexpr u32 kZeroFloatBits = 0x00000000;

inline s32 load_s16(const u8* base, u32 offset) {
    return *reinterpret_cast<const s16*>(base + offset);
}

inline u16 load_u16(const u8* base, u32 offset) {
    return *reinterpret_cast<const u16*>(base + offset);
}

inline u32 load_u32(const u8* base, u32 offset) {
    return *reinterpret_cast<const u32*>(base + offset);
}

// Reinterpret the low 32-bit product word as signed without relying on an
// implementation-defined narrowing conversion.
inline s32 wrap_to_s32(u32 value) {
    if (value <= 0x7FFFFFFFu) {
        return static_cast<s32>(value);
    }
    return -static_cast<s32>(0xFFFFFFFFu - value) - 1;
}

// `mul` + `smull 0x51EB851F` + `asr #5` + sign fixup == signed / 100.
inline s32 hundredths(s32 raw, u32 scale) {
    return wrap_to_s32(static_cast<u32>(raw) * scale) / kScaleDivisor;
}

}  // namespace func_2f7f18

// 0x00296F60: reads the script value selected by `selector` (0, 1 and 2 here).
extern "C" u32 engine_func_00296f60(u32 selector);

// 0x0027EB98: resolves the script context slot to a battle value table.  The
// argument is the word stored at 0x0043427C; the function loads through it.
extern "C" void* script_vm_func_0027eb98(void* context);

// 0x00293C98: returns the global UI object base (*0x00435D90).
extern "C" u32 ui_func_00293c98(void);

// 0x0027E1A0: per-actor battle update.  Thirteen ABI arguments: four in
// r0..r3 and nine on the stack.  The body is outside this translation unit.
// The 12th argument is the 0.0f bit pattern passed as a stack word (see
// kZeroFloatBits), so it is declared u32 here.
extern "C" void battle_func_0027e1a0(
    s32 zero_origin,   // r0
    void* handle,      // r1
    void* record,      // r2
    s32 zero,          // r3
    s32 value_a,       // [sp+0x00]
    s32 value_b,       // [sp+0x04]
    s32 unused,        // [sp+0x08] -1
    s32 limit,         // [sp+0x0C] 0 or 0x3E0
    s32 slot_a,        // [sp+0x10] emitted*5
    s32 slot_b,        // [sp+0x14] emitted*5
    s32 row_start,     // [sp+0x18] 9
    u32 zero_float,    // [sp+0x1C] 0.0f bit pattern
    s32 zero_a,        // [sp+0x20] 0
    s32 zero_b);       // [sp+0x24] 0

// 0x00250800: second per-actor call (seven arguments: four in r0..r3, three on
// the stack).  Its sixth argument is likewise a 0.0f bit pattern on the stack.
extern "C" void battle_func_00250800(
    s32 slot,          // r0
    void* handle,      // r1
    u32 flags,         // r2 = 0x010001C1
    s32 zero,          // r3
    s32 zero_a,        // [sp+0x00]
    u32 zero_float,    // [sp+0x04] 0.0f bit pattern
    s32 zero_b);       // [sp+0x08]

extern "C" u32 engine_func_002f7f18() {
    using namespace func_2f7f18;

    const u32 scale_a = engine_func_00296f60(0);
    const u32 scale_b = engine_func_00296f60(1);
    const s32 limit_selector =
        static_cast<s32>(engine_func_00296f60(2));
    const s32 limit =
        limit_selector > 0 ? kLimitEnabled : kLimitDisabled;

    // The context slot is read once, before any per-actor work.
    void* const context =
        *reinterpret_cast<void* const*>(kScriptVmContextSlot);
    void* const handle = script_vm_func_0027eb98(context);

    s32 emitted = 0;
    for (u32 index = 0; index < kActorCount; ++index) {
        const u32 ui_state = ui_func_00293c98();
        const u8* const ui_base = reinterpret_cast<const u8*>(ui_state);
        const u8* const actors =
            reinterpret_cast<const u8*>(load_u32(ui_base, kActorArrayOffset));
        const u8* const actor = actors + index * kActorStride;

        const u32 flags = load_u32(actor, kActorFlagsOffset);
        if ((flags & kActorEnabledBit) == 0) {
            continue;
        }
        if ((flags & kActorHiddenBit) != 0) {
            continue;
        }
        const s32 id = load_s16(actor, kActorIdOffset);
        if (id < 0) {
            continue;
        }

        const s32 raw_a = load_s16(actor, kActorValueAOffset);
        const u16 clamp = load_u16(actor, kActorClampOffset);

        s32 value_a = hundredths(raw_a, scale_a);
        if ((clamp & kClampBit) != 0 && value_a > kScaledMaximum) {
            value_a = kScaledMaximum;
        }
        if (value_a == 0) {
            value_a = kUnsetValue;
        }

        const s32 raw_b = load_s16(actor, kActorValueBOffset);
        s32 value_b = hundredths(raw_b, scale_b);
        if ((clamp & kClampBit) != 0 && value_b > kScaledMaximum) {
            value_b = kScaledMaximum;
        }
        if (value_b == 0) {
            value_b = kUnsetValue;
        }

        // The record table base and the index are re-read through a fresh
        // ui_state: the original reloads `ldrsh` at [actor+0x08] at 0x2F8028
        // after the second ui_func_00293c98() call.
        const u32 ui_state_2 = ui_func_00293c98();
        const u8* const ui_base_2 = reinterpret_cast<const u8*>(ui_state_2);
        u8* const records =
            reinterpret_cast<u8*>(load_u32(ui_base_2, kRecordArrayOffset));
        const s32 record_id = load_s16(actor, kActorIdOffset);
        u8* const record = records + record_id * kRecordStride;

        const s32 slot = emitted * kSlotStride;
        battle_func_0027e1a0(0, handle, record, 0,
                             value_a, value_b, kUnusedArgument, limit,
                             slot, slot, kRowStart, kZeroFloatBits, 0, 0);
        battle_func_00250800(slot, handle, kSubCallFlags, 0, 0,
                             kZeroFloatBits, 0);
        ++emitted;
    }
    return 1;
}

// Direct callees of func_0036ff14 (addresses from config/functions.csv).
// 0x003E2594 resolves a name against a table selected by an index and writes
// a {s32 value, u8 kind} pair through its first argument; 0x003E2EEC computes
// the byte size of the table record; 0x003E2E40 serializes that record into a
// caller-provided buffer and returns the number of bytes used.
extern "C" void engine_func_003e2594(void* out, void* table, u32 index,
                                     const void* name);
extern "C" u32 func_003e2eec(void* table, u32 index_a, u32 index_b);
extern "C" u32 func_003e2e40(void* table, u32 index_a, u32 index_b,
                             void* destination, u32 size);

namespace func_36ff14 {

// The pc-relative literal at 0x003700C0: address of the fallback allocator
// interface used when the caller passes a null allocator.
constexpr u32 kDefaultAllocatorGlobal = 0x00471C40;

// Fields of the entry container (the object behind *self_slot).
constexpr u32 kEntryCountOffset = 0x14;       // signed loop bound
constexpr u32 kEntryArrayOffset = 0x18;       // relative pointer to the slots
constexpr u32 kPrimaryIndexOffset = 0x0C;     // first lookup index
constexpr u32 kSecondaryIndexOffset = 0x10;   // retry lookup index
constexpr u32 kTableArrayOffset = 0x84;       // relative pointer to the table
constexpr u32 kTablePointerOffset = 0x40;     // table pointer inside that block
constexpr u32 kBlobPointerOffset = 0x7C;      // cached serialized blob
constexpr u32 kBlobLengthOffset = 0x80;       // cached blob length

// Fields of every entry reached through the relative slot array.
constexpr u32 kEntryNameOffset = 0x00;        // relative name pointer
constexpr u32 kEntryKindOffset = 0x05;        // u8: 0 = primary, 1 = retry
constexpr u32 kEntryValueOffset = 0x08;       // resolved id or -1 sentinel

constexpr u32 kUnresolvedValue = 0xFFFFFFFF;  // cmn r0,#1
constexpr u32 kLookupFailedFlag = 0x10;       // orrlt sb,sb,#0x10
constexpr u32 kAllocatorSlot = 2;             // ldr r3,[vtable,#8]
constexpr u32 kAllocatorAlignment = 4;        // r2 of the indirect call

using AllocateFunction = void* (*)(void* allocator, u32 size, u32 alignment);

// The original resolves every embedded pointer as 32-bit "field address +
// value" and keeps a zero field as address zero; the later field reads then
// use that zero base verbatim (`ldr r0,[r0,#8]`, `ldr r0,[r0,#0x40]`).  Doing
// the arithmetic on 32-bit integers, rather than on pointers, keeps those
// exact wrap and zero-base semantics visible to the compiler.
inline u8* byte_offset(u8* address, u32 offset) {
    return reinterpret_cast<u8*>(reinterpret_cast<u32>(address) + offset);
}

inline u8* relative_address(u8* field_address, u32 offset) {
    return offset != 0 ? byte_offset(field_address, offset) : nullptr;
}

}  // namespace func_36ff14

// DECOMP_FUNC(0x0036ff14, 432)
//
// Lazy name resolver for one entry container.  Every slot whose +0x08 word is
// still the -1 sentinel is resolved against the table at *(*self_slot+0x84)
// plus 0x40, first with the index at container+0x0C and then, on failure, with
// container+0x10.  A primary hit stores value + kind 0; a retry hit stores
// value + kind 1; a double failure stores -1 and sets bit 4 of the result.
// Once the loop finishes and container+0x7C is still null, the whole record is
// sized by 0x003E2EEC, allocated through the allocator's vtable slot 2 with
// alignment 4, serialized by 0x003E2E40 and cached at +0x7C/+0x80.
extern "C" s32 func_0036ff14(u8** const self_slot, void* allocator) {
    using namespace func_36ff14;

    if (allocator == nullptr) {
        allocator = *reinterpret_cast<void**>(kDefaultAllocatorGlobal);
    }

    s32 result = 0;
    const s32 count =
        *reinterpret_cast<const s32*>(*self_slot + kEntryCountOffset);
    if (count > 0) {
        for (s32 index = 0; index < count; ++index) {
            // 0x0036FF4C..0x0036FF6C: slot array and entry.  Both relative
            // bases are the addresses of the fields that store the offsets.
            u8* const container = *self_slot;
            const u32 array_offset =
                *reinterpret_cast<const u32*>(container + kEntryArrayOffset);
            u8* const slot = byte_offset(
                relative_address(container + kEntryArrayOffset, array_offset),
                static_cast<u32>(index) * 4);
            const u32 entry_offset =
                *reinterpret_cast<const u32*>(slot);
            u8* const entry = relative_address(slot, entry_offset);

            // 0x0036FF70..0x0036FF78: already-resolved entries are skipped.
            if (*reinterpret_cast<const u32*>(
                    byte_offset(entry, kEntryValueOffset)) !=
                kUnresolvedValue) {
                continue;
            }

            // 0x0036FF7C..0x0036FFB0: primary lookup.
            const u32 name_offset = *reinterpret_cast<const u32*>(
                byte_offset(entry, kEntryNameOffset));
            const void* const name =
                relative_address(byte_offset(entry, kEntryNameOffset),
                                 name_offset);
            u8* const primary_container = *self_slot;
            const u32 primary_table_offset = *reinterpret_cast<const u32*>(
                primary_container + kTableArrayOffset);
            u8* const primary_table_base = relative_address(
                primary_container + kTableArrayOffset, primary_table_offset);
            const u32 primary_index = *reinterpret_cast<const u32*>(
                primary_container + kPrimaryIndexOffset);
            void* const primary_table = *reinterpret_cast<void* const*>(
                byte_offset(primary_table_base, kTablePointerOffset));

            // The callee always writes the value word and the kind byte.
            struct LookupOut {
                s32 value;
                u8 kind;
                u8 reserved[7];
            };
            LookupOut lookup;
            engine_func_003e2594(&lookup, primary_table, primary_index, name);
            if (lookup.value >= 0) {
                *byte_offset(entry, kEntryKindOffset) = 0;
                *reinterpret_cast<u32*>(
                    byte_offset(entry, kEntryValueOffset)) =
                    static_cast<u32>(lookup.value);
                continue;
            }

            // 0x0036FFC4..0x0036FFF8: retry with the container's second index.
            u8* const retry_container = *self_slot;
            const u32 retry_name_offset = *reinterpret_cast<const u32*>(
                byte_offset(entry, kEntryNameOffset));
            const void* const retry_name =
                relative_address(byte_offset(entry, kEntryNameOffset),
                                 retry_name_offset);
            const u32 retry_table_offset = *reinterpret_cast<const u32*>(
                retry_container + kTableArrayOffset);
            u8* const retry_table_base = relative_address(
                retry_container + kTableArrayOffset, retry_table_offset);
            const u32 retry_index = *reinterpret_cast<const u32*>(
                retry_container + kSecondaryIndexOffset);
            void* const retry_table = *reinterpret_cast<void* const*>(
                byte_offset(retry_table_base, kTablePointerOffset));

            engine_func_003e2594(&lookup, retry_table, retry_index, retry_name);
            if (lookup.value >= 0) {
                *byte_offset(entry, kEntryKindOffset) = 1;
                *reinterpret_cast<u32*>(
                    byte_offset(entry, kEntryValueOffset)) =
                    static_cast<u32>(lookup.value);
            } else {
                *reinterpret_cast<u32*>(
                    byte_offset(entry, kEntryValueOffset)) =
                    kUnresolvedValue;
                result |= kLookupFailedFlag;
            }
        }
    }

    // 0x00370028..0x00370038: the cached blob suppresses serialization.
    u8* container = *self_slot;
    if (*reinterpret_cast<const u32*>(container + kBlobPointerOffset) != 0) {
        return result;
    }

    // 0x0037003C..0x00370054: table plus both indices.  Note that the table
    // offset is read from the container loaded above, while the indices come
    // from a fresh load of *self_slot at 0x00370048.
    const u32 table_offset =
        *reinterpret_cast<const u32*>(container + kTableArrayOffset);
    u8* const table_base =
        relative_address(container + kTableArrayOffset, table_offset);
    container = *self_slot;
    void* const table = *reinterpret_cast<void* const*>(
        byte_offset(table_base, kTablePointerOffset));
    const u32 index_a =
        *reinterpret_cast<const u32*>(container + kPrimaryIndexOffset);
    const u32 index_b =
        *reinterpret_cast<const u32*>(container + kSecondaryIndexOffset);

    // 0x00370058..0x00370080: size lookup and the vtable allocation.  The
    // callee is an opaque interface method at vtable slot 2, called with
    // (allocator, size, alignment 4).
    const u32 size = func_003e2eec(table, index_a, index_b);
    void** const vtable = *reinterpret_cast<void***>(allocator);
    const AllocateFunction allocate =
        reinterpret_cast<AllocateFunction>(vtable[kAllocatorSlot]);
    void* const buffer = allocate(allocator, size, kAllocatorAlignment);

    // 0x00370084..0x003700B4: serialize, cache pointer and used length.  The
    // size is the fifth (architected stack) argument.
    const u32 used =
        func_003e2e40(table, index_a, index_b, buffer, size);
    container = *self_slot;
    *reinterpret_cast<void**>(container + kBlobPointerOffset) = buffer;
    container = *self_slot;
    *reinterpret_cast<u32*>(container + kBlobLengthOffset) = used;
    return result;
}

// ---------------------------------------------------------------------------
// 0x002421B0: UI context poll / create step.
//
// The routine drives the global UI context block at 0x0044EA80.  Two modes:
//
// * Owning context word +0x3C non-null: the active object at +0x40 is polled
//   (0x002F8270), its state word at +8 is latched, a text payload is rendered
//   into a 0xC8-byte stack buffer (0x00323660, whose return is a kind code) and
//   a secondary value is fetched (0x00318DF8).  When the latched state is 1 the
//   object and then the owner are destroyed (0x002473AC / 0x0024736C) and both
//   global words are cleared; the latched state is still used by the dispatch.
// * Owning context word +0x3C null: it is re-cleared, then - only when the
//   caller passes bit 3 of `flags` - 22 generic entries are registered.  Each
//   entry name is formatted as "GENERAL %d" for indices 0..21 (0x002BE7FC) and
//   registered with kind 8 and a zero float payload (0x002DE2A4).  Finally a
//   fresh object is created (0x0030ED58), published at +0x40 and stamped
//   {0xBA, 0x1C}.
//
// Dispatch on the latched state word:
//   * 2 -> return 0x00400000,
//   * 1 -> commit / select the payload and return 0x00400002,
//   * anything else (including a freshly created object, whose state is 0)
//     -> return 0x00600001.
//
// State 1 with kind 8 commits the fetched 4-byte value through 0x0025CC14
// (size 4, kind 4).  Any other kind resolves the node at index -value of the
// container at +0x14 (0x00246A4C; the index is negated with 32-bit unsigned
// arithmetic) and, when that differs from the node latched at +0x24, releases
// the latched node (0x00242964) and publishes the new one (0x0025C888); both
// later calls re-read the global words after the release.
//
// ABI: r0 = flags (only bit 3 is tested), status returned in r0.  The second
// core register of 0x0030ED58 is dead at entry (the callee reads only r0 and
// the original leaves a path-dependent leftover there), so it is not part of
// the recovered contract.  The fifth argument of 0x002DE2A4 is a single stack
// word: the callee loads it with `vldr s16, [sp, #0x28]` after a 0x28-byte
// frame, so the caller passes the raw f32 bit pattern (always 0 here) instead
// of a VFP register argument.
// ---------------------------------------------------------------------------
extern "C" void func_002f8270(void* context);
extern "C" u32 func_00323660(void* context, void* out_text);
extern "C" s32 func_00318df8(void* context);
extern "C" void* func_0030ed58(void* parent);
extern "C" void ui_func_002be7fc(char* dst, const char* format, ...);
extern "C" void func_002de2a4(void* owner, const char* name, u32 kind, u32 index,
                              u32 value_bits);
extern "C" void func_002473ac(void* context);
extern "C" void func_0024736c(void* owner);
extern "C" void* func_00246a4c(void* container, u32 index);
extern "C" void func_00242964(void* container, void* node);
extern "C" void func_0025c888(void* container, void* previous, void* selected);
extern "C" void func_0025cc14(void* blob, const void* data, u32 size, u32 kind);

// Global UI context block.  Only the words observed by this routine are named;
// every other offset is left as padding.
struct UiContextBlock {
    u8 pad_00[0x14];
    void* ptr_14;    // +0x14 container walked by 0x00246A4C / 0x00242964
    u8 pad_18[0x04];
    void* ptr_1c;    // +0x1C blob owner committed through 0x0025CC14
    u8 pad_20[0x04];
    void* ptr_24;    // +0x24 currently selected node
    u8 pad_28[0x14];
    void* owner_3c;  // +0x3C owning context; null means "not created yet"
    void* object_40; // +0x40 active context object
};

static_assert(offsetof(UiContextBlock, ptr_14) == 0x14);
static_assert(offsetof(UiContextBlock, ptr_1c) == 0x1C);
static_assert(offsetof(UiContextBlock, ptr_24) == 0x24);
static_assert(offsetof(UiContextBlock, owner_3c) == 0x3C);
static_assert(offsetof(UiContextBlock, object_40) == 0x40);

namespace {

constexpr u32 kUiContextBlock = 0x0044EA80;

// Status words returned through r0.
constexpr u32 kStatusIdle = 0x00600001;
constexpr u32 kStatusBusy = 0x00400000;
constexpr u32 kStatusSelected = 0x00400002;

// Stack buffers: the text payload filled by 0x00323660 is 0xC8 bytes and is
// immediately followed by the latched locals in the original frame; the name
// buffer is 0x68 bytes (longest name is "GENERAL 21").
constexpr u32 kTextBufferSize = 0xC8;
constexpr u32 kNameBufferSize = 0x68;

constexpr u32 kGenericEntryCount = 0x16; // indices 0..21
constexpr u32 kGenericEntryKind = 8;
constexpr u32 kTextCommitKind = 4;
constexpr u32 kTextCommitSize = 4;

// Fields of the active context object.
constexpr u32 kObjectStateOffset = 8;
constexpr u32 kObjectStamp0 = 0xBA;
constexpr u32 kObjectStamp4 = 0x1C;

} // namespace

// DECOMP_FUNC(0x002421b0, 436)
extern "C" u32 ui_func_002421b0(u32 flags) {
    UiContextBlock* const glob =
        reinterpret_cast<UiContextBlock*>(kUiContextBlock);

    u32 state = 0;
    u32 kind = 0;
    s32 value = 0;
    u8 text[kTextBufferSize];

    u32 status = kStatusIdle;

    if (glob->owner_3c != nullptr) {
        func_002f8270(glob->object_40);
        state = *reinterpret_cast<u32*>(
            static_cast<u8*>(glob->object_40) + kObjectStateOffset);
        kind = func_00323660(glob->object_40, text);
        value = func_00318df8(glob->object_40);

        if (state == 1) {
            func_002473ac(glob->object_40);
            glob->object_40 = nullptr;
            func_0024736c(glob->owner_3c);
            glob->owner_3c = nullptr;
        }
    } else {
        glob->owner_3c = nullptr;

        if ((flags & 8u) != 0) {
            for (u32 index = 0; index < kGenericEntryCount; ++index) {
                char name[kNameBufferSize];
                ui_func_002be7fc(name, "GENERAL %d", index);
                func_002de2a4(glob->owner_3c, name, kGenericEntryKind, index,
                              0);
            }
        }

        void* const created = func_0030ed58(glob->owner_3c);
        glob->object_40 = created;
        *reinterpret_cast<u32*>(created) = kObjectStamp0;
        *reinterpret_cast<u32*>(static_cast<u8*>(created) + 4) = kObjectStamp4;
    }

    if (state == 2) {
        status = kStatusBusy;
    } else if (state == 1) {
        if (kind == 8) {
            func_00242964(glob->ptr_14, glob->ptr_24);
            func_0025cc14(glob->ptr_1c, &value, kTextCommitSize,
                          kTextCommitKind);
        } else {
            void* const container = glob->ptr_14;
            void* const selected =
                func_00246a4c(container, 0u - static_cast<u32>(value));
            void* const previous = glob->ptr_24;
            if (previous != selected) {
                func_00242964(glob->ptr_14, previous);
                func_0025c888(glob->ptr_14, glob->ptr_24, selected);
            }
        }
        status = kStatusSelected;
    }

    return status;
}

// DECOMP_FUNC(0x0025f538, 436)
//
// Minimap HUD overlay updater.  Recovered contract from ARM
// 0x0025F538..0x0025F6E3 plus the two literal words at 0x0025F6E4 (the
// 0x0044EA00 render-register global) and 0x0025F6E8 (1.0f):
//
//   * r0 is the same context object that the three callers at 0x001E07B4 /
//     0x001E08A4 / 0x001E0BE0 hand to Ui_MiniMapRender (0x0025F8F0) and
//     0x0025F6EC.  Only the offsets below are observed.
//   * `ldrb r0,[ctx+0x3084]` is a visibility gate: a non-zero byte returns at
//     once with that byte still in r0.
//   * `ldr r0,[ctx+0x305C]; cmp r0,#3; bgt` is a signed state gate: values
//     4..0x7FFFFFFF return with the raw word in r0, while 0..3 and every
//     negative word continue.
//   * 0x002BEF7C / 0x002BEF70 read the signed 20.12 fixed-point words at
//     ctx+0x12B8 +0x0C / +0x10 and shift them arithmetically right by 12.
//   * 0x002BF710 receives the f32 at ctx+0xCC in s0 and installs the overlay
//     scale.  The original also leaves ctx+0xAC in r0, but that helper
//     overwrites r0 from s0 before reading it, so the value is not part of the
//     contract.
//   * `camp_func_002BF6D0(0x15, state + 0x52)` resolves the draw node.  The
//     state word is reloaded after 0x002BF710 and the index addition is a raw
//     32-bit add.  The node's signed 16-bit fields +8 / +0x0A are the sprite
//     offsets and are re-read before every draw (the original is unrolled).
//   * The overlay render-stack node at `*0x0044EA00 + 0x12AC` receives
//     `battle_func_002C5FA4(6, 1, 0)` (0x16160000) before the four
//     `ui_func_002BF460(2, 0x15, 0x4B/0x4A/0x4C/0x4D, x, y, 0x29)` draws and
//     `battle_func_002C5FA4(6, 7, 0)` (0x76760000) afterwards.  Each store
//     keeps the slot at `node + 8 + depth*4` (no bounds check), replaces it,
//     and invokes the node flush callback with the new descriptor in r0 when
//     the node's dirty byte is non-zero or the value changed.  `blx r1` has no
//     null check; the dirty byte is cleared after the callback.
//   * Both render-base reads happen before their corresponding 0x002C5FA4
//     call, so a helper that rewrites 0x0044EA00 is observed by the next read
//     rather than by the current store.
//   * The epilogue is `pop {r4, r5, r6, r7, r8, sb, lr}; b 0x002BF710` with
//     s0 = 1.0f, i.e. a tail call that restores 1.0 as the overlay scale.
//
// Callers discard r0, but the original leaves defined values there: the gate
// byte / gate word on the two early exits and whatever 0x002BF710 leaves
// (its 0x004D4680 float-block base) on the main path.  The reconstruction
// returns them so register-level differential tests are exact.  A null
// 0x002BF6D0 result is not a domain input: both implementations fault on the
// first `ldrsh [node,#8]`.
namespace func_25f538 {

// Context fields observed by this routine.
constexpr u32 kContextFlagOffset = 0x3084;    // u8 gate: non-zero returns
constexpr u32 kContextStateOffset = 0x305C;   // s32 gate: > 3 returns
constexpr u32 kContextScaleOffset = 0xCC;     // f32 forwarded to 0x002BF710
constexpr u32 kContextAnchorOffset = 0x12B8;  // signed 20.12 source record
constexpr s32 kStateLimit = 3;                // `cmp r0,#3; bgt`

// Overlay render-stack node at *0x0044EA00 + 0x12AC.  The original addresses
// its slots as `node + 8 + depth*4` with no bounds check.
constexpr u32 kOverlayStackOffset = 0x12AC;
constexpr u32 kSlotBaseOffset = 8;
constexpr u32 kDirtyOffset = 0x18;
constexpr u32 kFlushCallbackOffset = 0x1C;

// Node resolver arguments (`mov r0,#0x15`; `add r1,r0,#0x52`).
constexpr u32 kNodeGroup = 0x15;
constexpr u32 kNodeIndexBias = 0x52;
constexpr u32 kNodeXOffset = 8;
constexpr u32 kNodeYOffset = 0x0A;

// Draw-call arguments: (kind, group, sprite id, x, y, attribute).
constexpr u32 kDrawKind = 2;
constexpr u32 kDrawGroup = 0x15;
constexpr u32 kSpriteIds[4] = {0x4B, 0x4A, 0x4C, 0x4D};
constexpr u32 kSpriteAttribute = 0x29;

// Constant-layer commands: battle_func_002c5fa4(6, selector, 0).
constexpr u32 kCommandKind = 6;
constexpr u32 kCommandFirstSelector = 1;
constexpr u32 kCommandSecondSelector = 7;

// `vldr s0, [pc,#0x10]` at 0x0025F6D0: literal 0x3F800000.
constexpr f32 kFinalScale = 1.0f;

struct UiOverlayStackNode {
    u32 depth;              // +0x00
    u32 pad_04;             // +0x04
    u32 slots[4];           // +0x08..+0x14 (flat-indexed by the original)
    u8 dirty;               // +0x18
    u8 pad_19[3];
    u32 flush;              // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(UiOverlayStackNode, slots) == kSlotBaseOffset);
static_assert(offsetof(UiOverlayStackNode, dirty) == kDirtyOffset);
static_assert(offsetof(UiOverlayStackNode, flush) == kFlushCallbackOffset);

// The original computes `node + 8 + depth*4` without validating `depth`.
inline u32* slot_at(UiOverlayStackNode* node, u32 depth) {
    return reinterpret_cast<u32*>(
        reinterpret_cast<u8*>(node) + kSlotBaseOffset + depth * 4);
}

// Replaces one slot and runs the node callback under the original rule:
// `dirty != 0 || previous != value`.  The callback sees the new descriptor in
// r0 and is never null-checked; the dirty byte is cleared afterwards.  The
// value left in r0 is returned (callback result, or the stored descriptor).
inline u32 store_slot(UiOverlayStackNode* node, u32 value) {
    u32* const slot = slot_at(node, node->depth);
    const u32 previous = *slot;
    *slot = value;
    if (node->dirty != 0 || previous != value) {
        const u32 result =
            reinterpret_cast<u32 (*)(u32)>(node->flush)(value);
        node->dirty = 0;
        return result;
    }
    return value;
}

inline UiOverlayStackNode* overlay_node(u8* render_base) {
    return reinterpret_cast<UiOverlayStackNode*>(
        render_base + kOverlayStackOffset);
}

}  // namespace func_25f538

// Direct call declarations.  Addresses and names follow config/functions.csv.
extern "C" s32 ui_func_002bef7c(const void* record);    // +0x0C as s32 >> 12
extern "C" s32 shop_func_002bef70(const void* record);  // +0x10 as s32 >> 12
extern "C" void ui_func_002bf460(u32 kind, u32 group, u32 sprite, u32 x,
                                 u32 y, u32 attribute);
extern "C" u8* camp_func_002bf6d0(u32 group, u32 node_index);
extern "C" u32 battle_func_002c5fa4(u32 kind, u32 selector, u32 flags);
extern "C" u32 ui_func_002bf710(f32 value);

extern "C" u32 ui_func_0025f538(void* context_pointer) {
    using namespace func_25f538;

    u8* const context = static_cast<u8*>(context_pointer);

    const u8 flag = *reinterpret_cast<const u8*>(context + kContextFlagOffset);
    if (flag != 0) {
        return flag;
    }

    const s32 state =
        *reinterpret_cast<const s32*>(context + kContextStateOffset);
    if (state > kStateLimit) {
        return static_cast<u32>(state);
    }

    // 0x0025F560..0x0025F57C: screen-space origin from the +0x12B8 record.
    const u8* const record = context + kContextAnchorOffset;
    const s32 origin_x = ui_func_002bef7c(record);
    const s32 origin_y = shop_func_002bef70(record);

    ui_func_002bf710(
        *reinterpret_cast<const f32*>(context + kContextScaleOffset));

    // 0x0025F58C..0x0025F598: the state word is re-read after the scale call
    // and biased by 0x52 before the resolver lookup.
    const u32 resolved_index =
        *reinterpret_cast<const u32*>(context + kContextStateOffset) +
        kNodeIndexBias;
    const u8* const node = camp_func_002bf6d0(kNodeGroup, resolved_index);

    // 0x0025F59C..0x0025F5EC: first overlay descriptor.  The render base is
    // read before the command helper runs.
    u8* const first_base =
        static_cast<u8*>(smt4::engine::g_RenderRegisterBase);
    const u32 first_value =
        battle_func_002c5fa4(kCommandKind, kCommandFirstSelector, 0);
    (void)store_slot(overlay_node(first_base), first_value);

    // 0x0025F5F0..0x0025F680: four sprite draws.  The node offsets are
    // reloaded for every draw because a helper may rewrite the node record.
    for (u32 sprite : kSpriteIds) {
        const s16 offset_x =
            *reinterpret_cast<const s16*>(node + kNodeXOffset);
        const s16 offset_y =
            *reinterpret_cast<const s16*>(node + kNodeYOffset);
        ui_func_002bf460(
            kDrawKind, kDrawGroup, sprite,
            static_cast<u32>(origin_x) + static_cast<u32>(offset_x),
            static_cast<u32>(origin_y) + static_cast<u32>(offset_y),
            kSpriteAttribute);
    }

    // 0x0025F684..0x0025F6C8: second overlay descriptor; the render-base
    // global is re-read after the draws.
    u8* const second_base =
        static_cast<u8*>(smt4::engine::g_RenderRegisterBase);
    const u32 second_value =
        battle_func_002c5fa4(kCommandKind, kCommandSecondSelector, 0);
    (void)store_slot(overlay_node(second_base), second_value);

    // 0x0025F6CC..0x0025F6D8: tail call with s0 = 1.0f.
    return ui_func_002bf710(kFinalScale);
}

// DECOMP_FUNC(0x003a18b8, 436)
//
// Shop-scene resource bootstrap.  It runs four shared reset/frame helpers,
// loads one named resource into the +0x160 status word, brings up texture
// group 0x2B, then selects a second resource plus one or two sprite ids from
// the scene state byte and the item type.  The first sprite handle is stored
// at +0x15D40; when the selection also carries a second id, a second sprite is
// created, stored at +0x15D44 and handed to the shared continuation 0x00247D64.
//
// Recovered contract (ARM 0x003A18B8..0x003A1A50, literal pool 0x003A1A50):
//   * ABI: r0 = shop object, r1-r3 are not read.  The prologue at 0x003A18B8
//     saves {r4,r5,r6,lr}; both exits restore exactly those four registers
//     (0x003A1A4C `pop {r4,r5,r6,pc}`, 0x003A19B0 `pop {r4,r5,r6,lr}`), so SP
//     and r7-r11 are unchanged and there is no stack frame or stack argument.
//   * 0x003A18C0..0x003A18D4: four argument-less helpers, in this order
//     0x00289B4C, 0x00289AE8, 0x0028DC54, 0x0028D974.  Their prologues
//     overwrite r0 before reading it, so the incoming r0-r3 values are dead.
//   * 0x003A18D0..0x003A18DC: 0x00297704(name = 0x004076B0, out = object +
//     0x160, flags = 0).  That helper rewrites r3 to 0 internally, so the
//     caller's dead r3 is not part of the contract; its return value is
//     discarded.
//   * 0x003A18E0..0x003A18F0: 0x002C4E28(0x2B) then 0x002C5AB8(0x2B, 0),
//     both results discarded.
//   * 0x003A18F4..0x003A190C: `state = *(u8*)(object + 0x14)` is read once,
//     after the calls above.  Only 0 and 1 take a selection branch; any other
//     byte jumps straight to the sprite creation with both ids still 0, and in
//     that case `*(u32*)(object + 0x18)` (the item type) is never read.
//   * 0x003A1914..0x003A19D0 (state 0) reads the type word and selects:
//       type 8      -> name 0x004076C0, first id 0x58, second id 0x19
//       type 6 or 7 -> name 0x004076D8, first id 0x8B, second id 0x50
//       type 9      -> name 0x004076F0, first id 0x88, second id 0xA2
//       otherwise   -> name 0x004076F0, first id 0x5A, no second id
//   * 0x003A19D4..0x003A1A48 (state 1) reads the type word and selects:
//       type 9      -> name 0x00407708, first id 0x59, second id 0x1A
//       type 5      -> name 0x00407720, first id 0x8B, second id 0x50
//       type 10     -> name 0x00407720, first id 0x89, second id 0xA3
//       otherwise   -> name 0x00407720, first id 0x5B, no second id
//     The type is compared with 32-bit equality only; 0x4076F0 and 0x407720
//     are genuinely shared by more than one selector.  Every selection stores
//     its name into `object + 0x164` through 0x00297704 and discards the
//     result.
//   * 0x003A1978..0x003A198C: 0x002FDFB8(first id) creates the first sprite
//     (it is called even when the id is the 0 sentinel of an unmatched state)
//     and its r0 is stored into the 32-bit slot at object + 0x15D40.
//   * 0x003A1990..0x003A199C: only when the second id is non-zero,
//     0x002860B4(second id, 0, 0) creates the second sprite, its r0 is stored
//     into object + 0x15D44, and 0x003A19B8 tail-branches to 0x00247D64 with
//     (handle, 0, 0), forwarding that helper's r0 to our caller.  Otherwise
//     the first handle is returned.
//   * No indirect calls occur in this span.
namespace shop_3a18b8 {

// Shop-object fields (offsets from the r0/`object` argument).
constexpr u32 kStateOffset = 0x14;           // `ldrb r0,[r4,#0x14]` (0x003A18F4)
constexpr u32 kTypeOffset = 0x18;            // `ldr r0,[r4,#0x18]` (0x003A1914/19D4)
constexpr u32 kPrimaryStatusOffset = 0x160;  // `add r1,r4,#0x160` (0x003A18D8)
constexpr u32 kSecondaryStatusOffset = 0x164; // `add r1,r4,#0x164` (0x003A1940..1A44)
constexpr u32 kPrimarySpriteOffset = 0x15D40; // literal 0x00015D40 (0x003A1A60)
constexpr u32 kSecondarySpriteOffset = 0x15D44; // `add r4,r4,#0x15c00`+0x144

// Named-resource pointers (literal pool 0x003A1A50..0x003A1A68).
constexpr u32 kPrimaryName = 0x004076B0u;    // 0x003A1A50
constexpr u32 kState0Type8Name = 0x004076C0u;  // 0x003A1A58
constexpr u32 kState0Type67Name = 0x004076D8u; // 0x003A1A5C
constexpr u32 kState0DefaultName = 0x004076F0u; // 0x003A1A54 (type 9 and default)
constexpr u32 kState1Type9Name = 0x00407708u;  // 0x003A1A68
constexpr u32 kState1DefaultName = 0x00407720u; // 0x003A1A64 (type 5, 10, default)

// Texture group passed to both texture helpers (`mov r0,#0x2b`).
constexpr u32 kTextureGroup = 0x2B;

}  // namespace shop_3a18b8

// 0x00297704 loads a named resource: (name, out_status, flags); it ignores its
// fourth register argument, which is why only three are declared here.
extern "C" u32 script_vm_func_00297704(
    const char* name, u32* out_status, u32 flags);
extern "C" void CommonBg_func_00289b4c();
extern "C" void script_vm_func_00289ae8();
extern "C" void camp_func_0028dc54();
extern "C" void ButtonHelp_Init();
extern "C" void* AsdTMTexTable_func_002c4e28(u32 group_id);
extern "C" void engine_func_002c5ab8(u32 arg0, u32 arg1);
extern "C" void* Npc2d_func_002fdfb8(u32 row_index);
extern "C" void* Npc2d_func_002860b4(u32 id, u32 arg1, s32 pose);
// 0x00247D64 is reconstructed as a void function elsewhere; the original
// tail-branches to it here, so its r0 is what our caller observes.
extern "C" u32 engine_func_00247d64(u32 handle, s32 duration, s32 reverse_flag);

namespace {

// `str r0,[self + offset]` -- the sprite factories return pointers that the
// shop object keeps as 32-bit handle words.
void StoreHandle(u8* self, u32 offset, const void* handle) {
    *reinterpret_cast<u32*>(self + offset) =
        reinterpret_cast<u32>(handle);
}

const char* NameAt(u32 address) {
    return reinterpret_cast<const char*>(address);
}

}  // namespace

extern "C" u32 shop_func_003a18b8(void* object) {
    u8* const self = static_cast<u8*>(object);

    // 0x003A18C0..0x003A18DC: shared helpers and the primary resource load.
    CommonBg_func_00289b4c();
    script_vm_func_00289ae8();
    camp_func_0028dc54();
    ButtonHelp_Init();
    (void)script_vm_func_00297704(
        NameAt(shop_3a18b8::kPrimaryName),
        reinterpret_cast<u32*>(self + shop_3a18b8::kPrimaryStatusOffset), 0);

    // 0x003A18E0..0x003A18F0: texture group 0x2B.
    (void)AsdTMTexTable_func_002c4e28(shop_3a18b8::kTextureGroup);
    engine_func_002c5ab8(shop_3a18b8::kTextureGroup, 0);

    // 0x003A18F4..0x003A190C: state gate; both ids start at zero.
    const u8 state = self[shop_3a18b8::kStateOffset];
    u32 first_id = 0;
    u32 second_id = 0;

    if (state == 0) {
        const u32 type = *reinterpret_cast<const u32*>(
            self + shop_3a18b8::kTypeOffset);
        const char* name;
        switch (type) {
        case 8:
            name = NameAt(shop_3a18b8::kState0Type8Name);
            first_id = 0x58;
            second_id = 0x19;
            break;
        case 6:
        case 7:
            name = NameAt(shop_3a18b8::kState0Type67Name);
            first_id = 0x8B;
            second_id = 0x50;
            break;
        case 9:
            name = NameAt(shop_3a18b8::kState0DefaultName);
            first_id = 0x88;
            second_id = 0xA2;
            break;
        default:
            name = NameAt(shop_3a18b8::kState0DefaultName);
            first_id = 0x5A;
            break;
        }
        // 0x003A1974: secondary resource load into object+0x164.
        (void)script_vm_func_00297704(
            name,
            reinterpret_cast<u32*>(
                self + shop_3a18b8::kSecondaryStatusOffset), 0);
    } else if (state == 1) {
        const u32 type = *reinterpret_cast<const u32*>(
            self + shop_3a18b8::kTypeOffset);
        const char* name;
        switch (type) {
        case 9:
            name = NameAt(shop_3a18b8::kState1Type9Name);
            first_id = 0x59;
            second_id = 0x1A;
            break;
        case 5:
            name = NameAt(shop_3a18b8::kState1DefaultName);
            first_id = 0x8B;
            second_id = 0x50;
            break;
        case 10:
            name = NameAt(shop_3a18b8::kState1DefaultName);
            first_id = 0x89;
            second_id = 0xA3;
            break;
        default:
            name = NameAt(shop_3a18b8::kState1DefaultName);
            first_id = 0x5B;
            break;
        }
        (void)script_vm_func_00297704(
            name,
            reinterpret_cast<u32*>(
                self + shop_3a18b8::kSecondaryStatusOffset), 0);
    }

    // 0x003A1978..0x003A1988: first sprite, handle stored at +0x15D40 (the
    // address is `0x00015D40 + object` because r1 holds that literal).
    const void* const first_handle = Npc2d_func_002fdfb8(first_id);
    StoreHandle(self, shop_3a18b8::kPrimarySpriteOffset, first_handle);

    if (second_id == 0) {
        return reinterpret_cast<u32>(first_handle);  // 0x003A1A4C
    }

    // 0x003A1990..0x003A19B8: second sprite, handle stored at +0x15D44, then
    // the tail branch to 0x00247D64 with (handle, 0, 0).
    const void* const second_handle =
        Npc2d_func_002860b4(second_id, 0, 0);
    StoreHandle(self, shop_3a18b8::kSecondarySpriteOffset, second_handle);
    return engine_func_00247d64(
        reinterpret_cast<u32>(second_handle), 0, 0);
}

// DECOMP_FUNC(0x00150654, 440)
//
// Recovered contract (ARM 0x00150654..0x001507F7 = 105 instructions; the five
// words at 0x001507F8..0x0015080B are the literal pool):
//
//   * ABI: r0 = scene, r1 = unit, r2 = draw-group record, r3 = item index.  The
//     prologue saves {r4-r8, sb, sl, fp, ip, lr} and the epilogue restores the
//     same ten registers, so r4-r11 survive and SP is unchanged.  There are no
//     stack arguments and no local frame.
//   * `movs r7, r2; beq` is the only argument guard: a null draw group returns
//     immediately with r0 still holding `scene`.  No other pointer is checked.
//   * g_GpuCommandCursor (0x004652A0) receives a 0x18-byte record:
//       [0]    0x80000006 (position tag)
//       [1]    0x804F02C0 (shared second header word, cf. 0x00153A58)
//       [2..5] the three words at draw_group+0x20/+0x24/+0x28, re-ordered by
//              0x002A1B98 into {0, src[2], src[1], src[0]}.
//     The global is reloaded after the helper returns and then advanced by
//     0x18, so a helper that rewrites the global is observed.
//   * The unit's type-info chain is resolved against 0x00472288: the vtable
//     slot at +0x08 returns the first type-info node and the walk follows the
//     node's first word until it equals 0x00472288 (the unit pointer survives
//     in r6) or reaches null (r6 = 0).  This is the AsdTypeMatch idiom used by
//     the engine's other component lookups.
//   * `[scene+0x08]` is the scene context.  When `[context+0x1C]` (the unit
//     last bound there by 0x00153D64 / 0x00153E50) is not the incoming unit,
//     the routine binds it: 0x00153E50(context, component) when the type match
//     succeeded, otherwise 0x00153D64(context, unit).
//   * Draw-group layout used here: `[draw_group+0x30]` is a relative offset
//     from that word to an array of entry slots inside the group and
//     `[draw_group+0x2C]` is the slot count.  A zero offset resolves to address
//     0 (a latent low read, not an empty-table fallback) and the end pointer is
//     a raw 32-bit `+ count*4` add, so an overflowing count wraps; equality
//     alone terminates the loop.
//   * Each entry slot holds another relative offset to a draw entry:
//       entry+0x00  matrix count consumed by 0x00153A58
//       entry+0x04  relative offset to the matrix index array (0x00153A58)
//       entry+0x08  entry type (0x00153A58)
//       entry+0x10  relative offset to a table of item slots, indexed by r3
//     The slot word and the entry are re-read for every use, so a callee that
//     rewrites the slot changes the tail lookup.
//   * When the type match succeeded and `entry[0] != 0`, the draw entry is
//     handed to 0x00153A58(scene, component, entry, count).  Otherwise the
//     routine emits the single-matrix variant itself (exactly the count == 1
//     form of 0x00153A58): it clears bits 1 and 2 of `[render_state+0x14]`
//     (render_state = [context+0x08]) and appends
//       header {0x80000019, 0x000F02C0},
//       0x002A1AC8(cursor+8, unit+0x8C, 0x00BF02C1)  (3x4 matrix plus tag),
//     advancing the cursor by 0x40 (0x3C used, one word reserved).
//   * The common tail resolves the item slot at `entry+0x10 + offset`, indexed
//     by the caller's r3 word, and submits
//     0x00153C74([scene+0x08], relative item pointer).
//   * Residual r0 (the only caller, 0x00148748, discards it): `scene` on the
//     null-group exit, the slot count on the empty-table exit, and the last
//     0x00153C74 result otherwise.  The reconstruction returns those values so
//     register-level differential tests stay exact.

// Direct call declarations.  Addresses follow config/functions.csv.
extern "C" void func_002a1b98(void* destination, const void* source);
extern "C" void func_002a1ac8(void* destination, const void* source, u32 tag);
extern "C" void func_00153a58(void* scene, void* unit, void* draw_entry,
                              u32 matrix_count);
extern "C" void engine_func_00153d64(void* context, void* unit);
extern "C" void engine_func_00153e50(void* context, void* component);
extern "C" u32 ui_func_00153c74(void* render_context, void* item);

namespace func_150654 {

using TypeInfoQuery = void* (*)(void*);

// 0x00472288 is the type-info identity accepted by the draw path.
constexpr u32 kComponentTypeInfo = 0x00472288;

// Scene -> context -> render-state chain.
constexpr u32 kContextSlotOffset = 0x08;
constexpr u32 kContextRenderStateOffset = 0x08;
constexpr u32 kContextUnitOffset = 0x1C;
constexpr u32 kRenderStateOffset = 0x14;
constexpr u32 kRenderStateWord = kRenderStateOffset / 4;
constexpr u32 kRenderStateMask = 0x06;

// Draw-group record (`arg2`).
constexpr u32 kGroupPositionOffset = 0x20;
constexpr u32 kGroupEntryCountOffset = 0x2C;
constexpr u32 kGroupEntryTableOffset = 0x30;

// Draw entry (`entry`).
constexpr u32 kDrawEntryItemTableOffset = 0x10;

// Command records.
constexpr u32 kPositionTag = 0x80000006;
constexpr u32 kPositionMarker = 0x804F02C0;
constexpr u32 kPositionRecordSize = 0x18;
constexpr u32 kSingleMatrixTag = 0x80000019;
constexpr u32 kSingleMatrixMarker = 0x000F02C0;
constexpr u32 kSingleMatrixDataTag = 0x00BF02C1;
constexpr u32 kSingleMatrixRecordSize = 0x40;

// Unit-side 3x4 source matrix for the single-matrix variant.
constexpr u32 kUnitMatrixOffset = 0x8C;

// The original dereferences the relative tables without a null guard: a zero
// relative offset falls back to the low addresses instead of an empty table.
// Those loads go through this opaque helper so the compiler keeps the fallback
// instead of folding it away as undefined behaviour.
__attribute__((noinline)) u32 LoadUntabled(u32 address) {
    return *reinterpret_cast<const u32*>(address);
}

// `add rN, base, offset` for one relative table: zero resolves to address 0.
inline u32 Relocate(u32 field_address, u32 offset) {
    return offset != 0 ? field_address + offset : 0u;
}

inline u32 Load(u32 address) {
    return *reinterpret_cast<const u32*>(address);
}

}  // namespace func_150654

extern "C" u32 func_00150654(void* scene_pointer, void* unit_pointer,
                             void* draw_group_pointer, u32 item_index) {
    using namespace func_150654;

    const u32 scene = reinterpret_cast<u32>(scene_pointer);
    const u32 unit = reinterpret_cast<u32>(unit_pointer);
    const u32 draw_group = reinterpret_cast<u32>(draw_group_pointer);

    // 0x15065C..0x150668: the only argument check in the routine.
    if (draw_group == 0) {
        return scene;
    }

    // 0x15066C..0x15069C: position record.  The cursor is reloaded from the
    // global after the copy helper returns.
    u32* const position = g_GpuCommandCursor;
    position[0] = kPositionTag;
    position[1] = kPositionMarker;
    func_002a1b98(
        position + 2,
        reinterpret_cast<const void*>(draw_group + kGroupPositionOffset));
    g_GpuCommandCursor = reinterpret_cast<u32*>(
        reinterpret_cast<u32>(g_GpuCommandCursor) + kPositionRecordSize);

    // 0x1506A0..0x1506CC: resolve the unit's type-info chain against
    // 0x00472288.  A null unit, or a chain that ends in null, leaves no
    // component to bind.
    u32 component = 0;
    if (unit != 0) {
        void** const vtable = *reinterpret_cast<void***>(unit_pointer);
        u32 current = reinterpret_cast<u32>(
            reinterpret_cast<TypeInfoQuery>(vtable[2])(unit_pointer));
        while (current != kComponentTypeInfo) {
            current = LoadUntabled(current);
            if (current == 0) {
                break;
            }
        }
        component = current != 0 ? unit : 0;
    }

    // 0x1506CC..0x1506FC: bind the unit into the scene context when it is not
    // the unit currently recorded there.
    const u32 context = Load(scene + kContextSlotOffset);
    if (Load(context + kContextUnitOffset) != unit) {
        if (component != 0) {
            engine_func_00153e50(reinterpret_cast<void*>(context),
                                 reinterpret_cast<void*>(component));
        } else {
            engine_func_00153d64(reinterpret_cast<void*>(context),
                                 reinterpret_cast<void*>(unit));
        }
    }

    // 0x150700..0x150720: draw-entry slot table of the group.
    const u32 table_field = draw_group + kGroupEntryTableOffset;
    const u32 table = Relocate(table_field, Load(table_field));
    const u32 slot_count = Load(draw_group + kGroupEntryCountOffset);
    const u32 table_end = table + (slot_count << 2);
    if (table == table_end) {
        return slot_count;
    }

    u32 result = 0;
    u32 slot = table;
    do {
        // 0x150724..0x15073C
        const u32 entry = Relocate(slot, LoadUntabled(slot));
        const u32 matrix_count = LoadUntabled(entry);

        if (component != 0 && matrix_count != 0) {
            // 0x150744..0x150768: the entry pointer is recomputed from a
            // second read of the slot word immediately before the call.
            func_00153a58(
                reinterpret_cast<void*>(scene),
                reinterpret_cast<void*>(component),
                reinterpret_cast<void*>(Relocate(slot, LoadUntabled(slot))),
                matrix_count);
        } else {
            // 0x15076C..0x1507A8: single-matrix variant.
            u32* const render_state = reinterpret_cast<u32*>(
                Load(Load(scene + kContextSlotOffset) +
                     kContextRenderStateOffset));
            const u32 state = render_state[kRenderStateWord];
            render_state[kRenderStateWord] = state & ~kRenderStateMask;

            u32* const header = g_GpuCommandCursor;
            header[0] = kSingleMatrixTag;
            header[1] = kSingleMatrixMarker;
            func_002a1ac8(
                header + 2,
                reinterpret_cast<const void*>(unit + kUnitMatrixOffset),
                kSingleMatrixDataTag);
            g_GpuCommandCursor = reinterpret_cast<u32*>(
                reinterpret_cast<u32>(g_GpuCommandCursor) +
                kSingleMatrixRecordSize);
        }

        // 0x1507AC..0x1507E4: item-slot lookup and submission.
        const u32 item_table_field =
            Relocate(slot, LoadUntabled(slot)) + kDrawEntryItemTableOffset;
        const u32 item_table =
            Relocate(item_table_field, LoadUntabled(item_table_field));
        const u32 item_slot = item_table + (item_index << 2);
        const u32 item = Relocate(item_slot, LoadUntabled(item_slot));
        result = ui_func_00153c74(
            reinterpret_cast<void*>(Load(scene + kContextSlotOffset)),
            reinterpret_cast<void*>(item));

        slot += 4;
    } while (slot != table_end);

    return result;
}

// DECOMP_FUNC(0x002f2e54, 440)
//
// Recovered contract (ARM 0x002F2E54..0x002F2FFB = 106 instructions; the four
// literal words at 0x002F2FFC..0x002F300B are 0x004724CC, 0x0044EA00, 0.0f and
// 1.0f):
//
//   * ABI: r0 = x, r1 = y, r2 = width, r3 = height, [sp+0] = packed word A,
//     [sp+4] = packed word B.  The prologue saves {r4-r8, sb, sl, lr} and
//     vpush {d8, d9} (s16-s19); the epilogue restores exactly those, so r4-r11
//     and d8-d15 survive and SP is unchanged.  There is no local frame; the
//     two stack arguments are read from the caller's frame at entry SP
//     (`add r2, sp, #0x30; ldm r2, {r5, r6}`).
//   * Before any helper runs the routine reads `*0x0044EA00` (the render-
//     register base, captured for the push) and the two floats at 0x004724CC /
//     0x004724D0 (a runtime-written bias pair; 0x002E70B0 stores s0/s1 there).
//     x and y are converted to single precision, the matching bias is added,
//     and the result is truncated back to a signed integer (vcvt.f32.s32,
//     vadd.f32, vcvt.s32.f32).  Those two integers are then widened to float
//     again for every draw call.
//   * `ui_func_002c5f7c(1, 1)` builds the viewport command word.  The render
//     stack node is at captured_base + 0x124C: `previous = slots[count]`,
//     `count += 1`, `slots[count] = pushed`.  When the node's byte at +0x18 is
//     non-zero or `previous != pushed`, the function pointer at +0x1C is
//     invoked with the new value in r0 and the dirty byte is cleared to zero.
//   * `ui_func_002c1d3c(*0x0044EA00, 0)` selects render mode 0; the global is
//     re-read here, so a callback that rewrites it is observed.
//   * The two packed words are handled independently, B first then A.  For
//     each: if the word's top byte (bits 24..31) is non-zero, the word is
//     byte-swapped (equivalent to `__builtin_bswap32`, the original builds the
//     same permutation with `lsl`/`lsr`/`orr`), placed in r0..r3, and drawn:
//       - B -> ui_func_002c0b1c(swapped x4, s0 = x_f, s1 = y_f,
//                               s2 = width_f, s3 = height_f, s4 = 0.0f);
//       - A -> ui_func_002100f8(swapped x4, the same s0..s3,
//                               s4 = 0.0f, s5 = 1.0f).
//     A zero top byte skips that draw entirely; nothing else about the word is
//     tested.
//   * Pop from the render stack at a freshly re-read `*0x0044EA00 + 0x124C`:
//     `previous = slots[count]`, `count -= 1`, `new_top = slots[count - 1]`
//     (flat and unchecked, exactly like the ARM).  The same dirty/difference
//     rule applies; the callback result, or `new_top` when no callback ran, is
//     left in r0 and returned.  The only other caller-visible residue is that
//     return value; the original's callers use it as a u32.
namespace func_2f2e54 {

// Render-register block at 0x0044EA00; the stack node starts at +0x124C.
constexpr u32 kRenderStackOffset = 0x124C;

// Runtime float-pair at 0x004724CC written by 0x002E70B0 (`vstmia r0, {s0,s1}`).
constexpr u32 kBiasAddress = 0x004724CC;

// `mov r0, #1` / `mov r1, #1` before the 0x002C5F7C call, and the `mov r1, #0`
// before the 0x002C1D3C call.
constexpr u32 kPushKind = 1;
constexpr u32 kPushEnabled = 1;
constexpr u32 kRenderMode = 0;

// Literal pool 0x002F3004 / 0x002F3008.
constexpr f32 kZero = 0.0f;  // 0x00000000
constexpr f32 kOne = 1.0f;   // 0x3F800000

// Stack node layout (offsets inside the node at render_base + 0x124C):
//   +0x00 count
//   +0x04 unused
//   +0x08 slots[0] .. slots[3]
//   +0x18 dirty byte (the low byte of the word at +0x18)
//   +0x1C flush callback
// The original addresses the slots as a flat word array (`node + 8 + count*4`)
// and has no bounds check.  At count == 3 the push store lands on the dirty
// word, so the dirty byte read by the same push observes the low byte of the
// pushed value.  The reconstruction must keep that order, therefore it also
// addresses the node as flat words instead of a bounded struct array.
constexpr u32 kNodeCountOffset = 0x00;
constexpr u32 kNodeSlotOffset = 0x08;
constexpr u32 kNodeDirtyOffset = 0x18;
constexpr u32 kNodeFlushOffset = 0x1C;

struct RenderStackNode {  // layout documentation only
    u32 count;      // +0x00
    u32 pad_004;    // +0x04
    u32 slots[4];   // +0x08..+0x17
    u8 dirty;       // +0x18
    u8 pad_019[3];
    u32 flush_cb;   // +0x1C, `blx r1` with the new value in r0
};

static_assert(offsetof(RenderStackNode, count) == kNodeCountOffset);
static_assert(offsetof(RenderStackNode, slots) == kNodeSlotOffset);
static_assert(offsetof(RenderStackNode, dirty) == kNodeDirtyOffset);
static_assert(offsetof(RenderStackNode, flush_cb) == kNodeFlushOffset);

// `blx r1` with no null check: the original requires a non-null callback.
using FlushCallback = u32 (*)(u32 value);

// Flat word view of the node so the unbounded slot indexes match the ARM.
inline u32* node_words(void* base) {
    return reinterpret_cast<u32*>(
        static_cast<u8*>(base) + kRenderStackOffset);
}

inline u8* node_dirty(u32* words) {
    return reinterpret_cast<u8*>(words) + kNodeDirtyOffset;
}

// One biased int -> float -> int conversion (0x2F2E74..0x2F2EA0).
inline s32 biased_coordinate(s32 value, f32 bias) {
    return static_cast<s32>(static_cast<f32>(value) + bias);
}

}  // namespace func_2f2e54

namespace smt4::engine {
extern void* g_RenderRegisterBase;  // 0x0044EA00
}

// 0x002C5F7C: builds the render-stack command word for (1, 1).
extern "C" u32 ui_func_002c5f7c(u32 kind, u32 enabled);

// 0x002C1D3C: selects the render mode on the render-register block.
extern "C" void ui_func_002c1d3c(void* base, u32 mode);

// 0x002C0B1C: submits one four-vertex element.  r0..r3 carry the colour word
// (identical in all four here); s0..s4 carry x, y, width, height and 0.0f.
extern "C" void ui_func_002c0b1c(u32 color0, u32 color1, u32 color2,
                                 u32 color3, f32 x, f32 y, f32 width,
                                 f32 height, f32 depth);

// 0x002100F8: submits four sub-elements.  r0..r3 carry the colour word; s0..s5
// carry x, y, width, height and the two pass-through floats 0.0f and 1.0f.
extern "C" void ui_func_002100f8(u32 color0, u32 color1, u32 color2,
                                 u32 color3, f32 x, f32 y, f32 width,
                                 f32 height, f32 depth, f32 extra);

extern "C" u32 ui_func_002f2e54(s32 x, s32 y, s32 width, s32 height,
                                u32 packed_a, u32 packed_b) {
    using namespace func_2f2e54;

    // 0x2F2E84/0x2F2E90..0x2F2EA0: the render base and the bias pair are read
    // before the first helper runs, and the biased coordinates are computed
    // before that call as well.
    void* const push_base = smt4::engine::g_RenderRegisterBase;
    const f32 bias_x = *reinterpret_cast<const f32*>(kBiasAddress);
    const f32 bias_y = *reinterpret_cast<const f32*>(kBiasAddress + 4);
    const s32 biased_x = biased_coordinate(x, bias_x);
    const s32 biased_y = biased_coordinate(y, bias_y);

    // 0x2F2E78: the original copies the caller's two stack words into r5/r6
    // before any helper runs.  The barrier keeps those loads here; a callee may
    // not legally alias the caller's argument slots, so the compiler would
    // otherwise defer the loads to their first use after the helper calls.
    u32 captured_a = packed_a;
    u32 captured_b = packed_b;
    asm volatile("" : "+r"(captured_a), "+r"(captured_b));

    // 0x2F2EA4..0x2F2EE8: push onto the captured node.  The dirty byte is
    // loaded after the slot store, exactly like `ldrb r2, [r4, #0x18]` follows
    // `str r0, [r3, #8]`; at count == 3 the store rewrites that byte.
    const u32 pushed = ui_func_002c5f7c(kPushKind, kPushEnabled);
    u32* const push_node = node_words(push_base);
    const u32 push_count = push_node[kNodeCountOffset / 4];
    const u32 push_previous =
        push_node[kNodeSlotOffset / 4 + push_count];
    push_node[kNodeCountOffset / 4] = push_count + 1;
    push_node[kNodeSlotOffset / 4 + push_count + 1] = pushed;
    if (*node_dirty(push_node) != 0 || push_previous != pushed) {
        reinterpret_cast<FlushCallback>(
            push_node[kNodeFlushOffset / 4])(pushed);
        *node_dirty(push_node) = 0;
    }

    // 0x2F2EEC..0x2F2EF4: render-mode selection on the re-read global.
    ui_func_002c1d3c(smt4::engine::g_RenderRegisterBase, kRenderMode);

    // The values forwarded as s0..s3 by both draw calls.
    const f32 draw_x = static_cast<f32>(biased_x);
    const f32 draw_y = static_cast<f32>(biased_y);
    const f32 draw_width = static_cast<f32>(width);
    const f32 draw_height = static_cast<f32>(height);

    // 0x2F2EF8..0x2F2F50: packed word B (the second stack argument) drives the
    // first draw.
    if ((captured_b >> 24) != 0) {
        const u32 swapped = __builtin_bswap32(captured_b);
        ui_func_002c0b1c(swapped, swapped, swapped, swapped,
                         draw_x, draw_y, draw_width, draw_height, kZero);
    }

    // 0x2F2F54..0x2F2FAC: packed word A (the first stack argument) drives the
    // second draw, with s5 = 1.0f as an extra pass-through value.
    if ((captured_a >> 24) != 0) {
        const u32 swapped = __builtin_bswap32(captured_a);
        ui_func_002100f8(swapped, swapped, swapped, swapped,
                         draw_x, draw_y, draw_width, draw_height, kZero, kOne);
    }

    // 0x2F2FB0..0x2F2FF8: pop from the re-read render base and return the new
    // top, or the flush callback result when it ran.
    u32* const pop_node = node_words(smt4::engine::g_RenderRegisterBase);
    const u32 pop_count = pop_node[kNodeCountOffset / 4];
    const u32 pop_previous =
        pop_node[kNodeSlotOffset / 4 + pop_count];
    pop_node[kNodeCountOffset / 4] = pop_count - 1;
    const u32 new_top = pop_node[kNodeSlotOffset / 4 + pop_count - 1];
    if (*node_dirty(pop_node) != 0 || pop_previous != new_top) {
        const u32 result =
            reinterpret_cast<FlushCallback>(pop_node[kNodeFlushOffset / 4])(
                new_top);
        *node_dirty(pop_node) = 0;
        return result;
    }
    return new_top;
}

// DECOMP_FUNC(0x003518d0, 440)
//
// Recovered contract (ARM 0x003518D0..0x00351A83 = 109 instructions plus the
// literal word at 0x00351A84 = 0x0044D158; 0x00351A88 starts the next body):
//
//   * `this` arrives in r0; r1..r3 are never read.  The prologue saves
//     {r4-r7, lr} and reserves 0x14 bytes of stack for the seven-argument call
//     at 0x00351918.  r8-r11 are untouched.  Every exit leaves r0 = 0.
//   * [this+0x14] is the lifetime gate: when it is zero the routine returns
//     immediately (0x003518E4 -> 0x00351A7C) without touching anything else.
//   * Otherwise it stores the byte [this+0x10] = 1, resets the sync block at
//     [this+0x20] with 0x002C4244 (AsdSync_Reset), reloads the key/handle from
//     [this+0x28] and issues the process-wide-key trampoline
//     0x002C42FC(&out, &key_copy, 1, 0, -1, -1, key).  The project's record in
//     src/engine/asd_file.cpp names 0x002C42FC AsdKernel_WaitProcessWideKey
//     (out, key, value, address, timeout_lo, timeout_hi); every game-side call
//     site also pushes the key/handle value as a seventh stack word, which the
//     trampoline itself never reads.  A negative Result calls
//     0x002C5468(result) (AsdKernel_AbortOnFailure, 0x00351920); the out word
//     left on the stack is dead.
//   * It stores the byte [this+0x2C] = 1 and calls 0x002C41E8([this+0x28]),
//     the flag-guarded one-shot key wait on that same block.  The kernel handle
//     at [this+0x28] is then reloaded; when non-zero it is closed with
//     `svc #0x23` (svcCloseHandle, 0x00351944) and the slot is zeroed.
//   * The global pair at 0x0044D158 is torn down:
//       0x002C4160([0x0044D15C]);
//       if ([0x0044D15C] != 0) { 0x002C4160(same); 0x002B2520(same); }
//       [0x0044D15C] = 0; 0x002C4360([0x0044D158]); [0x0044D158] = 0;
//     The object handed to the second 0x002C4160 and to 0x002B2520 is the word
//     reloaded after the first call, so a callee that rewrites the global
//     changes the delete target.  0x002B2520 is the free-if-non-null wrapper
//     around 0x002C4360 (AsdMem_Free), and this release/delete pair is the same
//     idiom used by the sibling teardown routines (e.g. 0x0034E3D8, 0x003C81B8).
//   * [this+0x08] = -1, then 0x0035074C(this) runs the owner-specific reset.
//   * Three cleanup passes, each driven by a signed count that is reloaded
//     after every iteration, so a callback that rewrites the count changes the
//     bound:
//       - [this+0x2E8] words at [this+0x2EC + 4*i] are forwarded to vtable
//         slot +0x04 of the object at [this+0x1B8] as
//         (object, [this+0x14], element); the object and owner words are
//         reloaded per iteration.  Each element is then zeroed.
//       - [this+0x484] words at [this+0x488 + 4*i] go to the same object's
//         vtable slot +0x0C with the same three arguments, then are zeroed.
//       - [this+0x1C4] records of 0x18 bytes start at [this+0x1D8]; a non-null
//         first word is forwarded as (owner, element) through vtable slot
//         +0x04 of the object at [this+0x14], then zeroed.
//   * Finally 0x0034F260([this+0x158]) releases that container and the words
//     [this+0x14], [this+0x18], [this+0x1B8], [this+0x1BC] and [this+0x1C0]
//     are zeroed.  The three cleanup counts are left as they are.
//   * Callers 0x0032BDC0 and 0x00351B34 pass `this` in r0 and ignore the
//     result.  0x00351B34 is the delete-style sibling.
namespace engine_3518d0 {

constexpr u32 kShutdownByteOffset = 0x10;    // u8  set to 1 on the teardown path
constexpr u32 kOwnerOffset = 0x14;            // u32 owner object (gate + callbacks)
constexpr u32 kCleared18Offset = 0x18;        // u32 zeroed at the end
constexpr u32 kState08Offset = 0x08;          // u32 written 0xFFFFFFFF
constexpr u32 kLockStateOffset = 0x20;        // opaque lock state (0x2C4244)
constexpr u32 kLockHandleOffset = 0x28;       // u32 kernel handle
constexpr u32 kLockFlagOffset = 0x2C;         // u8  set to 1 before 0x2C41E8
constexpr u32 kContainer158Offset = 0x158;    // container released by 0x34F260
constexpr u32 kSlotObjectOffset = 0x1B8;      // object driving the slot passes
constexpr u32 kCleared1BCOffset = 0x1BC;      // u32 zeroed at the end
constexpr u32 kCleared1C0Offset = 0x1C0;      // u32 zeroed at the end
constexpr u32 kRecordCountOffset = 0x1C4;     // s32 count of 0x18-byte records
constexpr u32 kRecordBaseOffset = 0x1D8;      // first record word
constexpr u32 kRecordStride = 0x18;           // bytes per record
constexpr u32 kElementCountAOffset = 0x2E8;   // s32 count, vtable slot +0x04
constexpr u32 kElementBaseAOffset = 0x2EC;    // u32 elements, stride 4
constexpr u32 kElementCountBOffset = 0x484;   // s32 count, vtable slot +0x0C
constexpr u32 kElementBaseBOffset = 0x488;    // u32 elements, stride 4

constexpr u32 kSdkGlobalAddress = 0x0044D158; // {object +0x00, object +0x04}
constexpr u32 kNoOperation = 0xFFFFFFFF;      // `mvn r0,#0` stack argument
constexpr u32 kWaitCount = 1;                 // r2 of the 0x2C42FC call
constexpr u32 kWaitAll = 0;                   // r3 of the 0x2C42FC call
constexpr u32 kSlotNotifyIndex = 1;           // vtable +0x04
constexpr u32 kReleaseNotifyIndex = 3;        // vtable +0x0C

// Callback signatures.  Loop A/B pass the vtable object, the owner word and the
// element; loop C passes only the owner word and the element.
using SlotNotify = void (*)(void* object, u32 owner, u32 element);
using RecordNotify = void (*)(void* owner, u32 element);

// Typed access into the caller-supplied object.  Dynamic arrays are addressed
// from their recovered base offsets because their lengths live in the object.
template <typename T>
inline T& field(void* object, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset);
}

inline void** vtable_of(void* object) {
    return *reinterpret_cast<void***>(object);
}

// 0x00351944: the original forks `svc #0x23` directly (no BL, nothing is
// returned); the kernel closes the handle.  Keep the same register binding and
// the memory clobber so the surrounding stores cannot move across the syscall.
inline void svc_close_handle(u32 handle) {
#if defined(__arm__)
    register u32 r0 __asm__("r0") = handle;
    __asm__ volatile("svc #0x23" : "+r"(r0) : : "r1", "r2", "r3", "memory");
#else
    (void)_cfg_svc(0x23u, handle);
#endif
}

}  // namespace engine_3518d0

// Direct call targets.  The file-wide declarations of these symbols are
// parameterless, so their recovered prototypes are bound to the pinned symbol
// names here.
namespace engine_3518d0_calls {

// 0x002C4244: resets the sync/wait block at [this+0x20].  src/nn/mobiclip.cpp
// names the same target AsdSync_Reset.
extern "C" void AsdSync_Reset(void* sync) __asm__("nn_sdk_func_002c4244");

// 0x002C42FC: process-wide-key trampoline.  It executes `svc #0x25`, writes the
// register the kernel leaves in r1 to its first argument and returns the signed
// Result in r0.  src/engine/asd_file.cpp recovers the first six parameters as
// (out, key, value, address, timeout_lo, timeout_hi); the seventh word (the key
// value itself) is pushed by every game-side call site but is not read by the
// trampoline, so it is kept here only to reproduce the exact stack layout.
extern "C" s32 AsdKernel_WaitProcessWideKey(u32* out, u32* key, u32 value,
                                            u32 address, u32 timeout_lo,
                                            u32 timeout_hi, u32 key_copy)
    __asm__("engine_func_002c42fc");

// 0x002C5468: reports a negative Result (fatal/assert path); result dropped.
// src/engine/asd_file.cpp names the same target AsdKernel_AbortOnFailure.
extern "C" void AsdKernel_AbortOnFailure(s32 result)
    __asm__("engine_func_002c5468");

// 0x002C41E8: one-shot, flag-guarded key wait on the block at [this+0x28]; it
// performs the same 0x002C42FC call behind the byte at [block+4] and sets that
// byte.  The name is descriptive because the body is otherwise unidentified.
extern "C" void AsdSync_WaitOnce(void* sync) __asm__("engine_func_002c41e8");

// 0x002C4160: queue-node release used by the shared global-object teardown
// idiom.  It unlinks the node from its list, waits on the fields at +0x08,
// +0x0C and +0x14 and returns the +0x14 word (dropped here).  The same object
// is passed to it twice by every sibling teardown routine.
extern "C" void sdk_object_release(void* object)
    __asm__("script_vm_func_002c4160");

// 0x002B2520: frees the object when it is non-null (tail call to 0x002C4360).
extern "C" void AsdMem_FreeIfNotNull(void* object)
    __asm__("engine_func_002b2520");

// 0x002C4360: heap free (src/engine/asd_file.cpp: AsdMem_Free).
extern "C" void AsdMem_Free(void* object) __asm__("engine_func_002c4360");

// 0x0035074C: owner-level reset; it inspects [this+0x158] and walks the two
// 0x46C slot indices and their [this+0x2EC] element arrays.
extern "C" void owner_reset(void* object) __asm__("func_0035074c");

// 0x0034F260: frees the pointer stored at its argument and clears that word.
extern "C" void container_release(void* container) __asm__("func_0034f260");

}  // namespace engine_3518d0_calls

extern "C" u32 engine_func_003518d0(void* object) {
    using namespace engine_3518d0;
    using namespace engine_3518d0_calls;

    // 0x003518DC: the owner word gates the whole teardown.
    if (field<u32>(object, kOwnerOffset) == 0) {
        return 0;
    }

    field<u8>(object, kShutdownByteOffset) = 1;
    AsdSync_Reset(static_cast<u8*>(object) + kLockStateOffset);

    // 0x003518F8: the key is read after the sync reset.
    const u32 handle = field<u32>(object, kLockHandleOffset);
    u32 handle_copy = handle;
    u32 status_out;
    const s32 status =
        AsdKernel_WaitProcessWideKey(&status_out, &handle_copy, kWaitCount,
                                     kWaitAll, kNoOperation, kNoOperation,
                                     handle);
    if (status < 0) {
        AsdKernel_AbortOnFailure(status);
    }

    field<u8>(object, kLockFlagOffset) = 1;
    AsdSync_WaitOnce(static_cast<u8*>(object) + kLockHandleOffset);

    // 0x00351930: reload; a callee may have replaced the handle.
    const u32 lock_handle = field<u32>(object, kLockHandleOffset);
    if (lock_handle != 0) {
        svc_close_handle(lock_handle);
        field<u32>(object, kLockHandleOffset) = 0;
    }

    // 0x0035194C..0x0035198C: the global SDK object pair.
    sdk_object_release(*reinterpret_cast<void**>(kSdkGlobalAddress + 4));
    void* const held = *reinterpret_cast<void**>(kSdkGlobalAddress + 4);
    if (held != nullptr) {
        sdk_object_release(held);
        AsdMem_FreeIfNotNull(held);
    }
    *reinterpret_cast<u32*>(kSdkGlobalAddress + 4) = 0;
    AsdMem_Free(*reinterpret_cast<void**>(kSdkGlobalAddress));
    *reinterpret_cast<u32*>(kSdkGlobalAddress) = 0;

    field<u32>(object, kState08Offset) = 0xFFFFFFFF;
    owner_reset(object);

    // 0x00351998: word elements notified through vtable slot +0x04.
    s32 index = 0;
    s32 count = field<s32>(object, kElementCountAOffset);
    if (count > 0) {
        do {
            void* const slot_object = field<void*>(object, kSlotObjectOffset);
            const u32 owner = field<u32>(object, kOwnerOffset);
            const u32 element =
                field<u32>(object, kElementBaseAOffset +
                                       static_cast<u32>(index) * 4u);
            const SlotNotify notify = reinterpret_cast<SlotNotify>(
                vtable_of(slot_object)[kSlotNotifyIndex]);
            notify(slot_object, owner, element);
            field<u32>(object, kElementBaseAOffset +
                                   static_cast<u32>(index) * 4u) = 0;
            count = field<s32>(object, kElementCountAOffset);
            ++index;
        } while (count > index);
    }

    // 0x003519D8: word elements notified through vtable slot +0x0C.
    index = 0;
    count = field<s32>(object, kElementCountBOffset);
    if (count > 0) {
        do {
            void* const slot_object = field<void*>(object, kSlotObjectOffset);
            const u32 owner = field<u32>(object, kOwnerOffset);
            const u32 element =
                field<u32>(object, kElementBaseBOffset +
                                       static_cast<u32>(index) * 4u);
            const SlotNotify notify = reinterpret_cast<SlotNotify>(
                vtable_of(slot_object)[kReleaseNotifyIndex]);
            notify(slot_object, owner, element);
            field<u32>(object, kElementBaseBOffset +
                                   static_cast<u32>(index) * 4u) = 0;
            count = field<s32>(object, kElementCountBOffset);
            ++index;
        } while (count > index);
    }

    // 0x00351A18: 0x18-byte records, first word notified through the owner's
    // vtable slot +0x04 when non-null, then zeroed.
    index = 0;
    count = field<s32>(object, kRecordCountOffset);
    if (count > 0) {
        do {
            u8* const record =
                static_cast<u8*>(object) + kRecordBaseOffset +
                static_cast<u32>(index) * kRecordStride;
            const u32 element = *reinterpret_cast<u32*>(record);
            if (element != 0) {
                void* const owner = field<void*>(object, kOwnerOffset);
                const RecordNotify notify = reinterpret_cast<RecordNotify>(
                    vtable_of(owner)[kSlotNotifyIndex]);
                notify(owner, element);
                *reinterpret_cast<u32*>(record) = 0;
            }
            count = field<s32>(object, kRecordCountOffset);
            ++index;
        } while (count > index);
    }

    // 0x00351A60: release the container and drop every retained pointer.
    container_release(static_cast<u8*>(object) + kContainer158Offset);
    field<u32>(object, kOwnerOffset) = 0;
    field<u32>(object, kCleared18Offset) = 0;
    field<u32>(object, kSlotObjectOffset) = 0;
    field<u32>(object, kCleared1BCOffset) = 0;
    field<u32>(object, kCleared1C0Offset) = 0;
    return 0;
}

// DECOMP_FUNC(0x001204a4, 444)
//
// Recovered contract (ARM 0x001204A4..0x00120647 = 106 instructions through
// the `pop {r4-r8, sb, sl, pc}`; 0x0012064C..0x0012065F holds the five-word
// literal pool 0x20000021, 0x48535854, 0x00006040, 0x00001405, 0x40800000):
//
//   u8* engine_func_001204a4(const void* descriptor, void* allocator);
//
//   * `descriptor` arrives in r0 (r5), `allocator` in r1 (r7).  r2 and r3 are
//     never read.  The allocator is a context object; its vtable slot +0x08
//     (index 2) is an allocation routine.  It is reloaded from `[allocator]`
//     at every one of the three call sites, so a callee that rewrites the
//     context or its vtable changes the later calls.
//   * First allocation: (allocator, 0x48, 4) -> r4.  When non-null it is
//     zeroed with AsdMem_Zero(r4, 0x48) (0x002C4B30).  r4 is then filled as
//     the 0x48-byte record described by the constants below and returned.
//   * Second allocation: (allocator, 0x20, 4) -> r6.  When non-null its eight
//     words are zeroed.  r6 is then filled as the 0x20-byte sub-record.  The
//     stores are unconditional, so a null r6 writes through address 0 exactly
//     like the original (the caller's allocator never returns null in the
//     observed code path).
//   * The payload size is `(u32)(4.0f * (f32)size_x * (f32)size_y)` using the
//     VFP single-precision sequence at 0x0012058C..0x001205B8: two
//     vcvt.f32.s32, two vmul.f32 and one vcvt.u32.f32 (saturating).  It is
//     computed unconditionally but only consumed when descriptor+0x18 is
//     non-zero.
//   * descriptor+0x18 == 0: sub-record size = 0 and payload link = 0.
//     Otherwise a third allocation (allocator, payload_size, 0x80) runs; when
//     descriptor+0x10 is non-zero and payload_size is non-zero, exactly
//     payload_size zero bytes are written to it.  Then sub-record size =
//     payload_size and sub-record link = buffer - (sub-record + 0x0C), or 0
//     when the allocation returned null.
//   * Finally record+0x38 = sub-record - (record + 0x38), or 0 for a null
//     sub-record; record+0x3C = (u8)descriptor+0x11; record+0x40 =
//     (u32)descriptor+0x14; return the record pointer.
//
// The only caller found in the image is 0x0010BBAC inside
// engine_func_0010bb08 (AsdList_Init), which builds the 0x1C-byte descriptor
// on its stack and passes the AsdRes context from 0x002C31BC as allocator.
// It stores the returned record at [0x00464AF0 + 0x80] (the AsdModel manager)
// and ignores r2/r3 of this routine.
namespace engine_1204a4 {

// Input descriptor (r0/r5).  Offsets are the fields the body reads; the only
// known caller fills a 0x1C-byte structure.
constexpr u32 kSizeXOffset = 0x00;        // s32, first size factor
constexpr u32 kSizeYOffset = 0x04;        // s32, second size factor
constexpr u32 kValue08Offset = 0x08;      // u32, copied to record+0x30
constexpr u32 kValue0COffset = 0x0C;      // u32, copied to sub-record+0x18
constexpr u32 kZeroPayloadOffset = 0x10;  // u8, zero the payload buffer
constexpr u32 kByte11Offset = 0x11;       // u8, copied to record+0x3C
constexpr u32 kValue14Offset = 0x14;      // u32, copied to record+0x40
constexpr u32 kPayloadFlagOffset = 0x18;  // u8, allocate the payload

// Record returned to the caller (r4), 0x48 bytes.  Bytes +0x41..+0x47 are
// only zeroed by AsdMem_Zero; +0x44 has no explicit store.
constexpr u32 kRecordMagic0Offset = 0x00;
constexpr u32 kRecordMagic1Offset = 0x04;
constexpr u32 kRecordMagic2Offset = 0x08;
constexpr u32 kRecordZero0COffset = 0x0C;
constexpr u32 kRecordZero10Offset = 0x10;
constexpr u32 kRecordZero14Offset = 0x14;
constexpr u32 kRecordSizeXOffset = 0x18;
constexpr u32 kRecordSizeYOffset = 0x1C;
constexpr u32 kRecordWord20Offset = 0x20;
constexpr u32 kRecordWord24Offset = 0x24;
constexpr u32 kRecordZero28Offset = 0x28;
constexpr u32 kRecordZero2COffset = 0x2C;
constexpr u32 kRecordValue30Offset = 0x30;
constexpr u32 kRecordZero34Offset = 0x34;
constexpr u32 kRecordSubRecordOffset = 0x38;  // self-relative link
constexpr u32 kRecordByte3COffset = 0x3C;
constexpr u32 kRecordValue40Offset = 0x40;

constexpr u32 kRecordMagic0 = 0x20000021;  // ldr literal 0x0012064C
constexpr u32 kRecordMagic1 = 0x48535854;  // ldr literal 0x00120650
constexpr u32 kRecordMagic2 = 0x05000000;  // mov r2,#0x05000000
constexpr u32 kRecordWord20 = 0x00006040;  // ldr literal 0x00120654
constexpr u32 kRecordWord24 = 0x00001405;  // ldr literal 0x00120658

// Sub-record allocated second (r6), 0x20 bytes.  The zero pass writes every
// word; the stores that follow overwrite +0x00, +0x04, +0x10, +0x14 and +0x18.
constexpr u32 kSubWord00Offset = 0x00;     // descriptor+0x00
constexpr u32 kSubWord04Offset = 0x04;     // descriptor+0x04
constexpr u32 kSubSizeOffset = 0x08;       // u32 payload byte count
constexpr u32 kSubPayloadOffset = 0x0C;    // u32 self-relative payload link
constexpr u32 kSubContextOffset = 0x10;    // allocator context
constexpr u32 kSubWord14Offset = 0x14;     // 0x20
constexpr u32 kSubWord18Offset = 0x18;     // descriptor+0x0C
constexpr u32 kSubWord1COffset = 0x1C;     // zeroed, never rewritten

constexpr u32 kRecordSize = 0x48;          // first allocation size
constexpr u32 kSubRecordSize = 0x20;       // second allocation size
constexpr u32 kRecordAlign = 4;            // r2 of the first allocation
constexpr u32 kSubRecordAlign = 4;         // r2 of the second allocation
constexpr u32 kPayloadFlags = 0x80;        // r2 of the third allocation
constexpr u32 kSubWord14Value = 0x20;      // `mov r0,#0x20; strd`
constexpr u32 kAllocateSlot = 2;           // vtable index for +0x08
constexpr f32 kPayloadScale = 4.0f;        // literal 0x40800000

using AllocateFn = void* (*)(void* context, u32 size, u32 flags);

inline void** vtable_of(void* object) {
    return *reinterpret_cast<void***>(object);
}

// The slot is reloaded at every call site (0x001204B4, 0x00120530 and
// 0x001205CC all execute `ldr r0,[r7]; ldr r3,[r0,#8]`).
inline AllocateFn allocate_slot(void* context) {
    return reinterpret_cast<AllocateFn>(vtable_of(context)[kAllocateSlot]);
}

template <typename T>
inline T& field(void* object, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset);
}

template <typename T>
inline const T& field(const void* object, u32 offset) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(object) + offset);
}

}  // namespace engine_1204a4

namespace engine_1204a4_calls {

// 0x002C4B30: zeroes `size` bytes at `ptr`.  Named AsdMem_Zero in
// src/engine/asd_file.cpp, src/nn/mobiclip.cpp and the sibling records.
extern "C" void AsdMem_Zero(void* ptr, u32 size)
    __asm__("engine_func_002c4b30");

}  // namespace engine_1204a4_calls

extern "C" u8* engine_func_001204a4(const void* descriptor, void* allocator) {
    using namespace engine_1204a4;
    using namespace engine_1204a4_calls;

    // 0x001204B0..0x001204D0: 0x48-byte record, zeroed when non-null.
    u8* const record = static_cast<u8*>(
        allocate_slot(allocator)(allocator, kRecordSize, kRecordAlign));
    if (record != nullptr) {
        AsdMem_Zero(record, kRecordSize);
    }

    // 0x001204D4..0x001204E4: three literal/constant header words.
    field<u32>(record, kRecordMagic0Offset) = kRecordMagic0;
    field<u32>(record, kRecordMagic1Offset) = kRecordMagic1;
    field<u32>(record, kRecordMagic2Offset) = kRecordMagic2;
    field<u32>(record, kRecordZero0COffset) = 0;
    field<u32>(record, kRecordZero10Offset) = 0;
    field<u32>(record, kRecordZero14Offset) = 0;

    // 0x001204F8..0x00120514: the two size words plus two constant words.
    field<u32>(record, kRecordSizeXOffset) =
        field<u32>(descriptor, kSizeXOffset);
    field<u32>(record, kRecordWord20Offset) = kRecordWord20;
    field<u32>(record, kRecordSizeYOffset) =
        field<u32>(descriptor, kSizeYOffset);
    field<u32>(record, kRecordWord24Offset) = kRecordWord24;
    field<u32>(record, kRecordZero28Offset) = 0;
    field<u32>(record, kRecordZero2COffset) = 0;
    field<u32>(record, kRecordValue30Offset) =
        field<u32>(descriptor, kValue08Offset);
    field<u32>(record, kRecordZero34Offset) = 0;

    // 0x00120520..0x0012053C: 0x20-byte sub-record.
    u8* const sub = static_cast<u8*>(
        allocate_slot(allocator)(allocator, kSubRecordSize, kSubRecordAlign));
    if (sub != nullptr) {
        field<u32>(sub, kSubWord00Offset) = 0;
        field<u32>(sub, kSubWord04Offset) = 0;
        field<u32>(sub, kSubSizeOffset) = 0;
        field<u32>(sub, kSubPayloadOffset) = 0;
        field<u32>(sub, kSubContextOffset) = 0;
        field<u32>(sub, kSubWord14Offset) = 0;
        field<u32>(sub, kSubWord18Offset) = 0;
        field<u32>(sub, kSubWord1COffset) = 0;
    }

    // 0x00120568..0x00120588: unconditional stores (also through a null sub).
    field<void*>(sub, kSubContextOffset) = allocator;
    field<u32>(sub, kSubWord00Offset) = field<u32>(descriptor, kSizeXOffset);
    field<u32>(sub, kSubWord04Offset) = field<u32>(descriptor, kSizeYOffset);
    field<u32>(sub, kSubWord14Offset) = kSubWord14Value;
    field<u32>(sub, kSubWord18Offset) = field<u32>(descriptor, kValue0COffset);

    // 0x0012058C..0x001205B8: 4.0f * size_x * size_y, then vcvt.u32.f32.
    const f32 scaled = kPayloadScale *
                       static_cast<f32>(field<s32>(descriptor, kSizeXOffset)) *
                       static_cast<f32>(field<s32>(descriptor, kSizeYOffset));
    const u32 payload_size = static_cast<u32>(scaled);

    if (field<u8>(descriptor, kPayloadFlagOffset) == 0) {
        // 0x001205A4..0x0012061C: no payload.
        field<u32>(sub, kSubSizeOffset) = 0;
        field<u32>(sub, kSubPayloadOffset) = 0;
    } else {
        // 0x001205C0..0x001205D4: payload allocation.
        u8* const payload = static_cast<u8*>(
            allocate_slot(allocator)(allocator, payload_size, kPayloadFlags));

        // 0x001205E0..0x00120600: byte fill, skipped when the descriptor flag
        // is clear or the size is zero.
        if (field<u8>(descriptor, kZeroPayloadOffset) != 0) {
            u8* cursor = payload;
            for (u32 remaining = payload_size; remaining != 0; --remaining) {
                *cursor++ = 0;
            }
        }

        // 0x00120604..0x0012061C: size always, link only when non-null.
        field<u32>(sub, kSubSizeOffset) = payload_size;
        if (payload != nullptr) {
            field<u32>(sub, kSubPayloadOffset) = static_cast<u32>(
                payload - (sub + kSubPayloadOffset));
        } else {
            field<u32>(sub, kSubPayloadOffset) = 0;
        }
    }

    // 0x00120620..0x00120630: self-relative link to the sub-record.
    if (sub != nullptr) {
        field<u32>(record, kRecordSubRecordOffset) = static_cast<u32>(
            sub - (record + kRecordSubRecordOffset));
    } else {
        field<u32>(record, kRecordSubRecordOffset) = 0;
    }

    // 0x00120634..0x00120640: trailing byte/word copies.
    field<u8>(record, kRecordByte3COffset) =
        field<u8>(descriptor, kByte11Offset);
    field<u32>(record, kRecordValue40Offset) =
        field<u32>(descriptor, kValue14Offset);
    return record;
}

// DECOMP_FUNC(0x002d110c, 444)
//
// Recovered contract (ARM 0x002D110C..0x002D12A4; the last 0x20 bytes are the
// literal pool):
//   * `owner` (r0) supplies `state = owner->state_24`; the display record is
//     `state + 0xC0`.  `count = state->count_b8` and the frame value is
//     `owner->frame_1c`, but the frame is only read when `count != 0`; a zero
//     count keeps it at zero and takes the default-initialisation branch.
//   * That branch runs when `count == 0 || owner->frame_1c == 0`.  It writes
//     the four defaults 200.0f, 120.0f, 400.0f, 240.0f to display +0x10,
//     +0x14, +0x20 and +0x24, clears the floats at +0x18/+0x1C, and copies
//     `state->value_28` to display +4.
//   * A signed `count < frame` test then zeroes display byte +3 and returns.
//   * Normal path: 0x002698F4(state, state+0x24, frame, count) returns a packed
//     colour.  0x00257614 converts `owner->color_10` into four normalized
//     floats at 0x004EA91C; those are copied to 0x004EA92C, the sample colour
//     is converted into 0x004EA91C by a second 0x00257614 call, and the two
//     vectors are multiplied in place.  Each product is scaled by 255.0f,
//     truncated to u32, and the low bytes are written in reverse order to
//     display +0..+3 (display[0] = component3, display[3] = component0).
//   * Finally 0x00269768 samples `state+0x34` and `state+0x60`: the first
//     result plus 1.0f is stored at display +0xC and the second result at
//     display +8.  All calls are direct; there are no indirect calls, stack
//     arguments, loops, or callee-saved results.

extern "C" u32 func_002698f4(void* source, void* palette, s32 frame,
                             s32 count);
extern "C" void func_00257614(u32 color);
extern "C" f32 func_00269768(void* curve, s32 frame, s32 count);

namespace func_2d110c {

// Literal pool at 0x002D12A8..0x002D12C4.
constexpr u32 kColorBlockAddress = 0x004EA81C;  // 0x002D12BC
constexpr u32 kColorCurrentOffset = 0x100;      // -> 0x004EA91C
constexpr u32 kColorPreviousOffset = 0x110;     // -> 0x004EA92C

constexpr f32 kInitValue10 = 200.0f;   // 0x43480000
constexpr f32 kInitValue14 = 120.0f;   // 0x42F00000
constexpr f32 kInitValue20 = 400.0f;   // 0x43C80000
constexpr f32 kInitValue24 = 240.0f;   // 0x43700000
constexpr f32 kColorScale = 255.0f;    // 0x437F0000
constexpr f32 kCurveBias = 1.0f;       // 0x3F800000

struct __attribute__((packed, may_alias)) Display {
    u8 color_00[4];  // +0x00: packed bytes [component3, 2, 1, 0]
    u32 value_04;    // +0x04: copied from state->value_28 on init
    f32 value_08;    // +0x08: second 0x00269768 sample
    f32 value_0c;    // +0x0C: first 0x00269768 sample + 1.0f
    f32 value_10;    // +0x10: default 200.0f
    f32 value_14;    // +0x14: default 120.0f
    f32 value_18;    // +0x18: cleared on init
    f32 value_1c;    // +0x1C: cleared on init
    f32 value_20;    // +0x20: default 400.0f
    f32 value_24;    // +0x24: default 240.0f
};

struct __attribute__((packed, may_alias)) State {
    u8 pad_00[0x24];
    u8 palette_24[0x04];  // +0x24: first word handed to 0x002698F4
    u32 value_28;         // +0x28: copied to display +4 on init
    u8 pad_2c[0x08];
    u8 curve_34[0x2C];    // +0x34: first 0x00269768 sampling record
    u8 curve_60[0x58];    // +0x60: second 0x00269768 sampling record
    s32 count_b8;         // +0xB8: signed record count
    u8 pad_bc[0x04];
    Display display_c0;   // +0xC0
};

struct __attribute__((packed, may_alias)) Owner {
    u8 pad_00[0x10];
    u32 color_10;     // +0x10: packed colour converted by 0x00257614
    u8 pad_14[0x08];
    s32 frame_1c;     // +0x1C: read only when count != 0
    u8 pad_20[0x04];
    State* state_24;  // +0x24
};

}  // namespace func_2d110c

extern "C" void func_002d110c(func_2d110c::Owner* owner) {
    using namespace func_2d110c;

    State* const state = owner->state_24;
    Display* const display = &state->display_c0;

    const s32 count = state->count_b8;
    s32 frame = 0;
    bool initialize = true;
    if (count != 0) {
        frame = owner->frame_1c;
        initialize = frame == 0;
    }

    if (initialize) {
        display->value_18 = 0.0f;
        display->value_1c = 0.0f;
        display->value_10 = kInitValue10;
        display->value_14 = kInitValue14;
        display->value_20 = kInitValue20;
        display->value_24 = kInitValue24;
        display->value_04 = state->value_28;
    }

    if (count < frame) {
        display->color_00[3] = 0;
        return;
    }

    const u32 sampled = func_002698f4(state, state->palette_24, frame, count);

    func_00257614(owner->color_10);

    f32* const current = reinterpret_cast<f32*>(
        kColorBlockAddress + kColorCurrentOffset);
    f32* const previous = reinterpret_cast<f32*>(
        kColorBlockAddress + kColorPreviousOffset);
    previous[0] = current[0];
    previous[1] = current[1];
    previous[2] = current[2];
    previous[3] = current[3];

    func_00257614(sampled);

    current[0] = current[0] * previous[0];
    current[1] = current[1] * previous[1];
    current[2] = current[2] * previous[2];
    current[3] = current[3] * previous[3];

    const u32 scaled0 = static_cast<u32>(current[0] * kColorScale);
    const u32 scaled1 = static_cast<u32>(current[1] * kColorScale);
    const u32 scaled2 = static_cast<u32>(current[2] * kColorScale);
    const u32 scaled3 = static_cast<u32>(current[3] * kColorScale);

    display->color_00[0] = static_cast<u8>(scaled3);
    display->color_00[1] = static_cast<u8>(scaled2);
    display->color_00[2] = static_cast<u8>(scaled1);
    display->color_00[3] = static_cast<u8>(scaled0);

    display->value_0c =
        func_00269768(state->curve_34, frame, count) + kCurveBias;
    display->value_08 = func_00269768(state->curve_60, frame, count);
}

// DECOMP_FUNC(0x00336e20, 444)
//
// Recovered contract (ARM 0x00336E20..0x00336FCB; the last 16 bytes are the
// literal pool):
//   * `owner` (r0) owns the battle entry table at `*(u32*)(owner + 0x1E98)`.
//     The global slot 0x004342C8 holds the shared battle context; bit 14
//     (0x4000) is set in its `flags_634` word before the table scan, and the
//     slot is dereferenced again for the final 0x0024095C call (so the
//     pointer is reloaded after the helper calls).  The global slot
//     0x00435D18 is dereferenced once and passed to 0x00240744.
//   * Scan: entries 4..0x35 (50 total) lie at a 0x114-byte stride from the
//     array base.  An entry is queued when `flags_50` has both bit 0 and
//     bit 1 set.  The queue is a 50-pointer local array.
//   * 0x002B7F08 (Thumb entry 0x002B7F0A) sorts the queue in place with
//     element size 4 and the distance comparator at 0x0019D76C.
//   * For each queued entry, in sorted order, the scan conditions are tested
//     again (both queue bits still set, then the 0x0800 "done" bit in
//     `state_58` clear).  The done bit is then set and three effect helpers
//     run with a processed-row counter `row` (s16, starts at zero and
//     increments once per dispatched entry):
//       0x002406AC(owner, entry, 0, 0)
//       0x00245330(t2 + t3 + (s16)row * t0, 0, entry, 0xFF, (s32)t4, 0)
//       0x00240660((s16)row * t0 + t3, 0, entry,
//                  flags_50 & 0x10 ? 7 : 6, 0x0D)
//   * `flags_50 & 0x10` selects one of two signed-16 coordinate sets from the
//     table at 0x00439A20: clear selects offsets 0x00/0x04/0x08, set selects
//     0x0C/0x10/0x14, and t3 always comes from 0x18.  The helpers receive the
//     coordinates in t0, t2 and t4 order as shown above; 0x00245330 also gets
//     t4 as its first stack argument and zero as its second, while 0x00240660
//     gets 0x0D as its stack argument.
//   * Finally 0x0024095C(*(u32*)0x004342C8, 0x78) runs; the routine itself
//     returns void, but r0 is whatever that last call leaves behind.
//   * The original keeps a dead "processed anything" flag in sl (written but
//     never read); it is not part of the observable contract.

extern "C" void func_00240744(void* owner);
extern "C" void func_002406ac(void* self, void* entry, s32 value, s32 flags);
extern "C" void func_00245330(s32 value, s32 arg1, void* entry, s32 kind,
                              s32 stack0, s32 stack1);
extern "C" void func_00240660(s32 value, s32 arg1, void* entry, s32 kind,
                              s32 stack0);
extern "C" void func_0024095c(void* context, s32 value);
// Thumb routine at 0x002B7F0A (ledger name camp_func_002b7f08).
extern "C" void camp_func_002b7f08(void* base, s32 count, s32 element_size,
                                   void* compare);

namespace func_336e20 {

// 0x004342C8 holds the shared battle-context pointer.
constexpr u32 kBattleContextSlot = 0x004342C8;
// 0x00435D18 holds the owner pointer consumed by 0x00240744.
constexpr u32 kRecordOwnerSlot = 0x00435D18;
// 0x00439A20 is the base of the signed-16 layout coordinate table.
constexpr u32 kLayoutTable = 0x00439A20;
// 0x0019D76C is the distance comparator entry inside 0x0019D650.
constexpr u32 kDistanceComparator = 0x0019D76C;

constexpr u32 kEntryArrayOffset = 0x1E98;
constexpr s32 kFirstEntry = 4;
constexpr s32 kEntryLimit = 0x36;
constexpr u32 kEntryStride = 0x114;
constexpr u32 kEntryFlagA = 0x0001;
constexpr u32 kEntryFlagB = 0x0002;
constexpr u32 kEntryFlagMask = kEntryFlagA | kEntryFlagB;
constexpr u16 kEntryDone = 0x0800;
constexpr u32 kEntrySelectedBit = 0x10;
constexpr u32 kContextStartBit = 0x4000;
constexpr s32 kExitValue = 0x78;
constexpr s32 kElementSize = 4;
constexpr s32 kStackValue = 0x0D;
constexpr s32 kQueueCapacity = kEntryLimit - kFirstEntry;

struct __attribute__((may_alias)) Context {
    u8 pad_000[0x634];
    // 32-bit read/modify/write in the original (ldr/orr/str at +0x634).
    volatile u32 flags_634;
};

struct __attribute__((may_alias)) Entry {
    u8 pad_00[0x50];
    // 32-bit accesses in the original (ldr at +0x50).
    volatile u32 flags_50;
    u8 pad_54[0x04];
    // 16-bit accesses in the original (ldrh/strh at +0x58).
    volatile u16 state_58;
    u8 pad_5a[kEntryStride - 0x5A];
};

inline s16 table_s16(u32 offset) {
    // The original loads 32-bit words (ldm/ldr) and sign-extends the low
    // halfword with sxth; keep both the word access and the sign extension.
    const u32 word =
        *reinterpret_cast<const volatile u32*>(kLayoutTable + offset);
    return static_cast<s16>(word);
}

inline Context* battle_context() {
    return *reinterpret_cast<Context* const*>(kBattleContextSlot);
}

}  // namespace func_336e20

extern "C" void battle_func_00336e20(void* owner_argument) {
    using namespace func_336e20;

    u8* const owner = static_cast<u8*>(owner_argument);

    battle_context()->flags_634 |= kContextStartBit;
    func_00240744(*reinterpret_cast<void* const*>(kRecordOwnerSlot));

    Entry* const table_base =
        *reinterpret_cast<Entry* const*>(owner + kEntryArrayOffset);
    Entry* queue[kQueueCapacity];
    s32 queued = 0;

    for (s32 index = kFirstEntry; index < kEntryLimit; ++index) {
        Entry* const entry = reinterpret_cast<Entry*>(
            reinterpret_cast<u8*>(table_base) + kEntryStride * index);
        if ((entry->flags_50 & kEntryFlagMask) == kEntryFlagMask) {
            queue[queued] = entry;
            ++queued;
        }
    }

    camp_func_002b7f08(queue, queued, kElementSize,
                       reinterpret_cast<void*>(kDistanceComparator));

    s32 row = 0;
    for (s32 index = 0; index < queued; ++index) {
        Entry* const entry = queue[index];
        if ((entry->flags_50 & kEntryFlagMask) != kEntryFlagMask) {
            continue;
        }
        const u16 state = entry->state_58;
        if ((state & kEntryDone) != 0) {
            continue;
        }

        const u32 flags = entry->flags_50;
        entry->state_58 = static_cast<u16>(state | kEntryDone);

        s16 coordinate0;
        s16 coordinate2;
        s16 coordinate4;
        if ((flags & kEntrySelectedBit) != 0) {
            coordinate0 = table_s16(0x0C);
            coordinate2 = table_s16(0x10);
            coordinate4 = table_s16(0x14);
        } else {
            coordinate0 = table_s16(0x00);
            coordinate2 = table_s16(0x04);
            coordinate4 = table_s16(0x08);
        }
        const s16 coordinate3 = table_s16(0x18);

        const s32 row16 = static_cast<s16>(row);
        const s32 product = row16 * static_cast<s32>(coordinate0);

        func_002406ac(owner_argument, entry, 0, 0);

        func_00245330(static_cast<s32>(coordinate2) +
                          static_cast<s32>(coordinate3) + product,
                      0, entry, 0xFF, static_cast<s32>(coordinate4), 0);

        func_00240660(product + static_cast<s32>(coordinate3), 0, entry,
                      (entry->flags_50 & kEntrySelectedBit) != 0 ? 7 : 6,
                      kStackValue);

        row = static_cast<s16>(row + 1);
    }

    func_0024095c(battle_context(), kExitValue);
}

// DECOMP_FUNC(0x003635f0, 444)
//
// Three manager-owned pointer vectors are walked in four phases:
//   1. every object registered at manager+0xEC has its +0x28 pointer passed to
//      0x00361C64 together with mode 0;
//   2. every owner in manager+0x0C runs its child vector through virtual slot 0
//      (owner, manager), then slot 8 (bare) and slot 3 (context+0x10, manager);
//   3. the manager+0xEC list is walked again with mode 1;
//   4. manager+0x3C entries have (*(entry+0x220))->+0x18 cleared, then every
//      entry whose +0x231 byte and state +0x18 byte are both zero is passed to
//      0x003E138C(*(context+8), state, *(context+0x10)) and marked with +0x18=1;
//   5. manager+0xEC is dispatched one last time through the two-word member
//      function pointer descriptor at 0x004105AC.
//
// The descriptor is {target, adjustment}.  Bit 0 of the adjustment selects the
// virtual form: the object is advanced by adjustment>>1, its first word is the
// vtable and `target` is a byte offset into that vtable.  Otherwise `target` is
// the function address itself and the adjusted object is still passed as r0.
// The shipped descriptor is {0x00375CC8, 0}, i.e. a direct call to
// func_00375cc8(entry) for every remaining entry.
//
// The routine's source-level return type is void (the caller ignores r0), but
// the final r0 is the final dispatch result, or 0x004105AC when the last vector
// is empty.  It is returned explicitly so the dead register stays observable.

extern "C" void func_00361c64(void* object, s32 mode);
extern "C" void func_003e138c(void* context, void* state, void* argument);

namespace func_003635f0_detail {

constexpr u32 kDispatchDescriptor = 0x004105AC;

constexpr u32 kRegisteredLinkOffset = 0x28;
constexpr u32 kOwnerChildrenOffset = 0x34;
constexpr u32 kChildrenBeginOffset = 0x08;
constexpr u32 kChildrenEndOffset = 0x0C;
constexpr u32 kStateOffset = 0x220;
constexpr u32 kSkipFlagOffset = 0x231;
constexpr u32 kStateFlagOffset = 0x18;
constexpr u32 kContextFirstOffset = 0x08;
constexpr u32 kContextSecondOffset = 0x10;

constexpr u32 kSlotFirst = 0;
constexpr u32 kSlotWithArgument = 3;
constexpr u32 kSlotBare = 8;

struct __attribute__((may_alias)) Manager {
    u8 pad_00[0x0C];
    void** vector_0c_begin;
    void** vector_0c_end;
    u8 pad_14[0x28];
    void** vector_3c_begin;
    void** vector_3c_end;
    u8 pad_44[0xA8];
    void** vector_ec_begin;
    void** vector_ec_end;
};

inline u32 load_word(const void* base, u32 offset) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<const u8*>(base) + offset);
}

inline void* load_pointer(const void* base, u32 offset) {
    return reinterpret_cast<void*>(
        static_cast<uintptr_t>(load_word(base, offset)));
}

inline u8 load_byte(const void* base, u32 offset) {
    return *reinterpret_cast<const volatile u8*>(
        static_cast<const u8*>(base) + offset);
}

inline void store_byte(void* base, u32 offset, u8 value) {
    *reinterpret_cast<volatile u8*>(static_cast<u8*>(base) + offset) = value;
}

inline void** load_vtable(void* object) {
    return *reinterpret_cast<void***>(object);
}

using SlotFirst = void (*)(void* self, void* owner, void* manager);
using SlotWithArgument = void (*)(void* self, void* argument, void* manager);
using SlotBare = void (*)(void* self);
using Dispatch = u32 (*)(void* self);

}  // namespace func_003635f0_detail

extern "C" u32 func_003635f0(void* context_argument, void* manager_argument) {
    using namespace func_003635f0_detail;

    void* const context = context_argument;
    Manager* const manager = static_cast<Manager*>(manager_argument);

    for (void** it = manager->vector_ec_begin; it != manager->vector_ec_end;
         ++it) {
        void* const object = *it;
        func_00361c64(load_pointer(object, kRegisteredLinkOffset), 0);
    }

    for (void** it = manager->vector_0c_begin; it != manager->vector_0c_end;
         ++it) {
        void* const owner = *it;
        void* const children = load_pointer(owner, kOwnerChildrenOffset);
        void** const child_begin = static_cast<void**>(
            load_pointer(children, kChildrenBeginOffset));
        void** const child_end = static_cast<void**>(
            load_pointer(children, kChildrenEndOffset));

        for (void** child = child_begin; child != child_end; ++child) {
            void* const object = *child;
            void** const vtable = load_vtable(object);
            reinterpret_cast<SlotFirst>(vtable[kSlotFirst])(
                object, owner, manager_argument);
        }

        void** const vtable = load_vtable(owner);
        reinterpret_cast<SlotBare>(vtable[kSlotBare])(owner);
        reinterpret_cast<SlotWithArgument>(vtable[kSlotWithArgument])(
            owner, load_pointer(context, kContextSecondOffset),
            manager_argument);
    }

    for (void** it = manager->vector_ec_begin; it != manager->vector_ec_end;
         ++it) {
        void* const object = *it;
        func_00361c64(load_pointer(object, kRegisteredLinkOffset), 1);
    }

    void** const entry_begin = manager->vector_3c_begin;
    void** const entry_end = manager->vector_3c_end;
    const s32 entry_count = static_cast<s32>(
        static_cast<u32>(reinterpret_cast<uintptr_t>(entry_end)) -
        static_cast<u32>(reinterpret_cast<uintptr_t>(entry_begin))) >> 2;
    for (s32 index = 0; index < entry_count; ++index) {
        void* const entry = entry_begin[index];
        void* const state = load_pointer(entry, kStateOffset);
        store_byte(state, kStateFlagOffset, 0);
    }

    void** it = manager->vector_3c_begin;  // reloaded; end stays cached
    while (it != entry_end) {
        void* const entry = *it;
        if (load_byte(entry, kSkipFlagOffset) == 0) {
            void* const state = load_pointer(entry, kStateOffset);
            if (load_byte(state, kStateFlagOffset) == 0) {
                func_003e138c(load_pointer(context, kContextFirstOffset),
                              state,
                              load_pointer(context, kContextSecondOffset));
                store_byte(state, kStateFlagOffset, 1);
            }
        }
        ++it;
    }

    const volatile u32* const descriptor =
        reinterpret_cast<const volatile u32*>(
            static_cast<uintptr_t>(kDispatchDescriptor));
    const u32 target = descriptor[0];
    const s32 adjustment = static_cast<s32>(descriptor[1]);

    u32 result = kDispatchDescriptor;
    for (void** dispatch = manager->vector_ec_begin;
         dispatch != manager->vector_ec_end; ++dispatch) {
        u8* const self = static_cast<u8*>(*dispatch);
        u8* const adjusted = reinterpret_cast<u8*>(
            reinterpret_cast<uintptr_t>(self) +
            static_cast<uintptr_t>(static_cast<u32>(adjustment >> 1)));

        u32 entry;
        if ((adjustment & 1) != 0) {
            void** const vtable = load_vtable(adjusted);
            entry = load_word(vtable, target);
        } else {
            entry = target;
        }
        result = reinterpret_cast<Dispatch>(
            static_cast<uintptr_t>(entry))(adjusted);
    }
    return result;
}

// DECOMP_FUNC(0x0012aef4, 448)
//
// Recovered contract (ARM 0x0012AEF4..0x0012B097 = 105 instructions through
// `pop {r4, r5, r6, r7, r8, sb, sl, pc}`; 0x0012B098..0x0012B0B3 holds the
// seven-word literal pool 0x40000422, 0x07010000, 0x4E465443, 1.0f, 0.0f,
// 0x00476634 and 0x004EFD6C):
//
//   u8* engine_func_0012aef4(void* allocator, const char* name);
//
//   * r0 (`allocator`) is a context object whose vtable pointer sits at +0;
//     slot +0x08 (index 2) is the allocation entry point
//     `allocator->vtable[2](allocator, size, flags)`.  The vtable pointer and
//     the slot are reloaded from `[allocator]` at both request sites
//     (0x0012AF10/0x0012AF14 and 0x0012AF74/0x0012AF80).
//   * r1 (`name`) is an optional NUL-terminated string.  Only the null test at
//     0x0012AF50 happens before the block is allocated.
//   * First request (0x0012AF0C..0x0012AF1C): (allocator, 0xD0, 4) -> block
//     (r4).  The 0xD0 bytes at the returned pointer are then zeroed by a byte
//     post-increment loop that never tests the result, so a null allocation
//     stores through address 0.
//   * Header stores (0x0012AF30..0x0012AF5C), in store order:
//     block[8] = 0x07010000, block[4] = 0x4E465443, block[0] = 0x40000422,
//     block[0x10] = 0, block[0x14] = 0.
//   * Name copy (0x0012AF64..0x0012AFAC and 0x0012B000..0x0012B004): when
//     `name` is null, block[0x0C] = 0.  Otherwise `length = strlen(name)`
//     (0x002C3290) and `kept = length < 0x100 ? length : 0x100` (the unsigned
//     `movlo` at 0x0012AF70); the second request is
//     (allocator, kept + 1, 4) -> copy; `memcpy(copy, name, kept)` (0x002C5FF4)
//     runs; `copy[kept] = 0` is stored unconditionally (so a null second
//     allocation faults at address `kept`); block[0x0C] becomes the
//     self-relative link `copy - (block + 0x0C)` when `copy` is non-null and 0
//     when it is null.
//   * Fixed image (0x0012AFB0..0x0012AFEC): block[0x20..0x2C] = 0,
//     block[0x30..0x38] = 1.0f (s17), block[0x3C..0x50] = 0.0f (s16).
//   * 0x00476634 is a lazily-initialised guard word.  When its bit 0 is clear,
//     0x002C00D4 (Thumb) is called with the word's address; that helper
//     returns 1 only when it observed a zero word and stored 1, and only then
//     is the twelve-word 3x4 identity image at 0x004EFD6C rebuilt
//     (1,0,0,0, 0,1,0,0, 0,0,1,0 through s16/s17, +0x00..+0x2C only).
//   * Copy (0x0012B058..0x0012B07C): the twelve words at 0x004EFD6C become
//     block[0x84..0xB3] (eight words, then +0x2C, then +0x20..+0x28).
//   * Trailer (0x0012B080..0x0012B08C): block[0x18] |= 1, then return block.
//
// The only caller in the image is 0x0011D8F8 inside the constructor at
// 0x0011D8E4, and it always passes r1 = 0 (the null-name path).  It resolves
// block+0x0C as a self-relative pointer before handing the block on.
namespace engine_12aef4 {

// Block layout: only the offsets this body touches (allocation size 0xD0).
constexpr u32 kBlockSize = 0xD0;          // `mov r6,#0xD0` (0x0012AEF8)
constexpr u32 kBlockAlign = 4;            // r2 of both allocation requests
constexpr u32 kAllocateSlot = 2;          // `ldr r3,[vtable,#8]`

constexpr u32 kTagOffset = 0x00;
constexpr u32 kTag = 0x40000422;          // literal 0x0012B098
constexpr u32 kMagicOffset = 0x04;
constexpr u32 kMagic = 0x4E465443;        // literal 0x0012B0A0
constexpr u32 kVersionOffset = 0x08;
constexpr u32 kVersion = 0x07010000;      // literal 0x0012B09C
constexpr u32 kNameLinkOffset = 0x0C;     // self-relative name link
constexpr u32 kClear10Offset = 0x10;
constexpr u32 kClear14Offset = 0x14;
constexpr u32 kFlagsOffset = 0x18;        // read-modify-write, +0x18 |= 1
constexpr u32 kFlagReady = 1;
constexpr u32 kClear20Offset = 0x20;
constexpr u32 kClear24Offset = 0x24;
constexpr u32 kClear28Offset = 0x28;
constexpr u32 kClear2COffset = 0x2C;
constexpr u32 kOne30Offset = 0x30;        // 1.0f (s17)
constexpr u32 kOne34Offset = 0x34;        // 1.0f (s17)
constexpr u32 kOne38Offset = 0x38;        // 1.0f (s17)
constexpr u32 kZero3COffset = 0x3C;       // 0.0f (s16)
constexpr u32 kZero40Offset = 0x40;       // 0.0f (s16)
constexpr u32 kZero44Offset = 0x44;       // 0.0f (s16)
constexpr u32 kZero48Offset = 0x48;       // 0.0f (s16)
constexpr u32 kZero4COffset = 0x4C;       // 0.0f (s16)
constexpr u32 kZero50Offset = 0x50;       // 0.0f (s16)
constexpr f32 kOne = 1.0f;                // literal 0x3F800000 (s17)
constexpr f32 kZero = 0.0f;               // literal 0x00000000 (s16)

// Copy of the shared image: block +0x84..+0xB3, twelve words.
constexpr u32 kMatrixOffset = 0x84;
constexpr u32 kMatrixWords = 12;

// Name copy.
constexpr u32 kMaxNameLength = 0x100;     // `cmp r0,#0x100` (0x0012AF6C)

// Absolute-address globals loaded from the literal pool.
constexpr u32 kGuardWordAddress = 0x00476634;  // literal 0x0012B0AC
constexpr u32 kIdentityAddress = 0x004EFD6C;   // literal 0x0012B0B0

using AllocateFn = void* (*)(void* context, u32 size, u32 flags);

inline void** vtable_of(void* context) {
    return *reinterpret_cast<void***>(context);
}

// `ldr r0,[allocator]; ldr r3,[r0,#8]` at both request sites.
inline AllocateFn allocate_slot(void* context) {
    return reinterpret_cast<AllocateFn>(vtable_of(context)[kAllocateSlot]);
}

template <typename T>
inline T& field(void* object, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset);
}

// 0x00476634: one-shot guard word (observed as `g_EnemyDrawFlags` by the
// battle draw code, which rebuilds the same image from 0x0033EF30).
inline volatile u32& guard_word() {
    return *reinterpret_cast<volatile u32*>(
        static_cast<uintptr_t>(kGuardWordAddress));
}

// 0x004EFD6C: twelve-word 3x4 identity image, rebuilt once per guard word.
inline void write_identity_image() {
    volatile f32* const image = reinterpret_cast<volatile f32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    image[0] = kOne;   // +0x00
    image[1] = kZero;  // +0x04
    image[2] = kZero;  // +0x08
    image[3] = kZero;  // +0x0C
    image[4] = kZero;  // +0x10
    image[5] = kOne;   // +0x14
    image[6] = kZero;  // +0x18
    image[7] = kZero;  // +0x1C
    image[8] = kZero;  // +0x20
    image[9] = kZero;  // +0x24
    image[10] = kOne;  // +0x28
    image[11] = kZero; // +0x2C
}

}  // namespace engine_12aef4

namespace engine_12aef4_calls {

// 0x002C3290: ARM string length; r0 = text, returns the count before the NUL.
extern "C" u32 engine_func_002c3290(const char* text);

// 0x002C5FF4: ARM byte copy; r0 = destination, r1 = source, r2 = size.
extern "C" void engine_func_002c5ff4(void* destination, const void* source,
                                     u32 size);

// 0x002C00D4: Thumb one-shot guard.  Returns 1 only when it observed a zero
// word and stored 1; a non-zero word returns 0 without writing.
extern "C" u32 engine_func_002c00d4(volatile u32* word);

}  // namespace engine_12aef4_calls

extern "C" u8* engine_func_0012aef4(void* allocator, const char* name) {
    using namespace engine_12aef4;
    using namespace engine_12aef4_calls;

    // 0x0012AF10..0x0012AF1C: 0xD0-byte block through vtable slot +0x08.
    u8* const block = static_cast<u8*>(
        allocate_slot(allocator)(allocator, kBlockSize, kBlockAlign));

    // 0x0012AF24..0x0012AF2C: unconditional zero fill of exactly 0xD0 bytes.
    for (u32 index = 0; index < kBlockSize; ++index) {
        block[index] = 0;
    }

    // 0x0012AF30..0x0012AF44: three header words, in store order.
    field<u32>(block, kVersionOffset) = kVersion;
    field<u32>(block, kMagicOffset) = kMagic;
    field<u32>(block, kTagOffset) = kTag;

    // 0x0012AF4C..0x0012AF5C: the two cleared words around the name link.
    field<u32>(block, kClear10Offset) = 0;
    field<u32>(block, kClear14Offset) = 0;

    if (name == nullptr) {
        // 0x0012B000..0x0012B004: no name, no second request.
        field<u32>(block, kNameLinkOffset) = 0;
    } else {
        // 0x0012AF64..0x0012AF70: capped length.
        const u32 length = engine_func_002c3290(name);
        const u32 kept = length < kMaxNameLength ? length : kMaxNameLength;

        // 0x0012AF74..0x0012AFAC: copy the capped prefix and terminate it.
        u8* const copy = static_cast<u8*>(
            allocate_slot(allocator)(allocator, kept + 1, kBlockAlign));
        engine_func_002c5ff4(copy, name, kept);
        copy[kept] = 0;
        if (copy != nullptr) {
            field<u32>(block, kNameLinkOffset) = static_cast<u32>(
                copy - (block + kNameLinkOffset));
        } else {
            field<u32>(block, kNameLinkOffset) = 0;
        }
    }

    // 0x0012AFB0..0x0012AFEC: cleared words plus the fixed 1.0f/0.0f image.
    field<u32>(block, kClear20Offset) = 0;
    field<u32>(block, kClear24Offset) = 0;
    field<u32>(block, kClear28Offset) = 0;
    field<u32>(block, kClear2COffset) = 0;
    field<f32>(block, kOne30Offset) = kOne;
    field<f32>(block, kOne34Offset) = kOne;
    field<f32>(block, kOne38Offset) = kOne;
    field<f32>(block, kZero3COffset) = kZero;
    field<f32>(block, kZero40Offset) = kZero;
    field<f32>(block, kZero44Offset) = kZero;
    field<f32>(block, kZero48Offset) = kZero;
    field<f32>(block, kZero4COffset) = kZero;
    field<f32>(block, kZero50Offset) = kZero;

    // 0x0012AFF0..0x0012B018: one-shot identity image for 0x004EFD6C.
    if ((guard_word() & kFlagReady) == 0) {
        if (engine_func_002c00d4(&guard_word()) != 0) {
            write_identity_image();
        }
    }

    // 0x0012B058..0x0012B07C: twelve-word image copy into the block.
    const volatile u32* const image = reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    for (u32 index = 0; index < kMatrixWords; ++index) {
        field<u32>(block, kMatrixOffset + index * 4) = image[index];
    }

    // 0x0012B080..0x0012B08C: set the ready bit and return the block.
    field<u32>(block, kFlagsOffset) |= kFlagReady;
    return block;
}

// DECOMP_FUNC(0x0012c188, 448)
// Recovered contract (ARM 0x0012C188..0x0012C347 = 105 instructions through
// `pop {r4, r5, r6, r7, r8, sb, sl, pc}`; 0x0012C32C..0x0012C347 holds the
// seven-word literal pool 0x40000122, 0x07010000, 0x4E465443, 1.0f, 0.0f,
// 0x00476634 and 0x004EFD6C):
//
//   u8* engine_func_0012c188(void* allocator, const char* name);
//
//   * r0 (`allocator`) is a context object whose vtable pointer sits at +0;
//     slot +0x08 (index 2) is the allocation entry point
//     `allocator->vtable[2](allocator, size, flags)`.  The vtable pointer and
//     the slot are reloaded from `[allocator]` at both request sites
//     (0x0012C1A4/0x0012C1A8 and 0x0012C208/0x0012C214).
//   * r1 (`name`) is an optional NUL-terminated string.  Only its null test at
//     0x0012C1E4 happens before the block is allocated.
//   * First request (0x0012C1A0..0x0012C1B0): (allocator, 0xE8, 4) -> block
//     (r4).  The 0xE8 bytes at the returned pointer are then zeroed by a byte
//     post-increment loop that never tests the result, so a null allocation
//     stores through address 0.
//   * Header stores (0x0012C1C4..0x0012C1F0), in store order:
//     block[8] = 0x07010000, block[4] = 0x4E465443, block[0] = 0x40000122,
//     block[0x10] = 0, block[0x14] = 0.
//   * Name copy (0x0012C1F8..0x0012C240 and 0x0012C294..0x0012C298): when
//     `name` is null, block[0x0C] = 0.  Otherwise `length = strlen(name)`
//     (0x002C3290) and `kept = length < 0x100 ? length : 0x100` (the unsigned
//     `movlo` at 0x0012C204); the second request is
//     (allocator, kept + 1, 4) -> copy; `memcpy(copy, name, kept)` (0x002C5FF4)
//     runs; `copy[kept] = 0` is stored unconditionally (so a null second
//     allocation faults at address `kept`); block[0x0C] becomes the
//     self-relative link `copy - (block + 0x0C)` when `copy` is non-null and 0
//     when it is null.  The only caller (0x0011FF34) resolves that word as
//     `block + 0x0C + link` before forwarding the block.
//   * Fixed image (0x0012C244..0x0012C280): block[0x20..0x2C] = 0,
//     block[0x30..0x38] = 1.0f (s17), block[0x3C..0x50] = 0.0f (s16).
//   * 0x00476634 is a lazily-initialised guard word.  When its bit 0 is clear,
//     0x002C00D4 (Thumb) is called with the word's address; that helper
//     returns 1 only when it observed a zero word and stored 1, and only then
//     is the twelve-word 3x4 identity image at 0x004EFD6C rebuilt
//     (1,0,0,0, 0,1,0,0, 0,0,1,0 through s16/s17, +0x00..+0x2C only).
//   * Copy (0x0012C2EC..0x0012C310): the twelve words at 0x004EFD6C become
//     block[0x84..0xB3] (eight words through one ldm/stm pair, then +0x2C,
//     then +0x20..+0x28).  The block and the shared image never alias in the
//     allocation domain, so the reconstruction copies in word order.
//   * Trailer (0x0012C314..0x0012C320): block[0x18] |= 1, then return block.
//
// The only caller in the image is 0x0011FF34 inside the constructor at
// 0x0011FF20, and it always passes r1 = 0 (the null-name path).
namespace engine_12c188 {

// Block layout: only the offsets this body touches (allocation size 0xE8).
constexpr u32 kBlockSize = 0xE8;          // `mov r6,#0xE8` (0x0012C18C)
constexpr u32 kBlockAlign = 4;            // r2 of both allocation requests
constexpr u32 kAllocateSlot = 2;          // `ldr r3,[vtable,#8]`

constexpr u32 kTagOffset = 0x00;
constexpr u32 kTag = 0x40000122;          // literal 0x0012C32C
constexpr u32 kMagicOffset = 0x04;
constexpr u32 kMagic = 0x4E465443;        // literal 0x0012C334
constexpr u32 kVersionOffset = 0x08;
constexpr u32 kVersion = 0x07010000;      // literal 0x0012C330
constexpr u32 kNameLinkOffset = 0x0C;     // self-relative name link
constexpr u32 kClear10Offset = 0x10;
constexpr u32 kClear14Offset = 0x14;
constexpr u32 kFlagsOffset = 0x18;        // read-modify-write, +0x18 |= 1
constexpr u32 kFlagReady = 1;
constexpr u32 kClear20Offset = 0x20;
constexpr u32 kClear24Offset = 0x24;
constexpr u32 kClear28Offset = 0x28;
constexpr u32 kClear2COffset = 0x2C;
constexpr u32 kOne30Offset = 0x30;        // 1.0f (s17)
constexpr u32 kOne34Offset = 0x34;        // 1.0f (s17)
constexpr u32 kOne38Offset = 0x38;        // 1.0f (s17)
constexpr u32 kZero3COffset = 0x3C;       // 0.0f (s16)
constexpr u32 kZero40Offset = 0x40;       // 0.0f (s16)
constexpr u32 kZero44Offset = 0x44;       // 0.0f (s16)
constexpr u32 kZero48Offset = 0x48;       // 0.0f (s16)
constexpr u32 kZero4COffset = 0x4C;       // 0.0f (s16)
constexpr u32 kZero50Offset = 0x50;       // 0.0f (s16)
constexpr f32 kOne = 1.0f;                // literal 0x3F800000 (s17)
constexpr f32 kZero = 0.0f;               // literal 0x00000000 (s16)

// Copy of the shared image: block +0x84..+0xB3, twelve words.
constexpr u32 kMatrixOffset = 0x84;
constexpr u32 kMatrixWordCount = 12;

// Name copy.
constexpr u32 kNameCap = 0x100;           // `cmp r0,#0x100` (0x0012C200)

// Absolute-address globals loaded from the literal pool.
constexpr u32 kGuardWordAddress = 0x00476634;  // literal 0x0012C340
constexpr u32 kIdentityAddress = 0x004EFD6C;   // literal 0x0012C344

using AllocateFn = void* (*)(void* context, u32 size, u32 flags);

inline void** vtable_of(void* context) {
    return *reinterpret_cast<void***>(context);
}

// `ldr r0,[allocator]; ldr r3,[r0,#8]` at both request sites.
inline AllocateFn allocate_slot(void* context) {
    return reinterpret_cast<AllocateFn>(vtable_of(context)[kAllocateSlot]);
}

template <typename T>
inline T& field(void* object, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset);
}

// 0x0012C238: `strb r5,[r8,r7]` stores the terminator through the copy pointer
// *before* the following null test.  A null copy therefore faults at address
// `kept` unless that page happens to be writable, in which case the null arm
// at 0x0012C294 stores the zero link.  The store is kept out of line so the
// reconstruction cannot assume the pointer non-null and drop that arm.
__attribute__((noinline)) inline void store_terminator(u8* base, u32 offset) {
    *reinterpret_cast<volatile u8*>(base + offset) = 0;
}

// 0x00476634: one-shot guard word shared with the battle draw image helper.
inline volatile u32& shared_guard_word() {
    return *reinterpret_cast<volatile u32*>(
        static_cast<uintptr_t>(kGuardWordAddress));
}

// 0x004EFD6C: twelve-word 3x4 identity image, rebuilt once per guard word.
inline void write_identity_image() {
    volatile f32* const image = reinterpret_cast<volatile f32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    image[0] = kOne;   // +0x00
    image[1] = kZero;  // +0x04
    image[2] = kZero;  // +0x08
    image[3] = kZero;  // +0x0C
    image[4] = kZero;  // +0x10
    image[5] = kOne;   // +0x14
    image[6] = kZero;  // +0x18
    image[7] = kZero;  // +0x1C
    image[8] = kZero;  // +0x20
    image[9] = kZero;  // +0x24
    image[10] = kOne;  // +0x28
    image[11] = kZero; // +0x2C
}

}  // namespace engine_12c188

namespace engine_12c188_calls {

// 0x002C3290: ARM string length; r0 = text, returns the count before the NUL.
extern "C" u32 engine_func_002c3290(const char* text);

// 0x002C5FF4: ARM byte copy; r0 = destination, r1 = source, r2 = size.
extern "C" void engine_func_002c5ff4(void* destination, const void* source,
                                     u32 size);

// 0x002C00D4: Thumb one-shot guard.  Returns 1 only when it observed a zero
// word and stored 1; a non-zero word returns 0 without writing.
extern "C" u32 engine_func_002c00d4(volatile u32* word);

}  // namespace engine_12c188_calls

extern "C" u8* engine_func_0012c188(void* allocator, const char* name) {
    using namespace engine_12c188;
    using namespace engine_12c188_calls;

    // 0x0012C1A0..0x0012C1B0: 0xE8-byte block through vtable slot +0x08.
    u8* const block = static_cast<u8*>(
        allocate_slot(allocator)(allocator, kBlockSize, kBlockAlign));

    // 0x0012C1B8..0x0012C1C0: unconditional zero fill of exactly 0xE8 bytes.
    for (u32 index = 0; index < kBlockSize; ++index) {
        block[index] = 0;
    }

    // 0x0012C1C4..0x0012C1D8: three header words, in store order.
    field<u32>(block, kVersionOffset) = kVersion;
    field<u32>(block, kMagicOffset) = kMagic;
    field<u32>(block, kTagOffset) = kTag;

    // 0x0012C1E0..0x0012C1F0: the two cleared words around the name link.
    field<u32>(block, kClear10Offset) = 0;
    field<u32>(block, kClear14Offset) = 0;

    if (name == nullptr) {
        // 0x0012C294..0x0012C298: no name, no second request.
        field<u32>(block, kNameLinkOffset) = 0;
    } else {
        // 0x0012C1F8..0x0012C204: capped length.
        const u32 length = engine_func_002c3290(name);
        const u32 kept = length < kNameCap ? length : kNameCap;

        // 0x0012C208..0x0012C240: copy the capped prefix, terminate it, then
        // publish the self-relative link (the terminator precedes the test).
        u8* const copy = static_cast<u8*>(
            allocate_slot(allocator)(allocator, kept + 1, kBlockAlign));
        engine_func_002c5ff4(copy, name, kept);
        store_terminator(copy, kept);
        if (copy != nullptr) {
            const uintptr_t copy_address = reinterpret_cast<uintptr_t>(copy);
            const uintptr_t link_address =
                reinterpret_cast<uintptr_t>(block) + kNameLinkOffset;
            field<u32>(block, kNameLinkOffset) =
                static_cast<u32>(copy_address - link_address);
        } else {
            field<u32>(block, kNameLinkOffset) = 0;
        }
    }

    // 0x0012C244..0x0012C280: cleared words plus the fixed 1.0f/0.0f image.
    field<u32>(block, kClear20Offset) = 0;
    field<u32>(block, kClear24Offset) = 0;
    field<u32>(block, kClear28Offset) = 0;
    field<u32>(block, kClear2COffset) = 0;
    field<f32>(block, kOne30Offset) = kOne;
    field<f32>(block, kOne34Offset) = kOne;
    field<f32>(block, kOne38Offset) = kOne;
    field<f32>(block, kZero3COffset) = kZero;
    field<f32>(block, kZero40Offset) = kZero;
    field<f32>(block, kZero44Offset) = kZero;
    field<f32>(block, kZero48Offset) = kZero;
    field<f32>(block, kZero4COffset) = kZero;
    field<f32>(block, kZero50Offset) = kZero;

    // 0x0012C284..0x0012C2E8: one-shot identity image for 0x004EFD6C.
    if ((shared_guard_word() & kFlagReady) == 0) {
        if (engine_func_002c00d4(&shared_guard_word()) != 0) {
            write_identity_image();
        }
    }

    // 0x0012C2EC..0x0012C310: twelve-word image copy into the block.
    const volatile u32* const image = reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    for (u32 index = 0; index < kMatrixWordCount; ++index) {
        field<u32>(block, kMatrixOffset + index * 4) = image[index];
    }

    // 0x0012C314..0x0012C320: set the ready bit and return the block.
    field<u32>(block, kFlagsOffset) |= kFlagReady;
    return block;
}

// DECOMP_FUNC(0x0013cf50, 448)
// Recovered contract (ARM 0x0013CF50..0x0013D10F = 105 instructions through
// `pop {r4, r5, r6, r7, r8, sb, sl, pc}`; 0x0013D0F4..0x0013D10F holds the
// seven-word literal pool 0x40000222, 0x07010000, 0x4E465443, 1.0f, 0.0f,
// 0x00476634 and 0x004EFD6C):
//
//   u8* engine_func_0013cf50(void* allocator, const char* name);
//
//   * r0 (`allocator`) is a context object whose first word is a vtable pointer;
//     slot +0x08 (index 2) is called as
//     `allocator->vtable[2](allocator, size, 4)`.  The pointer and slot are
//     re-loaded from `[allocator]` before each request
//     (0x0013CF6C/0x0013CF70 and 0x0013CFD0/0x0013CFDC), so the first call may
//     replace the allocation entry point used by the second.
//   * r1 (`name`) is an optional NUL-terminated string; only its null test at
//     0x0013CFAC happens before the block header stores.
//   * First request (0x0013CF68..0x0013CF78): (allocator, 0x100, 4) -> block
//     (r4).  The 0x100 bytes at the returned pointer are zeroed by a `strb`
//     post-increment loop that never tests the result, so a null allocation
//     stores through address 0.
//   * Header stores (0x0013CF8C..0x0013CFA0), in store order:
//     block[8] = 0x07010000, block[4] = 0x4E465443, block[0] = 0x40000222.
//     block[0x10] and block[0x14] are then cleared.
//   * Name path (0x0013CFC0..0x0013D008 and the null arm 0x0013D05C..0x0013D060):
//     `length = strlen(name)` (0x002C3290) and
//     `kept = length < 0x100 ? length : 0x100` (unsigned `movlo` at
//     0x0013CFCC); `copy = allocator->vtable[2](allocator, kept + 1, 4)`;
//     `memcpy(copy, name, kept)` (0x002C5FF4); `copy[kept] = 0` is stored
//     unconditionally *before* the null test (0x0013D000), so a null second
//     allocation faults at address `kept` unless that page is writable;
//     block[0x0C] becomes the self-relative link `copy - (block + 0x0C)` when
//     `copy` is non-null and 0 otherwise.  A null `name` stores a zero link and
//     skips the second request entirely.
//   * Fixed image (0x0013D00C..0x0013D050): block[0x20..0x2C] = 0,
//     block[0x30..0x38] = 1.0f (s17), block[0x3C..0x50] = 0.0f (s16).
//   * Guard (0x0013D04C..0x0013D074): 0x00476634 is a lazily-initialised guard
//     word.  When its bit 0 is clear, the Thumb helper 0x002C00D4 (called with
//     `blx`) receives the word's address; it returns 1 only when it observed a
//     zero word and stored 1, and only then is the twelve-word 3x4 identity
//     image at 0x004EFD6C rebuilt (1,0,0,0, 0,1,0,0, 0,0,1,0 through s16/s17).
//   * Image copy (0x0013D0B4..0x0013D0D8): the twelve words at 0x004EFD6C
//     become block[0x84..0xB3] (one eight-word ldm/stm pair, then +0x2C, then
//     +0x20..+0x28).  The block and the shared image never alias in the
//     allocation domain, so the reconstruction copies in word order.
//   * Trailer (0x0013D0DC..0x0013D0E8): block[0x18] |= 1, then return block.
//
// The only caller in the image is 0x0012AB08 inside engine_func_0012aaf4, which
// passes r1 = 0 (the null-name path).  The literal reload of 0x00476634 into r0
// at 0x0013D0AC..0x0013D0B0 is dead (r0 is overwritten at 0x0013D0B4), so it is
// not reproduced.
namespace engine_13cf50 {

// Block layout: only the offsets this body touches (allocation size 0x100).
constexpr u32 kBlockSize = 0x100;          // `mov r6,#0x100` (0x0013CF54)
constexpr u32 kBlockAlign = 4;             // r2 of both allocation requests
constexpr u32 kAllocateSlot = 2;           // `ldr r3,[vtable,#8]`

constexpr u32 kTagOffset = 0x00;
constexpr u32 kTag = 0x40000222;           // literal 0x0013D0F4
constexpr u32 kMagicOffset = 0x04;
constexpr u32 kMagic = 0x4E465443;         // literal 0x0013D0FC
constexpr u32 kVersionOffset = 0x08;
constexpr u32 kVersion = 0x07010000;       // literal 0x0013D0F8
constexpr u32 kNameLinkOffset = 0x0C;      // self-relative name link
constexpr u32 kClear10Offset = 0x10;
constexpr u32 kClear14Offset = 0x14;
constexpr u32 kFlagsOffset = 0x18;         // read-modify-write, +0x18 |= 1
constexpr u32 kFlagReady = 1;
constexpr u32 kClear20Offset = 0x20;
constexpr u32 kClear24Offset = 0x24;
constexpr u32 kClear28Offset = 0x28;
constexpr u32 kClear2COffset = 0x2C;
constexpr u32 kOne30Offset = 0x30;         // 1.0f (s17)
constexpr u32 kOne34Offset = 0x34;         // 1.0f (s17)
constexpr u32 kOne38Offset = 0x38;         // 1.0f (s17)
constexpr u32 kZero3COffset = 0x3C;        // 0.0f (s16)
constexpr u32 kZero40Offset = 0x40;        // 0.0f (s16)
constexpr u32 kZero44Offset = 0x44;        // 0.0f (s16)
constexpr u32 kZero48Offset = 0x48;        // 0.0f (s16)
constexpr u32 kZero4COffset = 0x4C;        // 0.0f (s16)
constexpr u32 kZero50Offset = 0x50;        // 0.0f (s16)
constexpr f32 kOne = 1.0f;                 // literal 0x3F800000 (s17)
constexpr f32 kZero = 0.0f;                // literal 0x00000000 (s16)

// Copy of the shared image: block +0x84..+0xB3, twelve words.
constexpr u32 kMatrixOffset = 0x84;
constexpr u32 kMatrixWordCount = 12;       // 3x4 identity image (0x0013D0B4)

// Name copy.
constexpr u32 kNameCap = 0x100;            // `cmp r0,#0x100` (0x0013CFC8)

// Absolute-address globals loaded from the literal pool.
constexpr u32 kGuardWordAddress = 0x00476634;  // literal 0x0013D108
constexpr u32 kIdentityAddress = 0x004EFD6C;   // literal 0x0013D10C

using AllocateFn = void* (*)(void* context, u32 size, u32 flags);

inline void** vtable_of(void* context) {
    return *reinterpret_cast<void***>(context);
}

// `ldr r0,[allocator]; ldr r3,[r0,#8]` at both request sites.
inline AllocateFn allocate_slot(void* context) {
    return reinterpret_cast<AllocateFn>(vtable_of(context)[kAllocateSlot]);
}

template <typename T>
inline T& field(void* object, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset);
}

// 0x0013D000: `strb r5,[r8,r7]` stores the terminator through the copy pointer
// *before* the following null test.  A null copy therefore faults at address
// `kept` unless that page happens to be writable, in which case the null arm at
// 0x0013D05C stores the zero link.  The store is kept out of line so the
// reconstruction cannot assume the pointer non-null and drop that arm.
__attribute__((noinline)) inline void store_terminator_13cf50(u8* base,
                                                             u32 offset) {
    *reinterpret_cast<volatile u8*>(base + offset) = 0;
}

// 0x00476634: one-shot guard word shared with the battle draw image helper.
inline volatile u32& shared_guard_word() {
    return *reinterpret_cast<volatile u32*>(
        static_cast<uintptr_t>(kGuardWordAddress));
}

// 0x004EFD6C: twelve-word 3x4 identity image, rebuilt once per guard word.
inline void write_identity_image() {
    volatile f32* const image = reinterpret_cast<volatile f32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    image[0] = kOne;   // +0x00
    image[1] = kZero;  // +0x04
    image[2] = kZero;  // +0x08
    image[3] = kZero;  // +0x0C
    image[4] = kZero;  // +0x10
    image[5] = kOne;   // +0x14
    image[6] = kZero;  // +0x18
    image[7] = kZero;  // +0x1C
    image[8] = kZero;  // +0x20
    image[9] = kZero;  // +0x24
    image[10] = kOne;  // +0x28
    image[11] = kZero; // +0x2C
}

}  // namespace engine_13cf50

namespace engine_13cf50_calls {

// 0x002C3290: ARM string length; r0 = text, returns the count before the NUL.
extern "C" u32 engine_func_002c3290(const char* text);

// 0x002C5FF4: ARM byte copy; r0 = destination, r1 = source, r2 = size.
extern "C" void engine_func_002c5ff4(void* destination, const void* source,
                                     u32 size);

// 0x002C00D4: Thumb one-shot guard.  Returns 1 only when it observed a zero
// word and stored 1; a non-zero word returns 0 without writing.
extern "C" u32 engine_func_002c00d4(volatile u32* word);

}  // namespace engine_13cf50_calls

extern "C" u8* engine_func_0013cf50(void* allocator, const char* name) {
    using namespace engine_13cf50;
    using namespace engine_13cf50_calls;

    // 0x0013CF68..0x0013CF78: 0x100-byte block through vtable slot +0x08.
    u8* const block = static_cast<u8*>(
        allocate_slot(allocator)(allocator, kBlockSize, kBlockAlign));

    // 0x0013CF80..0x0013CF88: unconditional zero fill of exactly 0x100 bytes.
    for (u32 index = 0; index < kBlockSize; ++index) {
        block[index] = 0;
    }

    // 0x0013CF8C..0x0013CFA0: three header words, in store order.
    field<u32>(block, kVersionOffset) = kVersion;
    field<u32>(block, kMagicOffset) = kMagic;
    field<u32>(block, kTagOffset) = kTag;

    // 0x0013CFA8..0x0013CFB8: the two cleared words around the name link.
    field<u32>(block, kClear10Offset) = 0;
    field<u32>(block, kClear14Offset) = 0;

    if (name == nullptr) {
        // 0x0013D05C..0x0013D060: no name, no second request.
        field<u32>(block, kNameLinkOffset) = 0;
    } else {
        // 0x0013CFC4..0x0013CFCC: capped length.
        const u32 length = engine_func_002c3290(name);
        const u32 kept = length < kNameCap ? length : kNameCap;

        // 0x0013CFD0..0x0013D004: copy the capped prefix, terminate it, then
        // publish the self-relative link (the terminator precedes the test).
        u8* const copy = static_cast<u8*>(
            allocate_slot(allocator)(allocator, kept + 1, kBlockAlign));
        engine_func_002c5ff4(copy, name, kept);
        store_terminator_13cf50(copy, kept);
        if (copy != nullptr) {
            const uintptr_t copy_address = reinterpret_cast<uintptr_t>(copy);
            const uintptr_t link_address =
                reinterpret_cast<uintptr_t>(block) + kNameLinkOffset;
            field<u32>(block, kNameLinkOffset) =
                static_cast<u32>(copy_address - link_address);
        } else {
            field<u32>(block, kNameLinkOffset) = 0;
        }
    }

    // 0x0013D00C..0x0013D050: cleared words plus the fixed 1.0f/0.0f image.
    field<u32>(block, kClear20Offset) = 0;
    field<u32>(block, kClear24Offset) = 0;
    field<u32>(block, kClear28Offset) = 0;
    field<u32>(block, kClear2COffset) = 0;
    field<f32>(block, kOne30Offset) = kOne;
    field<f32>(block, kOne34Offset) = kOne;
    field<f32>(block, kOne38Offset) = kOne;
    field<f32>(block, kZero3COffset) = kZero;
    field<f32>(block, kZero40Offset) = kZero;
    field<f32>(block, kZero44Offset) = kZero;
    field<f32>(block, kZero48Offset) = kZero;
    field<f32>(block, kZero4COffset) = kZero;
    field<f32>(block, kZero50Offset) = kZero;

    // 0x0013D054..0x0013D0AC: one-shot identity image for 0x004EFD6C.
    if ((shared_guard_word() & kFlagReady) == 0) {
        if (engine_func_002c00d4(&shared_guard_word()) != 0) {
            write_identity_image();
        }
    }

    // 0x0013D0B4..0x0013D0D8: twelve-word image copy into the block.
    const volatile u32* const image = reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(kIdentityAddress));
    for (u32 index = 0; index < kMatrixWordCount; ++index) {
        field<u32>(block, kMatrixOffset + index * 4) = image[index];
    }

    // 0x0013D0DC..0x0013D0E8: set the ready bit and return the block.
    field<u32>(block, kFlagsOffset) |= kFlagReady;
    return block;
}

// DECOMP_FUNC(0x00296a18, 448)
//
// Script VM state/mode transition dispatcher.
//
// Contract:
//   extern "C" u32 script_vm_func_00296a18(u8* ctx, u32 state);
//   * r0 (`ctx`) is the script/event work object; r1 (`state`) is the new
//     state word.  r2, r3 and the caller stack are not read.
//   * The routine snapshots the previous state at `ctx+0x3530`, publishes the
//     new state at `ctx+0x352c`, clears only `+0x3534`, `+0x353C` and
//     `+0x3544` (NOT `+0x3538`/`+0x3540`), drains the signed callback count at
//     `ctx+0x357C`, requests a per-state transition id, and then either returns
//     the re-read state word or performs the state-0x14 teardown sequence.
//   * Return value: `r0` holds the re-read state word on the ordinary return
//     at 0x00296BCC.  The two terminal arms tail-branch (0x00296BB4 and
//     0x00296BC8), so their callee's `r0` becomes the function result.
//
// Recovered behaviour (ARM 0x00296A18..0x00296BCF; 110 instructions, then the
// literal pool at 0x00296BD0 = 0x00003534 and 0x00296BD4 = 0x323232FF):
//   1. 0x00296A2C..0x00296A58: `previous = ctx[0x352C]`;
//      `ctx[0x3530] = previous`; `ctx[0x352C] = state`;
//      `ctx[0x3534] = ctx[0x353C] = ctx[0x3544] = 0` (store order).
//   2. 0x00296A5C..0x00296A84: `count = (s16)ctx[0x357C]`; while the signed
//      count is greater than the zero-based iteration index, call
//      0x002B9008(count) and re-read the halfword.  The callback receives the
//      value from the previous loop test (r0 survives the `mov r4,r8` setup);
//      the exit test is signed (`bgt`) and the count is re-read every time,
//      so a callback that rewrites `ctx+0x357C` changes both the bound and the
//      next argument.  After the loop `ctx[0x357C] = 0` unconditionally.
//   3. 0x00296A88..0x00296AFC: map the state word to a transition id:
//      0x01->0x62, 0x0A->0x9E, 0x0B->0x65, 0x0D->0x66, 0x0E->0xDF,
//      0x0F->0x68, 0x10->0x6A, 0x11->0xE1, 0x12->0x64.  The ARM splits the
//      chain with a signed `bgt` after 0x0E but only equality tests select a
//      value, so the unreachable values fall through identically.
//   4. 0x00296B00..0x00296B14: when mapped, call 0x0029F10C(NULL,
//      0x323232FF) and then 0x002B8B78(id & 0xFF).
//   5. 0x00296B18..0x00296B20: re-read `ctx[0x352C]`; anything other than
//      0x14 is returned directly.
//   6. 0x00296B24..0x00296B7C: for state 0x14 call 0x0029A3C4(0),
//      0x00292F44(0), 0x0029E260(0), 0x0029EB14(0), 0x0029C768(0),
//      0x00292EB0(<r0 left by 0x0029C768>) and 0x00292E94(<r0 left by
//      0x00292EB0>); the last result is compared below.  The pinned
//      0x0029C768 returns its input, so the dead argument to 0x00292EB0 is 0.
//   7. 0x00296B7C..0x00296B8C: when the result is zero, or is unsigned above
//      `*0x002A8A08(result)`, call 0x002954B8(0) and tail-branch to
//      0x002B85BC(3).  The limit lookup is skipped when the result is zero.
//   8. 0x00296B90..0x00296BB4: otherwise store state 0x13, call
//      0x002B8B78(0x90), load `ctx[0x3568]` and tail-branch to
//      0x002971E4(slot, 5).
//
// Unresolved dependencies (all stubbed from their observed contracts in the
// differential test): 0x002B9008, 0x0029F10C, 0x002B8B78, 0x0029A3C4,
// 0x00292F44 (`smt4::ui::StatusDown_SetDisplayMode`), 0x0029E260, 0x0029EB14,
// 0x0029C768, 0x00292EB0, 0x00292E94, 0x002A8A08, 0x002954B8, 0x002971E4 and
// 0x002B85BC.  There are no indirect calls in this body.
namespace script_vm_296a18 {

constexpr u32 kStateOffset = 0x352C;              // current state word
constexpr u32 kPreviousStateOffset = 0x3530;      // old state snapshot
constexpr u32 kClearedWordAOffset = 0x3534;       // zeroed
constexpr u32 kClearedWordBOffset = 0x353C;       // zeroed
constexpr u32 kClearedWordCOffset = 0x3544;       // zeroed
constexpr u32 kResourceSlotOffset = 0x3568;       // pointer handed to 0x002971E4
constexpr u32 kCallbackCountOffset = 0x357C;      // signed halfword drain count

constexpr u32 kActiveState = 0x14;                // teardown state
constexpr u32 kAdvanceState = 0x13;               // state stored on advance
constexpr u32 kAdvanceSound = 0x90;               // 0x002B8B78 request on advance
constexpr u32 kAdvanceSelector = 5;               // 0x002971E4 second argument
constexpr u32 kFinishState = 3;                   // 0x002B85BC request on finish
constexpr u32 kMessageColor = 0x323232FF;         // 0x0029F10C colour literal
constexpr const char* kClearedMessage = nullptr;  // 0x0029F10C empty text

constexpr u32 kState01Id = 0x62;
constexpr u32 kState0AId = 0x9E;
constexpr u32 kState0BId = 0x65;
constexpr u32 kState0DId = 0x66;
constexpr u32 kState0EId = 0xDF;
constexpr u32 kState0FId = 0x68;
constexpr u32 kState10Id = 0x6A;
constexpr u32 kState11Id = 0xE1;
constexpr u32 kState12Id = 0x64;

}  // namespace script_vm_296a18

namespace script_vm_296a18_calls {

// 0x002B9008: signed callback-count decrement; ignores its argument.
extern "C" void camp_func_002b9008(s32 count);
// 0x0029F10C: publish/clear the message text and colour; the text is NULL here.
extern "C" void camp_func_0029f10c(const char* text, u32 color);
// 0x002B8B78: six-slot transition request; the return is ignored here.
extern "C" u32 script_vm_func_002b8b78(u32 request);
// 0x0029A3C4: mode notification (r0 consumed).
extern "C" void script_vm_func_0029a3c4(u32 mode);
// 0x00292F44: smt4::ui::StatusDown_SetDisplayMode (return ignored).
extern "C" void func_00292f44(s32 mode);
// 0x0029E260: camp slot command helper (r0 consumed).
extern "C" void camp_func_0029e260(u32 mode);
// 0x0029EB14: UI slot byte helper (r0 consumed).
extern "C" void ui_func_0029eb14(u32 mode);
// 0x0029C768: stores a byte and leaves r0 equal to its input in the pinned body.
extern "C" void script_vm_func_0029c768(u32 mode);
// 0x00292EB0: interface teardown; its r0 is forwarded to 0x00292E94.
extern "C" u32 script_vm_func_00292eb0(u32 mode);
// 0x00292E94: manager interface lookup; returns the word compared below.
extern "C" u32 script_vm_func_00292e94(u32 value);
// 0x002A8A08: manager pointer provider; ignores its argument, returns
// `[0x0043E2A8]+4 + 0x8C`, whose first word is the unsigned limit.
extern "C" const u32* camp_func_002a8a08(u32 value);
// 0x002954B8: stores the low byte of r0 at manager+0x4CB (return ignored).
extern "C" void script_vm_func_002954b8(u32 value);
// 0x002971E4: script-step routine (tail branch).
extern "C" u32 script_vm_func_002971e4(void* object, s32 index);
// 0x002B85BC: transition request (tail branch).
extern "C" u32 ui_func_002b85bc(u32 request);

}  // namespace script_vm_296a18_calls

extern "C" u32 script_vm_func_00296a18(u8* ctx, u32 state) {
    using namespace script_vm_296a18;
    using namespace script_vm_296a18_calls;

    // 0x00296A2C..0x00296A58: snapshot the old state, publish the new one and
    // clear three words.  `+0x3538` and `+0x3540` are deliberately untouched.
    const u32 previous_state =
        *reinterpret_cast<const volatile u32*>(ctx + kStateOffset);
    *reinterpret_cast<volatile u32*>(ctx + kPreviousStateOffset) = previous_state;
    *reinterpret_cast<volatile u32*>(ctx + kStateOffset) = state;
    *reinterpret_cast<volatile u32*>(ctx + kClearedWordAOffset) = 0;
    *reinterpret_cast<volatile u32*>(ctx + kClearedWordBOffset) = 0;
    *reinterpret_cast<volatile u32*>(ctx + kClearedWordCOffset) = 0;

    // 0x00296A5C..0x00296A84: signed, re-read callback-count drain.  The
    // callback receives the value from the previous test.
    s32 count = *reinterpret_cast<const volatile s16*>(ctx + kCallbackCountOffset);
    if (count > 0) {
        s32 index = 0;
        do {
            camp_func_002b9008(count);
            count =
                *reinterpret_cast<const volatile s16*>(ctx + kCallbackCountOffset);
            ++index;
        } while (count > index);
    }
    *reinterpret_cast<volatile s16*>(ctx + kCallbackCountOffset) = 0;

    // 0x00296A88..0x00296AFC: state -> transition id; equality tests only.
    u32 transition = 0;
    bool has_transition = true;
    switch (state) {
    case 0x01:
        transition = kState01Id;
        break;
    case 0x0A:
        transition = kState0AId;
        break;
    case 0x0B:
        transition = kState0BId;
        break;
    case 0x0D:
        transition = kState0DId;
        break;
    case 0x0E:
        transition = kState0EId;
        break;
    case 0x0F:
        transition = kState0FId;
        break;
    case 0x10:
        transition = kState10Id;
        break;
    case 0x11:
        transition = kState11Id;
        break;
    case 0x12:
        transition = kState12Id;
        break;
    default:
        has_transition = false;
        break;
    }

    // 0x00296B00..0x00296B14: clear the message with the fixed colour and
    // request the mapped transition.
    if (has_transition) {
        camp_func_0029f10c(kClearedMessage, kMessageColor);
        script_vm_func_002b8b78(transition & 0xFFu);
    }

    // 0x00296B18..0x00296B20: re-read the state after those helpers.
    const u32 current =
        *reinterpret_cast<const volatile u32*>(ctx + kStateOffset);
    if (current != kActiveState) {
        return current;
    }

    // 0x00296B24..0x00296B7C: teardown sequence for state 0x14.
    script_vm_func_0029a3c4(0);
    func_00292f44(0);
    camp_func_0029e260(0);
    ui_func_0029eb14(0);
    script_vm_func_0029c768(0);
    const u32 service = script_vm_func_00292eb0(0);
    const u32 value = script_vm_func_00292e94(service);

    // 0x00296B7C..0x00296B8C: zero or above the unsigned manager limit ends
    // the sequence.  The limit lookup is skipped for a zero result.
    if (value == 0 || value > *camp_func_002a8a08(value)) {
        script_vm_func_002954b8(0);
        return ui_func_002b85bc(kFinishState);
    }

    // 0x00296B90..0x00296BB4: advance to state 0x13 and hand the slot to the
    // script-step routine.
    *reinterpret_cast<volatile u32*>(ctx + kStateOffset) = kAdvanceState;
    script_vm_func_002b8b78(kAdvanceSound);
    return script_vm_func_002971e4(
        *reinterpret_cast<void* volatile*>(ctx + kResourceSlotOffset),
        kAdvanceSelector);
}

// DECOMP_FUNC(0x002a043c, 448)
//
// Recovered contract (ARM 0x002A043C..0x002A05E4; the last 20 bytes are the
// literal pool 0x0043DD68, 0x00000962, 0x000003EA, 0x001F643C, 0x0040333C):
//
//   * `work = *(u8**)0x0043DD68` (the camp manager block); `config` is the
//     byte block returned by 0x002A0FAC.  No argument is read; the routine
//     returns void (r0 on return is incidental).
//   * 0x002A0448..0x002A047C: three AsdMem_Zero(ptr, size) calls, in order:
//     work+0x5C0/0x962, work+0xF22/0x70, work+0xF92/0x3EA.  (AsdMem_Zero is
//     2-argument; r2 at the first call is caller leftover and unused.)
//   * 0x002A0480..0x002A053C: 0x4B1 candidate slots (u16 index, 0..0x4B0
//     inclusive, unsigned bound).  Per slot `i`:
//       - skip when 0x0029ED44(*work, (u16)i) is zero (its first argument is
//         loaded from work+0 and ignored by the callee);
//       - `entry = 0x002B9364(i)` is dereferenced unconditionally;
//       - `id = *(u16*)entry`; skip when 0x0029ED08(id)==0 AND
//         0x0029EC6C(id)==0 (both zero);
//       - when the signed-16 word config+0x24 is zero or equals entry[2],
//         append `id` (u16) at work+0x5C0 + 2*count_a and bump count_a;
//       - when 0x0029D080(work+0xF22, (s32)count_b, entry[2])==0, append the
//         zero-extended byte entry[2] (u16) at work+0xF22+2*count_b and bump
//         count_b.
//   * 0x002A0540..0x002A0550: 0x002B7F08(work+0x5C0, (s32)count_a, 2,
//     0x001F643C) sorts the candidate array (Thumb qsort-shaped entry).
//   * 0x002A0554..0x002A05CC: 0x1F5 skill slots (u16 index, 0..0x1F4
//     inclusive, unsigned bound).  Per slot `i`:
//       - `info = 0x0029EC14(i)`; skip when null or when
//         (info[3] & 0x20)==0;
//       - re-read the signed byte config+0x31 each iteration; when it is
//         non-negative, skip unless `((u32*)0x0040333C)[selector]` equals
//         info[2] (word table entry versus zero-extended byte);
//       - skip when 0x001A14E4((s32)i)==0;
//       - otherwise append (u16)i at work+0xF92+2*count_c, bump count_c.
//   * 0x002A05D0..0x002A05E0: store counts after the loops, in this order:
//     u32 at work+0x1384 = count_c, u32 at work+0x137C = count_a, u32 at
//     work+0x1380 = count_b.  All three loop bounds include their limit.
//
// Unresolved helpers (declared below, not reconstructed here): 0x002A0FAC,
// 0x0029ED44, 0x002B9364, 0x0029ED08, 0x0029EC6C, 0x0029D080, 0x002B7F08,
// 0x0029EC14, 0x001A14E4.  No indirect calls.

namespace func_2a043c {

// Literal pool of the original body.
constexpr u32 kManagerSlot = 0x0043DD68;       // 0x0043DD68: camp manager ptr
constexpr u32 kEntryCount = 0x962;             // first AsdMem_Zero size
constexpr u32 kUniqueSlotBytes = 0x70;         // second AsdMem_Zero size
constexpr u32 kSkillSlotBytes = 0x3EA;         // third AsdMem_Zero size
constexpr u32 kComparator = 0x001F643C;        // qsort comparator entry
constexpr u32 kSelectorTable = 0x0040333C;     // u32 table, signed-byte index

// Manager-block layout touched by this routine.
constexpr u32 kCandidateArray = 0x5C0;         // u16[0x4B1]
constexpr u32 kUniqueByteArray = 0xF22;        // u16[0x38]
constexpr u32 kSkillArray = 0xF92;             // u16[0x1F5]
constexpr u32 kCandidateCount = 0x137C;        // u32
constexpr u32 kUniqueByteCount = 0x1380;       // u32
constexpr u32 kSkillCount = 0x1384;            // u32

// Configuration-block fields read by this routine (block + offset).
constexpr u32 kConfigSelectedCategory = 0x24;  // signed 16-bit
constexpr u32 kConfigSortSelector = 0x31;      // signed 8-bit

// Entry layout reported by the ARM bodies of the callees.
constexpr u32 kEntryId = 0x00;                 // u16
constexpr u32 kEntryCategory = 0x02;           // u8
constexpr u32 kInfoFlags = 0x03;               // u8
constexpr u8 kInfoAccepted = 0x20;

constexpr u32 kCandidateLimit = 0x4B0;         // `cmp r4,#0x4b0` inclusive
constexpr u32 kSkillLimit = 0x1F4;             // `cmp r4,#0x1f4` inclusive
constexpr s32 kSortElementSize = 2;            // `mov r2,#2`

}  // namespace func_2a043c

// Direct callees of 0x002A043C.  engine_func_002c4b30 (AsdMem_Zero) is already
// declared above in this translation unit.
extern "C" u8* camp_func_002a0fac();
extern "C" u32 camp_func_0029ed44(void* context, u16 id);
extern "C" u8* camp_func_002b9364(u32 id);
extern "C" u32 camp_func_0029ed08(u32 id);
extern "C" u32 ui_func_0029ec6c(u32 entity_id);
extern "C" u32 camp_func_0029d080(const u16* values, s32 count, u16 value);
extern "C" void camp_func_002b7f08(void* base, s32 count, s32 element_size,
                                   void* compare);
extern "C" const u8* func_0029ec14(u32 skill_id);
extern "C" u32 camp_func_001a14e4(s32 index);

extern "C" void camp_func_002a043c() {
    using namespace func_2a043c;

    u8* const work = *reinterpret_cast<u8**>(kManagerSlot);
    u8* const config = camp_func_002a0fac();

    // 0x002A0448..0x002A047C: clear the three slot arrays.
    engine_func_002c4b30(work + kCandidateArray, kEntryCount);
    engine_func_002c4b30(work + kUniqueByteArray, kUniqueSlotBytes);
    engine_func_002c4b30(work + kSkillArray, kSkillSlotBytes);

    u16* const candidates =
        reinterpret_cast<u16*>(work + kCandidateArray);
    u16* const unique_bytes =
        reinterpret_cast<u16*>(work + kUniqueByteArray);
    u16* const skills = reinterpret_cast<u16*>(work + kSkillArray);

    // 0x002A0480..0x002A053C: collect candidate ids and their unique bytes.
    u32 candidate_count = 0;
    u32 unique_byte_count = 0;
    for (u32 i = 0; i <= kCandidateLimit; ++i) {
        if (camp_func_0029ed44(*reinterpret_cast<void**>(work),
                               static_cast<u16>(i)) == 0) {
            continue;
        }

        const u8* const entry = camp_func_002b9364(i);
        const u16 entry_id = *reinterpret_cast<const u16*>(entry + kEntryId);
        if (camp_func_0029ed08(entry_id) == 0 &&
            ui_func_0029ec6c(entry_id) == 0) {
            continue;
        }

        // Re-read the signed category filter on every iteration, as the
        // original does at 0x002A04D8.
        const s16 selected_category =
            *reinterpret_cast<const s16*>(config + kConfigSelectedCategory);
        const u8 category = entry[kEntryCategory];
        // Signed 16-bit word compared for equality against a zero-extended
        // byte; both operand widths are preserved.
        if (selected_category == 0 || selected_category == category) {
            candidates[candidate_count] = entry_id;
            ++candidate_count;
        }
        if (camp_func_0029d080(unique_bytes,
                               static_cast<s32>(unique_byte_count),
                               category) == 0) {
            unique_bytes[unique_byte_count] = category;
            ++unique_byte_count;
        }
    }

    // 0x002A0540..0x002A0550: sort the candidate ids in place.
    camp_func_002b7f08(
        candidates, static_cast<s32>(candidate_count), kSortElementSize,
        reinterpret_cast<void*>(static_cast<uintptr_t>(kComparator)));

    // 0x002A0554..0x002A05CC: collect accepted skill ids.
    u32 skill_count = 0;
    for (u32 i = 0; i <= kSkillLimit; ++i) {
        const u8* const info = func_0029ec14(i);
        if (info == nullptr || (info[kInfoFlags] & kInfoAccepted) == 0) {
            continue;
        }

        // Re-read the signed selector on every iteration, as the original does.
        const s8 selector =
            *reinterpret_cast<const s8*>(config + kConfigSortSelector);
        if (selector >= 0) {
            const u32* const table =
                reinterpret_cast<const u32*>(kSelectorTable);
            if (table[selector] != info[kEntryCategory]) {
                continue;
            }
        }

        if (camp_func_001a14e4(static_cast<s32>(i)) == 0) {
            continue;
        }
        skills[skill_count] = static_cast<u16>(i);
        ++skill_count;
    }

    // 0x002A05D0..0x002A05E0: publish the three collected counts.
    *reinterpret_cast<u32*>(work + kSkillCount) = skill_count;
    *reinterpret_cast<u32*>(work + kCandidateCount) = candidate_count;
    *reinterpret_cast<u32*>(work + kUniqueByteCount) = unique_byte_count;
}

// ---------------------------------------------------------------------------
// 0x002A37DC -- AsdPart_SetColor(part, color)
//
// Stores the packed 0xAARRGGBB color at part+0x64, stages its four normalized
// channels (A, R, G, B) in the shared 0x004EA81C render block, then walks the
// child list at part+0x8C through the +0xAC next links.  For every child it
// multiplies the child's normalized color by the parent's staged tint and hands
// the re-quantized packed color to the per-type hook at 0x00464110 entry +0x30.
// There are no direct calls: every call is the indirect table slot below.
//
// Recovered contract (ARM 0x002A37DC..0x002A398B, literal pool at
// 0x002A398C..0x002A399B: 1/255, 0x004EA81C, 255.0f, 0x00464110):
//   * r0 = part, r1 = packed color (u32, no signed interpretation).  r2/r3 are
//     scratch at entry and are not read.  `str r1,[r0,#0x64]` at 0x002A37FC is
//     the only head-field write; the children themselves are not modified.
//   * 0x002A37E0..0x002A383C: the lane order is byte 0 (bits 31..24) first,
//     then bits 23..16, bits 15..8, bits 7..0; each byte is zero-extended,
//     `vcvt.f32.u32`'d, multiplied by the float literal 0x3B808081
//     (=1.0f/255.0f) and stored as {A,R,G,B} at 0x004EA81C+0x100.  Probes with
//     single-lane parents (0xFF000000/0x00FF0000/0x0000FF00/0x000000FF) and a
//     0x01020304 child reproduce lanes {1,2,3,4}.
//   * 0x002A3840: the child list head is read once.  A null head returns
//     immediately (`vpop`/`pop` at 0x002A3984).
//   * 0x002A3854..0x002A38C4: per child, the same normalization of the child
//     color at +0x64 lands at +0x100 and the parent tint is re-stored at
//     +0x110 (it is not mutated, so it is the same four floats every pass).
//   * 0x002A38C8..0x002A3904: the four products +0x100[i] * +0x110[i] are
//     written back to +0x100.
//   * 0x002A3908..0x002A3954: each product is multiplied by 255.0f
//     (0x437F0000) and converted with `vcvt.u32.f32` (round toward zero), then
//     re-packed as (lane0<<24)|(lane1<<16)|(lane2<<8)|lane3 with every byte
//     masked to 0xFF; a white parent therefore round-trips 0x01020304.
//   * 0x002A3958..0x002A3974: the type index is the zero-extended u16 at
//     instance+4; the entry is at 0x00464110 + index*0x44 and the slot at
//     +0x30.  A null slot is skipped; otherwise the slot is called as
//     hook(instance->context, packed) with r0 = u32 at instance+8 and
//     r1 = the packed color.  The return value is ignored.
//   * 0x002A3978..0x002A3980: `next` at child+0xAC is reloaded after the hook,
//     so a hook may safely rewrite the link.  A child's own +0x8C list is
//     never traversed.
//   * Return type is void.  On the empty-list path r0 still holds `part`,
//     which is residual register state rather than a contract value.
//
// The f32 sequence (byte -> f32 -> *1/255 -> *parent -> *255 -> truncate) is
// kept operation-for-operation so the truncation boundaries agree with the
// original VFP code.  The hook signature is inferred from the only slot this
// routine uses; the concrete targets are runtime data in the 0x00464110 table.
// ---------------------------------------------------------------------------

namespace asd_part_color_002a37dc {

struct Vec4 {
    f32 value[4];
};

/** Effect-part instance hung off a node at +0x90. */
struct PartInstance {
    u8  pad_00[0x04];
    u16 type;                   // +0x04: `ldrh r2,[r0,#4]`
    u8  pad_06[0x02];
    void* context;              // +0x08: hook r0 argument
};
static_assert(offsetof(PartInstance, type) == 0x04);
static_assert(offsetof(PartInstance, context) == 0x08);

/** One effect-part node (the manager itself or a child in the +0x8C list). */
struct PartNode {
    u8  pad_00[0x64];
    u32 color;                  // +0x64: `str r1,[r0,#0x64]` / `ldr r3,[r4,#0x64]`
    u8  pad_68[0x24];           // +0x68..+0x8C
    PartNode* children;         // +0x8C: `ldr r4,[r0,#0x8c]`
    PartInstance* instance;     // +0x90: `ldr r0,[r4,#0x90]`
    u8  pad_94[0x18];           // +0x94..+0xAC
    PartNode* next;             // +0xAC: `ldr r4,[r4,#0xac]`
};
static_assert(offsetof(PartNode, color) == 0x64);
static_assert(offsetof(PartNode, children) == 0x8C);
static_assert(offsetof(PartNode, instance) == 0x90);
static_assert(offsetof(PartNode, next) == 0xAC);

/** One 0x44-byte entry of the effect-type table at 0x00464110. */
struct TypeEntry {
    u8 pad_00[0x30];
    void (*set_color)(void* context, u32 color);   // +0x30
    u8 pad_34[0x10];                               // +0x34..+0x44
};
static_assert(offsetof(TypeEntry, set_color) == 0x30);
static_assert(sizeof(TypeEntry) == 0x44);

/** Vector/color slots of the 0x004EA81C scratch block. */
struct RenderState {
    u8   pad_000[0x100];
    Vec4 vector;                // +0x100: current normalized color
    Vec4 color;                 // +0x110: staged parent tint
};
static_assert(offsetof(RenderState, vector) == 0x100);
static_assert(offsetof(RenderState, color) == 0x110);

constexpr f32 kColorInv255  = 1.0f / 255.0f;  // 0x3B808081 literal
constexpr f32 kColorScale255 = 255.0f;        // 0x437F0000 literal
constexpr u32 kColorByteMask = 0xFFu;
constexpr u32 kTypeTableBase = 0x00464110u;   // literal 0x00464110
constexpr u32 kTypeStride = 0x44;             // index*17 then lsl #2
constexpr u32 kRenderStateBase = 0x004EA81Cu; // literal 0x004ea81c

inline RenderState& render_state() {
    return *reinterpret_cast<RenderState*>(kRenderStateBase);
}

inline TypeEntry* type_entry(u32 index) {
    return reinterpret_cast<TypeEntry*>(kTypeTableBase + index * kTypeStride);
}

// 0x002A37E0..0x002A383C / 0x002A3864..0x002A38B0: {A,R,G,B} in 0..1,
// lane i holding byte i counted from the most significant byte.
inline Vec4 normalize_color(u32 color) {
    Vec4 out;
    out.value[0] = static_cast<f32>(color >> 24) * kColorInv255;            // A
    out.value[1] = static_cast<f32>((color >> 16) & kColorByteMask) *
                   kColorInv255;                                           // R
    out.value[2] = static_cast<f32>((color >> 8) & kColorByteMask) *
                   kColorInv255;                                           // G
    out.value[3] = static_cast<f32>(color & kColorByteMask) *
                   kColorInv255;                                           // B
    return out;
}

// 0x002A3908..0x002A3954: scale by 255, truncate, pack as 0xAARRGGBB.
inline u32 pack_color(const Vec4& color) {
    const u32 a = static_cast<u32>(color.value[0] * kColorScale255);
    const u32 r = static_cast<u32>(color.value[1] * kColorScale255);
    const u32 g = static_cast<u32>(color.value[2] * kColorScale255);
    const u32 b = static_cast<u32>(color.value[3] * kColorScale255);
    return ((a & kColorByteMask) << 24) | ((r & kColorByteMask) << 16) |
           ((g & kColorByteMask) << 8) | (b & kColorByteMask);
}

}  // namespace asd_part_color_002a37dc

// DECOMP_FUNC(0x002a37dc, 448)
extern "C" void engine_func_002a37dc(void* part_raw, u32 color) {
    using namespace asd_part_color_002a37dc;

    PartNode* const self = static_cast<PartNode*>(part_raw);

    // 0x002A37FC: the packed color is published before anything else.
    self->color = color;

    // 0x002A37E0..0x002A383C: normalized parent tint in the render block.
    const Vec4 parent = normalize_color(color);
    RenderState& state = render_state();
    state.vector = parent;

    // 0x002A3840/0x002A3984: the head is loaded once; a null head returns.
    for (PartNode* node = self->children; node != nullptr; node = node->next) {
        const u32 child_color = node->color;

        // 0x002A3854..0x002A38C4: stage the child color and the parent tint.
        state.vector = normalize_color(child_color);
        state.color = parent;

        // 0x002A38C8..0x002A3904: per-component product stays at +0x100.
        for (u32 i = 0; i < 4; ++i) {
            state.vector.value[i] *= state.color.value[i];
        }

        // 0x002A3908..0x002A3954: truncating re-quantization to 0xAABBGGRR.
        const u32 packed = pack_color(state.vector);

        // 0x002A3958..0x002A3974: per-type color hook; null slots are skipped.
        PartInstance* const instance = node->instance;
        const TypeEntry* const type = type_entry(instance->type);
        if (type->set_color != nullptr) {
            type->set_color(instance->context, packed);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x002ADC74 -- synchronous service request plus callback-wrapper construction
//
// The routine obtains a 0x130-byte record from the shared engine context, sends
// a two-buffer IPC-style request through func_002b5d70, wraps the returned reply
// handle in a pooled callback object (vtable 0x00420998) and hands the record,
// the wrapper and five trailing parameters to ui_func_00145e9c.  Every failure
// releases what was built so far and leaves `*out` untouched; only full success
// publishes the record through `*out` and returns 0.
//
// Recovered contract (ARM 0x002ADC74..0x002ADE33, 107 instructions; the final
// five words are the literal pool 0x0044E650, 0x2345678A, 0xD8604659,
// 0x004D4358, 0x00420998):
//   * r0 = u32* out; r1 = descriptor pointer; r2 = arg3, r3 = arg4; the stack
//     carries arg5, arg6 and arg7 at [sp], [sp+4], [sp+8]
//     (0x002ADC8C..0x002ADC90).
//   * 0x002ADC94..0x002ADC9C: engine_func_00146284() reads no argument register
//     (it overwrites r0-r3 before using them) and returns the shared context;
//     null returns 0xD8604659 with `*out` untouched.
//   * 0x002ADCA0..0x002ADCB4: engine_func_002c4b30(shared, 0x130) zeroes the
//     record, then func_0014636c(shared) initialises it and returns its own
//     argument.  The pinned callee therefore never returns null, but the branch
//     is kept because the original tests r0.
//   * 0x002ADCC4..0x002ADD4C: the request buffers are staged in the frame.
//     0x10 bytes at sp+0x60 = {descriptor[0], descriptor[1], selector, arg3};
//     0x14 bytes at sp+0x48 = {0, descriptor[3], 0, 0, 0}.  selector is
//     `(descriptor[2] & 0xFF) | 0xFFFFFF00`: `bic ip,ip,#0xff` clears the low
//     byte of r12, which still holds the 0xFFFFFFFF last written by
//     func_0014636c (`mvn ip,#0` at 0x001463EC), so the fill is a fixed
//     constant in this build and is materialised directly here.  0x0044E650 is
//     the absolute base of the shared block; its +0x10 word is the handle whose
//     address is passed as func_002b5d70's first argument.
//   * 0x002ADD50: func_002b5d70(&handle, &reply, 0, 0x2345678A, 2, &command,
//     0x10, 2, &request, 0x14, 1, 0).  Only the sign of the returned value is
//     tested; non-negative values continue, negative values release the record
//     through vtable+0x30 and are returned unchanged.
//   * 0x002ADD6C..0x002ADD8C: engine_func_002b5d0c(0x004D4358) returns a pooled
//     wrapper or null.  On success its first two words are overwritten with the
//     0x00420998 vtable and the reply handle.  On null the raw `svc #0x23`
//     executes with the reply in r0 before the record is released, and the same
//     error status is returned.
//   * 0x002ADD90..0x002ADDA4: ui_func_00145e9c(record, wrapper, arg3, arg4,
//     arg5, arg6, arg7): four register arguments and three stack words.  A
//     negative status releases the wrapper through vtable+0x2C, then the record
//     through vtable+0x30, and returns the status unchanged.
//   * 0x002ADE00..0x002ADE10: a non-negative status stores the record at `*out`
//     and returns 0.
//
// Indirect calls: the two vtable slots above.  Their concrete targets are
// runtime data (0x00420998 is the wrapper vtable) and were not reconstructed.
// ---------------------------------------------------------------------------

namespace engine_adc74 {

constexpr u32 kSharedBlockPointer = 0x0044E650;  // literal 0x0044E650
constexpr u32 kSharedHandleOffset = 0x10;        // `ldr r6,[r6,#0x10]`
constexpr u32 kCallbackPool = 0x004D4358;        // literal 0x004D4358
constexpr u32 kCallbackVtable = 0x00420998;      // literal 0x00420998
constexpr u32 kRequestMagic = 0x2345678A;        // literal 0x2345678A
constexpr u32 kErrorStatus = 0xD8604659;         // literal 0xD8604659
constexpr u32 kSelectorFill = 0xFFFFFF00;        // `bic ip,ip,#0xff`, ip=-1
constexpr u32 kRecordSize = 0x130;               // `mov r1,#0x130`
constexpr u32 kCommandBytes = 0x10;              // sp+0x60 buffer size
constexpr u32 kRequestBytes = 0x14;              // sp+0x48 buffer size
constexpr u32 kBufferCountA = 2;                 // `mov r3,#2` -> [sp]
constexpr u32 kBufferCountB = 2;                 // `str r3,[sp,#0xc]`
constexpr u32 kBufferCountC = 1;                 // `mov r7,#1` -> [sp,#0x18]
constexpr u32 kCallbackReleaseSlot = 0x2C / 4;   // vtable+0x2C
constexpr u32 kRecordReleaseSlot = 0x30 / 4;     // vtable+0x30

// 0x10-byte staging block at sp+0x60 (size passed to func_002b5d70).
struct ServiceCommand {
    u32 field_0;
    u32 field_4;
    u32 selector;
    u32 arg3;
};

// 0x14-byte staging block at sp+0x48 (size passed to func_002b5d70).
struct ServiceRequest {
    u32 zero_0;
    u32 field_c;
    u32 zero_1;
    u32 zero_2;
    u32 zero_3;
};

// Wrapper returned by engine_func_002b5d0c; both words are overwritten here.
struct CallbackWrapper {
    const void* vtable;
    u32 handle;
};

}  // namespace engine_adc74

// Direct callees.  engine_func_002c4b30 (AsdMem_Zero) is declared above.
extern "C" void* engine_func_00146284();
extern "C" void* func_0014636c(void* record);
extern "C" s32 func_002b5d70(const u32* handle_slot, u32* reply, u32 zero_low,
                             u32 magic, u32 count_a, const void* command,
                             u32 command_size, u32 count_b, const void* request,
                             u32 request_size, u32 count_c, u32 zero_high);
extern "C" void* engine_func_002b5d0c(void* pool);
extern "C" s32 ui_func_00145e9c(void* record, void* callback, u32 arg2,
                                u32 arg3, u32 arg4, u32 arg5, u32 arg6);
// 0x002ADDD4 is a raw `svc #0x23` in the original with the reply handle in r0.
// The kernel service itself is outside this module; the call stays explicit so
// the argument and its place in the sequence are preserved.
extern "C" void engine_svc_002addd4(u32 reply);

namespace {

using VirtualFn = void (*)(void*);

// `ldr r0,[object]; ldr r1,[r0,#slot]; mov r0,object; blx r1`.
void CallVirtualSlot(void* object, u32 slot) {
    VirtualFn* const vtable = *reinterpret_cast<VirtualFn**>(object);
    vtable[slot](object);
}

}  // namespace

extern "C" u32 engine_func_002adc74(u32* out, const u32* descriptor, u32 arg3,
                                    u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    using namespace engine_adc74;

    // 0x002ADC94..0x002ADC9C: shared-context getter, then the null gate.
    void* const shared = engine_func_00146284();
    if (shared == nullptr) {
        return kErrorStatus;
    }

    // 0x002ADCA0..0x002ADCB4: zero the record, then construct it.
    engine_func_002c4b30(shared, kRecordSize);
    void* const record = func_0014636c(shared);
    if (record == nullptr) {
        return kErrorStatus;
    }

    // 0x002ADCC4..0x002ADD0C: stage both request buffers.
    ServiceCommand command;
    command.field_0 = descriptor[0];
    command.field_4 = descriptor[1];
    command.selector = (descriptor[2] & 0xFFu) | kSelectorFill;
    command.arg3 = arg3;

    ServiceRequest request;
    request.zero_0 = 0;
    request.field_c = descriptor[3];
    request.zero_1 = 0;
    request.zero_2 = 0;
    request.zero_3 = 0;

    u32 handle =
        *reinterpret_cast<const u32*>(kSharedBlockPointer + kSharedHandleOffset);

    // 0x002ADD10..0x002ADD50: send the request; the reply lands in `reply`.
    u32 reply = 0;
    const s32 request_status = func_002b5d70(
        &handle, &reply, 0, kRequestMagic, kBufferCountA, &command,
        kCommandBytes, kBufferCountB, &request, kRequestBytes, kBufferCountC, 0);
    if (request_status < 0) {
        // 0x002ADD60 -> 0x002ADDDC..0x002ADDFC: release the record only.
        CallVirtualSlot(record, kRecordReleaseSlot);
        return static_cast<u32>(request_status);
    }

    // 0x002ADD6C..0x002ADD80: allocate the pooled callback wrapper.
    CallbackWrapper* const wrapper = static_cast<CallbackWrapper*>(
        engine_func_002b5d0c(reinterpret_cast<void*>(kCallbackPool)));
    if (wrapper == nullptr) {
        // 0x002ADDD0..0x002ADDD8: raw svc with the reply, then release the record.
        engine_svc_002addd4(reply);
        CallVirtualSlot(record, kRecordReleaseSlot);
        return kErrorStatus;
    }

    // 0x002ADD84..0x002ADD8C: publish the vtable and the reply handle.
    wrapper->vtable = reinterpret_cast<const void*>(kCallbackVtable);
    wrapper->handle = reply;

    // 0x002ADD90..0x002ADDA4: hand the record and wrapper to the init routine.
    const s32 init_status =
        ui_func_00145e9c(record, wrapper, arg3, arg4, arg5, arg6, arg7);
    if (init_status < 0) {
        // 0x002ADDB8..0x002ADDCC: release the wrapper, then the record.
        CallVirtualSlot(wrapper, kCallbackReleaseSlot);
        CallVirtualSlot(record, kRecordReleaseSlot);
        return static_cast<u32>(init_status);
    }

    // 0x002ADDE4..0x002ADE14: full success publishes the record through `*out`.
    *out = static_cast<u32>(reinterpret_cast<std::uintptr_t>(record));
    return 0;
}

// ---------------------------------------------------------------------------
// 0x0033D164 -- camp menu panel geometry initialiser
//
// Reads the layout records for group 0x14 through the indexed resolver
// camp_func_002bf6d0 and converts each record's signed 16-bit pair
// (offsets +8/+0xA = s16[4]/s16[5]) to floats in the panel block:
//   * four item icon points (nodes 0x59..0x5C and 0x5D..0x60),
//   * one point from node 0x61,
//   * three tab points (nodes 0x64, 0x63, 0x62),
//   * four item positions (nodes 0x65..0x68),
//   * two label Y values (node 0x6A -> +0x38C, node 0x69 -> +0x388).
// It then extrapolates one X value from the last two tab points, clears the
// first 0x2F4 bytes of the panel through engine_func_002c4b30, and installs the
// idle state (counts 0/-1/-1, scale 4.0f, state 4, remaining floats 0.0f).
//
// Recovered contract (ARM 0x0033D164..0x0033D31B, 110 instructions + literal
// pool 0x00000000/0x40800000):
//   * r0 = panel pointer; r1-r3 unread; returns r0 = 4 in every path.
//   * All 18 resolver calls pass group 0x14 and the node indices listed above,
//     in that exact order; the returned s16[4]/s16[5] pairs are sign-extended
//     and converted with vcvt.f32.s32.
//   * 0x0033D2E0..0x0033D2E4: engine_func_002c4b30(panel, 0x2F4) -- the
//     zero-fill happens after every float store, so bytes 0x000..0x2F3 are
//     cleared and bytes 0x2F4.. are written afterwards.
//   * 0x0033D2EC..0x0033D314 write -1 to +0x2F8/+0x2FC, 0 to +0x2F4, 0.0f to
//     +0x398/+0x39C/+0x3A0, 4.0f to +0x394 and 4 to +0x390; the trailing 0.0f
//     and 4.0f literals live at 0x0033D31C/0x0033D320.
//
// Unresolved: the meaning of the layout table entries and of the panel fields
// is not established beyond the accesses above; no null check is made for the
// resolver result (a null result faults on the first s16 load).
// ---------------------------------------------------------------------------
namespace camp_layout_0033d164 {

constexpr u32 kLayoutGroup = 0x14;  // r0 of every camp_func_002bf6d0 call
constexpr u32 kPanelSize   = 0x2F4; // engine_func_002c4b30 clear length

struct Vec2 {
    f32 x;
    f32 y;
};

// One icon: two layout nodes contribute the two inner point pairs.
struct ItemIcon {
    Vec2 first;   // node i+0x59 -> +0x328/+0x32C
    Vec2 second;  // node i+0x5D -> +0x330/+0x334
};

/** Camp menu panel block written by this routine (offsets from the ARM data). */
struct Panel {
    u8  pad_000[0x2F4];
    s32 item_count;             // +0x2F4
    s32 column_count_a;         // +0x2F8
    s32 column_count_b;         // +0x2FC
    Vec2 title_point;           // +0x300: node 0x61
    Vec2 tab_point[3];          // +0x308: nodes 0x64, 0x63, 0x62
    Vec2 tab_end;               // +0x320: extrapolated x, copied y
    ItemIcon icon[4];           // +0x328: nodes i+0x59 and i+0x5D
    Vec2 item_position[4];      // +0x368: nodes 0x65..0x68
    Vec2 label_origin;          // +0x388: y of node 0x69 (+0x388), node 0x6A (+0x38C)
    s32 state;                  // +0x390
    f32 scale;                  // +0x394
    f32 fade;                   // +0x398
    f32 progress;               // +0x39C
    f32 offset;                 // +0x3A0
};
static_assert(offsetof(Panel, item_count) == 0x2F4);
static_assert(offsetof(Panel, column_count_a) == 0x2F8);
static_assert(offsetof(Panel, column_count_b) == 0x2FC);
static_assert(offsetof(Panel, title_point) == 0x300);
static_assert(offsetof(Panel, tab_point) == 0x308);
static_assert(offsetof(Panel, tab_end) == 0x320);
static_assert(offsetof(Panel, icon) == 0x328);
static_assert(offsetof(Panel, item_position) == 0x368);
static_assert(offsetof(Panel, label_origin) == 0x388);
static_assert(offsetof(Panel, state) == 0x390);
static_assert(offsetof(Panel, scale) == 0x394);
static_assert(offsetof(Panel, fade) == 0x398);
static_assert(offsetof(Panel, progress) == 0x39C);
static_assert(offsetof(Panel, offset) == 0x3A0);
static_assert(sizeof(Panel) == 0x3A4);

constexpr u32 kIdleState = 4;    // 0x0033D30C `mov r0, #4`
constexpr f32 kIdleScale = 4.0f; // 0x40800000 literal at 0x0033D320

extern "C" u8* camp_func_002bf6d0(u32 group, u32 node_index);

// 0x0033D17C/0x0033D194: the resolver result is consumed as an s16 array whose
// elements 4 and 5 (byte offsets +8/+0xA) are the point pair.
inline const s16* layout_node(u32 node_index) {
    return reinterpret_cast<const s16*>(
        camp_func_002bf6d0(kLayoutGroup, node_index));
}

}  // namespace camp_layout_0033d164

extern "C" void engine_func_002c4b30(void* ptr, u32 size);

// DECOMP_FUNC(0x0033d164, 448)
extern "C" u32 camp_func_0033d164(void* panel_raw) {
    using namespace camp_layout_0033d164;

    Panel* const self = static_cast<Panel*>(panel_raw);

    // 0x0033D170..0x0033D1D4: four icons, each from two adjacent layout nodes.
    for (u32 i = 0; i < 4; ++i) {
        const s16* const first = layout_node(i + 0x59u);
        self->icon[i].first.x = static_cast<f32>(first[4]);
        self->icon[i].first.y = static_cast<f32>(first[5]);

        const s16* const second = layout_node(i + 0x5Du);
        self->icon[i].second.x = static_cast<f32>(second[4]);
        self->icon[i].second.y = static_cast<f32>(second[5]);
    }

    // 0x0033D1D8..0x0033D204: single title point from node 0x61.
    const s16* const title = layout_node(0x61u);
    self->title_point.x = static_cast<f32>(title[4]);
    self->title_point.y = static_cast<f32>(title[5]);

    // 0x0033D208..0x0033D240: three tab points from nodes 0x64, 0x63, 0x62.
    for (u32 i = 0; i < 3; ++i) {
        const s16* const tab = layout_node(0x64u - i);
        self->tab_point[i].x = static_cast<f32>(tab[4]);
        self->tab_point[i].y = static_cast<f32>(tab[5]);
    }

    // 0x0033D244..0x0033D260: copy the last tab Y and extrapolate its X one
    // tab spacing further: (last_x - middle_x) + last_x.
    const f32 middle_x = self->tab_point[1].x;
    const f32 last_x = self->tab_point[2].x;
    self->tab_end.y = self->tab_point[2].y;
    self->tab_end.x = (last_x - middle_x) + last_x;

    // 0x0033D264..0x0033D29C: four item positions from nodes 0x65..0x68.
    for (u32 i = 0; i < 4; ++i) {
        const s16* const position = layout_node(i + 0x65u);
        self->item_position[i].x = static_cast<f32>(position[4]);
        self->item_position[i].y = static_cast<f32>(position[5]);
    }

    // 0x0033D2A0..0x0033D2C0: node 0x6A supplies only its Y to +0x38C.
    const s16* const label_b = layout_node(0x6Au);
    self->label_origin.y = static_cast<f32>(label_b[5]);

    // 0x0033D2C4..0x0033D2E0: node 0x69 supplies only its Y to +0x388.
    const s16* const label_a = layout_node(0x69u);
    self->label_origin.x = static_cast<f32>(label_a[5]);

    // 0x0033D2E0..0x0033D2E4: clear bytes 0x000..0x2F3 (the geometry above is
    // outside this range and survives).
    engine_func_002c4b30(self, kPanelSize);

    // 0x0033D2E4..0x0033D318: install the idle state.
    self->column_count_a = -1;   // +0x2F8
    self->item_count = 0;        // +0x2F4
    self->column_count_b = -1;   // +0x2FC
    self->fade = 0.0f;           // +0x398
    self->progress = 0.0f;       // +0x39C
    self->offset = 0.0f;         // +0x3A0
    self->scale = kIdleScale;    // +0x394
    self->state = kIdleState;    // +0x390
    return static_cast<u32>(kIdleState);
}

// DECOMP_FUNC(0x00290874, 452)
//
// Recovered contract (ARM 0x00290874..0x00290A34; the final word at 0x00290A34
// is the literal-pool pointer 0x0043DD50):
//
//   * `mgr = *(u8**)0x0043DD50` (the camp manager block); `page = mgr + 0x500`.
//     No argument is read.  The ordinary exits at 0x00290A30 return the last
//     reloaded index/column word in r0; the two tail branches forward the
//     callee's r0.
//   * 0x00290888..0x002908D4 (`mode = mgr[0x5C4] != 0`):
//       - index == 1 -> 0x002B8B78(0x6C); reload index;
//         index != 2 -> return index (0x00290A30).
//       - reload column (`mgr+0x5C8`); column == 0 -> 0x002B8B78(0x6D);
//         reload column; column != 1 -> return column (0x00290A30);
//         otherwise tail-branch to 0x002B8B78(0x6E).
//   * 0x002908D8..0x0029094C (`mode == 0`):
//       - index == 1 -> 0x002B8B78(0x6F); reload index;
//       - reload index == 2 -> reload column; 0 -> 0x002B8B78(0x70);
//         reload column; 1 -> 0x002B8B78(0x71);
//       - reload index == 3 -> reload column; 0 -> 0x002B8B78(0x72);
//         reload column; 1 -> 0x002B8B78(0x73);
//         reload column; 2 -> 0x002B8B78(0x74).
//   * 0x0029094C..0x00290980: `page[0xF1]` (mgr+0x5F1) != 0 ->
//       0x002B8794(5, 1, 0x32, 1) then 0x002B8794(2, 0x12, 0, 1).
//   * 0x00290980..0x002909DC: `slot = mgr + 0x660`;
//       span = 0x0029F260(slot) + 0x0029F248(slot) (in that call order);
//       expected = *(u16*)(mgr + 0x78A + (u32)span*2);
//       actual = 0x00290694().  Equal -> 0x002B8794(5, 1, 0x33, 1); else when
//       `page[0xF1] == 0` -> 0x002B8794(5, 1, 0x31, 1).  The mismatch branch
//       re-reads the page flag after the 0x00290694 call.
//   * 0x002909F4..0x00290A2C: 0x002904D0() != 0 -> tail-branch to
//       0x002B8794(2, 4, 0x33, 1); otherwise -> 0x002B8794(2, 0x12, 0, 1).
//   * 0x00290A30: `pop {r4, r5, r6, pc}` for the two early returns above.
//   There are no indirect calls and no stack arguments in this body.
//
// Unresolved dependencies (stubbed from their observed contracts in the
// differential test): 0x002B8B78, 0x002B8794, 0x0029F248, 0x0029F260,
// 0x00290694 and 0x002904D0.
namespace script_vm_290874 {

// 0x0043DD50 holds the camp manager block pointer (literal at 0x00290A34).
constexpr u32 kManagerPointerAddress = 0x0043DD50u;

// Field offsets read by the ARM body.
constexpr u32 kPageBaseOffset = 0x500;      // r5 = mgr + 0x500
constexpr u32 kModeOffset = 0x5C4;          // ldrb: mode flag
constexpr u32 kColumnOffset = 0x5C8;        // ldr: column word
constexpr u32 kIndexOffset = 0x5D0;         // ldr: index word
constexpr u32 kPageFlagOffset = 0xF1;       // ldrb [r5, #0xF1] -> mgr+0x5F1
constexpr u32 kSlotOffset = 0x660;          // argument to both getters
constexpr u32 kSelectionBaseOffset = 0x700; // mgr + 0x700 + (span << 1)
constexpr u32 kSelectionWordOffset = 0x8A;  // ... + 0x8A (ldrh)

// 0x002B8B78 request values selected by mode/index/column.
constexpr u32 kRequestModeIndex1 = 0x6C;
constexpr u32 kRequestMode2Column0 = 0x6D;
constexpr u32 kRequestMode2Column1Tail = 0x6E;
constexpr u32 kRequestNoModeIndex1 = 0x6F;
constexpr u32 kRequestNoMode2Column0 = 0x70;
constexpr u32 kRequestNoMode2Column1 = 0x71;
constexpr u32 kRequestNoMode3Column0 = 0x72;
constexpr u32 kRequestNoMode3Column1 = 0x73;
constexpr u32 kRequestNoMode3Column2 = 0x74;

// 0x002B8794 (slot, priority, value, mode) command values.
constexpr u32 kSlotStatus = 5;
constexpr u32 kSlotFinal = 2;
constexpr u32 kPriorityAdvance = 1;
constexpr u32 kPriorityFinal = 4;
constexpr u32 kPriorityStatus = 0x12;
constexpr u32 kValueAdvance = 0x32;   // page flag set
constexpr u32 kValueMatch = 0x33;     // selection match / final state
constexpr u32 kValueMismatch = 0x31;  // selection mismatch, page flag clear
constexpr u32 kCommandMode = 1;

}  // namespace script_vm_290874

// Direct calls made by 0x00290874.
// 0x002B8B78: transition/sound request; r0 is forwarded on the 0x6E tail path.
extern "C" u32 script_vm_func_002b8b78(u32 request);
// 0x002B8794: camp message-row command; r0 is forwarded on the terminal paths.
extern "C" u32 camp_func_002b8794(u32 slot, u32 priority, u32 value, u32 mode);
// 0x0029F260 / 0x0029F248: signed slot-field getters; the results are summed.
extern "C" s32 camp_func_0029f260(void* slot);
extern "C" s32 camp_func_0029f248(void* slot);
// 0x00290694: current selection-table halfword.
extern "C" u16 script_vm_func_00290694(void);
// 0x002904D0: selection-state predicate (returns 0 or 1).
extern "C" u32 script_vm_func_002904d0(void);

extern "C" u32 script_vm_func_00290874(void) {
    using namespace script_vm_290874;

    u8* const manager = *reinterpret_cast<u8**>(kManagerPointerAddress);
    u8* const page = manager + kPageBaseOffset;

    // 0x00290888..0x002908D4: mode flag selects the request sequence.
    const u32 mode =
        *reinterpret_cast<const volatile u8*>(manager + kModeOffset);
    if (mode != 0) {
        u32 index = *reinterpret_cast<const volatile u32*>(
            manager + kIndexOffset);
        if (index == 1) {
            script_vm_func_002b8b78(kRequestModeIndex1);
        }
        index = *reinterpret_cast<const volatile u32*>(manager + kIndexOffset);
        if (index != 2) {
            return index;  // 0x00290A30: pop {r4, r5, r6, pc}
        }
        u32 column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 0) {
            script_vm_func_002b8b78(kRequestMode2Column0);
        }
        column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column != 1) {
            return column;  // 0x00290A30: pop {r4, r5, r6, pc}
        }
        // 0x002908CC..0x002908D4: frame restore then tail branch.
        return script_vm_func_002b8b78(kRequestMode2Column1Tail);
    }

    // 0x002908D8..0x0029094C: no-mode branch.
    u32 index = *reinterpret_cast<const volatile u32*>(manager + kIndexOffset);
    if (index == 1) {
        script_vm_func_002b8b78(kRequestNoModeIndex1);
    }
    index = *reinterpret_cast<const volatile u32*>(manager + kIndexOffset);
    if (index == 2) {
        u32 column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 0) {
            script_vm_func_002b8b78(kRequestNoMode2Column0);
        }
        column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 1) {
            script_vm_func_002b8b78(kRequestNoMode2Column1);
        }
    }
    index = *reinterpret_cast<const volatile u32*>(manager + kIndexOffset);
    if (index == 3) {
        u32 column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 0) {
            script_vm_func_002b8b78(kRequestNoMode3Column0);
        }
        column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 1) {
            script_vm_func_002b8b78(kRequestNoMode3Column1);
        }
        column = *reinterpret_cast<const volatile u32*>(
            manager + kColumnOffset);
        if (column == 2) {
            script_vm_func_002b8b78(kRequestNoMode3Column2);
        }
    }

    // 0x0029094C..0x00290980: page flag set publishes two command rows.
    if (*reinterpret_cast<const volatile u8*>(page + kPageFlagOffset) != 0) {
        camp_func_002b8794(
            kSlotStatus, kPriorityAdvance, kValueAdvance, kCommandMode);
        camp_func_002b8794(kSlotFinal, kPriorityStatus, 0, kCommandMode);
    }

    // 0x00290980..0x002909A8: the two getter calls happen in this order and
    // their signed results are added with 32-bit wrap.
    const s32 first = camp_func_0029f260(manager + kSlotOffset);
    const s32 second = camp_func_0029f248(manager + kSlotOffset);
    const u32 span = static_cast<u32>(first) + static_cast<u32>(second);
    // The ARM performs all of these adds with 32-bit wrap
    // (`add r0, r4, r0, lsl #1` then `add r0, r0, #0x700`, `ldrh [r0, #0x8A]`).
    const u32 selection_offset =
        kSelectionBaseOffset + (span << 1) + kSelectionWordOffset;
    const u16 expected = *reinterpret_cast<const volatile u16*>(
        manager + selection_offset);

    // 0x002909A4..0x002909F4: compare against the current table halfword.
    if (script_vm_func_00290694() == expected) {
        camp_func_002b8794(
            kSlotStatus, kPriorityAdvance, kValueMatch, kCommandMode);
    } else if (*reinterpret_cast<const volatile u8*>(
                   page + kPageFlagOffset) == 0) {
        camp_func_002b8794(
            kSlotStatus, kPriorityAdvance, kValueMismatch, kCommandMode);
    }

    // 0x002909F4..0x00290A2C: selection-state predicate selects the final row.
    if (script_vm_func_002904d0() != 0) {
        return camp_func_002b8794(
            kSlotFinal, kPriorityFinal, kValueMatch, kCommandMode);
    }
    return camp_func_002b8794(kSlotFinal, kPriorityStatus, 0, kCommandMode);
}

// Direct callees of 0x0038BA94.  Tbb_* are ordinary C++-linkage functions
// declared in ui/tbb_table.h; forward declarations keep this translation unit
// self-contained.  engine_func_002c4b30 (AsdMem_Zero) is already declared above.
namespace smt4::ui {
struct Tbl1Header;
struct TbcrHeader;
const Tbl1Header* Tbb_GetSubTable(const TbcrHeader* container, u32 table_index);
const void* Tbb_GetPayloadData(const Tbl1Header* table);
u32 Tbb_GetRowCount(const Tbl1Header* table);
} // namespace smt4::ui

// 0x0038A364 renders one entry; the last two arguments are architected stack
// words (buffer size 0x80 and the entry pointer repeated).
extern "C" void engine_func_0038a364(
    void* manager, const char* text, void* entry, u32 arg3, u32 size,
    void* entry_again);

// DECOMP_FUNC(0x0038ba94, 452)
// Rebuilds the "listed" flags of one sub-table from its row category bytes.
//
//   self+0x24: char[]  directory prefix used by the "%s/%s" name format
//   self+0x45: u8      mode byte; both the payload lookup and the whole body
//                      are gated on it being non-zero
//   self+0x48: TbcrHeader* container; sub-table 0 supplies the names
//   self+0x4c: entry array; 16-byte entries, this function writes the listed
//              byte at +0xC and passes each entry pointer to the renderer
//
// For every row of sub-table 0 (row stride 0x40) the signed first byte is a
// category.  Only categories below 0x30 whose jump-table slot is 0x0038BBDC
// are formatted and rendered; all other categories, including negative
// (signed) bytes, skip the row.
extern "C" void script_vm_func_0038ba94(void* self) {
    constexpr u32 kPrefixOffset = 0x24;
    constexpr u32 kModeOffset = 0x45;
    constexpr u32 kContainerOffset = 0x48;
    constexpr u32 kEntryArrayOffset = 0x4c;
    constexpr u32 kRecordStride = 0x40;
    constexpr u32 kEntryStride = 0x10;
    constexpr u32 kEntryListedOffset = 0x0c;
    constexpr u32 kTextBufferSize = 0x80;
    constexpr u32 kCategoryLimit = 0x30;

    // Jump-table slots at 0x0038BB1C that target the 0x0038BBDC handler.
    constexpr u8 kListedCategory[kCategoryLimit] = {
        1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0,
        0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    };

    u8* const object = static_cast<u8*>(self);
    const auto* container =
        *reinterpret_cast<const smt4::ui::TbcrHeader* const*>(
            object + kContainerOffset);
    if (container == nullptr) {
        return;
    }
    if (*reinterpret_cast<u8* const*>(object + kEntryArrayOffset) == nullptr) {
        return;
    }

    const u8* payload = nullptr;
    if (object[kModeOffset] != 0) {
        payload = static_cast<const u8*>(smt4::ui::Tbb_GetPayloadData(
            smt4::ui::Tbb_GetSubTable(container, 0)));
    }

    if (object[kModeOffset] == 0) {
        return;
    }
    container = *reinterpret_cast<const smt4::ui::TbcrHeader* const*>(
        object + kContainerOffset);
    if (container == nullptr) {
        return;
    }

    const u32 row_count = smt4::ui::Tbb_GetRowCount(
        smt4::ui::Tbb_GetSubTable(container, 0));
    if (row_count == 0) {
        return;
    }

    for (u32 index = 0; index < row_count; ++index) {
        const u32 record_offset = index * kRecordStride;
        const s8 category = static_cast<s8>(payload[record_offset]);
        const u8 key = static_cast<u8>(category);
        if (key >= kCategoryLimit || kListedCategory[key] == 0) {
            continue;
        }

        u8 text[kTextBufferSize];
        engine_func_002c4b30(text, kTextBufferSize);
        ui_func_002be7fc(
            reinterpret_cast<char*>(text), "%s/%s",
            reinterpret_cast<const char*>(object + kPrefixOffset),
            reinterpret_cast<const char*>(payload + record_offset + 1));

        u8* const entry =
            *reinterpret_cast<u8* const*>(object + kEntryArrayOffset) +
            index * kEntryStride;
        engine_func_0038a364(
            *reinterpret_cast<void* const*>(0x00433130u),
            reinterpret_cast<const char*>(text), entry, 1, kTextBufferSize,
            entry);

        // The original reloads the array pointer before writing the flag.
        u8* const stored =
            *reinterpret_cast<u8* const*>(object + kEntryArrayOffset) +
            index * kEntryStride;
        stored[kEntryListedOffset] = 1;
    }
}

// Direct calls issued by 0x0022D994.  `ui_func_002bf710`, `ui_func_002bef7c`
// and `shop_func_002bef70` are already declared at file scope above; their
// contracts are repeated here so this block is self-contained.
extern "C" const u8* camp_func_002bf6c8(u8* ui_obj, u32 id);
extern "C" u32 ui_func_002bf710(f32 value);
extern "C" void ui_func_00230f18(u8* ui_obj, u32 id, s32 x, s32 y, u32 a4);
extern "C" void camp_func_00231d60(u8* ui_obj, u32 id, s32 x, s32 y, u32 a4,
                                   u32 a5);
extern "C" s32 ui_func_002bef7c(const void* record);
extern "C" s32 shop_func_002bef70(const void* record);
// 0x002313EC is defined later in this translation unit.
extern "C" void func_002313ec(s32 x, s32 y, s32 w, s32 h);

// DECOMP_FUNC(0x0022d994, 456)
//
// Draws the fixed frame block of a battle-screen region, recovering its
// contract from ARM 0x0022D994..0x0022DB3C:
//   * `self = r0`, `id_base = r1`, `a4 = r2`, `flag = r3`; the frame at
//     0x22D994 saves r4-r8/sb/sl/fp/lr and reserves 0xC bytes for the two
//     stack arguments of the draw calls.  It returns 0 in r0.
//   * 0x22D99C..0x22D9BC: `layout = 0x2BF6C8(self + 0xC8, id_base + 0x42F)`;
//     base_x/base_y are the signed 16-bit words at layout + 8 / + 0xA.
//   * 0x22D9C0..0x22D9E4: load the f32 at self + 0x234 through an unneeded
//     `self + 0x214` address computation and pass it to 0x2BF710, then draw
//     frame ids 0x426/0x427/0x428 with 0x230F18 (stack word = a4).
//   * 0x22DA18..0x22DA38: reset the scale to the 1.0f literal and draw 0x429
//     with 0x231D60 (stack words = a4, 1).
//   * 0x22DA3C..0x22DA70: draw 0x42A when flag == 0, otherwise `0x42A | 0x21`
//     = 0x42B; `orr r1,r8,r8,asr #5` is the original encoding of that
//     selection.
//   * 0x22DA74..0x22DA9C: re-resolve id 0x42A and clip with 0x2313EC using
//     that record's own +8/+0xA offsets plus base_x/base_y and the signed
//     16-bit pair at `*(layout + 0xC)`.
//   * 0x22DAA0..0x22DAEC: resolve id 0x42C, compute
//     `x = 0x2BEF7C(self + 0x2A0) + base_x - (*(u16*)(layout + 4) & 0x7FFF)`
//     and `y = 0x2BEF70(self + 0x2A0) + base_y`, then draw 0x42C.  The width
//     word is loaded after the 0x2BEF7C call, as in the original.
//   * 0x22DAF0..0x22DB30: clear the pending slot of the overlay stack at
//     `*(u32*)0x0044EA00 + 0x130C` (`slot[8 + depth*4]`), and call the
//     slot's flush function at +0x1C when the dirty byte at +0x18 is set or
//     the cleared slot was non-null.  The callback takes no arguments here and
//     r0 is zeroed again afterwards.
//   * 0x22DB34..0x22DB38: release the frame and return 0.
// The literal pool supplies 0x426..0x42C, 1.0f and the 0x0044EA00 global.
extern "C" u32 ui_func_0022d994(u8* self, u32 id_base, u32 a4, u32 flag) {
    const u8* const base = camp_func_002bf6c8(self + 0xC8u, id_base + 0x42Fu);
    const s32 base_x = *reinterpret_cast<const s16*>(base + 8u);
    const s32 base_y = *reinterpret_cast<const s16*>(base + 0xAu);

    ui_func_002bf710(*reinterpret_cast<const f32*>(self + 0x234u));
    ui_func_00230f18(self + 0xC8u, 0x426u, base_x, base_y, a4);
    ui_func_00230f18(self + 0xC8u, 0x427u, base_x, base_y, a4);
    ui_func_00230f18(self + 0xC8u, 0x428u, base_x, base_y, a4);
    ui_func_002bf710(1.0f);

    camp_func_00231d60(self + 0xC8u, 0x429u, base_x, base_y, a4, 1u);
    camp_func_00231d60(self + 0xC8u, (flag != 0u) ? 0x42Bu : 0x42Au, base_x,
                       base_y, a4, 1u);

    const u8* const clip = camp_func_002bf6c8(self + 0xC8u, 0x42Au);
    const s16* const clip_size =
        *reinterpret_cast<const s16* const*>(clip + 0x0Cu);
    reinterpret_cast<void (*)(s32, s32, s32, s32)>(&func_002313ec)(
        *reinterpret_cast<const s16*>(clip + 8u) + base_x,
        *reinterpret_cast<const s16*>(clip + 0xAu) + base_y, clip_size[0],
        clip_size[1]);

    const u8* const label = camp_func_002bf6c8(self + 0xC8u, 0x42Cu);
    const s32 cursor = ui_func_002bef7c(self + 0x2A0u);
    const u32 width = *reinterpret_cast<const u16*>(label + 4u) & 0x7FFFu;
    const s32 x = cursor + base_x - static_cast<s32>(width);
    const s32 y = shop_func_002bef70(self + 0x2A0u) + base_y;
    camp_func_00231d60(self + 0xC8u, 0x42Cu, x, y, a4, 1u);

    u8* const slot = *reinterpret_cast<u8* const*>(0x0044EA00u) + 0x130Cu;
    const u32 depth = *reinterpret_cast<const u32*>(slot);
    void* const callback =
        *reinterpret_cast<void* const*>(slot + 8u + depth * 4u);
    *reinterpret_cast<void**>(slot + 8u + depth * 4u) = nullptr;
    if (slot[0x18u] != 0u || callback != nullptr) {
        reinterpret_cast<void (*)()>(
            *reinterpret_cast<void* const*>(slot + 0x1Cu))();
        slot[0x18u] = 0u;
    }
    return 0u;
}

// DECOMP_FUNC(0x002313ec, 456)
// 111 ARM instructions through unconditional pop; 12 trailing data bytes.
//
// Clips a screen-space rectangle to the 320x240 logical screen and publishes
// the result through three pending slots of the overlay stack object whose
// base pointer lives at 0x0044EA00.  Recovered contract from ARM
// 0x002313EC..0x002315A8:
//   * Arguments are `x = r0`, `y = r1`, `w = r2`, `h = r3`, all 32-bit signed.
//     The frame saves r4-r8/sb/sl/lr and returns with r0 holding the last
//     packed value (the caller ignores it).
//   * Horizontal clamp: if `x + w < 0` both become 0; else if `x < 0` then
//     `w += x` and `x = 0`; else if `x > 320` both become 0.  Afterwards, when
//     `x + w > 320`, `w = (s32)(320.0f - (f32)x)`.  The `x > 320` path skips
//     that last check, but there x = w = 0 so it cannot trigger.
//   * Vertical clamp is the same shape against 240 (`y > 240` -> both 0).
//   * Each slot lives at `overlay + 0x130C / 0x132C / 0x134C`: a u32 depth
//     index at +0, a pending-value array from +8 (`+8 + depth*4`), a dirty
//     byte at +0x18 and a flush callback at +0x1C.  The original reloads the
//     0x0044EA00 base pointer before every slot, so a flush callback can
//     redirect the global between writes.
//   * Slot 1 stores the constant 3.  Slot 2 stores
//     `(u32)right | ((u32)bottom << 16)` where
//     `right = (s32)(320.0f - (f32)(x + w))` and
//     `bottom = (s32)(240.0f - (f32)(y + h))`, computed once before any
//     callback.  Slot 3 stores `(u32)w | ((u32)h << 16)`.
//   * For each slot the flush callback is invoked when the dirty byte is
//     non-zero OR the replaced pending value differs from the new one; the
//     callback is called through `*(void**)(slot + 0x1C)` with no null check
//     and the dirty byte is cleared afterwards.  r0 at each `blx` holds the
//     value just stored, so the callback is modeled with that value as its
//     only parameter; the actual targets cannot be resolved statically.
// The literal pool supplies 320.0f, 240.0f and 0x0044EA00.
typedef void (*OverlayFlushFn)(u32 value);

extern "C" void func_002313ec(s32 x, s32 y, s32 w, s32 h) {
    constexpr u32 kOverlayGlobal = 0x0044EA00u;
    constexpr u32 kSlot1Offset = 0x130Cu;
    constexpr u32 kSlot2Offset = 0x132Cu;
    constexpr u32 kSlot3Offset = 0x134Cu;
    constexpr u32 kSlotValueOffset = 0x08u;
    constexpr u32 kSlotDirtyOffset = 0x18u;
    constexpr u32 kSlotFlushOffset = 0x1Cu;

    // The adds wrap like the original ARM `add`; converting through u32 keeps
    // the comparison and the later float conversion free of signed overflow UB.
    if (static_cast<s32>(static_cast<u32>(x) + static_cast<u32>(w)) < 0) {
        x = 0;
        w = 0;
    } else if (x < 0) {
        w = static_cast<s32>(static_cast<u32>(w) + static_cast<u32>(x));
        x = 0;
    } else if (x > 0x140) {
        x = 0;
        w = 0;
    }
    if (static_cast<s32>(static_cast<u32>(x) + static_cast<u32>(w)) > 0x140) {
        w = static_cast<s32>(320.0f - static_cast<f32>(x));
    }

    if (static_cast<s32>(static_cast<u32>(y) + static_cast<u32>(h)) < 0) {
        y = 0;
        h = 0;
    } else if (y < 0) {
        h = static_cast<s32>(static_cast<u32>(h) + static_cast<u32>(y));
        y = 0;
    } else if (y > 0xF0) {
        y = 0;
        h = 0;
    }
    if (static_cast<s32>(static_cast<u32>(y) + static_cast<u32>(h)) > 0xF0) {
        h = static_cast<s32>(240.0f - static_cast<f32>(y));
    }

    const s32 right =
        static_cast<s32>(320.0f - static_cast<f32>(static_cast<s32>(
                                      static_cast<u32>(x) + static_cast<u32>(w))));
    const s32 bottom =
        static_cast<s32>(240.0f - static_cast<f32>(static_cast<s32>(
                                      static_cast<u32>(y) + static_cast<u32>(h))));

    u8* base = *reinterpret_cast<u8* const*>(kOverlayGlobal);
    u32* pending =
        reinterpret_cast<u32*>(base + kSlot1Offset + kSlotValueOffset +
                               *reinterpret_cast<const u32*>(base + kSlot1Offset) *
                                   4u);
    const u32 previous1 = *pending;
    *pending = 3u;
    if (base[kSlot1Offset + kSlotDirtyOffset] != 0u || previous1 != 3u) {
        reinterpret_cast<OverlayFlushFn>(
            *reinterpret_cast<void* const*>(base + kSlot1Offset +
                                            kSlotFlushOffset))(3u);
        base[kSlot1Offset + kSlotDirtyOffset] = 0u;
    }

    // The original reloads the overlay base pointer before each slot.
    base = *reinterpret_cast<u8* const*>(kOverlayGlobal);
    pending =
        reinterpret_cast<u32*>(base + kSlot2Offset + kSlotValueOffset +
                               *reinterpret_cast<const u32*>(base + kSlot2Offset) *
                                   4u);
    const u32 value2 =
        static_cast<u32>(right) | (static_cast<u32>(bottom) << 16);
    const u32 previous2 = *pending;
    *pending = value2;
    if (base[kSlot2Offset + kSlotDirtyOffset] != 0u || previous2 != value2) {
        reinterpret_cast<OverlayFlushFn>(
            *reinterpret_cast<void* const*>(base + kSlot2Offset +
                                            kSlotFlushOffset))(value2);
        base[kSlot2Offset + kSlotDirtyOffset] = 0u;
    }

    base = *reinterpret_cast<u8* const*>(kOverlayGlobal);
    pending =
        reinterpret_cast<u32*>(base + kSlot3Offset + kSlotValueOffset +
                               *reinterpret_cast<const u32*>(base + kSlot3Offset) *
                                   4u);
    const u32 value3 = static_cast<u32>(w) | (static_cast<u32>(h) << 16);
    const u32 previous3 = *pending;
    *pending = value3;
    if (base[kSlot3Offset + kSlotDirtyOffset] != 0u || previous3 != value3) {
        reinterpret_cast<OverlayFlushFn>(
            *reinterpret_cast<void* const*>(base + kSlot3Offset +
                                            kSlotFlushOffset))(value3);
        base[kSlot3Offset + kSlotDirtyOffset] = 0u;
    }
}

// DECOMP_FUNC(0x0023adc4, 456)
//
// Computes one scaled screen position from a layout source.  Recovered from
// ARM 0x0023ADC4..0x0023AF74 (109 instructions; the five literal words at
// 0x0023AF78..0x0023AF8B are 0.5f, 2.0f, 0x003FF7C4, 0.0f and 0x00433D98).
//
//   * ABI: r0 = source, r1 = three-float output, s0 = scale.  Only r4/r5 are
//     saved and restored; SP is untouched.  There is no usable return value:
//     on the `flag1c != 0` tail r0 becomes the s16 at source+0x18, otherwise it
//     still holds the source pointer.  The final `vmul s0, s2, s0` leaves
//     `x * scale` in s0, but none of the three direct callers (0x0023C670,
//     0x0034CA2C, 0x003DB258) reads r0 or s0 afterwards, so the routine is
//     modeled as returning void.
//   * 0x0023ADC8..0x0023AE0C: the rect record is
//     `*(Rect**)(*(u8**)(source + 4) + 0x10)`; the shared vertical span is
//     `(float)(s16)rect+0x14 + 143.0f - (float)(s16)rect+0x16`, where the
//     143.0f word lives in read-only data at 0x003FF7C4.
//   * `flag1c` selects one of two size computations:
//       - non-zero: the frame record is
//         `*(Frame**)(*(u8**)(source + 8) + 0x0C)` and supplies two s32 words
//         at +0x14/+0x18 (loaded with `vldr` and converted with
//         `vcvt.f32.s32`, i.e. plain signed integers).  The comparison pair is
//         `(float)frame+0x14 / (float)frame+0x18`.  The extent starts at
//         `0.5f * (s32)((u32)rect+0x26 - (u32)frame+0x18)` (a wrapping 32-bit
//         subtraction) and then accumulates source+0x1A, rect+0x22 and
//         frame+0x18 in that order, all as floats.
//       - zero: the comparison pair is
//         `rect+0x24 + 2.0f * |source+0x10|` and
//         `rect+0x26 + 2.0f * |source+0x14|` (halfwords zero-extended,
//         `vcvt.f32.u32`), and the extent is
//         `(float)(s32)((u32)rect+0x22 + (u32)rect+0x26)`.
//   * 0x0023AE9C..0x0023AEB8: when the first value is greater than the second,
//     `ratio = (s32)((first - second) * 0.5f)` through `vcvt.s32.f32`
//     (truncation toward zero, saturation, NaN -> 0); otherwise ratio = 0.
//   * 0x0023AEBC..0x0023AEF4: `y = 0.0f + ((span - extent) - (float)ratio)`.
//     The `+ 0.0f` is preserved because it canonicalizes a -0.0 result.  When
//     `flag1c == 0 && flag1d == 0`, `y += source+0x14 * 2.0f`.
//   * 0x0023AEF8..0x0023AF08: `out->y = y * scale + *(f32*)0x00433D98`, the
//     writable float word at the head of the enemy-draw global
//     (`g_EnemyDrawGlobal`, include/battle/battle_extras.h).  `out->x` is
//     staged to +0.0f by the same `vstmia`.
//   * 0x0023AF0C..0x0023AF60: the horizontal span is
//     `(s32)rect+0x12 - (s32)((s32)rect+0x20 + ((u32)rect+0x24 >> 1))`
//     (wrapping), the base is `0.0f - (float)span`, and `flag1c != 0` adds
//     `(float)(s16)source+0x18` while `flag1c == 0` adds the float at
//     source+0x10.
//   * 0x0023AF64..0x0023AF74: `out->z = +0.0f` and `out->x = x * scale`.
// The stage-then-overwrite stores to out->x are not reproduced; only the final
// contents of the three output floats are part of the contract.  Output and
// input are assumed not to alias each other.
namespace func_23adc4 {

constexpr f32 kHalf = 0.5f;          // literal 0x3F000000 at 0x0023AF78
constexpr f32 kTwo = 2.0f;           // literal 0x40000000 at 0x0023AF7C
constexpr f32 kZero = 0.0f;          // literal 0x00000000 at 0x0023AF84
constexpr f32 kVerticalBias = 143.0f;  // read-only word at 0x003FF7C4

// Head float of g_EnemyDrawGlobal (0x00433D98); callers of EnemyDraw funcs
// write it at runtime, so it is re-read on every call.
constexpr u32 kEnemyDrawGlobal = 0x00433D98u;

// r0: layout source.  Only the listed offsets are accessed.
struct Source {
    u8 pad_00[0x04];
    const u8* node04;  // +0x04 -> +0x10 holds the rect record
    const u8* node08;  // +0x08 -> +0x0C holds the frame record
    u8 pad_0C[0x04];
    f32 offset10;      // +0x10
    f32 offset14;      // +0x14
    s16 offset18;      // +0x18
    s16 offset1a;      // +0x1A
    u8 flag1c;         // +0x1C
    u8 flag1d;         // +0x1D
};

// Screen record reached through Source::node04 (`ldr r2, [r3, #0x10]`).
struct Rect {
    u8 pad_00[0x12];
    s16 field12;  // +0x12, `ldrsh r2, [r2, #0x12]`
    s16 field14;  // +0x14, `ldrsh r4, [r2, #0x14]`
    s16 field16;  // +0x16, `ldrsh r5, [r2, #0x16]`
    u8 pad_18[0x08];
    s16 field20;  // +0x20, `ldrsh r3, [r2, #0x20]`
    s16 field22;  // +0x22, `ldrsh r3, [r2, #0x22]`
    u16 field24;  // +0x24, `ldrh r4/ip, [r2, #0x24]`
    u16 field26;  // +0x26, `ldrh ip, [r2, #0x26]`
};

// Size record reached through Source::node08 (`ldr r4, [r4, #0xC]`).  The
// words are signed integers, not floats: the original loads them with `vldr`
// and immediately applies `vcvt.f32.s32`.
struct Frame {
    u8 pad_00[0x14];
    s32 field14;  // +0x14, `vldr s5, [r4, #0x14]`
    s32 field18;  // +0x18, `vldr s1, [r4, #0x18]`
};

// r1: three floats written by `vstmia r1, {s1, s2}` plus the tail stores.
struct Position {
    f32 x;  // +0x00
    f32 y;  // +0x04
    f32 z;  // +0x08
};

static_assert(offsetof(Source, node04) == 0x04);
static_assert(offsetof(Source, node08) == 0x08);
static_assert(offsetof(Source, offset10) == 0x10);
static_assert(offsetof(Source, offset14) == 0x14);
static_assert(offsetof(Source, offset18) == 0x18);
static_assert(offsetof(Source, offset1a) == 0x1A);
static_assert(offsetof(Source, flag1c) == 0x1C);
static_assert(offsetof(Source, flag1d) == 0x1D);
static_assert(offsetof(Rect, field12) == 0x12);
static_assert(offsetof(Rect, field14) == 0x14);
static_assert(offsetof(Rect, field16) == 0x16);
static_assert(offsetof(Rect, field20) == 0x20);
static_assert(offsetof(Rect, field22) == 0x22);
static_assert(offsetof(Rect, field24) == 0x24);
static_assert(offsetof(Rect, field26) == 0x26);
static_assert(offsetof(Frame, field14) == 0x14);
static_assert(offsetof(Frame, field18) == 0x18);
static_assert(offsetof(Position, x) == 0x00);
static_assert(offsetof(Position, y) == 0x04);
static_assert(offsetof(Position, z) == 0x08);

// `vcvt.s32.f32` (encoding 0xEEFD0AE0): round toward zero, NaN -> 0, and
// out-of-range values saturate to the signed 32-bit limits.
inline s32 TruncateToS32(f32 value) {
    if (value != value) {
        return 0;
    }
    if (value >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    if (value <= -2147483648.0f) {
        return static_cast<s32>(0x80000000u);
    }
    return static_cast<s32>(value);
}

}  // namespace func_23adc4

extern "C" void engine_func_0023adc4(func_23adc4::Source* source,
                                    func_23adc4::Position* out, f32 scale) {
    using namespace func_23adc4;

    const Rect* const rect =
        *reinterpret_cast<const Rect* const*>(source->node04 + 0x10u);

    // 0x0023ADE8..0x0023AE0C: shared vertical span.
    const f32 span = (static_cast<f32>(rect->field14) + kVerticalBias) -
                     static_cast<f32>(rect->field16);

    f32 first;
    f32 second;
    f32 extent;
    if (source->flag1c != 0u) {
        // 0x0023AE14..0x0023AE60.
        const Frame* const frame =
            *reinterpret_cast<const Frame* const*>(source->node08 + 0x0Cu);
        second = static_cast<f32>(frame->field18);
        first = static_cast<f32>(frame->field14);

        const s32 wrapped = static_cast<s32>(
            static_cast<u32>(rect->field26) -
            static_cast<u32>(frame->field18));
        f32 sum = static_cast<f32>(wrapped) * kHalf;
        sum = sum + static_cast<f32>(source->offset1a);
        sum = sum + static_cast<f32>(rect->field22);
        sum = sum + second;
        extent = sum;
    } else {
        // 0x0023AE64..0x0023AE98.
        first = static_cast<f32>(static_cast<u32>(rect->field24)) +
                __builtin_fabsf(source->offset10) * kTwo;
        second = static_cast<f32>(static_cast<u32>(rect->field26)) +
                 __builtin_fabsf(source->offset14) * kTwo;

        const s32 joined = static_cast<s32>(
            static_cast<u32>(rect->field22) +
            static_cast<u32>(rect->field26));
        extent = static_cast<f32>(joined);
    }

    // 0x0023AE9C..0x0023AEB8: the source rounds the difference toward zero.
    s32 ratio = 0;
    if (first > second) {
        ratio = TruncateToS32((first - second) * kHalf);
    }

    // 0x0023AEBC..0x0023AEF4.  The `+ 0.0f` is the original's `vadd.f32`
    // against the zero literal; it turns a -0.0 result into +0.0.
    f32 y = kZero + ((span - extent) - static_cast<f32>(ratio));
    if (source->flag1c == 0u && source->flag1d == 0u) {
        y = y + source->offset14 * kTwo;
    }

    // 0x0023AEF8..0x0023AF08.
    y = y * scale;
    y = y + *reinterpret_cast<const f32*>(kEnemyDrawGlobal);

    out->y = y;
    out->x = kZero;

    // 0x0023AF0C..0x0023AF60: horizontal span, base and per-branch offset.
    const s32 horizontal = static_cast<s32>(
        static_cast<u32>(rect->field12) -
        (static_cast<u32>(rect->field20) +
         (static_cast<u32>(rect->field24) >> 1)));
    f32 x = kZero - static_cast<f32>(horizontal);
    if (source->flag1c != 0u) {
        x = x + static_cast<f32>(source->offset18);
    } else {
        x = x + source->offset10;
    }

    // 0x0023AF64..0x0023AF74.
    x = x * scale;
    out->z = kZero;
    out->x = x;
}

// DECOMP_FUNC(0x003cf20c, 456)
//
// Party-member selection gate.  The context word at +0x44A0 is a master
// disable: when bit 2 is set the routine returns that word unchanged.  It
// otherwise scans the first four 0x288-byte actor records reached through
// context+0x1FC0 and collects the signed roster value at record+0x08 for every
// record whose flags pass a three-stage filter.  A record with bit 0x200 set in
// its +0x1C6 stage word both blocks the action and is not collected, so the
// action only runs when at least one record was collected *and* at least one
// saw that bit.  A 0x63-valued draw that is below 15, or master bit 24 at
// +0x44A8, then re-arms the action: one collected value is drawn with a second
// (count-1)-bounded draw, resolved to a 0x114-byte flag-table record, and used
// to clear the u16 at row+0x1C8 and set bit 0x10 of the u16 at row+0x1CA on the
// row returned by 0x00282B94.  The scratch list (0x10 bytes from 0x002C684C)
// is always released through the 0x00250FB4 wrapper, whose result is forwarded
// as this routine's return value.
//
// Recovered contract (ARM 0x003CF20C..0x003CF3D3):
//   * `context` (r0) is a pointer to a pointer; every context read re-loads
//     `*context`.  r1 and r2 are forwarded to 0x00246F90 as its first two
//     arguments in swapped order (r0 = this routine's r2, r1 = its r1).
//   * The scan bound is the literal 4 (`cmp r7,r4 / bgt`, signed).
//   * `tst r0,#0x400 / tsteq r0,#4 / bne` skips when either bit is set; the
//     `tst r0,#0x200` test then clears the "blocker" flag and always advances.
//   * 0x002462A0(value, 0xF, 2, -1) and 0x0022AAAC(value, 0xF) are called
//     unconditionally for a candidate; the value is re-read after the calls
//     and collected only when `(a | b) & 0x170000` is zero.
//   * The first draw is checked `>= 15` (signed); when it is below 15 the
//     +0x44A8 word is not read at all.
//   * The second draw receives `(u16)(count-1)`; the returned index is applied
//     to the scratch list with no bound check (`ldr r2,[fp,r0,lsl #2]`).
//   * The +0x1E98 flag-table record is at `table + (u32)value * 0x114`; its
//     signed +0x62 halfword is the 0x00282B94 key.
//   * The final 0x0022A76C call receives (0x1C, row, 1).
//   * Return: the master word on the early exit, otherwise the forwarded
//     result of the 0x00250FB4 tail call.
//
// The unconditional `add sp,#0x14` before both epilogues restores the 56-byte
// frame (12-register push + 8-byte scratch area); the trailing pool word at
// 0x003CF3D0 is the 0x1C6 halfword offset used by the `ldrh r0,[r0,r5]` read.
extern "C" void* AsdMemory_func_002c684c(u32 size);
extern "C" u32 ui_func_002462a0(s32 value, s32 arg1, s32 arg2, s32 arg3);
extern "C" u32 ui_func_0022aaac(s32 value, s32 arg1);
extern "C" s32 script_vm_func_0023ec3c(s32 max_inclusive);
extern "C" void battle_func_00246f90(s32 arg0, void* arg1, void* record,
                                     u32 mask, u32 mode);
extern "C" u8* ui_func_00282b94(void* base, s32 id);
extern "C" u32 battle_func_0022a76c(u32 arg0, u32 arg1, u32 arg2);
extern "C" u32 ui_func_00250fb4(void* pointer);

namespace engine_roster_pick_003cf20c {

constexpr u32 kMasterFlagsOffset = 0x44A0;   // 0x003CF218..0x003CF228
constexpr u32 kMasterDisableBit = 0x4;       // `tst r0,#4`
constexpr u32 kActorTableOffset = 0x1FC0;    // 0x003CF25C..0x003CF260
constexpr u32 kActorStride = 0x288;          // i*81 << 3
constexpr s32 kActorCount = 4;               // `cmp r7,r4` with r7 = 4
constexpr u32 kActorFlagBit0 = 0x1;          // `tst r0,#1`
constexpr u32 kActorFlagBit6 = 0x40;         // `tst r0,#0x40`
constexpr u32 kStageOffset = 0x1C6;          // pool word 0x000001C6
constexpr u32 kStageSkipBits = 0x400 | 0x4;  // `tst 0x400 / tsteq 4`
constexpr u32 kStageBlockBit = 0x200;        // `tst r0,#0x200`
constexpr u32 kRosterValueOffset = 0x8;      // `ldrsh r0,[r5,#8]`
constexpr u32 kRejectMask = 0x170000;        // `tst r0,#0x170000`
constexpr u32 kScratchSize = 0x10;           // `mov r0,#0x10`
constexpr s32 kScratchStride = 4;            // s32 entries in the scratch list
constexpr s32 kFirstDrawLimit = 0x63;        // `mov r0,#0x63`
constexpr s32 kFirstDrawThreshold = 0xF;     // `cmp r0,#0xf`
constexpr u32 kMasterFlags2Offset = 0x44A8;  // 0x003CF328..0x003CF32C
constexpr u32 kMasterFlags2Bit = 0x1000000;  // `tst r0,#0x1000000`
constexpr u32 kFlagTableOffset = 0x1E98;     // 0x003CF354..0x003CF358
constexpr u32 kFlagStride = 0x114;           // 0x114 = 5 + 64, << 2
constexpr u32 kUnitIdOffset = 0x62;          // `ldrsh r1,[r4,#0x62]`
constexpr u32 kRowClearOffset = 0x1C8;       // `strh r2,[r0,#0xc8]` (+0x100)
constexpr u32 kRowFlagOffset = 0x1CA;        // `ldrh r2,[r0,#0xca]` (+0x100)
constexpr u16 kRowFlag = 0x10;               // `orr r2,r2,#0x10`
constexpr u32 kActionId = 0x1C;              // `mov r0,#0x1c`
constexpr u32 kActionMode = 1;               // `mov r2,#1`

}  // namespace engine_roster_pick_003cf20c

extern "C" u32 engine_func_003cf20c(void** context, void* owner, s32 key) {
    using namespace engine_roster_pick_003cf20c;

    // 0x003CF218..0x003CF22C: master gate, returns the word unchanged.
    const u32 master =
        *reinterpret_cast<const u32*>(static_cast<u8*>(*context) +
                                      kMasterFlagsOffset);
    if ((master & kMasterDisableBit) != 0u) {
        return master;
    }

    // 0x003CF240..0x003CF248: four s32 scratch slots.
    u8* const entries =
        static_cast<u8*>(AsdMemory_func_002c684c(kScratchSize));

    s32 count = 0;          // r8, updated with `sxtb`
    bool collected = false; // sl, cleared on the first collected record
    bool blocked = false;   // sb, cleared by a record with the block bit set

    // 0x003CF250..0x003CF2A4: scan the first four actor records.
    for (s32 i = 0; i < kActorCount; ++i) {
        const u8* const base = static_cast<const u8*>(*context);
        const u8* const actors = *reinterpret_cast<const u8* const*>(
            base + kActorTableOffset);
        const u8* const record =
            actors + static_cast<u32>(i) * kActorStride;

        const u32 flags = *reinterpret_cast<const u32*>(record);
        if ((flags & kActorFlagBit0) == 0u) {
            continue;
        }
        if ((flags & kActorFlagBit6) != 0u) {
            continue;
        }

        const u32 stage =
            *reinterpret_cast<const u16*>(record + kStageOffset);
        if ((stage & kStageSkipBits) != 0u) {
            continue;
        }
        if ((stage & kStageBlockBit) != 0u) {
            blocked = true;
            continue;
        }

        // 0x003CF2B8..0x003CF2EC: two unconditional validity probes.
        const s32 value =
            *reinterpret_cast<const s16*>(record + kRosterValueOffset);
        const u32 probe_a = ui_func_002462a0(value, 0xF, 2, -1);
        const u32 probe_b = ui_func_0022aaac(value, 0xF);
        if (((probe_a | probe_b) & kRejectMask) != 0u) {
            continue;
        }

        // 0x003CF2F0..0x003CF304: collect (the s16 is re-read), then advance.
        *reinterpret_cast<s32*>(
            entries + static_cast<u32>(count) * kScratchStride) =
            *reinterpret_cast<const s16*>(record + kRosterValueOffset);
        ++count;
        collected = true;
    }

    // 0x003CF2A8..0x003CF30C: both conditions are required.
    if (!collected || !blocked) {
        return ui_func_00250fb4(entries);
    }
    if (count == 0) {
        return ui_func_00250fb4(entries);
    }

    // 0x003CF310..0x003CF338: first draw, then the second master gate.
    if (script_vm_func_0023ec3c(kFirstDrawLimit) >= kFirstDrawThreshold) {
        const u32 master2 =
            *reinterpret_cast<const u32*>(static_cast<u8*>(*context) +
                                          kMasterFlags2Offset);
        if ((master2 & kMasterFlags2Bit) == 0u) {
            return ui_func_00250fb4(entries);
        }
    }

    // 0x003CF33C..0x003CF38C: choose a collected value and resolve records.
    const u32 index = static_cast<u16>(count - 1);
    const s32 draw = script_vm_func_0023ec3c(static_cast<s32>(index));
    const s32 value =
        *reinterpret_cast<const s32*>(entries + static_cast<u32>(draw) *
                                                   kScratchStride);

    const u8* const base = static_cast<const u8*>(*context);
    u8* const flag_table =
        *reinterpret_cast<u8* const*>(base + kFlagTableOffset);
    u8* const flag_record =
        flag_table + static_cast<u32>(value) * kFlagStride;

    battle_func_00246f90(key, owner, flag_record, 0x200, kActionMode);

    const s32 unit_id =
        *reinterpret_cast<const s16*>(flag_record + kUnitIdOffset);
    u8* const row = ui_func_00282b94(*context, unit_id);

    // 0x003CF390..0x003CF3A8: clear +0x1C8, set bit 4 of +0x1CA.
    *reinterpret_cast<u16*>(row + kRowClearOffset) = 0;
    *reinterpret_cast<u16*>(row + kRowFlagOffset) = static_cast<u16>(
        *reinterpret_cast<const u16*>(row + kRowFlagOffset) | kRowFlag);

    // 0x003CF3AC..0x003CF3B4: (0x1C, row, 1).
    battle_func_0022a76c(kActionId,
                         static_cast<u32>(reinterpret_cast<uintptr_t>(row)),
                         kActionMode);

    // 0x003CF3B8..0x003CF3C4: return fp, unwind, tail-call the free wrapper.
    return ui_func_00250fb4(entries);
}

// DECOMP_FUNC(0x00256ffc, 460)
//
// Expands one 24-byte record of the frame list hanging off `self+0x10` into an
// 0x38-byte output block: a top-left corner (x, y), half extents, a record word,
// the texture object, four texture-space coordinates, a 1/2/3 style tag, a
// table value, and the texture's two integer scales converted to float.
//
// Recovered contract (ARM 0x00256FFC..0x002571C7):
//   * `self = r0`, `out = r1`.  r2, r3, r12 and s0-s8 are scratch; only r4-r6
//     are saved and the stack is balanced again before `pop {r4,r5,r6}` /
//     `bx lr`.  The trailing pool word at 0x002571C4 is 0x3F000000 (0.5f).
//   * `state = *(u8**)self+0x10`, `root = *(u8**)self`, `control =
//     *(u8**)state+0x0C`; the loads happen in exactly that order.
//   * 0x00257010: when `control+0x10` has bit 28 set the routine returns without
//     touching `out`.
//   * 0x00257018: `hold = *(s32*)state+0x08`.  When `hold > 0` (signed) it is
//     decremented and stored back, and the frame index is not touched.
//   * 0x00257028: otherwise `next = (u32)(*(s32*)state+0x04) + 1` is stored;
//     when `count = *(u32*)control+0x0C` is not greater than `next` (unsigned
//     `bhi`) the index wraps: with `control+0x10 & 0x10` the u16 at `self+0x14`
//     is cleared and the index becomes `count - 1`, otherwise the index becomes
//     0.  The hold value is then reloaded as the s16 at
//     `*(u8**)state+0x10 + 24*index + 0x12`.
//   * 0x00257080: the same index selects the record `records + 24*index`.
//   * 0x00257090: bit 0 of `control+0x10` selects the value: when set it is the
//     s32 at `*(u32*)root + *(u32*)control+0x04 + 4*index` (`ldr r2,[ip]`
//     dereferences the root word before the raw `add`), otherwise -1.  It is
//     stored at `out+0x2C`.
//   * 0x002570B4: `texture = (*(u8**)root+0x14)[(s16)record+0x10]` (the halfword
//     is sign-extended and scaled by 4).
//   * 0x002570C4: style is 2 when bit 1 of `control+0x10` is set; otherwise 3
//     when bit 2 is set, else 1.  It is stored as u16 at `out+0x28`.
//   * 0x002570D0: `scale_u = (f32)*(s32*)texture+0x14` and
//     `scale_v = (f32)*(s32*)texture+0x18` (integer loads then
//     `vcvt.f32.s32`); they are stored at `out+0x30`/`out+0x34` and used as the
//     divisors below (a zero scale yields a signed infinity, as in the VFP
//     divides).
//   * 0x002570F4: `out+0x10 = *(u32*)record+0x14`, `out+0x14 = texture`.
//   * 0x00257100: eight signed halfwords of the record.  Fields +0x08/+0x0A/
//     +0x0C/+0x0E are arithmetically shifted right by 4 and become
//     `out+0x18/+0x1C/+0x20/+0x24` after division by scale_u/scale_v
//     (u by scale_u, v by scale_v).  Fields +0x00/+0x02 become the half extents
//     `(f32)field * 0.5f` at `out+0x08`/`out+0x0C`; the corner is that half
//     extent minus fields +0x04/+0x06, stored at `out+0x00`/`out+0x04`.
//
// No calls of any kind.  The only memory written outside `out` is the u16 at
// `self+0x14` on the wrap path.
namespace ui_256ffc {

constexpr u32 kRootPointer = 0x00;         // 0x00257004 `ldr ip,[r0]`
constexpr u32 kStatePointer = 0x10;        // 0x00257000 `ldr r2,[r0,#0x10]`
constexpr u32 kLoopField = 0x14;           // 0x00257054 `strh r4,[r0,#0x14]`

constexpr u32 kStateIndex = 0x04;          // 0x00257028/0x00257064/0x00257080
constexpr u32 kStateHold = 0x08;           // 0x00257018..0x00257020/0x0025707C
constexpr u32 kStateControl = 0x0C;        // 0x00257008 `ldr r3,[r2,#0xc]`
constexpr u32 kStateRecords = 0x10;        // 0x00257068/0x00257088

constexpr u32 kControlValueOffset = 0x04;  // 0x002570A4 `ldr r5,[r3,#4]`
constexpr u32 kControlCount = 0x0C;        // 0x00257034 `ldr r5,[r3,#0xc]`
constexpr u32 kControlFlags = 0x10;        // 0x0025700C/0x00257040/0x00257084

constexpr u32 kFlagSuppress = 0x10000000;  // 0x00257010 `tst r4,#0x10000000`
constexpr u32 kFlagValueTable = 0x01;      // 0x00257090 `tst r0,#1`
constexpr u32 kFlagStyle2 = 0x02;          // 0x002570C4 `tst r3,#2`
constexpr u32 kFlagStyle3 = 0x04;          // 0x002570E4 `tst r3,#4`
constexpr u32 kFlagWrapClear = 0x10;       // 0x00257048 `tst r5,#0x10`

constexpr u32 kRecordStride = 24;          // `add r5,r4,r4,lsl #1` then `lsl #3`
constexpr u32 kRecordHold = 0x12;          // 0x0025706C `mov r5,#0x12`
constexpr u32 kRecordTextureIndex = 0x10;  // 0x002570B8 `ldrsh ip,[r0,#0x10]`
constexpr u32 kRecordMeta = 0x14;          // 0x002570F4 `ldr r3,[r0,#0x14]`

constexpr u32 kRootTextureTable = 0x14;    // 0x002570B4 `ldr r2,[ip,#0x14]`
constexpr u32 kTextureScaleU = 0x14;       // 0x002570CC `add r4,r2,#0x14`
constexpr u32 kTextureScaleV = 0x18;

constexpr f32 kHalf = 0.5f;                // pool word at 0x002571C4

}  // namespace ui_256ffc

extern "C" void ui_func_00256ffc(void* self, void* output) {
    using namespace ui_256ffc;

    u8* const object = static_cast<u8*>(self);
    u8* const out = static_cast<u8*>(output);

    // 0x00257000..0x0025700C: pointer load order is preserved.
    u8* const state =
        *reinterpret_cast<u8* const*>(object + kStatePointer);
    u8* const root =
        *reinterpret_cast<u8* const*>(object + kRootPointer);
    u8* const control =
        *reinterpret_cast<u8* const*>(state + kStateControl);

    // 0x00257010..0x00257014: bit 28 suppresses the entire update.
    if ((*reinterpret_cast<const u32*>(control + kControlFlags) &
         kFlagSuppress) != 0u) {
        return;
    }

    // 0x00257018..0x0025707C: hold counter or advance the frame index.
    const s32 hold = *reinterpret_cast<const s32*>(state + kStateHold);
    if (hold > 0) {
        *reinterpret_cast<s32*>(state + kStateHold) = hold - 1;
    } else {
        const u32 next = static_cast<u32>(
            *reinterpret_cast<const s32*>(state + kStateIndex)) + 1u;
        *reinterpret_cast<u32*>(state + kStateIndex) = next;

        // 0x00257034..0x0025703C: `bhi` skips the wrap when count > next.
        const u32 count =
            *reinterpret_cast<const u32*>(control + kControlCount);
        if (count <= next) {
            if ((*reinterpret_cast<const u32*>(control + kControlFlags) &
                 kFlagWrapClear) != 0u) {
                *reinterpret_cast<u16*>(object + kLoopField) = 0;
                *reinterpret_cast<u32*>(state + kStateIndex) = count - 1u;
            } else {
                *reinterpret_cast<u32*>(state + kStateIndex) = 0;
            }
        }

        // 0x00257064..0x0025707C: reload index, s16 hold value from the record.
        const u32 held_index =
            *reinterpret_cast<const u32*>(state + kStateIndex);
        const u8* const records =
            *reinterpret_cast<u8* const*>(state + kStateRecords);
        *reinterpret_cast<s32*>(state + kStateHold) =
            *reinterpret_cast<const s16*>(records +
                                          held_index * kRecordStride +
                                          kRecordHold);
    }

    // 0x00257080..0x00257098: current index, flags and 24-byte record.
    const u32 index = *reinterpret_cast<const u32*>(state + kStateIndex);
    const u32 flags = *reinterpret_cast<const u32*>(control + kControlFlags);
    const u8* const records =
        *reinterpret_cast<u8* const*>(state + kStateRecords);
    const u8* const record = records + index * kRecordStride;

    // 0x00257090..0x002570B0: table value when flag bit 0 is set, else -1.
    s32 value = -1;
    if ((flags & kFlagValueTable) != 0u) {
        const u8* const table = *reinterpret_cast<u8* const*>(root);
        const u8* const entries =
            table + *reinterpret_cast<const u32*>(control + kControlValueOffset);
        value = *reinterpret_cast<const s32*>(entries + index * 4u);
    }
    *reinterpret_cast<s32*>(out + 0x2C) = value;

    // 0x002570B4..0x002570C0: texture table indexed by a signed halfword.
    const u8* const textures =
        *reinterpret_cast<u8* const*>(root + kRootTextureTable);
    const s32 texture_index =
        *reinterpret_cast<const s16*>(record + kRecordTextureIndex);
    const u8* const texture = *reinterpret_cast<u8* const*>(
        textures + static_cast<u32>(texture_index) * 4u);

    // 0x002570C4..0x002570F0: style halfword; the flags are re-read here.
    const u32 style_flags =
        *reinterpret_cast<const u32*>(control + kControlFlags);
    u16 style = 1;
    if ((style_flags & kFlagStyle2) != 0u) {
        style = 2;
    } else if ((style_flags & kFlagStyle3) != 0u) {
        style = 3;
    }
    *reinterpret_cast<u16*>(out + 0x28) = style;

    // 0x002570D0..0x002570DC: signed integer texture scales.
    const f32 scale_u = static_cast<f32>(
        *reinterpret_cast<const s32*>(texture + kTextureScaleU));
    const f32 scale_v = static_cast<f32>(
        *reinterpret_cast<const s32*>(texture + kTextureScaleV));

    // 0x002570F4..0x00257100: record word and texture pointer.
    *reinterpret_cast<u32*>(out + 0x10) =
        *reinterpret_cast<const u32*>(record + kRecordMeta);
    *reinterpret_cast<u32*>(out + 0x14) = static_cast<u32>(
        reinterpret_cast<uintptr_t>(texture));

    // 0x00257100..0x00257140: eight signed record halfwords.
    const s32 origin_x = *reinterpret_cast<const s16*>(record + 0x00);
    const s32 origin_y = *reinterpret_cast<const s16*>(record + 0x02);
    const s32 pivot_x = *reinterpret_cast<const s16*>(record + 0x04);
    const s32 pivot_y = *reinterpret_cast<const s16*>(record + 0x06);
    const s32 edge_u0 = *reinterpret_cast<const s16*>(record + 0x08) >> 4;
    const s32 edge_v0 = *reinterpret_cast<const s16*>(record + 0x0A) >> 4;
    const s32 edge_u1 = *reinterpret_cast<const s16*>(record + 0x0C) >> 4;
    const s32 edge_v1 = *reinterpret_cast<const s16*>(record + 0x0E) >> 4;

    const f32 half_x = static_cast<f32>(origin_x) * kHalf;
    const f32 half_y = static_cast<f32>(origin_y) * kHalf;

    // 0x00257140..0x002571B8: final output block (0x38 bytes).
    *reinterpret_cast<f32*>(out + 0x00) = half_x - static_cast<f32>(pivot_x);
    *reinterpret_cast<f32*>(out + 0x04) = half_y - static_cast<f32>(pivot_y);
    *reinterpret_cast<f32*>(out + 0x08) = half_x;
    *reinterpret_cast<f32*>(out + 0x0C) = half_y;
    *reinterpret_cast<f32*>(out + 0x18) = static_cast<f32>(edge_u0) / scale_u;
    *reinterpret_cast<f32*>(out + 0x1C) = static_cast<f32>(edge_v0) / scale_v;
    *reinterpret_cast<f32*>(out + 0x20) = static_cast<f32>(edge_u1) / scale_u;
    *reinterpret_cast<f32*>(out + 0x24) = static_cast<f32>(edge_v1) / scale_v;
    *reinterpret_cast<f32*>(out + 0x30) = scale_u;
    *reinterpret_cast<f32*>(out + 0x34) = scale_v;
}

// DECOMP_FUNC(0x001f6528, 464)
//
// Recovered contract (ARM 0x001F6528..0x001F66D4; the last 36 bytes are the
// literal pool):
//   * `owner` (r0) supplies `state = owner->state_24`; the display record is
//     `state + 0xC0`.  `count = state->count_b8` and the frame value is
//     `owner->frame_1c`, but the frame is only read when `count != 0`; a zero
//     count keeps it at zero and takes the default-initialisation branch.
//   * That branch runs when `count == 0 || owner->frame_1c == 0`.  It writes
//     the four defaults 200.0f, 120.0f, 400.0f, 240.0f to display +0x10,
//     +0x14, +0x20 and +0x24, clears the floats at +0x18/+0x1C, and copies
//     `state->value_28` to display +4.
//   * A signed `count < frame` test then zeroes display byte +3 and returns.
//   * Normal path: 0x002698F4(state, state+0x24, frame, count) returns a packed
//     colour.  0x00257614 converts `owner->color_10` into four normalized
//     floats at 0x004EA91C; those are copied to 0x004EA92C, the sample colour
//     is converted into 0x004EA91C by a second 0x00257614 call, and the two
//     vectors are multiplied in place.  Each product is scaled by 255.0f,
//     truncated to u32, and the low bytes are written in reverse order to
//     display +0..+3 (display[0] = component3, display[3] = component0).
//   * Finally 0x00269768 samples `state+0x34` and `state+0x60`: the first
//     result is scaled by 0.01f, biased by 1.0f and stored at display +0xC;
//     the second result is scaled by 0.01f and stored at display +8.  All
//     calls are direct; there are no indirect calls, stack arguments, loops,
//     or callee-saved results.  The original only additionally saves d8
//     because it keeps the 0.01f constant in s16.

extern "C" u32 func_002698f4(void* source, void* palette, s32 frame,
                             s32 count);
extern "C" void func_00257614(u32 color);
extern "C" f32 func_00269768(void* curve, s32 frame, s32 count);

namespace func_1f6528 {

// Literal pool at 0x001F66D4..0x001F66F4.
constexpr u32 kColorBlockAddress = 0x004EA81C;  // 0x001F66E8 -> 0x001F65B4
constexpr u32 kColorCurrentOffset = 0x100;      // -> 0x004EA91C
constexpr u32 kColorPreviousOffset = 0x110;     // -> 0x004EA92C

constexpr f32 kInitValue10 = 200.0f;   // 0x43480000
constexpr f32 kInitValue14 = 120.0f;   // 0x42F00000
constexpr f32 kInitValue20 = 400.0f;   // 0x43C80000
constexpr f32 kInitValue24 = 240.0f;   // 0x43700000
constexpr f32 kColorScale = 255.0f;    // 0x437F0000
constexpr f32 kCurveStep = 0.01f;      // 0x3C23D70A
constexpr f32 kCurveBias = 1.0f;       // 0x3F800000

struct __attribute__((packed, may_alias)) Display {
    u8 color_00[4];  // +0x00: packed bytes [component3, 2, 1, 0]
    u32 value_04;    // +0x04: copied from state->value_28 on init
    f32 value_08;    // +0x08: second 0x00269768 sample * 0.01f
    f32 value_0c;    // +0x0C: first 0x00269768 sample * 0.01f + 1.0f
    f32 value_10;    // +0x10: default 200.0f
    f32 value_14;    // +0x14: default 120.0f
    f32 value_18;    // +0x18: cleared on init
    f32 value_1c;    // +0x1C: cleared on init
    f32 value_20;    // +0x20: default 400.0f
    f32 value_24;    // +0x24: default 240.0f
};

struct __attribute__((packed, may_alias)) State {
    u8 pad_00[0x24];
    u8 palette_24[0x04];  // +0x24: first word handed to 0x002698F4
    u32 value_28;         // +0x28: copied to display +4 on init
    u8 pad_2c[0x08];
    u8 curve_34[0x2C];    // +0x34: first 0x00269768 sampling record
    u8 curve_60[0x58];    // +0x60: second 0x00269768 sampling record
    s32 count_b8;         // +0xB8: signed record count
    u8 pad_bc[0x04];
    Display display_c0;   // +0xC0
};

struct __attribute__((packed, may_alias)) Owner {
    u8 pad_00[0x10];
    u32 color_10;     // +0x10: packed colour converted by 0x00257614
    u8 pad_14[0x08];
    s32 frame_1c;     // +0x1C: read only when count != 0
    u8 pad_20[0x04];
    State* state_24;  // +0x24
};

}  // namespace func_1f6528

extern "C" void func_001f6528(func_1f6528::Owner* owner) {
    using namespace func_1f6528;

    State* const state = owner->state_24;
    Display* const display = &state->display_c0;

    // 0x001F653C..0x001F654C: `adds`/`ldrne`/`cmpne`/`bne`.  The frame word is
    // only loaded when count is non-zero.
    const s32 count = state->count_b8;
    s32 frame = 0;
    bool initialize = true;
    if (count != 0) {
        frame = owner->frame_1c;
        initialize = frame == 0;
    }

    // 0x001F6550..0x001F6580: default block, only on the initialise path.
    if (initialize) {
        display->value_18 = 0.0f;
        display->value_1c = 0.0f;
        display->value_10 = kInitValue10;
        display->value_14 = kInitValue14;
        display->value_20 = kInitValue20;
        display->value_24 = kInitValue24;
        display->value_04 = state->value_28;
    }

    // 0x001F6584..0x001F6590: signed `count < frame`, `blt` early exit.
    if (count < frame) {
        display->color_00[3] = 0;
        return;
    }

    // 0x001F6594..0x001F65A8: packed sample colour.
    const u32 sampled = func_002698f4(state, state->palette_24, frame, count);

    // 0x001F65AC..0x001F65E0: owner colour -> shared block; save it.
    func_00257614(owner->color_10);

    f32* const current = reinterpret_cast<f32*>(
        kColorBlockAddress + kColorCurrentOffset);
    f32* const previous = reinterpret_cast<f32*>(
        kColorBlockAddress + kColorPreviousOffset);
    previous[0] = current[0];
    previous[1] = current[1];
    previous[2] = current[2];
    previous[3] = current[3];

    // 0x001F65C8..0x001F6610: sample colour -> block, then componentwise
    // multiply by the saved owner colour vector.
    func_00257614(sampled);

    current[0] = current[0] * previous[0];
    current[1] = current[1] * previous[1];
    current[2] = current[2] * previous[2];
    current[3] = current[3] * previous[3];

    // 0x001F6614..0x001F6690: scale by 255, truncate to u32, write bytes in
    // reverse component order.
    const u32 scaled0 = static_cast<u32>(current[0] * kColorScale);
    const u32 scaled1 = static_cast<u32>(current[1] * kColorScale);
    const u32 scaled2 = static_cast<u32>(current[2] * kColorScale);
    const u32 scaled3 = static_cast<u32>(current[3] * kColorScale);

    display->color_00[0] = static_cast<u8>(scaled3);  // 0x001F6684
    display->color_00[1] = static_cast<u8>(scaled2);  // 0x001F6688
    display->color_00[2] = static_cast<u8>(scaled1);  // 0x001F668C
    display->color_00[3] = static_cast<u8>(scaled0);  // 0x001F6690

    // 0x001F6694..0x001F66C8: two curve samples scaled by 0.01f.  The first
    // result (with the 1.0f bias) is stored before the second call, as in the
    // original.
    display->value_0c =
        func_00269768(state->curve_34, frame, count) * kCurveStep + kCurveBias;
    display->value_08 =
        func_00269768(state->curve_60, frame, count) * kCurveStep;
}

extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
// The shared prototype for 0x002BE7FC in this translation unit is `void`, but
// the Thumb formatter returns its byte count in r0 (the loop below advances by
// that count).  Bind the same external symbol through an r0-valued alias.
extern "C" int ui_format_length_002be7fc(char* dst, const char* format, ...)
    __asm__("ui_func_002be7fc");

namespace {

// Literal table at 0x00290C10: the full-width Shift-JIS digits "0".."9",
// each a two-byte glyph followed by a NUL and one alignment-zero byte.
constexpr char kUiDigits_00290a68[10][4] = {
    "\x82\x4F", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
    "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58",
};

} // namespace

// DECOMP_FUNC(0x00290a68, 464)
// 104 ARM instructions through the unconditional pop; the 48 trailing data
// bytes hold the decimal place constant (100000000), the signed-division
// magic (0x66666667), and the ten full-width digit literals above.
//
// Appends the decimal rendering of `value` to `dst` without leading zeroes
// and returns the number of bytes appended.  A zero value is handled by a
// tail call through the 0x002BE7F4 ARM->Thumb veneer into the formatter at
// 0x002BE7FC, so the formatter's result becomes this function's result.  For
// every non-zero value the final loop iteration overwrites r0 with zero and
// that dead residue is the returned word.
extern "C" int ui_func_00290a68(char* dst, s32 value) {
    if (value == 0) {
        return ui_format_length_002be7fc(dst, kUiDigits_00290a68[0]);
    }

    u32 written = 0;
    u32 remaining = static_cast<u32>(value);
    // The place value is compared against the *original* argument, not the
    // remaining value; a negative argument therefore skips every digit.
    for (s32 place = 100000000; place > 0; place /= 10) {
        if (place <= value) {
            const u32 digit = static_cast<u32>(ui_func_002c615c(
                remaining, static_cast<u32>(place)));
            // Only 0..9 have a glyph; a larger first quotient is dropped but
            // still subtracted from the remaining value.
            if (digit < 10) {
                written += static_cast<u32>(ui_format_length_002be7fc(
                    dst + written, kUiDigits_00290a68[digit]));
            }
            remaining -= static_cast<u32>(place) * digit;
        }
    }
    return 0;
}

// DECOMP_FUNC(0x002c2210, 468)
//
// AsdCamera projection/view initializer.  ARM 0x002C2210..0x002C23C3 (109
// instructions through `pop {r4, r5, r6, pc}`) followed by the 32-byte literal
// pool 0x002C23C4..0x002C23E3.
//
// Recovered contract:
//   * Arguments: r0 (`self`) is the 0x508-byte projection block, r1 (`mode`) is
//     stored as one byte at +0x00 and also selects the final tail block.
//   * 0x002C2224 zero-fills exactly 0x508 bytes through 0x002C4B30, then
//     redundantly clears byte +0x01.
//   * 0x002C2230..0x002C2290: one-shot identity fill of the shared 3x4 image
//     at 0x004EFD6C, gated by the low bit of 0x00476634 plus the Thumb
//     test-and-set helper 0x002C00D4.  The image is twelve floats; the helper
//     only reports success when it observed a zero word and stored 1.
//   * 0x002C2298: 0x002C00B4 copies those twelve floats (0x30 bytes) from
//     0x004EFD6C into `self + 0x38`.
//   * 0x002C22A4..0x002C2318: one-shot identity fill of the shared 4x4 image at
//     0x004EFD9C, gated by 0x00476638, followed by 0x002C0000 copying sixteen
//     floats (0x40 bytes) into `self + 0xA8`.
//   * 0x002C231C..0x002C2390: the original repeats the same 0x00476638 gate and
//     the same 0x004EFD9C identity stores, then unconditionally copies sixteen
//     floats into `self + 0xE8`.  The duplication is reproduced as observed;
//     both references resolve to the same guard and image addresses.
//   * 0x002C2394..0x002C23A4: store 5.0f at `self + 0x498` and the low byte of
//     `mode` at +0x00 unconditionally.
//   * Only when the full 32-bit `mode` is non-zero: 0x0011CED4 is called with
//     `self + 0x4A0`, then 5.0f is stored at `self + 0x504` and 1.0f at
//     `self + 0x500`.
//   * No indirect calls.  The function returns void; the final r0 is whatever
//     0x0011CED4 leaves behind and is not part of the contract.
//
// Direct callees (addresses from config/functions.csv):
//   0x002C4B30  engine_func_002c4b30  zero fill
//   0x002C00D4  engine_func_002c00d4  Thumb one-shot test-and-set flag
//   0x002C00B4  battle_func_002c00b4  twelve-float (0x30-byte) image copy
//   0x002C0000  battle_func_002c0000  sixteen-float (0x40-byte) image copy
//   0x0011CED4  engine_func_0011ced4  trailing block initializer
namespace engine_2c2210 {

constexpr u32 kZeroFillSize = 0x508;              // literal 0x00000508

// Shared one-shot images and their guard words (literal pool).
constexpr u32 kEnemyDrawFlagsAddress = 0x00476634;
constexpr u32 kEnemyDrawMatrixAddress = 0x004EFD6C;
constexpr u32 kFilterXPolyFlagsAddress = 0x00476638;
constexpr u32 kFilterXPolyMatrixAddress = 0x004EFD9C;

// Fields of the projection block.
constexpr u32 kModeOffset = 0x00;                 // `strb r6,[r4]`
constexpr u32 kClearedByteOffset = 0x01;          // `strb r0,[r4,#1]`
constexpr u32 kEnemyMatrixOffset = 0x38;          // 0x30-byte copy target
constexpr u32 kProjectionMatrixOffset = 0xA8;     // first 0x40-byte copy
constexpr u32 kViewMatrixOffset = 0xE8;           // second 0x40-byte copy
constexpr u32 kFarPlaneFieldOffset = 0x498;       // self + 0x400 + 0x98
constexpr u32 kModeEndObjectOffset = 0x4A0;       // 0x0011CED4 argument
constexpr u32 kModeEndScaleOffset = 0x500;        // self + 0x400 + 0x100
constexpr u32 kModeEndDistanceOffset = 0x504;     // self + 0x400 + 0x104

// Literal-pool values.
constexpr f32 kZero = 0.0f;                       // 0x00000000
constexpr f32 kOne = 1.0f;                        // 0x3F800000
constexpr f32 kDistance = 5.0f;                   // 0x40A00000

using FloatWord = volatile f32;

inline FloatWord* image_at(u32 address) {
    return reinterpret_cast<FloatWord*>(static_cast<std::uintptr_t>(address));
}

// 0x004EFD6C: twelve-float 3x4 identity image in original store order.
inline void write_enemy_image() {
    FloatWord* const image = image_at(kEnemyDrawMatrixAddress);
    image[0] = kOne;   // +0x00
    image[1] = kZero;  // +0x04
    image[2] = kZero;  // +0x08
    image[3] = kZero;  // +0x0C
    image[4] = kZero;  // +0x10
    image[5] = kOne;   // +0x14
    image[6] = kZero;  // +0x18
    image[7] = kZero;  // +0x1C
    image[8] = kZero;  // +0x20
    image[9] = kZero;  // +0x24
    image[10] = kOne;  // +0x28
    image[11] = kZero; // +0x2C
}

// 0x004EFD9C: sixteen-float 4x4 identity image in original store order.
inline void write_filter_image() {
    FloatWord* const image = image_at(kFilterXPolyMatrixAddress);
    image[0] = kOne;   // +0x00
    image[1] = kZero;  // +0x04
    image[2] = kZero;  // +0x08
    image[3] = kZero;  // +0x0C
    image[4] = kZero;  // +0x10
    image[5] = kOne;   // +0x14
    image[6] = kZero;  // +0x18
    image[7] = kZero;  // +0x1C
    image[8] = kZero;  // +0x20
    image[9] = kZero;  // +0x24
    image[10] = kOne;  // +0x28
    image[11] = kZero; // +0x2C
    image[12] = kZero; // +0x30
    image[13] = kZero; // +0x34
    image[14] = kZero; // +0x38
    image[15] = kOne;  // +0x3C
}

}  // namespace engine_2c2210

// Direct callees.
extern "C" void engine_func_002c4b30(void* destination, u32 size);
extern "C" u32 engine_func_002c00d4(volatile u32* word);
extern "C" void battle_func_002c00b4(void* destination, const void* source);
extern "C" void battle_func_002c0000(void* destination, const void* source);
extern "C" void engine_func_0011ced4(void* object);

extern "C" void engine_func_002c2210(void* self, u32 mode) {
    using namespace engine_2c2210;

    u8* const block = static_cast<u8*>(self);

    // 0x002C2224..0x002C222C: full zero fill, then the redundant byte clear.
    engine_func_002c4b30(block, kZeroFillSize);
    block[kClearedByteOffset] = 0;

    // 0x002C2230..0x002C2290: one-shot 3x4 identity image.
    volatile u32* const enemy_flags = reinterpret_cast<volatile u32*>(
        static_cast<std::uintptr_t>(kEnemyDrawFlagsAddress));
    if ((*enemy_flags & 1u) == 0u && engine_func_002c00d4(enemy_flags) != 0u) {
        write_enemy_image();
    }

    // 0x002C2298..0x002C22A0: twelve-float copy into self + 0x38.
    battle_func_002c00b4(block + kEnemyMatrixOffset,
                         reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(
                                 kEnemyDrawMatrixAddress)));

    // 0x002C22A4..0x002C2318: first one-shot 4x4 identity image.
    volatile u32* const filter_flags = reinterpret_cast<volatile u32*>(
        static_cast<std::uintptr_t>(kFilterXPolyFlagsAddress));
    if ((*filter_flags & 1u) == 0u &&
        engine_func_002c00d4(filter_flags) != 0u) {
        write_filter_image();
    }

    // 0x002C2310..0x002C2318: sixteen-float copy into self + 0xA8.
    battle_func_002c0000(block + kProjectionMatrixOffset,
                         reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(
                                 kFilterXPolyMatrixAddress)));

    // 0x002C231C..0x002C2384: the original repeats the same guard and the same
    // identity stores.  Kept verbatim so the observable helper call sequence
    // matches even when a stub reports success without updating the guard.
    if ((*filter_flags & 1u) == 0u &&
        engine_func_002c00d4(filter_flags) != 0u) {
        write_filter_image();
    }

    // 0x002C2388..0x002C2390: sixteen-float copy into self + 0xE8 (always).
    battle_func_002c0000(block + kViewMatrixOffset,
                         reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(
                                 kFilterXPolyMatrixAddress)));

    // 0x002C2394..0x002C23A4: distance field and the low byte of the mode.
    *reinterpret_cast<volatile f32*>(block + kFarPlaneFieldOffset) = kDistance;
    block[kModeOffset] = static_cast<u8>(mode);
    if (mode == 0u) {
        return;
    }

    // 0x002C23AC..0x002C23B8: trailing block plus the 1.0f / 5.0f pair.
    engine_func_0011ced4(block + kModeEndObjectOffset);
    *reinterpret_cast<volatile f32*>(block + kModeEndDistanceOffset) = kDistance;
    *reinterpret_cast<volatile f32*>(block + kModeEndScaleOffset) = kOne;
}

// Recovered contract for the S4 audio-device teardown.
//
// ARM 0x0034EBC8..0x0034ED8F = 114 instructions through the unconditional
// `pop {r4,r5,r6,r7,pc}`; the twelve bytes at 0x0034ED90 are the literal pool
// 0x0044D0F8 (device block), 0x004C40F8 (memory lock), 0x0044D128 (audio
// thread handle/state).  No argument is read; r8-r11 are untouched.
//
//   * 0x0044D0F8 is the S4 audio-device block modelled by include/nn/mobiclip.h:
//     +0x00 byte gate (written 0), +0x04 device object, +0x08 slot array,
//     +0x0C heap buffer, +0x10 heap object, +0x14 slot count.  Each slot is
//     0x70 bytes (`rsb r1,r4,r4,lsl #3` then `lsl #4`); only +0x00 and +0x04
//     are proven.  0x0044D128 is the 8-byte sync/thread block (handle + state
//     byte) and 0x004C40F8 is the shared AsdMemLock.
//   * [device+0x04] == 0 returns immediately with r0 = 0.
//   * Otherwise: lock, release slot+0x00 of every slot through
//     0x0015A3F4(slot, 1), reloading the count after each iteration, then
//     unlock and clear the byte gate at [device+0x00].
//   * Wait on the audio-thread handle with 0x002C42FC(&out, &handle, 1, 0,
//     -1, -1); a negative Result calls 0x002C5468(Result).  Then
//     [thread+0x04] = 1 and 0x002C41E8(thread) (guarded one-shot wait, a
//     no-op because the byte was just set).  The handle is reloaded; when
//     non-zero it is closed with `svc #0x23` and the word zeroed.
//   * Release the heap object with 0x002C4160, reload it, and when the reload
//     is non-null call 0x002C4160 again plus the free-if-non-null wrapper
//     0x002B2520; zero the field.  Free [device+0x0C] through 0x002C4360 and
//     zero it.
//   * Second slot pass: for every index with (s32)index >= 0 and
//     index < count, lock; release slot+0x00 through 0x002BD620 and zero it;
//     release slot+0x04 through vtable slot +0x04 of the device (device and
//     vtable reloaded per iteration) and zero it; unlock.  The count is
//     reloaded at the latch, so an observer can move the bound.
//   * Write 0xFFFFFFFF to [0x004C40F8+0x08], release the slot array through
//     the same vtable slot, clear [device+0x04], then run 0x0010FE58 ->
//     0x0010FB6C -> (tail) 0x0010FB9C.  The three stages receive the previous
//     stage's r0 and the routine returns 0x0010FB9C's r0.
namespace s4_audio_teardown {

constexpr u32 kDeviceAddress = 0x0044D0F8;   // S4AudioDevice block
constexpr u32 kThreadAddress = 0x0044D128;   // thread handle + state byte
constexpr u32 kLockAddress = 0x004C40F8;     // AsdMemLock

constexpr u32 kGateOffset = 0x00;            // u8  cleared on teardown
constexpr u32 kDeviceOffset = 0x04;          // void* lifetime gate/device
constexpr u32 kSlotBaseOffset = 0x08;        // Slot* array
constexpr u32 kHeapBufferOffset = 0x0C;      // void* freed with 0x002C4360
constexpr u32 kHeapOffset = 0x10;            // void* released twice + freed
constexpr u32 kSlotCountOffset = 0x14;       // u32 reloaded per iteration
constexpr u32 kLockCountOffset = 0x08;       // u32 written 0xFFFFFFFF
constexpr u32 kThreadHandleOffset = 0x00;    // u32 kernel handle
constexpr u32 kThreadStateOffset = 0x04;     // u8  set to 1

constexpr u32 kSlotStride = 0x70;            // 7 * 16 bytes
constexpr u32 kSlotFirstOffset = 0x00;       // released twice
constexpr u32 kSlotSecondOffset = 0x04;      // released through the vtable

constexpr u32 kSlotReleaseMode = 1;          // r1 of 0x0015A3F4
constexpr u32 kWaitCount = 1;                // r2 of 0x002C42FC
constexpr u32 kWaitAll = 0;                  // r3 of 0x002C42FC
constexpr u32 kNoTimeout = 0xFFFFFFFF;       // r4/r5 of 0x002C42FC
constexpr u32 kVtableReleaseIndex = 1;       // vtable slot +0x04

// Slot layout proven by this function only.
struct Slot {
    void* first;                             // +0x00
    void* second;                            // +0x04
    u8 pad_08[kSlotStride - 0x08];
};
static_assert(sizeof(Slot) == kSlotStride, "slot stride");
static_assert(offsetof(Slot, first) == kSlotFirstOffset, "slot+0x00");
static_assert(offsetof(Slot, second) == kSlotSecondOffset, "slot+0x04");

struct DeviceBlock {
    u8 gate;                                 // +0x00, only the byte is cleared
    u8 pad_01[0x03];
    void* device;                            // +0x04
    Slot* slots;                             // +0x08
    void* heap_buffer;                       // +0x0C
    void* heap;                              // +0x10
    u32 slot_count;                          // +0x14
};
static_assert(offsetof(DeviceBlock, device) == kDeviceOffset, "device+0x04");
static_assert(offsetof(DeviceBlock, slots) == kSlotBaseOffset, "device+0x08");
static_assert(offsetof(DeviceBlock, heap_buffer) == kHeapBufferOffset,
              "device+0x0C");
static_assert(offsetof(DeviceBlock, heap) == kHeapOffset, "device+0x10");
static_assert(offsetof(DeviceBlock, slot_count) == kSlotCountOffset,
              "device+0x14");

struct ThreadBlock {
    u32 handle;                              // +0x00
    u8 state;                                // +0x04
    u8 pad_05[0x03];
};
static_assert(offsetof(ThreadBlock, state) == kThreadStateOffset,
              "thread+0x04");

// The two device vtable calls (per slot and for the whole array) pass the
// device object and the object being released; the return value of the final
// call is forwarded to the first shutdown stage.
using DeviceNotify = u32 (*)(void* device, void* object);

// 0x0034EC84: the original forks `svc #0x23` directly (svcCloseHandle).
inline void svc_close_handle(u32 handle) {
#if defined(__arm__)
    register u32 r0 __asm__("r0") = handle;
    __asm__ volatile("svc #0x23" : "+r"(r0) : : "r1", "r2", "r3", "memory");
#else
    (void)_cfg_svc(0x23u, handle);
#endif
}

}  // namespace s4_audio_teardown

namespace s4_audio_teardown_calls {

// 0x002C3AA8 / 0x002C3A24: AsdMemLock acquire/release (asd_symbols.h).
extern "C" void S4AudioTd_LockAcquire(void* lock) __asm__("engine_func_002c3aa8");
extern "C" void S4AudioTd_LockRelease(void* lock) __asm__("engine_func_002c3a24");

// 0x0015A3F4: per-slot audio release, called with mode 1.
extern "C" void S4AudioTd_SlotRelease(void* slot, u32 mode)
    __asm__("func_0015a3f4");

// 0x002C42FC: process-wide-key trampoline (`svc #0x25`).  It writes the
// kernel's r1 to its first argument and returns the signed Result.  The
// function-local handle copy is the one-element handle array at r1.
extern "C" s32 S4AudioTd_WaitThread(u32* out, u32* handles,
                                            u32 count, u32 wait_all,
                                            u32 timeout_lo, u32 timeout_hi)
    __asm__("engine_func_002c42fc");

// 0x002C5468: fatal-result path for a negative Result.
extern "C" void S4AudioTd_AbortOnFailure(s32 result)
    __asm__("engine_func_002c5468");

// 0x002C41E8: flag-guarded one-shot wait (byte +0x04 of the sync block).
extern "C" void S4AudioTd_WaitOnce(void* sync) __asm__("engine_func_002c41e8");

// 0x002C4160: shared-object release used by the sibling teardowns.
extern "C" void S4AudioTd_ObjectRelease(void* object)
    __asm__("script_vm_func_002c4160");

// 0x002B2520: free the object when non-null (tail call to 0x002C4360).
extern "C" void S4AudioTd_FreeIfNotNull(void* object)
    __asm__("engine_func_002b2520");

// 0x002C4360: heap free.
extern "C" void S4AudioTd_Free(void* object) __asm__("engine_func_002c4360");

// 0x002BD620: releases one audio object stored in the slot.
extern "C" void S4AudioTd_AudioObjectRelease(void* object) __asm__("func_002bd620");

// 0x0010FE58 / 0x0010FB6C / 0x0010FB9C: the three shutdown stages.  Each
// receives the previous stage's r0 (the real routines overwrite r0 without
// reading it) and the last one supplies the result of this function.
extern "C" u32 S4Audio_ShutdownStageA(u32 register_0)
    __asm__("func_0010fe58");
extern "C" u32 S4Audio_ShutdownStageB(u32 register_0)
    __asm__("func_0010fb6c");
extern "C" u32 S4Audio_ShutdownStageC(u32 register_0)
    __asm__("func_0010fb9c");

}  // namespace s4_audio_teardown_calls

// DECOMP_FUNC(0x0034ebc8, 468)
extern "C" u32 engine_func_0034ebc8() {
    using namespace s4_audio_teardown;
    using namespace s4_audio_teardown_calls;

    DeviceBlock* const device_block =
        reinterpret_cast<DeviceBlock*>(kDeviceAddress);
    ThreadBlock* const thread = reinterpret_cast<ThreadBlock*>(kThreadAddress);
    u8* const lock = reinterpret_cast<u8*>(kLockAddress);

    // 0x0034EBD4: the device pointer gates the whole teardown.
    if (device_block->device == nullptr) {
        return 0;
    }

    // 0x0034EBE0..0x0034EC1C: first slot pass, under the memory lock.
    S4AudioTd_LockAcquire(lock);
    u32 index = 0;
    u32 count = device_block->slot_count;
    if (count != 0) {
        do {
            Slot* const slot = &device_block->slots[index];
            if (slot->first != nullptr) {
                S4AudioTd_SlotRelease(slot->first, kSlotReleaseMode);
            }
            count = device_block->slot_count;
            ++index;
        } while (index < count);
    }
    S4AudioTd_LockRelease(lock);

    // 0x0034EC2C: clear the device gate byte.
    device_block->gate = 0;

    // 0x0034EC34..0x0034EC70: wait for the audio thread once.
    u32 handles[1] = {thread->handle};
    u32 status_out;
    const s32 status = S4AudioTd_WaitThread(
        &status_out, handles, kWaitCount, kWaitAll, kNoTimeout, kNoTimeout);
    if (status < 0) {
        S4AudioTd_AbortOnFailure(status);
    }
    thread->state = 1;
    S4AudioTd_WaitOnce(thread);

    // 0x0034EC74..0x0034EC88: close the thread handle when still present.
    const u32 thread_handle = thread->handle;
    if (thread_handle != 0) {
        svc_close_handle(thread_handle);
        thread->handle = 0;
    }

    // 0x0034EC8C..0x0034ECC0: heap object release pair, then heap buffer free.
    S4AudioTd_ObjectRelease(device_block->heap);
    void* const heap = device_block->heap;
    if (heap != nullptr) {
        S4AudioTd_ObjectRelease(heap);
        S4AudioTd_FreeIfNotNull(heap);
    }
    device_block->heap = nullptr;

    S4AudioTd_Free(device_block->heap_buffer);
    device_block->heap_buffer = nullptr;

    // 0x0034ECC4..0x0034ED44: second slot pass.  The signed-index test at
    // 0x0034ECD8 and the unsigned bound test at 0x0034ECE0 are both preserved;
    // the count is reloaded at the latch (0x0034ED38).
    index = 0;
    count = device_block->slot_count;
    if (count != 0) {
        do {
            if (static_cast<s32>(index) >= 0 && index < count) {
                S4AudioTd_LockAcquire(lock);
                Slot* const slot = &device_block->slots[index];
                if (slot->first != nullptr) {
                    S4AudioTd_AudioObjectRelease(slot->first);
                    slot->first = nullptr;
                }
                if (slot->second != nullptr) {
                    void* const current_device = device_block->device;
                    void** const vtable =
                        *reinterpret_cast<void***>(current_device);
                    const DeviceNotify notify = reinterpret_cast<DeviceNotify>(
                        vtable[kVtableReleaseIndex]);
                    notify(current_device, slot->second);
                    slot->second = nullptr;
                }
                S4AudioTd_LockRelease(lock);
            }
            count = device_block->slot_count;
            ++index;
        } while (index < count);
    }

    // 0x0034ED48..0x0034ED64: lock state marker, then release the whole array.
    *reinterpret_cast<u32*>(lock + kLockCountOffset) = 0xFFFFFFFFu;
    void* const live_device = device_block->device;
    void** const live_vtable = *reinterpret_cast<void***>(live_device);
    const DeviceNotify release =
        reinterpret_cast<DeviceNotify>(live_vtable[kVtableReleaseIndex]);
    const u32 notify_result = release(live_device, device_block->slots);
    device_block->device = nullptr;

    // 0x0034ED6C..0x0034ED84: r0 is chained through the shutdown stages.
    const u32 stage_a = S4Audio_ShutdownStageA(notify_result);
    const u32 stage_b = S4Audio_ShutdownStageB(stage_a);
    return S4Audio_ShutdownStageC(stage_b);
}

// Direct calls made by ui_func_002eb39c (addresses follow config/functions.csv).
// 0x002B087C - battle record lookup for a u16 id. The returned record's byte
//              +2 and u16 fields +0x24..+0x32 are consumed below.
extern "C" const u8* battle_func_002b087c(u16 id);
// 0x002BD25C - text lookup for a u16 id; returns a C string.
extern "C" const char* script_vm_func_002bd25c(u16 id);
// 0x002BD020 - record/table lookup for (u16 id, flag); returns a C string.
extern "C" const char* script_vm_func_002bd020(u16 id, s32 flag);
// 0x002BE7FC - Thumb variadic formatter reached with blx; writes into the
//              destination. Declared at file scope above; reused here.
// 0x0029EC6C - entity-id predicate returning 0/1 in the low byte.
//              Declared at file scope above; reused here.
// 0x0027DD78 - work-context selector (index 0) returning a transform object.
extern "C" void* ui_func_0027dd78(u32 index);
// 0x0026330C - projects a three-word source vector through a transform object
//              into an output buffer (out[0..1] floats, out[2] word).
extern "C" void ui_func_0026330c(float* output, u32 index, void* context,
                                 const float* input);

namespace func_2eb39c {
// Global cell 0x00439C60 holds the target-select work object; its first word
// points at the reticle record populated here.
constexpr u32 kWorkPointerAddress = 0x00439C60u;
constexpr u32 kReticleOffset = 0x00u;
// The literal 0x43520000 (also the bit pattern of 210.0f) is compared against
// the projected vector's first word as a signed 32-bit integer.
constexpr s32 kProjectedThresholdBits = 0x43520000;
// The eight unit fields at +0x24..+0x32 are scaled by 1024 (logical >>10).
constexpr u32 kUnitFieldScaleShift = 10;
constexpr u32 kUnitFieldFirst = 0x24u;
constexpr u32 kUnitFieldCount = 8u;

inline u32 bits_of(const f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}
}  // namespace func_2eb39c

// DECOMP_FUNC(0x002eb39c, 472)
//
// Fills the target reticle record (work->reticle_data via 0x00439C60) for one
// unit id. Two text buffers are formatted with "%s" from the id's description
// lookups, a state byte and a word come from the battle record, eight scaled
// u16 record fields and six caller bytes are copied, the caller's 3-word
// position is stored at +0x5C, and 0x0026330C projects it into +0x68/+0x6C.
// The projected first word selects between two depth values written to +0xF4;
// the branch also records its direction in the byte at +0xE4.
//
// Signature: r0 = position, r1 = unit id, r2..r3 = first two bytes, and the
// four remaining bytes arrive on the stack. The original leaves r0 undefined
// (the function has no return contract).
extern "C" void ui_func_002eb39c(const u32* position, u16 unit_id, u8 b0,
                                 u8 b1, u8 b2, u8 b3, u8 b4, u8 b5) {
    using namespace func_2eb39c;

    u8* const work = *reinterpret_cast<u8**>(kWorkPointerAddress);
    u8* const record = *reinterpret_cast<u8**>(work + kReticleOffset);

    // The original looks up the record once, before the two formatters run,
    // and keeps using that pointer afterwards.
    const u8* const unit = battle_func_002b087c(unit_id);

    ui_func_002be7fc(reinterpret_cast<char*>(record + 0x04), "%s",
                     script_vm_func_002bd25c(unit_id));
    ui_func_002be7fc(reinterpret_cast<char*>(record + 0x2C), "%s",
                     script_vm_func_002bd020(unit_id, 0));

    record[0x24] = static_cast<u8>(ui_func_0029ec6c(unit_id));
    *reinterpret_cast<u32*>(record + 0x28) = unit[2];

    for (u32 i = 0; i < kUnitFieldCount; ++i) {
        const u16 field = *reinterpret_cast<const u16*>(
            unit + kUnitFieldFirst + i * 2u);
        record[0x4C + i] =
            static_cast<u8>(field >> kUnitFieldScaleShift);
    }

    record[0x54] = b0;
    record[0x55] = b1;
    record[0x56] = b2;
    record[0x57] = b3;
    record[0x58] = b4;
    record[0x59] = b5;

    // The caller's position is copied first; the projector reads it back from
    // the record itself rather than from `position`.
    *reinterpret_cast<u32*>(record + 0x5C) = position[0];
    *reinterpret_cast<u32*>(record + 0x60) = position[1];
    *reinterpret_cast<u32*>(record + 0x64) = position[2];

    f32 projected[3];
    ui_func_0026330c(projected, 0, ui_func_0027dd78(0),
                     reinterpret_cast<const f32*>(record + 0x5C));
    *reinterpret_cast<f32*>(record + 0x68) = projected[0];
    *reinterpret_cast<f32*>(record + 0x6C) = projected[1];

    const f32 value = projected[0];
    if (static_cast<s32>(bits_of(value)) > kProjectedThresholdBits) {
        record[0xE4] = 0;
        *reinterpret_cast<f32*>(record + 0xF4) =
            value - *reinterpret_cast<const f32*>(record + 0x78);
    } else {
        record[0xE4] = 1;
        *reinterpret_cast<f32*>(record + 0xF4) =
            (*reinterpret_cast<const f32*>(record + 0x70) +
             *reinterpret_cast<const f32*>(record + 0xD8)) -
            value;
    }
}

// DECOMP_FUNC(0x002fb5c8, 472)
//
// Recovered contract (ARM 0x002FB5C8..0x002FB787 = 113 instructions through
// `pop {r4,r5,r6,r7,r8,sb,sl,fp,pc}`; the five words at 0x002FB78C..0x002FB79F
// are the literal pool 0x00464AF0, 0x00472180, "shadow", 0x00472288):
//
//   s32 engine_func_002fb5c8(void* resource);
//
//   * r0 (`resource`, held in sl) is the object whose +0x164/+0x168 pointer
//     vector is walked.  It is also the receiver of the three vtable type
//     queries.  No stack arguments; the routine returns 1 on completion, 0 from
//     either global gate.  All callee-saved registers are preserved.
//   * Two entry gates read the process-wide manager at 0x00464AF0: byte +1 must
//     be non-zero and the pointer at +0x80 must be non-zero, otherwise the
//     routine returns the zero it loaded.
//   * The resource is matched through the engine's type-chain idiom
//     (`ldr r0,[obj]; ldr r1,[r0,#8]; blx r1`, then first-word links) against
//     0x00472180.  A successful match keeps `resource` (r5); a null resource or
//     a chain ending in null leaves r5 = 0, and the vector fields are then read
//     through address 0x164/0x168 exactly as the original does.
//   * The loop bound is recomputed from memory on every iteration:
//     `count = (s32)(*(u32*)(model+0x168) - *(u32*)(model+0x164)) >> 2`
//     (arithmetic shift) and the index/count comparison is signed (`blt`).
//     Index 0 is compared before the first element, and a null/zero begin
//     pointer is not guarded.  Each element is `*(u32**)(model+0x164)`[index].
//   * Per element: `descriptor = *(u32*)(element+0x08)`; the relative pointer
//     at `descriptor+0x14` resolves to a name-table node (or 0).  The routine
//     calls 0x002C3290("shadow") for the key length and 0x002C31E8(&slot,
//     "shadow", length) with a stack slot holding that node.  The returned node
//     is followed through the relative pointer at +0x0C to a value object, or 0
//     when either link is zero/absent.
//   * Value object: the tag word at +0 is tested with 0x20000000.  When the bit
//     is clear the base becomes 0 and the kind is read from address 0x10 (a
//     latent low read, not an empty-property fallback).  The kind is signed:
//       - `<= 0`: with manager byte +1 set, 0x002A34A4(element, 1, *(f32*)
//         (0x00464AF0+0x60)); then the next element.
//       - `== 2`: with manager byte +1 set, 0x002A34A4(element, 1, *(f32*)
//         (0x00464AF0+0x64)); then falls into the status store.
//       - any other positive kind: no setter.
//   * Status store (reached by `==2` and by positive kinds other than 2): the
//     resource is matched again, this time against 0x00472288, and the word at
//     matched+0x21C is set to 1 (the original builds the word from a byte
//     local; with a zeroed stack it is 0x00000001).  A failed second match
//     writes through address 0x21C, like the original.
//   * Manager byte +1 is re-read before each setter call, so a callee that
//     clears it suppresses later setter calls but not the status store.
//   * Direct calls: 0x002C3290 (string length), 0x002C31E8 (name-tree find),
//     0x002A34A4 (mode-1 render initialisation).  The vtable query and the
//     type-chain links are the only indirect calls/targets.
namespace engine_2fb5c8 {

// Process-wide AsdModel manager (0x00464AF0).
constexpr u32 kManagerAddress = 0x00464AF0;
constexpr u32 kManagerEnableByte01 = 0x01;   // u8 gate re-read at each setter
constexpr u32 kManagerListPointer80 = 0x80;  // u32 gate, value never used
constexpr u32 kManagerValue60 = 0x60;        // f32, `<= 0` setter weight
constexpr u32 kManagerValue64 = 0x64;        // f32, `== 2` setter weight

// Type-info identities compared against the vtable chain.
constexpr u32 kModelTypeInfo = 0x00472180;
constexpr u32 kStatusTypeInfo = 0x00472288;

// Resource/model pointer vector.
constexpr u32 kModelVectorBegin164 = 0x164;
constexpr u32 kModelVectorEnd168 = 0x168;
constexpr u32 kVectorShift = 2;  // 32-bit pointer stride

// Per-element descriptor and relative pointers.
constexpr u32 kElementDescriptor08 = 0x08;
constexpr u32 kDescriptorTableField14 = 0x14;
constexpr u32 kFoundValueField0C = 0x0C;

// Value object.
constexpr u32 kValueTagMask = 0x20000000;
constexpr u32 kValueKind10 = 0x10;

// Status word written to the 0x00472288 match.
constexpr u32 kStatusOffset21C = 0x21C;
constexpr u32 kStatusValue = 1;

// 0x002A34A4 selector used by both callers in this revision.
constexpr s32 kSetterMode = 1;

constexpr char kShadowName[] = "shadow";

// Absolute-address loads/stores are deliberately opaque: the original reads
// address 0x10/0x21C and follows chain links through zero without a guard, and
// treating those values as ordinary pointers would let the optimiser assume
// they are valid.
__attribute__((always_inline)) inline u8 load_u8(u32 address) {
    return *reinterpret_cast<const volatile u8*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline f32 load_f32(u32 address) {
    return *reinterpret_cast<const volatile f32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

// `ldr r0,[obj]; ldr r1,[r0,#8]; blx r1` then the first-word chain walk:
// `ldr r0,[r0]; cmp r0,#0; bne link`.  Returns the object address on a match
// and 0 when the resource is null or the chain reaches null.
u32 match_object(u32 object, u32 type_info) {
    if (object == 0) {
        return 0;
    }
    using TypeInfoQuery = void* (*)(void*);
    const u32 vtable = load_u32(object);
    const u32 query = load_u32(vtable + 8);
    u32 current = reinterpret_cast<u32>(
        reinterpret_cast<TypeInfoQuery>(static_cast<uintptr_t>(query))(
            reinterpret_cast<void*>(static_cast<uintptr_t>(object))));
    while (current != type_info) {
        current = load_u32(current);
        if (current == 0) {
            return 0;
        }
    }
    return object;
}

// `sub r0, end, begin; cmp index, r0, asr #2` with a signed `blt`/`bge`.
inline s32 signed_count(u32 begin, u32 end) {
    return static_cast<s32>(end - begin) >> kVectorShift;
}

}  // namespace engine_2fb5c8

// Direct call declarations.  Addresses follow config/functions.csv.
namespace engine_2fb5c8_calls {

// 0x002C3290: ARM string length; r0 = text, returns the count before the NUL.
extern "C" u32 engine_func_002c3290(const char* text);

// 0x002C31E8: name-tree lookup; r0 = pointer to the tree-root slot, r1 = key,
// r2 = key length, returns the matching node or null.
extern "C" void* engine_func_002c31e8(void** tree_ref, const char* key,
                                      u32 key_len);

// 0x002A34A4: mode-1 render initialisation; r0 = element, r1 = mode,
// s0 = weight.  The return value is not observed here.
extern "C" void engine_func_002a34a4(void* element, s32 mode, f32 weight);

}  // namespace engine_2fb5c8_calls

extern "C" s32 engine_func_002fb5c8(void* resource_pointer) {
    using namespace engine_2fb5c8;
    using namespace engine_2fb5c8_calls;

    const u32 resource = reinterpret_cast<u32>(resource_pointer);

    // 0x002FB5D8..0x002FB5F0: manager enable byte and list pointer gates.
    if (load_u8(kManagerAddress + kManagerEnableByte01) == 0) {
        return 0;
    }
    if (load_u32(kManagerAddress + kManagerListPointer80) == 0) {
        return 0;
    }

    // 0x002FB5F4..0x002FB630: first type match against 0x00472180.
    const u32 model = match_object(resource, kModelTypeInfo);

    // 0x002FB630..0x002FB644: initial signed bound check.  `index` and the
    // count are signed; the vectors are re-read on every pass.
    s32 index = 0;
    for (;;) {
        const u32 begin = load_u32(model + kModelVectorBegin164);
        const u32 end = load_u32(model + kModelVectorEnd168);
        const s32 count = signed_count(begin, end);
        if (!(index < count)) {
            break;
        }

        // 0x002FB648..0x002FB654: current element pointer.
        const u32 element =
            load_u32(begin + static_cast<u32>(index) * sizeof(u32));

        // 0x002FB658..0x002FB678: descriptor relative name table.
        const u32 descriptor = load_u32(element + kElementDescriptor08);
        const u32 table_field = descriptor + kDescriptorTableField14;
        const u32 table_rel = load_u32(table_field);
        const u32 table = table_rel != 0 ? table_field + table_rel : 0u;

        // The slot word is written before the null/name test; the key literal
        // is always non-null, so only the table pointer gates the lookup.
        u8* slot = reinterpret_cast<u8*>(static_cast<uintptr_t>(table));
        u32 value_object = 0;
        if (table != 0) {
            // 0x002FB67C..0x002FB690: key length then tree lookup.
            const u32 length = engine_func_002c3290(kShadowName);
            void* const found = engine_func_002c31e8(
                reinterpret_cast<void**>(&slot), kShadowName, length);
            if (found != nullptr) {
                // 0x002FB6A0..0x002FB6B0: relative value at found+0x0C.
                const u32 found_address = reinterpret_cast<u32>(found);
                const u32 value_field = found_address + kFoundValueField0C;
                const u32 value_rel = load_u32(value_field);
                value_object =
                    value_rel != 0 ? value_field + value_rel : 0u;
            }
        }

        // 0x002FB6B8..0x002FB744: value classification and status store.
        if (value_object != 0) {
            const u32 tag = load_u32(value_object);
            const u32 base = (tag & kValueTagMask) != 0 ? value_object : 0u;
            const s32 kind = static_cast<s32>(load_u32(base + kValueKind10));

            if (kind <= 0) {
                // 0x002FB748..0x002FB764: `<= 0` weight path.  This path skips
                // the status store.
                if (load_u8(kManagerAddress + kManagerEnableByte01) != 0) {
                    engine_func_002a34a4(
                        reinterpret_cast<void*>(static_cast<uintptr_t>(element)),
                        kSetterMode, load_f32(kManagerAddress + kManagerValue60));
                }
                ++index;
                continue;
            }

            if (kind == 2) {
                // 0x002FB6E0..0x002FB6FC: `== 2` weight path.
                if (load_u8(kManagerAddress + kManagerEnableByte01) != 0) {
                    engine_func_002a34a4(
                        reinterpret_cast<void*>(static_cast<uintptr_t>(element)),
                        kSetterMode, load_f32(kManagerAddress + kManagerValue64));
                }
            }

            // 0x002FB700..0x002FB744: second type match and status word.
            const u32 status_object = match_object(resource, kStatusTypeInfo);
            store_u32(status_object + kStatusOffset21C, kStatusValue);
        }

        // 0x002FB768..0x002FB77C: increment and signed re-test.
        ++index;
    }

    // 0x002FB780: completion value.
    return 1;
}

// DECOMP_FUNC(0x0036f49c, 472)
//
// Recovered contract (ARM 0x0036F49C..0x0036F664 = 115 instructions through
// the unconditional `pop {r4,r5,r6,r7,r8,sb,sl,fp,pc}`; the three words at
// 0x0036F668..0x0036F673 are the literal pool 0x02010000, 0x00000101,
// 0x0044E330):
//
//   u32 engine_func_0036f49c(void* object);
//
//   * r0 (`object`, kept in sb) is the container whose first word must carry
//     the 0x20000009 tag bits.  Null objects and objects that fail the tag test
//     are rewritten to address 0 (r7 = 0) and the rest of the routine then reads
//     the "container" fields through low addresses 0x2C/0x30/0x38..., exactly
//     like the original.  r1..r3 are not read; no stack arguments.
//   * The word at container+0x2C is the initialisation guard.  When it is
//     nonzero the routine returns immediately, leaving r0 untouched.  Otherwise
//     the original object pointer is stored there (even on the address-0 path).
//   * container+0x30 is read once into r8 and cached for the whole loop.  It is
//     the texture format word; zero selects 0x02010000.  The value is truncated
//     to its top 16 bits (`lsr #16` then `lsl #16`) before dispatch.
//   * container+0x38 holds a table of six 32-bit relative offsets (slot
//     address + offset; zero means "null entry").  Index is masked with 0xFF,
//     the bound is six and the loop counter is a signed `< 6` (`blt`).
//   * Entry fields: +0x00 and +0x04 multiply into the derived byte size,
//     +0x08 is the explicit byte size (used when nonzero), +0x0C is a relative
//     pointer to the source bytes, +0x14 scales the derived size (`>> 3`),
//     +0x18 is the "already materialised" buffer and +0x1C its kind.  When
//     +0x18 is nonzero the routine only clears +0x1C and moves on.
//   * Format dispatch on the truncated word:
//       - == 0x02010000: `ldr r0,[entry,#0xC]!` (pre-index writeback), resolve
//         the relative buffer (zero -> 0) and call 0x002C25F0(buffer, size).
//       - <  0x02010000 (signed): only 0x01010000 can reach the body: allocate
//         0x10000 bytes through the 0x0044E330 callback, copy the relative
//         source bytes with 0x002ACD38 when both the offset and the resolved
//         address are nonzero, call 0x002C25F0(buffer, size), store the buffer
//         at +0x18 and 0x10000 at +0x1C.  Other values continue the loop with
//         r0 holding the `format - 0x01010000` subtraction result.
//       - >= 0x02010000 (signed): when `format - 0x02010000` is 0x10000 or
//         0x20000 (truncated formats 0x02020000/0x02030000) allocate
//         `format & 0x30000` bytes through the callback, enqueue (source,
//         buffer, size) with 0x002A69B0 when the relative source offset is
//         nonzero and the resolved address does not wrap to zero, store the
//         buffer at +0x18 and `format & 0x30000` at +0x1C.  All other values
//         continue with r0 = truncated format.
//   * The callback at 0x0044E330 is called as
//     callback(size, 0x101, object, byte_size); its result is the new buffer.
//     The slot is the same word block_133568.cpp names g_TextureAllocCallback,
//     but this call site's exact allocator contract is not recovered here.
//   * No direct caller exists in code.bin, so the leftover r0 is not consumed.
//     The reconstruction returns it to keep the differential register
//     comparison exact: it is the dead ABI register, not a semantic result.
namespace engine_0036f49c {

constexpr u32 kObjectTypeMask = 0x20000009;
constexpr u32 kInitGuard2C = 0x2C;
constexpr u32 kFormatWord30 = 0x30;
constexpr u32 kSlotTable38 = 0x38;
constexpr u32 kSlotCount = 6;

constexpr u32 kEntryWord00 = 0x00;   // u32, derived-size factor
constexpr u32 kEntryWord04 = 0x04;   // u32, derived-size factor
constexpr u32 kEntrySize08 = 0x08;   // u32, explicit byte size
constexpr u32 kEntryData0C = 0x0C;   // relative u32 source pointer
constexpr u32 kEntryScale14 = 0x14;  // u32, derived-size factor
constexpr u32 kEntryBuffer18 = 0x18; // u32, materialised buffer
constexpr u32 kEntryKind1C = 0x1C;   // u32, buffer kind word

constexpr u32 kFormatDefault02010000 = 0x02010000u;
constexpr u32 kFormatRaster01010000 = 0x01010000u;
constexpr u32 kFormatPacked02020000 = 0x02020000u;
constexpr u32 kFormatPacked02030000 = 0x02030000u;
constexpr u32 kDerivedSizeShift = 3;
constexpr u32 kKindMask = 0x00030000;
constexpr u32 kAllocatorSlot44E330 = 0x0044E330u;
constexpr u32 kAllocatorAlignment = 0x00000101u;

// Absolute-address accesses are opaque and volatile: the original deliberately
// reads through address 0 when the object/tag gate fails, and a helper may
// observe the stores in order.
__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

}  // namespace engine_0036f49c

// Direct call declarations.  Addresses follow config/functions.csv.
namespace engine_0036f49c_calls {

// 0x002C25F0: two-argument 0x00147830 veneer that issues SVC 0x32 with
// (address, size); the kernel service itself is not recovered here.
extern "C" s32 engine_func_002c25f0(void* address, u32 size);

// 0x002A69B0: appends the three words (r0, r1, r2) to a queue record; this call
// site passes (resolved source, allocated buffer, byte size).
extern "C" void engine_func_002a69b0(u32 source, u32 buffer, u32 size);

// 0x002ACD38: byte copy from r1 to r0 for r2 bytes (small-size ladder plus a
// word loop); the return value is not observed here.
extern "C" void ui_func_002acd38(void* destination, const void* source,
                                 u32 size);

}  // namespace engine_0036f49c_calls

extern "C" u32 engine_func_0036f49c(void* object_pointer) {
    using namespace engine_0036f49c;
    using namespace engine_0036f49c_calls;

    const u32 object = reinterpret_cast<u32>(object_pointer);
    // Tracks the architected r0 so the dead register also matches.  Every path
    // below mirrors the instruction that last wrote r0 before the loop exit.
    u32 r0 = object;

    // 0x0036F4A4..0x0036F4BC: object-tag gate.  A failed test forces the
    // container address to zero; the original then reads 0x2C/0x30/0x38...
    u32 container = object;
    if (object == 0 ||
        (load_u32(object) & kObjectTypeMask) != kObjectTypeMask) {
        container = 0;
    }

    // 0x0036F4C0..0x0036F4CC: initialisation guard, then claim the container.
    if (load_u32(container + kInitGuard2C) != 0) {
        return r0;
    }
    store_u32(container + kInitGuard2C, object);

    // 0x0036F4D0: format word cached once for the whole loop.
    const u32 format_word = load_u32(container + kFormatWord30);

    // 0x0036F4E0..0x0036F65C: six relative texture-entry slots.
    for (u32 index = 0; index < kSlotCount; ++index) {
        const u32 slot =
            container + kSlotTable38 + (index & 0xFFu) * sizeof(u32);
        const u32 relative = load_u32(slot);
        const u32 entry = relative != 0 ? slot + relative : 0u;

        // 0x0036F500..0x0036F510: already materialised; r0 holds r8 here.
        if (load_u32(entry + kEntryBuffer18) != 0) {
            store_u32(entry + kEntryKind1C, 0);
            r0 = format_word;
            continue;
        }

        // 0x0036F514..0x0036F528: truncate the format word to its top half.
        u32 format =
            format_word != 0 ? format_word : kFormatDefault02010000;
        format = (format >> 16) << 16;

        // 0x0036F51C..0x0036F544: explicit byte size or derived size.
        u32 size = load_u32(entry + kEntrySize08);
        if (size == 0) {
            const u32 product = load_u32(entry + kEntryWord00) *
                                load_u32(entry + kEntryWord04);
            size = (product * load_u32(entry + kEntryScale14)) >>
                   kDerivedSizeShift;
        }

        // 0x0036F548..0x0036F578: signed format dispatch.
        if (format == kFormatDefault02010000) {
            // 0x0036F57C..0x0036F59C: pre-indexed relative buffer.
            const u32 field = entry + kEntryData0C;
            const u32 offset = load_u32(field);
            const u32 buffer = offset != 0 ? field + offset : 0u;
            r0 = static_cast<u32>(engine_func_002c25f0(
                reinterpret_cast<void*>(static_cast<uintptr_t>(buffer)), size));
        } else if (static_cast<s32>(format) <
                   static_cast<s32>(kFormatDefault02010000)) {
            // 0x0036F55C..0x0036F568: only 0x01010000 survives the truncation.
            const u32 difference = format - kFormatRaster01010000;
            if (difference == 0) {
                // 0x0036F5F4..0x0036F650: allocate, copy, sync, publish.
                using Allocator = u32 (*)(u32, u32, u32, u32);
                const u32 callback = load_u32(kAllocatorSlot44E330);
                const u32 buffer =
                    reinterpret_cast<Allocator>(
                        static_cast<uintptr_t>(callback))(
                        0x10000u, kAllocatorAlignment, object, size);

                const u32 field = entry + kEntryData0C;
                const u32 offset = load_u32(field);
                if (offset != 0) {
                    const u32 source = offset + field;
                    if (source != 0) {
                        ui_func_002acd38(
                            reinterpret_cast<void*>(
                                static_cast<uintptr_t>(buffer)),
                            reinterpret_cast<const void*>(
                                static_cast<uintptr_t>(source)),
                            size);
                        (void)engine_func_002c25f0(
                            reinterpret_cast<void*>(
                                static_cast<uintptr_t>(buffer)),
                            size);
                    }
                }
                store_u32(entry + kEntryBuffer18, buffer);
                store_u32(entry + kEntryKind1C, 0x10000u);
                r0 = 0x10000u;
            } else {
                r0 = difference;
            }
        } else {
            // 0x0036F56C..0x0036F578: 0x02020000/0x02030000.
            const u32 difference = format - kFormatDefault02010000;
            if (difference == 0x10000u || difference == 0x20000u) {
                // 0x0036F5A0..0x0036F5F0: allocate, enqueue, publish.
                const u32 kind = format & kKindMask;
                using Allocator = u32 (*)(u32, u32, u32, u32);
                const u32 callback = load_u32(kAllocatorSlot44E330);
                const u32 buffer =
                    reinterpret_cast<Allocator>(
                        static_cast<uintptr_t>(callback))(
                        kind, kAllocatorAlignment, object, size);

                const u32 field = entry + kEntryData0C;
                const u32 offset = load_u32(field);
                if (offset != 0) {
                    const u32 source = offset + field;
                    if (source != 0) {
                        engine_func_002a69b0(source, buffer, size);
                    }
                }
                store_u32(entry + kEntryBuffer18, buffer);
                store_u32(entry + kEntryKind1C, kind);
                r0 = kind;
            } else {
                r0 = format;
            }
        }
    }

    return r0;
}

// DECOMP_FUNC(0x003f5ad4, 472)
//
// Recovered contract (ARM 0x003F5AD4..0x003F5CA4 = 117 instructions through
// the unconditional `pop {r4,r5,r6,r7,r8,sb,sl,fp,pc}`; the word at
// 0x003F5CA8 is the literal 0x0044E918, the address of a two-word function
// pointer table):
//
//   u32 ui_func_003f5ad4(void* object, void* row_array, u32 total);
//
//   * r0 (`object`) is the owning structure, r1 (`row_array`) the base of the
//     caller's row records, r2 (`total`) the byte total divided by the row
//     count.  The entry takes no stack arguments.
//   * object+0x18 is the row count and the divisor.  object+0x00 is the output
//     buffer, +0x04 its byte capacity, +0x08 the byte count made valid by the
//     decode, +0x0C the scratch buffer and +0x10 its halfword capacity.  +0x08
//     is cleared first; every other field is re-read at the point of use, so a
//     helper may change them between calls.
//   * 0x002C6C10(total, row_count) is the unsigned divmod service.  Only the
//     quotient (bytes per row) is consumed; the remainder in r1 is dead (the
//     next instruction overwrites r1).  Divisor zero returns quotient
//     0xFFFFFFFF.
//   * 0x00360270(quotient - 0x26, 2, 1) computes the row width in halfwords.
//     Width zero returns success before touching any buffer.
//   * When row_count > 1 and the width exceeds +0x10, the old +0x0C buffer is
//     released (only when nonzero), +0x10 is cleared, 2*width bytes are
//     allocated and +0x0C/+0x10 are published on success.  A null allocation
//     returns 0.
//   * The output requirement is 2*width bytes for exactly one row, otherwise
//     2*(width-0x20)*row_count bytes (32-bit wrap).  When +0x04 is below that,
//     the old +0x00 buffer is released the same way and the replacement is
//     published; a null allocation returns 0.  +0x08 always receives the
//     transposed size 2*(width-0x20)*row_count.
//   * row_count == 0 returns success after publishing +0x08.  Exactly one row
//     decodes once straight into +0x00.  Otherwise each row is decoded into
//     +0x0C through 0x0036014C and, when (s32)(width-0x20) > 0, the tail is
//     transposed: halfword k of 0x0C+0x20 goes to +0x00 + 2*row + 2*row_count*k
//     for k = 0 .. width-0x21.  The two buffer pointers are re-read after the
//     decode call.
//   * 0x002BD9EC copies the 6-byte per-row descriptor at row+0x20 onto the
//     stack; 0x0036014C receives (row+0x26 nibble stream, output buffer, row
//     record base, descriptor state, width) and writes the width halfwords and
//     the descriptor back.  Its fifth argument is the only stack argument.
//   * 0x0044E918[0] is the allocator `u32 (*)(u32 size)` and 0x0044E918[1] the
//     release `void (*)(u32 address)`.  Each slot is read immediately before
//     its call; the indirect targets themselves are not recovered here.
namespace ui_003f5ad4 {

constexpr u32 kOutput0 = 0x00;            // u32 output buffer base
constexpr u32 kOutputCapacity4 = 0x04;    // u32 byte capacity of kOutput0
constexpr u32 kOutputValid8 = 0x08;       // u32 bytes made valid by the decode
constexpr u32 kScratch0C = 0x0C;          // u32 scratch buffer (2*width bytes)
constexpr u32 kScratchCapacity10 = 0x10;  // u32 halfword capacity of kScratch0C
constexpr u32 kRowCount18 = 0x18;         // u32 rows / divmod divisor

constexpr u32 kRowDescriptor20 = 0x20;    // 6-byte per-row filter state
constexpr u32 kRowData26 = 0x26;          // packed nibble stream

constexpr u32 kWidthBias26 = 0x26u;       // width input is quotient - 0x26
constexpr u32 kWidthMode = 2u;            // 0x00360270 mode 2
constexpr u32 kUnusedRate = 1u;           // r2; mode 2 does not read it
constexpr u32 kNarrowLimit20 = 0x20u;     // no transposition at/below this
constexpr u32 kTransposeSource20 = 0x20u; // first transposed halfword source

constexpr u32 kAllocatorTable = 0x0044E918u;

// Absolute-address accesses stay opaque and volatile: helpers observe the
// object fields and the two buffer regions, and the order of the stores is
// part of the contract.
__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

__attribute__((always_inline)) inline u16 load_u16(u32 address) {
    return *reinterpret_cast<const volatile u16*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u16(u32 address, u16 value) {
    *reinterpret_cast<volatile u16*>(static_cast<uintptr_t>(address)) = value;
}

// The two indirect slots are re-read from 0x0044E918 for every call.
inline u32 allocate_block(u32 size) {
    using AllocateFunction = u32 (*)(u32);
    const u32 slot = load_u32(kAllocatorTable);
    return reinterpret_cast<AllocateFunction>(
        static_cast<uintptr_t>(slot))(size);
}

inline void release_block(u32 address) {
    using ReleaseFunction = void (*)(u32);
    const u32 slot = load_u32(kAllocatorTable + 4u);
    reinterpret_cast<ReleaseFunction>(static_cast<uintptr_t>(slot))(address);
}

}  // namespace ui_003f5ad4

// Direct call declarations.  Addresses follow config/functions.csv.
namespace ui_003f5ad4_calls {

// 0x002C6C10: unsigned divmod; returns the quotient in r0 and the remainder in
// r1.  Only r0 is observed at this call site.
extern "C" u32 ui_func_002c6c10(u32 dividend, u32 divisor);

// 0x00360270: width helper; mode 2 doubles the input, splits the shifted value
// into a 4-bit remainder and the upper bits, and returns
// 14*(shifted>>4) + (remainder >= 2 ? remainder - 2 : 0).
extern "C" u32 func_00360270(u32 value, u32 mode, u32 rate);

// 0x002BD9EC: copies 6 bytes (u32 at +0, u16 at +4) and returns through lr.
extern "C" void script_vm_func_002bd9ec(void* destination, const void* source);

// 0x0036014C: nibble-stream filter.  It reads the three descriptor halfwords at
// state+0/+2/+4, writes `count` halfwords to output, and rewrites the
// descriptor.  The exact filter is outside this span, so only its ABI is
// declared here.
extern "C" void func_0036014c(void* destination, void* output,
                              const void* row_record, void* state, u32 count);

}  // namespace ui_003f5ad4_calls

extern "C" u32 ui_func_003f5ad4(void* object_pointer, void* row_array,
                                u32 total) {
    using namespace ui_003f5ad4;
    using namespace ui_003f5ad4_calls;

    const u32 object = reinterpret_cast<u32>(object_pointer);
    const u32 row_count = load_u32(object + kRowCount18);
    store_u32(object + kOutputValid8, 0);

    // 0x003F5AF0..0x003F5B00: unsigned divmod, quotient only.
    const u32 row_stride = ui_func_002c6c10(total, row_count);

    // 0x003F5B00..0x003F5B14: per-row width; zero exits successfully.
    const u32 width =
        func_00360270(row_stride - kWidthBias26, kWidthMode, kUnusedRate);
    if (width == 0) {
        return 1;
    }

    // 0x003F5B18..0x003F5B5C: grow the scratch buffer for multi-row decodes.
    if (row_count > 1 && width > load_u32(object + kScratchCapacity10)) {
        const u32 old_scratch = load_u32(object + kScratch0C);
        if (old_scratch != 0) {
            release_block(old_scratch);
        }
        store_u32(object + kScratchCapacity10, 0);
        const u32 scratch = allocate_block(width << 1);
        store_u32(object + kScratch0C, scratch);
        if (scratch == 0) {
            return 0;
        }
        store_u32(object + kScratchCapacity10, width);
    }

    // 0x003F5B60..0x003F5BB4: grow the transposed output buffer.
    const u32 transposed_bytes = ((width - kNarrowLimit20) * row_count) << 1;
    const u32 required = row_count == 1 ? (width << 1) : transposed_bytes;
    if (load_u32(object + kOutputCapacity4) < required) {
        const u32 old_output = load_u32(object + kOutput0);
        if (old_output != 0) {
            release_block(old_output);
        }
        store_u32(object + kOutputCapacity4, 0);
        const u32 output = allocate_block(required);
        store_u32(object + kOutput0, output);
        if (output == 0) {
            return 0;
        }
        store_u32(object + kOutputCapacity4, required);
    }

    store_u32(object + kOutputValid8, transposed_bytes);

    // 0x003F5C28..0x003F5C54: one row decodes straight into the output buffer.
    if (row_count == 1) {
        const u32 row_record = reinterpret_cast<u32>(row_array);
        u32 descriptor[2] = {0, 0};
        script_vm_func_002bd9ec(
            descriptor,
            reinterpret_cast<const void*>(
                static_cast<uintptr_t>(row_record + kRowDescriptor20)));
        func_0036014c(
            reinterpret_cast<void*>(
                static_cast<uintptr_t>(row_record + kRowData26)),
            reinterpret_cast<void*>(
                static_cast<uintptr_t>(load_u32(object + kOutput0))),
            reinterpret_cast<const void*>(
                static_cast<uintptr_t>(row_record)),
            descriptor, width);
        return 1;
    }

    // 0x003F5BC4..0x003F5BD4: zero rows still succeed; only +0x08 was written.
    if (row_count == 0) {
        return 1;
    }

    // 0x003F5BD8..0x003F5C98: decode each row, then transpose the tail.
    const s32 transposable = static_cast<s32>(width - kNarrowLimit20);
    const u32 output_stride = row_count << 1;
    u32 row_record = reinterpret_cast<u32>(row_array);
    for (u32 row = 0; row < row_count; ++row) {
        u32 descriptor[2] = {0, 0};
        script_vm_func_002bd9ec(
            descriptor,
            reinterpret_cast<const void*>(
                static_cast<uintptr_t>(row_record + kRowDescriptor20)));
        func_0036014c(
            reinterpret_cast<void*>(
                static_cast<uintptr_t>(row_record + kRowData26)),
            reinterpret_cast<void*>(
                static_cast<uintptr_t>(load_u32(object + kScratch0C))),
            reinterpret_cast<const void*>(
                static_cast<uintptr_t>(row_record)),
            descriptor, width);

        if (transposable > 0) {
            const u32 scratch = load_u32(object + kScratch0C);
            const u32 output = load_u32(object + kOutput0);
            const u32 halfwords = width - kNarrowLimit20;
            u32 source = scratch + kTransposeSource20;
            u32 destination = output + (row << 1);
            for (u32 index = 0; index < halfwords; ++index) {
                store_u16(destination, load_u16(source));
                source += 2;
                destination += output_stride;
            }
        }
        row_record += row_stride;
    }
    return 1;
}

// DECOMP_FUNC(0x0037c808, 476)
//
// Recovered contract (ARM 0x0037C808..0x0037C9E0 = 118 instructions through
// the unconditional `pop {r4,r5,r6,r7,r8,sb,sl,fp,pc}`; the word at
// 0x0037C9E0 is the literal 0x00473540 consumed by the `ldr r0,[pc,#0x1C0]`
// at 0x0037C818):
//
//   u32 ui_func_0037c808(void* object, void* target);
//
//   * r0 (`object`, kept in r6) is a large UI object; r1 (`target`, kept in
//     r4) is the descriptor filled by this routine.  r2/r3 and the stack are
//     not read.
//   * The singleton word at 0x00473544 gates the whole routine: null returns
//     0 immediately (r0 is that null word).
//   * The host object's first word is a vtable; slot +8 is called as
//     slot(host, object+0x14, &info).  Its non-zero result means `info[0..2]`
//     were filled: `count = info[0]`, `word1 = info[1]`, `divisor = info[2]`.
//     A zero result returns 0.
//   * The target descriptor is then populated (fields listed below), `count`
//     zero words are written at target+0x60, and `count` sequential byte
//     indices (0,1,2,... truncated to 8 bits) are written at target+0x49.
//     The same unsigned count is truncated into the byte at target+0x48.
//   * 0x002C6C10 is the unsigned divide helper (`__aeabi_uidiv`): it returns
//     the quotient in r0 and the remainder in r1, but this caller only reads
//     r0 and recomputes the remainder as `source - divisor * quotient`.
//       quotient  = div(object+0x28, divisor)
//       remainder = object+0x28 - divisor * quotient
//       inner_q   = div(object+0x2C - 1, divisor)
//       span      = target[0x20] != 0 ? object+0x2C - divisor * inner_q
//                                     : 0x400
//     and the three results are written back to object+0x3C, object+0x48 and
//     object+0x38 respectively.
//   * The optional callback at object+0xC24 is called as
//     callback(&selected, object+0xC28) with `selected` pre-cleared.  A zero
//     result returns 0 after the target/object writes above; otherwise
//     object+0x50 = selected and object+0x5C = [object+0x18]->0x10.
//     Without a callback object+0x5C = object+0x2C.  Both paths clear
//     object+0x58 and the success path clears object+0x54 and returns 1.
//   * All arithmetic is 32-bit wrapping; the count loop and both divisions
//     are unsigned.
namespace ui_37c808 {

// Absolute singleton slot: 0x00473540 + 4 holds the host object pointer.
constexpr u32 kSingleton = 0x00473540;
constexpr u32 kSingletonHost04 = 0x04;

// Object (r6) fields read by this routine.
constexpr u32 kObjectWord10 = 0x10;
constexpr u32 kObjectByte24 = 0x24;
constexpr u32 kObjectWord28 = 0x28;
constexpr u32 kObjectWord2C = 0x2C;
constexpr u32 kObjectHalf30 = 0x30;
constexpr u32 kObjectInfoParam14 = 0x14;
constexpr u32 kObjectLink18 = 0x18;
constexpr u32 kObjectCallbackC24 = 0xC24;
constexpr u32 kObjectCallbackParamC28 = 0xC28;

// Object (r6) fields written by this routine.
constexpr u32 kObjectOutInner38 = 0x38;
constexpr u32 kObjectOutOuter3C = 0x3C;
constexpr u32 kObjectOutRemainder48 = 0x48;
constexpr u32 kObjectOutSelected50 = 0x50;
constexpr u32 kObjectOutState54 = 0x54;
constexpr u32 kObjectOutState58 = 0x58;
constexpr u32 kObjectOutState5C = 0x5C;
constexpr u32 kLinkWord10 = 0x10;

// Target (r4) descriptor fields.
constexpr u32 kTargetWord10 = 0x10;
constexpr u32 kTargetByte18 = 0x18;
constexpr u32 kTargetWord1C = 0x1C;
constexpr u32 kTargetByte20 = 0x20;
constexpr u32 kTargetWord24 = 0x24;
constexpr u32 kTargetWord28 = 0x28;
constexpr u32 kTargetWord2C = 0x2C;
constexpr u32 kTargetWord30 = 0x30;
constexpr u32 kTargetWord34 = 0x34;
constexpr u32 kTargetWord38 = 0x38;
constexpr u32 kTargetWord3C = 0x3C;
constexpr u32 kTargetWord40 = 0x40;
constexpr u32 kTargetByte44 = 0x44;
constexpr u32 kTargetByte45 = 0x45;
constexpr u32 kTargetByte46 = 0x46;
constexpr u32 kTargetByte47 = 0x47;
constexpr u32 kTargetByte48 = 0x48;
constexpr u32 kTargetIndices49 = 0x49;
constexpr u32 kTargetEntries60 = 0x60;
constexpr u32 kTargetHalf80 = 0x80;

constexpr u32 kDefaultSpan = 0x400;
constexpr u32 kBufferWord = 0x800;
constexpr u32 kOne = 1;

__attribute__((always_inline)) inline u8 load_u8(u32 address) {
    return *reinterpret_cast<const volatile u8*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline u16 load_u16(u32 address) {
    return *reinterpret_cast<const volatile u16*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u8(u32 address, u8 value) {
    *reinterpret_cast<volatile u8*>(static_cast<uintptr_t>(address)) = value;
}

__attribute__((always_inline)) inline void store_u16(u32 address, u16 value) {
    *reinterpret_cast<volatile u16*>(static_cast<uintptr_t>(address)) = value;
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

}  // namespace ui_37c808

// Direct call declaration.  Addresses follow config/functions.csv.
namespace ui_37c808_calls {

// 0x002C6C10: unsigned divide entry (__aeabi_uidiv).  Returns the quotient in
// r0 and the remainder in r1; this caller observes only the quotient.
extern "C" u32 ui_func_002c6c10(u32 numerator, u32 denominator);

}  // namespace ui_37c808_calls

extern "C" u32 ui_func_0037c808(void* object_pointer, void* target_pointer) {
    using namespace ui_37c808;
    using namespace ui_37c808_calls;

    const u32 object = reinterpret_cast<u32>(object_pointer);
    const u32 target = reinterpret_cast<u32>(target_pointer);

    // 0x0037C818..0x0037C824: singleton host slot gate.
    const u32 host = load_u32(kSingleton + kSingletonHost04);
    if (host == 0) {
        return 0;
    }

    // 0x0037C828..0x0037C840: vtable query into the 16-byte info block.
    u32 info[4];
    using InfoQuery = u32 (*)(u32, u32, u32*);
    const u32 vtable = load_u32(host);
    const u32 query = load_u32(vtable + 8);
    if (reinterpret_cast<InfoQuery>(static_cast<uintptr_t>(query))(
            host, load_u32(object + kObjectInfoParam14), info) == 0) {
        return 0;
    }

    // 0x0037C844..0x0037C8A0: copy object fields into the target descriptor.
    const u32 count = info[0];
    store_u32(target + kTargetWord10, load_u32(object + kObjectWord10));
    store_u16(target + kTargetHalf80, load_u16(object + kObjectHalf30));
    store_u32(target + kTargetWord40, kOne);
    store_u32(target + kTargetWord3C, count);
    store_u8(target + kTargetByte18, static_cast<u8>(kOne));
    store_u32(target + kTargetWord1C, info[1]);
    store_u8(target + kTargetByte20, load_u8(object + kObjectByte24));
    store_u32(target + kTargetWord24, load_u32(object + kObjectWord28));
    store_u32(target + kTargetWord28, load_u32(object + kObjectWord2C));
    store_u32(target + kTargetWord2C, info[2]);
    store_u32(target + kTargetWord30, kBufferWord);
    store_u32(target + kTargetWord34, kBufferWord);

    // 0x0037C8A4..0x0037C8E4: clear `count` words at target+0x60.  The
    // `bhs`/`blo` pair makes the bound unsigned; the count is not capped.
    for (u32 index = 0; index < count; ++index) {
        store_u32(target + kTargetEntries60 + index * sizeof(u32), 0);
    }

    // 0x0037C8E8..0x0037C938: unsigned divisions and span selection.
    const u32 divisor = load_u32(target + kTargetWord2C);
    const u32 source = load_u32(target + kTargetWord24);
    const u32 inner = load_u32(target + kTargetWord28);

    const u32 quotient = ui_func_002c6c10(source, divisor);
    const u32 remainder = source - divisor * quotient;
    const u32 inner_quotient = ui_func_002c6c10(inner - 1, divisor);

    const u32 span = load_u8(target + kTargetByte20) != 0
                         ? inner - divisor * inner_quotient
                         : kDefaultSpan;

    // 0x0037C938..0x0037C958: trailing descriptor words.
    store_u32(target + kTargetWord38, span);
    store_u8(target + kTargetByte44, 0x7F);
    store_u8(target + kTargetByte45, 0x40);
    store_u8(target + kTargetByte46, 0x00);
    store_u8(target + kTargetByte47, 0x03);
    store_u8(target + kTargetByte48, static_cast<u8>(count));

    // 0x0037C950..0x0037C974: sequential byte indices at target+0x49, exactly
    // `count` of them (`bhi` after the unsigned increment).  Values truncate to
    // a byte, so a count above 256 repeats the low byte.
    for (u32 index = 0; index < count; ++index) {
        store_u8(target + kTargetIndices49 + index, static_cast<u8>(index));
    }

    // 0x0037C978..0x0037C980: object bookkeeping (`stm` = 0x38 then 0x3C).
    store_u32(object + kObjectOutRemainder48, remainder);
    store_u32(object + kObjectOutInner38, inner_quotient);
    store_u32(object + kObjectOutOuter3C, quotient);

    // 0x0037C984..0x0037C9D4: optional selection callback.
    const u32 callback = load_u32(object + kObjectCallbackC24);
    if (callback == 0) {
        store_u32(object + kObjectOutState5C, load_u32(object + kObjectWord2C));
        store_u32(object + kObjectOutState58, 0);
    } else {
        u32 selected = 0;
        using Callback = u32 (*)(u32*, u32);
        if (reinterpret_cast<Callback>(static_cast<uintptr_t>(callback))(
                &selected,
                load_u32(object + kObjectCallbackParamC28)) == 0) {
            return 0;
        }
        store_u32(object + kObjectOutSelected50, selected);
        store_u32(object + kObjectOutState5C,
                  load_u32(load_u32(object + kObjectLink18) + kLinkWord10));
        store_u32(object + kObjectOutState58, 0);
    }

    store_u32(object + kObjectOutState54, 0);
    return 1;
}

// DECOMP_FUNC(0x003a0bb8, 476)
//
// Recovered contract (ARM 0x003A0BB8..0x003A0D90 = 119 words; 109
// instructions through the tail branch at 0x003A0D64, the inline strings
// "shop_itembuy" / "shop_selloff" and two literal words in the trailing data):
//
//   u32 shop_func_003a0bb8(void* self);
//
//   * r0 (`self`) is the shop controller.  r1-r3 and the incoming stack are
//     not read.  r4/r5/r6 are saved and restored; the return value is always
//     whatever r0 holds on the selected exit path.
//   * `*(u32*)(self + 0x8)` is a three-way phase word:
//       - 0: publish byte 1 through 0x00230F84, reset the sub-object at
//         self+0x3A8 through 0x002333D4(sub, 0), then store phase 1.
//       - 1: initialise the transform at self+0x3C8 through 0x002B9220(sub, 0),
//         read the signed Q12 pair (0x002BEF70 -> y, 0x002BEF7C -> x) and write
//         them as floats at self+0x380 through 0x002313D4(self+0x380, x, y).
//         The remaining work is skipped unless the signed byte at sub+0x8A is
//         non-zero.
//       - any other value: no phase work.
//   * With phase 1 and sub+0x8A != 0, `mode = *(u32*)(self + 0x860)` selects:
//       - mode 0..6 (unsigned, only when mode < 9): 0x0029E398() is polled;
//         a non-zero result stores (5, 0) at self+0x4/+0x8.
//       - mode 7: stores (6, 0) at self+0x4/+0x8, formats "shop_itembuy"
//         through 0x00291018(*(u32*)(self+0x160), text), passes the result to
//         0x002971E4(*(u32*)(self+0x168), result) and finally calls
//         0x0019DFBC(*(u32*)(self+0x168)).
//       - mode 8: the same sequence with (7, 0) and "shop_selloff".
//       - mode >= 9: nothing.
//   * Every path then reaches the common epilogue at 0x003A0D08:
//       slot = *(u32*)(self + 0x15D48);
//       if (slot == 0) return slot;
//       if (0x002AE16C(slot) == 0) return 0;
//       if ((s32)*(u32*)(*(u32*)(slot + 8) + 0xC) >= 0) return slot;
//       0x002A06C8(slot, 1);
//       return 0x0029A2B0(*(u32*)(slot + 8), 0, 0.0f, -32000.0f, 0.0f);
//     The signed `bge` is reproduced; the float arguments follow the hard-float
//     AAPCS (s0, s1, s2) and the last call is a tail branch.
//
// All accesses are unaligned-safe 32-bit, signed-byte, or string reads exactly
// as in the original.  Arithmetic wraps in 32 bits.
namespace shop_3a0bb8 {

// Shop controller fields read by this routine.
constexpr u32 kPhaseOffset = 0x8;
constexpr u32 kPhaseSubObject3A8 = 0x3A8;
constexpr u32 kTransformSubObject3C8 = 0x3C8;
constexpr u32 kTransformOut380 = 0x380;
constexpr u32 kTransformSignedByte8A = 0x8A;
constexpr u32 kModeWord860 = 0x860;
constexpr u32 kTextObject160 = 0x160;
constexpr u32 kFormatObject168 = 0x168;

// Fields written on the phase-1 mode paths.
constexpr u32 kResultWord4 = 0x4;
constexpr u32 kPhaseWord8 = 0x8;

// Shop controller fields used by the common epilogue.
constexpr u32 kSlotWord15D48 = 0x15D48;

// Values observed in the original.
constexpr u32 kPhaseRunning = 0;
constexpr u32 kPhaseActive = 1;
constexpr u32 kFullFrameMode = 7;
constexpr u32 kSellOffMode = 8;
constexpr u32 kModeLimit = 9;
constexpr u32 kItemBuyResult4 = 5;
constexpr u32 kItemBuyResult6 = 6;
constexpr u32 kSellOffResult7 = 7;
constexpr u32 kClearedPhase = 0;
constexpr u32 kFlagged = 1;

constexpr char kItemBuyText[] = "shop_itembuy";
constexpr char kSellOffText[] = "shop_selloff";

constexpr f32 kZeroFloat = 0.0f;
constexpr f32 kDepthFloat = -32000.0f;

__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline s8 load_s8(u32 address) {
    return *reinterpret_cast<const volatile s8*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

}  // namespace shop_3a0bb8

// Direct call declarations.  Addresses follow config/functions.csv.
namespace shop_3a0bb8_calls {

// 0x00230F84: stores the low byte of its argument in a singleton-owned byte.
extern "C" void shop_func_00230f84(u32 value);

// 0x002333D4: selector-driven reset of the object passed in r0.
extern "C" void shop_func_002333d4(u32 object, u32 selector);

// 0x002B9220: re-initialises the 3-C transform sub-object at self+0x3C8.
extern "C" void shop_func_002b9220(u32 object, u32 argument);

// 0x0029E398: mode-agnostic poll of the current shop state; returns non-zero
// when the item-buy action is available.
extern "C" u32 shop_func_0029e398(void);

// 0x00291018: looks up/creates a text entry for the NUL-terminated string in
// r1 on the object in r0; returns the entry handle used by 0x002971E4.
extern "C" u32 shop_func_00291018(u32 object, const char* text);

// 0x002971E4: applies a text-entry handle to the message object in r0.
extern "C" u32 leaf41_002971e4(void* object, s32 index);

// 0x0019DFBC: flushes/releases the message object in r0.
extern "C" void shop_func_0019dfbc(u32 object);

// 0x002AE16C: reports whether the slot has a live inner record; returns 0 or 1.
extern "C" u32 shop_func_002ae16c(u32 slot);

// 0x002A06C8: clears the `0x200000` flag word on the slot and updates its
// inner object; the return value is not observed here.
extern "C" void shop_func_002a06c8(u32 slot, u32 flag);

// 0x0029A2B0: depth/plane flush for the slot's inner object.  The three float
// arguments occupy s0-s2 under the hard-float AAPCS.
extern "C" u32 shop_func_0029a2b0(u32 object, u32 flag, f32 x, f32 y,
                                 f32 z);

}  // namespace shop_3a0bb8_calls

extern "C" u32 shop_func_003a0bb8(void* self_pointer) {
    using namespace shop_3a0bb8;
    using namespace shop_3a0bb8_calls;

    const u32 self = reinterpret_cast<u32>(self_pointer);

    // 0x003A0BC0..0x003A0BF4: phase dispatch.
    const u32 phase = load_u32(self + kPhaseOffset);
    if (phase == kPhaseRunning) {
        shop_func_00230f84(kFlagged);
        shop_func_002333d4(self + kPhaseSubObject3A8, 0);
        store_u32(self + kPhaseOffset, kPhaseActive);
    } else if (phase == kPhaseActive) {
        const u32 transform = self + kTransformSubObject3C8;
        shop_func_002b9220(transform, 0);

        // 0x003A0C08..0x003A0C2C: Y first, then X; the writes are reordered
        // into the (x, y) call signature.
        const s32 y = shop_func_002bef70(
            reinterpret_cast<const void*>(static_cast<uintptr_t>(transform)));
        const s32 x = ui_func_002bef7c(
            reinterpret_cast<const void*>(static_cast<uintptr_t>(transform)));
        shop_func_002313d4(
            reinterpret_cast<void*>(static_cast<uintptr_t>(self +
                                                           kTransformOut380)),
            x, y);

        // 0x003A0C30..0x003A0C44: signed byte gate.
        if (load_s8(transform + kTransformSignedByte8A) != 0) {
            const u32 mode = load_u32(self + kModeWord860);

            // 0x003A0C48..0x003A0C58: unsigned `mode < 9` jump table.
            if (mode < kModeLimit) {
                switch (mode) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                        // 0x003A0C80..0x003A0CA0: six modes share this path.
                        if (shop_func_0029e398() != 0) {
                            store_u32(self + kResultWord4, kItemBuyResult4);
                            store_u32(self + kPhaseWord8, kClearedPhase);
                        }
                        break;

                    case kFullFrameMode:
                        // 0x003A0CA4..0x003A0CD4.
                        store_u32(self + kResultWord4, kItemBuyResult6);
                        store_u32(self + kPhaseWord8, kClearedPhase);
                        {
                            const u32 entry = shop_func_00291018(
                                load_u32(self + kTextObject160), kItemBuyText);
                            leaf41_002971e4(
                                reinterpret_cast<void*>(
                                    static_cast<uintptr_t>(
                                        load_u32(self + kFormatObject168))),
                                static_cast<s32>(entry));
                            shop_func_0019dfbc(
                                load_u32(self + kFormatObject168));
                        }
                        break;

                    case kSellOffMode:
                        // 0x003A0CD8..0x003A0D04.
                        store_u32(self + kResultWord4, kSellOffResult7);
                        store_u32(self + kPhaseWord8, kClearedPhase);
                        {
                            const u32 entry = shop_func_00291018(
                                load_u32(self + kTextObject160), kSellOffText);
                            leaf41_002971e4(
                                reinterpret_cast<void*>(
                                    static_cast<uintptr_t>(
                                        load_u32(self + kFormatObject168))),
                                static_cast<s32>(entry));
                            shop_func_0019dfbc(
                                load_u32(self + kFormatObject168));
                        }
                        break;

                    default:
                        break;
                }
            }
        }
    }

    // 0x003A0D08..0x003A0D68: common epilogue over the slot at self+0x15D48.
    const u32 slot = load_u32(self + kSlotWord15D48);
    if (slot == 0) {
        return slot;
    }
    if (shop_func_002ae16c(slot) == 0) {
        return 0;
    }

    const u32 inner = load_u32(slot + 8);
    const s32 signed_state = static_cast<s32>(load_u32(inner + 0xC));
    if (signed_state >= 0) {
        return slot;
    }

    shop_func_002a06c8(slot, kFlagged);

    // 0x003A0D48..0x003A0D64: reload the slot after the callback and tail-call
    // the depth flush with (0, 0.0f, -32000.0f, 0.0f).
    const u32 flush_object = load_u32(load_u32(self + kSlotWord15D48) + 8);
    return shop_func_0029a2b0(flush_object, 0, kZeroFloat, kDepthFloat,
                              kZeroFloat);
}

// DECOMP_FUNC(0x003b87a0, 476)
//
// Script-VM "wait/update" step.  The object in r0 receives a result pair at
// +0x28/+0x2C selected by, in order: two global u16 pending words, a probe of
// the object stored at 0x00433158, and the flag word at self+0x20.  Every
// early exit branches to the same epilogue, which runs two update helpers and
// either returns 0 or tail-branches into 0x00341C74 with the object at
// self+0xE5C.
//
// Details reproduced from the original:
//   * 0x3B87A8 loads the u16 status base 0x0049FA1C and tests +0x7A before
//     +0x78; the first non-zero word wins and is cleared with a u16 store.
//   * 0x3B87F0 passes *(u32*)0x00433158 to 0x00276718; a non-zero result
//     yields code 14.
//   * The `tst`/`tsteq` chains at 0x3B8844 and 0x3B88D8 are the two disjoint
//     flag sets below; only their OR-equivalent masks are observed.
//   * The 0x00000100 bit suppresses the two 0x0029C660 calls (but not the
//     other paths).  The 0x00002000 and 0x00000040 bits clear themselves.
//   * The epilogue reads self+0xE58 as an unsigned byte and self+0xE5C as a
//     u32 pointer; the final branch is a tail call after `pop {r4,r5,r6,lr}`.
//
// All field accesses keep their original width.  Byte/word arithmetic wraps.
namespace script_vm_3b87a0 {

// Global status page and the probe slot read by 0x00276718.
constexpr u32 kStatusBase = 0x0049FA1Cu;
constexpr u32 kStatusWord78 = kStatusBase + 0x78u;
constexpr u32 kStatusWord7A = kStatusBase + 0x7Au;
constexpr u32 kProbeSlot = 0x00433158u;

// Fields of the script-VM state object.
constexpr u32 kFlags20 = 0x20u;
constexpr u32 kCode28 = 0x28u;
constexpr u32 kCode2C = 0x2Cu;
constexpr u32 kUpdateObject9C = 0x9Cu;
constexpr u32 kUpdateResultD60 = 0xD60u;
constexpr u32 kTrailingOut58 = 0x58u;
constexpr u32 kTailFlagE58 = 0xE58u;
constexpr u32 kTailObjectE5C = 0xE5Cu;

// Raw flag bits observed in the two `tst` chains.
constexpr u32 kBit00000010 = 0x00000010u;
constexpr u32 kBit00000040 = 0x00000040u;
constexpr u32 kBit00000100 = 0x00000100u;
constexpr u32 kBit00002000 = 0x00002000u;
constexpr u32 kBit00040000 = 0x00040000u;
constexpr u32 kBit00080000 = 0x00080000u;
constexpr u32 kBit00100000 = 0x00100000u;
constexpr u32 kBit00200000 = 0x00200000u;
constexpr u32 kBit00400000 = 0x00400000u;
constexpr u32 kBit00800000 = 0x00800000u;
constexpr u32 kBit01000000 = 0x01000000u;
constexpr u32 kBit02000000 = 0x02000000u;
constexpr u32 kBit04000000 = 0x04000000u;
constexpr u32 kBit08000000 = 0x08000000u;
constexpr u32 kBit20000000 = 0x20000000u;

// 0x3B8844..0x3B8874.
constexpr u32 kFirstFlagMask =
    kBit00000010 | kBit00200000 | kBit00040000 | kBit00800000 |
    kBit04000000 | kBit01000000 | kBit02000000 | kBit08000000 |
    kBit20000000;

// 0x3B88D8..0x3B8914.
constexpr u32 kSecondFlagMask =
    kBit00800000 | kBit01000000 | kBit02000000 | kBit08000000 |
    kBit00100000 | kBit00080000 | kBit00200000 | kBit00040000 |
    kBit04000000 | kBit20000000;

// Result codes written to self+0x28.
constexpr u32 kCode12 = 12;
constexpr u32 kCode13 = 13;
constexpr u32 kCode14 = 14;
constexpr u32 kCode16 = 16;
constexpr u32 kCode6 = 6;

// Arguments of the 0x0029C660 status writes.
constexpr u32 kStatusSlot0 = 0;
constexpr u32 kStatusSlot1 = 1;
constexpr u32 kStatusValue10 = 10;
constexpr u32 kStatusValue30 = 30;
constexpr u32 kStatusByteFF = 0xFF;

__attribute__((always_inline)) inline u16 load_u16(u32 address) {
    return *reinterpret_cast<const volatile u16*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline u32 load_u32(u32 address) {
    return *reinterpret_cast<const volatile u32*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline u8 load_u8(u32 address) {
    return *reinterpret_cast<const volatile u8*>(
        static_cast<uintptr_t>(address));
}

__attribute__((always_inline)) inline void store_u16(u32 address, u16 value) {
    *reinterpret_cast<volatile u16*>(static_cast<uintptr_t>(address)) = value;
}

__attribute__((always_inline)) inline void store_u32(u32 address, u32 value) {
    *reinterpret_cast<volatile u32*>(static_cast<uintptr_t>(address)) = value;
}

// The original writes self+0x28 then self+0x2C with a single `stm`.
__attribute__((always_inline)) inline void store_code(u32 self, u32 code) {
    store_u32(self + kCode28, code);
    store_u32(self + kCode2C, 0);
}

}  // namespace script_vm_3b87a0

// Direct call declarations.  Addresses follow config/functions.csv.
namespace script_vm_3b87a0_calls {

// 0x00276718: probes the object held in the 0x00433158 slot; returns 0/1.
extern "C" u32 script_vm_func_00276718(void* object);

// 0x0029C660: writes a 5-word status record indexed by r0 into the table at
// 0x004D9758 (fields +4/+8/+0xC/+0x10).
extern "C" void script_vm_func_0029c660(u32 slot, u32 value, u32 byte_value);

// 0x00297128: global teardown helper; ignores r0 and returns void.
extern "C" void shop_func_00297128(void);

// 0x0022BA54: resolves the sub-object at r0 (self+0x9C) to a u32 handle.
extern "C" u32 engine_func_0022ba54(void* object);

// 0x003B897C: sub-object update routine for the state object in r0.
extern "C" void engine_func_003b897c(void* self);

// 0x0022B90C: frame interpolation of the state object (reads +0x20/+0x88).
extern "C" void script_vm_func_0022b90c(void* self);

// 0x0022B9D0: clamps the two floats at r1 (self+0x58/+0x5C) against
// self+0x50/+0x54.  Return value not observed.
extern "C" void engine_func_0022b9d0(void* self, void* output);

// 0x00341C74: per-frame update for the object at self+0xE5C (tail branch).
extern "C" u32 engine_func_00341c74(void* object);

}  // namespace script_vm_3b87a0_calls

extern "C" u32 script_vm_func_003b87a0(void* self_pointer) {
    using namespace script_vm_3b87a0;
    using namespace script_vm_3b87a0_calls;

    const u32 self = reinterpret_cast<u32>(self_pointer);
    u32 flags;
    u32 second_flags;

    // 0x3B87B0..0x3B87EC: two pending global status words, 0x7A first.
    if (load_u16(kStatusWord7A) != 0) {
        store_code(self, kCode13);
        store_u16(kStatusWord7A, 0);
        goto epilogue;
    }
    if (load_u16(kStatusWord78) != 0) {
        store_code(self, kCode12);
        store_u16(kStatusWord78, 0);
        goto epilogue;
    }

    // 0x3B87F0..0x3B8814: probe of the object held at 0x00433158.
    if (script_vm_func_00276718(reinterpret_cast<void*>(
            static_cast<uintptr_t>(load_u32(kProbeSlot)))) != 0) {
        store_code(self, kCode14);
        goto epilogue;
    }

    // 0x3B8818..0x3B8840: flag 0x00400000 short-circuits to code 16.
    flags = load_u32(self + kFlags20);
    if ((flags & kBit00400000) != 0) {
        script_vm_func_0029c660(kStatusSlot0, kStatusValue30, kStatusByteFF);
        store_u32(self + kCode2C, 0);
        store_u32(self + kCode28, kCode16);
        goto epilogue;
    }

    // 0x3B8844..0x3B8880: the first `tst` chain selects between the
    // second-flag block and the local update block.
    if ((flags & kFirstFlagMask) != 0) {
        if ((flags & kBit00000100) == 0) {
            script_vm_func_0029c660(kStatusSlot0, kStatusValue10,
                                    kStatusByteFF);
        }
    } else {
        // 0x3B8884..0x3B88C4.
        if ((flags & kBit00002000) == 0) {
            engine_func_003b897c(
                reinterpret_cast<void*>(static_cast<uintptr_t>(self)));
            goto epilogue;
        }
        if ((flags & kBit00000040) != 0) {
            store_u32(self + kFlags20, flags & ~kBit00000040);
            shop_func_00297128();
        }
        store_code(self, kCode6);
        store_u32(self + kUpdateResultD60,
                  engine_func_0022ba54(reinterpret_cast<void*>(
                      static_cast<uintptr_t>(self + kUpdateObject9C))));
        store_u32(self + kFlags20,
                  load_u32(self + kFlags20) & ~kBit00002000);
        goto epilogue;
    }

    // 0x3B88D8..0x3B8938: reloaded flags; 0x00000100 suppresses the call.
    second_flags = load_u32(self + kFlags20);
    if ((second_flags & kSecondFlagMask) != 0 &&
        (second_flags & kBit00000100) == 0) {
        script_vm_func_0029c660(kStatusSlot1, kStatusValue10, kStatusByteFF);
    }
    store_code(self, kCode16);

epilogue:
    // 0x3B8944..0x3B8970.
    script_vm_func_0022b90c(
        reinterpret_cast<void*>(static_cast<uintptr_t>(self)));
    engine_func_0022b9d0(
        reinterpret_cast<void*>(static_cast<uintptr_t>(self)),
        reinterpret_cast<void*>(static_cast<uintptr_t>(self + kTrailingOut58)));
    if (load_u8(self + kTailFlagE58) != 0) {
        return engine_func_00341c74(reinterpret_cast<void*>(
            static_cast<uintptr_t>(load_u32(self + kTailObjectE5C))));
    }
    return 0;
}

// 0x001103BC: task/bootstrap entry that hands r0..r3 to the 0x0011D728
// system call and retries it (sleeping 10 ms) while it answers with one of the
// three "not ready" status words.  On success the signed status is checked for
// a negative error code, the thread state is released, and r0 is optionally
// updated from 0x0011D4AC.  The original pushes r0..r3 for the retry loop, so
// the four incoming words are also the stack arguments of the loop's calls.

// 0x002BB410: signed byte at 0x0044E3B0 (`ldrsb r0, [r0]`).
extern "C" s32 func_002bb410();
// 0x002BB420: ((*reinterpret_cast<u32*>(0x0044E398)) & 7) == 2.
extern "C" u32 func_002bb420();
// 0x002BB5B4: signed byte at 0x0044E459 (`ldrsb r0, [r0, #1]`).
extern "C" s32 func_002bb5b4();
// 0x002BB608: ((*reinterpret_cast<u32*>(0x0044E398)) & 7) == 0 (`tst`).
extern "C" u32 func_002bb608();
// 0x002BB490: sleeps for the 64-bit nanosecond value in (lo, hi).
extern "C" void camp_func_002bb490(u32 lo, u32 hi);
// 0x002BB4C0: clears the byte at 0x0044E459.
extern "C" void func_002bb4c0();
// 0x002BB4D4: thread-state transition driven by the u32 argument.
extern "C" void func_002bb4d4(u32 value);
// 0x002BB54C: thread cleanup (joins/terminates the registered callbacks).
extern "C" void func_002bb54c();
// 0x002BB648: thread switch/synchronisation point.
extern "C" void engine_func_002bb648();
// 0x002BB6B8: thread wait point.
extern "C" void engine_func_002bb6b8();
// 0x002BBD10: reports the signed error in r0 together with the caller PC in r1
// through the block at 0x004D4200; the original passes 0x00110530.
extern "C" void nn_sdk_func_002bbd10(s32 error, u32 caller_pc);
extern "C" void func_00129af4();
extern "C" void func_0012a6ec();
// 0x002C57C4: clears the byte at its literal global, then reports/aborts `value`.
extern "C" void engine_func_002c57c4(u32 value);
// 0x0011D728: system call wrapper (SVC 0x32) with four forwarded arguments.
extern "C" u32 func_0011d728(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
// 0x0011D4AC: follow-up system request for the r0 handle/word.
extern "C" u32 func_0011d4ac(u32 arg0);

namespace camp_001103bc {
constexpr u32 kNoStateError = 0xC8A0CC04u;  // literal pool at 0x00110584
constexpr u32 kNotReady0 = 0xC8A0CFF0u;     // literal pool at 0x0011058C
constexpr u32 kNotReady1 = 0xE0A0CC08u;     // literal pool at 0x00110590
constexpr u32 kNotReady2 = 0xC8A0CC02u;     // literal pool at 0x00110594
constexpr u32 kRetryDelayNs = 10000000u;    // 10 * 0x000F4240 -> 10 ms
constexpr u32 kStateBlock = 0x0044E360u;    // writes to +0x1 and +0x4
constexpr u32 kErrorSite = 0x00110530u;     // `mov r1, pc` before 0x002BBD10
}  // namespace camp_001103bc

// DECOMP_FUNC(0x001103bc, 480)
extern "C" u32 camp_func_001103bc(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    using namespace camp_001103bc;

    // 0x001103CC..0x001103E4.
    if (func_002bb608() == 0 && func_002bb420() == 0) {
        return kNoStateError;
    }

    // 0x001103EC..0x0011040C: `mov r4, #1` also happens on this path.
    const u32 state_is_two = func_002bb420();
    if (state_is_two != 0) {
        func_002bb4d4(0);
    } else if (func_002bb608() != 0) {
        // 0x00110414..0x00110460.
        *reinterpret_cast<u8*>(kStateBlock + 1) = 1;
        func_00129af4();
        if (func_002bb5b4() != 0) {
            func_002bb54c();
            *reinterpret_cast<u8*>(kStateBlock + 4) = 1;
        }
        func_002bb4d4(0);
        func_0012a6ec();
    }

    // 0x00110464..0x00110484: latched thread flag; only its zero/nonzero
    // value is used later.
    const s32 thread_flag = func_002bb410();
    if (thread_flag != 0) {
        engine_func_002c57c4(1);
    }

    // 0x00110484..0x0011050C: the retry loop.  Registration/wait around each
    // attempt, and a 10 ms sleep for the three "not ready" statuses.
    u32 status;
    for (;;) {
        engine_func_002bb6b8();
        status = func_0011d728(arg0, arg1, arg2, arg3);
        engine_func_002bb648();
        if (status == kNotReady0 || status == kNotReady1 || status == kNotReady2) {
            camp_func_002bb490(kRetryDelayNs, 0);
            continue;
        }
        break;
    }

    // 0x001104C0..0x00110520: opposite re-checks of the latched flag.
    if (thread_flag != 0) {
        if (func_002bb410() == 0) {
            engine_func_002c57c4(1);
        }
    } else if (func_002bb410() != 0) {
        engine_func_002c57c4(1);
    }

    // 0x00110524..0x00110530: negative (bit 31) statuses are reported.
    if (static_cast<s32>(status) < 0) {
        nn_sdk_func_002bbd10(static_cast<s32>(status), kErrorSite);
    }

    // 0x0011053C..0x00110560.
    func_002bb4c0();
    if (func_002bb608() != 0) {
        status = func_0011d4ac(arg0);
    }

    // 0x00110568..0x00110574: `svcne #3`, whose r0 is the 0x002BB420 result.
    const u32 exit_code = func_002bb420();
    if (exit_code != 0) {
#if defined(__arm__)
        register u32 svc_argument __asm__("r0") = exit_code;
        __asm__ volatile("svc #3" : : "r"(svc_argument) : "memory");
#else
        (void)_cfg_svc(0x3u, exit_code);
#endif
    }

    // 0x00110578..0x00110580.
    return status;
}

// DECOMP_FUNC(0x0014c5c0, 480)
//
// Per-frame timing/statistics sampler. `ctx` holds the accumulated 64-bit
// tick total, the running float statistics and a 101-entry histogram;
// `sample` points at the 8-byte tick delta for this frame. The function:
//   1. adds the delta to the 64-bit total and bumps the sample counter,
//   2. scales the delta through two 64-bit division helpers and one
//      int64->float conversion,
//   3. records the scaled value into max/sum/histogram and clamps outliers,
//   4. optionally appends an 8-byte entry to a caller-provided record array.
// Both gate bytes (+0x1F6 first, +0x1B4 second) must be exactly 1; either
// mismatch returns before the statistics block. The original leaves `r0`
// unspecified on return (the sole caller at 0x0014C448 ignores it).
namespace engine_14c5c0 {

constexpr u32 kTotalLow = 0x000;        // u64 tick total, low word
constexpr u32 kTotalHigh = 0x004;       // u64 tick total, high word
constexpr u32 kFrameCount = 0x008;      // u32 samples accumulated
constexpr u32 kTickAccumulator = 0x00C; // u32 sum of func_0014f994()

constexpr u32 kMaximum = 0x010;         // f32 running maximum sample
constexpr u32 kValueSum = 0x014;        // f32 running sum of samples
constexpr u32 kHistogramBase = 0x018;   // u32 bins indexed 0..100
constexpr s32 kHistogramLimit = 0x65;   // `cmp r1, #0x65; bge` skips a bin

constexpr u32 kSampleTotal = 0x1AC;     // u32 all in-range samples
constexpr u32 kOutOfRangeTotal = 0x1B0; // u32 samples outside [0, 100]
constexpr u32 kEnableByte = 0x1B4;      // must be exactly 1
constexpr u32 kActiveByte = 0x1F6;      // must be exactly 1

constexpr u32 kRecordArray = 0x1F8;     // u8* record array or null
constexpr u32 kRecordPending = 0x1FC;   // u32 copied into record+5, then zeroed
constexpr u32 kRecordLimit = 0x200;     // s32 capacity
constexpr u32 kRecordCount = 0x204;     // u32 used count
constexpr u32 kRecordStride = 8;
constexpr u32 kRecordTag = 4;           // u8 from engine_func_001523d8
constexpr u32 kRecordPendingByte = 5;

constexpr s64 kTickNumerator = 0x3B9ACA0000000000LL; // 1000000000 << 32
constexpr s64 kTickFrequency = 0x0FFB0FF0;           // 268111856
constexpr s64 kMicrosecondDivisor = 1000;

constexpr f32 kValueScale = 0x1.4f1ea2p-6f; // bits 0x3CA78F51
constexpr u32 kRangeMaximumBits = 0x42C80000u; // 100.0f

// Bits 32..95 of the signed 128-bit product of `a` and `b`, i.e. the
// Q32.32 middle word the original builds from the four 32x32 limb products.
inline u64 SignedProductMiddle64(s64 a, s64 b) {
    const u64 a_u = static_cast<u64>(a);
    const u64 b_u = static_cast<u64>(b);
    const u64 a_lo = static_cast<u32>(a_u);
    const u64 a_hi = a_u >> 32;
    const u64 b_lo = static_cast<u32>(b_u);
    const u64 b_hi = b_u >> 32;

    const u64 p0 = a_lo * b_lo;
    const u64 p1 = a_lo * b_hi;
    const u64 p2 = a_hi * b_lo;
    const u64 p3 = a_hi * b_hi;

    const u64 middle =
        (p0 >> 32) + static_cast<u32>(p1) + static_cast<u32>(p2);
    u64 high = p3 + (p1 >> 32) + (p2 >> 32) + (middle >> 32);
    if (a < 0) {
        high -= b_u;
    }
    if (b < 0) {
        high -= a_u;
    }
    return static_cast<u64>(static_cast<u32>(middle)) | (high << 32);
}

inline u32 SampleFloatBits(f32 value) {
    return __builtin_bit_cast(u32, value);
}

// VCVT.S32.F32: round toward zero, saturate on overflow, NaN -> 0.
inline s32 SampleToS32(f32 value) {
    if (value != value) {
        return 0;
    }
    if (value >= 2147483648.0f) {
        return 0x7FFFFFFF;
    }
    if (value < -2147483648.0f) {
        return -2147483647 - 1;
    }
    return static_cast<s32>(value);
}

}  // namespace engine_14c5c0

extern "C" u32 func_0014f994(void);
extern "C" s64 script_vm_func_002b5b44(s64 dividend, s64 divisor);
// 0x00282EA8 is a softfp `__aeabi_l2f`: it returns the float bit pattern in r0
// and the original moves it to s0 with `vmov s0, r0`.
extern "C" u32 func_00282ea8(s64 value);
extern "C" void* engine_func_002bb270(void);
extern "C" u32 engine_func_001523d8(void* list);

extern "C" void func_0014c5c0(void* ctx, const void* sample) {
    using namespace engine_14c5c0;

    u8* const c = static_cast<u8*>(ctx);
    const u8* const s = static_cast<const u8*>(sample);

    if (c[kActiveByte] != 1) {
        return;
    }

    // 64-bit tick total += delta (wrapping).
    const u32 delta_low = *reinterpret_cast<const u32*>(s);
    const u32 delta_high = *reinterpret_cast<const u32*>(s + 4);
    const u64 delta = (static_cast<u64>(delta_high) << 32) | delta_low;
    const u64 total =
        ((static_cast<u64>(*reinterpret_cast<const u32*>(c + kTotalHigh)) << 32) |
         *reinterpret_cast<const u32*>(c + kTotalLow)) +
        delta;
    *reinterpret_cast<u32*>(c + kTotalLow) = static_cast<u32>(total);
    *reinterpret_cast<u32*>(c + kTotalHigh) = static_cast<u32>(total >> 32);

    ++*reinterpret_cast<u32*>(c + kFrameCount);
    *reinterpret_cast<u32*>(c + kTickAccumulator) += func_0014f994();

    if (c[kEnableByte] != 1) {
        return;
    }

    // ticks -> nanoseconds (Q32.32) -> microseconds -> scaled float sample.
    const s64 ticks_per_second =
        script_vm_func_002b5b44(kTickNumerator, kTickFrequency);
    const u64 middle = SignedProductMiddle64(
        ticks_per_second, static_cast<s64>(delta));
    const s64 microseconds =
        script_vm_func_002b5b44(static_cast<s64>(middle), kMicrosecondDivisor);
    const f32 value =
        __builtin_bit_cast(f32, func_00282ea8(microseconds)) * kValueScale;

    // Outlier counter: value < 0 by VFP compare, or the raw float bits are
    // greater than 100.0f in signed integer order (both are non-NaN paths
    // for an ordered compare; NaN falls through to the bit test as in ARM).
    if (value < 0.0f ||
        static_cast<s32>(SampleFloatBits(value)) >
            static_cast<s32>(kRangeMaximumBits)) {
        ++*reinterpret_cast<u32*>(c + kOutOfRangeTotal);
    }

    f32* const maximum = reinterpret_cast<f32*>(c + kMaximum);
    if (*maximum < value) {
        *maximum = value;
    }

    // The upper bound is signed; negative bins wrap below the base exactly
    // as `add r1, r0, r1, lsl #2` does in the original.
    const s32 bin = SampleToS32(value);
    if (bin < kHistogramLimit) {
        const u32 bin_offset = static_cast<u32>(bin) * 4u;
        ++*reinterpret_cast<u32*>(c + kHistogramBase + bin_offset);
    }

    ++*reinterpret_cast<u32*>(c + kSampleTotal);
    f32* const sum = reinterpret_cast<f32*>(c + kValueSum);
    *sum = *sum + value;

    u8* const records = *reinterpret_cast<u8* const*>(c + kRecordArray);
    if (records != nullptr) {
        const u32 count = *reinterpret_cast<const u32*>(c + kRecordCount);
        if (static_cast<s32>(*reinterpret_cast<const u32*>(c + kRecordLimit)) >
            static_cast<s32>(count)) {
            u8* const entry = records + count * kRecordStride;
            void* const list = engine_func_002bb270();
            const u32 tag = engine_func_001523d8(list);
            entry[kRecordTag] = static_cast<u8>(tag);
            entry[kRecordPendingByte] =
                static_cast<u8>(*reinterpret_cast<const u32*>(
                    c + kRecordPending));
            *reinterpret_cast<f32*>(entry) = value;
            ++*reinterpret_cast<u32*>(c + kRecordCount);
        }
    }
    *reinterpret_cast<u32*>(c + kRecordPending) = 0;
}

// Direct calls made by ui_func_00258c58 (all C linkage in their own units).
// 0x0029ad98 takes no arguments (the original arrives with r0 = the negative
// selected id and r1 leftover); its return value is the replacement mode id.
extern "C" s32 ui_func_0029ad98();
// 0x0029cb94(0) returns the replacement mode id for the positive-selection path.
extern "C" s32 script_vm_func_0029cb94(s32 value);
// 0x00215a60 / 0x002e2f3c are 8-byte trampolines: `cmp r1, #0x10; bxne lr`.
// They only fall through into the neighbouring list builder when mode == 16.
extern "C" void script_vm_func_00215a60(u16* sub_ids, u32 mode);
extern "C" void func_002e2f3c(u16* sub_ids, u32 mode);
// 0x002b0824(id) -> demon record pointer or null; byte +0x4B is tested.
extern "C" void* camp_func_002b0824(u16 demon_id);
// 0x0026ac34(skill_id, threshold, existing_ids, out_ids, suppress) -> count.
extern "C" s32 script_vm_func_0026ac34(u16 arg0, u32 arg1, const u16* arg2,
                                        u16* arg3, u32 arg4);
// 0x0026b0cc is a 4-byte no-op body; the call is still part of the sequence.
extern "C" void func_0026b0cc();

// Namespaced status helpers (smt4::ui); the party-prompt type is incomplete
// here because only its address is forwarded.
namespace smt4::ui {
struct StatusDownPartyPrompt;
void StatusDown_SetPartyPrompt(const StatusDownPartyPrompt* prompt);
void StatusDown_SetSubIdsA(const u16* ids, s32 count);
void StatusDown_PopulateSkillList(const u8* skill_bitfield);
void StatusDown_PopulateItemList(const u8* item_counts);
void StatusDown_UpdateHelpMessage(s32 msg_index);
u8 StatusDown_GetActiveMode();
void Status_UpdateAffinityTable();
}  // namespace smt4::ui

// DECOMP_FUNC(0x00258c58, 480)
//
// Refreshes the status HUD after a menu change. The status work area
// (StatusManager::work, pointer at 0x0044E144) stores two 0x5B0-byte panels:
// the selected-actor/affinity panel at +0x1300 and the "next" panel at +0x18B0.
// The incoming flag selects which panel is refreshed. `mode` defaults to 8 and
// is replaced by a menu lookup when the selected id at +0x1300 is negative, or
// when it is positive and the main menu id at +0x1E66 is not 6. The selected
// panel's skill id/threshold drive a sub-id build into a stack buffer, which is
// then handed to the status-down workspace; afterwards the display state at
// +0x12E4 is reset/advanced according to the panel state.
extern "C" void ui_func_00258c58(u32 next_panel) {
    // `movs r7, r0` + conditional addne pair: a nonzero flag picks +0x18B0.
    u8* const work = *reinterpret_cast<u8* const*>(0x0044E144u);
    u8* const panel = (next_panel != 0u) ? work + 0x18B0u : work + 0x1300u;

    s32 mode = 8;
    const s16 selected = *reinterpret_cast<const s16*>(work + 0x1300u);
    if (selected < 0) {
        mode = ui_func_0029ad98();
    } else if (selected > 0) {
        if (work[0x1E66u] != 6u) {
            mode = script_vm_func_0029cb94(0);
        }
    }

    // The mode is passed as its low byte; the panel list lives at +0x1348 and
    // the alternate panel list at +0x18F8 (both panel base + 0x48).
    script_vm_func_00215a60(reinterpret_cast<u16*>(work + 0x1348u),
                            static_cast<u32>(mode) & 0xFFu);
    if (next_panel != 0u) {
        func_002e2f3c(reinterpret_cast<u16*>(work + 0x18F8u),
                      static_cast<u32>(mode) & 0xFFu);
    }

    // Stack scratch holding up to eight sub-skill ids. The original zeroes the
    // four words before either helper runs.
    u16 sub_ids[8];
    for (u32 i = 0; i < 8u; ++i) {
        sub_ids[i] = 0u;
    }

    if (*reinterpret_cast<const s16*>(panel) > 0 && work[0x1E66u] != 6u) {
        const u8 menu_id = work[0x1E66u];
        u32 suppress = 0u;
        if (menu_id == 2u || menu_id == 3u) {
            const void* const demon = camp_func_002b0824(
                *reinterpret_cast<const u16*>(work + 0x1300u));
            if (demon != nullptr &&
                *(static_cast<const u8*>(demon) + 0x4Bu) != 0u) {
                suppress = 1u;
            }
        }
        const s32 count = script_vm_func_0026ac34(
            *reinterpret_cast<const u16*>(panel),
            *reinterpret_cast<const u16*>(panel + 2u),
            reinterpret_cast<const u16*>(panel + 0x48u), sub_ids, suppress);
        // `sxtb` of the count: only the low byte is forwarded.
        smt4::ui::StatusDown_SetSubIdsA(sub_ids, static_cast<s8>(count));
    } else {
        smt4::ui::StatusDown_SetSubIdsA(nullptr, -1);
    }

    if (work[0x1E67u] == 6u) {
        // The original reloads the manager pointer here (helpers may have
        // replaced the work area) and uses the reloaded value for both stores.
        u8* const current = *reinterpret_cast<u8* const*>(0x0044E144u);
        *reinterpret_cast<u32*>(current + 0x12E4u) = 0u;
        smt4::ui::Status_UpdateAffinityTable();
        current[0x1E63u] = 0u;
    }

    if (*reinterpret_cast<const s16*>(panel) < 0) {
        smt4::ui::StatusDown_SetPartyPrompt(
            reinterpret_cast<const smt4::ui::StatusDownPartyPrompt*>(
                panel + 0x3Au));
        // Signed compare (`strgt`): only a state greater than 1 is downgraded.
        s32* const display_state = reinterpret_cast<s32*>(work + 0x12E4u);
        if (*display_state > 1) {
            *display_state = 1;
            smt4::ui::Status_UpdateAffinityTable();
        }
    }

    if (*reinterpret_cast<const s16*>(panel) > 0) {
        smt4::ui::StatusDown_UpdateHelpMessage(
            *reinterpret_cast<const s16*>(panel));
        smt4::ui::StatusDown_PopulateSkillList(panel + 0x58u);
        smt4::ui::StatusDown_PopulateItemList(panel + 0x98u);
        if (smt4::ui::StatusDown_GetActiveMode() == 2u) {
            *reinterpret_cast<u32*>(work + 0x12E4u) = 1u;
            smt4::ui::Status_UpdateAffinityTable();
        }
    }

    func_0026b0cc();
}

// Direct calls made by camp_func_0033504c. Every callee is an ordinary
// address-identified helper; the two shared ones (0x002B66EC, 0x002C0BA8) are
// declared earlier in this file.
extern "C" u8* engine_func_0023f554();  // 0x0023F554: game-work bit area
extern "C" void* Tbb_GetGlobalSubTable(u32 slot_id, u32 table_index);
extern "C" const void* Tbb_GetPayloadData(const void* table);
extern "C" u32 Tbb_GetRowCount(const void* table);
// 0x002B48DC: generic table binary search (Thumb in the original): returns the
// element whose comparator result is zero, or null.
extern "C" void* script_vm_func_002b48dc(const void* key, const void* base,
                                         u32 count, u32 element_size,
                                         s32 (*compare)(const void*, const void*));
extern "C" u32 script_vm_func_00295f90();  // 0x00295F90: reads one work word

namespace {

// 0x001455DC is an interior ARM block used only as the search comparator:
// `return *(u16*)(a + 0x20) - *(u16*)(b + 0x20)`. It is a code address, not a
// symbol in this TU, so it is passed as the recovered literal.
using CampSearchCompareFn = s32 (*)(const void*, const void*);
CampSearchCompareFn const kCampCompare001455dc =
    reinterpret_cast<CampSearchCompareFn>(0x001455DCu);

// The search key is a 0x40-byte record; only the u16 at +0x20 is initialized
// and read back by the comparator.
struct CampSearchKey0033504c {
    u8 bytes[0x40];
};

}  // namespace

// DECOMP_FUNC(0x0033504c, 480)
//
// Marks one bitset bit per record of TBB global slot 0x0B whose key (the
// ascending u16 1..0x8C) has a "ready" entry. There is no return value.
//
// Each iteration searches the same table up to three times with the same key:
//   1. reject when the table, the element, or the element's u16 +0x26 is
//      non-zero;
//   2. reject when the table/element is missing, when the entry's u8 +0x2B is
//      greater (unsigned) than game-work byte +0x76, or when any non-zero u16
//      event-flag id at +0x2C..+0x31 is not set;
//   3. reject when any non-zero u16 bit index at +0x32..+0x37 is clear in the
//      game-work bitset returned by engine_func_0023f554();
//   4. repeat the search once more (its result is discarded) and read one work
//      word through script_vm_func_00295f90() (also discarded), then set the
//      key bit in the first snapshot's bitset at byte key>>3 and again 0x12
//      bytes later.
extern "C" void camp_func_0033504c() {
    // Saved once in the prologue (`str r0, [sp, #4]`) and reused for the bit
    // stores even though the bit-test loop calls the getter again.
    u8* const flag_bits = engine_func_0023f554();
    CampSearchKey0033504c key;

    for (u32 index = 1u; index < 0x8Du; ++index) {
        const u16 key_value = static_cast<u16>(index);

        void* const table = Tbb_GetGlobalSubTable(0x0Bu, 0u);
        if (table == nullptr) {
            continue;
        }
        const void* const payload = Tbb_GetPayloadData(table);
        const u32 rows = Tbb_GetRowCount(table);
        *reinterpret_cast<u16*>(key.bytes + 0x20u) = key_value;
        const u8* const record = static_cast<const u8*>(
            script_vm_func_002b48dc(key.bytes, payload, rows, 0x40u,
                                    kCampCompare001455dc));
        if (record == nullptr) {
            continue;
        }
        if (*reinterpret_cast<const u16*>(record + 0x26u) != 0u) {
            continue;
        }

        void* const table2 = Tbb_GetGlobalSubTable(0x0Bu, 0u);
        if (table2 == nullptr) {
            continue;
        }
        const void* const payload2 = Tbb_GetPayloadData(table2);
        const u32 rows2 = Tbb_GetRowCount(table2);
        *reinterpret_cast<u16*>(key.bytes + 0x20u) = key_value;
        const u8* const record2 = static_cast<const u8*>(
            script_vm_func_002b48dc(key.bytes, payload2, rows2, 0x40u,
                                    kCampCompare001455dc));
        if (record2 == nullptr) {
            continue;
        }

        const u8* const state = static_cast<const u8*>(script_vm_func_002b66ec());
        // Unsigned `movls`/`bhi`: equal values are accepted.
        if (record2[0x2Bu] > state[0x76u]) {
            continue;
        }

        u32 slot = 0u;
        for (; slot < 3u; ++slot) {
            const u16 flag_id = *reinterpret_cast<const u16*>(
                record2 + 0x2Cu + slot * 2u);
            if (flag_id == 0u) {
                continue;  // zero ids are not probed
            }
            if (script_vm_func_002c0ba8(flag_id) == 0u) {
                break;  // clear flag aborts this key
            }
        }
        if (slot != 3u) {
            continue;
        }

        for (slot = 0u; slot < 3u; ++slot) {
            const u16 bit_index = *reinterpret_cast<const u16*>(
                record2 + 0x32u + slot * 2u);
            if (bit_index == 0u) {
                continue;  // zero indices are not tested
            }
            const u8* const bits = engine_func_0023f554();
            if ((bits[bit_index >> 3] &
                 static_cast<u8>(1u << (bit_index & 7u))) == 0u) {
                break;  // clear bit aborts this key
            }
        }
        if (slot != 3u) {
            continue;
        }

        void* const table3 = Tbb_GetGlobalSubTable(0x0Bu, 0u);
        if (table3 != nullptr) {
            const void* const payload3 = Tbb_GetPayloadData(table3);
            const u32 rows3 = Tbb_GetRowCount(table3);
            *reinterpret_cast<u16*>(key.bytes + 0x20u) = key_value;
            (void)script_vm_func_002b48dc(key.bytes, payload3, rows3, 0x40u,
                                          kCampCompare001455dc);
        }
        // Both results are consumed by the original only as dead loads.
        (void)script_vm_func_00295f90();

        // `index` is non-negative here, so the original's sign-corrected bit
        // split reduces to the plain /8 and &7.
        const u8 mask = static_cast<u8>(1u << (index & 7u));
        u8* const byte = flag_bits + (index >> 3);
        *byte |= mask;
        byte[0x12] |= mask;
    }
}

// DECOMP_FUNC(0x0013a29c, 484)
//
// Recovered contract for the 0x0013A29C symbol span.
//
// The 484-byte ledger row covers two entry points and their literal words:
//
//   0x0013A29C  u32 engine_func_0013a29c(void* state)       (436 bytes)
//   0x0013A450  literal 1.0f, 0x0013A454 literal 0x004E6F64
//   0x0013A458  u32 engine_func_0013a458(void* state, f32 value) (40 bytes)
//   0x0013A47C  literal 0x004E6F64
//
// `state` (r0) is a small channel/voice record.  The initializer first resets
// four float fields to 1.0f (and forwards their products to the shared channel
// helper) only while state->gate is non-zero, then resets four word fields
// under two acquisitions of the heap lock at state+0x34, forwarding the two
// signed gain bytes to the helper with mode 0/1.  After that it clears two
// bytes, initialises two halfword fields, conditionally sets state->flag_01
// when the readiness gate 0x002BB5B4 returns non-zero, clears the two gain
// bytes, writes the halfword 2, clears state->flag_03 and tail-calls
// 0x00146F44(base, 0).
//
// Every helper receives the fixed engine base 0x004E6F64 (the literal at
// 0x0013A454 / 0x0013A47C), which is a channel table base, not `state`.
//
// The second entry point (0x0013A458) is a setter:
//   if (state->gate != 0) {
//       state->value_04 = value;
//       return 0x002A86E4(base, value * state->value_08);
//   }
//   return <the incoming state address still in r0>;
// The skip path leaves r0 untouched in the original, so its observed result is
// the incoming pointer; that value is returned explicitly here.
namespace leaf_0013a29c {

// Literal 0x004E6F64 (0x0013A454, 0x0013A47C): engine channel-table base.
constexpr u32 kEngineBase = 0x004E6F64u;
// Literal 0x3F800000 (0x0013A450): the reset float value.
constexpr f32 kUnity = 1.0f;

// Channel/voice record touched by 0x0013A29C and 0x0013A458.  Field names are
// deliberately offset-based; only the access widths and the gate semantics are
// evidenced by the ARM body.
struct ChannelRecord {
    u8 gate;             // +0x00 ldrb, branch condition
    u8 flag_01;          // +0x01 strb 1 when 0x002BB5B4() != 0
    u8 pad_02;           // +0x02
    u8 flag_03;          // +0x03 strb 0 at the end
    f32 value_04;        // +0x04 float, reset to 1.0f / setter argument
    f32 value_08;        // +0x08 float, reset to 1.0f
    f32 value_0c;        // +0x0C float, reset to 1.0f
    f32 value_10;        // +0x10 float, reset to 1.0f
    u32 word_14;         // +0x14 str 0 under first lock
    u32 word_18;         // +0x18 str 0 under second lock
    u32 word_1c;         // +0x1C str 0 under first lock
    u32 word_20;         // +0x20 str 0 under second lock
    u8 byte_24;          // +0x24 strb 0
    u8 byte_25;          // +0x25 strb 0
    u8 pad_26[0x02];     // +0x26
    u16 half_28;         // +0x28 strh 0x7FFF
    u16 half_2a;         // +0x2A strh 0x8000
    u8 pad_2c[0x04];     // +0x2C
    s8 byte_30;          // +0x30 ldrsb (mode 0), later cleared
    s8 byte_31;          // +0x31 ldrsb (mode 1), later cleared
    u16 half_32;         // +0x32 strh 2
    u8 lock_block[0x0C]; // +0x34 heap lock owned by 0x002C3AA8/0x002C3A24
};
static_assert(offsetof(ChannelRecord, value_04) == 0x04, "value_04");
static_assert(offsetof(ChannelRecord, value_08) == 0x08, "value_08");
static_assert(offsetof(ChannelRecord, value_0c) == 0x0C, "value_0c");
static_assert(offsetof(ChannelRecord, value_10) == 0x10, "value_10");
static_assert(offsetof(ChannelRecord, word_14) == 0x14, "word_14");
static_assert(offsetof(ChannelRecord, word_18) == 0x18, "word_18");
static_assert(offsetof(ChannelRecord, word_1c) == 0x1C, "word_1c");
static_assert(offsetof(ChannelRecord, word_20) == 0x20, "word_20");
static_assert(offsetof(ChannelRecord, byte_24) == 0x24, "byte_24");
static_assert(offsetof(ChannelRecord, byte_25) == 0x25, "byte_25");
static_assert(offsetof(ChannelRecord, half_28) == 0x28, "half_28");
static_assert(offsetof(ChannelRecord, half_2a) == 0x2A, "half_2a");
static_assert(offsetof(ChannelRecord, byte_30) == 0x30, "byte_30");
static_assert(offsetof(ChannelRecord, byte_31) == 0x31, "byte_31");
static_assert(offsetof(ChannelRecord, half_32) == 0x32, "half_32");
static_assert(offsetof(ChannelRecord, lock_block) == 0x34, "lock_block");

}  // namespace leaf_0013a29c

// Direct calls made by the 0x0013A29C span (addresses from config/functions.csv).
// 0x002A86E4: base, float in s0 -> writes target[+4], sets flags bit 0x10000.
extern "C" u32 func_002a86e4(u32 base, f32 value);
// 0x002A8674: base, mode, float in s0 -> writes target[+8+mode*4], mode bits.
extern "C" u32 func_002a8674(u32 base, u32 mode, f32 value);
// 0x002A8608: base, mode, s16 gain -> writes target[+0x28+mode*2], mode bits.
extern "C" u32 func_002a8608(u32 base, u32 mode, s32 value);
// 0x00147074: base, mode, u16 -> writes target[+0x24+mode*2], bits 0x40/0x80.
extern "C" u32 func_00147074(u32 base, u32 mode, u32 value);
// 0x00146F88: base, u16 -> clamps to 0x8000, writes target[+0x22].
extern "C" u32 func_00146f88(u32 base, u32 value);
// 0x00147020: base, u16 -> clamps to 0x7FFF, writes target[+0x1C].
extern "C" u32 func_00147020(u32 base, u32 value);
// 0x00146FD8: base, u16 -> writes target[+0x18].
extern "C" u32 func_00146fd8(u32 base, u32 value);
// 0x00147128: base, u16 -> writes target[+0x10].
extern "C" u32 func_00147128(u32 base, u32 value);
// 0x00146F44: base, u16 -> writes target[+0xBC] and sets target[+0xC0] bit.
extern "C" u32 func_00146f44(u32 base, u32 value);
// 0x002BB5B4: readiness gate; returns the signed byte at 0x0044E459.
extern "C" s32 func_002bb5b4(void);
// 0x002C3AA8: AsdMemLock acquire (thread id + reference count at +4/+8).
extern "C" void engine_func_002c3aa8(void* lock);
// 0x002C3A24: AsdMemLock release (decrements the reference count).
extern "C" void engine_func_002c3a24(void* lock);

extern "C" u32 engine_func_0013a29c(void* state_ptr) {
    using namespace leaf_0013a29c;

    ChannelRecord* const state = static_cast<ChannelRecord*>(state_ptr);

    // 0x0013A2A8..0x0013A2CC: gate check 1, reset +0x04 and forward +0x08.
    if (state->gate != 0) {
        state->value_04 = kUnity;
        (void)func_002a86e4(kEngineBase, kUnity * state->value_08);
    }

    // 0x0013A2D0..0x0013A2F0: gate check 2, reset +0x08 and forward +0x04.
    if (state->gate != 0) {
        state->value_08 = kUnity;
        (void)func_002a86e4(kEngineBase, state->value_04 * kUnity);
    }

    // 0x0013A2F4..0x0013A310: gate check 3, reset +0x0C, mode 0.
    if (state->gate != 0) {
        state->value_0c = kUnity;
        (void)func_002a8674(kEngineBase, 0u, kUnity);
    }

    // 0x0013A314..0x0013A330: gate check 4, reset +0x10, mode 1.
    if (state->gate != 0) {
        state->value_10 = kUnity;
        (void)func_002a8674(kEngineBase, 1u, kUnity);
    }

    // 0x0013A334..0x0013A36C: first lock window.
    engine_func_002c3aa8(state->lock_block);
    state->word_14 = 0;
    state->word_1c = 0;
    (void)func_002a8608(kEngineBase, 0u, static_cast<s32>(state->byte_30));
    engine_func_002c3a24(state->lock_block);

    // 0x0013A370..0x0013A3A8: second lock window.
    engine_func_002c3aa8(state->lock_block);
    state->word_18 = 0;
    state->word_20 = 0;
    (void)func_002a8608(kEngineBase, 1u, static_cast<s32>(state->byte_31));
    engine_func_002c3a24(state->lock_block);

    // 0x0013A3AC..0x0013A3D0: clear the two bytes and forward zero for both
    // modes of the +0x24 pair.
    state->byte_24 = 0;
    (void)func_00147074(kEngineBase, 0u, 0u);
    state->byte_25 = 0;
    (void)func_00147074(kEngineBase, 1u, 0u);

    // 0x0013A3D4..0x0013A3F0: 0x8000 to the +0x22 helper, 0x7FFF to +0x1C.
    state->half_2a = 0x8000u;
    (void)func_00146f88(kEngineBase, 0x8000u);
    state->half_28 = 0x7FFFu;
    (void)func_00147020(kEngineBase, 0x7FFFu);

    // 0x0013A3F4..0x0013A418: one-shot flag when the readiness gate passes.
    if (func_002bb5b4() != 0) {
        state->flag_01 = 1;
        (void)func_00146fd8(kEngineBase, 1u);
    }

    // 0x0013A41C..0x0013A434: clear the two gain bytes, write halfword 2 and
    // publish it through the +0x10 helper.
    state->byte_30 = 0;
    state->byte_31 = 0;
    state->half_32 = 2;
    (void)func_00147128(kEngineBase, 2u);

    // 0x0013A438..0x0013A44C: clear +0x03 and tail-call 0x00146F44(base, 0);
    // the tail call supplies the visible return value.
    state->flag_03 = 0;
    return func_00146f44(kEngineBase, 0u);
}

// Second entry point inside the same 484-byte ledger span (0x0013A458).
extern "C" u32 engine_func_0013a458(void* state_ptr, f32 value) {
    using namespace leaf_0013a29c;

    ChannelRecord* const state = static_cast<ChannelRecord*>(state_ptr);
    if (state->gate == 0) {
        // The original neither reads nor writes r0 on this path; its visible
        // result is therefore the incoming state pointer.
        return static_cast<u32>(reinterpret_cast<std::uintptr_t>(state_ptr));
    }

    state->value_04 = value;
    return func_002a86e4(kEngineBase, value * state->value_08);
}

// ---------------------------------------------------------------------------
// 0x0029CCF8 -- status-menu model teardown and status-widget reset.
//
// The pinned block reads the status work pointer from g_StatusManager
// (0x0044E140, work pointer at +0x04) without a null check, so the work area
// must be live on entry.  Recovered control flow:
//   * work+0x12DC (u32) == 3: return immediately with r0 = 3, no effects.
//   * work+0x1E67 (u8, sub-menu state) == 3 or 9: tear down the menu model.
//       - 0x002A0DD4() returns (*g_ViewWork)->subobject (+0x194).  When it is
//         nonzero, work+0x1E80 must also be nonzero; the 12-byte record
//         { u32 work+0x1E84, f32 work+0x1E88 + 1000.0f, f32 work+0x1E8C } is
//         passed to 0x0029411C(work+0x1E80, &record) and 0x0029BC1C(1) is
//         called.  Otherwise the same work+0x1E80 is cleaned by 0x00288990,
//         0x002B8ADC() gates 0x002A7604(0), and manager byte +0x02 gates the
//         model's vtable slot 1 call (model[0] -> vtable[1], r0 = model).
//       - A path-specific null model skips the shared disposal below, exactly
//         like the original branches to 0x0029CDE4.
//       - Shared: reload work+0x1E80 and, when nonzero, call 0x00288948.
//   * Always: reset 8 named widgets through 0x002BDAC0/0x002BF030, reset 10
//     pairs of stride-0x8C list widgets, then reload g_StatusManager::work and
//     write work+0x10 = 0 and work+0x12DC = 2.  The reload is observable:
//     helpers may retarget the manager's work pointer.
//   * r0 is 2 on every path after the reset; the state-3 path returns 3.
//
// The two NOPs after 0x00288990 (0x0029CD98/0x0029CD9C) have no effect.
// Callers in this tree declare the function void; the raw r0 result is kept
// here because it is the machine-visible contract on the early path.
// ---------------------------------------------------------------------------
namespace leaf_0029ccf8 {

constexpr u32 kStatusManager = 0x0044E140u;  // smt4::ui::g_StatusManager
constexpr u32 kWorkPointer   = 0x04u;        // StatusManager::work

struct StatusManagerHead {
    u8 ref_count;   // +0x00 (existing StatusManager::ref_count)
    u8 pad_01;      // +0x01
    u8 flag_02;     // +0x02: tested before the model's vtable slot 1 call
    u8 pad_03;      // +0x03
    u8* work;       // +0x04: status work area
};
static_assert(offsetof(StatusManagerHead, flag_02) == 0x02);
static_assert(offsetof(StatusManagerHead, work) == 0x04);

// 12-byte stack record handed to 0x0029411C.
struct MenuModelParams {
    u32 field_1e84;  // work+0x1E84 word; interpretation not established
    f32 value_1e88;  // work+0x1E88 float, lifted by 1000.0f
    f32 value_1e8c;  // work+0x1E8C float
};
static_assert(sizeof(MenuModelParams) == 12);

constexpr f32 kSubobjectLift = 1000.0f;  // literal 0x447A0000 at 0x0029CED8

constexpr u32 kStateOffset   = 0x12DCu;  // menu state word
constexpr u32 kSubMenuState  = 0x1E67u;  // sub-menu state byte
constexpr u32 kModelOffset   = 0x1E80u;  // menu model / entity pointer
constexpr u32 kParamsOffset  = 0x1E84u;  // start of MenuModelParams source

// Ten stride-0x8C list slots each owning two resettable widgets.
constexpr u32 kListStride = 0x8Cu;       // 140 bytes
constexpr u32 kListFirst  = 0x07ECu;
constexpr u32 kListSecond = 0x0D64u;
constexpr s32 kListCount  = 10;          // `cmp r4, #0xa; blt`

}  // namespace leaf_0029ccf8

// Direct calls made by script_vm_func_0029ccf8.  The first two are the small
// view-workspace helpers whose own pinned bodies are:
//   0x002A0DD4: return *(u32*)(*[0x00447E88] + 0x194)
//   0x0029BC1C: *(*[0x00447E88] + 0x134) = (u8)value
extern "C" u32 camp_func_002a0dd4(void);
extern "C" void ui_func_0029411c(u32 model, const void* params);
extern "C" void camp_func_0029bc1c(u32 value);
extern "C" void ui_func_00288990(void* model);
extern "C" s32 ui_func_002b8adc(void);
extern "C" void script_vm_func_002a7604(s32 mode);
extern "C" void camp_func_00288948(void* model);
extern "C" void* camp_func_002bdac0(void* node, u32 index, u32 selector);
extern "C" u32 camp_func_002bf030(u8* node, u32 index);

// DECOMP_FUNC(0x0029ccf8, 484)
extern "C" u32 script_vm_func_0029ccf8(void) {
    using namespace leaf_0029ccf8;

    const auto* const manager =
        reinterpret_cast<const StatusManagerHead*>(kStatusManager);
    u8* const work = manager->work;

    const u32 state = *reinterpret_cast<const u32*>(work + kStateOffset);
    if (state == 3u) {
        return 3u;
    }

    const u8 sub_menu_state = work[kSubMenuState];
    if (sub_menu_state == 3u || sub_menu_state == 9u) {
        bool skip_final_dispose = false;

        if (camp_func_002a0dd4() != 0u) {
            if (*reinterpret_cast<const u32*>(work + kModelOffset) == 0u) {
                skip_final_dispose = true;
            } else {
                MenuModelParams params;
                params.field_1e84 =
                    *reinterpret_cast<const u32*>(work + kParamsOffset);
                params.value_1e88 =
                    *reinterpret_cast<const f32*>(work + kParamsOffset + 4u)
                    + kSubobjectLift;
                params.value_1e8c =
                    *reinterpret_cast<const f32*>(work + kParamsOffset + 8u);
                ui_func_0029411c(
                    *reinterpret_cast<const u32*>(work + kModelOffset),
                    &params);
                camp_func_0029bc1c(1u);
            }
        } else {
            if (*reinterpret_cast<const u32*>(work + kModelOffset) == 0u) {
                skip_final_dispose = true;
            } else {
                const u32 model =
                    *reinterpret_cast<const u32*>(work + kModelOffset);
                ui_func_00288990(
                    reinterpret_cast<void*>(static_cast<uintptr_t>(model)));

                if (ui_func_002b8adc() == 0) {
                    script_vm_func_002a7604(0);
                }

                if (manager->flag_02 != 0u) {
                    const u32 live_model =
                        *reinterpret_cast<const u32*>(work + kModelOffset);
                    if (live_model == 0u) {
                        skip_final_dispose = true;
                    } else {
                        using VirtualSlot1 = void (*)(void*);
                        const u32* const vtable =
                            *reinterpret_cast<const u32* const*>(
                                static_cast<uintptr_t>(live_model));
                        const VirtualSlot1 slot1 =
                            reinterpret_cast<VirtualSlot1>(vtable[1]);
                        slot1(reinterpret_cast<void*>(
                            static_cast<uintptr_t>(live_model)));
                    }
                }
            }
        }

        if (!skip_final_dispose) {
            const u32 model =
                *reinterpret_cast<const u32*>(work + kModelOffset);
            if (model != 0u) {
                camp_func_00288948(
                    reinterpret_cast<void*>(static_cast<uintptr_t>(model)));
            }
        }
    }

    camp_func_002bdac0(work + 0x038Cu, 5u, 0u);
    camp_func_002bf030(work + 0x0418u, 3u);
    camp_func_002bf030(work + 0x04A4u, 3u);
    camp_func_002bf030(work + 0x0530u, 3u);
    camp_func_002bdac0(work + 0x05BCu, 5u, 0u);
    camp_func_002bdac0(work + 0x0648u, 5u, 0u);
    camp_func_002bdac0(work + 0x06D4u, 5u, 0u);
    camp_func_002bf030(work + 0x0760u, 3u);

    for (s32 index = 0; index < kListCount; ++index) {
        u8* const slot = work + static_cast<u32>(index) * kListStride;
        camp_func_002bdac0(slot + kListFirst, 5u, 0u);
        camp_func_002bdac0(slot + kListSecond, 5u, 0u);
    }

    // The original reloads the manager work pointer here (0x0029CEAC); the
    // reset helpers are allowed to have retargeted it.
    u8* const final_work =
        *reinterpret_cast<u8* const*>(kStatusManager + kWorkPointer);
    *reinterpret_cast<u32*>(final_work + 0x10u) = 0u;
    *reinterpret_cast<u32*>(final_work + kStateOffset) = 2u;
    return 2u;
}

// ---------------------------------------------------------------------------
// engine_func_002b5820 -- bounded retry loop around the six-argument
// `svc #0x32` request at 0x00148210, serialised by the engine object lock.
//
// ABI: r0..r3 = arg0, flags, buffer, size; [sp+0x00] = extra; [sp+0x04] is
// alignment padding the original never reads; [sp+0x08] = the 64-bit timeout
// in nanoseconds.  The result comes back in r0 only (the prologue also pushes
// r0-r3, but the epilogue skips those four words).
//
//   * Entry compares the timeout with the 64-bit marker words at 0x0044E378
//     and 0x0044E370.  When it equals either one, no system tick is sampled
//     and the baseline stays 0.
//   * Bit 16 of `flags` is latched once; after a non-negative request result
//     it triggers the follow-up step 0x00147FE0(0).
//   * Every attempt re-runs the same prologue: if `size > 0x1000` the
//     close/yield notification 0x002BCE48 runs (it ignores r0);
//     `buffer == 0 || size == 0` collapses both to 0; then lock 0x002BB6B8,
//     context = 0x002BB440() ([0x0044E394]), the request
//     0x00148210(context, arg0, flags, buffer, size, extra), unlock
//     0x002BB648.
//   * Non-negative results return immediately and other negative results also
//     return.  Only 0xC8A0CC02 retries: it returns at once when the timeout
//     equals [0x0044E378], retries without a clock read when the timeout
//     equals [0x0044E370], and otherwise gives up once the signed elapsed
//     value -- bits 32..95 of the signed 64x34 product of the wrapping tick
//     delta with 0x3BAD34AEE, the same 268,111,856 Hz tick to nanosecond
//     reduction used by 0x0011B6A8/0x0013B508 -- exceeds it.
//   * Every retry sleeps 10,000,000 ns through 0x002BB490 and polls again.
// ---------------------------------------------------------------------------
// 0x002BB440: loads the engine object word at 0x0044E394.
extern "C" u32 func_002bb440();
// 0x00148210: `svc #0x32` request; four register arguments and two stack
// words (length, extra).  Returns the signed kernel result.
extern "C" s32 func_00148210(u32 context, u32 arg1, u32 arg2, u32 buffer,
                             u32 size, u32 extra);
// 0x00147FE0: follow-up engine step; the original leaves r0 at 0 here.
extern "C" void engine_func_00147fe0(u32 value);
// 0x002BCE48: close/yield notification (tail-calls 0x002AD8A8 with 0).  Its
// r0 is dead on entry: the callee overwrites it with 0 before the tail call,
// and in the original it is only a caller-saved leftover (flags & 0x10000 on
// the first pass, the previous callee's return on later passes).
extern "C" void engine_func_002bce48();
// 0x002BB6B8 (lock), 0x002BB648 (unlock) and 0x002BB490 (sleep, 64-bit value
// in lo/hi) are declared earlier in this translation unit.

namespace engine_002b5820 {
constexpr u32 kSecondaryMarkerAddress = 0x0044E378u;  // one 64-bit ldrd
constexpr u32 kPrimaryMarkerAddress = 0x0044E370u;    // ldrd / two u32 loads
constexpr u32 kRetryCode = 0xC8A0CC02u;
constexpr u32 kMaximumSize = 0x1000u;
constexpr u64 kTickNanosecondsMagic = 0x3BAD34AEEull;  // 3 << 32 | 0xBAD34AEE
constexpr u32 kRetrySleepNanoseconds = 10000000u;      // 10 * 1,000,000 ns

// The entry comparisons are one 64-bit load each.
inline u64 LoadMarkerWord(u32 address) {
    return *reinterpret_cast<const u64*>(static_cast<uintptr_t>(address));
}

// The retry path re-reads 0x0044E370 as two independent 32-bit words.
inline u64 LoadMarkerPair(u32 address) {
    const u32 low = *reinterpret_cast<const u32*>(static_cast<uintptr_t>(address));
    const u32 high =
        *reinterpret_cast<const u32*>(static_cast<uintptr_t>(address + 4));
    return (static_cast<u64>(high) << 32) | low;
}

// `svc #0x28` returns the 64-bit 268,111,856 Hz system tick in r0:r1.
inline u64 ReadSystemTick() {
#if defined(__arm__)
    register u32 low asm("r0");
    register u32 high asm("r1");
    asm volatile("svc #0x28" : "=r"(low), "=r"(high));
    return (static_cast<u64>(high) << 32) | low;
#else
    return static_cast<u64>(_cfg_svc(0x28u));
#endif
}

// Bits 32..95 of the signed 64x34 product (tick * 0x3BAD34AEE): the same
// 268,111,856 Hz tick reduction 0x0011B6A8 and 0x0013B508 use.  ARMv6K has no
// 128-bit integer type, so the 128-bit product is rebuilt from the 32-bit
// partial products.
inline u64 MultiplyHighUnsigned(u64 a, u64 b) {
    const u64 a_low = static_cast<u32>(a);
    const u64 a_high = a >> 32;
    const u64 b_low = static_cast<u32>(b);
    const u64 b_high = b >> 32;
    const u64 low_low = a_low * b_low;
    const u64 low_high = a_low * b_high;
    const u64 high_low = a_high * b_low;
    const u64 high_high = a_high * b_high;
    const u64 middle = (low_low >> 32) + static_cast<u32>(low_high) +
                       static_cast<u32>(high_low);
    return high_high + (low_high >> 32) + (high_low >> 32) + (middle >> 32);
}

inline u64 MultiplyHighSigned(u64 a, u64 b) {
    u64 high = MultiplyHighUnsigned(a, b);
    if (static_cast<s64>(a) < 0) {
        high -= b;
    }
    if (static_cast<s64>(b) < 0) {
        high -= a;
    }
    return high;
}

inline u64 TickToNanoseconds(u64 tick) {
    return (tick * kTickNanosecondsMagic >> 32) +
           (MultiplyHighSigned(tick, kTickNanosecondsMagic) << 32);
}
}  // namespace engine_002b5820

// DECOMP_FUNC(0x002b5820, 484)
extern "C" u32 engine_func_002b5820(u32 arg0, u32 flags, u32 buffer, u32 size,
                                    u32 extra, u64 timeout_nanoseconds) {
    using namespace engine_002b5820;

    // 0x002B5834..0x002B588C: marker equality suppresses the tick snapshot.
    u64 tick_baseline = 0;
    if (timeout_nanoseconds != LoadMarkerWord(kSecondaryMarkerAddress) &&
        timeout_nanoseconds != LoadMarkerWord(kPrimaryMarkerAddress)) {
        tick_baseline = ReadSystemTick();
    }

    // `and r0, flags, #0x10000; lsr sl, r0, #16` -- latched once.
    const bool notify_after_success = ((flags >> 16) & 1u) != 0;

    for (;;) {
        // 0x002B5890..0x002B58AC: size guard and the buffer/length gate.
        u32 length = size;
        if (size > kMaximumSize) {
            engine_func_002bce48();
        }
        u32 data = buffer;
        if (data == 0 || length == 0) {
            data = 0;
            length = 0;
        }

        // 0x002B58B0..0x002B58EC: lock, query, request, unlock.
        engine_func_002bb6b8();
        const u32 context = func_002bb440();
        u32 result = static_cast<u32>(
            func_00148210(context, arg0, flags, data, length, extra));
        if ((result & 0x80000000u) == 0 && notify_after_success) {
            engine_func_00147fe0(0);
        }
        engine_func_002bb648();

        // 0x002B58F0..0x002B5904.
        if ((result & 0x80000000u) == 0) {
            return result;
        }
        if (result != kRetryCode) {
            return result;
        }

        // 0x002B5908..0x002B59B4.
        if (timeout_nanoseconds == LoadMarkerWord(kSecondaryMarkerAddress)) {
            return result;
        }
        if (timeout_nanoseconds != LoadMarkerPair(kPrimaryMarkerAddress)) {
            const u64 elapsed_nanoseconds =
                TickToNanoseconds(ReadSystemTick() - tick_baseline);
            if (static_cast<s64>(timeout_nanoseconds) <
                static_cast<s64>(elapsed_nanoseconds)) {
                return result;
            }
        }

        // 0x002B59B8..0x002B59E0: 10 ms, then poll again.
        camp_func_002bb490(kRetrySleepNanoseconds, 0);
    }
}

// DECOMP_FUNC(0x003821e4, 484)
// 120 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003821e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003821e4");
extern "C" u32 __h18_lift_003821e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x5a0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x5a4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003823c0; }
    r0 = _cfg_rd32((r4 + 0x5acu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x5b0u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_003823c0; }
    r0 = 0x31u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x405968u; }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003823c0; }
L_00382230:;
    r1 = _cfg_rd8((r6 + r5));
    r0 = 0x31u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x8u));
    r1 = r0;
    r0 = (r4) + ((r5 << 3u));
    s[0] = r2;
    r2 = (r0) + (0x400u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x29cu), s[0]);
    _cfg_wr32((r2 + 0x9cu), s[0]);
    r3 = _cfg_rd16s((r1 + 0xau));
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x2a0u), s[0]);
    _cfg_wr32((r2 + 0xa0u), s[0]);
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003822a0; }
    r2 = _cfg_rd16s(r2);
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x39cu), s[0]);
    r1 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd16s((r1 + 0x2u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x3a0u), s[0]);
L_003822a0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V);
    if (!C) { goto L_00382230; }
    r0 = 0x0u;
    r2 = 0x7u;
L_003822b4:;
    r1 = (r4) + ((r0 << 3u));
    r1 = (r1) + (0x400u);
    s[1] = _cfg_rd32((r4 + 0x344u));
    s[0] = _cfg_rd32((r1 + 0xbcu));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xbcu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x348u));
    s[1] = _cfg_rd32((r1 + 0xc0u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0xc0u), s[0]);
    if (!Z) { goto L_003822b4; }
    r0 = 0x0u;
    r2 = 0xau;
L_003822f0:;
    r1 = (r4) + ((r0 << 3u));
    r1 = (r1) + (0x400u);
    s[1] = _cfg_rd32((r4 + 0x34cu));
    s[0] = _cfg_rd32((r1 + 0xf4u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xf4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x350u));
    s[0] = _cfg_rd32((r1 + 0xf8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xf8u), s[0]);
    if (!Z) { goto L_003822f0; }
    r0 = (r4) + (0x5a0u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x5a8u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1acu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x5b4u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r1 = _cfg_rd8((r4 + 0x21u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (Z) { r1 = 0xeu; }
    if (!Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x4u), r1);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r0);
    if (Z) { goto L_003823c0; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0038239c; }
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0038239c:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003823c0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0xau;
    r0 = 0x1u;
    return __h18_call_002a0678(r0, r1, r2, r3);
L_003823c0:;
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

// DECOMP_FUNC(0x0022c780, 488)
// 121 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0022c780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c780");
extern "C" u32 __h18_lift_0022c780(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x422190u;
    r8 = _cfg_rd32((r7 + 0x10u));
    _cfg_wr32(r7, r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c95c; }
    r0 = _cfg_rd32((r8 + 0x68u));
    r1 = _cfg_rd32((r8 + 0x60u));
    r4 = (r8) + (0x5cu);
    r0 = (r0) + (r1);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022c7c8; }
    r0 = _cfg_asr32(r0, 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0022c7c8; }
L_0022c7c0:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0022c7c0; }
L_0022c7c8:;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r10 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r10);
    r0 = (r8) + (0x4cu);
    _cfg_wr32((r4 + 0x8u), r10);
    r0 = __h18_call_0022c238(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x3cu));
    r5 = _cfg_rd32((r8 + 0x34u));
    r9 = (r8) + (0x30u);
    r6 = (r5) + ((r0 << 4u));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (C) { goto L_0022c860; }
L_0022c804:;
    r4 = r5;
    r5 = (r5) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_0022c83c; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c854; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0022c854;
L_0022c83c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
L_0022c854:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r10);
    if (!C) { goto L_0022c804; }
L_0022c860:;
    { u32 _a = r9; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x4u), r10);
    _cfg_wr32((r9 + 0x8u), r10);
    r0 = _cfg_rd32((r8 + 0x2cu));
    r5 = _cfg_rd32((r8 + 0x24u));
    r9 = (r8) + (0x20u);
    r6 = (r5) + ((r0 << 4u));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (C) { goto L_0022c8ec; }
L_0022c890:;
    r4 = r5;
    r5 = (r5) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_0022c8c8; }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022c8e0; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0022c8e0;
L_0022c8c8:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
L_0022c8e0:;
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r10);
    if (!C) { goto L_0022c890; }
L_0022c8ec:;
    { u32 _a = r9; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x4u), r10);
    r4 = (r8) + (0x4u);
    _cfg_wr32((r9 + 0x8u), r10);
    { u32 _a = (r8 + 0x8u); u32 _wb = (r8 + 0x8u); r1 = _cfg_rd32(_a); r8 = _wb; }
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022c930; }
    r0 = _cfg_asr32(r0, 1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0022c930; }
L_0022c928:;
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0022c928; }
L_0022c930:;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r10);
    _cfg_wr32((r4 + 0x8u), r10);
    { u32 _a = (r7 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x10u), r10);
L_0022c95c:;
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

// DECOMP_FUNC(0x0024f800, 488)
// 119 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0024f800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024f800");
extern "C" u32 __h18_lift_0024f800(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r1;
    r5 = r0;
    r7 = 0x44ea00u;
    r1 = _cfg_rd32((r0 + 0x14u));
    sp = (sp) - (0x44u);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = (r5) + (0x18u);
    s[9] = 0x3f800000u;
    r1 = sp;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r5) + (0x38u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    s[0] = 0x0u;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    s[5] = _cfg_rd32(_b + 16u);
    s[6] = _cfg_rd32(_b + 20u);
    s[7] = _cfg_rd32(_b + 24u);
    s[8] = _cfg_rd32(_b + 28u);
    }
    r0 = (sp) + (0x1cu);
    _cfg_wr32((sp + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    _cfg_wr32(_b + 32u, s[8]);
    }
    _cfg_wr32((sp + 0x2cu), s[0]);
    _cfg_wr32((sp + 0x3cu), s[9]);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003434d0(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0025741c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x12u));
    r4 = _cfg_rd32(r7);
    r6 = 0x0u;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    r1 = r6;
    if (Z) { goto L_0024f8c0; }
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r0) + (0x1u);
    r3 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0024f910; }
    goto L_0024f900;
L_0024f8c0:;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r4) + ((r0 << 2u));
    _cfg_wr32(r4, r0);
    _cfg_wr32((r3 + 0x8u), r1);
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_0024f910; }
L_0024f900:;
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0024f910:;
    r1 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f928; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003473fc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x58u), r6);
L_0024f928:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00347190(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0024f97c; }
L_0024f940:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r0) + ((r4 << 4u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003439b0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xcu));
    r2 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r5);
    r2 = (r1) * (r2);
    r3 = (r1) + ((r1 << 1u));
    r1 = 0x0u;
    r0 = __h18_call_0023b880(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0024f940; }
L_0024f97c:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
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
    if (Z) { goto L_0024f9d4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0024f9d4:;
    sp = (sp) + (0x44u);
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

// DECOMP_FUNC(0x0035edd4, 488)
// 121 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0035edd4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0035edd4");
extern "C" u32 __h18_lift_0035edd4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x24u);
    r6 = r0;
    r5 = r1;
    r8 = r2;
    r0 = (sp) + (0xcu);
    r7 = _cfg_rd32((sp + 0x5cu));
    r10 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_0035ecb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x20u));
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0035ec98(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035c23c(r0, r1, r2, r3); }
    _cfg_wr32(sp, r0);
    r1 = 0x1u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035c64c(r0, r1, r2, r3); }
    _cfg_wr32((sp + 0x4u), r0);
    r1 = 0x2u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035d9d0(r0, r1, r2, r3); }
    r4 = r0;
    r1 = 0x2u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0035e794(r0, r1, r2, r3); }
    r9 = r0;
    r1 = 0x1u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr32(r0, r1); }
    r11 = r0;
    r3 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd32(sp);
    r2 = r8;
    r1 = (sp) + (0xcu);
    r0 = __h18_call_0035b364(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035efa8; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r2 = (0x35eeacu) + (0x10cu);
    r0 = __h18_call_0035c32c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    if (Z) { goto L_0035ef10; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0035efa8; }
L_0035eec4:;
    r0 = _cfg_rd8((r6 + 0x1bu));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_logic_f((r1) & ((((r0 & 0xFFu) >= 32u) ? 0u : (r8 << (r0 & 31u)))), N, Z);
    if (!Z) { goto L_0035ef00; }
    r2 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r0 = __h18_call_0035c32c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035ef00; }
    r0 = _cfg_rd8((r6 + 0x1bu));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = (r1) | ((((r0 & 0xFFu) >= 32u) ? 0u : (r8 << (r0 & 31u))));
    _cfg_wr32((r5 + (r4 << 2u)), r0);
L_0035ef00:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_0035eec4; }
    goto L_0035efa8;
L_0035ef10:;
    r2 = _cfg_rd32(sp);
    r1 = (sp) + (0xcu);
    r0 = r4;
    r0 = __h18_call_0035d914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035efa8; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = (sp) + (0x20u);
    r2 = (r4) + (0x4u);
    _cfg_wr32((sp + 0x20u), r0);
    r1 = (sp) + (0xcu);
    r0 = r9;
    r0 = __h18_call_0035e548(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035efa8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0035efa8; }
L_0035ef60:;
    r1 = _cfg_rd8((r6 + 0x1bu));
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_logic_f((r0) & ((((r1 & 0xFFu) >= 32u) ? 0u : (r8 << (r1 & 31u)))), N, Z);
    if (!Z) { goto L_0035ef9c; }
    r2 = _cfg_rd32((r10 + (r4 << 2u)));
    r1 = (r9) + (0x4u);
    r0 = r11;
    r0 = __h18_call_0035b0c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035ef9c; }
    r0 = _cfg_rd8((r6 + 0x1bu));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = (r1) | ((((r0 & 0xFFu) >= 32u) ? 0u : (r8 << (r0 & 31u))));
    _cfg_wr32((r5 + (r4 << 2u)), r0);
L_0035ef9c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_0035ef60; }
L_0035efa8:;
    r0 = (sp) + (0xcu);
    r0 = r0;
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
    return r0;
}

// DECOMP_FUNC(0x003912d0, 488)
// 115 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_003912d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003912d0");
extern "C" u32 __h18_lift_003912d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1168];
    _cfg_zero_sp(sp_buf, 1168u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1168));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x410u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = 0x432fc8u;
    r1 = _cfg_rd32(r0);
    r5 = _cfg_rd32(r2);
    _cfg_logic_f((r1) & (0x1000u), N, Z);
    if (Z) { goto L_0039148c; }
    r1 = 0x17a4u;
    r1 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { r4 = (r0) + (0x1000u); }
    if (Z) { r4 = (r4) + (0x7d0u); }
    if (Z) { goto L_00391320; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r4 = (r0) + (0x1800u); }
    if (Z) { r4 = (r4) + (0x5cu); }
    if (!Z) { goto L_0039148c; }
L_00391320:;
    r0 = r4;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r9 = 0x44ea00u;
    r6 = r0;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r9);
    r1 = 0x0u;
    r0 = 0x1u;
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
    if (Z) { goto L_00391398; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_00391398:;
    r0 = 0x81u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0x6u;
    r1 = 0x3au;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r11 = 0xfc4f46ffu;
    r1 = 0x65u;
    r0 = r5;
    r0 = __h18_call_00234920(r0, r1, r2, r3);
    r8 = (sp) + (0x8u);
    r1 = r0;
    r2 = r8;
    r0 = r5;
    r0 = __h18_call_0023494c(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00391448; }
    s[16] = 0x3f800000u;
    s[17] = 0x0u;
    s[18] = 0x3f000000u;
L_003913f4:;
    r1 = (r4) + (0x43u);
    r0 = 0x3au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    s[4] = s[16];
    r3 = (r1) + (r7);
    r12 = (r0) + (r6);
    s[0] = r12;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (r8) + ((r4 << 7u));
    r1 = r11;
    r0 = 0x3u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r3;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003913f4; }
L_00391448:;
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
    if (Z) { goto L_0039148c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0039148c:;
    sp = (sp) + (0x410u);
    r0 = 0x0u;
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
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002916d8, 492)
// 120 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_002916d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002916d8");
extern "C" u32 __h18_lift_002916d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0x104u);
    r7 = r3;
    s[19] = _cfg_rd32(r0);
    s[22] = _cfg_rd32((r0 + 0x4u));
    s[20] = _cfg_rd32((r0 + 0x8u));
    s[21] = 0x3f800000u;
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[0] = r5;
    s[23] = 0x3f360b61u;
    s[24] = 0x0u;
    r0 = (sp) + (0x40u);
    s[2] = s[24];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = s[24];
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x40u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    }
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[17] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[19]));
    s[18] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[19]));
    s[19] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[19]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[22])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[5]) * _cfg_f32(s[22])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[9]) * _cfg_f32(s[22])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[13]) * _cfg_f32(s[22])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[2]) * _cfg_f32(s[20])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[6]) * _cfg_f32(s[20])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[10]) * _cfg_f32(s[20])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[14]) * _cfg_f32(s[20])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[3]) * _cfg_f32(s[21])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[7]) * _cfg_f32(s[21])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[11]) * _cfg_f32(s[21])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[15]) * _cfg_f32(s[21])));
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[0] = r6;
    s[2] = s[24];
    r0 = (sp) + (0x80u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    s[0] = s[24];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x80u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    s[12] = _cfg_rd32(_b + 48u);
    s[13] = _cfg_rd32(_b + 52u);
    s[14] = _cfg_rd32(_b + 56u);
    s[15] = _cfg_rd32(_b + 60u);
    }
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[21] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[22] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[16]));
    s[16] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[16]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + (_cfg_f32(s[5]) * _cfg_f32(s[17])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) + (_cfg_f32(s[9]) * _cfg_f32(s[17])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[13]) * _cfg_f32(s[17])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + (_cfg_f32(s[6]) * _cfg_f32(s[18])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) + (_cfg_f32(s[10]) * _cfg_f32(s[18])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[14]) * _cfg_f32(s[18])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[3]) * _cfg_f32(s[19])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + (_cfg_f32(s[7]) * _cfg_f32(s[19])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) + (_cfg_f32(s[11]) * _cfg_f32(s[19])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[15]) * _cfg_f32(s[19])));
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[0] = r7;
    s[1] = s[24];
    r0 = (sp) + (0xc0u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    s[0] = s[24];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0xc0u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    s[2] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_rd32(sp);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[9] = _cfg_rd32((sp + 0x24u));
    s[11] = _cfg_rd32((sp + 0x4u));
    s[10] = _cfg_rd32((sp + 0x14u));
    s[6] = _cfg_rd32((sp + 0x28u));
    s[8] = _cfg_rd32((sp + 0x8u));
    s[7] = _cfg_rd32((sp + 0x18u));
    s[3] = _cfg_rd32((sp + 0x2cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[21])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[11]) * _cfg_f32(s[21])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[10]) * _cfg_f32(s[21])));
    s[5] = _cfg_rd32((sp + 0xcu));
    s[4] = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[6]) * _cfg_f32(s[22])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[8]) * _cfg_f32(s[22])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[22])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    sp = (sp) + (0x104u);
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
    return r0;
}

// DECOMP_FUNC(0x0014e804, 496)
// 119 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0014e804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014e804");
extern "C" u32 __h18_lift_0014e804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    s[3] = 0x0u;
    r4 = r0;
    _cfg_wr32((sp + 0x8u), s[3]);
    r0 = (sp) + (0xcu);
    s[4] = _cfg_u32((-_cfg_f32(s[1])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = 0x43800000u;
    s[2] = s[3];
    r0 = 0x47800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r3 = r2;
    lr = 0x0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { s[1] = 0x47800000u; }
    if (N != V) { goto L_0014e87c; }
L_0014e86c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0014e86c; }
L_0014e87c:;
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r0 = ((r0) & 0xFFFFu);
    r1 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r5 = ((r1) & 0xFFFFu);
    r1 = s[1];
    s[1] = r0;
    r0 = (r0) & (0xffu);
    r1 = ((r1) & 0xFFFFu);
    r6 = (r1) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r5;
    r5 = (r5) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r1;
    r1 = 0x407fc0u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    r5 = (r1) + ((r5 << 4u));
    r0 = (r1) + ((r0 << 4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r1) + ((r6 << 4u));
    s[6] = _cfg_rd32((r5 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    r0 = _b + 4u;
    }
    s[7] = _cfg_rd32((r1 + 0x4u));
    { u32 _b = r0;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    s[10] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32(r5);
    r5 = (r5) + (0x8u);
    s[1] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r5;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[9])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[10])));
    { u32 _b = r1;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[3]) * _cfg_f32(s[12])));
    _cfg_wr32((r4 + 0xcu), lr);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[14])));
    _cfg_wr32((r4 + 0x1cu), lr);
    r1 = r4;
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[9] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    _cfg_wr32((r4 + 0x2cu), lr);
    _cfg_wr32((r4 + 0x30u), lr);
    s[1] = s[3];
    _cfg_wr32((r4 + 0x34u), lr);
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x38u), lr);
    _cfg_wr32(r4, s[7]);
    _cfg_wr32((r4 + 0x10u), s[10]);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = s[9];
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x4u), s[3]);
    _cfg_wr32((r4 + 0x18u), s[4]);
    _cfg_wr32((r4 + 0x8u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[2]);
    r3 = (r4) + (0x24u);
    r2 = sp;
    r0 = r1;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r0 = __h18_call_002a37a4(r0, r1, r2, r3);
    r2 = r4;
    r1 = (sp) + (0xcu);
    r0 = r2;
    r0 = __h18_call_002a3788(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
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

namespace func_20d7b8 {
// *(0x00447E10) is the VM object pointer; 0x0049F91C is the shared instance
// block whose byte +0x22 selects the "instance active" path.
constexpr u32 kSlotTablePointer = 0x00447E10u;
constexpr u32 kInstance = 0x0049F91Cu;
constexpr u32 kInstanceActiveOffset = 0x22u;
constexpr u16 kActiveMode = 0x16u;
constexpr u32 kHiddenFlag = 2u;

// slot+0x20 -> node, node+8 -> sub-node. Re-evaluated at every use so that a
// helper call which rewrites either pointer is observed by the next access.
inline u8* sub_of(u8* slot) {
    u8* const node = *reinterpret_cast<u8**>(slot + 0x20);
    return *reinterpret_cast<u8**>(node + 8);
}

inline func_275ca0::ModelBackend* backend_of(u8* slot) {
    return reinterpret_cast<func_275ca0::ModelBackend*>(sub_of(slot));
}
}  // namespace func_20d7b8

// Direct calls made by script_vm_func_0020d7b8. All return void.
// 0x001e2c94 takes no arguments (it only reads its own globals); the original
// arrives with r0 = 0x16 and the caller's r1, which are not part of the contract.
extern "C" void script_vm_func_001e2c94();
// ui_func_0029bdb4(backend, volume) is declared above for func_275ca0 and is
// reused here: the slot's sub-node is the same func_275ca0::ModelBackend
// object (word at +0x2C is the visual node).
// (sub, 0, vec) - copies three words from `vec` into sub->[0x2C].
extern "C" void engine_func_0028c8a8(void* sub, u32 unused, const void* vec);
// (sub, 0, x, y, z) - sets the sub-node position/scale triple.
extern "C" void engine_func_0028c880(void* sub, u32 unused, f32 x, f32 y, f32 z);
// (model, index, value) - sets the animation/pose index on the sub-node.
extern "C" void engine_func_002a5a54(void* model, s32 index, f32 value);

// DECOMP_FUNC(0x0020d7b8, 500)
//
// Per-frame update of the nine "primary" and three "secondary" script-model
// slots owned by the VM object at *(0x00447E10). Runs only while the VM mode
// word at object+0x0C is 0x16. Slot layout (44 bytes each):
//   +0x00 active byte     +0x01 pending-update byte  +0x02 direction byte
//   +0x04 transform vector (3 words)   +0x10 float   +0x14 model index word
//   +0x20 model/node pointer (node+0 = flags word, node+8 = sub pointer).
// The sub pointer's word at +0x2C points at a visual node whose byte +0x1F6 is
// the visibility flag, and the sub pointer itself has a word at +0x38.
//
// 0x0049F91C+0x22 is the shared "instance active" byte: when set, every active
// slot is made visible with volume 0.0; otherwise a slot marked pending is
// toggled according to its direction byte, then its transform, its float and
// its pose index are pushed to the sub-node before the pending flag clears.
extern "C" void script_vm_func_0020d7b8() {
    namespace slots = func_20d7b8;

    u8* const* const slot_table =
        reinterpret_cast<u8* const*>(slots::kSlotTablePointer);
    const u8* const instance = reinterpret_cast<const u8*>(slots::kInstance);
    u8* const base = *slot_table;

    if (*reinterpret_cast<const u16*>(base + 0x0C) != slots::kActiveMode) {
        return;
    }

    script_vm_func_001e2c94();

    for (s32 group = 0; group < 2; ++group) {
        const s32 slot_count = (group == 0) ? 9 : 3;
        const u32 slot_offset = (group == 0) ? 0x1114u : 0x12A0u;
        for (s32 i = 0; i < slot_count; ++i) {
            // The original recomputes the table pointer and the 44-byte stride
            // on every iteration (base + i*44 + offset).
            u8* const slot = *slot_table + static_cast<u32>(i) * 44u + slot_offset;

            if (slot[0] == 0u) {
                continue;
            }

            if (instance[slots::kInstanceActiveOffset] != 0u) {
                u32* const node = *reinterpret_cast<u32* const*>(slot + 0x20);
                if ((*node & slots::kHiddenFlag) == 0u) {
                    *node |= slots::kHiddenFlag;
                    u8* const sub = *reinterpret_cast<u8**>(node + 2);
                    (*reinterpret_cast<u8**>(sub + 0x2C))[0x1F6] = 0u;
                    ui_func_0029bdb4(slots::backend_of(slot), 0.0f);
                }
                slot[1] = 1u;
                continue;
            }

            if (slot[1] == 0u) {
                continue;
            }

            u32* const node = *reinterpret_cast<u32* const*>(slot + 0x20);
            const u32 flags = *node;
            if (slot[2] != 0u) {
                if ((flags & slots::kHiddenFlag) != 0u) {
                    *node = flags & ~slots::kHiddenFlag;
                    u8* const sub = *reinterpret_cast<u8**>(node + 2);
                    (*reinterpret_cast<u8**>(sub + 0x2C))[0x1F6] = 1u;
                    ui_func_0029bdb4(slots::backend_of(slot), 1.0f);
                }
            } else if ((flags & slots::kHiddenFlag) == 0u) {
                *node = flags | slots::kHiddenFlag;
                u8* const sub = *reinterpret_cast<u8**>(node + 2);
                (*reinterpret_cast<u8**>(sub + 0x2C))[0x1F6] = 0u;
                ui_func_0029bdb4(slots::backend_of(slot), 0.0f);
            }

            // The node pointer is re-read from the slot before every call: the
            // helper calls are unconstrained and may rewrite it.
            engine_func_0028c8a8(slots::sub_of(slot), 0u, slot + 4);
            engine_func_0028c880(slots::sub_of(slot), 0u, 0.0f,
                                 *reinterpret_cast<const f32*>(slot + 0x10),
                                 0.0f);
            if (*reinterpret_cast<const u32*>(slots::sub_of(slot) + 0x38) !=
                *reinterpret_cast<const u32*>(slot + 0x14)) {
                engine_func_002a5a54(
                    slots::sub_of(slot),
                    static_cast<s32>(
                        *reinterpret_cast<const u32*>(slot + 0x14)),
                    0.0f);
            }
            slot[1] = 0u;
        }
    }
}

namespace func_292c7c {
// Word at 0x00407FC0 is the base of a 256-entry table, four 32-bit floats per
// entry (16 bytes). The original loads each entry's f0/f1 and f2/f3 as two
// 8-byte vectors and interpolates f0/f1 by the fractional part of the index.
constexpr u32 kTableAddress = 0x00407FC0u;
// Constant 0x47800000 in the literal pool: 65536.0f. It is both the reduction
// period and (as a bit pattern) the integer loop bound.
constexpr f32 kPeriod = 65536.0f;
constexpr s32 kPeriodBits = 0x47800000;

struct TableEntry {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
};

inline u32 bits_of(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// vabs.f32 followed by repeated vsub.f32 of 65536.0 while the absolute value's
// bit pattern is at least 0x47800000 when compared as a signed word. For the
// finite non-negative inputs the absolute value can produce, the signed and
// unsigned comparisons agree. The original loops forever on +infinity/NaN, so
// those inputs are outside the recovered domain.
inline f32 abs_reduced(f32 value) {
    f32 reduced = __builtin_fabsf(value);
    while (static_cast<s32>(bits_of(reduced)) >= kPeriodBits) {
        reduced -= kPeriod;
    }
    return reduced;
}

// vmla.f32 f0 + fraction * f2 (multiply-accumulate on the target VFP).
inline f32 lerp(f32 base, f32 fraction, f32 delta) {
    return base + fraction * delta;
}
}  // namespace func_292c7c

// DECOMP_FUNC(0x00292c7c, 500)
//
// Builds a 3x3 row-major matrix (three 4-word rows) in the buffer at r0 from
// three signed angles in s0/s1/s2. Each angle is taken absolute, reduced modulo
// 65536.0f by repeated subtraction, split into an 8-bit table index and a
// fractional part, and interpolated through the four-float table at 0x00407FC0.
// The original sign of each angle negates its own interpolated pair before the
// final matrix products. When r1 is non-zero the three padding words at
// +0x0C, +0x1C and +0x2C are zeroed; otherwise they are left untouched.
extern "C" void battle_func_00292c7c(void* matrix, u32 clear_padding, f32 angle0,
                                    f32 angle1, f32 angle2) {
    using namespace func_292c7c;

    f32 const x = abs_reduced(angle0);
    f32 const y = abs_reduced(angle1);
    f32 const z = abs_reduced(angle2);

    // vcmpe.f32 sN, #0.0 before vabs; the sign flags are consumed after the
    // absolute value is taken. NaN compares false here, like the original.
    bool const negative_x = angle0 < 0.0f;
    bool const negative_y = angle1 < 0.0f;
    bool const negative_z = angle2 < 0.0f;

    // vcvt.u32.f32 truncates; uxth keeps the low 16 bits for the fraction and
    // the low 8 bits select the table entry.
    u32 const int_x = static_cast<u32>(x);
    u32 const int_y = static_cast<u32>(y);
    u32 const int_z = static_cast<u32>(z);
    u8 const index_x = static_cast<u8>(int_x);
    u8 const index_y = static_cast<u8>(int_y);
    u8 const index_z = static_cast<u8>(int_z);
    f32 const frac_x = x - static_cast<f32>(int_x & 0xFFFFu);
    f32 const frac_y = y - static_cast<f32>(int_y & 0xFFFFu);
    f32 const frac_z = z - static_cast<f32>(int_z & 0xFFFFu);

    TableEntry const* const table =
        reinterpret_cast<TableEntry const*>(kTableAddress);
    TableEntry const& ex = table[index_x];
    TableEntry const& ey = table[index_y];
    TableEntry const& ez = table[index_z];

    f32 a = lerp(ex.f0, frac_x, ex.f2);
    f32 b = lerp(ex.f1, frac_x, ex.f3);
    f32 c = lerp(ey.f0, frac_y, ey.f2);
    f32 d = lerp(ey.f1, frac_y, ey.f3);
    f32 e = lerp(ez.f0, frac_z, ez.f2);
    f32 f = lerp(ez.f1, frac_z, ez.f3);

    // vnegne.f32: each pair is negated by its own angle's original sign.
    if (negative_x) {
        a = -a;
    }
    if (negative_y) {
        c = -c;
    }
    if (negative_z) {
        e = -e;
    }

    f32* const out = static_cast<f32*>(matrix);

    // Products the original forms as standalone vmul.f32 before the
    // multiply-accumulate stage (each stays rounded separately).
    f32 const af = a * f;
    f32 const bf = b * f;
    f32 const fd = f * d;
    f32 const be = b * e;
    f32 const ae = a * e;
    f32 const ed = e * d;
    f32 const ad = a * d;
    f32 const bd = b * d;

    out[8] = -c;                // +0x20
    out[0] = fd;                // +0x00
    // VNMLS Sd, Sn, Sm computes Sn*Sm - Sd (negated multiply-subtract).
    out[1] = af * c - be;       // +0x04  vnmls
    out[6] = be * c - af;       // +0x18  vnmls
    out[2] = ae + bf * c;       // +0x08  vmla
    out[5] = bf + ae * c;       // +0x14  vmla
    out[4] = ed;                // +0x10
    out[9] = ad;                // +0x24
    out[10] = bd;               // +0x28

    if (clear_padding != 0u) {
        out[3] = 0.0f;   // +0x0C
        out[7] = 0.0f;   // +0x1C
        out[11] = 0.0f;  // +0x2C
    }
}

// DECOMP_FUNC(0x0036eaf4, 500)
// 121 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0036eaf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036eaf4");
extern "C" u32 __h18_lift_0036eaf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1; _cfg_logic_f(r7, N, Z);
    r8 = r0;
    r11 = 0x0u;
    if (Z) { r0 = 0x471c40u; }
    r4 = 0x0u;
    if (Z) { r7 = _cfg_rd32(r0); }
    r0 = _cfg_rd32(r8);
    _cfg_wr32((r0 + 0x14u), r7);
    r0 = _cfg_rd32(r8);
    { u32 _a = r0; u32 _wb = (r0 + 0xcu); r9 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    if (Z) { r6 = r11; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0036ecd0; }
L_0036eb3c:;
    r0 = _cfg_rd32(r8);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    if (Z) { r5 = r11; }
    r0 = r5;
    _cfg_wr32((r6 + (r4 << 2u)), r5);
    r0 = 0x70u;
    r10 = r0;
    r0 = _cfg_rd32(r7);
    r2 = 0x4u;
    r1 = r10;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r5) + (0x18u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x24u), r11); }
    if (!Z) { goto L_0036ecc4; }
    r0 = _cfg_rd32((r5 + 0x14u));
    r3 = 0x2010000u;
    r1 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2010000u; }
    r10 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r6 + (r4 << 2u)));
    r0 = (r0 >> 16u);
    r0 = (r0 << 16u);
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    r12 = (r0) - (r3);
    if (Z) { goto L_0036ebf4; }
    if (N == V) { goto L_0036ebe4; }
    r0 = (r0) + (0xff000000u);
    r0 = _cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (!Z) { goto L_0036ecc4; }
    goto L_0036ec68;
L_0036ebe4:;
    (void)_cfg_sub_f(r12, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x20000u, N, Z, C, V); }
    if (Z) { goto L_0036ec18; }
    goto L_0036ecc4;
L_0036ebf4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r5) + (0xcu);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    r1 = r10;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0036ecc4;
L_0036ec18:;
    r12 = 0x44e330u;
    r0 = (r0) & (0x30000u);
    _cfg_wr32(sp, r0);
    r1 = 0x102u;
    r12 = _cfg_rd32(r12);
    r3 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    r2 = r10;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((sp + 0x4u));
    if (Z) { r0 = r11; }
    r0 = __h18_call_002a69b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(sp);
    goto L_0036ecc0;
L_0036ec68:;
    r12 = 0x44e330u;
    r1 = 0x102u;
    r3 = r10;
    r0 = 0x10000u;
    r12 = _cfg_rd32(r12);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r5 + 0xcu));
    r3 = r0;
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r11; }
    r2 = r10;
    r0 = r3;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = r10;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = 0x10000u;
L_0036ecc0:;
    _cfg_wr32((r5 + 0x24u), r0);
L_0036ecc4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (!C) { goto L_0036eb3c; }
L_0036ecd0:;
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

// DECOMP_FUNC(0x003a0080, 500)
// 113 ARM instructions through unconditional pop; 48 trailing data bytes.
extern "C" u32 __h18_lift_003a0080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0080");
extern "C" u32 __h18_lift_003a0080(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x10u), r0);
    _cfg_wr8((r4 + 0x11u), r0);
    r7 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r4 + 0x12u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r4 + 0x14u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r6 = r0;
    if (!Z) { _cfg_wr8((r4 + 0x10u), r1); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x11u), r1); }
    r0 = _cfg_rd16s((r4 + 0x12u));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a00e4; }
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003a016c; }
    goto L_003a00f8;
L_003a00e4:;
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a0104; }
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_003a0104; }
L_003a00f8:;
    r0 = (r0) + (0x1u);
L_003a00fc:;
    _cfg_wr32(r4, r0);
    goto L_003a0210;
L_003a0104:;
    r0 = _cfg_rd16s((r4 + 0x14u));
    r0 = __h18_call_002af894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0138; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003a0130; }
L_003a0128:;
    r0 = _cfg_rd32((r4 + 0x4u));
    goto L_003a00fc;
L_003a0130:;
    r0 = (r0) - (0x1u);
    goto L_003a00fc;
L_003a0138:;
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a014c; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a0130; }
L_003a014c:;
    r0 = 0x0u;
    r0 = __h18_call_003c2cac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0174; }
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003a0174; }
L_003a016c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    goto L_003a00fc;
L_003a0174:;
    r0 = 0x0u;
    r0 = __h18_call_003c2d6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0198; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003a0128; }
L_003a0198:;
    r0 = 0x0u;
    r0 = __h18_call_003c2d3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a01b8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xau);
    _cfg_wr32(r4, r0);
L_003a01b8:;
    r0 = 0x0u;
    r0 = __h18_call_003c2d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a01d8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) - (0xau);
    _cfg_wr32(r4, r0);
L_003a01d8:;
    r0 = 0x0u;
    r0 = __h18_call_003c2c7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a01f8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r4, r0);
L_003a01f8:;
    r0 = 0x0u;
    r0 = __h18_call_003c2cdc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z) { r0 = (r0) - (0x1u); }
    if (!Z) { goto L_003a00fc; }
L_003a0210:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = r1; }
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32(r4, r0);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_003a0240; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00233598(r0, r1, r2, r3);
L_003a0240:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r2 = _cfg_rd16((r0 + 0x2u));
    r3 = _cfg_rd16((r1 + 0x2u));
    r2 = (r2) & (0x1u);
    r3 = (r3) & (0x1u);
    _cfg_logic_f((r2) & (r3), N, Z);
    if (!Z) { return __h18_call_003a0274(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { return r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { return r0; }
    return r0;
}
