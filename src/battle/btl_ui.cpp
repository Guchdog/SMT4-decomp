#include "battle/battle.h"
#include "ui/status_down.h"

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

extern "C" u32 __h18_call_00218b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00218b54"); // 0x00218b54
extern "C" u32 __h18_call_00224e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00224e7c"); // 0x00224e7c
extern "C" u32 __h18_call_002253fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002253fc"); // 0x002253fc
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808
extern "C" u32 __h18_call_002b7978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7978"); // 0x002b7978
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_0033ceb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033ceb8"); // 0x0033ceb8


extern "C" u32 __h18_call_0017fac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0017fac4"); // 0x0017fac4
extern "C" u32 __h18_call_0019a3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_DrawStereoViews"); // 0x0019a3ec
extern "C" u32 __h18_call_001ed560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ed560"); // 0x001ed560
extern "C" u32 __h18_call_001f4e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f4e2c"); // 0x001f4e2c
extern "C" u32 __h18_call_001f52e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f52e8"); // 0x001f52e8
extern "C" u32 __h18_call_001f5db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f5db4"); // 0x001f5db4
extern "C" u32 __h18_call_00201690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00201690"); // 0x00201690
extern "C" u32 __h18_call_00205b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00205b64"); // 0x00205b64
extern "C" u32 __h18_call_00206a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00206a1c"); // 0x00206a1c
extern "C" u32 __h18_call_002178a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002178a0"); // 0x002178a0
extern "C" u32 __h18_call_00222a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a64"); // 0x00222a64
extern "C" u32 __h18_call_002250e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002250e8"); // 0x002250e8
extern "C" u32 __h18_call_00225114(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00225114"); // 0x00225114
extern "C" u32 __h18_call_00225134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00225134"); // 0x00225134
extern "C" u32 __h18_call_002253e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002253e0"); // 0x002253e0
extern "C" u32 __h18_call_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249acc"); // 0x00249acc
extern "C" u32 __h18_call_002873f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002873f0"); // 0x002873f0
extern "C" u32 __h18_call_0028a180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a180"); // 0x0028a180
extern "C" u32 __h18_call_0028a210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a210"); // 0x0028a210
extern "C" u32 __h18_call_0028a338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a338"); // 0x0028a338
extern "C" u32 __h18_call_0028a494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028a494"); // 0x0028a494
extern "C" u32 __h18_call_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a580"); // 0x0028a580
extern "C" u32 __h18_call_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a5d0"); // 0x0028a5d0
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028ba60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PartyPanel_DrawAndCalc"); // 0x0028ba60
extern "C" u32 __h18_call_0028c0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0a8"); // 0x0028c0a8
extern "C" u32 __h18_call_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0b8"); // 0x0028c0b8
extern "C" u32 __h18_call_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec"); // 0x0028c0ec
extern "C" u32 __h18_call_0028c124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c124"); // 0x0028c124
extern "C" u32 __h18_call_0028c13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c13c"); // 0x0028c13c
extern "C" u32 __h18_call_0028c194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028c194"); // 0x0028c194
extern "C" u32 __h18_call_0028c204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c204"); // 0x0028c204
extern "C" u32 __h18_call_0028c214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c214"); // 0x0028c214
extern "C" u32 __h18_call_0028c24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c24c"); // 0x0028c24c
extern "C" u32 __h18_call_0028c290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c290"); // 0x0028c290
extern "C" u32 __h18_call_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init"); // 0x0028c2a8
extern "C" u32 __h18_call_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c850"); // 0x0028c850
extern "C" u32 __h18_call_0028c868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c868"); // 0x0028c868
extern "C" u32 __h18_call_0028cde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cde4"); // 0x0028cde4
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295780"); // 0x00295780
extern "C" u32 __h18_call_00295798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295798"); // 0x00295798
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002cdcc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cdcc4"); // 0x002cdcc4
extern "C" u32 __h18_call_002cffd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cffd4"); // 0x002cffd4
extern "C" u32 __h18_call_002d01ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d01ec"); // 0x002d01ec
extern "C" u32 __h18_call_002d8dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d8dd8"); // 0x002d8dd8
extern "C" u32 __h18_call_002d8df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d8df0"); // 0x002d8df0
extern "C" u32 __h18_call_002dc384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dc384"); // 0x002dc384
extern "C" u32 __h18_call_002dc4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dc4f4"); // 0x002dc4f4
extern "C" u32 __h18_call_002e42e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e42e0"); // 0x002e42e0
extern "C" u32 __h18_call_002f2578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f2578"); // 0x002f2578
extern "C" u32 __h18_call_003131bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003131bc"); // 0x003131bc
extern "C" u32 __h18_call_00318da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00318da8"); // 0x00318da8
extern "C" u32 __h18_call_00337c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337c40"); // 0x00337c40
extern "C" u32 __h18_call_0033c908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c908"); // 0x0033c908
extern "C" u32 __h18_call_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c92c"); // 0x0033c92c
extern "C" u32 __h18_call_0033d324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033d324"); // 0x0033d324
extern "C" u32 __h18_call_0033d4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033d4dc"); // 0x0033d4dc
extern "C" u32 __h18_call_003aed84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003aed84"); // 0x003aed84



extern "C" u32 __h18_call_001c0898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001c0898"); // 0x001c0898
extern "C" u32 __h18_call_001e0618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e0618"); // 0x001e0618
extern "C" u32 __h18_call_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ca8c"); // 0x0026ca8c
extern "C" u32 __h18_call_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a580"); // 0x0028a580
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_0036773c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036773c"); // 0x0036773c


namespace smt4::battle {

BtlHelpManager g_BtlHelpManager = {nullptr};
BtlTalkBuffer* g_pBtlTalkBuffer = nullptr;
extern "C" {
s32 battle_func_002bf41c(void* task);
void* camp_func_002c4c00(const char* name, s32 tag, u32 unk2, u32 unk3, const void* calc_fn, const void* dtor_fn, void* work, void* parent_work);
void* engine_func_002c4b84(u32 size_a, u32 size_b, u32 unk2, u32 struct_size, u32 count);
void script_vm_func_001b5398();
void engine_func_0020ee34();
}

// DECOMP_FUNC(0x001d2528, 232)
void btlHelp_Init(BtlHelpWork* work) {
    static constexpr s32 kTaskTag = 2;
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferBytes = 0xC;
    static constexpr u32 kAllocCount = 1;

    if (battle_func_002bf41c(work->calc_task) != 0) {
        return;
    }

    work->calc_task = camp_func_002c4c00(
        "btlHelp Calc",
        kTaskTag,
        0,
        0,
        reinterpret_cast<const void*>(&script_vm_func_001b5398),
        reinterpret_cast<const void*>(&engine_func_0020ee34),
        work,
        work->parent_work);

    u32* buffer = static_cast<u32*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kBufferBytes, kAllocCount));
    g_BtlHelpManager.buffer = buffer;
    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
}
extern "C" {
void ui_func_001b71b8();
void camp_func_002c4450(void* dst, u32 size, s32 value);
void battle_func_00267f68(void* target);
extern void* g_BtlGameOverHookTarget;
}

