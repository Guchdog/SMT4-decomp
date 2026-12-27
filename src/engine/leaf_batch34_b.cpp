#include <stdarg.h>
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

extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0015e2c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e2c8"); // 0x0015e2c8
extern "C" u32 __h18_call_0022e638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e638"); // 0x0022e638


extern "C" u32 __h18_call_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ff0"); // 0x00254ff0
extern "C" u32 __h18_call_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00259d88"); // 0x00259d88


extern "C" u32 __h18_call_00151d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151d60"); // 0x00151d60
extern "C" u32 __h18_call_0024fab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonTrack_func_0024fab8"); // 0x0024fab8
extern "C" u32 __h18_call_0024fd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024fd10"); // 0x0024fd10
extern "C" u32 __h18_call_00269404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBehavior_func_00269404"); // 0x00269404
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_00288948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288948"); // 0x00288948
extern "C" u32 __h18_call_0029bc1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bc1c"); // 0x0029bc1c
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604


extern "C" u32 __h18_call_00127ed0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00127ed0"); // 0x00127ed0
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbcdc"); // 0x002bbcdc
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00356b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356b04"); // 0x00356b04


extern "C" u32 __h18_call_001f6704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f6704"); // 0x001f6704
extern "C" u32 __h18_call_00249588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effTLP_func_00249588"); // 0x00249588
extern "C" u32 __h18_call_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ff0"); // 0x00254ff0
extern "C" u32 __h18_call_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025733c"); // 0x0025733c
extern "C" u32 __h18_call_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00259d88"); // 0x00259d88
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8


extern "C" u32 __h18_call_0014bef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bef8"); // 0x0014bef8
extern "C" u32 __h18_call_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f10"); // 0x00237f10
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44



extern "C" u32 __h18_call_001284e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_001284e0"); // 0x001284e0
extern "C" u32 __h18_call_00138fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138fc0"); // 0x00138fc0
extern "C" u32 __h18_call_0014d4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d4c0"); // 0x0014d4c0
extern "C" u32 __h18_call_00155540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155540"); // 0x00155540
extern "C" u32 __h18_call_0019d8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019d8d0"); // 0x0019d8d0
extern "C" u32 __h18_call_001a7cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a7cac"); // 0x001a7cac
extern "C" u32 __h18_call_001ab894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ab894"); // 0x001ab894
extern "C" u32 __h18_call_001e18c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e18c4"); // 0x001e18c4
extern "C" u32 __h18_call_001f6204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f6204"); // 0x001f6204
extern "C" u32 __h18_call_0021a278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021a278"); // 0x0021a278
extern "C" u32 __h18_call_002277fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002277fc"); // 0x002277fc
extern "C" u32 __h18_call_00228060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00228060"); // 0x00228060
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_002359e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002359e4"); // 0x002359e4
extern "C" u32 __h18_call_00246874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246874"); // 0x00246874
extern "C" u32 __h18_call_00246908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246908"); // 0x00246908
extern "C" u32 __h18_call_00248744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248744"); // 0x00248744
extern "C" u32 __h18_call_00249950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249950"); // 0x00249950
extern "C" u32 __h18_call_00249b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b04"); // 0x00249b04
extern "C" u32 __h18_call_00249f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249f1c"); // 0x00249f1c
extern "C" u32 __h18_call_0024ddf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024ddf8"); // 0x0024ddf8
extern "C" u32 __h18_call_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ff0"); // 0x00254ff0
extern "C" u32 __h18_call_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c"); // 0x0025779c
extern "C" u32 __h18_call_00259510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00259510"); // 0x00259510
extern "C" u32 __h18_call_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00259d88"); // 0x00259d88
extern "C" u32 __h18_call_00262bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262bcc"); // 0x00262bcc
extern "C" u32 __h18_call_002712d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002712d4"); // 0x002712d4
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002841a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002841a0"); // 0x002841a0
extern "C" u32 __h18_call_002892c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002892c0"); // 0x002892c0
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028ca7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028ca7c"); // 0x0028ca7c
extern "C" u32 __h18_call_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc"); // 0x0028cabc
extern "C" u32 __h18_call_0028cba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028cba8"); // 0x0028cba8
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_0028ef28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028ef28"); // 0x0028ef28
extern "C" u32 __h18_call_00291484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00291484"); // 0x00291484
extern "C" u32 __h18_call_00291950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291950"); // 0x00291950
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc"); // 0x0029b0fc
extern "C" u32 __h18_call_0029bb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bb8c"); // 0x0029bb8c
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a3428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3428"); // 0x002a3428
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b49a0"); // 0x002b49a0
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c4b34"); // 0x002c4b34
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002cb84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cb84c"); // 0x002cb84c
extern "C" u32 __h18_call_002d566c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d566c"); // 0x002d566c
extern "C" u32 __h18_call_002d5674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d5674"); // 0x002d5674
extern "C" u32 __h18_call_002dcaf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dcaf8"); // 0x002dcaf8
extern "C" u32 __h18_call_002e1ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1ea8"); // 0x002e1ea8
extern "C" u32 __h18_call_002ebd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ebd80"); // 0x002ebd80
extern "C" u32 __h18_call_002ee514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ee514"); // 0x002ee514
extern "C" u32 __h18_call_002fc204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002fc204"); // 0x002fc204
extern "C" u32 __h18_call_0030ac20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("BustupTex_func_0030ac20"); // 0x0030ac20
extern "C" u32 __h18_call_0032c94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032c94c"); // 0x0032c94c
extern "C" u32 __h18_call_00337b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00337b34"); // 0x00337b34
extern "C" u32 __h18_call_0037c314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c314"); // 0x0037c314
extern "C" u32 __h18_call_0039680c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039680c"); // 0x0039680c
extern "C" u32 __h18_call_00396d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396d24"); // 0x00396d24