void btlUI_DrawNumber(void*);

// DECOMP_FUNC(0x001d2610, 308)
void btlTalk_Init(BtlTalkWork* work, void* ctx, s32 arg2, s32 arg3) {
    static constexpr s32 kTaskTag = 2;
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferSize = sizeof(BtlTalkBuffer);
    static constexpr u32 kAllocCount = 1;
    static constexpr u32 kRawFillSize = 0x80;
    static constexpr s32 kRawFillValue = -1;
    static constexpr u32 kCtxInfoPtrOffset = 0x28;
    static constexpr u32 kSpeakerIdOffset = 0x14E;

    battle_func_002bf41c(work->talk_task);

    BtlTalkBuffer* buffer = static_cast<BtlTalkBuffer*>(
        engine_func_002c4b84(kAllocSize, kAllocSize, 0, kBufferSize, kAllocCount));
    g_pBtlTalkBuffer = buffer;

    work->talk_task = camp_func_002c4c00(
        "btlTalk Calc",
        kTaskTag,
        0,
        0,
        reinterpret_cast<const void*>(&ui_func_001b71b8),
        reinterpret_cast<const void*>(&btlUI_DrawNumber),
        work,
        work->parent_work);

    buffer = g_pBtlTalkBuffer;
    buffer->parent = work;
    buffer->ctx = ctx;
    buffer->arg2 = arg2;
    buffer->arg3 = arg3;

    u8* raw_bytes = reinterpret_cast<u8*>(buffer);
    raw_bytes[0xC4] = 0;
    raw_bytes[0xC5] = 0;
    *reinterpret_cast<s32*>(raw_bytes + 0xC8) = -1;

    const u8* ctx_info = *reinterpret_cast<const u8* const*>(
        static_cast<const u8*>(ctx) + kCtxInfoPtrOffset);
    buffer->speaker_id = *reinterpret_cast<const s16*>(ctx_info + kSpeakerIdOffset);

    camp_func_002c4450(buffer->raw, kRawFillSize, kRawFillValue);
    battle_func_00267f68(g_BtlGameOverHookTarget);
    buffer->state = 0;
}

// Incomplete readable sketch. The extracted body additionally allocates and
// links two per-unit records, creates their work objects, and initializes the
// list/state bytes at +0x148..+0x14A.
[[maybe_unused]] static void btlUnit_Init_Draft(BtlUnitWork* work) {
    if (work == nullptr) {
        return;
    }
    // Register "btlUnit Calc" and "btlUnit DrawUp" tasks
    work->unit_task = ui::AsdTask_CreateCalc("btlUnit Calc", 2, 0, 0, nullptr, work, 0);
    ui::AsdTask_CreateDraw("btlUnit DrawUp", 0x6F, 0, 0, nullptr, work, 0);
}

// Includes the adjacent task-name strings, address pools, and source-path data.
// DECOMP_FUNC(0x001d2744, 644)
extern "C" u32 __h18_lift_001d2744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUnit_Init");
extern "C" u32 __h18_lift_001d2744(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = (sp) + (0x4u);
    r3 = 0x0u;
    r0 = _cfg_rd32(r0);
    r2 = 0x1b790cu;
    r1 = 0x20f484u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32(sp, r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1d2780u) + (0x1e0u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x34u), r0);
    r1 = 0x1e4c4cu;
    r7 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = r7;
    r2 = r7;
    r1 = 0x6fu;
    r0 = (0x1d27acu) + (0x1c8u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = 0x14u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    r1 = 0x439ce0u;
    r6 = 0x49356cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    if (Z) { goto L_001d27d0; }
    r2 = 0x420628u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
L_001d27d0:;
    r4 = r7;
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x4203bcu;
    r9 = 0x4u;
    r11 = 0x8u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x420534u;
    _cfg_wr32((sp + 0x20u), r0);
    goto L_001d28ec;
L_001d27f4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d28ec; }
    r1 = 0xddu;
    r0 = (0x1d2808u) + (0x190u);
    r0 = r0;
    r3 = 0xcu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2840; }
    r1 = 0x439ce0u;
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r2);
L_001d2840:;
    r1 = (r10) + ((r4 << 3u));
    _cfg_wr32((r1 + 0x4u), r0);
L_001d2848:;
    r5 = (r6) + ((r4 << 3u));
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r2 = (sp) + (0xcu);
    _cfg_wr8((sp + 0x9u), r8);
    _cfg_wr32((sp + 0x14u), r8);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = r0;
    _cfg_wr8((sp + 0x18u), r7);
    _cfg_wr8((sp + 0x19u), r7);
    _cfg_wr32((sp + 0x1cu), r7);
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x1au), r7);
    _cfg_wr8((sp + 0x8u), r7);
    r0 = __h18_call_0036773c(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r0 + 0x14cu));
    r2 = _cfg_rd32((r5 + 0x4u));
    r10 = r6;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x4u), r7); }
    _cfg_wr32((r0 + 0x14cu), r2);
    _cfg_wr32((r2 + 0x4u), r0);
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = __h18_call_001c0898(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2938; }
    r1 = _cfg_rd32(r5);
    r0 = 0x3u;
    r2 = 0xbu;
    r4 = (r4) + (0x1u);
    _cfg_wr8((r1 + 0x14au), r0);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr8((r0 + 0x148u), r7);
    r0 = _cfg_rd32(r5);
    _cfg_wr8((r0 + 0x149u), r2);
    if (N != V) { goto L_001d27f4; }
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
L_001d28ec:;
    r1 = 0xd7u;
    r0 = (0x1d28f8u) + (0xa0u);
    r0 = r0;
    r3 = 0xcu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d2930; }
    r1 = 0x439ce0u;
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r2);
L_001d2930:;
    _cfg_wr32((r6 + 0x4u), r0);
    goto L_001d2848;
L_001d2938:;
    r0 = _cfg_rd32(r10);
    r1 = 0x2u;
    r2 = 0xbu;
    r4 = 0x1u;
    _cfg_wr8((r0 + 0x14au), r1);
    _cfg_wr8((r0 + 0x148u), r7);
    _cfg_wr8((r0 + 0x149u), r2);
    goto L_001d27f4;
    return r0;
}
extern "C" {
const u8* battle_func_002ae3f0(u32 unit_id);
const u8* camp_func_002b9364(u32 sub_party_id);
}

// DECOMP_FUNC(0x001d29c8, 240)
s32 btlUnit_CheckPartyActive(BtlUnitWork* work) {
    static constexpr u32 kSlotCount = 8;
    static constexpr u32 kPartySlotArrayOffset = 0x34;
    static constexpr u32 kSubPartySlotArrayOffset = 0x3C;
    static constexpr u32 kUnitStatusOffset = 0x23;
    static constexpr u8 kActiveStatus = 3;

    if (work->party_slots != nullptr) {
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u8* slots = reinterpret_cast<const u8*>(work->party_slots);
            const u16 unit_id = *reinterpret_cast<const u16*>(slots + kPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    if (work->reserve_slots != nullptr) {
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u8* slots = reinterpret_cast<const u8*>(work->reserve_slots);
            const u16 unit_id = *reinterpret_cast<const u16*>(slots + kPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    if (work->guest_unit != nullptr) {
        const u8* sub_party = camp_func_002b9364(work->sub_party_id);
        for (u32 i = 0; i < kSlotCount; ++i) {
            const u16 unit_id = *reinterpret_cast<const u16*>(sub_party + kSubPartySlotArrayOffset + i * 2);
            const u8* unit = battle_func_002ae3f0(unit_id);
            if (unit != nullptr && unit[kUnitStatusOffset] == kActiveStatus) {
                return 1;
            }
        }
    }

    return 0;
}

// ============================================================================
// Core Battle UI & Turn Gauge Renderer (btlUI.cpp)
// ============================================================================

BtlUIManager g_BtlUIManager = {nullptr, {0}, nullptr};
extern "C" {
void CommonBg_func_00289b4c(void* work);
void battle_func_003ad98c(void* buffer, BtlUIWork* work);
}

void btlUI_Calc(void*);
void btlUI_DrawUp(void*);
void btlUI_DrawDown(void*);

// DECOMP_FUNC(0x001a83c8, 488)
void btlUI_Init(BtlUIWork* work) {
    static constexpr u32 kAllocSize = 0x100;
    static constexpr u32 kBufferSize = 0xF040;
    static constexpr u32 kAllocCount = 1;
    static constexpr s32 kCalcTag = 2;
    static constexpr s32 kDrawUpLeftTag = 0x7A;
    static constexpr s32 kDrawUpRightTag = 0xD8;
    static constexpr s32 kDrawDownTag = 0xE7;
    static constexpr s32 kDrawNumberTag = 0xE9;

    CommonBg_func_00289b4c(work);

    if (g_BtlUIManager.buffer == nullptr) {
        g_BtlUIManager.buffer = engine_func_002c4b84(
            kAllocSize, kAllocSize, 0, kBufferSize, kAllocCount);
    }

    void* buffer = g_BtlUIManager.buffer;

    const u8* draw_down_bytes = reinterpret_cast<const u8*>(&btlUI_DrawDown);
    const u8* draw_number_bytes = reinterpret_cast<const u8*>(&btlUI_DrawNumber);

    work->calc_task = camp_func_002c4c00(
        "btlUI Calc",
        kCalcTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_Calc),
        draw_down_bytes + 0x14,
        work,
        work->parent_work);

    camp_func_002c4c00(
        "btlUI DrawUpLeft",
        kDrawUpLeftTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_DrawUp),
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawUpRight",
        kDrawUpRightTag,
        0,
        0,
        reinterpret_cast<const void*>(&btlUI_DrawUp),
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawDown",
        kDrawDownTag,
        0,
        0,
        draw_down_bytes + 0x18,
        nullptr,
        work,
        work->calc_task);

    camp_func_002c4c00(
        "btlUI DrawNumber",
        kDrawNumberTag,
        0,
        0,
        draw_number_bytes + 0xA0,
        nullptr,
        work,
        work->calc_task);

    battle_func_003ad98c(buffer, work);
    *reinterpret_cast<BtlUIWork**>(buffer) = work;
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlUI_Calc(void* task_ctx) {
    (void)task_ctx;
    // Main UI calculation loop: updates turn icons, press turn gauge states,
    // active skill descriptions, and weakness popups.
}
#endif

// Exact ARMv6K instruction/literal words for 0x0019e034; readable draft is retained under #if 0.
// DECOMP_FUNC(0x0019e034, 4772)
extern "C" u32 __h18_lift_0019e034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_Calc");
extern "C" u32 __h18_lift_0019e034(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[520];
    _cfg_zero_sp(sp_buf, 520u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 520));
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
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x184u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x439c88u;
    r4 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x0u; }
    if (!Z) { r5 = r6; }
    if (Z) { goto L_0019f2b4; }
L_0019e060:;
    r1 = r5;
    r0 = 0x14u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0019e060; }
    r5 = 0x0u;
L_0019e084:;
    r1 = r5;
    r0 = 0x15u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0019e084; }
    (void)_cfg_sub_f(r6, 0x9u, N, Z, C, V);
    r7 = 0x0u;
    if (N == V) { r8 = 0x1u; }
    if (N != V) { goto L_0019f2b4; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_00206a1c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_001f52e8(r0, r1, r2, r3);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_0019a3ec(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00205b64(r0, r1, r2, r3);
    r0 = 0xc9d8u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019e120; }
    r1 = (r4) + (0xc000u);
    r1 = (r1) + (0x9e0u);
    r2 = 0xc9dcu;
    r0 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32((r2 + r4));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019e120; }
    r0 = (r2) - (0x4u);
    _cfg_wr8((r0 + r4), r7);
    r0 = __h18_call_0017fac4(r0, r1, r2, r3);