// Batch 34 B: exact ARM encodings; complete instruction coverage and terminal returns.

// DECOMP_FUNC(0x00250fb4, 16)
extern "C" u32 __h18_lift_00250fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250fb4");
extern "C" u32 __h18_lift_00250fb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00250fc0; }
    return __h18_call_002c4360(r0, r1, r2, r3);
L_00250fc0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b2520, 16)
extern "C" u32 __h18_lift_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520");
extern "C" u32 __h18_lift_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b252c; }
    return __h18_call_002c4360(r0, r1, r2, r3);
L_002b252c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bc200, 16)
extern "C" u32 __h18_lift_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200");
extern "C" u32 __h18_lift_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002bc20c; }
    return __h18_call_002b91c4(r0, r1, r2, r3);
L_002bc20c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c6c00, 16)
extern "C" u32 __h18_lift_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00");
extern "C" u32 __h18_lift_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c6c0c; }
    return __h18_call_002c4360(r0, r1, r2, r3);
L_002c6c0c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00291950, 20)
extern "C" u32 __h18_lift_00291950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291950");
extern "C" u32 __h18_lift_00291950(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291960; }
    r0 = (r0) - (0x34u);
    return __h18_call_0028ef28(r0, r1, r2, r3);
L_00291960:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c7bc0, 20)
extern "C" u32 __h18_lift_002c7bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7bc0");
extern "C" u32 __h18_lift_002c7bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c7bd0; }
    return __h18_call_001e18c4(r0, r1, r2, r3);
L_002c7bd0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de39c, 20)
extern "C" u32 __h18_lift_002de39c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002de39c");
extern "C" u32 __h18_lift_002de39c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de3ac; }
    return __h18_call_001e18c4(r0, r1, r2, r3);
L_002de3ac:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245318, 24)
extern "C" u32 __h18_lift_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318");
extern "C" u32 __h18_lift_00245318(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x238u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024532c; }
    return __h18_call_002ac2f4(r0, r1, r2, r3);
L_0024532c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029d8e4, 24)
extern "C" u32 __h18_lift_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4");
extern "C" u32 __h18_lift_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0029d8f8; }
    return __h18_call_002fc204(r0, r1, r2, r3);
L_0029d8f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029f0f4, 24)
extern "C" u32 __h18_lift_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4");
extern "C" u32 __h18_lift_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0029f108; }
    return __h18_call_002d566c(r0, r1, r2, r3);
L_0029f108:;
    return r0;
    return r0;
}

// The targets are small existing getters inside other functions' mapped spans.
asm(".global AsdSlot_GetField20Tail\n"
    ".set AsdSlot_GetField20Tail, 0x002CB84C\n"
    ".global AsdSlot_GetField24Tail\n"
    ".set AsdSlot_GetField24Tail, 0x002D5674");
extern "C" s32 AsdSlot_GetField20Tail(void* slot);
extern "C" s32 AsdSlot_GetField24Tail(void* slot);

// DECOMP_FUNC(0x0029f248, 24)
extern "C" s32 camp_func_0029f248(void* slot) {
    const uintptr_t address = reinterpret_cast<uintptr_t>(slot);
    if (*reinterpret_cast<const u8*>(address + 0x62u) != 0) {
        return 0;
    }
    return AsdSlot_GetField20Tail(slot);
}

// DECOMP_FUNC(0x0029f260, 24)
extern "C" s32 camp_func_0029f260(void* slot) {
    const uintptr_t address = reinterpret_cast<uintptr_t>(slot);
    if (*reinterpret_cast<const u8*>(address + 0x62u) != 0) {
        return 0;
    }
    return AsdSlot_GetField24Tail(slot);
}

// DECOMP_FUNC(0x00219eac, 28)
extern "C" u32 __h18_lift_00219eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00219eac");
extern "C" u32 __h18_lift_00219eac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (0xc0u);
    r1 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219ec4; }
    return __h18_call_0019d8d0(r0, r1, r2, r3);
L_00219ec4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002335a4, 28)
extern "C" u32 __h18_lift_002335a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002335a4");
extern "C" u32 __h18_lift_002335a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002335bc; }
    r1 = 0x1u;
    r0 = (r0) + (0x10u);
    return __h18_call_0029f278(r0, r1, r2, r3);
L_002335bc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028d260, 28)
extern "C" u32 __h18_lift_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d260");
extern "C" u32 __h18_lift_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0028d278; }
    r0 = (r0) + (0x28u);
    return __h18_call_002fc204(r0, r1, r2, r3);