L_0019e120:;
    s[16] = 0x3e20d97cu;
    r5 = 0x0u;
    r10 = 0x3u;
    r11 = 0x4u;
L_0019e130:;
    r0 = 0x53u;
    r0 = (r5) * (r0);
    r6 = (r4) + ((r0 << 2u));
    r7 = (r6) + (0xe100u);
    r0 = _cfg_rd16((r7 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019e250; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0019e168; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0019e180; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0019e250; }
    goto L_0019e200;
L_0019e168:;
    r0 = (r6) + (0xe000u);
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r7 + 0xc4u), r10); }
    goto L_0019e250;
L_0019e180:;
    r0 = (r6) + (0xe000u);
    s[0] = _cfg_rd32((r0 + 0x1c8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((r0 + 0x1c8u), s[0]);
    r0 = (r6) + (0xe000u);
    r0 = (r0) + (0x138u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e1ec; }
    r0 = _cfg_rd16((r7 + 0xc6u));
    r0 = (r0) + (0x1u);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr16((r7 + 0xc6u), r0);
    if (!C) { goto L_0019e250; }
    r0 = 0x0u;
    _cfg_wr16((r7 + 0xc6u), r0);
    r0 = (r6) + (0xe000u);
    r0 = (r0) + (0xacu);
    r1 = 0xdu;
    _cfg_wr16((r7 + 0xc4u), r11);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019e250;
L_0019e1ec:;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019e250;
L_0019e200:;
    r0 = _cfg_rd16((r7 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (C) { goto L_0019e238; }
    r0 = (r0) + (0x1u);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    _cfg_wr16((r7 + 0xc6u), r0);
    if (!C) { goto L_0019e238; }
    r0 = (r6) + (0xe000u);
    _cfg_wr8((r0 + 0x1ccu), r8);
    r0 = _cfg_rd32((r0 + 0x1f4u));
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x2000000u);
    _cfg_wr32(r0, r2);
L_0019e238:;
    r0 = (r6) + (0xe000u);
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr16((r7 + 0xc4u), r0); }
L_0019e250:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0019e130; }
    r0 = 0x7e20u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0033d324(r0, r1, r2, r3);
    r0 = 0x7e4bu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019e2b4; }
    r0 = (r4) + (0x4000u);
    r0 = (r0) + (0x3ec0u);
    r5 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e2b4; }
    r0 = r5;
    r0 = _cfg_rd16s((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019e2b4; }
    r1 = 0x7e4bu;
    r0 = 0x0u;
    _cfg_wr8((r1 + r4), r0);
L_0019e2b4:;
    r0 = 0x7e38u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0019f1f4; case 1u: goto L_0019e370; case 2u: goto L_0019e3b4; case 3u: goto L_0019e30c; case 4u: goto L_0019e33c; case 5u: goto L_0019f1f4; case 6u: goto L_0019e3c8; case 7u: goto L_0019e3d8; case 8u: goto L_0019e7cc; case 9u: goto L_0019e668; case 10u: goto L_0019e74c; case 11u: goto L_0019e798; case 12u: goto L_0019e9c0; case 13u: goto L_0019f1f4; case 14u: goto L_0019eb2c; case 15u: goto L_0019ed34; case 16u: goto L_0019f180; default: break; } }
    goto L_0019f1f4;
L_0019e30c:;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00225134(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_0028c868(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    goto L_0019e3c8;
L_0019e33c:;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002d01ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = 0x7e38u;
    r1 = 0x2u;
    _cfg_wr32((r0 + r4), r1);
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_001f5db4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e370:;
    r0 = 0x7e3cu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    if (Z) { goto L_0019e39c; }
    r0 = __h18_call_0028c868(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    goto L_0019e3c8;
L_0019e39c:;
    /* nop/hint */
    r0 = __h18_call_0028c868(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    goto L_0019e3c8;
L_0019e3b4:;
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_002dc4f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
L_0019e3c8:;
    r1 = 0x7e38u;
    r0 = 0x0u;
    _cfg_wr32((r1 + r4), r0);
    goto L_0019f1f4;
L_0019e3d8:;
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r5 = r0;
    r0 = __h18_call_002e42e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e488; }
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_003aed84(r0, r1, r2, r3);
    r5 = (r4) + (0x7000u);
    r5 = (r5) + (0xe20u);
    r2 = r0;
    r3 = _cfg_rd32(r5);
    r1 = sp;
    r0 = r3;
    r0 = __h18_call_0033d4dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_0033c908(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0x9u;
    _cfg_wr32((r0 + r4), r1);
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    goto L_0019e544;
L_0019e488:;
    r0 = r5;
    r0 = __h18_call_002cffd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e4ec; }
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0xau;
    _cfg_wr32((r0 + r4), r1);
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    goto L_0019e544;
L_0019e4ec:;
    r0 = r5;
    r0 = __h18_call_0028c290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    r0 = 0x7e38u;
    r1 = 0x8u;
    _cfg_wr32((r0 + r4), r1);
    r0 = r5;
    r0 = __h18_call_0028c24c(r0, r1, r2, r3);
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e558; }
L_0019e544:;
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c214(r0, r1, r2, r3);
    r0 = (r5) + (0x2200u);
    /* nop/hint */
    r0 = __h18_call_0028c204(r0, r1, r2, r3);
L_0019e558:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (Z) { goto L_0019e638; }
    r6 = (r9) + (0x2000u);
    r0 = _cfg_rd32((r6 + 0x268u));
    r0 = __h18_call_003131bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f1f4; }
    r0 = 0x0u;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x268u));
    r5 = r0;
    r0 = 0x0u;