L_0028d278:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029eba8, 28)
extern "C" u32 __h18_lift_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8");
extern "C" u32 __h18_lift_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0029ebc0; }
    r0 = (r0) + (0x28u);
    return __h18_call_002cb84c(r0, r1, r2, r3);
L_0029ebc0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ebdc, 28)
extern "C" u32 __h18_lift_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc");
extern "C" u32 __h18_lift_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0029ebf4; }
    r0 = (r0) + (0x28u);
    return __h18_call_002d5674(r0, r1, r2, r3);
L_0029ebf4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ebf8, 28)
extern "C" u32 __h18_lift_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8");
extern "C" u32 __h18_lift_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x62u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0029ec10; }
    r0 = (r0) + (0x28u);
    return __h18_call_002d566c(r0, r1, r2, r3);
L_0029ec10:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac864, 28)
extern "C" u32 __h18_lift_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864");
extern "C" u32 __h18_lift_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002ac87c; }
    r0 = _cfg_rd32((r0 + 0x4u));
    return __h18_call_0014d4c0(r0, r1, r2, r3);
L_002ac87c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcf34, 28)
extern "C" u32 __h18_lift_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bcf34");
extern "C" u32 __h18_lift_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00127ed0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bcf4c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c5468(r0, r1, r2, r3);
L_002bcf4c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d6544, 28)
extern "C" u32 __h18_lift_002d6544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d6544");
extern "C" u32 __h18_lift_002d6544(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d655c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_002d655c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e825c, 28)
extern "C" u32 __h18_lift_002e825c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e825c");
extern "C" u32 __h18_lift_002e825c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((r0 + 0x4u), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e8274; }
    r0 = r2;
    return __h18_call_0021a278(r0, r1, r2, r3);
L_002e8274:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00225114, 32)
extern "C" u32 __h18_lift_00225114(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00225114");
extern "C" u32 __h18_lift_00225114(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x3050u;
    r2 = 0x1u;
    r1 = _cfg_rd32((r1 + r0));
    return __h18_call_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0024ddd8, 32)
extern "C" u32 __h18_lift_0024ddd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ddd8");
extern "C" u32 __h18_lift_0024ddd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0024ddf0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { return __h18_call_0024ddf8(r0, r1, r2, r3); }
L_0024ddf0:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002916b8, 32)
extern "C" u32 __h18_lift_002916b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002916b8");
extern "C" u32 __h18_lift_002916b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002916d4; }
    r1 = _cfg_rd32((r0 + 0x384u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (!Z) { _cfg_wr32(r1, r2); }
    return __h18_call_00291950(r0, r1, r2, r3);
L_002916d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002af604, 32)
extern "C" u32 __h18_lift_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604");
extern "C" u32 __h18_lift_002af604(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002af620; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_lift_002af604(r0, r1, r2, r3); }
L_002af620:;
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3a24, 32)
extern "C" u32 __h18_lift_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24");
extern "C" u32 __h18_lift_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z) { goto L_002c3a40; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    return __h18_call_00138fc0(r0, r1, r2, r3);
L_002c3a40:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026fa70, 36)
extern "C" u32 __h18_lift_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70");
extern "C" u32 __h18_lift_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026fa90; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026fa88; }
    return __h18_call_0029b0fc(r0, r1, r2, r3);
L_0026fa88:;
    /* nop */
    return __h18_call_0029bb8c(r0, r1, r2, r3);
L_0026fa90:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac360, 36)
extern "C" u32 __h18_lift_002ac360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ac360");
extern "C" u32 __h18_lift_002ac360(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac380; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c0e4c(r0, r1, r2, r3);
L_002ac380:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac394, 36)
extern "C" u32 __h18_lift_002ac394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ac394");
extern "C" u32 __h18_lift_002ac394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac3b4; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c0e9c(r0, r1, r2, r3);
L_002ac3b4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3b1c, 40)
extern "C" u32 __h18_lift_002c3b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c3b1c");
extern "C" u32 __h18_lift_002c3b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = ((r3) & 0xFFFFu);
    r0 = (r0) + (0x18u);
    r0 = __h18_call_001284e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x54u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c7288, 40)
extern "C" u32 __h18_lift_002c7288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7288");
extern "C" u32 __h18_lift_002c7288(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x24u));
    r2 = (r1) + (0xc0u);
    r1 = _cfg_rd8((r1 + 0xcfu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c72ac; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r2;
    return __h18_call_001f6704(r0, r1, r2, r3);
L_002c72ac:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de3b0, 40)
extern "C" u32 __h18_lift_002de3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002de3b0");
extern "C" u32 __h18_lift_002de3b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x48u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0025733c(r0, r1, r2, r3); }
    r0 = r5;
    r0 = __h18_call_00249588(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002072d0, 44)
extern "C" u32 __h18_lift_002072d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002072d0");
extern "C" u32 __h18_lift_002072d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002072f8; }
    r0 = _cfg_rd32((r4 + 0x34u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_002072f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219718, 44)
extern "C" u32 __h18_lift_00219718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00219718");
extern "C" u32 __h18_lift_00219718(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x50u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219740; }
    r0 = _cfg_rd32((r4 + 0x50u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_00219740:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219744, 44)
extern "C" u32 __h18_lift_00219744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00219744");
extern "C" u32 __h18_lift_00219744(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x30u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021976c; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0021976c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00234920, 44)
extern "C" u32 __h18_lift_00234920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234920");
extern "C" u32 __h18_lift_00234920(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = 0x41u;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_00234948; }
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    return __h18_call_002b49a0(r0, r1, r2, r3);
L_00234948:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287a3c, 44)
extern "C" u32 __h18_lift_00287a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a3c");
extern "C" u32 __h18_lift_00287a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { goto L_00287a64; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002ebd80(r0, r1, r2, r3);
L_00287a64:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002db898, 44)
extern "C" u32 __h18_lift_002db898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002db898");
extern "C" u32 __h18_lift_002db898(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_001ab894(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002db8c0; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_002db8c0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fe158, 44)
extern "C" u32 __h18_lift_002fe158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fe158");
extern "C" u32 __h18_lift_002fe158(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00246908(r0, r1, r2, r3); }
    r0 = __h18_call_00246874(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002fe180; }
    r0 = __h18_call_002ee514(r0, r1, r2, r3);
    r0 = 0x0u;
L_002fe180:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ed6c, 52)
extern "C" u32 __h18_lift_0027ed6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0027ed6c");
extern "C" u32 __h18_lift_0027ed6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bbcdc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_00356b04(r0, r1, r2, r3);
    r1 = 0x27ed90u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd8s((sp + 0x4u));
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c0b8, 52)
extern "C" u32 __h18_lift_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0b8");
extern "C" u32 __h18_lift_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x2000u);
    r2 = _cfg_rd32((r1 + 0x180u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028c0e8; }
    r1 = (r1) + (0x17cu);
    r2 = 0x0u;
    r3 = 0x5u;
    r0 = (r0) + (0x2000u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = r2;
    r0 = (r0) + (0xf0u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_0028c0e8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029c468, 52)
extern "C" u32 __h18_lift_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c468");
extern "C" u32 __h18_lift_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029c498; }
    r3 = r6;
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001a7cac(r0, r1, r2, r3);
L_0029c498:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ee9f8, 52)
extern "C" u32 __h18_lift_002ee9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ee9f8");
extern "C" u32 __h18_lift_002ee9f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0xe8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    r1 = 0x0u;
    r0 = __h18_call_0030ac20(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r0 = __h18_call_00249f1c(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ac10, 56)
extern "C" u32 __h18_lift_0024ac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac10");
extern "C" u32 __h18_lift_0024ac10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024ac40; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0024ac40:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ac48, 56)
extern "C" u32 __h18_lift_0024ac48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac48");
extern "C" u32 __h18_lift_0024ac48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024ac78; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0024ac78:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ac80, 56)
extern "C" u32 __h18_lift_0024ac80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ac80");
extern "C" u32 __h18_lift_0024ac80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024acb0; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0024acb0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024acb8, 56)
extern "C" u32 __h18_lift_0024acb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024acb8");
extern "C" u32 __h18_lift_0024acb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024ace8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_0024ace8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c0ec, 56)
extern "C" u32 __h18_lift_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec");
extern "C" u32 __h18_lift_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c4u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0028c11c; }
    r0 = _cfg_rd8((r4 + 0x218u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028c11c; }
    r0 = (r4) + (0x1c4u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00249b04(r0, r1, r2, r3);
L_0028c11c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c214, 56)
extern "C" u32 __h18_lift_0028c214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c214");
extern "C" u32 __h18_lift_0028c214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x2000u);
    r2 = _cfg_rd32((r1 + 0x180u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028c248; }
    r1 = (r1) + (0x17cu);
    r2 = 0x0u;
    r3 = 0x6u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (r0) + (0x2000u);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r0) + (0xf0u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_0028c248:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a0640, 56)
extern "C" u32 __h18_lift_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640");
extern "C" u32 __h18_lift_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a0674; }
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0032c94c(r0, r1, r2, r3);
L_002a0674:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb7c4, 56)
extern "C" u32 __h18_lift_002bb7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7c4");
extern "C" u32 __h18_lift_002bb7c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bb7f4; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r1);
L_002bb7f4:;
    r0 = (r4) - (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc4f4, 56)