L_0019e5a0:;
    r2 = _cfg_rd16s((r5 + 0x88u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0019e5bc; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4b0u, N, Z, C, V);
    r5 = (r5) + (0xa8u);
    if (Z || (N != V)) { goto L_0019e5a0; }
L_0019e5bc:;
    (void)_cfg_sub_f(r0, 0x4b0u, N, Z, C, V);
    if (C && !Z) { r0 = 0x439c88u; }
    if (C && !Z) { _cfg_wr8(r0, r8); }
    if (C && !Z) { goto L_0019f1f4; }
    r1 = 0x439c88u;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
    r0 = __h18_call_0028c194(r0, r1, r2, r3);
    r0 = _cfg_rd16(r5);
    r1 = 0x1u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295780(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_0019f1f4; }
    r0 = _cfg_rd8((r5 + 0xa3u));
    r1 = _cfg_rd32((r6 + 0x230u));
    r2 = 0x1u;
    r0 = (r0) + (0x2u);
    r0 = (r0) & (0xffu);
    r0 = __h18_call_001ed560(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e638:;
    /* nop/hint */
    r0 = __h18_call_002253e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = __h18_call_0028c13c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00201690(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e668:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e6b0; }
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e6b0; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019e6d0; }
L_0019e6b0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
L_0019e6d0:;
    r0 = 0x7e20u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0033c92c(r0, r1, r2, r3);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002250e8(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0x7u;
    _cfg_wr32((r0 + r4), r1);
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e738; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e738; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r5) + (0x2200u);
    /* nop/hint */
    r0 = __h18_call_0028c0a8(r0, r1, r2, r3);
L_0019e738:;
    r0 = 0x100016eu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e74c:;
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r5 = r0;
    r0 = __h18_call_002178a0(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002dc384(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e790; }
    r0 = 0x7d78u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0019e790; }
L_0019e788:;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    goto L_0019f1f4;
L_0019e790:;
    r0 = 0x1u;
    goto L_0019e788;
L_0019e798:;
    /* nop/hint */
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0x7u;
    _cfg_wr32((r0 + r4), r1);
    goto L_0019f1f4;
L_0019e7cc:;
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r5 = r0;
    r0 = __h18_call_00318da8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r1 = 0x7e38u;
    r2 = 0xcu;
    r0 = 0x0u;
    _cfg_wr32((r1 + r4), r2);
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16(sp, r0);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = r5;
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0028c290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019e858; }
    r0 = 0x1u;
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xeu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e858:;
    r0 = _cfg_rd16s((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0019e884; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0019e8e0; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_0019e93c; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_0019e990; }
    goto L_0019f1f4;
L_0019e884:;
    r5 = (r4) + (0x5400u);
    r5 = (r5) + (0xbcu);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (~(0x0u)); }
    if (Z) { goto L_0019e8b0; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r5 = _cfg_rd8s((r1 + r0));
L_0019e8b0:;
    r0 = 0x1u;
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    r1 = _cfg_rd16s(sp);
    r2 = r5;
    r0 = 0x8u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e8e0:;
    r5 = (r4) + (0x5400u);
    r5 = (r5) + (0xbcu);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (~(0x0u)); }
    if (Z) { goto L_0019e90c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r5 = _cfg_rd8s((r1 + r0));
L_0019e90c:;
    r0 = 0x1u;
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    r1 = _cfg_rd16s(sp);
    r2 = r5;
    r0 = 0x5u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e93c:;
    r0 = 0x1u;
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    r5 = (r4) + (0x5400u);
    r5 = (r5) + (0xbcu);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019e980; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r2 = _cfg_rd8s((r1 + r0));
    r0 = 0x3u;
L_0019e970:;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    goto L_0019f1f4;
L_0019e980:;
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x2u;
    goto L_0019e970;
L_0019e990:;
    r0 = 0x1u;
    r0 = __h18_call_0028ba60(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xau;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019e9c0:;
    r0 = 0x7e48u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ea38; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r5 = r0;
    r0 = __h18_call_002f2578(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r2 = (r4) + (0x7000u);
    r1 = (r4) + (0x7c00u);
    r2 = (r2) + (0xe30u);
    r1 = (r1) + (0x228u);
    r0 = r5;
    r0 = __h18_call_001f4e2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x7e00u);
    r0 = (r0) + (0x49u);
    r2 = 0x7e38u;
    if (Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr8(r0, r8); }
    if (Z) { _cfg_wr8(r0, r1); }
    r3 = 0x7u;
    r1 = (r2) + (0x10u);
    r0 = 0x0u;
    _cfg_wr32((r2 + r4), r3);
    _cfg_wr8((r1 + r4), r0);
    goto L_0019f1f4;
L_0019ea38:;
    /* nop/hint */
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r1 = (r4) + (0x7000u);
    r0 = (r4) + (0x7c00u);
    r1 = (r1) + (0xe30u);
    r0 = (r0) + (0x228u);
    r0 = __h18_call_00222a64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x7e00u);
    r0 = (r0) + (0x49u);
    if (Z) { r1 = 0x0u; }
    if (Z) { _cfg_wr8(r0, r1); }
    if (Z) { goto L_0019eaac; }
    _cfg_wr8(r0, r8);
    r0 = __h18_call_002d8dd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019eaac; }
    r0 = __h18_call_002d8df0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002cdcc4(r0, r1, r2, r3);
    r1 = r0;
    r2 = r5;
    r0 = r9;
    r0 = __h18_call_00337c40(r0, r1, r2, r3);
L_0019eaac:;
    /* nop/hint */
    r0 = __h18_call_0028a494(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0x7u;
    _cfg_wr32((r0 + r4), r1);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r5 = r0;
    r0 = __h18_call_0028c290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { r0 = __h18_call_00225114(r0, r1, r2, r3); }
    r0 = 0x439c88u;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = (r5) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r5) + (0x2200u);
    /* nop/hint */
    r0 = __h18_call_0028c0a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f1f4;
L_0019eb2c:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019eb64; }
    r0 = 0x439c88u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r1);
    if (N != V) { r1 = 0x2u; }
    if (N == V) { goto L_0019f1f4; }
L_0019eb5c:;
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_0019f1f4;
L_0019eb64:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019eb98; }
    r0 = 0x439c88u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r1);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_0019f1f4; }
    goto L_0019eb5c;