extern "C" u32 __h18_lift_002dc4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dc4f4");
extern "C" u32 __h18_lift_002dc4f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1c4u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002dc524; }
    r0 = _cfg_rd8((r4 + 0x218u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002dc524; }
    r0 = (r4) + (0x1c4u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00249b04(r0, r1, r2, r3);
L_002dc524:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac5d8, 60)
extern "C" u32 __h18_lift_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8");
extern "C" u32 __h18_lift_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r1) + (0x13cu);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac610; }
    r0 = r4;
    r0 = __h18_call_00155540(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a3428(r0, r1, r2, r3);
L_002ac610:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb9c8, 60)
extern "C" u32 __h18_lift_002bb9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb9c8");
extern "C" u32 __h18_lift_002bb9c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bb9fc; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_002bb9fc:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020ec34, 64)
extern "C" u32 __h18_lift_0020ec34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020ec34");
extern "C" u32 __h18_lift_0020ec34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ec70; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x24u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0020ec70:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00233f0c, 64)
extern "C" u32 __h18_lift_00233f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00233f0c");
extern "C" u32 __h18_lift_00233f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r5) + (0x394u);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00233f48; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) & ~(0x300u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_00233f48:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00246e64, 64)
extern "C" u32 __h18_lift_00246e64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00246e64");
extern "C" u32 __h18_lift_00246e64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x4800u);
    r5 = (r5) + (0x1d8u);
    r4 = r1;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_00246ea0; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_00262bcc(r0, r1, r2, r3); }
    r2 = 0xau;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    _cfg_wr32(r5, r4);
L_00246ea0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcdf8, 64)
extern "C" u32 __h18_lift_002bcdf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcdf8");
extern "C" u32 __h18_lift_002bcdf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    _cfg_wr32(sp, r3);
    r1 = _cfg_rd32(r0);
    r3 = 0x0u;
    r12 = _cfg_rd32((r1 + 0x8u));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    r5 = 0x0u;
    if (!Z) { goto L_002bce34; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0014bef8(r0, r1, r2, r3); }
    r0 = r5;
L_002bce34:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3b48, 64)
extern "C" u32 __h18_lift_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48");
extern "C" u32 __h18_lift_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!C) { goto L_002c3b74; }
    r12 = (r0) & (0x3u); _cfg_logic_f(r12, N, Z);
    if (Z) { return __h18_call_002c4b34(r0, r1, r2, r3); }
    r12 = (0x4u) - (r12);
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    r1 = (r1) - (r12);
    if (N == V) { _cfg_wr16(r0, r2); r0 = (r0 + 0x2u); }
    return __h18_call_002c4b34(r0, r1, r2, r3);
L_002c3b74:;
    r12 = (((r1 << 31u)) >= 32u ? 0u : ((r12) << (((r1 << 31u)) & 31u))); _cfg_logic_f(r12, N, Z);
    if (C) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    if (C) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    if (N) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c9dac, 64)
extern "C" u32 __h18_lift_002c9dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c9dac");
extern "C" u32 __h18_lift_002c9dac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9de8; }
    r0 = _cfg_rd32((r4 + 0x84u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_002c9de8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020ea80, 68)
extern "C" u32 __h18_lift_0020ea80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020ea80");
extern "C" u32 __h18_lift_0020ea80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x24u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x20ea9cu) + (0x10u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x1u;
    sp += 4u;
    return r0;
    if (Z) { r6 = (r0) & ((r5 >> 8u)); }
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00259510(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00218aa0, 68)
extern "C" u32 __h18_lift_00218aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00218aa0");
extern "C" u32 __h18_lift_00218aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218ae0; }
    r2 = 0x1u;
    r1 = 0x27u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = (r0) + (0x2b8u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_00218ae0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a594, 68)
extern "C" u32 __h18_lift_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a594");
extern "C" u32 __h18_lift_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r0 = __h18_call_00254ff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022a5d4; }
    r3 = 0x2u;
    _cfg_wr8((r0 + 0x4u), r3);
    _cfg_wr32((r0 + 0x208u), r4);
    r0 = (r0 + 0x208u);
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00259d88(r0, r1, r2, r3);
L_0022a5d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00235a08, 68)
extern "C" u32 __h18_lift_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a08");
extern "C" u32 __h18_lift_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x90u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00235a40; }
    r0 = _cfg_rd32((r4 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235a38; }
    r1 = _cfg_rd8((r4 + 0xc9u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { r0 = __h18_call_0037c314(r0, r1, r2, r3); }
L_00235a38:;
    r0 = 0x4u;
    _cfg_wr8((r4 + 0x90u), r0);
L_00235a40:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xc5u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024745c, 68)
extern "C" u32 __h18_lift_0024745c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024745c");
extern "C" u32 __h18_lift_0024745c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = r5;
    r0 = __h18_call_0028cba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_00247490; }
    r0 = __h18_call_0028cabc(r0, r1, r2, r3);
    goto L_00247498;
L_00247490:;
    /* nop */
    r0 = __h18_call_0028ca7c(r0, r1, r2, r3);
L_00247498:;
    _cfg_wr32((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028c24c, 68)
extern "C" u32 __h18_lift_0028c24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c24c");
extern "C" u32 __h18_lift_0028c24c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028c28c; }
    r2 = 0x1u;
    r1 = 0x27u;
    r0 = r4;
    r0 = __h18_call_002983dc(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r1 = 0x9u;
    r0 = (r0) + (0x2b8u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
L_0028c28c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a2224, 68)
extern "C" u32 __h18_lift_002a2224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2224");
extern "C" u32 __h18_lift_002a2224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a2260; }
L_002a2240:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (!Z) { r0 = __h18_call_0015e2c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a2240; }
L_002a2260:;
    _cfg_wr8((r5 + 0x23u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023599c, 72)
extern "C" u32 __h18_lift_0023599c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023599c");
extern "C" u32 __h18_lift_0023599c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 23u)) >= 32u ? 31u : (_cfg_asr32(r0, 23u))); _cfg_logic_f(r2, N, Z);
    r3 = (((r0 << 8u)) >= 32u ? 0u : ((r3) << (((r0 << 8u)) & 31u)));
    if (!Z) { r3 = (r3) | (0x80000000u); }
    if (N) { goto L_002359cc; }
    r2 = _cfg_sub_f(0xbeu, r2, N, Z, C, V);
    if (!C) { return __h18_call_002359e4(r0, r1, r2, r3); }
    r1 = ((r2) >= 32u ? 0u : ((r3) >> ((r2) & 31u)));
    r12 = _cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (C) { r0 = ((r12) >= 32u ? 0u : ((r3) >> ((r12) & 31u))); }
    if (!C) { r12 = (0x20u) - (r2); }
    if (!C) { r0 = ((r12) >= 32u ? 0u : ((r3) << ((r12) & 31u))); }
    return r0;
L_002359cc:;
    r12 = (((r0 << 1u)) >= 32u ? 0u : ((r12) << (((r0 << 1u)) & 31u)));
    (void)_cfg_sub_f(r12, 0x7f000000u, N, Z, C, V);
    if (C) { return __h18_call_002359e4(r0, r1, r2, r3); }
    r0 = 0x0u;
    r1 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237c2c, 72)
extern "C" u32 __h18_lift_00237c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c2c");
extern "C" u32 __h18_lift_00237c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x8u));
    r5 = r1;
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { _cfg_wr32(r6, r0); }
    if (Z) { goto L_00237c70; }
    r0 = _cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r4);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32(r6, r4);
L_00237c70:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024df14, 72)
extern "C" void engine_func_0024df14(u32 a0, u32 a1, u32 a2, const char* fmt, ...) {
    (void)a0; (void)a1; (void)a2;
    using VsprintfFn = void (*)(char*, const char*, va_list);
    char buf[0x200];
    va_list ap;
    va_start(ap, fmt);
    // 0x00100b64 is a Thumb function; set bit 0 for interworking blx.
    reinterpret_cast<VsprintfFn>(0x00100b65u)(buf, fmt, ap);
    va_end(ap);
}

// DECOMP_FUNC(0x0024f15c, 72)
extern "C" u32 __h18_lift_0024f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024f15c");
extern "C" u32 __h18_lift_0024f15c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002a7604(r0, r1, r2, r3); }
    r4 = 0x0u;
    r7 = r4;
L_0024f17c:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f194; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x10u), r7);
L_0024f194:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0024f17c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227f04, 76)
extern "C" u32 __h18_lift_00227f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227f04");
extern "C" u32 __h18_lift_00227f04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5u; }
    if (!Z) { goto L_00227f4c; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_00228060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00227f4c; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002277fc(r0, r1, r2, r3);
L_00227f4c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a4ec, 80)
extern "C" u32 __h18_lift_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022a4ec");
extern "C" u32 __h18_lift_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r5 = r3;
    r0 = __h18_call_00254ff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022a534; }
    _cfg_wr32((r0 + 0x20cu), s[16]);
    r1 = 0x4u;
    _cfg_wr32((r0 + 0x210u), r4);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x214u), r5);
    r0 = r6;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00259d88(r0, r1, r2, r3);
L_0022a534:;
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

// DECOMP_FUNC(0x0029eb58, 80)
extern "C" u32 __h18_lift_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58");
extern "C" u32 __h18_lift_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x62u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029eba4; }
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd32((r0 + 0x24u));
    r6 = r0;
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x61u), r0); }
    r1 = r5;
    r0 = (r4) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002892c0(r0, r1, r2, r3);
L_0029eba4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029edfc, 80)
extern "C" u32 camp_func_002892c0(void* object, u32 index);

extern "C" u32 camp_func_0029edfc(void* object, u32 index) {
    auto* const bytes = static_cast<u8*>(object);
    const u8 disabled = bytes[0x62];
    if (disabled != 0) {
        return disabled;
    }

    const u32 end = *reinterpret_cast<const u32*>(bytes + 0x24);
    const u32 start = *reinterpret_cast<const u32*>(bytes + 0x20);
    if (end + start != index) {
        bytes[0x60] = 1;
    }
    return camp_func_002892c0(object, index);
}

// DECOMP_FUNC(0x0021938c, 84)
extern "C" u32 __h18_lift_0021938c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021938c");
extern "C" u32 __h18_lift_0021938c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r6 = r1;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002193dc; }
    r1 = _cfg_rd32((r4 + 0x150u));
    r0 = _cfg_rd32((r0 + 0x150u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002193dc; }
    r1 = r6;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001f6204(r0, r1, r2, r3);
L_002193dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00220e60, 84)
extern "C" u32 __h18_lift_00220e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220e60");
extern "C" u32 __h18_lift_00220e60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00288948(r0, r1, r2, r3);
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_0029bc1c(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002a7604(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220ea8; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00220ea8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022ba6c, 84)
extern "C" u32 __h18_lift_0022ba6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba6c");
extern "C" u32 __h18_lift_0022ba6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x52cu));
    r3 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022babc; }