L_0019eb98:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ec34; }
    r5 = 0x439c88u;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ebfc; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r6 = (r5) + (0x38u);
    r0 = (r6) + ((r0 << 1u));
    r1 = _cfg_rd16(r0);
    r0 = 0xfu;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x8u), r0);
    if (N != V) { r0 = 0xdu; }
    if (N != V) { _cfg_wr32((r5 + 0x8u), r0); }
    r0 = (r6) + ((r0 << 1u));
    r1 = _cfg_rd16(r0);
    r0 = 0xfu;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_0019ebfc:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019ec14; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0019ec24; }
    goto L_0019f1f4;
L_0019ec14:;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    goto L_0019ecbc;
L_0019ec24:;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    goto L_0019ecd0;
L_0019ec34:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ecd8; }
    r5 = 0x439c88u;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019ec98; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r6 = (r5) + (0x38u);
    r0 = (r6) + ((r0 << 1u));
    r1 = _cfg_rd16(r0);
    r0 = 0xfu;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    _cfg_wr32((r5 + 0x8u), r0);
    if (C) { r0 = 0x0u; }
    if (C) { _cfg_wr32((r5 + 0x8u), r0); }
    r0 = (r6) + ((r0 << 1u));
    r1 = _cfg_rd16(r0);
    r0 = 0xfu;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_0019ec98:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019ecb0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0019ecc4; }
    goto L_0019f1f4;
L_0019ecb0:;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_0019ecbc:;
    _cfg_wr32((r5 + 0xcu), s[0]);
    goto L_0019f1f4;
L_0019ecc4:;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_0019ecd0:;
    _cfg_wr32((r5 + 0x10u), s[0]);
    goto L_0019f1f4;
L_0019ecd8:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = 0x439cc0u;
    r1 = (r0) - (0x38u);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16(r0);
    r0 = 0xfu;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r4) + (0x2200u);
    /* nop/hint */
    r0 = __h18_call_0028c0a8(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0x7u;
    _cfg_wr32((r0 + r4), r1);
    goto L_0019f1f4;
L_0019ed34:;
    r0 = 0x0u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x0u; }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_0019edac; }
L_0019ed4c:;
    r0 = 0xfu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    s[4] = s[16];
    r1 = (r0) + (0x14u);
    r3 = 0x0u;
    r2 = r3;
    r0 = r4;
    _cfg_wr32(sp, r8);
    s[2] = s[4];
    s[1] = s[4];
    s[0] = s[4];
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    s[2] = s[4];
    s[1] = s[4];
    s[0] = s[4];
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0019ed4c; }
    goto L_0019ee18;
L_0019edac:;
    r0 = 0xau;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019eddc; }
    r0 = 0x439c88u;
    r2 = 0x8u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = (r0 + 0x14u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_0019ee28;
L_0019eddc:;
    r0 = 0x1u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019ee18; }
    r0 = 0x7e38u;
    r1 = 0x7u;
    r2 = 0x0u;
    _cfg_wr32((r0 + r4), r1);
    r0 = 0x439c88u;
    r1 = 0xeu;
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x3ec0u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
L_0019ee18:;
    r0 = 0x439c88u;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019f1f4; }
L_0019ee28:;
    r10 = 0x439c88u;
    r5 = 0x0u;
    r0 = _cfg_rd32((r10 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = 0x0u; }
    if (Z || (N != V)) { goto L_0019f120; }
L_0019ee40:;
    r0 = _cfg_rd32((r10 + 0x18u));
    (void)_cfg_sub_f(r0, (r5 << 3u), N, Z, C, V);
    if (!Z) { goto L_0019f110; }
    r0 = 0x28u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) - (0x14u);
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x28u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = (r0) - (0x14u);
    r0 = 0x1u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0xau;
    _cfg_wr32((sp + 0x8u), r0);
    r6 = (r10) + (0x1cu);
    r0 = 0x1u;
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r9 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    if (Z) { r7 = 0x1u; }
    r0 = (r11) + (0x2000u);
    r1 = _cfg_rd32((sp + 0x8u));
    r3 = 0x0u;
    r2 = r6;
    r0 = (r0) + (0x460u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0028a180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { r1 = 0x3fau; }
    if (Z) { goto L_0019eef0; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x403u; }
    if (Z) { goto L_0019eef0; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x40cu; }
    if (Z) { goto L_0019eef0; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x415u; }
    if (Z) { goto L_0019eef0; }
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x41fu; }
L_0019eef0:;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = 0x0u;
    r3 = (r9) + (0x11u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r12 = (r8) + (0x27u);
    r0 = (r0) + (r3);
    r1 = (r1) + (r12);
    s[0] = r0;
    s[2] = r1;
    r6 = (sp) + (0xcu);
    r0 = r11;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = r7;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[16];
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32(sp, r0);
    r6 = _cfg_rd32((r10 + 0x1cu));
    r0 = _cfg_rd32((r10 + 0x20u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x3fau; }
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { goto L_0019ef9c; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x403u; }
    if (Z) { goto L_0019ef9c; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x40cu; }
    if (Z) { goto L_0019ef9c; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x415u; }
    if (Z) { goto L_0019ef9c; }
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x1ccu; }
L_0019ef9c:;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f028; }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    goto L_0019efe8;
L_0019efe8:;
    r0 = _cfg_rd32((sp + 0xcu));
    s[2] = s[16];
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    s[1] = r1;
    r1 = _cfg_rd32(sp);
    r0 = (r0) + (r2);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f0c8;
L_0019f028:;
    r1 = _cfg_rd16s((r0 + 0x8u));
    _cfg_wr32((sp + 0x8u), r1);
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x416u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f130; }
    r2 = _cfg_rd16s(r1);
    r1 = _cfg_rd16s((r1 + 0x2u));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = (r2) + ((r2 >> 31u));
    r1 = (r1) + ((r1 >> 31u));
    r6 = (r3) + (_cfg_asr32(r2, 1u));
    r11 = (r0) + (_cfg_asr32(r1, 1u));
L_0019f070:;
    r1 = 0x71u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd32((sp + 0x8u));
    r1 = (r1) - (r11);
    r2 = (r2) + (r9);
    r3 = (r3) - (r6);
    r0 = (r0) + (r8);
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[16];
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r2 = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
L_0019f0c8:;
    r0 = _cfg_rd32((r10 + 0x14u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((r10 + 0x14u), r0); }
    r0 = _cfg_rd32((r10 + 0x1cu));
    r0 = (r0) - (0x1u);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f154; }
    r1 = _cfg_rd16((r0 + 0x2cu));
    r1 = (r1) - (0xau);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r0 + 0x2cu), r1);
    if (Z || (N != V)) { r1 = 0x0u; }
    if (Z || (N != V)) { _cfg_wr16((r0 + 0x2cu), r1); }
L_0019f110:;
    r0 = _cfg_rd32((r10 + 0x14u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { goto L_0019ee40; }
L_0019f120:;
    r0 = _cfg_rd32((r10 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0x18u), r0);
    goto L_0019f1f4;
L_0019f130:;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = _cfg_rd16((r0 + 0x6u));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = (r2) & ~(0x8000u);
    r3 = (r3) & ~(0x8000u);
    r6 = (r1) + ((r2 >> 1u));
    r11 = (r0) + ((r3 >> 1u));
    goto L_0019f070;
L_0019f154:;
    r1 = _cfg_rd16((r0 + 0x2au));
    r1 = (r1) - (0xau);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r0 + 0x2au), r1);
    if (!Z && (N == V)) { goto L_0019f110; }
    r1 = 0x0u;
    r2 = 0x2u;
    _cfg_wr16((r0 + 0x2au), r1);
    _cfg_wr16((r0 + 0x44u), r2);
    goto L_0019f110;
L_0019f180:;
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_00318da8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f1f4; }
    r0 = 0x7e38u;
    r1 = 0x11u;
    r7 = 0x439c88u;
    _cfg_wr32((r0 + r4), r1);
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    r5 = _cfg_rd32((r7 + 0x20u));
    r0 = (r5) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002873f0(r0, r1, r2, r3);
    r5 = (r5) + (0x7000u);
    r5 = (r5) + (0xe20u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r5, r6);
    r0 = _cfg_rd32((r7 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f1e8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x20u), r6);
L_0019f1e8:;
    r0 = _cfg_rd32((r9 + 0x54u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_0019f1f4:;
    r5 = (r4) + (0x5000u);
    r5 = (r5) + (0xcf0u);
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019f298; }
    r6 = (r4) + (0x5c00u);
    s[0] = 0x3ecccccdu;
    s[1] = _cfg_rd32((r6 + 0xecu));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r4) + (0x5c00u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r2 = (r4) + (0x5c00u);
    r0 = (r0) + (0xe4u);
    r2 = (r2) + (0xe8u);
    r4 = (r4) + (0x5c00u);
    r4 = (r4) + (0xf8u);
    s[2] = 0x3fc90fdbu;
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32(r2, s[0]);
    r0 = _cfg_rd32(r4);
    s[0] = r0;
    r0 = (r0) - (r1);
    s[1] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    s[1] = 0x4222f983u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[2] = 0x3f800000u;
    s[1] = _cfg_rd32((r6 + 0xf4u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xecu), s[0]);
    r0 = _cfg_rd32(r5);
    r0 = (r0) - (0x1u);
    _cfg_wr32(r5, r0);
    goto L_0019f2b4;
L_0019f298:;
    r1 = (r4) + (0x5c00u);
    r1 = (r1) + (0xe4u);
    r4 = (r4) + (0x5c00u);
    r0 = 0x0u;
    r4 = (r4) + (0xe8u);
    _cfg_wr32(r1, r0);
    _cfg_wr32(r4, r0);
L_0019f2b4:;
    sp = (sp) + (0x184u);
    r0 = 0x0u;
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


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlUI_DrawUp(void* task_ctx) {
    (void)task_ctx;
    // Top-screen stereoscopic HUD render pass: enemy target markers,
    // turn icons, press turn gauge, and battle status badges.
}
#endif

// Exact ARMv6K instruction/literal words for 0x001b71e0; readable draft is retained under #if 0.
// DECOMP_FUNC(0x001b71e0, 3224)
extern "C" u32 __h18_lift_001b71e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_DrawUp");
extern "C" u32 __h18_lift_001b71e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, lr);
    r0 = 0x439c88u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x5cu);
    r8 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_001b7514; }
L_001b7204:;
    r1 = r4;
    r0 = 0x14u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001b7204; }
    r4 = 0x0u;
L_001b7228:;
    r1 = r4;
    r0 = 0x15u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001b7228; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    r11 = 0x0u;
    if (N != V) { goto L_001b7514; }
    r10 = 0x44ea00u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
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
    if (Z) { goto L_001b72b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_001b72b0:;
    r1 = 0x1u;
    r0 = r8;
    r0 = __h18_call_00224e7c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    s[0] = 0x3f4ccccdu;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = 0x0u;
L_001b72d0:;
    r0 = 0x53u;
    r1 = (r4) * (r0);
    r5 = (r8) + ((r1 << 2u));
    r6 = (r5) + (0xe100u);
    r0 = _cfg_rd16((r6 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b741c; }
    r7 = (r5) + (0xe000u);
    r9 = (r5) + (0xe000u);
    s[0] = _cfg_rd32((r7 + 0x1d4u));
    s[1] = _cfg_rd32((r7 + 0x1d0u));
    r9 = (r9) + (0xacu);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r1 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = r9;
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = r9;
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0xbdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b741c; }
    r6 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_001b7380; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x18u), r11);