L_0022ba7c:;
    r12 = (r0) + ((r3 << 2u));
    r12 = _cfg_rd32((r12 + 0x530u));
    r12 = _cfg_rd8((r12 + 0x20u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0022bab0; }
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    if (N == V) { goto L_0022baa4; }
    r2 = r3;
    r1 = 0x0u;
    return __h18_call_0022e638(r0, r1, r2, r3);
L_0022baa4:;
    r2 = 0x9u;
    r1 = (r3) - (0x9u);
    return __h18_call_0022e638(r0, r1, r2, r3);
L_0022bab0:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022ba7c; }
L_0022babc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025733c, 84)
extern "C" u32 __h18_lift_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025733c");
extern "C" u32 __h18_lift_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r5 + 0x1cu), r0);
    if (!Z) { goto L_0025738c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00257380; }
L_00257364:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00257364; }
L_00257380:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_0025738c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00264b14, 84)
extern "C" u32 __h18_lift_00264b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264b14");
extern "C" u32 __h18_lift_00264b14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00264b64; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = r4;
    if (!Z) { goto L_00264b58; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x78u, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), r1);
    if (N != V) { goto L_00264b58; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x2u;
    r0 = __h18_call_00396d24(r0, r1, r2, r3);
L_00264b58:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0039680c(r0, r1, r2, r3);
L_00264b64:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00271280, 84)
extern "C" u32 __h18_lift_00271280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00271280");
extern "C" u32 __h18_lift_00271280(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447e58u;
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32(r1);
    _cfg_wr8((r2 + 0xe3cu), r3);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_002712ac; }
    r3 = _cfg_rd8((r2 + 0xe0cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002712d4(r0, r1, r2, r3);
L_002712ac:;
    r12 = _cfg_rd32(r1);
    r3 = ((r2 << 3u)) - (r2);
    r2 = (r2) + (0x1u);
    r3 = (r12) + ((r3 << 3u));
    r12 = _cfg_rd8((r3 + 0xcu));
    r3 = (r3 + 0xcu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r3 + 0x2u), r0); }
    (void)_cfg_sub_f(r2, 0x40u, N, Z, C, V);
    if (N != V) { goto L_002712ac; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ec30, 84)
extern "C" u32 __h18_lift_0027ec30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027ec30");
extern "C" u32 __h18_lift_0027ec30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (Z) { goto L_0027ec80; }
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = (r0) & ~(0x20u);
    _cfg_wr32(r4, r0);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x158u);
    return __h18_call_002af854(r0, r1, r2, r3);
L_0027ec80:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00291430, 84)
extern "C" u32 __h18_lift_00291430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291430");
extern "C" u32 __h18_lift_00291430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291450; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00291468; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { return r0; }
    return __h18_call_00291484(r0, r1, r2, r3);
L_00291450:;
    s[0] = r1;
    s[1] = r2;
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    return r0;
L_00291468:;
    s[0] = r1;
    s[1] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32((-_cfg_f32(s[2])));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c41e8, 84)
extern "C" u32 __h18_lift_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8");
extern "C" u32 __h18_lift_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x4u));
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c4234; }
    r2 = _cfg_rd32(r4);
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
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
L_002c4234:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f274c, 84)
extern "C" u32 __h18_lift_002f274c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f274c");
extern "C" u32 __h18_lift_002f274c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r6 = r1;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002f279c; }
    r0 = _cfg_rd32((r0 + 0x150u));
    r1 = _cfg_rd32((r4 + 0x150u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002f279c; }
    r1 = r6;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002dcaf8(r0, r1, r2, r3);
L_002f279c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021910c, 88)
extern "C" u32 __h18_lift_0021910c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021910c");
extern "C" u32 __h18_lift_0021910c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_00219130; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_00219130:;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00219148; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_00219148:;
    r0 = _cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00219160; }
    r1 = r6;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025779c(r0, r1, r2, r3);
L_00219160:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227eac, 88)
extern "C" u32 __h18_lift_00227eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227eac");
extern "C" u32 __h18_lift_00227eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (Z) { goto L_00227ee0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r4;
    r0 = __h18_call_00337b34(r0, r1, r2, r3);
L_00227ee0:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_00227f00; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x2u;
    return __h18_call_00337b34(r0, r1, r2, r3);
L_00227f00:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a53c, 88)
extern "C" u32 __h18_lift_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_0022a53c");
extern "C" u32 __h18_lift_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r5 = r2;
    r7 = r0;
    r6 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32((sp + 0x24u));
    s[16] = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_00254ff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022a58c; }
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x208u), r5);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x210u), r6);
    _cfg_wr32((r0 + 0x214u), s[16]);
    _cfg_wr8((r0 + 0x5u), r4);
    r0 = r7;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00259d88(r0, r1, r2, r3);
L_0022a58c:;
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