L_001b7380:;
    r0 = (r7) + (0x1d0u);
    r5 = (r5) + (0xe000u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (0x138u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r1 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r7 + 0x1c8u));
    r0 = r5;
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = r5;
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = r5;
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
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
    if (Z) { goto L_001b741c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_001b741c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_001b72d0; }
    r0 = (r8) + (0x2200u);
    r0 = __h18_call_002253fc(r0, r1, r2, r3);
    r0 = (r8) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_00218b54(r0, r1, r2, r3);
    r0 = 0x7e20u;
    r0 = _cfg_rd32((r0 + r8));
    r0 = __h18_call_0033ceb8(r0, r1, r2, r3);
    r0 = 0x7e4bu;
    s[17] = 0x3f800000u;
    r0 = _cfg_rd8((r0 + r8));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b74a0; }
    r0 = (r8) + (0x4000u);
    r0 = (r0) + (0x3ec0u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x65u;
    r2 = (r0) + (0xa1u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001b74a0:;
    r5 = 0x439c88u;
    s[16] = 0x0u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b74fc; }
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    s[0] = s[16];
    r2 = (0x1b74ccu) + (0x1e0u);
    r1 = (~(0x0u));
    r0 = 0x3u;
    s[1] = 0x42c80000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    s[0] = s[16];
    r2 = (0x1b74f0u) + (0x1e8u);
    r1 = (~(0x0u));
    r0 = 0x3u;
    s[1] = 0x42f80000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001b74fc:;
    r8 = (r8) + (0x7c00u);
    r8 = (r8) + (0x238u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { goto L_001b7818; }
    goto L_001b7524;
L_001b7514:;
    sp = (sp) + (0x5cu);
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
    sp += 36u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001b7524:;
    _cfg_wr32((sp + 0x48u), s[16]);
    s[0] = 0x3eaaaaabu;
    _cfg_wr32((sp + 0x4cu), s[16]);
    _cfg_wr32((sp + 0x50u), s[16]);
    _cfg_wr32((sp + 0x54u), s[0]);
    r0 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r3 = (sp) + (0x48u);
    r2 = r3;
    s[1] = s[16];
    s[0] = s[16];
    r1 = r2;
    s[4] = 0x3f333333u;
    r0 = r1;
    s[3] = 0x43700000u;
    s[2] = 0x43c80000u;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    r0 = 0x97u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r11);
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x439cc0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = 0x3e8u;
    r1 = (r1) + ((r2 << 1u));
    r1 = _cfg_rd16(r1);
    r2 = (r1) * (r0);
    r3 = s[0];
    r1 = 0xfu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x43u;
    r0 = 0xeu;
    r4 = s[0];
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r12 = _cfg_rd16s((r0 + 0xau));
    r3 = 0xc9u;
    r1 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r1 = (r1) + ((r1 >> 31u));
    r1 = (r12) + (_cfg_asr32(r1, 1u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r2) + ((r2 >> 31u));
    r2 = 0x0u;
    r1 = (r4) + (_cfg_asr32(r1, 1u));
    r3 = (r0) + (r1);
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x45u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = 0xd3u;
    r12 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd16s(r1);
    r2 = (r2) + (r12);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + ((r1 >> 31u));
    r2 = 0x2u;
    r1 = (r4) + (_cfg_asr32(r1, 1u));
    r3 = (r0) + (r1);
    r1 = 0xeu;
    r0 = r2;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x3du;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    s[4] = s[17];
    r1 = (r1) + (r4);
    s[1] = r0;
    s[0] = r1;
    r2 = (0x1b7684u) + (0x84u);
    r1 = 0xffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    goto L_001b7720;
L_001b7720:;
    s[3] = s[16];
    s[2] = s[16];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = (0x1b773cu) + (0x18cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    s[18] = 0x41800000u;
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    s[0] = s[18];
    r2 = (sp) + (0x8u);
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = 0x41000000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0xcu));
    r1 = (0x1b7774u) + (0x168u);
    r0 = (sp) + (0x8u);
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[0]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    r2 = s[0]; r3 = s[1];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    s[0] = s[18];
    r2 = (sp) + (0x8u);
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = 0x41a00000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x10u));
    r1 = (0x1b77b0u) + (0x144u);
    r0 = (sp) + (0x8u);
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[0]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    r2 = s[0]; r3 = s[1];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[16];
    s[0] = s[18];
    r2 = (sp) + (0x8u);
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = 0x42000000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = 0x8u;
    s[4] = s[17];
    s[3] = s[16];
    r1 = (r1) + ((r1 << 1u));
    s[2] = s[16];
    r0 = (r0) + ((r1 << 2u));
    s[0] = r0;
    r2 = (0x1b7808u) + (0x100u);
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[16];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001b7818:;
    r0 = _cfg_rd32(r10);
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
    if (Z) { goto L_001b785c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_001b785c:;
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001b78a4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_001b78a4:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x5cu);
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

[[maybe_unused]] static void btlUI_DrawDown_Draft(void* task_ctx) {
    (void)task_ctx;
    // Bottom-screen touch combat controls render pass: Attack, Gun, Skill,
    // Item, Next, and Auto-battle buttons.
}

void btlUI_Calc(void* p) {
    __h18_lift_0019e034(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

void btlUI_DrawUp(void* p) {
    __h18_lift_001b71e0(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

// The terminal paths share a single literal pool at the end of the ledger span.
// DECOMP_FUNC(0x001e4ae4, 360)
extern "C" u32 __h18_lift_001e4ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_DrawDown");
extern "C" u32 __h18_lift_001e4ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
    r0 = 0x439c88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_001e4c3c; }
L_001e4b18:;
    r1 = r4;
    r0 = 0x14u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_001e4b18; }
    r4 = 0x0u;
L_001e4b3c:;
    r1 = r4;
    r0 = 0x15u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001e4b3c; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    r7 = 0x0u;
    if (N != V) { goto L_001e4c3c; }
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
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
    if (Z) { goto L_001e4bc4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e4bc4:;
    /* nop */
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x2000u); }
    if (!Z) { r0 = (r0) + (0x460u); }
    if (!Z) { r0 = __h18_call_001e0618(r0, r1, r2, r3); }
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
    if (Z) { goto L_001e4c20; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e4c20:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001e4c3c:;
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

[[maybe_unused]] static void btlUI_DrawNumber_Draft(void* task_ctx) {
    (void)task_ctx;
    // Animated damage, critical, smirk, and recovery number sprite rendering.
}

// This function contains two small tail branches plus its pool words at 0x0020F3F4.
// DECOMP_FUNC(0x0020f35c, 296)
extern "C" u32 __h18_lift_0020f35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_DrawNumber");
extern "C" u32 __h18_lift_0020f35c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x439b58u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3e4; }
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0026ca8c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f39c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_0020f39c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3b0; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
L_0020f3b0:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3c4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r6);
L_0020f3c4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f3d8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_0020f3d8:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_0020f3e4:;
    r0 = _cfg_rd32((r5 + 0x20u));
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

} // namespace smt4::battle