// DECOMP_FUNC(0x0027eda0, 88)
extern "C" u32 __h18_lift_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0027eda0");
extern "C" u32 __h18_lift_0027eda0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027edf4; }
    r0 = _cfg_rd32((r4 + 0x41cu));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027edd8; }
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_0027edd8:;
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) & ~(0x30u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0027edf4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7d80, 88)
extern "C" u32 __h18_lift_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80");
extern "C" u32 __h18_lift_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7d9c; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C && !Z) { goto L_002a7da4; }
L_002a7d9c:;
    r0 = 0x0u;
    return r0;
L_002a7da4:;
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r3 + (r1 << 2u))); }
    if (!Z) { return r0; }
    r1 = (r1) + ((r1 << 1u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = (r2) + ((r1 << 2u));
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r1 + 0x8u));
    r0 = __h18_call_00151d60(r0, r1, r2, r3);
    r0 = (r0) + (0x8u);
    r0 = (r0) + (r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d4f88, 88)
extern "C" u32 __h18_lift_002d4f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d4f88");
extern "C" u32 __h18_lift_002d4f88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x435d30u;
    r5 = r0;
    r4 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d4fc8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d4fbc; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r7);
L_002d4fbc:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_002d4fc8:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002f26f4, 88)
extern "C" u32 __h18_lift_002f26f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f26f4");
extern "C" u32 __h18_lift_002f26f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_002f2718; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_002f2718:;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002f2730; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_002f2730:;
    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_002f2748; }
    r1 = r6;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00249950(r0, r1, r2, r3);
L_002f2748:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022ad74, 92)
extern "C" u32 __h18_lift_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ad74");
extern "C" u32 __h18_lift_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r1;
    r1 = _cfg_rd32((r0 + 0x278u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022ad90; }
    r1 = 0x1u;
    r0 = r3;
    return __h18_call_002841a0(r0, r1, r2, r3);
L_0022ad90:;
    r2 = _cfg_rd32((r0 + 0x27cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x280u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0022adb0; }
    r1 = r3;
    r0 = r2;
    return __h18_call_00248744(r0, r1, r2, r3);
L_0022adb0:;
    r1 = _cfg_rd32((r0 + 0x284u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022adcc; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r2 = 0x8u;
    r1 = r3;
    return __h18_call_002e1ea8(r0, r1, r2, r3);
L_0022adcc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022e638, 92)
extern "C" u32 __h18_lift_0022e638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e638");
extern "C" u32 __h18_lift_0022e638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    r5 = r2;
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022e668; }
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_0022e668:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0022e690; }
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
L_0022e690:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00250620, 92)
extern "C" u32 __h18_lift_00250620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250620");
extern "C" u32 __h18_lift_00250620(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = 0x0u;
    r1 = (r1 << 23u);
    r1 = (r1 >> 28u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00250664; case 1u: goto L_00250640; case 2u: goto L_00250664; case 3u: goto L_00250640; case 4u: goto L_00250674; case 5u: goto L_00250640; case 6u: goto L_0025066c; case 7u: goto L_00250664; default: break; } }
L_00250640:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00250664:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0025066c:;
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00250674:;
    r0 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b4e44, 92)
extern "C" u32 __h18_lift_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44");
extern "C" u32 __h18_lift_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x16u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4e90; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b4e8c; }
L_002b4e6c:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { r0 = __h18_call_0015a3f4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b4e6c; }
L_002b4e8c:;
    _cfg_wr8((r5 + 0x16u), r6);
L_002b4e90:;
    _cfg_wr8((r5 + 0x18u), r6);
    _cfg_wr8((r5 + 0x17u), r6);
    _cfg_wr8((r5 + 0x15u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c43f4, 92)
extern "C" u32 __h18_lift_002c43f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c43f4");
extern "C" u32 __h18_lift_002c43f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c4424; }
L_002c4408:;
    r1 = _cfg_rd16((r5 + 0x36u));
    r4 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr16((r0 + 0x36u), r1);
    r0 = __h18_lift_002c43f4(r0, r1, r2, r3);
    r0 = r4; _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_002c4408; }
L_002c4424:;
    r0 = _cfg_rd8((r5 + 0x98u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002c4430; case 1u: goto L_002c4444; case 2u: goto L_002c4444; case 3u: goto L_002c4444; default: break; } }
L_002c4430:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002c4444:;
    r0 = 0x4u;
    _cfg_wr8((r5 + 0x98u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021abe4, 96)
extern "C" u32 __h18_lift_0021abe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021abe4");
extern "C" u32 __h18_lift_0021abe4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x30u));
    r6 = _cfg_rd32((r0 + 0x24u));
    r0 = r6;
    r0 = __h18_call_0024fd10(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x30u));
    r2 = (r4) + (0xcu);
    r1 = _cfg_rd16(r0);
    r0 = r5;
    r0 = __h18_call_0024fab8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32((r5 + 0x30u));
    r4 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = ((r4) & 0xFFFFu);
    r1 = _cfg_rd32(r5);
    r2 = r6;
    r0 = __h18_call_00269404(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002736fc, 96)
extern "C" u32 __h18_lift_002736fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002736fc");
extern "C" u32 __h18_lift_002736fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027371c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_0027371c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273730; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_00273730:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273744; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00273744:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273758; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291a5c(r0, r1, r2, r3);
L_00273758:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
