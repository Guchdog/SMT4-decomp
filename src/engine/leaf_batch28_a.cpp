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
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490

extern "C" u32 __h18_call_00155854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155854"); // 0x00155854
extern "C" u32 __h18_call_00158c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00158c18"); // 0x00158c18
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc
extern "C" u32 __h18_call_00153f8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00153f8c"); // 0x00153f8c
extern "C" u32 __h18_call_002a2570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2570"); // 0x002a2570
extern "C" u32 __h18_call_00156b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156b60"); // 0x00156b60
extern "C" u32 __h18_call_00139b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139b64"); // 0x00139b64
extern "C" u32 __h18_call_00139b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139b30"); // 0x00139b30
extern "C" u32 __h18_call_00139e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139e30"); // 0x00139e30
extern "C" u32 __h18_call_00139c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139c04"); // 0x00139c04
extern "C" u32 __h18_call_00150918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150918"); // 0x00150918
extern "C" u32 __h18_call_00150320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00150320"); // 0x00150320
extern "C" u32 __h18_call_002a4bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4bac"); // 0x002a4bac
extern "C" u32 __h18_call_001509b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001509b8"); // 0x001509b8
extern "C" u32 __h18_call_00150654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150654"); // 0x00150654
extern "C" u32 __h18_call_002c2a2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c2a2c"); // 0x002c2a2c
extern "C" u32 __h18_call_002c27ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c27ec"); // 0x002c27ec
extern "C" u32 __h18_call_002bc3c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bc3c8"); // 0x002bc3c8
extern "C" u32 __h18_call_002bc304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bc304"); // 0x002bc304
extern "C" u32 __h18_call_001234dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001234dc"); // 0x001234dc
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_00123aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00123aac"); // 0x00123aac
extern "C" u32 __h18_call_0015bc0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bc0c"); // 0x0015bc0c
extern "C" u32 __h18_call_0015b498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b498"); // 0x0015b498
extern "C" u32 __h18_call_0015bba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bba0"); // 0x0015bba0
extern "C" u32 __h18_call_002c38d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c38d4"); // 0x002c38d4
extern "C" u32 __h18_call_002a3494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a3494"); // 0x002a3494
extern "C" u32 __h18_call_00152f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152f5c"); // 0x00152f5c
extern "C" u32 __h18_call_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c028c"); // 0x002c028c
extern "C" u32 __h18_call_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b34"); // 0x002c2b34
extern "C" u32 __h18_call_0012e320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012e320"); // 0x0012e320
extern "C" u32 __h18_call_0012dcc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012dcc4"); // 0x0012dcc4
extern "C" u32 __h18_call_0012de80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012de80"); // 0x0012de80
extern "C" u32 __h18_call_0015bc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bc74"); // 0x0015bc74


extern "C" u32 __h18_call_001260a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001260a8"); // 0x001260a8
extern "C" u32 __h18_call_00126628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00126628"); // 0x00126628
extern "C" u32 __h18_call_00126638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00126638"); // 0x00126638
extern "C" u32 __h18_call_00156a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156a60"); // 0x00156a60
extern "C" u32 __h18_call_002aad14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aad14"); // 0x002aad14
extern "C" u32 __h18_call_002b74c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b74c4"); // 0x002b74c4
extern "C" u32 __h18_call_002b7510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b7510"); // 0x002b7510
extern "C" u32 __h18_call_002b755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b755c"); // 0x002b755c
extern "C" u32 __h18_call_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b756c"); // 0x002b756c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0110"); // 0x002c0110


extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450


extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48


extern "C" u32 __h18_call_0013b1e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1e0"); // 0x0013b1e0
extern "C" u32 __h18_call_0013b364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b364"); // 0x0013b364
extern "C" u32 __h18_call_00147edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147edc"); // 0x00147edc
extern "C" u32 __h18_call_002861f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Task_func_002861f8"); // 0x002861f8
extern "C" u32 __h18_call_002915e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002915e4"); // 0x002915e4
extern "C" u32 __h18_call_002a84d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84d0"); // 0x002a84d0
extern "C" u32 __h18_call_002a84dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84dc"); // 0x002a84dc
extern "C" u32 __h18_call_002ad45c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad45c"); // 0x002ad45c
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0


extern "C" u32 __h18_call_0014a998(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014a998"); // 0x0014a998
extern "C" u32 __h18_call_0015dcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dcc8"); // 0x0015dcc8
extern "C" u32 __h18_call_0015dd3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dd3c"); // 0x0015dd3c
extern "C" u32 __h18_call_0015dd70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015dd70"); // 0x0015dd70
extern "C" u32 __h18_call_0015dee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dee8"); // 0x0015dee8
extern "C" u32 __h18_call_0015df1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015df1c"); // 0x0015df1c
extern "C" u32 __h18_call_0015df9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015df9c"); // 0x0015df9c
extern "C" u32 __h18_call_002691f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002691f0"); // 0x002691f0
extern "C" u32 __h18_call_00269404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBehavior_func_00269404"); // 0x00269404
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_002a2d34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2d34"); // 0x002a2d34
extern "C" u32 __h18_call_002a4b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4b4c"); // 0x002a4b4c
extern "C" u32 __h18_call_002a7fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7fd8"); // 0x002a7fd8
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7b0"); // 0x002bb7b0
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002e7c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParticle_func_002e7c30"); // 0x002e7c30


extern "C" u32 __h18_call_001390c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001390c0"); // 0x001390c0
extern "C" u32 __h18_call_0013aa8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013aa8c"); // 0x0013aa8c
extern "C" u32 __h18_call_0013af50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013af50"); // 0x0013af50
extern "C" u32 __h18_call_0014dab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dab4"); // 0x0014dab4
extern "C" u32 __h18_call_00263254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00263254"); // 0x00263254
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002b43b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b43b0"); // 0x002b43b0
extern "C" u32 __h18_call_002b4454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4454"); // 0x002b4454
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_00141968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141968"); // 0x00141968
extern "C" u32 __h18_call_00141984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141984"); // 0x00141984
extern "C" u32 __h18_call_001419bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001419bc"); // 0x001419bc
extern "C" u32 __h18_call_0014f608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f608"); // 0x0014f608
extern "C" u32 __h18_call_0015d828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d828"); // 0x0015d828
extern "C" u32 __h18_call_0015d85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d85c"); // 0x0015d85c
extern "C" u32 __h18_call_0015e010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e010"); // 0x0015e010
extern "C" u32 __h18_call_0015e03c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015e03c"); // 0x0015e03c
extern "C" u32 __h18_call_0015ed90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015ed90"); // 0x0015ed90
extern "C" u32 __h18_call_002a22f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a22f8"); // 0x002a22f8
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_00147cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147cf8"); // 0x00147cf8
extern "C" u32 __h18_call_00147d5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00147d5c"); // 0x00147d5c
extern "C" u32 __h18_call_00147ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147ee8"); // 0x00147ee8
extern "C" u32 __h18_call_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014809c"); // 0x0014809c
extern "C" u32 __h18_call_001481e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001481e4"); // 0x001481e4
extern "C" u32 __h18_call_00153990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153990"); // 0x00153990
extern "C" u32 __h18_call_002a2afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2afc"); // 0x002a2afc
extern "C" u32 __h18_call_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3438"); // 0x002a3438
extern "C" u32 __h18_call_002b5820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5820"); // 0x002b5820


extern "C" u32 __h18_call_00138354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138354"); // 0x00138354
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002b3378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b3378"); // 0x002b3378
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90"); // 0x00282a90
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282c0c"); // 0x00282c0c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b52c8"); // 0x002b52c8
extern "C" u32 __h18_call_002b5318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5318"); // 0x002b5318
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290



extern "C" u32 __h18_call_0011008c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0011008c"); // 0x0011008c
extern "C" u32 __h18_call_001101d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001101d4"); // 0x001101d4
extern "C" u32 __h18_call_001103bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001103bc"); // 0x001103bc
extern "C" u32 __h18_call_001105ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001105ac"); // 0x001105ac
extern "C" u32 __h18_call_00110638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00110638"); // 0x00110638
extern "C" u32 __h18_call_00111ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111ac0"); // 0x00111ac0
extern "C" u32 __h18_call_00111c08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111c08"); // 0x00111c08
extern "C" u32 __h18_call_00111f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111f04"); // 0x00111f04
extern "C" u32 __h18_call_00111f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111f20"); // 0x00111f20
extern "C" u32 __h18_call_00112268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00112268"); // 0x00112268
extern "C" u32 __h18_call_0011239c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011239c"); // 0x0011239c
extern "C" u32 __h18_call_0011b850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011b850"); // 0x0011b850
extern "C" u32 __h18_call_0011d04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011d04c"); // 0x0011d04c
extern "C" u32 __h18_call_0011d1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d1d0"); // 0x0011d1d0
extern "C" u32 __h18_call_0011d1e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d1e0"); // 0x0011d1e0
extern "C" u32 __h18_call_00121394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121394"); // 0x00121394
extern "C" u32 __h18_call_001220d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001220d8"); // 0x001220d8
extern "C" u32 __h18_call_001220ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001220ec"); // 0x001220ec
extern "C" u32 __h18_call_00132fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00132fc4"); // 0x00132fc4
extern "C" u32 __h18_call_00133568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00133568"); // 0x00133568
extern "C" u32 __h18_call_00136fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00136fcc"); // 0x00136fcc
extern "C" u32 __h18_call_00137be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00137be8"); // 0x00137be8
extern "C" u32 __h18_call_00141924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141924"); // 0x00141924
extern "C" u32 __h18_call_001423cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001423cc"); // 0x001423cc
extern "C" u32 __h18_call_001a1558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a1558"); // 0x001a1558
extern "C" u32 __h18_call_00256418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256418"); // 0x00256418
extern "C" u32 __h18_call_00256464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256464"); // 0x00256464
extern "C" u32 __h18_call_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc"); // 0x002564cc
extern "C" u32 __h18_call_00262430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262430"); // 0x00262430
extern "C" u32 __h18_call_00266e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266e10"); // 0x00266e10
extern "C" u32 __h18_call_0026715c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026715c"); // 0x0026715c
extern "C" u32 __h18_call_002671d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002671d8"); // 0x002671d8
extern "C" u32 __h18_call_0026df40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("NpcRoom_func_0026df40"); // 0x0026df40
extern "C" u32 __h18_call_0027d9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d9b8"); // 0x0027d9b8
extern "C" u32 __h18_call_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027da20"); // 0x0027da20
extern "C" u32 __h18_call_00287a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a3c"); // 0x00287a3c
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00287adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287adc"); // 0x00287adc
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00287ce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287ce0"); // 0x00287ce0
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_0028f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f460"); // 0x0028f460
extern "C" u32 __h18_call_002911ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002911ec"); // 0x002911ec
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_002990dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990dc"); // 0x002990dc
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a23d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a23d8"); // 0x002a23d8
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a84bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a84bc"); // 0x002a84bc
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002aeb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aeb78"); // 0x002aeb78
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002aef6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aef6c"); // 0x002aef6c
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf2b4"); // 0x002bf2b4
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0efc"); // 0x002c0efc
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1320"); // 0x002c1320
extern "C" u32 __h18_call_002c1494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1494"); // 0x002c1494
extern "C" u32 __h18_call_002c14a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14a8"); // 0x002c14a8
extern "C" u32 __h18_call_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14b8"); // 0x002c14b8
extern "C" u32 __h18_call_002c14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14e4"); // 0x002c14e4
extern "C" u32 __h18_call_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1784"); // 0x002c1784
extern "C" u32 __h18_call_002c17ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c17ac"); // 0x002c17ac
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_00324138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00324138"); // 0x00324138
extern "C" u32 __h18_call_003c3210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3210"); // 0x003c3210
extern "C" u32 __h18_call_003c3460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3460"); // 0x003c3460


// Batch 28 A exact ARM encodings preserve bounded post-return literal data.

// DECOMP_FUNC(0x001457b8, 240)
extern "C" u32 __h18_lift_001457b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001457b8");
extern "C" u32 __h18_lift_001457b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[6] = 0x3f800000u;
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x8u);
    r1 = (sp) + (0x4u);
    s[1] = _cfg_rd32(r0);
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[2] = _cfg_rd32((r0 + 0x14u));
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[2] = 0x0u;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32((-_cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[7] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[8] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[8]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[7]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[19] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[18] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[17]));
    s[20] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) - (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) - (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[0] = _cfg_rd32((r4 + 0x34u));
    s[1] = 0x4222f983u;
    s[20] = _cfg_u32(_cfg_f32(s[20]) - (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[3] = _cfg_rd32(sp);
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[3]) * _cfg_f32(s[16])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[3]) * _cfg_f32(s[17])));
    _cfg_wr32((r4 + 0x18u), s[2]);
    r4 = (r4) + (0x1cu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ef80, 240)
extern "C" u32 __h18_lift_0014ef80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014ef80");
extern "C" u32 __h18_lift_0014ef80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 36u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, lr);
    r5 = r0;
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r4 = _cfg_rd32((r0 + 0x228u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014efb4; }
    r1 = _cfg_rd32(r0);
    r2 = 0x40000092u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = 0x0u; }
L_0014efb4:;
    r8 = 0x0u;
    { u32 _a = (r0 + 0xe0u); u32 _wb = (r0 + 0xe0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    if (Z) { r6 = r8; }
    r0 = (sp) + (0x20u);
    r0 = __h18_call_00155854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0014efe8; }
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00158c18(r0, r1, r2, r3);
L_0014efe8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x2u;
    r5 = _cfg_rd32((sp + 0x20u));
    s[16] = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32((r6 + 0x28u));
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r6 = 0x1u; }
    if (!Z) { r6 = 0x0u; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = r8; }
    if (Z) { goto L_0014f044; }
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), s[16]);
    r1 = r0;
    r2 = 0x1u;
    r0 = sp;
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr8((sp + 0xcu), r2);
    r0 = __h18_call_00153f8c(r0, r1, r2, r3);
    r1 = (r6) ^ (0x1u);
    r5 = r0;
    _cfg_wr8((r0 + 0x5du), r1);
L_0014f044:;
    r2 = _cfg_rd32(r5);
    r1 = r4;
    r0 = r5;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150a60, 240)
extern "C" u32 __h18_lift_00150a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00150a60");
extern "C" u32 __h18_lift_00150a60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r7 = _cfg_rd32((r5 + 0xc8u));
    r1 = (r5) + (0x100u);
    r2 = (~(0x0u));
    _cfg_wr32((r5 + 0xccu), r0);
    _cfg_wr16((r1 + 0xa4u), r2);
    r4 = r0;
    r6 = (r5) + (0x68u);
    r8 = (r7 << 1u);
    _cfg_wr16((r1 + 0xa6u), r0);
L_00150a90:;
    r0 = _cfg_rd8((r5 + 0xdeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) & (0xffu);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00150abc; }
    r1 = _cfg_rd8((r5 + 0xd0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (0x1u) - (r0); }
    if (!Z) { r0 = (r0) & (0xffu); }
    r0 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xe4u));
L_00150abc:;
    r2 = 0xffu;
    r1 = r8;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00150a90; }
    r0 = _cfg_rd8((r5 + 0xdfu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00150b00; }
    r1 = _cfg_rd8((r5 + 0xd0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r1 = (r5) + (0x70u);
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xe4u));
L_00150b00:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r7) - (0x1u);
    if (Z || (N != V)) { goto L_00150b4c; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r2 = 0x0u;
    r1 = (r1) - (0x2u);
    if (!Z) { goto L_00150b24; }
    r2 = 0x1u;
    _cfg_wr16((r1 + 0x2u), r0);
    r1 = (r1 + 0x2u);
L_00150b24:;
    r3 = (r0) + (0x1u);
    r3 = _cfg_asr32(r3, 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_00150b4c; }
L_00150b30:;
    r12 = (r0) - (r2);
    r4 = (r12) - (0x1u);
    _cfg_wr16((r1 + 0x2u), r12);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x2u);
    _cfg_wr16((r1 + 0x4u), r4);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00150b30; }
L_00150b4c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153c74, 240)
extern "C" u32 __h18_lift_00153c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00153c74");
extern "C" u32 __h18_lift_00153c74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r7 = 0x4652a0u;
    r4 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r7);
    r1 = (r4) + (0x14u);
    r0 = __h18_call_002a2570(r0, r1, r2, r3);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r1 = (r4) + (0x2cu); }
    if (N != V) { goto L_00153cb0; }
    r0 = __h18_call_002a2570(r0, r1, r2, r3);
    _cfg_wr32(r7, r0);
L_00153cb0:;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00153ce0; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00156b60(r0, r1, r2, r3);
L_00153ce0:;
    r0 = _cfg_rd32((sp + 0x4u));
    r8 = 0x0u;
    r1 = r0;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r2) + (r0); }
    r0 = _cfg_rd32(r1);
    if (Z) { r4 = r8; }
    r5 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00153d58; }
L_00153d0c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r8; }
    r1 = _cfg_rd8((r0 + 0x5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153d4c; }
    r0 = (r0) + (0x18u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r7);
    r2 = r6;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = (r6) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r7, r0);
L_00153d4c:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00153d0c; }
L_00153d58:;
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

// DECOMP_FUNC(0x001c3de4, 240)
extern "C" u32 __h18_lift_001c3de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001c3de4");
extern "C" u32 __h18_lift_001c3de4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44d198u;
    r5 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c3ecc; }
    r0 = __h18_call_00324138(r0, r1, r2, r3);
    r4 = (r5) + (0x100u);
    r0 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { goto L_001c3e1c; }
    r0 = 0xfu;
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x3cu;
    r0 = __h18_call_002911ec(r0, r1, r2, r3);
L_001c3e1c:;
    r1 = _cfg_rd16((r4 + 0x2u));
    r0 = 0x2u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = 0x0u;
L_001c3e2c:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c3e48; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001c3e48:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001c3e2c; }
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    /* nop */
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4cu));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x48u));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
    r0 = 0x35u;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r0 = 0x1au;
    /* nop */
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    /* nop */
    return __h18_call_00291be8(r0, r1, r2, r3);
L_001c3ecc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001292a8, 244)
extern "C" u32 __h18_lift_001292a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001292a8");
extern "C" u32 __h18_lift_001292a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1; _cfg_logic_f(r6, N, Z);
    r4 = r0;
    sp = (sp) - (0x10u);
    if (!Z) { r0 = 0x3u; }
    if (Z) { r0 = 0x1u; }
    _cfg_wr16(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0x2u;
    r0 = __h18_call_00139b64(r0, r1, r2, r3);
    r5 = 0x0u;
L_001292d8:;
    r1 = (sp) + (0x8u);
    r0 = 0x0u;
    _cfg_wr16((sp + 0x4u), r5);
    r0 = __h18_call_00139b30(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129300; }
    r1 = (sp) + (0x4u);
    r0 = 0x0u;
    r0 = __h18_call_00139e30(r0, r1, r2, r3);
L_00129300:;
    r0 = _cfg_rd16((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00129324; }
    r0 = 0x4a95c0u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001292d8;
L_00129324:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r6 = (r4) + (0x1000u);
    if (Z) { goto L_00129340; }
    r1 = _cfg_rd32((r6 + 0xa8u));
    r2 = 0x1080u;
    r0 = (r4) + (0x18u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_00129340:;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x318u), r5);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129360; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r4, r5);
L_00129360:;
    r2 = 0x2u;
    r0 = _cfg_rd32(r4);
    r1 = r2;
    r0 = __h18_call_00139c04(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    /* nop/hint */
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r0 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x10u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fc51c, 244)
extern "C" u32 __h18_lift_001fc51c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001fc51c");
extern "C" u32 __h18_lift_001fc51c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = 0x434388u;
    r4 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fc5fc; }
    r5 = r0;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fc560; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001fc578; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001fc5cc; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { goto L_001fc5fc; }
    goto L_001fc5b4;
L_001fc560:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = r4;
    r0 = __h18_call_003c3210(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fc5fc;
L_001fc578:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001fc5fc; }
    r5 = (r5) + (0x4800u);
    r5 = (r5) + (0x1c8u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    s[1] = 0x42280000u;
    s[0] = 0x43800000u;
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fc5fc;
L_001fc5b4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001fc5fc; }
    goto L_001fc5e0;
L_001fc5cc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001fc5fc; }
L_001fc5e0:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r2 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00256418(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_003c3460(r0, r1, r2, r3);
L_001fc5fc:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012abe4, 248)
extern "C" u32 __h18_lift_0012abe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012abe4");
extern "C" u32 __h18_lift_0012abe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r6 = r2;
    r2 = (sp) + (0x18u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x188u);
    _cfg_wr32(r0, r2);
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r6 << 16u);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0x100u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012acd4; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r5 = (r5 + 0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012ac98; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012ac98:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012acd4:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0012b0b4, 248)
extern "C" u32 __h18_lift_0012b0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012b0b4");
extern "C" u32 __h18_lift_0012b0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r6 = r2;
    r2 = (sp) + (0x18u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x17cu);
    _cfg_wr32(r0, r2);
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r6 << 16u);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0xd0u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012b1a4; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r5 = (r5 + 0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012b168; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012b168:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012b1a4:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0012b478, 248)
extern "C" u32 __h18_lift_0012b478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012b478");
extern "C" u32 __h18_lift_0012b478(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r6 = r2;
    r2 = (sp) + (0x18u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x188u);
    _cfg_wr32(r0, r2);
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r6 << 16u);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0x134u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012b568; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r5 = (r5 + 0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012b52c; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012b52c:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012b568:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0012c090, 248)
extern "C" u32 __h18_lift_0012c090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012c090");
extern "C" u32 __h18_lift_0012c090(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r6 = r2;
    r2 = (sp) + (0x18u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x17cu);
    _cfg_wr32(r0, r2);
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r6 << 16u);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0xe8u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012c180; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r5 = (r5 + 0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012c144; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012c144:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012c180:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00148568, 248)
extern "C" u32 __h18_lift_00148568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00148568");
extern "C" u32 __h18_lift_00148568(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4u);
    r12 = 0x3u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = 0x421510u;
    _cfg_wr32(r0, r1);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    r4 = _cfg_rd32((r0 + 0x20u));
    r4 = (r4) & (0xc0000000u);
    r4 = (r4) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x20u), r4);
    r4 = 0x1u;
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr8((r0 + 0x2cu), r4);
    _cfg_wr8((r0 + 0x30u), r4);
    r4 = (r0) + (0x34u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r4 = (r0) + (0x3cu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r0 + 0xcu), r1);
    if (Z) { goto L_001485dc; }
    r2 = _cfg_rd32((r2 + 0x18u));
    r3 = (r2) & (0x1u);
    _cfg_wr8((r0 + 0x30u), r3);
L_001485dc:;
    r2 = 0x420c78u;
    _cfg_wr32((r0 + 0x4cu), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32((r0 + 0x5cu), r1);
    r3 = _cfg_rd32((r0 + 0x60u));
    _cfg_wr32((r0 + 0x64u), r1);
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x60u), r3);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x6cu), r1);
    r3 = _cfg_rd32((r0 + 0x70u));
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x70u), r3);
    _cfg_wr32((r0 + 0x74u), s[0]);
    _cfg_wr32((r0 + 0x78u), s[0]);
    _cfg_wr32((r0 + 0x7cu), s[0]);
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x80u), s[0]);
    _cfg_wr32((r0 + 0x84u), s[0]);
    _cfg_wr32((r0 + 0x88u), s[0]);
    _cfg_wr8((r0 + 0x8cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00148cf0, 252)
extern "C" u32 __h18_lift_00148cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00148cf0");
extern "C" u32 __h18_lift_00148cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r3 = r1;
    r4 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x1000000u, N, Z, C, V);
    if (Z) { goto L_00148db0; }
    if (!Z && (N == V)) { goto L_00148d60; }
    (void)_cfg_sub_f(r0, 0x100000u, N, Z, C, V);
    if (Z) { r4 = 0x24u; }
    if (Z) { goto L_00148db4; }
    if (N == V) { goto L_00148d44; }
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_00148da0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xcu; }
    if (Z) { goto L_00148db4; }
    (void)_cfg_sub_f(r0, 0x80000u, N, Z, C, V);
    if (Z) { goto L_00148da8; }
    goto L_00148db4;
L_00148d44:;
    (void)_cfg_sub_f(r0, 0x200000u, N, Z, C, V);
    if (Z) { goto L_00148da0; }
    (void)_cfg_sub_f(r0, 0x400000u, N, Z, C, V);
    if (Z) { goto L_00148db0; }
    (void)_cfg_sub_f(r0, 0x800000u, N, Z, C, V);
    if (!Z) { goto L_00148db4; }
    goto L_00148da8;
L_00148d60:;
    (void)_cfg_sub_f(r0, 0x10000000u, N, Z, C, V);
    if (Z) { goto L_00148da8; }
    if (!Z && (N == V)) { goto L_00148d8c; }
    (void)_cfg_sub_f(r0, 0x2000000u, N, Z, C, V);
    if (Z) { goto L_00148db0; }
    (void)_cfg_sub_f(r0, 0x4000000u, N, Z, C, V);
    if (Z) { r4 = 0x18u; }
    if (Z) { goto L_00148db4; }
    (void)_cfg_sub_f(r0, 0x8000000u, N, Z, C, V);
    if (Z) { goto L_00148da8; }
    goto L_00148db4;
L_00148d8c:;
    (void)_cfg_sub_f(r0, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_00148da8; }
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { r4 = 0x20u; }
    goto L_00148db4;
L_00148da0:;
    r4 = 0x1cu;
    goto L_00148db4;
L_00148da8:;
    r4 = 0x10u;
    goto L_00148db4;
L_00148db0:;
    r4 = 0x14u;
L_00148db4:;
    r0 = (r4) + (0x3u);
    r1 = (r0) & ~(0x3u);
    r0 = _cfg_rd32(r3);
    r2 = 0x4u;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_00148de8; }
    r1 = _cfg_rd32(r5);
    r2 = r4;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = r6;
L_00148de8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016e22c, 252)
extern "C" __attribute__((naked)) void func_0016e22c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3130102 @ tst r3, #0x80000000\n"
        ".inst 0x0a000027 @ beq #0x16e2d4\n"
        ".inst 0xe0833003 @ add r3, r3, r3\n"
        ".inst 0xe2422001 @ sub r2, r2, #1\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe3a07000 @ mov r7, #0\n"
        ".inst 0xe3a08000 @ mov r8, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0xe3a0a000 @ mov sl, #0\n"
        ".inst 0xe3a0b000 @ mov fp, #0\n"
        ".inst 0xe280cf6e @ add ip, r0, #0x1b8\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe280c078 @ add ip, r0, #0x78\n"
        ".inst 0xeb000844 @ bl #0x1703a0\n"
        ".inst 0xe04cc000 @ sub ip, ip, r0\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f92 @ add r4, r4, #0x248\n"
        ".inst 0xe35c007c @ cmp ip, #0x7c\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f45 @ add r4, r4, #0x114\n"
        ".inst 0xe35c0084 @ cmp ip, #0x84\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4a02 @ add r4, pc, #0x2000\n"
        ".inst 0xe2844fd5 @ add r4, r4, #0x354\n"
        ".inst 0xe35c00a0 @ cmp ip, #0xa0\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xea000852 @ b #0x170410\n"
        ".inst 0x08010400 @ stmdaeq r1, {sl}\n"
        ".inst 0x05030c02 @ streq r0, [r3, #-0xc02]\n"
        ".inst 0x0d070f0a @ stceq p15, c0, [r7, #-0x28]\n"
        ".inst 0x06090b0e @ streq r0, [sb], -lr, lsl #22\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000055 @ bl #0x16e438\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe24fc028 @ sub ip, pc, #0x28\n"
        ".inst 0xe7dcc006 @ ldrb ip, [ip, r6]\n"
        ".inst 0xe31c0001 @ tst ip, #1\n"
        ".inst 0x1b00003c @ blne #0x16e3e8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0002 @ tst ip, #2\n"
        ".inst 0x1b000039 @ blne #0x16e3e8\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe31c0004 @ tst ip, #4\n"
        ".inst 0x1b000035 @ blne #0x16e3e8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0008 @ tst ip, #8\n"
        ".inst 0x1b000032 @ blne #0x16e3e8\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x0017482c, 252)
extern "C" __attribute__((naked)) void func_0017482c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3130102 @ tst r3, #0x80000000\n"
        ".inst 0x0a000027 @ beq #0x1748d4\n"
        ".inst 0xe0833003 @ add r3, r3, r3\n"
        ".inst 0xe2422001 @ sub r2, r2, #1\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe3a07000 @ mov r7, #0\n"
        ".inst 0xe3a08000 @ mov r8, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0xe3a0a000 @ mov sl, #0\n"
        ".inst 0xe3a0b000 @ mov fp, #0\n"
        ".inst 0xe280cf6e @ add ip, r0, #0x1b8\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe280c078 @ add ip, r0, #0x78\n"
        ".inst 0xeb000844 @ bl #0x1769a0\n"
        ".inst 0xe04cc000 @ sub ip, ip, r0\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f92 @ add r4, r4, #0x248\n"
        ".inst 0xe35c007c @ cmp ip, #0x7c\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f45 @ add r4, r4, #0x114\n"
        ".inst 0xe35c0084 @ cmp ip, #0x84\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4a02 @ add r4, pc, #0x2000\n"
        ".inst 0xe2844fd5 @ add r4, r4, #0x354\n"
        ".inst 0xe35c00a0 @ cmp ip, #0xa0\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xea000852 @ b #0x176a10\n"
        ".inst 0x08010400 @ stmdaeq r1, {sl}\n"
        ".inst 0x05030c02 @ streq r0, [r3, #-0xc02]\n"
        ".inst 0x0d070f0a @ stceq p15, c0, [r7, #-0x28]\n"
        ".inst 0x06090b0e @ streq r0, [sb], -lr, lsl #22\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000055 @ bl #0x174a38\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe24fc028 @ sub ip, pc, #0x28\n"
        ".inst 0xe7dcc006 @ ldrb ip, [ip, r6]\n"
        ".inst 0xe31c0001 @ tst ip, #1\n"
        ".inst 0x1b00003c @ blne #0x1749e8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0002 @ tst ip, #2\n"
        ".inst 0x1b000039 @ blne #0x1749e8\n"
        ".inst 0xe28bbb01 @ add fp, fp, #0x400\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe31c0004 @ tst ip, #4\n"
        ".inst 0x1b000035 @ blne #0x1749e8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0008 @ tst ip, #8\n"
        ".inst 0x1b000032 @ blne #0x1749e8\n"
        ".inst 0xe24bbb01 @ sub fp, fp, #0x400\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x0017ae2c, 252)
extern "C" __attribute__((naked)) void func_0017ae2c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3130102 @ tst r3, #0x80000000\n"
        ".inst 0x0a000027 @ beq #0x17aed4\n"
        ".inst 0xe0833003 @ add r3, r3, r3\n"
        ".inst 0xe2422001 @ sub r2, r2, #1\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe3a07000 @ mov r7, #0\n"
        ".inst 0xe3a08000 @ mov r8, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0xe3a0a000 @ mov sl, #0\n"
        ".inst 0xe3a0b000 @ mov fp, #0\n"
        ".inst 0xe280cf6e @ add ip, r0, #0x1b8\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe8ac0ff0 @ stm ip!, {r4, r5, r6, r7, r8, sb, sl, fp}\n"
        ".inst 0xe280c078 @ add ip, r0, #0x78\n"
        ".inst 0xeb000844 @ bl #0x17cfa0\n"
        ".inst 0xe04cc000 @ sub ip, ip, r0\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f92 @ add r4, r4, #0x248\n"
        ".inst 0xe35c007c @ cmp ip, #0x7c\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4b09 @ add r4, pc, #0x2400\n"
        ".inst 0xe2844f45 @ add r4, r4, #0x114\n"
        ".inst 0xe35c0084 @ cmp ip, #0x84\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xe28f4a02 @ add r4, pc, #0x2000\n"
        ".inst 0xe2844fd5 @ add r4, r4, #0x354\n"
        ".inst 0xe35c00a0 @ cmp ip, #0xa0\n"
        ".inst 0xd1a0f004 @ movle pc, r4\n"
        ".inst 0xea000852 @ b #0x17d010\n"
        ".inst 0x08010400 @ stmdaeq r1, {sl}\n"
        ".inst 0x05030c02 @ streq r0, [r3, #-0xc02]\n"
        ".inst 0x0d070f0a @ stceq p15, c0, [r7, #-0x28]\n"
        ".inst 0x06090b0e @ streq r0, [sb], -lr, lsl #22\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000055 @ bl #0x17b038\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe24fc028 @ sub ip, pc, #0x28\n"
        ".inst 0xe7dcc006 @ ldrb ip, [ip, r6]\n"
        ".inst 0xe31c0001 @ tst ip, #1\n"
        ".inst 0x1b00003c @ blne #0x17afe8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0002 @ tst ip, #2\n"
        ".inst 0x1b000039 @ blne #0x17afe8\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe31c0004 @ tst ip, #4\n"
        ".inst 0x1b000035 @ blne #0x17afe8\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe31c0008 @ tst ip, #8\n"
        ".inst 0x1b000032 @ blne #0x17afe8\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x00126230, 256)
extern "C" u32 __h18_lift_00126230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00126230");
extern "C" u32 __h18_lift_00126230(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r2;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00126324; }
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00126324; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { _cfg_wr32((r4 + 0x34u), r7); }
    if (Z) { goto L_00126278; }
    r1 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00126324; }
L_00126278:;
    r1 = r6;
    r0 = __h18_call_002aef6c(r0, r1, r2, r3);
    r2 = _cfg_rd16(r0);
    r1 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00126324; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = 0x1u;
    if (!Z) { _cfg_wr32((r4 + 0x34u), r6); }
    _cfg_wr32((r4 + 0x44u), r1);
    r0 = _cfg_rd16(r0);
    r5 = (~(0x0u));
    _cfg_wr32((r4 + 0x40u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x44u), r5); }
    if (Z) { goto L_00126324; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0xcu), r6); r4 = (r4 + 0xcu); }
    if (!Z) { _cfg_wr32((r4 + 0x38u), r5); }
    if (!Z) { goto L_00126324; }
    r5 = 0x433158u;
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0xcu), r7);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r1 = (r4) + (0x3cu);
    r0 = _cfg_rd32(r5);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x1u;
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00126318; }
    r4 = (r4) + (0x3cu);
    r0 = _cfg_rd32(r5);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x10000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002aeb78(r0, r1, r2, r3);
L_00126318:;
    { u32 _a = (r4 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c5ab8(r0, r1, r2, r3);
L_00126324:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b8f8, 260)
extern "C" u64 ui_func_002c615c(u32 numerator_bits, u32 denominator_bits);

static __attribute__((always_inline)) inline s32 input_bits_as_s32_0013b8f8(u32 bits) {
    return static_cast<s32>(bits);
}

static __attribute__((always_inline)) inline s32 input_divide_0013b8f8(
    u32 numerator_bits, s32 denominator) {
    const u64 quotient_remainder = ui_func_002c615c(
        numerator_bits, static_cast<u32>(denominator));
    return input_bits_as_s32_0013b8f8(static_cast<u32>(quotient_remainder));
}

extern "C" __attribute__((minsize)) s32 ui_func_0013b8f8(
    s16* output_x, s16* output_y, s32 sample_x, s32 sample_y,
    s32 calibration_a, s32 calibration_b) {
    const u32 x_bits = static_cast<u32>(sample_x);
    const u32 y_bits = static_cast<u32>(sample_y);
    const u32 calibration_a_bits = static_cast<u32>(calibration_a);
    const u32 calibration_b_bits = static_cast<u32>(calibration_b);
    const s32 delta = input_bits_as_s32_0013b8f8(
        calibration_b_bits - calibration_a_bits);

    s32 transformed_x;
    if (sample_x < 0) {
        const s32 negated_x = input_bits_as_s32_0013b8f8(0u - x_bits);
        transformed_x = negated_x > calibration_a
            ? input_bits_as_s32_0013b8f8(x_bits + calibration_a_bits) : 0;
    } else {
        transformed_x = calibration_a < sample_x
            ? input_bits_as_s32_0013b8f8(x_bits - calibration_a_bits) : 0;
    }

    s32 transformed_y;
    if (sample_y < 0) {
        const s32 negated_y = input_bits_as_s32_0013b8f8(0u - y_bits);
        transformed_y = negated_y > calibration_a
            ? input_bits_as_s32_0013b8f8(y_bits + calibration_a_bits) : 0;
    } else {
        transformed_y = calibration_a < sample_y
            ? input_bits_as_s32_0013b8f8(y_bits - calibration_a_bits) : 0;
    }

    const u32 transformed_x_bits = static_cast<u32>(transformed_x);
    const u32 transformed_y_bits = static_cast<u32>(transformed_y);
    const u32 radius_squared_bits = transformed_x_bits * transformed_x_bits
                                  + transformed_y_bits * transformed_y_bits;
    const u32 delta_squared_bits = static_cast<u32>(delta) * static_cast<u32>(delta);
    const s32 radius_squared = input_bits_as_s32_0013b8f8(radius_squared_bits);
    const s32 delta_squared = input_bits_as_s32_0013b8f8(delta_squared_bits);

    if (delta_squared > radius_squared) {
        *output_x = static_cast<s16>(static_cast<u16>(transformed_x));
        *output_y = static_cast<s16>(static_cast<u16>(transformed_y));
        return static_cast<s16>(static_cast<u16>(delta));
    }

    const u32 scaled_radius_bits = radius_squared_bits << 14;
    const s32 scaled_radius = input_bits_as_s32_0013b8f8(scaled_radius_bits);
    s32 magnitude = 0;
    if (scaled_radius > 0) {
        s32 power = 1;
        s32 shifted = scaled_radius;
        if (scaled_radius > 1) {
            do {
                power = input_bits_as_s32_0013b8f8(static_cast<u32>(power) << 1);
                shifted >>= 1;
            } while (shifted > power);
        }

        magnitude = power;
        for (;;) {
            const s32 quotient = input_divide_0013b8f8(scaled_radius_bits, magnitude);
            const u32 sum_bits = static_cast<u32>(quotient) + static_cast<u32>(magnitude);
            const s32 next = input_bits_as_s32_0013b8f8(sum_bits) >> 1;
            if (next >= magnitude) break;
            magnitude = next;
        }
    }

    const u32 scale_bits = static_cast<u32>(delta) << 7;
    const u32 x_numerator = transformed_x_bits * scale_bits;
    const s32 scaled_x = input_divide_0013b8f8(x_numerator, magnitude);
    *reinterpret_cast<u16*>(output_x) = static_cast<u16>(scaled_x);

    const u32 y_numerator = transformed_y_bits * scale_bits;
    const s32 scaled_y = input_divide_0013b8f8(y_numerator, magnitude);
    *reinterpret_cast<u16*>(output_y) = static_cast<u16>(scaled_y);
    return static_cast<s16>(static_cast<u16>(delta));
}

// DECOMP_FUNC(0x0019d8d0, 260)
extern "C" u32 __h18_lift_0019d8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019d8d0");
extern "C" u32 __h18_lift_0019d8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r7 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0x3u));
    s[16] = 0x0u;
    r1 = _cfg_rev32(r1);
    r1 = (r1) & ~(0xffu);
    r6 = (r1) | (r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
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
    if (Z) { goto L_0019d958; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0019d958:;
    r5 = (r5) + (0x8u);
    r3 = r6;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    s[4] = s[16];
    r2 = r3;
    r1 = r2;
    r0 = r1;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[1]));
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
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
    if (Z) { goto L_0019d9c4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_0019d9c4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001d2350, 260)
extern "C" u32 __h18_lift_001d2350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d2350");
extern "C" u32 __h18_lift_001d2350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r0 + 0x4cu));
    r8 = 0x5cu;
    r6 = _cfg_rd32((r0 + 0x24u));
    r0 = _cfg_rd32((r5 + 0x4cu));
    r1 = _cfg_rd32((r6 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r6 + 0xb8u)); }
    r0 = _cfg_rd32((r0 + 0x24u));
    r7 = (r1) * (r0);
    r1 = 0x1c2u;
    r0 = 0x41015cu;
    (void)_cfg_sub_f(r7, 0x12cu, N, Z, C, V);
    if (C && !Z) { r7 = 0x12cu; }
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r8;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = r8;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = (~(0x0u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r7);
    _cfg_wr32((r4 + 0x8u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x4cu));
    r7 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = ((r7) & 0xFFFFu);
    r1 = _cfg_rd32(r4);
    r2 = r6;
    r0 = __h18_call_00269404(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = _cfg_rd8((r4 + 0xeu));
    r1 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0xeu), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { goto L_001d2440; }
    r0 = _cfg_rd32((r5 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2430; }
    r0 = __h18_call_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r0);
L_001d2430:;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002e7c30(r0, r1, r2, r3);
    r0 = r4;
L_001d2440:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001ed17c, 260)
extern "C" u32 __h18_lift_001ed17c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_001ed17c");
extern "C" u32 __h18_lift_001ed17c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r0 = 0x0u;
    r7 = r1;
    r1 = 0x3u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r10 = r2;
    s[16] = _cfg_rd32((sp + 0x40u));
    s[17] = _cfg_rd32((sp + 0x4cu));
    r9 = _cfg_rd32((sp + 0x44u));
    r5 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0x330u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r8 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = 0x1c2b70u;
    r0 = __h18_call_002861f8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001ed26c; }
    r1 = 0x330u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = 0x134u;
    r1 = r7;
    r0 = (r4) + (0x64u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r7 = (r7) + (0x120u);
    r3 = (r4) + (0x54u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0xb0u;
    r1 = r10;
    r0 = (r4) + (0x198u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x248u), r8);
    _cfg_wr32((r4 + 0x24cu), s[17]);
    s[0] = _cfg_rd32((r4 + 0x1e4u));
    r0 = (~(0x0u));
    r1 = (r4) + (0x18u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = (r4) + (0xcu);
    r2 = (r4) + (0x30u);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x250u), r6);
    _cfg_wr8((r4 + 0x258u), r9);
    _cfg_wr32((r4 + 0x260u), r0);
    _cfg_wr32((r4 + 0x25cu), r0);
    _cfg_wr32(sp, r1);
    r1 = (r4) + (0x28u);
    r0 = (r4) + (0x198u);
    r0 = __h18_call_002915e4(r0, r1, r2, r3);
    r0 = (r4) + (0x300u);
    _cfg_wr32((r4 + 0x254u), s[16]);
    _cfg_wr16((r0 + 0x2eu), r5);
    _cfg_wr16((r0 + 0x2cu), r5);
L_001ed26c:;
    sp = (sp) + (0x18u);
    r0 = r4;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001f5eac, 260)
extern "C" u32 __h18_lift_001f5eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f5eac");
extern "C" u32 __h18_lift_001f5eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = (r1 << 17u);
    r0 = (r0 >> 17u);
    r8 = (r8 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r5 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001f5f30; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r5 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001f5f30; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001f5f30:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f5fa8; }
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
    r5 = (r1 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001f5fa8; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001f5fa8; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001f5fa8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001244e8, 264)
extern "C" u32 __h18_lift_001244e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001244e8");
extern "C" u32 __h18_lift_001244e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x465170u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r2 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0012453c; }
    r1 = _cfg_rd32((r2 + 0x18u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C) { goto L_0012453c; }
    r4 = (r2) + (0x74u);
    r6 = (r2) + (0x1cu);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002b3378(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0012453c:;
    r0 = _cfg_rd32((r2 + 0x80u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00124580; }
    r1 = _cfg_rd32((r2 + 0x84u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C) { goto L_00124580; }
    r4 = (r2) + (0xe0u);
    r6 = (r2) + (0x88u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002b3378(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00124580:;
    r0 = _cfg_rd32((r2 + 0xecu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001245b0; }
    r1 = _cfg_rd32((r2 + 0xf0u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    r0 = r5;
    if (C) { goto L_001245b0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r0;
    r0 = 0x4e4100u;
    return __h18_call_00138354(r0, r1, r2, r3);
L_001245b0:;
    r0 = _cfg_rd32((r2 + 0xf8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001245e0; }
    r1 = _cfg_rd32((r2 + 0xfcu));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    r0 = r5;
    if (C) { goto L_001245e0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r0;
    r0 = 0x4e411cu;
    return __h18_call_00138354(r0, r1, r2, r3);
L_001245e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00129b1c, 264)
extern "C" u32 __h18_lift_00129b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00129b1c");
extern "C" u32 __h18_lift_00129b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x1u;
    r4 = r0;
    _cfg_wr8((r0 + 0x77u), r5);
    r0 = _cfg_rd32((r0 + 0x2cu));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r2 = _cfg_rd32((r4 + 0x6cu));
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
    r0 = (r4) + (0x6cu);
    _cfg_wr8((r4 + 0x70u), r5);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r5 = 0x0u;
    r6 = (r4) + (0x6cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129b94; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r6, r5);
L_00129b94:;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0013af50(r0, r1, r2, r3);
    r0 = (r4) + (0x58u);
    /* nop/hint */
    r0 = __h18_call_0013aa8c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x34u), r5);
    _cfg_wr32((r4 + 0x5cu), r5);
    r0 = (r4) + (0x38u);
    _cfg_wr32((r4 + 0x60u), r5);
    r0 = __h18_call_001390c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r6 = (r4) + (0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129bf0; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r6, r5);
L_00129bf0:;
    _cfg_wr32((r4 + 0x10u), r5);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x18u), r5);
    _cfg_wr32((r4 + 0x1cu), r5);
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    r0 = r4;
    _cfg_wr32((r4 + 0x28u), r5);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00148660, 264)
extern "C" u32 __h18_lift_00148660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00148660");
extern "C" u32 __h18_lift_00148660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r0 = _cfg_rd32((r2 + 0x8u));
    r4 = r1;
    r1 = _cfg_rd32((r1 + 0x18u));
    r7 = 0x0u;
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r2) + (r0); }
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x10000001u, N, Z, C, V);
    if (Z) { goto L_001486f8; }
    (void)_cfg_sub_f(r0, 0x10000002u, N, Z, C, V);
    if (!Z) { goto L_00148760; }
    r0 = _cfg_rd32((r6 + 0x22cu));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00148760; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = _cfg_rd32((r6 + 0x164u));
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    _cfg_wr32((r1 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00150918(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x18u));
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00150320(r0, r1, r2, r3);
L_001486f8:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = _cfg_rd32((r6 + 0x164u));
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    _cfg_wr32((r1 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_002a4bac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = r4;
    r0 = __h18_call_001509b8(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x28u));
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00150654(r0, r1, r2, r3);
    r4 = (r4) + (0x68u);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r4 = 0x4652a0u;
    r2 = r5;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r5) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r4, r0);
L_00148760:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d298, 264)
extern "C" u32 __h18_lift_0015d298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015d298");
extern "C" u32 __h18_lift_0015d298(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d394; }
    r5 = (r4) + (0x1300u);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d394; }
    r0 = _cfg_rd16((r5 + 0x1au));
    r1 = 0x1u;
    r0 = (r1) & ~(r0);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x98u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d394; }
    r0 = (r0) + (0x1u);
    r6 = 0x0u;
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 16u)) >= 32u ? 0u : ((r0) >> (((r0 >> 16u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r1 = 0x2u; }
    _cfg_wr16((r5 + 0x1au), r0);
    if (Z) { _cfg_wr16((r5 + 0x1au), r1); }
    r0 = _cfg_rd16((r5 + 0x1au));
    r1 = (r0) & (0x1u);
    _cfg_wr16((r5 + 0x1cu), r1);
L_0015d308:;
    r0 = _cfg_rd16((r5 + 0x1cu));
    r1 = (r0) + ((r0 << 1u));
    r0 = (r6) & (0xffu);
    r1 = (r4) + ((r1 << 5u));
    r0 = (r1) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0x170u));
    r0 = 0x4e8568u;
    r0 = __h18_call_0015ed90(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0015d308; }
    r0 = _cfg_rd16((r5 + 0x1cu));
    r2 = 0x260u;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0x310u));
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x324u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015d388; }
    r1 = _cfg_rd16((r5 + 0x1cu));
    r2 = 0xa0u;
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r1 + 0x300u));
    r0 = __h18_call_0015e03c(r0, r1, r2, r3);
L_0015d388:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4e6f14u;
    return __h18_call_0015e010(r0, r1, r2, r3);
L_0015d394:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d5f4, 264)
extern "C" u32 __h18_lift_0015d5f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0015d5f4");
extern "C" u32 __h18_lift_0015d5f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r1 = 0x2u;
    r5 = 0x0u;
    _cfg_wr8((r4 + 0xdu), r1);
    _cfg_wr8((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr8((r4 + 0x6eu), r5);
    _cfg_wr8((r4 + 0x6fu), r5);
    r1 = _cfg_rd16((r0 + 0x1eu));
    r0 = (r0 + 0x1eu);
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r1) & ~(0x7fu);
    r1 = (r1) | (0x5u);
    _cfg_wr16(r0, r1);
    _cfg_wr32((r4 + 0x68u), s[1]);
    r0 = _cfg_rd16((r4 + 0x6cu));
    r1 = s[1];
    r0 = (r0) | (0x1u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x38u), r1);
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr32((r4 + 0x3cu), r1);
    _cfg_wr32((r4 + 0x44u), r0);
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x54u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = _cfg_rd16((r4 + 0x6cu));
    r0 = (r0) | (0x1u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = 0x7fd8u;
    r1 = _cfg_rd16((r4 + 0x6cu));
    _cfg_wr32((r4 + 0x20u), r0);
    r2 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x24u), s[1]);
    r0 = ((r2) & 0xFFFFu);
    r1 = (r0) | (0x2u);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xeu), r0);
    r0 = ((r1) & 0xFFFFu);
    r0 = (r0) | (0x20u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xfu), r0);
    r0 = _cfg_rd16((r4 + 0x6cu));
    r0 = (r0) | (0x4u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0x10u), r5);
    r0 = __h18_call_002a84bc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr16((r4 + 0x34u), r5);
    _cfg_wr16((r4 + 0x36u), r5);
    _cfg_wr16((r4 + 0x6u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00106f14, 268)
extern "C" u32 __h18_lift_00106f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00106f14");
extern "C" u32 __h18_lift_00106f14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0x44e3b0u;
    r6 = _cfg_rd8s(r4);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (!Z) { _cfg_wr8(r4, r5); }
    if (Z) { goto L_00106f48; }
    r0 = 0x3u;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002c14b8(r0, r1, r2, r3);
L_00106f48:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c1320(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x78u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r3 = (sp) + (0x4u);
    r2 = (sp) + (0x8u);
    r1 = 0x0u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_001101d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r7 = 0x44e368u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_00106fb4; }
    r0 = __h18_call_001105ac(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = _cfg_rd32(r7);
    r0 = r1;
    r0 = __h18_call_0011008c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00106fd0;
L_00106fb4:;
    /* nop */
    r0 = __h18_call_00110638(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = _cfg_rd32((sp + 0x8u));
    r3 = _cfg_rd32(r7);
    r1 = r2;
    r0 = __h18_call_001103bc(r0, r1, r2, r3);
L_00106fd0:;
    { u32 _a = (r4 + 0x90u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x0u;
    r2 = r3;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r3;
    r0 = r3;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00107010; }
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002c0efc(r0, r1, r2, r3);
L_00107010:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120f50, 268)
extern "C" u32 __h18_lift_00120f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00120f50");
extern "C" u32 __h18_lift_00120f50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r5 = r2;
    r6 = (r2) + (r3);
    r0 = r1;
    r0 = __h18_call_00141924(r0, r1, r2, r3);
    r8 = 0x4u;
    r0 = (r8) + ((r0 << 2u));
    r0 = (r0) + (r5);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r0 = (r0) - (r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = r5;
    r6 = 0x0u;
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_00121058; }
    r0 = r7;
    _cfg_wr32((r4 + 0x218u), r2);
    r0 = __h18_call_00141924(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x218u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r1, r0);
    r2 = _cfg_rd32((r4 + 0x218u));
    if (Z) { goto L_00121010; }
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x4u), r6); }
    r2 = _cfg_rd32((r4 + 0x218u));
    r1 = 0x0u;
    if (Z) { r1 = 0x1u; }
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C || Z) { goto L_00121010; }
L_00120fdc:;
    r2 = _cfg_rd32((r4 + 0x218u));
    r3 = (r8) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x2u);
    _cfg_wr32((r2 + r3), r6);
    r2 = _cfg_rd32((r4 + 0x218u));
    r3 = (r8) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r2 + r3), r6);
    r2 = _cfg_rd32((r4 + 0x218u));
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_00120fdc; }
L_00121010:;
    r1 = r7;
    r0 = (r4) + (0xcu);
    _cfg_wr32((r0 + 0x4u), r1);
    /* nop */
    /* nop */
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x5u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x31u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = r0;
    _cfg_wr32((r0 + 0x10u), r4);
    r0 = r5;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = 0x1u;
L_00121058:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015080c, 268)
extern "C" u32 __h18_lift_0015080c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0015080c");
extern "C" u32 __h18_lift_0015080c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = r3;
    r6 = r2;
    r9 = r0;
    r0 = _cfg_rd32((sp + 0x24u));
    r10 = r1;
    r1 = (r2) - (0x1400u);
    r1 = _cfg_sub_f(r1, 0x6u, N, Z, C, V);
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((sp + 0x20u));
    r2 = 0x1u;
    r1 = (r1) + (0x1fu);
    r7 = (r1) & ~(0x1fu);
    r1 = (r3) + (0x8u);
    if (Z) { r2 = 0x4u; }
    r1 = (r1) * (r5);
    r4 = (r1) * (r2);
    r8 = (r7) + (r4);
    r1 = (r8) + (r4);
    _cfg_wr32(r0, r1);
    r1 = r4;
    r0 = r7;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r2 = _cfg_rd32((r9 + 0x34u));
    r1 = 0x1u;
    r0 = 0x0u;
    r2 = ((r2 << 3u)) - (r2);
    r2 = (r9) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x38u), r10);
    r2 = _cfg_rd32((r9 + 0x34u));
    r2 = ((r2 << 3u)) - (r2);
    r2 = (r9) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r6);
    r2 = _cfg_rd32((r9 + 0x34u));
    r2 = ((r2 << 3u)) - (r2);
    r2 = (r9) + ((r2 << 2u));
    _cfg_wr8((r2 + 0x40u), r5);
    r2 = _cfg_rd32((r9 + 0x34u));
    r2 = ((r2 << 3u)) - (r2);
    r2 = (r9) + ((r2 << 2u));
    _cfg_wr8((r2 + 0x41u), r1);
    r1 = _cfg_rd32((r9 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r9) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x44u), r7);
    r1 = _cfg_rd32((r9 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r9) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x48u), r8);
    r1 = _cfg_rd32((r9 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r9) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x4cu), r0);
    r1 = _cfg_rd32((r9 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r9) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x50u), r0);
    r0 = _cfg_rd32((r9 + 0x34u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x34u), r0);
    r1 = ((r0 << 3u)) - (r0);
    r0 = (r9) + ((r1 << 2u));
    r0 = (r0) + (0x1cu);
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

// DECOMP_FUNC(0x00106e04, 272)
extern "C" u32 __h18_lift_00106e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00106e04");
extern "C" u32 __h18_lift_00106e04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = 0x44e3b0u;
    r5 = _cfg_rd8s(r4);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (!Z) { _cfg_wr8(r4, r6); }
    if (Z) { goto L_00106e38; }
    r0 = 0x3u;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002c14b8(r0, r1, r2, r3);
L_00106e38:;
    /* nop */
    r0 = __h18_call_0011d1d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00106e5c; }
    r0 = __h18_call_002c14a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00106ec4; }
L_00106e5c:;
    r0 = 0x0u;
    r0 = __h18_call_0011d1e0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c1494(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00106e8c; }
    r0 = __h18_call_002c1494(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00106ea8; }
L_00106e8c:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c1320(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x78u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
L_00106ea8:;
    /* nop */
    r0 = __h18_call_001105ac(r0, r1, r2, r3);
    r0 = 0x44e368u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    r0 = r1;
    r0 = __h18_call_0011008c(r0, r1, r2, r3);
L_00106ec4:;
    { u32 _a = (r4 + 0x90u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x0u;
    r2 = r3;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r3;
    r0 = r3;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00106f04; }
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002c0efc(r0, r1, r2, r3);
L_00106f04:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012d99c, 272)
extern "C" u32 __h18_lift_0012d99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d99c");
extern "C" u32 __h18_lift_0012d99c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r6 = r2;
    r2 = (sp) + (0x18u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x16cu);
    _cfg_wr32(r0, r2);
    r2 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r6 << 16u);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0x10u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012da84; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r5 = (r5 + 0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012da50; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012da50:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r0 = __h18_call_002b43b0(r0, r1, r2, r3);
L_0012da84:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0xccu);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001555e4, 272)
extern "C" u32 __h18_lift_001555e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001555e4");
extern "C" u32 __h18_lift_001555e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[408];
    _cfg_zero_sp(sp_buf, 408u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 408));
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
    r4 = r3;
    r10 = r1;
    r11 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x114u);
    r0 = (sp) + (0x148u);
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd8(r3);
    (void)_cfg_sub_f(r0, 0x2fu, N, Z, C, V);
    if (Z) { goto L_001556cc; }
    r0 = r3;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = (r6) + (r0);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { goto L_001556e8; }
    r0 = (r0) + (0x1u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    r2 = (sp) + (0x10u);
    r12 = 0x100u;
    r1 = (r5) + (0x8u);
    r3 = r9;
    if (C) { goto L_00155660; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00155690; }
L_00155660:;
    r7 = (r12) - (0x1u);
L_00155664:;
    r8 = _cfg_rd8(r1);
    r3 = (r3) + (0x1u);
    _cfg_wr8(r2, r8);
    r2 = (r2 + 0x1u);
    r8 = _cfg_rd8((r1 + 0x1u));
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155690; }
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C || Z) { r8 = r7; }
    if (C && !Z) { r8 = r0; }
    (void)_cfg_sub_f(r8, r3, N, Z, C, V);
    if (C && !Z) { goto L_00155664; }
L_00155690:;
    r8 = (sp) + (0x10u);
    r7 = r4;
    r4 = (r6) + (0x1u);
    r0 = r8;
    _cfg_wr8(r2, r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C) { r4 = (0xffu) - (r0); }
    r2 = r4;
    r1 = r7;
    r0 = r8;
    r0 = __h18_call_002a23d8(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    _cfg_wr8((sp + 0x10fu), r9);
L_001556cc:;
    r2 = r11;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r1 = r10;
    r0 = _cfg_rd32(r5);
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001556e8:;
    sp = (sp) + (0x114u);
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

// DECOMP_FUNC(0x001ed5c0, 272)
extern "C" u32 __h18_lift_001ed5c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ed5c0");
extern "C" u32 __h18_lift_001ed5c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44d1b0u;
    r4 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed5ec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ed65c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001ed6c0; }
    goto L_001ed698;
L_001ed5ec:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ed614; }
    r0 = _cfg_rd16((r4 + 0x8u));
    r1 = 0x3e7u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r0 = (r0) + (0x1u); }
    if (C && !Z) { _cfg_wr16((r4 + 0x8u), r0); }
L_001ed614:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (0x1u); }
    if (!Z) { _cfg_wr16((r4 + 0x8u), r0); }
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ed6c0; }
    r0 = _cfg_rd16((r4 + 0x8u));
    r0 = __h18_call_0026df40(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_001ed6c0;
L_001ed65c:;
    /* nop */
    r0 = __h18_call_001a1558(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001ed6c0; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_001ed6c0;
L_001ed698:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed6c0; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001ed6c0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105080, 276)
extern "C" u32 __h18_lift_00105080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_00105080");
extern "C" u32 __h18_lift_00105080(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r2 = r5;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { r0 = r5; }
    if (Z) { goto L_00105184; }
    r0 = 0x409354u;
    r1 = 0x5du;
    r0 = r0;
    r7 = 0x1u;
    r1 = 0x100u;
    r3 = 0x104u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r6 = 0x44ea28u;
    r2 = 0x104u;
    r1 = r4;
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = 0x409354u;
    r1 = 0x62u;
    r0 = r0;
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x100u;
    r2 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x100u));
    r0 = (r0) + ((r0 << 1u));
    r3 = (((r0 << 3u)) >= 32u ? 0u : ((r3) << (((r0 << 3u)) & 31u)));
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    r2 = _cfg_rd32((r6 + 0x4u));
    r1 = (r4) + (0x104u);
    r0 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x100u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x0u; }
    if (Z || (N != V)) { goto L_00105178; }
L_00105130:;
    r2 = _cfg_rd32(r6);
    r12 = (r0) + ((r0 << 1u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + (r12 << 3u)), r3);
    r2 = (r2 + (r12 << 3u));
    _cfg_wr32((r2 + 0x4u), r3);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((r2 + 0x8u), r12);
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r2 + 0xcu), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r2 + 0x10u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (0x60u);
    _cfg_wr32((r2 + 0x14u), r12);
    r2 = _cfg_rd32((r6 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x100u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00105130; }
L_00105178:;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r5;
L_00105184:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146e08, 276)
// DECOMP_FUNC(0x00146e08, 276)
extern "C" u32 __h18_lift_00146e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146e08");
extern "C" u32 __h18_lift_00146e08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0xeu));
    r6 = 0x1u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146e8c; }
    _cfg_wr8((r4 + 0xfu), r5);
    r2 = _cfg_rd32((r4 + 0x18u));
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
    r0 = (r4) + (0x18u);
    _cfg_wr8((r4 + 0x1cu), r6);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r7 = (r4) + (0x18u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146e7c; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r7, r5);
L_00146e7c:;
    _cfg_wr8((r4 + 0xeu), r5);
    __sync_synchronize();
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
L_00146e8c:;
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146f10; }
    _cfg_wr8((r4 + 0xdu), r5);
    r2 = _cfg_rd32((r4 + 0x10u));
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
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = (r4) + (0x10u);
    _cfg_wr8((r4 + 0x14u), r6);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r7 = (r4) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146ef0; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r7, r5);
L_00146ef0:;
    r0 = 0x4e8510u;
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x28u), r5);
    r1 = (~(0x0u));
    _cfg_wr8((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x3cu), r1);
    _cfg_wr8(r0, r6);
    _cfg_wr8((r4 + 0xcu), r5);
L_00146f10:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db988, 280)
extern "C" u32 __h18_lift_001db988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db988");
extern "C" u32 __h18_lift_001db988(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x4096acu;
    sp = (sp) - (0x24u);
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r3;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (sp) + (0xcu);
    r8 = r1;
    r9 = sp;
    r6 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    if (N == V) { goto L_001db9fc; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001db9fc; }
    r2 = r1;
    r1 = 0x4096c4u;
    r0 = r9;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dba84; }
L_001db9e4:;
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd8((r9 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001db9e4; }
    r6 = r4; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_001dba84; }
L_001db9fc:;
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0xau; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r2 = r8;
    if (Z) { goto L_001dba28; }
    r1 = 0x4096c8u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001dba34;
L_001dba28:;
    r1 = 0x4096d0u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_001dba34:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001dba84; }
    r0 = (0xau) - (r4);
    r0 = (r0) + (r9);
    r3 = (sp) + (0xcu);
L_001dba48:;
    r2 = _cfg_rd8s(r0);
    r1 = 0xau;
    r12 = (r2) - (0x30u);
    (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V);
    if (!C || Z) { r1 = r12; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dba78; }
    r1 = (r3) + ((r1 << 1u));
    r2 = _cfg_rd8(r1);
    _cfg_wr8(r5, r2);
    r5 = (r5 + 0x1u);
    r1 = _cfg_rd8((r1 + 0x1u));
    _cfg_wr8(r5, r1);
    r5 = (r5 + 0x1u);
L_001dba78:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_001dba48; }
L_001dba84:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x001e1000, 280)
extern "C" u32 __h18_lift_001e1000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001e1000");
extern "C" u32 __h18_lift_001e1000(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r4 + 0x258u), r1);
    _cfg_wr8((r4 + 0x25eu), r0);
    _cfg_wr8((r4 + 0x25cu), r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x25du), r2);
    if (Z) { goto L_001e1030; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e10a0; }
    goto L_001e1104;
L_001e1030:;
    r1 = 0x29u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x9u;
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001e1104;
L_001e10a0:;
    r1 = 0x2au;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001e1104:;
    r4 = (r4) + (0x250u);
    r0 = 0x0u;
    r1 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00132904, 284)
extern "C" u32 __h18_lift_00132904(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00132904");
extern "C" u32 __h18_lift_00132904(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r7 = r0;
    r8 = r1;
    r11 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = (sp) + (0x54u);
    r5 = _cfg_rd32((sp + 0x50u));
    r6 = _cfg_rd32((sp + 0x5cu));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132a10; }
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = (r5) + (0x24u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r1) + (r0); }
    r1 = _cfg_rd32((r5 + 0x24u));
    if (Z) { r4 = r9; }
    r0 = (r5) + (0x24u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r5 + 0x20u));
    if (Z) { r0 = r9; }
    r0 = (r0) + ((r1 << 2u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { r10 = 0x1u; }
    if (Z) { goto L_00132a10; }
L_00132974:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001329b0; }
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = 0x0u;
    r2 = r11;
    r1 = r8;
    r0 = r7;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x10u), r10);
    r0 = __h18_call_002aad14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001329e8;
L_001329b0:;
    r0 = _cfg_rd32(r4);
    r1 = (sp) + (0x4u);
    r2 = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((sp + 0x28u));
    r1 = r2;
    r0 = r7;
    _cfg_wr32((sp + 0x10u), r9);
    _cfg_wr32((sp + 0xcu), r10);
    r0 = __h18_call_002aad14(r0, r1, r2, r3);
L_001329e8:;
    r12 = _cfg_rd32((r5 + 0x24u));
    r2 = _cfg_rd32((r5 + 0x20u));
    r0 = (r5) + (0x24u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r9; }
    r4 = (r4) + (0x4u);
    r0 = (r0) + ((r2 << 2u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00132974; }
L_00132a10:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0014cd44, 288)
extern "C" u32 __h18_lift_0014cd44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0014cd44");
extern "C" u32 __h18_lift_0014cd44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x0u;
    s[5] = 0x3f800000u;
    r2 = 0x0u;
L_0014cd50:;
    r1 = (r0) + (0xcu);
    r1 = (r1) + ((r2 << 2u));
    r3 = (r2) + ((r2 << 1u));
    s[2] = _cfg_rd32(r1);
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[3] = _cfg_rd32((r1 + 0x18u));
    r1 = (r0) + ((r3 << 2u));
    r3 = (r1) + (0x60u);
    _cfg_wr32((r1 + 0x60u), s[2]);
    _cfg_wr32((r1 + 0x64u), s[0]);
    _cfg_wr32((r1 + 0x68u), s[3]);
    s[0] = _cfg_rd32((r1 + 0x60u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[2] = _cfg_rd32((r3 + 0x4u)); }
    if (Z) { _cfg_vcmp_f(s[2], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[2] = _cfg_rd32((r3 + 0x8u)); }
    if (Z) { _cfg_vcmp_f(s[2], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_0014ce58; }
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_rd32((r3 + 0x8u));
    r1 = (r1) + (0x60u);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[6] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    r1 = _b + 4u;
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    if (N != V) { goto L_0014cd50; }
    r1 = (r0) + (0x60u);
    s[0] = _cfg_rd32((r0 + 0x30u));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x3cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x44u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[0] = _cfg_rd32((r0 + 0x34u));
    s[2] = _cfg_rd32((r0 + 0x6cu));
    s[1] = _cfg_rd32((r0 + 0x70u));
    s[3] = _cfg_rd32((r0 + 0x74u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x48u), s[2]);
    _cfg_wr32((r0 + 0x4cu), s[1]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[2] = _cfg_rd32((r0 + 0x78u));
    s[1] = _cfg_rd32((r0 + 0x7cu));
    s[3] = _cfg_rd32((r0 + 0x80u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x54u), s[2]);
    _cfg_wr32((r0 + 0x58u), s[1]);
    _cfg_wr32((r0 + 0x5cu), s[0]);
L_0014ce58:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014fce8, 288)
extern "C" u32 __h18_lift_0014fce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fce8");
extern "C" u32 __h18_lift_0014fce8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x54u);
    r6 = r0;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_00147cf8(r0, r1, r2, r3);
    r7 = 0x44e3b0u;
    r0 = r6;
    { u32 _a = (r7 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00147d5c(r0, r1, r2, r3);
    r5 = 0x4c642cu;
    r0 = _cfg_rd32((sp + 0x38u));
    r4 = 0x0u;
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((r5 + 0x1cu), r0);
    { u32 _a = (sp + 0x30u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x4u), r0); }
    r0 = 0x4c642cu;
    if (Z) { _cfg_wr8((r5 + 0x4u), r4); }
    r0 = __h18_call_0014809c(r0, r1, r2, r3);
    r7 = (r7) + (0x90u);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0x1cu), r4);
    _cfg_wr8((sp + 0x20u), r4);
    _cfg_wr32((sp + 0x24u), r4);
    _cfg_wr8((sp + 0x28u), r4);
    { u32 _b = r7;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x8u);
    r2 = 0x4c642cu;
    r0 = r6;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = 0x2u;
    r3 = 0x44e368u;
    r3 = _cfg_rd32(r3);
    _cfg_wr32(sp, r3);
    r3 = 0x20u;
    r0 = __h18_call_002b5820(r0, r1, r2, r3);
    r1 = (sp) + (0x4u);
    r0 = r6;
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_00147ee8(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r5);
    r3 = 0x3u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00153990(r0, r1, r2, r3);
    r2 = 0x4c642cu;
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = (sp) + (0x30u);
    r0 = __h18_call_002a2afc(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a3438(r0, r1, r2, r3);
    r0 = 0x4c642cu;
    r1 = 0x20u;
    r0 = __h18_call_001481e4(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a3438(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014fdf0; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32((sp + 0x24u), r4);
L_0014fdf0:;
    sp = (sp) + (0x54u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015b498, 288)
extern "C" u32 __h18_lift_0015b498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015b498");
extern "C" u32 __h18_lift_0015b498(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x18u));
    r0 = (r0) & ~(0x40u);
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = (r0) & ~(0x200u);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x288u));
    r0 = (r0 + 0x288u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_0015d85c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) & ~(0x80u);
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x284u));
    r0 = (r0 + 0x284u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b524; }
    r1 = _cfg_rd32(r0);
    r2 = 0x80000001u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = 0x0u; }
L_0015b524:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x1cu), r6); }
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    r7 = 0x274u;
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) & ~(0x100u);
    _cfg_wr32((r1 + 0x18u), r0);
L_0015b548:;
    r0 = _cfg_rd32(r5);
    r1 = (r7) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + r1));
    r0 = (r0 + r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_0015d828(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0015b548; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x280u));
    r0 = (r0 + 0x280u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r6; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015b5b4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x280u));
    r0 = (r0 + 0x280u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    r0 = sp;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_0015d828(r0, r1, r2, r3);
L_0015b5b4:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00190890, 288)
extern "C" u32 __h18_lift_00190890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00190890");
extern "C" u32 __h18_lift_00190890(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    sp = (sp) - (0x8u);
    r0 = 0x43dd38u;
    s[0] = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0xcu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_00190998; }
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
    if (Z) { goto L_00190918; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_00190918:;
    s[0] = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10cu;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r8);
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
    if (Z) { goto L_00190980; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_00190980:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    s[0] = 0x3f800000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002bf710(r0, r1, r2, r3);
L_00190998:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0010d24c, 292)
extern "C" u32 __h18_lift_0010d24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010d24c");
extern "C" u32 __h18_lift_0010d24c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    r5 = r2;
    r6 = 0x0u;
    if (!Z) { goto L_0010d364; }
    r2 = 0x4e1f68u;
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r4 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d364; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d290; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0010d2d8; }
    goto L_0010d324;
L_0010d290:;
    r0 = _cfg_rd8((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_0010d324; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d2b8; }
    r0 = __h18_call_001220ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0010d324; }
L_0010d2b8:;
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00121394(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0xcu));
    r0 = (r0) | (0x14u);
    goto L_0010d320;
L_0010d2d8:;
    r0 = _cfg_rd8((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_0010d324; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d340; }
    r0 = __h18_call_001220ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0010d324; }
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00121394(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0xcu));
    r0 = (r0) & ~(0x4u);
    r0 = (r0) | (0x20u);
L_0010d320:;
    _cfg_wr8((r4 + 0xcu), r0);
L_0010d324:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010d340; }
    r0 = __h18_call_001220d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z && (N == V)) { goto L_0010d364; }
L_0010d340:;
    r0 = _cfg_rd8((r4 + 0xcu));
    r6 = 0x1u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = (r0) & ~(0x10u); }
    if (!Z) { _cfg_wr8((r4 + 0xcu), r0); }
    r0 = (r0) & (0xffu);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = (r0) & ~(0x20u); }
    if (!Z) { _cfg_wr8((r4 + 0xcu), r0); }
L_0010d364:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d7e0, 296)
extern "C" u32 __h18_lift_0014d7e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0014d7e0");
extern "C" u32 __h18_lift_0014d7e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r6 = r0;
    r7 = r1;
    r9 = r2;
    { u32 _a = (sp + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r2 = 0x1u;
    r8 = ((r3 << 3u)) - (r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014d830; }
    r0 = _cfg_rd32((r6 + 0x18u));
    r1 = r4;
    r0 = (r0) + ((r8 << 2u));
L_0014d810:;
    r3 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0014d824; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
L_0014d824:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1cu);
    if (!Z) { goto L_0014d810; }
L_0014d830:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d900; }
    r1 = 0x42454344u;
    r2 = (r5) + (0x4u);
    r0 = 0x10000u;
    _cfg_wr32(r5, r1);
    _cfg_wr32((r5 + 0xcu), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r10 = 0x1u;
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = r9;
    r1 = (r0) + (r7);
    r0 = (r5) + (0x10u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x18u));
    r0 = ((r4 << 3u)) - (r4);
    r5 = (r5) + (r9);
    r2 = (r0 << 2u);
    r0 = (r5) + (0x10u);
    r1 = (r1) + ((r8 << 2u));
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r2 = (r5) + (0x10u);
    r0 = 0x0u;
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_0014d900; }
L_0014d898:;
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0014d8e8; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d8d4; }
    r5 = (r2) + (0x4u);
    r3 = _cfg_rd32((r6 + 0x4u));
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r10 = 0x0u;
    r3 = (r3) + (r7);
    r3 = (r3) - (r5);
    r5 = (r2) + (0x4u);
    r3 = (r12) - (r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_0014d8e8;
L_0014d8d4:;
    r12 = _cfg_rd32((r6 + 0x4u));
    r3 = _cfg_rd32((r2 + 0x4u));
    r12 = (r12) + (r7);
    r3 = (r3) - (r12);
    _cfg_wr32((r2 + 0x4u), r3);
L_0014d8e8:;
    _cfg_wr8((r2 + 0x1u), r1);
    r0 = (r0) + (0x1u);
    _cfg_wr8((r2 + 0x2u), r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    r2 = (r2) + (0x1cu);
    if (N != V) { goto L_0014d898; }
L_0014d900:;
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

// DECOMP_FUNC(0x001e1318, 296)
extern "C" u32 __h18_lift_001e1318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e1318");
extern "C" u32 __h18_lift_001e1318(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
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
    if (Z) { goto L_001e1380; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001e1380:;
    r0 = _cfg_rd32(r5);
    s[0] = 0x3ea8f5c3u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x1u;
    r1 = (~(0x7u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x2u;
    r2 = 0x1ffb8u;
    r0 = s[0];
    r3 = (r0) - (0x38u);
    r0 = r1;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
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
    if (Z) { goto L_001e1410; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_001e1410:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0010ec6c, 300)
extern "C" u32 __h18_lift_0010ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010ec6c");
extern "C" u32 __h18_lift_0010ec6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r1;
    r0 = 0x4e39e0u;
    r4 = (r0) + (0x0u);
    r1 = _cfg_rd32((r0 + 0x14u));
    r5 = (r0) + (0x2cu);
    r6 = (r0) + (0x58u);
    r0 = (r1) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (N != V) { r0 = (r0) - (0x1u); }
    r0 = (r4) + ((r0 << 2u));
    r7 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x400u;
    r0 = __h18_call_002c2a2c(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002c27ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r5 + 0x4u)); }
    if (N != V) { r0 = (r0) - (0x1u); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r5) + ((r0 << 2u)); }
    if (Z) { r0 = (r4) + ((r0 << 2u)); }
    r7 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x410u;
    r0 = __h18_call_002c2a2c(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002c27ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r6 + 0x4u)); }
    if (N != V) { r0 = (r0) - (0x1u); }
    r0 = (r6) + ((r0 << 2u));
    r7 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x401u;
    r0 = __h18_call_002c2a2c(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002c27ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ed44; }
    r0 = __h18_call_002bc3c8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002bc304(r0, r1, r2, r3);
    r1 = r9;
    r0 = r5;
    r0 = __h18_call_002bc304(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bc304(r0, r1, r2, r3);
L_0010ed44:;
    r0 = 0x402u;
    r0 = __h18_call_001234dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r1);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x14u), r1);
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

// DECOMP_FUNC(0x0015d6fc, 300)
extern "C" u32 __h18_lift_0015d6fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d6fc");
extern "C" u32 __h18_lift_0015d6fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r12 = 0x0u;
    r3 = _cfg_rd32(r1);
    r4 = 0x801f0144u;
    r2 = _cfg_rd32((r1 + 0x4u));
    r5 = (r3) & (0x80000000u); _cfg_logic_f(r5, N, Z);
    r6 = (r3 << 9u);
    r7 = (r3 << 1u);
    r6 = (r6 >> 9u);
    if (!Z) { r5 = 0x8000u; }
    r3 = (r3) & ~(0x80000000u); _cfg_logic_f(r3, N, Z);
    r7 = (r7 >> 24u);
    if (Z) { r6 = (r6 >> 13u); }
    if (Z) { goto L_0015d74c; }
    r3 = _cfg_sub_f(r7, 0x70u, N, Z, C, V);
    r6 = (r6 >> 13u);
    if (N) { goto L_0015d758; }
    (void)_cfg_sub_f(r3, 0x1fu, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0x7c00u; }
    if (!Z && (N == V)) { goto L_0015d758; }
L_0015d74c:;
    r7 = (r3) & (0x1fu);
    r3 = (r6) | (r5);
    r5 = (r3) | ((r7 << 10u));
L_0015d758:;
    r6 = (r2 << 1u);
    r3 = (r2) & (0x80000000u); _cfg_logic_f(r3, N, Z);
    r7 = (r6 >> 24u);
    r6 = (r2 << 9u);
    if (!Z) { r3 = 0x8000u; }
    r6 = (r6 >> 9u);
    r2 = (r2) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    r5 = ((r5) & 0xFFFFu);
    if (Z) { r6 = (r6 >> 13u); }
    if (Z) { goto L_0015d798; }
    r2 = _cfg_sub_f(r7, 0x70u, N, Z, C, V);
    r6 = (r6 >> 13u);
    if (N) { goto L_0015d7a4; }
    (void)_cfg_sub_f(r2, 0x1fu, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x7c00u; }
    if (!Z && (N == V)) { goto L_0015d7a4; }
L_0015d798:;
    r7 = (r2) & (0x1fu);
    r2 = (r6) | (r3);
    r3 = (r2) | ((r7 << 10u));
L_0015d7a4:;
    r2 = (r5) | ((r3 << 16u));
    r3 = (r4) + ((r0 << 4u));
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = (r0 << 1u);
    if (!Z) { r1 = 0x8000u; }
    r5 = (r4 >> 24u);
    r4 = (r0 << 9u);
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r4 = (r4 >> 9u);
    if (Z) { r4 = (r4 >> 13u); }
    if (Z) { goto L_0015d7ec; }
    r0 = _cfg_sub_f(r5, 0x70u, N, Z, C, V);
    r4 = (r4 >> 13u);
    if (N) { goto L_0015d7f8; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7c00u; }
    if (!Z && (N == V)) { goto L_0015d7f8; }
L_0015d7ec:;
    r5 = (r0) & (0x1fu);
    r0 = (r4) | (r1);
    r1 = (r0) | ((r5 << 10u));
L_0015d7f8:;
    r4 = 0x4652a0u;
    r0 = ((r1) & 0xFFFFu);
    r1 = _cfg_rd32(r4);
    r6 = (r1) + (0x8u);
    r5 = (r1) + (0x10u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r4, r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f5fb0, 300)
extern "C" u32 __h18_lift_001f5fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f5fb0");
extern "C" u32 __h18_lift_001f5fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dd68u;
    r2 = _cfg_rd16(r6);
    r1 = _cfg_rd16(r1);
    r4 = _cfg_rd32(r0);
    r0 = (r4) + ((r2 << 2u));
    r3 = (r4) + ((r1 << 2u));
    r0 = (r0) + (0x7000u);
    r3 = (r3) + (0x7000u);
    r0 = (r0) + (0x8a0u);
    r3 = (r3) + (0x8a0u);
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r3);
    r0 = _cfg_sub_f(r0, r3, N, Z, C, V);
    if (!Z) { goto L_001f60d4; }
    r0 = (r4) + ((r2 << 3u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x390u));
    r0 = (r0 << 17u);
    r8 = (r1 << 17u);
    r0 = (r0 >> 17u);
    r8 = (r8 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r5 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001f605c; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r5 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001f605c; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001f605c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f60d4; }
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
    r5 = (r1 >> 17u);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001f60d4; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001f60d4; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001f60d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00118e3c, 304)
extern "C" u32 __h18_lift_00118e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00118e3c");
extern "C" u32 __h18_lift_00118e3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00118f64; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r8 = 0x0u;
    r4 = r8;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00118ef0; }
L_00118e6c:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00118ee0; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002b756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00118ee0; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002b755c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x4u));
    if (!Z) { goto L_00118ed8; }
    r1 = 0x1u;
    r0 = __h18_call_002b7510(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    /* nop/hint */
    r0 = __h18_call_00126628(r0, r1, r2, r3);
    r0 = (r0) & (0xffu);
    /* nop/hint */
    r0 = __h18_call_002c0110(r0, r1, r2, r3);
    r8 = 0x1u;
    /* nop/hint */
    goto L_00118ee0;
L_00118ed8:;
    r1 = 0x0u;
    r0 = __h18_call_002b7510(r0, r1, r2, r3);
L_00118ee0:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00118e6c; }
L_00118ef0:;
    r4 = 0x0u;
L_00118ef4:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x34u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00118f54; }
    r0 = _cfg_rd32((r6 + 0x34u));
    r0 = __h18_call_001260a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x34u));
    if (!Z) { goto L_00118f4c; }
    r1 = 0x1u;
    r0 = __h18_call_002b74c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x34u));
    /* nop/hint */
    r0 = __h18_call_00126638(r0, r1, r2, r3);
    r0 = (r0) & (0xffu);
    /* nop/hint */
    r0 = __h18_call_002c0110(r0, r1, r2, r3);
    r8 = 0x1u;
    /* nop/hint */
    goto L_00118f54;
L_00118f4c:;
    r1 = 0x0u;
    r0 = __h18_call_002b74c4(r0, r1, r2, r3);
L_00118f54:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_00118ef4; }
    r0 = r8;
L_00118f64:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00112268, 308)
extern "C" u32 __h18_lift_00112268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00112268");
extern "C" u32 __h18_lift_00112268(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x4655f0u;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011238c; }
    r0 = 0x4655c0u;
    r5 = 0x44e334u;
    r6 = 0x0u;
    r9 = _cfg_rd32(r0);
L_0011228c:;
    r0 = _cfg_rd32(r8);
    r4 = _cfg_rd32((r0 + (r6 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011234c; }
L_0011229c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001122b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00112344; }
    goto L_001122fc;
L_001122b8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001122ec; }
    r0 = r4;
    r0 = __h18_call_00123aac(r0, r1, r2, r3);
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112344; }
    r3 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001122ec:;
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112344; }
    goto L_00112330;
L_001122fc:;
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112324; }
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112344; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112324:;
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112344; }
L_00112330:;
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112344:;
    r4 = r7; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_0011229c; }
L_0011234c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x200u, N, Z, C, V);
    if (N != V) { goto L_0011228c; }
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011237c; }
    r0 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x100u;
    r3 = _cfg_rd32((r0 + 0x800u));
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_0011237c:;
    r0 = 0x0u;
    _cfg_wr32((r9 + 0x5dcu), r0);
    _cfg_wr32((r9 + 0x5d8u), r0);
    _cfg_wr32(r8, r0);
L_0011238c:;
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

// DECOMP_FUNC(0x00120784, 308)
extern "C" u32 __h18_lift_00120784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00120784");
extern "C" u32 __h18_lift_00120784(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r2;
    r4 = 0x0u;
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001207ac; }
    r0 = _cfg_rd32(r5);
    r2 = 0x400000a2u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r5 = 0x0u; }
L_001207ac:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001208ac; }
    r2 = _cfg_rd32((r5 + 0x118u));
    r0 = (r5) + (0x118u);
    r8 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001207e0; }
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_001207e0:;
    r7 = r1;
    r0 = __h18_call_002b5318(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x118u));
    r6 = r0;
    r0 = (r5) + (0x118u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00120830; }
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00120830; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x118u);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_002b52c8(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_00120830:;
    r2 = _cfg_rd32((r5 + 0x11cu));
    r0 = (r5) + (0x11cu);
    r4 = (r4) | (r6);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001208ac; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x11cu);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r2) + (r0); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x8u); }
    _cfg_wr32(sp, r8);
    if (Z) { goto L_001208ac; }
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r0 = (r0) & (0x40000000u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = r8; }
    r0 = __h18_call_002b5318(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_001208a8; }
    r0 = sp;
    r0 = __h18_call_002b52c8(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_001208a8:;
    r4 = (r4) | (r5);
L_001208ac:;
    r0 = r4;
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

// DECOMP_FUNC(0x00130438, 308)
extern "C" u32 __h18_lift_00130438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130438");
extern "C" u32 __h18_lift_00130438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r7 = r1;
    r0 = _cfg_rd8((r0 + 0x15u));
    r6 = r2;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_001304cc; }
    _cfg_wr8((r4 + 0x14u), r9);
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r0 = __h18_call_0014dab4(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), r2);
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0xcu);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = r4;
    _cfg_wr8((r4 + 0x4u), r9);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001304c0; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r5, r8);
L_001304c0:;
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr8((r4 + 0x15u), r8);
L_001304cc:;
    _cfg_wr8((r4 + 0x14u), r8);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r5 = (sp) + (0x14u);
    r0 = r4;
    r3 = 0x4u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (sp) + (0x8u);
    r3 = 0x14d950u;
    r1 = (~(0x1u));
    r2 = 0x13ffd4u;
    _cfg_wr32((sp + 0x1cu), r3);
    r3 = 0x152508u;
    _cfg_wr32((sp + 0x20u), r3);
    r3 = 0x1524fcu;
    _cfg_wr32((sp + 0x24u), r3);
    { u32 _b = r6;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (r12);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r7);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = (sp) + (0x14u);
    r1 = (sp) + (0x18u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r0, 0x600000u, N, Z, C, V);
    if (Z) { goto L_00130544; }
    r1 = (r5 >> 31u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_00130544:;
    r0 = (r5 >> 31u);
    r0 = (r0) ^ (0x1u); _cfg_logic_f(r0, N, Z);
    if (!Z) { _cfg_wr8((r4 + 0x15u), r9); }
    sp = (sp) + (0x2cu);
    if (!Z) { r0 = 0x1u; }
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

// DECOMP_FUNC(0x0013b014, 308)
extern "C" u32 __h18_lift_0013b014(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0013b014");
extern "C" u32 __h18_lift_0013b014(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r6 = r0;
    r7 = r1;
    r0 = _cfg_rd32((sp + 0x48u));
    { u32 _a = (sp + 0x40u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r8 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = r3;
    if (Z) { goto L_0013b050; }
    r0 = __h18_call_0013b1e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8a0cfefu; }
    if (Z) { goto L_0013b138; }
    goto L_0013b058;
L_0013b050:;
    /* nop/hint */
    r0 = __h18_call_00147edc(r0, r1, r2, r3);
L_0013b058:;
    /* nop/hint */
    r0 = __h18_call_002a84dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (Z) { goto L_0013b0b4; }
    r0 = __h18_call_002a84dc(r0, r1, r2, r3);
    _cfg_wr32(r7, r0);
    r0 = 0x0u;
    r0 = __h18_call_002ad45c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a84d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r6, r9); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r4, r9); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_0013b12c; }
    r0 = 0x44e360u;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r5, r0);
    goto L_0013b12c;
L_0013b0b4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r6 = (sp) + (0x10u); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = (sp) + (0x14u); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r10 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { r8 = (sp) + (0x18u); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = (sp) + (0x1cu); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = (sp) + (0xcu); }
    _cfg_wr32((sp + 0xcu), r9);
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32(sp, r10);
    r3 = r8;
    r2 = r7;
    r0 = r6;
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_0013b364(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; } }
L_0013b12c:;
    /* nop/hint */
    r0 = __h18_call_002a84d0(r0, r1, r2, r3);
    r0 = r7;
L_0013b138:;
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

// DECOMP_FUNC(0x0013ed94, 312)
extern "C" u32 __h18_lift_0013ed94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ed94");
extern "C" u32 __h18_lift_0013ed94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    r8 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) + (0xc8u);
    r2 = _cfg_rd32((r0 + 0xc8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r2) + (r1); }
    r1 = _cfg_rd32((r0 + 0xc4u));
    r0 = (r0 + 0xc4u);
    if (Z) { r4 = r8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = _cfg_rd32((r7 + 0x260u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[18] = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32((r6 + 0x150u));
    s[16] = _cfg_rd32((r0 + 0x8u));
    s[1] = s[18];
    s[17] = _cfg_rd32((r7 + 0x294u));
    s[0] = _cfg_rd32((r6 + 0x158u));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ee78; }
    s[1] = s[16];
    s[0] = _cfg_rd32((r6 + 0x15cu));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ee78; }
    s[1] = s[17];
    s[0] = _cfg_rd32((r6 + 0x160u));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ee78; }
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ee78; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r5);
    r1 = (r1) & (0xffu);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0013ee78; }
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ee78; }
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002a7fd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013eec4; }
L_0013ee78:;
    _cfg_wr32((r6 + 0x158u), s[18]);
    r0 = (r6) + (0x15cu);
    r3 = (r7) + (0x1e8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r2 = r4;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r8;
    _cfg_wr32((r5 + 0xcu), r0);
    r0 = _cfg_rd32(r4);
    r0 = (r0) & (0xffu);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r5 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = r6;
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
    return __h18_call_0014a998(r0, r1, r2, r3);
L_0013eec4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00158c48, 312)
extern "C" u32 __h18_lift_00158c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00158c48");
extern "C" u32 __h18_lift_00158c48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = r0;
    r9 = r2;
    r4 = 0x0u;
    r0 = _cfg_rd32((r1 + 0x8u));
    r8 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x0u; }
    if (Z || (N != V)) { goto L_00158d74; }
L_00158c70:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_00158ca4; }
    r0 = (r0) + ((r4 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r11; }
L_00158ca4:;
    r0 = _cfg_rd32((r6 + 0x220u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    r10 = sp;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r2) + (r1); }
    if (Z) { r7 = 0x0u; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00158d18; }
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r7;
    r0 = r10;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00158d18; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r11; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_00158d1c;
L_00158d18:;
    r0 = 0x0u;
L_00158d1c:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r7 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x220u));
    r1 = _cfg_rd32(r0);
    if (Z) { goto L_00158d50; }
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r7) + ((r7 << 1u));
    r0 = (r0) + ((r1 << 4u));
    r1 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    goto L_00158d68;
L_00158d50:;
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r5 + 0x44u));
    r0 = (r0) + ((r7 << 6u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
L_00158d68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00158c70; }
L_00158d74:;
    r0 = _cfg_rd32((r6 + 0x228u));
    _cfg_wr8((r0 + 0x64u), r9);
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

// DECOMP_FUNC(0x0015d160, 312)
extern "C" u32 __h18_lift_0015d160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d160");
extern "C" u32 __h18_lift_0015d160(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d288; }
    r7 = 0x4e6f14u;
    r8 = 0x4e8568u;
    r0 = __h18_call_002bb7b0(r0, r1, r2, r3);
    r5 = (r4) + (0x1300u);
    r9 = r0;
    r0 = _cfg_rd16((r5 + 0x1cu));
    r1 = 0x12f0u;
    r0 = (r4) + ((r0 << 3u));
    r6 = _cfg_rd32((r1 + r0));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x4u);
    r10 = _cfg_rd32((r0 + 0x2f0u));
    r0 = (r1) + (0x2bcu);
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015d1d4; }
    r2 = r6;
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002a2d34(r0, r1, r2, r3);
    r2 = r10;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_002a2d34(r0, r1, r2, r3);
L_0015d1d4:;
    r2 = r6;
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_0015df9c(r0, r1, r2, r3);
    r2 = r10;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_0015df9c(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0015dd3c(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0015dee8(r0, r1, r2, r3);
    r6 = (r4) + (0x1000u);
    r0 = r7;
    r10 = _cfg_rd32((r6 + 0x320u));
    r0 = __h18_call_0015df1c(r0, r1, r2, r3);
    r7 = (r10) - (r0);
    r0 = r9;
    r0 = __h18_call_0015dcc8(r0, r1, r2, r3);
    r1 = (r7) - (r0);
    r2 = _cfg_rd32((r6 + 0x324u));
    r0 = r8;
    r0 = __h18_call_0015dd70(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x1eu));
    r0 = _cfg_rd16((r5 + 0x1au));
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r1 + 0x98u));
    _cfg_wr16(r1, r0);
    r0 = _cfg_rd16((r5 + 0x1au));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0x1au), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd16((r5 + 0x1au));
    r0 = (r0) & (0x1u);
    _cfg_wr16((r5 + 0x1eu), r0);
    r0 = _cfg_rd8((r5 + 0x19u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0x319u), r0);
L_0015d288:;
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

// DECOMP_FUNC(0x001b1944, 312)
extern "C" u32 __h18_lift_001b1944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b1944");
extern "C" u32 __h18_lift_001b1944(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r6 = r2;
    r10 = r0;
    r11 = r3;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
L_001b1964:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 3u));
    r4 = (r6) + ((r0 << 1u));
    r7 = (r4) + (0x58u);
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b1a60; }
    r1 = 0x40048cu;
    r0 = r7;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b1a60; }
    r0 = 0x435d18u;
    r7 = _cfg_rd16((r4 + 0x6au));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r9 = (r0) * (r11);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r8 = 0x2u;
    if (N != V) { r8 = 0x3u; }
    (void)_cfg_sub_f(r7, 0xdu, N, Z, C, V);
    if (!C) { switch (r7) { case 0u: goto L_001b1a00; case 1u: goto L_001b1a00; case 2u: goto L_001b1a00; case 3u: goto L_001b1a00; case 4u: goto L_001b1a00; case 5u: goto L_001b1a00; case 6u: goto L_001b1a60; case 7u: goto L_001b1a60; case 8u: goto L_001b1a60; case 9u: goto L_001b1a60; case 10u: goto L_001b1a60; case 11u: goto L_001b1a60; case 12u: goto L_001b1a00; default: break; } }
    goto L_001b1a60;
L_001b1a00:;
    (void)_cfg_sub_f(r7, 0xcu, N, Z, C, V);
    if (!Z) { goto L_001b1a38; }
    r0 = _cfg_rd32((sp + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001b1a38; }
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b1a38; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001b1a60; }
L_001b1a38:;
    r0 = (r4) + (0x58u);
    r1 = 0x6u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x68u));
    r1 = _cfg_rd32((sp + 0x18u));
    { u32 _a = (sp + 0x48u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r9);
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_001b1a60:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001b1964; }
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
    return r0;
}

// DECOMP_FUNC(0x001fb2fc, 312)
extern "C" u32 __h18_lift_001fb2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb2fc");
extern "C" u32 __h18_lift_001fb2fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { r6 = 0x64u; }
    if (!Z) { goto L_001fb428; }
L_001fb324:;
    r0 = r6;
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001fb400; }
    r0 = r6;
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001fb358; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb3a4; }
    goto L_001fb400;
L_001fb358:;
    r0 = r6;
    r0 = __h18_call_00287adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_001fb400; }
L_001fb370:;
    r2 = sp;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002990dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    r4 = (r4) + (0x1u);
    if (!Z) { r5 = (r5) + (r0); }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001fb370; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
    goto L_001fb400;
L_001fb3a4:;
    r0 = r6;
    r0 = __h18_call_00287adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001fb400; }
    r0 = r6;
    r0 = __h18_call_0028f460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_001fb400; }
L_001fb3d0:;
    r2 = sp;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002990dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    r4 = (r4) + (0x1u);
    if (!Z) { r5 = (r5) + (r0); }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001fb3d0; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x2u; }
L_001fb400:;
    r0 = (r6) + (0x1u);
    r6 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x190u, N, Z, C, V);
    if (!C) { goto L_001fb324; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fb424; }
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x3u; }
L_001fb424:;
    r0 = r7;
L_001fb428:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014699c, 316)
extern "C" u32 __h18_lift_0014699c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014699c");
extern "C" u32 __h18_lift_0014699c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r1) - (0x10u);
    r3 = (r0) + (0x24u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r12 = (r1) + (0x10u);
    r0 = (r0 << 17u);
    r4 = (r2) + (r12);
    r2 = (r1) - ((r0 >> 25u));
    { u32 _a = (r1 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0xcu), r1); }
    if (Z) { _cfg_wr32((r3 + 0x8u), r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x8u), r0); }
    if (Z) { _cfg_wr32((r3 + 0xcu), r0); }
    r1 = _cfg_rd32(r3);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146a80; }
L_001469ec:;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C || Z) { goto L_00146a08; }
    r0 = r1;
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001469ec; }
    goto L_00146a3c;
L_00146a08:;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { goto L_00146a3c; }
    r12 = _cfg_rd32((r1 + 0x4u));
    r4 = (r1) + (0x10u);
    r4 = (r4) + (r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0xcu), r1); }
    if (Z) { _cfg_wr32(r3, r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x8u), r12); }
    if (Z) { _cfg_wr32((r3 + 0x4u), r12); }
L_00146a3c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146a80; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r12 = (r0) + (0x10u);
    r12 = (r12) + (r1);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { goto L_00146a80; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0xcu), r0); }
    if (Z) { _cfg_wr32(r3, r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x8u), r1); }
    r0 = r1;
    if (Z) { _cfg_wr32((r3 + 0x4u), r1); }
L_00146a80:;
    r12 = (r4) - (r2);
    (void)_cfg_sub_f(r12, 0x10u, N, Z, C, V);
    if (!C) { goto L_00146acc; }
    r4 = 0x4652u;
    r1 = 0x0u;
    r12 = (r12) - (0x10u);
    _cfg_wr16(r2, r4);
    _cfg_wr16((r2 + 0x2u), r1);
    _cfg_wr32((r2 + 0x4u), r12);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _a = (r2 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    if (!Z) { r1 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { r1 = _cfg_rd32(r3); }
    if (!Z) { _cfg_wr32((r0 + 0xcu), r2); }
    if (Z) { _cfg_wr32(r3, r2); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0xcu), r1);
    if (!Z) { _cfg_wr32((r1 + 0x8u), r2); }
    if (Z) { _cfg_wr32((r3 + 0x4u), r2); }
L_00146acc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00156d40, 316)
extern "C" u32 __h18_lift_00156d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156d40");
extern "C" u32 __h18_lift_00156d40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = r7;
    r6 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156dcc; }
L_00156d60:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00156dc0; }
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0015bc0c(r0, r1, r2, r3);
L_00156dc0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00156d60; }
L_00156dcc:;
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    r6 = _cfg_rd32((r0 + 0xbcu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156e28; }
L_00156de0:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0xc0u); u32 _wb = (r0 + 0xc0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156e10; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r7; }
    if (!Z) { r0 = (r0) + (r1); }
L_00156e10:;
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0015b498(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00156de0; }
L_00156e28:;
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    r6 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156e78; }
L_00156e3c:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0xb8u); u32 _wb = (r0 + 0xb8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0015bba0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00156e3c; }
L_00156e78:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00111ac0, 328)
extern "C" u32 __h18_lift_00111ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111ac0");
extern "C" u32 __h18_lift_00111ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r10 = 0x4652a8u;
    r0 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111bf4; }
    r5 = _cfg_rd32((r0 + 0x4u));
    r8 = 0x44e334u;
    r4 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x4655c0u; }
    if (!Z) { r11 = 0x103u; }
    if (Z) { goto L_00111bb4; }
L_00111af0:;
    r6 = _cfg_rd32((r5 + 0x44u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111bac; }
    r3 = _cfg_rd32(r10);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111b64; }
L_00111b0c:;
    r1 = 0x0u;
L_00111b10:;
    r2 = (r0) + ((r1 << 4u));
    r12 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (!Z) { goto L_00111b4c; }
    r12 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_00111b3c; }
    r12 = _cfg_rd32(r7);
    r9 = _cfg_rd32(r12);
    r9 = (r9) | (0x1u);
    _cfg_wr32(r12, r9);
L_00111b3c:;
    _cfg_wr32((r2 + 0xcu), r4);
    _cfg_wr32(r2, r4);
    _cfg_wr32((r2 + 0x4u), r4);
    _cfg_wr32((r2 + 0x8u), r4);
L_00111b4c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00111b10; }
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00111b0c; }
L_00111b64:;
    r3 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111b8c; }
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111bac; }
    r0 = (r5) + (0x3cu);
    r1 = r11;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111b8c:;
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111bac; }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111bac:;
    r5 = r6; _cfg_logic_f(r5, N, Z);
    if (!Z) { goto L_00111af0; }
L_00111bb4:;
    r0 = _cfg_rd32(r10);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111bf0; }
L_00111bc4:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r8); }
    r5 = _cfg_rd32((r3 + 0x24u));
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111be8; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111be8:;
    r3 = r5; _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_00111bc4; }
L_00111bf0:;
    _cfg_wr32(r10, r4);
L_00111bf4:;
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

// DECOMP_FUNC(0x00146ad8, 328)
extern "C" u32 __h18_lift_00146ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146ad8");
extern "C" u32 __h18_lift_00146ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    r5 = 0x1u;
    r1 = (r1) + (0x3u);
    r12 = _cfg_rd16((r0 + 0x36u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    r3 = (r1) & ~(0x3u);
    r7 = (r5) & ~(r12);
    if (N != V) { goto L_00146b90; }
    r12 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0 + 0x24u);
    r1 = 0x0u;
    r6 = (~(0x0u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r8 = r1;
    if (!Z) { r9 = (r2) - (0x1u); }
    if (Z) { goto L_00146c18; }
L_00146b20:;
    r5 = (r12) + (0x10u);
    lr = (r5) + (r2);
    r4 = (lr) - (0x1u);
    lr = _cfg_rd32((r12 + 0x4u));
    r4 = (r4) & ~(r9);
    r5 = (r4) - (r5);
    r5 = (r5) + (r3);
    (void)_cfg_sub_f(lr, r5, N, Z, C, V);
    if (C) { (void)_cfg_sub_f(r6, lr, N, Z, C, V); }
    if (!C || Z) { goto L_00146b64; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = r12;
    r6 = lr;
    r8 = r4;
    if (!Z) { goto L_00146b70; }
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (Z) { goto L_00146b70; }
L_00146b64:;
    r12 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00146b20; }
L_00146b70:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146c18; }
    r2 = r8;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0014f608(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    goto L_00146c18;
L_00146b90:;
    r6 = (r0) + (0x24u);
    r0 = _cfg_rd32((r0 + 0x28u));
    r12 = (0x0u) - (r2);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    lr = (~(0x0u));
    r2 = r1;
    if (!Z) { r9 = (r12) - (0x1u); }
    if (Z) { goto L_00146c18; }
L_00146bb4:;
    r8 = _cfg_rd32((r0 + 0x4u));
    r4 = (r0) + (0x10u);
    r12 = (r8) + (r4);
    r12 = (r12) - (r3);
    r12 = (r12) & ~(r9);
    r4 = _cfg_sub_f(r12, r4, N, Z, C, V);
    if (N) { goto L_00146bf4; }
    (void)_cfg_sub_f(r8, lr, N, Z, C, V);
    if (C) { goto L_00146bf4; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = r0;
    lr = r8;
    r2 = r12;
    if (!Z) { goto L_00146c00; }
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (Z) { goto L_00146c00; }
L_00146bf4:;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00146bb4; }
L_00146c00:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00146c18; }
    r0 = r6;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0014f608(r0, r1, r2, r3);
    r10 = r0;
L_00146c18:;
    r0 = r10;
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

// DECOMP_FUNC(0x0013f6ec, 332)
extern "C" u32 __h18_lift_0013f6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f6ec");
extern "C" u32 __h18_lift_0013f6ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r10 = 0x0u;
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r0 = _cfg_rd32(_a); r1 = _wb; }
    r5 = r10;
    r11 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (r1); }
    r1 = _cfg_rd32((r4 + 0x8u));
    if (Z) { r6 = r5; }
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    { u32 _a = (r2 + 0x30u); u32 _wb = (r2 + 0x30u); r0 = _cfg_rd32(_a); r2 = _wb; }
    if (Z) { r7 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0013f77c; }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r6;
    r0 = r11;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f77c; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_0013f780;
L_0013f77c:;
    r0 = 0x0u;
L_0013f780:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f818; }
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    r6 = r7;
    r11 = sp;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0013f7e8; }
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r6;
    r0 = r11;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013f7e8; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_0013f7ec;
L_0013f7e8:;
    r0 = 0x0u;
L_0013f7ec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f800; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_0013f800:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f818; }
    r1 = (r4) + (0xcu);
    r0 = (r0) - (r1);
    r5 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r0);
L_0013f818:;
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r0) + (r4); }
    r0 = (r8) & ~(0xffu);
    r0 = (r0) | (r5);
    _cfg_wr32(r9, r10);
    _cfg_wr8((r9 + 0x4u), r0);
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

// DECOMP_FUNC(0x0015354c, 332)
extern "C" u32 __h18_lift_0015354c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015354c");
extern "C" u32 __h18_lift_0015354c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r2;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015368c; }
    r0 = 0x131eu;
    r2 = _cfg_rd16(r4);
    r1 = (r5) + ((r5 << 2u));
    r12 = (r1) + ((r5 << 3u));
    r0 = _cfg_rd16((r0 + r6));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r2 = 0x10a0u;
    r3 = (r6) + ((r0 << 2u));
    r2 = _cfg_rd32((r2 + r3));
    r3 = (r2) + (0x4u);
    if (Z) { goto L_001535a0; }
    r0 = _cfg_rd16((r4 + 0x2u));
    r1 = (r3) + ((r12 << 2u));
    _cfg_wr16((r1 + 0x52u), r0);
L_001535a0:;
    r0 = _cfg_rd16(r4);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00153618; }
    r1 = _cfg_rd16((r4 + 0x6u));
    r0 = (r3) + ((r12 << 2u));
    _cfg_wr16((r0 + 0x56u), r1);
    r1 = _cfg_rd16((r4 + 0x1cu));
    _cfg_wr16((r0 + 0x6cu), r1);
    r1 = _cfg_rd16((r4 + 0x1eu));
    _cfg_wr16((r0 + 0x6eu), r1);
    r1 = _cfg_rd16((r4 + 0x20u));
    _cfg_wr16((r0 + 0x70u), r1);
    r1 = _cfg_rd16((r4 + 0x22u));
    _cfg_wr16((r0 + 0x72u), r1);
    r1 = _cfg_rd16((r4 + 0x24u));
    _cfg_wr16((r0 + 0x74u), r1);
    r1 = _cfg_rd16((r4 + 0x26u));
    _cfg_wr16((r0 + 0x76u), r1);
    r1 = _cfg_rd16((r4 + 0x28u));
    _cfg_wr16((r0 + 0x78u), r1);
    r1 = _cfg_rd16((r4 + 0x2au));
    _cfg_wr16((r0 + 0x7au), r1);
    r1 = _cfg_rd16((r4 + 0x2cu));
    _cfg_wr16((r0 + 0x7cu), r1);
    r1 = _cfg_rd16((r4 + 0x2eu));
    _cfg_wr16((r0 + 0x7eu), r1);
    r1 = _cfg_rd16((r4 + 0x30u));
    _cfg_wr16((r0 + 0x80u), r1);
    r1 = _cfg_rd16((r4 + 0x32u));
    _cfg_wr16((r0 + 0x82u), r1);
L_00153618:;
    r0 = _cfg_rd16(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00153650; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r3) + ((r12 << 2u));
    _cfg_wr32((r0 + 0x58u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0x5cu), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x60u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x64u), r1);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r0 + 0x68u), r1);
L_00153650:;
    r0 = (r3) + ((r12 << 2u));
    r1 = _cfg_rd16(r4);
    r3 = _cfg_rd16((r0 + 0x50u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r1) | (r3);
    _cfg_wr16((r0 + 0x50u), r1);
    if (Z) { r0 = _cfg_rd32(r2); }
    if (Z) { r0 = (r0) | (0x1000u); }
    if (Z) { goto L_00153684; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r2); }
    if (Z) { r0 = (r0) | (0x2000u); }
    if (!Z) { goto L_00153688; }
L_00153684:;
    _cfg_wr32(r2, r0);
L_00153688:;
    r0 = 0x1u;
L_0015368c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d35d0, 332)
extern "C" u32 __h18_lift_001d35d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d35d0");
extern "C" u32 __h18_lift_001d35d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x448c20u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d3708; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d3708; }
    r9 = 0x4474f4u;
    s[17] = 0x42480000u;
    r8 = (r7) + (0x18u);
    r10 = 0x1u;
    r6 = 0x0u;
L_001d3610:;
    r0 = _cfg_rd32(r7);
    r5 = (r0) + ((r4 << 5u));
    r0 = _cfg_rd8((r5 + 0xcu));
    r5 = (r5 + 0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d36f4; }
    r0 = _cfg_rd16((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d36f4; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r8) + ((r0 << 2u));
    r0 = (r0) + (0xfc000000u);
    r0 = (r0) - (0xc00u);
    s[16] = _cfg_rd32((r0 + 0x280u));
    r0 = (r5) + (0x14u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r9);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3690; }
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[17]));
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001d36b8; }
    r0 = __h18_call_00287a3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r6);
    _cfg_wr16((r5 + 0x12u), r6);
    _cfg_wr32((r5 + 0x8u), r6);
    goto L_001d36f4;
L_001d3690:;
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001d36f4; }
    r1 = (r5) + (0x14u);
    r0 = _cfg_rd32((r5 + 0x4u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r1 = (r5) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    goto L_001d36f0;
L_001d36b8:;
    /* nop */
    r0 = __h18_call_00266e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001d36f4; }
    r0 = _cfg_rd16((r5 + 0x12u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    _cfg_wr16((r5 + 0x12u), r0);
    if (Z || (N != V)) { goto L_001d36f4; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00287a3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r6);
L_001d36f0:;
    _cfg_wr16((r5 + 0x12u), r6);
L_001d36f4:;
    r0 = _cfg_rd32(r7);
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d3610; }
L_001d3708:;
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

// DECOMP_FUNC(0x00121f40, 340)
extern "C" u32 __h18_lift_00121f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121f40");
extern "C" u32 __h18_lift_00121f40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = r1;
    r0 = __h18_call_00141968(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x3u;
    r0 = (r0) + ((r6 << 3u));
    r5 = 0x0u;
    r0 = (r9) + ((r0 << 3u));
    r4 = (r0) & ~(0x3u);
    if (C && !Z) { r8 = 0x0u; }
    if (!C || Z) { goto L_00122008; }
L_00121f74:;
    r1 = (r5) | (0x4000000u);
    r2 = sp;
    r0 = r7;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_00141984(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00121ffc; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00121fc4; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r4) + (0x3fu);
    r2 = (r0) + (0x3u);
    r0 = (r1) & ~(0x1fu);
    r1 = (r2) & ~(0x3u);
    r4 = (r1) + (r0);
L_00121fc4:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00121ffc; }
    r1 = _cfg_rd32((sp + 0x4u));
    r1 = (r1) + (0x3u);
    r1 = (r1) & ~(0x3u);
L_00121fdc:;
    r2 = (r4) + (0x3fu);
    r2 = (r2) & ~(0x1fu);
    r2 = (r2) + (r1);
    r2 = (r2) + (0x3fu);
    r2 = (r2) & ~(0x1fu);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r4 = (r1) + (r2);
    if (!Z) { goto L_00121fdc; }
L_00121ffc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!C) { goto L_00121f74; }
L_00122008:;
    r1 = (sp) + (0x8u);
    r0 = r7;
    r0 = __h18_call_001419bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00122080; }
    r1 = 0x558u;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x460u;
    r0 = (r0) * (r1);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r1 = (r0) + (r4);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = (r0) * (r2);
    r2 = 0x2bd4u;
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) * (r2);
    r2 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r2 = (r2) + ((r2 << 4u));
    r0 = (r0) + (r1);
    r2 = (r2) + ((r2 << 1u));
    r2 = (r9) + ((r2 << 2u));
    r1 = (r2) & ~(0x3u);
    r4 = (r1) + (r0);
L_00122080:;
    sp = (sp) + (0x24u);
    r0 = r4;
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

// DECOMP_FUNC(0x00149d98, 340)
extern "C" u32 __h18_lift_00149d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149d98");
extern "C" u32 __h18_lift_00149d98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x30u));
    r1 = (r1 + 0x30u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = 0x0u; }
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
    r5 = r0;
    r2 = (r1) + (0x8u);
    r3 = 0x0u;
    r0 = _cfg_rd32((r1 + 0x8u));
    r8 = r3;
    r7 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (r2); }
    r0 = _cfg_rd32((r1 + 0x4u));
    if (Z) { r4 = r8; }
    r6 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { r9 = 0x1406u; }
    if (Z) { goto L_00149ea0; }
L_00149de8:;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x4u));
    if (!Z) { r0 = (r2) + (r4); }
    if (Z) { r0 = r8; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00149e94; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00149e64; case 1u: goto L_00149e64; case 2u: goto L_00149e64; case 3u: goto L_00149e64; case 4u: goto L_00149e48; case 5u: goto L_00149e80; case 6u: goto L_00149e80; case 7u: goto L_00149e48; case 8u: goto L_00149e64; default: break; } }
    goto L_00149e94;
L_00149e48:;
    r2 = r7;
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_002a4b4c(r0, r1, r2, r3);
    r3 = r0;
    /* nop/hint */
    goto L_00149e94;
L_00149e64:;
    r2 = r7;
    r1 = 0x3u;
    r0 = r9;
    r0 = __h18_call_002a4b4c(r0, r1, r2, r3);
    r3 = r0;
    /* nop/hint */
    goto L_00149e94;
L_00149e80:;
    r2 = r7;
    r1 = 0x2u;
    r0 = r9;
    r0 = __h18_call_002a4b4c(r0, r1, r2, r3);
    r3 = r0;
L_00149e94:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_00149de8; }
L_00149ea0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x20u;
    _cfg_wr32((r5 + 0x4u), r1);
    r2 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    if (C) { r1 = r2; }
    _cfg_wr32((r5 + 0x8u), r1);
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r5 + 0x4u), r0);
    r1 = (r1) + (0x1fu);
    r1 = (r1) & ~(0x1fu);
    r1 = (r1) + (r3);
    _cfg_wr32(r5, r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { r0 = r1; }
    _cfg_wr32((r5 + 0x8u), r0);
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

extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5450"); // 0x002c5450
extern "C" u32 __h18_call_0015c728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocFileLoad_func_0015c728"); // 0x0015c728
// DECOMP_FUNC(0x00158ac0, 344)
extern "C" u32 __h18_lift_00158ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00158ac0");
extern "C" u32 __h18_lift_00158ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r8 = 0x0u;
L_00158ad0:;
    { u32 _a = r7; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r5 = (r7) + (0x4000u); }
    if (!Z) { r4 = r7; }
    if (!Z) { r5 = (r5) + (0x520u); }
    if (Z) { goto L_00158c0c; }
L_00158ae8:;
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00158b0c; }
    r0 = 0x2dc6c0u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00158ad0;
L_00158b0c:;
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
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r2 = 0x1u;
    r1 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 4u));
    r1 = _cfg_rd32(r5);
    r0 = (r4) + ((r0 << 3u));
    r6 = (r0) + (0xcu);
    r0 = sp;
    r0 = __h18_call_002c5450(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0015c728(r0, r1, r2, r3);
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
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00158be4; }
    r0 = _cfg_rd32(r4);
    r1 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 3u));
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x60u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (N == V) { _cfg_wr32(r4, r8); }
L_00158be4:;
    r1 = _cfg_rd32(r5);
    r2 = 0x1u;
    r0 = sp;
    r0 = __h18_call_002c5450(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00158ae8;
L_00158c0c:;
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


// DECOMP_FUNC(0x001e3190, 352)
extern "C" u32 __h18_lift_001e3190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e3190");
extern "C" u32 __h18_lift_001e3190(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x49f91cu;
    r12 = 0x447e10u;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32((r2 + 0x214u), r1);
    r3 = _cfg_rd32(r12);
    r0 = 0x1u;
    s[0] = 0x0u;
    r4 = r1;
    _cfg_wr32(r3, r1);
    _cfg_wr16((r3 + 0xcu), r1);
    _cfg_wr16((r3 + 0xeu), r1);
    r2 = (~(0x0u));
    _cfg_wr8((r3 + 0x10u), r0);
L_001e31c8:;
    r0 = (r4) + ((r4 << 4u));
    r4 = (r4) + (0x1u);
    r0 = (r3) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    _cfg_wr8((r0 + 0x14u), r1);
    r0 = (r0 + 0x14u);
    _cfg_wr8((r0 + 0x1u), r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr8((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr8((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0x30u), r1);
    if (N != V) { goto L_001e31c8; }
    r3 = 0x0u;
L_001e3228:;
    r0 = _cfg_rd32(r12);
    r4 = (r3) + ((r3 << 1u));
    r4 = (r4) + ((r3 << 3u));
    r3 = (r3) + (0x1u);
    r0 = (r0) + ((r4 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x114u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    _cfg_wr8((r0 + 0x1u), r1);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr8((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r2);
    if (N != V) { goto L_001e3228; }
    r3 = 0x0u;
L_001e3284:;
    r0 = _cfg_rd32(r12);
    r4 = (r3) + ((r3 << 1u));
    r4 = (r4) + ((r3 << 3u));
    r3 = (r3) + (0x1u);
    r0 = (r0) + ((r4 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x2a0u);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    _cfg_wr8(r0, r1);
    _cfg_wr8((r0 + 0x1u), r1);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr8((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r2);
    if (N != V) { goto L_001e3284; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010753c, 356)
extern "C" u32 __h18_lift_0010753c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010753c");
extern "C" u32 __h18_lift_0010753c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x4c6290u;
    r0 = _cfg_rd8((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107690; }
    r0 = __h18_call_0011239c(r0, r1, r2, r3);
    r0 = __h18_call_00111f20(r0, r1, r2, r3);
    r0 = __h18_call_00111c08(r0, r1, r2, r3);
    r0 = __h18_call_00112268(r0, r1, r2, r3);
    r0 = __h18_call_00111ac0(r0, r1, r2, r3);
    r0 = __h18_call_00111f04(r0, r1, r2, r3);
    r10 = 0x0u;
    _cfg_wr8((r8 + 0x10u), r10);
    r0 = __h18_call_0011d04c(r0, r1, r2, r3);
    r9 = 0x105u;
    r6 = 0x44e330u;
    r7 = 0x0u;
L_00107580:;
    r0 = (r8) + ((r7 << 2u));
    r4 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001075e4; }
L_00107590:;
    r3 = _cfg_rd32((r4 + 0x4u));
    r5 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001075bc; }
    r12 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_001075dc; }
    r2 = _cfg_rd32(r4);
    r1 = r9;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001075bc:;
    r12 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_001075dc; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001075dc:;
    r4 = r5; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00107590; }
L_001075e4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00107580; }
    r5 = 0x0u;
L_001075f4:;
    r0 = (r8) + ((r5 << 2u));
    r4 = _cfg_rd32((r0 + 0xa4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107658; }
L_00107604:;
    r3 = _cfg_rd32((r4 + 0x4u));
    r7 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107630; }
    r12 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107650; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r4);
    r1 = 0x104u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00107630:;
    r12 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107650; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00107650:;
    r4 = r7; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00107604; }
L_00107658:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001075f4; }
    r12 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00107684; }
    r3 = _cfg_rd32((r6 + 0x10u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00107684:;
    _cfg_wr32((r6 + 0x10u), r10);
    _cfg_wr32(r6, r10);
    _cfg_wr32((r6 + 0x4u), r10);
L_00107690:;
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

// DECOMP_FUNC(0x00138354, 356)
extern "C" u32 __h18_lift_00138354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138354");
extern "C" u32 __h18_lift_00138354(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    r6 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138384; }
L_0013836c:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00138388; }
    r5 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013836c; }
L_00138384:;
    r5 = r6;
L_00138388:;
    { u32 _a = (r5 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0xcu), r1); }
    if (Z) { _cfg_wr32(r4, r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x8u), r0); }
    if (Z) { _cfg_wr32((r4 + 0x4u), r0); }
    _cfg_wr32((r5 + 0x8u), r6);
    _cfg_wr32((r5 + 0xcu), r6);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = r5;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002c38d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00138440; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = _cfg_rd32(r5);
    r3 = _cfg_rd32(r0);
    r2 = (r2) + (r1);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_00138440; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (r1);
    _cfg_wr32((r5 + 0x4u), r2);
    r2 = (r0) + (0x8u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0xcu), r2); }
    if (Z) { _cfg_wr32((r4 + 0xcu), r2); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x8u), r1); }
    if (Z) { _cfg_wr32((r4 + 0x10u), r1); }
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00138440:;
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r1 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001384b4; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32(r1);
    r12 = _cfg_rd32(r0);
    r3 = (r3) + (r2);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_001384b4; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (r3);
    _cfg_wr32((r1 + 0x4u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0xcu), r2); }
    if (Z) { _cfg_wr32((r4 + 0xcu), r2); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0x8u), r1); }
    if (Z) { _cfg_wr32((r4 + 0x10u), r1); }
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0x14u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_001384b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00107728, 360)
extern "C" u32 __h18_lift_00107728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00107728");
extern "C" u32 __h18_lift_00107728(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x4d9758u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32(r0);
    r0 = (r1) & (0xffu);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010787c; }
    r6 = 0x44ea00u;
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { r0 = 0xffu; }
    r1 = (r1) & ~(0xffu);
    r5 = (r1) | (r0);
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
    if (Z) { goto L_001077cc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001077cc:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop */
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop */
    /* nop */
    r0 = __h18_call_002c17ac(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32(r6);
    s[16] = _cfg_u32(static_cast<float>(s[0]));
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop */
    /* nop */
    r0 = __h18_call_002c1784(r0, r1, r2, r3);
    s[0] = r0;
    r3 = r5;
    r2 = r3;
    s[3] = s[16];
    r1 = r2;
    r0 = r1;
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = 0x0u;
    s[4] = s[0];
    s[1] = s[0];
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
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
    if (Z) { goto L_0010787c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0010787c:;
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

// DECOMP_FUNC(0x001260b8, 360)
extern "C" u32 __h18_lift_001260b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001260b8");
extern "C" u32 __h18_lift_001260b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012620c; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[0] = 0x3e8a3d71u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (!Z) { goto L_001261c4; }
    r5 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0012616c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_0012616c:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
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
    if (Z) { goto L_001261c4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001261c4:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0xc4u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x150u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x268u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
L_0012620c:;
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

// DECOMP_FUNC(0x0015ed90, 360)
extern "C" u32 __h18_lift_0015ed90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015ed90");
extern "C" u32 __h18_lift_0015ed90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x1dcu);
    r1 = r2;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = r0;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = r0;
    r6 = r1;
    sp = (sp) - (0x14u);
    r0 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd16s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0015eedc; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_ror32(r0, 16u);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd16(r6);
    _cfg_logic_f((r0) & (0xff00u), N, Z);
    if (Z) { goto L_0015eedc; }
    r5 = (r4) + (0x70u);
    r7 = _cfg_rd16((r6 + 0x8u));
    r8 = _cfg_rd16((r6 + 0xau));
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015ee34; }
    r3 = _cfg_rd16((r4 + 0x34u));
    r0 = (r4) + (0x34u);
    r12 = sp;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_0015ee9c; }
L_0015ee1c:;
    r3 = _cfg_rd16((r2 + 0x12u));
    (void)_cfg_sub_f(r3, r7, N, Z, C, V);
    if (!Z) { goto L_0015ee48; }
    r3 = 0x2u;
    _cfg_wr8((r2 + 0x11u), r3);
    goto L_0015ee9c;
L_0015ee34:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0015eedc;
L_0015ee48:;
    r3 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r3 = (r3) - (0x1u);
    r9 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr16(r0, r9);
    _cfg_wr32((r12 + (r1 << 2u)), r2);
    r1 = (r1) + (0x1u);
    if (Z) { goto L_0015ee7c; }
L_0015ee68:;
    r3 = 0x0u;
L_0015ee6c:;
    r2 = _cfg_rd32((r2 + 0x14u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015ee9c; }
    goto L_0015ee94;
L_0015ee7c:;
    r3 = _cfg_rd16((r2 + 0x12u));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_0015ee6c; }
    goto L_0015ee68;
L_0015ee94:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015ee1c; }
L_0015ee9c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (Z) { _cfg_wr16(r0, r3); }
    __sync_synchronize();
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z && (N == V)) { r3 = 0x3u; }
    if (Z || (N != V)) { goto L_0015eed0; }
L_0015eebc:;
    r7 = _cfg_rd32((r12 + (r0 << 2u)));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr8((r7 + 0x11u), r3);
    if (!Z && (N == V)) { goto L_0015eebc; }
L_0015eed0:;
    r0 = r5;
    _cfg_wr32((r4 + 0x30u), r2);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
L_0015eedc:;
    r0 = _cfg_rd16(r6);
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    _cfg_wr8((r4 + 0xcu), r0);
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

// DECOMP_FUNC(0x001f4014, 360)
extern "C" u32 __h18_lift_001f4014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f4014");
extern "C" u32 __h18_lift_001f4014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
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
    r5 = r2;
    r7 = r0;
    r6 = r1;
    r9 = 0x0u;
    r0 = 0x43da28u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x44u);
    r4 = _cfg_rd32((r0 + 0x4u));
    s[18] = 0x3f800000u;
    s[17] = 0x0u;
    r11 = (r4) + (0x500u);
    r2 = _cfg_rd8((r4 + 0x555u));
    s[16] = 0x3f6e147bu;
    r11 = (r11) + (0x55u);
    r8 = r2; _cfg_logic_f(r8, N, Z);
    if (Z) { goto L_001f40a8; }
    r1 = r7;
    r0 = sp;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    s[0] = r5;
    r0 = 0x0u;
    s[4] = s[18];
    s[3] = s[17];
    s[2] = s[16];
    _cfg_wr8((sp + r8), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r6;
    r1 = _cfg_rd32((r4 + 0x4ccu));
    r2 = sp;
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = sp;
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r9 = r0;
L_001f40a8:;
    r0 = _cfg_rd8((r4 + 0x555u));
    r8 = _cfg_rd8((r4 + 0x556u));
    r10 = (r4) + (0x500u);
    r1 = (r0) + (r7);
    r10 = (r10) + (0x56u);
    r2 = r8;
    r0 = sp;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((sp + r8), r0);
    r0 = (r6) + (r9);
    s[0] = r0;
    s[1] = r5;
    s[4] = s[18];
    s[3] = s[17];
    s[2] = s[16];
    r1 = _cfg_rd32((r4 + 0x550u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = sp;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = sp;
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd8(r11);
    r1 = _cfg_rd8(r10);
    r2 = (0x40u) - (r0);
    r0 = (r0) + (r1);
    r2 = (r2) - (r1);
    r1 = (r0) + (r7);
    r0 = sp;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = (r6) + (r8);
    s[0] = r0;
    s[1] = r5;
    s[4] = s[18];
    s[3] = s[17];
    s[2] = s[16];
    r1 = _cfg_rd32((r4 + 0x4ccu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = sp;
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0015e2e4, 372)
extern "C" u32 __h18_lift_0015e2e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e2e4");
extern "C" u32 __h18_lift_0015e2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = 0x0u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e32c; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e32c:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e368; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e368:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e3a4; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e3a4:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e3e0; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e3e0:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e41c; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e41c:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e454; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = sp; }
    _cfg_wr32(sp, r5);
    if (!Z) { r0 = __h18_call_002a22f8(r0, r1, r2, r3); }
L_0015e454:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00196ee0, 372)
extern "C" u32 __h18_lift_00196ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00196ee0");
extern "C" u32 __h18_lift_00196ee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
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
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r10 = 0x42u;
    sp = (sp) - (0x4cu);
    r9 = r0;
    if (!Z && (N == V)) { r10 = 0x44u; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r11 = _cfg_rd32((sp + 0x88u));
    if (!Z && (N == V)) { s[16] = 0x3f800000u; }
    if (!Z && (N == V)) { s[17] = 0x0u; }
    r7 = r1;
    r8 = r2;
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00197038; }
L_00196f1c:;
    r1 = (r10) + (r4);
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = 0x1fu;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    r0 = _cfg_rd16s((r5 + 0xau));
    r0 = (r0) + (r8);
    if (!Z) { goto L_00196f74; }
    r2 = 0xffu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x48u), r2);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x9u;
    r1 = 0x2fu;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196f98;
L_00196f74:;
    r2 = (~(0x0u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x48u), r2);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = 0x8u;
    r1 = 0x2fu;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_00196f98:;
    r0 = (r4) + ((r4 << 2u));
    r1 = 0x40293cu;
    r0 = (r11) + ((r0 << 1u));
    r2 = (r0) + (0x1eu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x41u;
    r0 = 0x2fu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x2u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r3 = _cfg_rd16s((r5 + 0x8u));
    s[2] = s[17];
    r2 = _cfg_rd16s(r2);
    s[4] = s[16];
    r0 = (r2) - (r0);
    r2 = _cfg_rd16s((r6 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    s[3] = s[2];
    r1 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = _cfg_rd16s((r5 + 0xau));
    r12 = (r7) + (r1);
    r1 = (r0) + (r2);
    r0 = (r3) + (r12);
    r1 = (r1) + (r8);
    s[1] = r1;
    s[0] = r0;
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = (sp) + (0x8u);
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (N != V) { goto L_00196f1c; }
L_00197038:;
    sp = (sp) + (0x4cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00152de4, 376)
extern "C" u32 __h18_lift_00152de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152de4");
extern "C" u32 __h18_lift_00152de4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002a3494(r0, r1, r2, r3);
    r12 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r12) + (0x18u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x56cu));
L_00152e0c:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00152e0c; }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00152e84; }
    r1 = (r0) + (0x4u);
    r3 = (r3) - (r1);
    lr = _cfg_asr32(r3, 2u);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00152e84; }
    lr = (r3 << 29u); _cfg_logic_f(lr, N, Z);
    if (!N) { goto L_00152e58; }
    r4 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); r0 = (r0 + 0x4u); }
L_00152e58:;
    r3 = _cfg_asr32(r3, 3u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_00152e84; }
L_00152e60:;
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r4 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); r0 = (r0 + 0x4u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00152e60; }
L_00152e84:;
    r1 = _cfg_rd32((r12 + 0x1cu));
    _cfg_wr32((r12 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r2 + 0xcu), r0); }
    r0 = 0x1u;
    r0 = __h18_call_00152f5c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    r5 = 0x464af0u;
    r7 = (r5) + (0xccu);
    r8 = (r7) - (0x38u);
    r9 = (r8) - (0x8u);
    r1 = (r9) + (0x38u);
    r2 = (r5) + (0xacu);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r1 = _cfg_rd32((r1 + 0x4u));
    r4 = (r1) + (0x40u);
    if (Z) { goto L_00152f24; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00152f54; }
    r1 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r5 + 0x2cu), r1);
    r0 = _cfg_rd32((r2 + 0x4u));
    r0 = __h18_call_002c028c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x6cu));
    r0 = _cfg_rd32((r5 + 0x2cu));
    _cfg_wr32(r1, r0);
    _cfg_wr32((r7 + 0x4u), r6);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = _cfg_rd32((r9 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002c2b34(r0, r1, r2, r3);
L_00152f24:;
    r1 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32((r5 + 0x20u), r1);
    r0 = _cfg_rd32(r2);
    r0 = __h18_call_002c028c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x6cu));
    r0 = _cfg_rd32((r5 + 0x20u));
    _cfg_wr32(r1, r0);
    _cfg_wr32(r7, r6);
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r9);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002c2b34(r0, r1, r2, r3);
L_00152f54:;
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

// DECOMP_FUNC(0x001289d8, 380)
extern "C" u32 __h18_lift_001289d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001289d8");
extern "C" u32 __h18_lift_001289d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = _cfg_rd8((r0 + 0x48u));
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128a20; }
    r1 = _cfg_rd16(r4);
    r2 = _cfg_rd16((r0 + 0xeu));
    r1 = (r1) - (r2);
    _cfg_wr16(r4, r1);
    r1 = _cfg_rd16((r4 + 0x2u));
    r2 = _cfg_rd16((r0 + 0x10u));
    r1 = (r1) - (r2);
    _cfg_wr16((r4 + 0x2u), r1);
    r1 = _cfg_rd16((r4 + 0x4u));
    r2 = _cfg_rd16((r0 + 0x12u));
    r1 = (r1) - (r2);
    _cfg_wr16((r4 + 0x4u), r1);
L_00128a20:;
    r1 = _cfg_rd8((r0 + 0x49u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128b48; }
    s[0] = _cfg_rd32((r0 + 0x18u));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_00128ad8; }
    s[1] = _cfg_rd32((r0 + 0x1cu));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00128ad8; }
    s[1] = _cfg_rd32((r0 + 0x24u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x28u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00128ad8; }
    s[1] = _cfg_rd32((r0 + 0x2cu));
    r1 = s[1];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (Z) { s[1] = _cfg_rd32((r0 + 0x30u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00128ad8; }
    s[1] = _cfg_rd32((r0 + 0x34u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x38u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[1] = _cfg_rd32((r0 + 0x3cu)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00128ad8; }
    s[1] = _cfg_rd32((r0 + 0x40u));
    r1 = s[1];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (Z) { s[1] = _cfg_rd32((r0 + 0x44u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_00128b48; }
L_00128ad8:;
    r1 = _cfg_rd16s(r4);
    r3 = _cfg_rd16s((r4 + 0x4u));
    r2 = _cfg_rd16s((r4 + 0x2u));
    s[2] = r1;
    s[1] = r3;
    s[0] = r2;
    r3 = (sp) + (0x4u);
    r2 = sp;
    r1 = (r0) + (0x18u);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = r2;
    _cfg_wr32(sp, s[2]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16(r4, r0);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r4 + 0x2u), r0);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r4 + 0x4u), r0);
L_00128b48:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001479d0, 380)
extern "C" u32 __h18_lift_001479d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001479d0");
extern "C" u32 __h18_lift_001479d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = 0xd8a02bf8u;
    r9 = 0x4ec4ec4fu;
    r8 = 0xd8a02a02u;
    r5 = 0x2befu;
L_001479ec:;
    r2 = _cfg_rd32((r4 + 0x2cu));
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
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x2cu));
    /* nop/hint */
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x19" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x77u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00147b34; }
L_00147a40:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r7; }
    if (Z) { goto L_00147adc; }
    r1 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r5; }
    if (Z) { goto L_00147adc; }
    r1 = _cfg_rd8(r0);
    r0 = (r0) + (r1);
    r3 = _cfg_rd8((r0 + 0xcu));
L_00147a6c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = _cfg_rd32(r0);
    r0 = (r1) & (0xffu);
    r0 = (r0) + (0x1u);
    r12 = (r1) & ~(0xffu);
    { u64 _p = (static_cast<u64>(r9) * static_cast<u64>(r0)); r6 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = (~(0xcu));
    r1 = (r1 >> 4u);
    r1 = (r1) * (r2);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) & (0xffu);
    r0 = (r0) | (r12);
    r1 = _cfg_rd32((r4 + 0x34u));
    r2 = (r0 << 16u);
    r0 = (r0) & ~(0xff00u);
    r2 = (r2 >> 24u);
    r2 = (r2) - (0x1u);
    r2 = (r2 << 8u);
    r2 = (r2) & (0xff00u);
    r0 = (r0) | (r2);
    _cfg_wr32(r1, r0); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00147a6c; }
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = 0x0u;
    r1 = _cfg_rd8((r1 + 0x2u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = r8; }
L_00147adc:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001479ec; }
    r6 = (r3) & (0xffu);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r4) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
    r1 = _cfg_rd8((r4 + 0x76u));
    r0 = 0x2u;
    r2 = r4;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + 0x76u), r0);
    if (Z) { r0 = (r2) + (0x64u); }
    if (Z) { r0 = __h18_call_002c4244(r0, r1, r2, r3); }
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00147a40;
L_00147b34:;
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

// DECOMP_FUNC(0x001568e4, 380)
extern "C" u32 __h18_lift_001568e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001568e4");
extern "C" u32 __h18_lift_001568e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r2) + (0x4u);
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    r7 = (r0) + (0x40u);
    if (Z) { goto L_00156918; }
L_00156904:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00156a60(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_00156904; }
L_00156918:;
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x2cu));
    _cfg_wr32((r5 + 0x30u), r0);
    r0 = _cfg_rd32((r5 + 0x3cu));
    _cfg_wr32((r5 + 0x40u), r0);
    r0 = _cfg_rd32((r5 + 0x6cu));
    _cfg_wr32((r5 + 0x70u), r0);
    r0 = _cfg_rd32((r5 + 0x7cu));
    _cfg_wr32((r5 + 0x80u), r0);
    r0 = _cfg_rd32((r5 + 0x8cu));
    _cfg_wr32((r5 + 0x90u), r0);
    r0 = _cfg_rd32((r5 + 0x9cu));
    _cfg_wr32((r5 + 0xa0u), r0);
    r0 = _cfg_rd32((r5 + 0xacu));
    _cfg_wr32((r5 + 0xb0u), r0);
    r0 = _cfg_rd32((r5 + 0x4cu));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = _cfg_rd32((r5 + 0x5cu));
    _cfg_wr32((r5 + 0x60u), r0);
    r0 = _cfg_rd32((r5 + 0xbcu));
    _cfg_wr32((r5 + 0xc0u), r0);
    r0 = _cfg_rd32((r5 + 0xccu));
    _cfg_wr32((r5 + 0xd0u), r0);
    r0 = _cfg_rd32((r5 + 0xdcu));
    _cfg_wr32((r5 + 0xe0u), r0);
    r0 = _cfg_rd32((r5 + 0xecu));
    _cfg_wr32((r5 + 0xf0u), r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    r1 = (r0) + (0x6cu);
    r3 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001569dc; }
    r12 = (r2 << 29u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r3); r1 = (r1 + 0x4u); }
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_001569dc; }
L_001569cc:;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_001569cc; }
L_001569dc:;
    r1 = (r0) + (0x80u);
    r3 = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156a1c; }
    r12 = (r2 << 29u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r3); r1 = (r1 + 0x4u); }
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00156a1c; }
L_00156a0c:;
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00156a0c; }
L_00156a1c:;
    r1 = _cfg_rd32((r0 + 0x90u));
    r0 = _cfg_rd32((r0 + 0x94u));
    r2 = 0x0u;
    r0 = (r0) - (r1);
    r3 = _cfg_asr32(r0, 2u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156a5c; }
    r3 = (r0 << 29u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, r2); r1 = (r1 + 0x4u); }
    r0 = _cfg_asr32(r0, 3u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00156a5c; }
L_00156a4c:;
    _cfg_wr32(r1, r2);
    r1 = (r1 + 0x4u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32(r1, r2);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00156a4c; }
L_00156a5c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138940, 388)
extern "C" u32 __h18_lift_00138940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00138940");
extern "C" u32 __h18_lift_00138940(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    _cfg_wr16((r4 + 0x7cu), r5);
    _cfg_wr16((r4 + 0x7eu), r5);
    _cfg_wr16((r4 + 0x80u), r5);
    r0 = 0x1u;
    _cfg_wr16((r4 + 0x82u), r5);
    _cfg_wr8((r4 + 0x84u), r0);
    r0 = _cfg_rd32(r1);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00138980; }
    r2 = _cfg_rd8s((r1 + 0x4u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r4;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00138980:;
    r0 = _cfg_rd32((r4 + 0x78u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001389d8; }
    r2 = _cfg_rd32((r4 + 0x58u));
    r0 = _cfg_rd8s((r0 + 0x10u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001389d8; }
    _cfg_wr16((r4 + 0x5cu), r1);
    _cfg_wr16((r4 + 0x5eu), r5);
    _cfg_wr8((r4 + 0x87u), r5);
    _cfg_wr8((r4 + 0x8au), r5);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr8((r4 + 0x60u), r0);
    r1 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r2) + ((r2 << 1u));
    r0 = (r1) + ((r0 << 2u));
    if (Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    _cfg_wr32((r4 + 0x20u), r0);
L_001389d8:;
    r0 = _cfg_rd32((r4 + 0x78u));
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00138a38; }
    r2 = _cfg_rd32((r4 + 0x64u));
    r0 = _cfg_rd8s((r0 + 0x18u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138a38; }
    _cfg_wr16((r4 + 0x68u), r1);
    _cfg_wr16((r4 + 0x6au), r5);
    _cfg_wr8((r4 + 0x88u), r5);
    _cfg_wr8((r4 + 0x8au), r5);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr8((r4 + 0x6cu), r0);
    r1 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r2) + ((r2 << 1u));
    r0 = (r1) + ((r0 << 2u));
    if (Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x2cu), r0);
L_00138a38:;
    r0 = _cfg_rd32((r4 + 0x78u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00138ac0; }
    r3 = _cfg_rd32((r4 + 0x48u));
    r1 = 0x0u;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r1;
    r12 = _cfg_rd16((r3 + 0x6u));
    (void)_cfg_sub_f(r1, (r12 >> 2u), N, Z, C, V);
    if (!C) { r3 = _cfg_rd32((r3 + 0x18u)); }
    if (C) { goto L_00138a94; }
L_00138a68:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00138a78; }
    r0 = (r3) + ((r0 << 2u));
    goto L_00138a98;
L_00138a78:;
    lr = (r3) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    lr = _cfg_rd16s(lr);
    (void)_cfg_add_f(lr, 0x1u, N, Z, C, V);
    if (Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r0, (r12 >> 2u), N, Z, C, V);
    if (!C) { goto L_00138a68; }
L_00138a94:;
    r0 = r5;
L_00138a98:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x70u), r0);
    if (Z) { goto L_00138ac0; }
    _cfg_wr16((r4 + 0x74u), r5);
    _cfg_wr16((r4 + 0x76u), r5);
    _cfg_wr8((r4 + 0x89u), r5);
    _cfg_wr8((r4 + 0x8au), r5);
    r0 = _cfg_rd16s(r0);
    r1 = (~(0x0u));
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00138ac0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110d88, 392)
extern "C" u32 __h18_lift_00110d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00110d88");
extern "C" u32 __h18_lift_00110d88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = (r0) + (0x8u);
    r0 = __h18_call_0011b850(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x314u), r1);
    r0 = (r0 + 0x314u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r5);
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x2cu);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r0 = (r0) - (0x348u);
    r1 = (r1) & ~(0xffu);
    r1 = (r1) | (r5);
    r3 = (((r5 << 8u)) >= 32u ? 0u : ((r3) << (((r5 << 8u)) & 31u)));
    r1 = (r1) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    _cfg_wr32((r0 + 0x318u), r5);
    r2 = 0xe5cu;
    r1 = (r1) | (r3);
    _cfg_wr8((r0 + 0x330u), r5);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x331u), r5);
    _cfg_wr32((r0 + 0x335u), r5);
    _cfg_wr32((r0 + 0x339u), r5);
    _cfg_wr32((r0 + 0x33du), r5);
    _cfg_wr32((r0 + 0x35cu), r5);
    _cfg_wr32((r0 + 0x360u), r5);
    _cfg_wr32((r0 + 0x364u), r5);
    _cfg_wr32((r0 + 0x368u), r5);
    _cfg_wr32((r0 + 0x36cu), r5);
    _cfg_wr32((r0 + 0x370u), r5);
    _cfg_wr32((r0 + 0x374u), r5);
    _cfg_wr32((r0 + 0x378u), r5);
    _cfg_wr32((r0 + 0x37cu), r5);
    _cfg_wr32((r0 + 0x380u), r5);
    _cfg_wr32((r0 + 0x384u), r5);
    _cfg_wr32((r0 + 0x388u), r5);
    _cfg_wr32((r0 + 0x38cu), r5);
    _cfg_wr32((r0 + 0x390u), r5);
    _cfg_wr32((r0 + 0x394u), r5);
    _cfg_wr32((r0 + 0x398u), r5);
    _cfg_wr32((r0 + 0x39cu), r5);
    _cfg_wr32((r0 + 0x3a0u), r5);
    _cfg_wr32((r0 + 0x3a4u), r5);
    _cfg_wr32((r0 + 0x3a8u), r5);
    _cfg_wr32((r0 + 0x3acu), r5);
    _cfg_wr32((r0 + 0x3b0u), r5);
    _cfg_wr32((r0 + 0x3b4u), r5);
    _cfg_wr32((r0 + 0x3b8u), r5);
    _cfg_wr32((r0 + 0x3bcu), r5);
    _cfg_wr32((r0 + 0x3c0u), r5);
    _cfg_wr32((r0 + 0x3c4u), r5);
    _cfg_wr32((r0 + 0x3c8u), r5);
    _cfg_wr32((r0 + 0x3ccu), r5);
    _cfg_wr32((r0 + 0x3d0u), r5);
    _cfg_wr32((r0 + 0x3d4u), r5);
    _cfg_wr32((r0 + 0x3d8u), r5);
    _cfg_wr32((r0 + 0x3dcu), r5);
    _cfg_wr32((r0 + 0x3e0u), r5);
    _cfg_wr32((r0 + 0x3e4u), r5);
    _cfg_wr32((r0 + 0x3e8u), r5);
    _cfg_wr32((r0 + 0x3ecu), r5);
    _cfg_wr32((r0 + 0x3f0u), r5);
    _cfg_wr32((r0 + 0x3f4u), r5);
    _cfg_wr32((r0 + 0x3f8u), r5);
    _cfg_wr32((r0 + 0x3fcu), r5);
    _cfg_wr32((r0 + 0x400u), r5);
    _cfg_wr32((r0 + 0x404u), r5);
    _cfg_wr32((r0 + 0x408u), r5);
    _cfg_wr32((r0 + 0x40cu), r5);
    _cfg_wr32((r0 + 0x410u), r5);
    _cfg_wr32((r0 + 0x414u), r5);
    _cfg_wr32((r0 + 0x418u), r5);
    _cfg_wr32((r0 + 0x41cu), r5);
    _cfg_wr32((r0 + 0x420u), r5);
    _cfg_wr32((r0 + 0x424u), r5);
    _cfg_wr32((r0 + 0x428u), r5);
    _cfg_wr32((r0 + 0x42cu), r5);
    _cfg_wr32((r0 + 0x430u), r5);
    _cfg_wr32((r0 + 0x434u), r5);
    _cfg_wr32((r0 + 0x438u), r5);
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x43cu), r5);
    _cfg_wr32((r0 + 0x444u), r1);
    _cfg_wr32((r0 + 0x440u), r5);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d3410, 392)
extern "C" u32 __h18_lift_001d3410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d3410");
extern "C" u32 __h18_lift_001d3410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (~(0x0u));
    r7 = 0x447e58u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[18] = s[0]; s[19] = s[1];
    s[20] = s[2]; s[21] = s[3];
    r0 = _cfg_rd32(r7);
    s[17] = 0x0u;
    r0 = _cfg_rd8((r0 + 0xe3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d3580; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002671d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r8 = 0x0u;
    _cfg_wr8((r0 + 0xe0cu), r8);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d3580; }
    r9 = 0x42b40000u;
    r4 = 0x0u;
    r10 = (r9) - (0x280000u);
L_001d3470:;
    r0 = _cfg_rd32(r7);
    r5 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r5 << 3u));
    r1 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d34fc; }
    r0 = (r0) + (0x1cu);
    s[2] = s[20];
    s[1] = s[19];
    s[0] = s[18];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[16] = s[0];
    r0 = s[16];
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d34fc; }
    r0 = _cfg_rd32(r7);
    s[3] = s[21];
    s[2] = s[20];
    r0 = (r0) + ((r5 << 3u));
    r0 = (r0) + (0x1cu);
    s[1] = s[19];
    s[0] = s[18];
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d34fc; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d34f4; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001d34fc; }
L_001d34f4:;
    s[17] = s[16];
    r6 = r4;
L_001d34fc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_001d3470; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d3580; }
    r0 = _cfg_rd32(r7);
    r1 = ((r6 << 3u)) - (r6);
    r2 = 0x1u;
    r1 = (r0) + ((r1 << 3u));
    _cfg_wr8((r0 + 0xe0cu), r2);
    _cfg_wr32((r0 + 0xe10u), r6);
    r2 = _cfg_rd16s((r1 + 0x12u));
    _cfg_wr32((r0 + 0xe14u), r2);
    r0 = _cfg_rd16s((r1 + 0x14u));
    r0 = __h18_call_0026715c(r0, r1, r2, r3);
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001d3574; }
    r2 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r2, 0x30u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r1 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001d3574; }
    r1 = (r0) + (0x8u);
    r0 = _cfg_rd32(r7);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x21cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002bf86c(r0, r1, r2, r3);
L_001d3574:;
    r0 = _cfg_rd32(r7);
    _cfg_wr8((r0 + 0xe1cu), r8);
    _cfg_wr8((r0 + 0xe1du), r8);
L_001d3580:;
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
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// ---------------------------------------------------------------------------
// 0x001069BC -- configure the global render camera block.
//
//   r0 / camera : 0x508-byte projection block (constructed at 0x002C2210)
//   s0 / p0     : basis scale and near clip distance
//   s1 / p1     : stored at camera+0x50C
//   s2 / p2     : stored at camera+0x510
//   s3 / p3     : far clip distance
//
// Straight-line body: constructor, screen-size query, six floats stored at
// camera+0x4A0, a 3x4 basis matrix handed to the camera helper, clip range,
// then global registration.
// ---------------------------------------------------------------------------
static inline f32 SqrtF32(f32 value) {
    f32 result;
    asm("vsqrt.f32 %0, %1" : "=t"(result) : "t"(value));
    return result;
}

extern "C" void engine_func_002c2210(void* camera, u32 mode);    // 0x002C2210
extern "C" u32  engine_func_002c17ac(u32 index);                 // 0x002C17AC
extern "C" u32  engine_func_002c1784(u32 index);                 // 0x002C1784
extern "C" void func_0011cffc(void* camera, f32 s0, f32 s1, f32 s2,
                              f32 s3, f32 s4, f32 s5);           // 0x0011CFFC
extern "C" void func_0011cfa4(void* camera, const f32* mtx34);   // 0x0011CFA4
extern "C" void ui_func_002c1774(void* camera, f32 s0, f32 s1);  // 0x002C1774
extern "C" void battle_func_002c1740(void* camera);              // 0x002C1740

// DECOMP_FUNC(0x001069bc, 400)
extern "C" void engine_func_001069bc(void* camera, f32 p0, f32 p1, f32 p2,
                                     f32 p3) {
    engine_func_002c2210(camera, 1);

    // Both screen dimensions are queried as unsigned integers (vcvt.f32.u32).
    const f32 screen_width = static_cast<f32>(engine_func_002c17ac(0));
    const f32 screen_height = static_cast<f32>(engine_func_002c1784(0));

    func_0011cffc(camera, 0.0f, screen_height, screen_width, 0.0f, 1.0f, 1.0f);

    u8* const base = static_cast<u8*>(camera);
    *reinterpret_cast<f32*>(base + 0x508) = p0;
    *reinterpret_cast<f32*>(base + 0x50c) = p1;
    *reinterpret_cast<f32*>(base + 0x510) = p2;
    *reinterpret_cast<f32*>(base + 0x514) = p0;
    *reinterpret_cast<f32*>(base + 0x518) = 1.0f;

    // Basis rows: X and Z are scaled by the sign of p0, Y stays unit length,
    // and the Z translation is pulled back by |p0|.  Keep the original
    // reciprocal-then-multiply order so the sign is bit-exact.
    const f32 length = SqrtF32(p0 * p0);
    const f32 axis = p0 * (1.0f / length);
    f32 mtx34[12] = {
        axis, 0.0f, 0.0f, -0.0f,
        0.0f, 1.0f, 0.0f, -0.0f,
        0.0f, 0.0f, axis, -(p0 * axis),
    };
    func_0011cfa4(camera, mtx34);

    ui_func_002c1774(camera, p0, p3);
    battle_func_002c1740(camera);
}


// ---------------------------------------------------------------------------
// 0x00191B64 -- fold the five signed halfword fields of the interaction table
// into the selected entry of the 0x3600 table and advance the caller's
// running accumulator.
//
//   r0 / context : object with the selected-entry index at +0xCF78
//                  (0xCC00 + 0x378), an entry array at +0x3600 with stride
//                  0x620, and a 32-bit accumulator at +0xCFCC
//                  (0xCC00 + 0x3CC)
//
// For each of the five fields at table+0x12..0x1A the function calls the
// interaction-table getter (0x002B66EC), reads the signed table value, reads
// the signed selected-entry value at entry+0x6A..0x72, and adds the difference
// to a signed sum. It then calls the getter again and copies the (unsigned)
// entry value over the table value. The index is re-read after every call
// because the getter and the entry array are writable globals; the ten calls
// are observable and must not be merged. Finally the signed sum is added to
// the 32-bit accumulator with wrap-around.
// ---------------------------------------------------------------------------
extern "C" void* script_vm_func_002b66ec();   // 0x002B66EC

namespace {

constexpr u32 kEntryArrayOffset = 0x3600;
constexpr u32 kEntryStride      = 0x620;   // ((index * 49) << 5)
constexpr u32 kSelectedIndex    = 0xcf78;  // 0xcc00 + 0x378
constexpr u32 kAccumulator      = 0xcfcc;  // 0xcc00 + 0x3cc
constexpr u32 kTableFieldBase   = 0x12;
constexpr u32 kEntryFieldBase   = 0x6a;

inline u8* selectedEntry(u8* context) {
    const u32 index = *reinterpret_cast<const u32*>(context + kSelectedIndex);
    return context + kEntryArrayOffset + index * kEntryStride;
}

}  // namespace

// DECOMP_FUNC(0x00191b64, 400)
extern "C" void script_vm_func_00191b64(void* context) {
    u8* const base = static_cast<u8*>(context);
    s32 sum = 0;

    for (u32 field = 0; field < 5; ++field) {
        const u32 tableOffset = kTableFieldBase + field * 2;
        const u32 entryOffset = kEntryFieldBase + field * 2;

        // Signed difference: table value from this call, entry value from the
        // index as re-read after the call.
        u8* const tableForRead = static_cast<u8*>(script_vm_func_002b66ec());
        const s32 tableValue =
            *reinterpret_cast<const s16*>(tableForRead + tableOffset);
        const s32 entryValue =
            *reinterpret_cast<const s16*>(selectedEntry(base) + entryOffset);
        sum += tableValue - entryValue;

        // Fresh getter result, then copy the current unsigned entry value.
        u8* const tableForWrite = static_cast<u8*>(script_vm_func_002b66ec());
        *reinterpret_cast<u16*>(tableForWrite + tableOffset) =
            *reinterpret_cast<const u16*>(selectedEntry(base) + entryOffset);
    }

    u32* const accumulator = reinterpret_cast<u32*>(base + kAccumulator);
    *accumulator = *accumulator + static_cast<u32>(sum);
}

// ---------------------------------------------------------------------------
// 0x00140318 -- forward one selector through the engine lookup/filter chain.
//
// ABI (r0-r3 plus two stack words):
//   r0  self      object; +0x00 = vtable, +0x04 = opaque context that is
//                 re-read before every helper call
//   r1  selector  forwarded to 0x0014D390 and used as the default index for
//                 0x001522DC
//   r2  stream    opaque pointer forwarded to 0x002AC8E4 / 0x001404AC
//   r3  flags     bit 1 runs the 0x002AC8E4 pre-pass, bit 3 enables the
//                 vtable lookup; no other flag bit is read
//   [sp+0x00] extra   opaque word forwarded to 0x002AC8E4 / 0x001404AC
//   [sp+0x04] alt     selector for 0x001522DC; 0xFFFFFFFF selects `selector`
//
// Flow:
//   key = 0x002ACA0C(self->context);
//   if ((flags & 2) != 0 && !0x002AC8E4(self, key, stream, extra, 0))
//       return 0;
//   if ((flags & 8) == 0)
//       return 1;
//   key = vtable[0x10 / 4](self, key);
//   if (key != nullptr) {
//       record.value = 0; record.name[0] = record.name[1] = 0;
//       if (!0x0014D390(self->context, selector, &record)) return 0;
//       index = record.id;
//       0x002AC6D0(&cursor, key);
//       record.name[0..4] = 0;
//       if (!0x002AC614(&cursor, &record, index, 0)) return 0;
//       if (!0x001404AC(self, record.id, record.value, stream, flags, extra))
//           return 0;
//       return 1;
//   }
//   list = 0x001522DC(self->context, alt == 0xFFFFFFFF ? selector : alt);
//   if (list[0] == 0) return 1;
//   for (i = 0; list[0] > i; ++i) {
//       (void)list[1 + i];                  // loaded, then discarded
//       key = 0x002ACA0C(self->context);
//       if (!0x002AC8E4(self, key, stream, extra, 1)) return 0;
//   }
//   return 1;
//
// The 0x002AC8E4 fifth (stack) argument is 0 for the pre-pass and 1 for every
// loop iteration.  The 0x001522DC result is dereferenced without a null check,
// so a null list faults exactly as in the original, and the loop's
// `tst flags,#8` at 0x00140458 is always true because only the flags&8 path
// reaches it.  The element load at 0x0014045C is dead: 0x0014046C overwrites
// r1 with the 0x002ACA0C result before it is used.
//
// Record written by 0x0014D390 and 0x002AC614 (0x18 bytes): +0x00/+0x04 words,
// a five-byte name at +0x08, four flag bytes at +0x0D..+0x10 and a float at
// +0x14.  Only +0x00/+0x04 are read back here, as the 0x001404AC arguments.
// ---------------------------------------------------------------------------
extern "C" void* engine_func_002aca0c(void* context);             // 0x002ACA0C
extern "C" s32   engine_func_002ac8e4(void* self, void* key, void* stream,
                                      void* extra, u32 mode);      // 0x002AC8E4
extern "C" s32   engine_func_0014d390(void* context, u32 selector,
                                      void* record);               // 0x0014D390
extern "C" void  engine_func_002ac6d0(void* cursor, void* key);    // 0x002AC6D0
extern "C" s32   engine_func_002ac614(void* cursor, void* record,
                                      u32 index, u32 mode);        // 0x002AC614
extern "C" s32   engine_func_001404ac(void* self, u32 first, u32 second,
                                      void* stream, u32 flags,
                                      void* extra);                // 0x001404AC
extern "C" void* func_001522dc(void* context, u32 selector);       // 0x001522DC

namespace {

constexpr u32 kContextOffset = 0x04;
constexpr u32 kVtableSlot    = 0x10;
constexpr u32 kPrePassFlag   = 0x02;
constexpr u32 kLookupFlag    = 0x08;
constexpr u32 kNoAlternate   = 0xffffffffu;
constexpr u32 kNameBytes     = 5;
constexpr u32 kRecordSize    = 0x18;

struct TargetObject {
    void** vtable;   // +0x00: slot 0x10 is called with (self, key)
    void*  context;  // +0x04: opaque, passed to 0x002ACA0C/0x0014D390/0x001522DC
};

// Layout confirmed by the decompiled 0x002AC614.
struct CandidateRecord {
    u32 id;                       // +0x00
    u32 value;                    // +0x04
    u8  name[kNameBytes];         // +0x08..+0x0C
    u8  flag0d;                   // +0x0D
    u8  flag0e;                   // +0x0E
    u8  flag0f;                   // +0x0F
    u8  flag10;                   // +0x10
    u8  reserved[3];              // +0x11..+0x13
    f32 scale;                    // +0x14
};

// 0x002AC6D0 writes both words; this function only forwards the object.
struct LookupCursor {
    void* first;                  // +0x00
    void* second;                 // +0x04
};

using LookupSlot = void* (*)(void*, void*);

static_assert(sizeof(CandidateRecord) == kRecordSize, "record layout");
static_assert(sizeof(LookupCursor) == 8, "cursor layout");

}  // namespace

// DECOMP_FUNC(0x00140318, 404)
extern "C" s32 engine_func_00140318(TargetObject* self, u32 selector,
                                    void* stream, u32 flags, void* extra,
                                    u32 alt_selector) {
    void* key = engine_func_002aca0c(self->context);

    if ((flags & kPrePassFlag) != 0) {
        if (engine_func_002ac8e4(self, key, stream, extra, 0) == 0) {
            return 0;
        }
    }

    if ((flags & kLookupFlag) == 0) {
        return 1;
    }

    void** const vtable = self->vtable;
    const LookupSlot lookup =
        reinterpret_cast<LookupSlot>(vtable[kVtableSlot / 4]);
    key = lookup(self, key);

    if (key != nullptr) {
        CandidateRecord record;
        record.value = 0;      // [sp+0x04]
        record.name[0] = 0;    // [sp+0x08]
        record.name[1] = 0;    // [sp+0x09]

        if (engine_func_0014d390(self->context, selector, &record) == 0) {
            return 0;
        }
        const u32 index = record.id;   // [sp+0x00]

        LookupCursor cursor;
        engine_func_002ac6d0(&cursor, key);

        for (u32 i = 0; i < kNameBytes; ++i) {
            record.name[i] = 0;        // [sp+0x08..+0x0C]
        }

        if (engine_func_002ac614(&cursor, &record, index, 0) == 0) {
            return 0;
        }

        if (engine_func_001404ac(self, record.id, record.value, stream, flags,
                                 extra) == 0) {
            return 0;
        }
        return 1;
    }

    const u32 lookup_selector =
        (alt_selector == kNoAlternate) ? selector : alt_selector;
    // The original re-reads the list count at 0x00140490 after every helper
    // call, so the pointee must not be const-qualified (which would let the
    // compiler hoist the load out of the loop).
    u32* const list =
        static_cast<u32*>(func_001522dc(self->context, lookup_selector));
    if (list[0] == 0) {
        return 1;
    }

    for (u32 i = 0; list[0] > i; ++i) {
        (void)list[1 + i];   // 0x0014045C loads this element, then discards it

        void* const item = engine_func_002aca0c(self->context);
        if (engine_func_002ac8e4(self, item, stream, extra, 1) == 0) {
            return 0;
        }
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x001234DC -- emit one view's two renderer parameters.
//
//   r0 / mode : 0x400 selects view 0, 0x401 selects view 1, and 0x402 selects
//               both; any other value performs no work.  The caller at
//               0x0010EC6C passes 0x402.
//
// State lives at the fixed global 0x004C6290.  The two views are 4-byte
// oriented records at +i*4:
//   +0x008/+0x00C  source coordinate for view 0 / view 1
//   +0x128/+0x12C  scene-node pointer for view 0 / view 1
//   +0x130         extra scene-node pointer read by the 0x702 path
//   +0x134..+0x148 per-view scale/bias/extent slots
//   +0x14C/+0x150 per-view boolean passed to the renderer, then inverted
//   +0x164         renderer state (0x700, 0x701, 0x702)
//
// Scene node:
//   +0x004 base, +0x008 type id, +0x00C scale, +0x010 extent, +0x014 mode
//
// The type id selects the class bits and the scale multiplier:
//   0x8051 -> class 1, scale x3     0x8056 -> class 4, scale x2
//   0x8057 -> class 3, scale x2     0x8058 -> class 0, scale x4
//   0x8D62 -> class 2, scale x2     other   -> class 0, scale x0
// The comparison against 0x8057 is signed, as in the original `bgt`.
//
// func_001376a4 is a 7-argument wrapper (4 register + 3 stack words) around
// 0x0013AAF0, which stores a draw record into one of two slots.
// ---------------------------------------------------------------------------
extern "C" void func_001376a4(u32 slot, u32 value, u32 param_a, u32 param_b,
                              u32 param_c, u32 flags, u32 value_copy);  // 0x001376A4

namespace {

constexpr u32 kRenderState = 0x004c6290;

constexpr u32 kNodeBase       = 0x04;
constexpr u32 kNodeType       = 0x08;
constexpr u32 kNodeScale      = 0x0c;
constexpr u32 kNodeExtent     = 0x10;
constexpr u32 kNodeMode       = 0x14;

constexpr u32 kViewNode       = 0x128;  // + i*4
constexpr u32 kViewSource     = 0x008;  // + i*4
constexpr u32 kViewBias       = 0x134;  // + i*4
constexpr u32 kViewLimit      = 0x140;  // + i*4
constexpr u32 kViewFlag       = 0x14c;  // + i*4
constexpr u32 kExtraNode      = 0x130;
constexpr u32 kExtraExtent    = 0x148;
constexpr u32 kExtraBias      = 0x13c;
constexpr u32 kRendererState  = 0x164;

inline u32 load32(const u8* base, u32 offset) {
    return *reinterpret_cast<const u32*>(base + offset);
}

inline void store32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<u32*>(base + offset) = value;
}

inline u8* loadNode(const u8* base, u32 offset) {
    return *reinterpret_cast<u8* const*>(base + offset);
}

// Shape the node type into the class bits and scale multiplier used by the
// renderer.  The first comparison is signed; the equality tests are exact.
inline void classifyNodeType(s32 type, u32* nodeClass, u32* nodeScale) {
    if (type == 0x8057) {
        *nodeClass = 3;
        *nodeScale = 2;
    } else if (type > 0x8057) {
        const u32 diff = static_cast<u32>(type) - 0x8057u;
        if (diff == 1) {
            *nodeClass = 0;
            *nodeScale = 4;
        } else if (diff - 0xd00u - 0xbu == 0) {
            *nodeClass = 2;
            *nodeScale = 2;
        } else {
            *nodeClass = 0;
            *nodeScale = 0;
        }
    } else {
        u32 diff = static_cast<u32>(type) - 0x8000u;
        diff -= 0x51u;
        if (diff == 0) {
            *nodeClass = 1;
            *nodeScale = 3;
        } else if (diff == 5) {
            *nodeClass = 4;
            *nodeScale = 2;
        } else {
            *nodeClass = 0;
            *nodeScale = 0;
        }
    }
}

}  // namespace

// DECOMP_FUNC(0x001234dc, 408)
extern "C" void func_001234dc(u32 mode) {
    u8* const state = reinterpret_cast<u8*>(kRenderState);

    for (u32 i = 0; i < 2; ++i) {
        if (mode != i + 0x400u && mode != 0x402u) {
            continue;
        }

        const u32 view = i * 4;
        u8* const node = loadNode(state, kViewNode + view);

        u32 nodeClass;
        u32 nodeScale;
        classifyNodeType(
            static_cast<s32>(load32(node, kNodeType)), &nodeClass, &nodeScale);

        const u32 extent = load32(node, kNodeExtent) -
                           load32(state, kViewSource + view) -
                           load32(state, kViewLimit + view);
        const u32 nodeScaleValue = load32(node, kNodeScale);
        u32 scaled = nodeScaleValue * extent +
                     load32(state, kViewBias + view);

        const u32 nodeMode = load32(node, kNodeMode);
        const u32 paramC = nodeScaleValue * nodeScale;
        const u32 paramA = nodeScale * scaled + load32(node, kNodeBase);

        u32 flags = nodeClass |
                    ((nodeMode == 0x10000u) ? 0x100u : 0x300u);
        u32 paramB = 0;

        if (i == 0) {
            const u32 rendererState = load32(state, kRendererState);

            if (rendererState == 0x700u) {
                flags |= 0x40u;
            } else if (rendererState - 0x701u == 0) {
                // 0x701: class/mode bits only, without the 0x40 bit.
            } else if (rendererState - 0x701u == 1) {
                // 0x702: merge the extra scene node into the second parameter.
                flags |= 0x20u;
                u8* const extra = loadNode(state, kExtraNode);
                const u32 extraExtent = load32(extra, kNodeExtent) -
                                        load32(state, kViewSource) -
                                        load32(state, kExtraExtent);
                paramB = nodeScale *
                             (load32(extra, kNodeScale) * extraExtent +
                              load32(state, kExtraBias)) +
                         load32(extra, kNodeBase);
            } else {
                flags |= 0x40u;
            }
        }

        u32* const flag = reinterpret_cast<u32*>(state + kViewFlag + view);
        const u32 value = *flag;
        func_001376a4(i, value, paramA, paramB, paramC, flags, value);
        *flag = (*flag == 0) ? 1u : 0u;
    }
}

// ---------------------------------------------------------------------------
// 0x0015B1A4 -- append three per-draw records to the GPU command stream
// rooted at g_GpuCommandCursor (0x004652A0).
//
//   object+0x08 -> state      (state+0x08 -> u32, bit 2 must be set)
//   object+0x44 -> node       (null: nothing is emitted)
//   object+0xA4 -> matrix set (3x4 matrix at +0x148)
//   node+0x00   -> vtable     (slot 0x14 returns a 3x4 matrix)
//   node+0x08   -> entry
//   node+0x0C   -> non-zero enables the vtable transform
//
// The first two records (0x80000016 / 0x80000017) copy the 16-byte blocks at
// entry+0xB8 and entry+0xC8. The third (0x80000018) transforms the entry
// scale triple at entry+0xD8..+0xE0: when bit 1 of entry+0x18 is set and
// node+0x0C is non-zero, the scale is first transformed by the vtable matrix
// and then by the matrix at [object+0xA4]+0x148; the scale triple is re-read
// after the vtable call. The fourth payload word is the raw word at
// entry+0xE4 (not converted).
//
// Each record is 0x18 bytes: an 8-byte header followed by a 16-byte payload.
// 0x002A1A08 copies four source words to the destination in reverse order.
// ---------------------------------------------------------------------------
extern "C" void func_002a1a08(void* dst, const void* src);  // 0x002A1A08
extern u32* g_GpuCommandCursor;                             // 0x004652A0

namespace {

constexpr u32 kGpuRecordWords  = 0x18 / 4;      // six words per record
constexpr u32 kGpuHeaderMarker = 0x804f02c0u;
constexpr u32 kRenderGateBit   = 4u;            // [object+8] chain, bit 2

inline u8* LoadPointer(const u8* base, u32 offset) {
    return *reinterpret_cast<u8* const*>(base + offset);
}

inline u32 LoadU32(const u8* base, u32 offset) {
    return *reinterpret_cast<const u32*>(base + offset);
}

inline f32 LoadF32(const u8* base, u32 offset) {
    return *reinterpret_cast<const f32*>(base + offset);
}

using GetDrawMatrix = const void* (*)(void*);

}  // namespace

// DECOMP_FUNC(0x0015b1a4, 408)
extern "C" void func_0015b1a4(void* object) {
    u8* const base = static_cast<u8*>(object);

    u8* const node = LoadPointer(base, 0x44);
    if (node == nullptr) {
        return;
    }

    // Two pointer hops from object+0x08, then a plain word load.
    u8* const state = LoadPointer(base, 0x08);
    const u32 render_flags = LoadU32(LoadPointer(state, 0x08), 0);
    if ((render_flags & kRenderGateBit) == 0) {
        return;
    }

    u8* const entry = LoadPointer(node, 0x08);

    u32* const first = g_GpuCommandCursor;
    first[0] = 0x80000016u;
    first[1] = kGpuHeaderMarker;
    func_002a1a08(first + 2, entry + 0xb8);
    g_GpuCommandCursor = g_GpuCommandCursor + kGpuRecordWords;

    u32* const second = g_GpuCommandCursor;
    second[0] = 0x80000017u;
    second[1] = kGpuHeaderMarker;
    func_002a1a08(second + 2, entry + 0xc8);
    g_GpuCommandCursor = g_GpuCommandCursor + kGpuRecordWords;

    f32 x = LoadF32(entry, 0xd8);
    f32 y = LoadF32(entry, 0xdc);
    f32 z = LoadF32(entry, 0xe0);

    if ((LoadU32(entry, 0x18) & 2u) != 0 && LoadU32(node, 0x0c) != 0) {
        void** const vtable = *reinterpret_cast<void***>(node);
        const u8* const matrix = static_cast<const u8*>(
            reinterpret_cast<GetDrawMatrix>(vtable[0x14 / 4])(node));

        // The original reloads the scale triple after the vtable call, so a
        // callee that rewrites entry+0xD8..+0xE0 is observed.
        const f32 a = LoadF32(entry, 0xd8);
        const f32 b = LoadF32(entry, 0xdc);
        const f32 c = LoadF32(entry, 0xe0);
        x = LoadF32(matrix, 0x00) * a +
            LoadF32(matrix, 0x04) * b +
            LoadF32(matrix, 0x08) * c;
        y = LoadF32(matrix, 0x10) * a +
            LoadF32(matrix, 0x14) * b +
            LoadF32(matrix, 0x18) * c;
        z = LoadF32(matrix, 0x20) * a +
            LoadF32(matrix, 0x24) * b +
            LoadF32(matrix, 0x28) * c;
    }

    // Second transform: the 3x4 matrix at [object+0xA4]+0x148.
    const u8* const matrix_set = LoadPointer(base, 0xa4);
    const u8* const m = matrix_set + 0x148;
    f32 payload[4];
    payload[0] = LoadF32(m, 0x00) * x +
                 LoadF32(m, 0x04) * y +
                 LoadF32(m, 0x08) * z;
    payload[1] = LoadF32(m, 0x10) * x +
                 LoadF32(m, 0x14) * y +
                 LoadF32(m, 0x18) * z;
    payload[2] = LoadF32(m, 0x20) * x +
                 LoadF32(m, 0x24) * y +
                 LoadF32(m, 0x28) * z;
    payload[3] = LoadF32(entry, 0xe4);  // raw word copied verbatim

    u32* const third = g_GpuCommandCursor;
    third[0] = 0x80000018u;
    third[1] = kGpuHeaderMarker;
    func_002a1a08(third + 2, payload);
    g_GpuCommandCursor = g_GpuCommandCursor + kGpuRecordWords;
}

// ---------------------------------------------------------------------------
// 0x00155FD0 -- per-frame upkeep loop for the engine object returned by
// 0x002AD630.
//
// The 412-byte symbol contains two textual fragments: a 24-byte entry stub
// (0x00155FD0..0x00155FE7) that resolves the owning object through 0x002AD630,
// and the loop body (0x00155FE8..0x00156167) it falls through into.  The stub
// restores the caller's LR before falling through, so both fragments execute
// as one function.  The stub's `mov r1, r0` copy of the original argument is
// dead: the loop body never reads r1.
//
// One iteration synchronises through either 0x00159DC4 (when [object+8] is
// set, which also starts a 64-bit tick measurement) or 0x002A232C, runs the
// two optional callbacks, releases the two lock objects, and finally stores
// the frame duration (measured helper interval + wall-clock tick delta) at
// [object+0..7] when [object+8] is set at the end of the iteration.  The loop
// continues while [object+0xD] is non-zero, so termination is controlled by
// the called code.
// ---------------------------------------------------------------------------
extern "C" void* func_002ad630(void* argument);              // 0x002AD630
extern "C" void  func_00159dc4(u64* elapsed_ticks);          // 0x00159DC4
extern "C" void  func_002a232c();                            // 0x002A232C
extern "C" void  func_00153268(u8* table, u32 index, u32* first,
                              u32* second);                  // 0x00153268
extern "C" void  func_002c4244(void* lock);                  // 0x002C4244
extern "C" void  func_002c3aa8(void* lock);                  // 0x002C3AA8
extern "C" void  func_002c3a24(void* lock);                  // 0x002C3A24
extern "C" void  func_002c3628(void* lock);                  // 0x002C3628
extern "C" void  func_00159ee4();                            // 0x00159EE4

// `svc #0x28` is nn::os::GetSystemTick; it returns the 64-bit tick in r0:r1.
namespace nn {
namespace os {
u64 GetSystemTick();
} // namespace os
} // namespace nn

namespace {

constexpr u32 kProfilerTableAddress = 0x004e6f14u; // literal at 0x00156168

inline u8 LoadU8(const u8* base, u32 offset) {
    return *reinterpret_cast<const u8*>(base + offset);
}

inline s8 LoadS8(const u8* base, u32 offset) {
    return *reinterpret_cast<const s8*>(base + offset);
}

inline void StoreU32(u8* base, u32 offset, u32 value) {
    *reinterpret_cast<u32*>(base + offset) = value;
}

using FrameCallback = void (*)(u32);

} // namespace

// DECOMP_FUNC(0x00155fd0, 412)
extern "C" void engine_func_00155fd0(void* argument) {
    u8* const base = static_cast<u8*>(func_002ad630(argument));

    // Original: mov r0,#1 / strb r0,[base+0xD] (0x00155FF4..0x00155FFC).
    *reinterpret_cast<u8*>(base + 0xd) = 1;

    do {
        u64 measured_ticks = 0;
        u64 start_tick = 0;

        if (LoadU8(base, 8) != 0) {
            func_00159dc4(&measured_ticks);
            start_tick = nn::os::GetSystemTick();
        } else {
            func_002a232c();
        }

        const bool has_work_callback = LoadU32(base, 0x28) != 0;
        const s8 cleanup_selector = LoadS8(base, 0xe);

        bool counters_active = false;
        if (cleanup_selector != 0) {
            u8* const profiler =
                reinterpret_cast<u8*>(static_cast<std::uintptr_t>(kProfilerTableAddress));
            u32 counter_0 = 0;
            u32 counter_0_aux = 0;
            u32 counter_1 = 0;
            u32 counter_1_aux = 0;
            func_00153268(profiler, 0, &counter_0, &counter_0_aux);
            func_00153268(profiler, 1, &counter_1, &counter_1_aux);
            counters_active = (counter_0 | counter_1) != 0;
        }

        // Only bit 0 of the signed selector survives the final `ands`; the
        // getter arm is skipped entirely when the byte is zero.
        const bool cleanup =
            (cleanup_selector & 1) != 0 && (counters_active || has_work_callback);

        if (cleanup) {
            // 0x001560A8 issues mcr p15,0,r7,c7,c10,4 (DSB sy).  Clang lowers
            // __sync_synchronize() to the ARMv6 DMB form (c7,c10,5); both are
            // full barriers for this single-threaded control flow.
            __sync_synchronize();
            func_002c4244(base + 0x40);
        }

        if (LoadU8(base, 0x30) == 0) {
            const u32 callback = LoadU32(base, 0x28);
            if (callback != 0) {
                reinterpret_cast<FrameCallback>(callback)(LoadU32(base, 0x2c));
            }
        }

        if (LoadU32(base, 0x20) != 0) {
            func_002c3aa8(base + 0x34);
            // The callback word is re-read after the lock call.
            reinterpret_cast<FrameCallback>(LoadU32(base, 0x20))(
                LoadU32(base, 0x24));
            func_002c3a24(base + 0x34);
        }

        if (cleanup) {
            func_002c3628(base + 0x48);
        }

        func_002c3aa8(base + 0x34);
        func_00159ee4();
        func_002c3a24(base + 0x34);

        if (LoadU8(base, 8) != 0) {
            const u64 end_tick = nn::os::GetSystemTick();
            const u64 frame_ticks = measured_ticks + (end_tick - start_tick);
            StoreU32(base, 4, static_cast<u32>(frame_ticks >> 32));
            StoreU32(base, 0, static_cast<u32>(frame_ticks));
        }
    } while (LoadU8(base, 0xd) != 0);
}

// ---------------------------------------------------------------------------
// 0x001FC004 -- choose the three nearest ready script/task entries.
//
// The table base comes from the global slot 0x0044CD88.  The records are
// 76 bytes each and start 0x58 bytes into the table, so record `index` lives
// at table + 0x58 + 76*index (0x002EB0F4 walks the same layout).  Only the
// three nearest records are copied into the result records at
// table + 0x9E4 + 76*slot; every other measured record is marked invalid.
//
// Record fields used here (all observed by this function, meaning beyond the
// observed use is unknown):
//   +0x00 u8   active flag
//   +0x04 u32  state word (must be non-zero)
//   +0x0C 3xf32 position
//   +0x18 u32  payload word 0 (copied to a result record)
//   +0x1C u32  payload word 1 (copied to a result record)
//   +0x3C u8   ready flag
//   +0x40 u32  reset word (cleared to -1 when measured but not selected)
//   +0x44 f32  distance from the view position (written by pass 1)
//   +0x48 u32  marker: 999 while pending, then the selected slot 0..2
// ---------------------------------------------------------------------------
extern "C" f32 engine_func_00287d54(f32 ax, f32 ay, f32 az,
                                    f32 bx, f32 by, f32 bz);  // 0x00287D54

namespace {

constexpr u32 kTaskTableSlot = 0x0044cd88;  // script/task table base slot
constexpr u32 kViewWorkSlot  = 0x00447e88;  // view work slot; +0x1C position
constexpr u32 kViewPosition  = 0x1c;

constexpr s32 kEntryHeader = 0x58;
constexpr s32 kTaskEntryStride = 76;
constexpr s32 kEntryCount  = 32;
constexpr s32 kSelectedCount = 3;

constexpr s32 kResultBase   = 0x9e4;  // table + 0x9E4 + 76*slot
constexpr s32 kResultStride = 76;

constexpr s32 kEntryActive       = 0x00;
constexpr s32 kEntryState        = 0x04;
constexpr s32 kEntryPosition     = 0x0c;
constexpr s32 kEntryPayload0     = 0x18;
constexpr s32 kEntryPayload1     = 0x1c;
constexpr s32 kEntryReady        = 0x3c;
constexpr s32 kEntryResetValue   = 0x40;
constexpr s32 kEntryDistance     = 0x44;
constexpr s32 kEntryMarker       = 0x48;
constexpr s32 kResultVec3        = 0x00;
constexpr s32 kResultPayload0    = 0x0c;
constexpr s32 kResultPayload1    = 0x10;
constexpr s32 kResultValid       = 0x14;

constexpr u32 kPendingMarker = 999;       // literal at 0x001FC19C
constexpr f32 kBestStart     = 90000.0f;  // literal at 0x001FC1A0

}  // namespace

// DECOMP_FUNC(0x001fc004, 416)
extern "C" void script_vm_func_001fc004() {
    // Header gate: the table's u16 kind word at +4 must be 0x65.
    const u8* const table_head = *reinterpret_cast<u8* const*>(kTaskTableSlot);
    if (*reinterpret_cast<const u16*>(table_head + 4) != 0x65) {
        return;
    }

    // Pass 1: measure every ready entry from the view position and arm its
    // marker.  The table pointer is reloaded each iteration because the
    // distance helper is an opaque call.
    for (s32 index = 0; index < kEntryCount; ++index) {
        u8* const table = *reinterpret_cast<u8**>(kTaskTableSlot);
        u8* const entry = table + kEntryHeader + index * kTaskEntryStride;
        // Pass 1 checks only the two flag bytes; the state word is consulted
        // by passes 2 and 3 below.
        if (entry[kEntryActive] == 0) {
            continue;
        }
        if (entry[kEntryReady] == 0) {
            continue;
        }

        const f32 entry_x = *reinterpret_cast<f32*>(entry + kEntryPosition);
        const f32 entry_y = *reinterpret_cast<f32*>(entry + kEntryPosition + 4);
        const f32 entry_z = *reinterpret_cast<f32*>(entry + kEntryPosition + 8);
        const u8* const view = *reinterpret_cast<u8* const*>(kViewWorkSlot);
        const f32 view_x = *reinterpret_cast<const f32*>(view + kViewPosition);
        const f32 view_y = *reinterpret_cast<const f32*>(view + kViewPosition + 4);
        const f32 view_z = *reinterpret_cast<const f32*>(view + kViewPosition + 8);

        *reinterpret_cast<f32*>(entry + kEntryDistance) =
            engine_func_00287d54(view_x, view_y, view_z,
                                 entry_x, entry_y, entry_z);
        *reinterpret_cast<u32*>(entry + kEntryMarker) = kPendingMarker;
    }

    u8* const table = *reinterpret_cast<u8**>(kTaskTableSlot);

    // Pass 2: three times, take the closest still-pending entry, retire it and
    // copy its position and payload into the matching result record.
    for (s32 slot = 0; slot < kSelectedCount; ++slot) {
        f32 best = kBestStart;
        s32 best_index = -1;
        for (s32 index = 0; index < kEntryCount; ++index) {
            u8* const entry = table + kEntryHeader + index * kTaskEntryStride;
            if (entry[kEntryActive] == 0) {
                continue;
            }
            if (*reinterpret_cast<u32*>(entry + kEntryState) == 0) {
                continue;
            }
            if (entry[kEntryReady] == 0) {
                continue;
            }
            if (*reinterpret_cast<u32*>(entry + kEntryMarker) != kPendingMarker) {
                continue;
            }
            const f32 distance = *reinterpret_cast<f32*>(entry + kEntryDistance);
            if (distance < best) {
                best = distance;
                best_index = index;
            }
        }

        // With no pending candidate left, best_index stays -1 and the original
        // addresses table + 0x58 - 76, i.e. the tail of the table header.
        u8* const source = table + kEntryHeader + best_index * kTaskEntryStride;
        u8* const result = table + kResultBase + slot * kResultStride;
        *reinterpret_cast<u32*>(source + kEntryMarker) = static_cast<u32>(slot);
        *reinterpret_cast<u32*>(source + kEntryResetValue) = static_cast<u32>(slot);
        *reinterpret_cast<u32*>(result + kResultVec3) =
            *reinterpret_cast<u32*>(source + kEntryPosition);
        *reinterpret_cast<u32*>(result + kResultVec3 + 4) =
            *reinterpret_cast<u32*>(source + kEntryPosition + 4);
        *reinterpret_cast<u32*>(result + kResultVec3 + 8) =
            *reinterpret_cast<u32*>(source + kEntryPosition + 8);
        *reinterpret_cast<u32*>(result + kResultPayload0) =
            *reinterpret_cast<u32*>(source + kEntryPayload0);
        *reinterpret_cast<u32*>(result + kResultPayload1) =
            *reinterpret_cast<u32*>(source + kEntryPayload1);
        result[kResultValid] = 1;
    }

    // Pass 3: measured entries that were not selected are marked invalid.
    for (s32 index = 0; index < kEntryCount; ++index) {
        u8* const entry = table + kEntryHeader + index * kTaskEntryStride;
        if (entry[kEntryActive] == 0) {
            continue;
        }
        if (*reinterpret_cast<u32*>(entry + kEntryState) == 0) {
            continue;
        }
        if (entry[kEntryReady] == 0) {
            continue;
        }
        if (*reinterpret_cast<u32*>(entry + kEntryMarker) != kPendingMarker) {
            continue;
        }
        if (*reinterpret_cast<u32*>(entry + kEntryResetValue) != 0xffffffffu) {
            *reinterpret_cast<u32*>(entry + kEntryResetValue) = 0xffffffffu;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x0019DE18 -- append the source elements that are not already linked into the
// target list's pointer vector.
//
// r0 (source):  +0x24 `Element**` counted array, +0x28 s32 count
// r1 (target):  +0x0C `Element*` membership-chain head
//               +0x10 `Element*` owner word copied into a fresh link
//               +0x14 void* allocator context (its first word is a vtable)
//               +0x18 `Element**` begin
//               +0x1C `Element**` end
//               +0x20 u32 capacity word (top two bits are tag bits)
//
// Per item (signed index 0..count-1, the count is re-read every iteration):
//   1. skip when the item is the chain head itself or is reachable from it
//      through the +0x0C link (0x002AF604 walks that chain);
//   2. skip when the item's own +0x0C link is non-zero;
//   3. otherwise append the item to the begin/end vector.  A full vector grows
//      through ctx->vtable[2](ctx, bytes, 0x20), moves the old block and
//      releases it through ctx->vtable[3](ctx, old block).  Growth is only
//      possible while the capacity word is tagged 0x40000000 and the allocator
//      context is non-null; every other full case drops the append silently;
//   4. only after a successful append is the item's +0x0C link overwritten
//      with the target's +0x10 owner word.
//
// Every exit path leaves r0 = source->count; callers in the pinned image
// ignore that value, so it is preserved as the register-level contract only.
// ---------------------------------------------------------------------------
namespace {

struct CollectedElement;

struct CollectedElement {
    u8 unknown_00[0x0c];
    CollectedElement* link_0c;  // +0x0C: chain link / "already collected" word
};

struct CollectionSource {
    u8 unknown_00[0x24];
    CollectedElement** items_24;  // +0x24: counted pointer array
    s32 count_28;                 // +0x28: signed element count
};

struct CollectionList {
    u8 unknown_00[0x0c];
    CollectedElement* chain_head_0c;  // +0x0C: membership-chain head
    CollectedElement* owner_10;       // +0x10: word copied into a fresh link
    void* ctx_14;                     // +0x14: allocator context ([0] = vtable)
    CollectedElement** begin_18;      // +0x18
    CollectedElement** end_1c;        // +0x1C
    u32 capacity_20;                  // +0x20: tag bits | element capacity
};

constexpr u32 kCapacityMask  = 0x3fffffffu;  // `bic ...,#0xc0000000`
constexpr u32 kCapacityTags  = 0xc0000000u;  // `and ...,#0xc0000000`
constexpr u32 kGrowableTag   = 0x40000000u;  // tag required by the grow path
constexpr u32 kGrowAlignment = 0x20u;        // `mov r2,#0x20` before vtable[2]

using CollectionAllocateFn = void* (*)(void* ctx, u32 size, u32 align);
using CollectionReleaseFn  = void (*)(void* ctx, void* block);

// The original derives the element count with `sub` plus an arithmetic
// `asr #2`, so mirror that 32-bit arithmetic instead of pointer difference.
s32 CollectionElementCount(CollectedElement** begin, CollectedElement** end) {
    return static_cast<s32>(reinterpret_cast<u32>(end) -
                            reinterpret_cast<u32>(begin)) >> 2;
}

// 0x0019DF80..0x0019DFA0: store at end (when end is non-null), advance end and
// publish the owner word in the new element's link slot.
void AppendCollectedElement(CollectionList* list, CollectedElement* element) {
    if (list->end_1c != nullptr) {
        *list->end_1c = element;
    }
    list->end_1c = list->end_1c + 1;
    element->link_0c = list->owner_10;
}

}  // namespace

// 0x002AF604: returns 1 when `key` is reached by following `node->link_0c`
// before a null link, otherwise 0 (reconstructed in leaf_batch34_b.cpp).
extern "C" s32 engine_func_002af604(void* node, void* key);

// DECOMP_FUNC(0x0019de18, 420)
extern "C" s32 engine_func_0019de18(CollectionSource* source,
                                    CollectionList* list) {
    for (s32 index = 0; index < source->count_28; ++index) {
        CollectedElement* const element = source->items_24[index];

        CollectedElement* const chain_head = list->chain_head_0c;
        if (chain_head != nullptr) {
            if (chain_head == element) {
                continue;
            }
            if (engine_func_002af604(chain_head, element) != 0) {
                continue;
            }
        }

        if (element->link_0c != nullptr) {
            continue;
        }

        // The capacity word is read once here and kept for the tag test, like
        // the original's r2 across the two capacity comparisons.
        const u32 capacity_word = list->capacity_20;
        const u32 capacity = capacity_word & kCapacityMask;
        const s32 used = CollectionElementCount(list->begin_18, list->end_1c);
        // Signed `bgt` in the original; the capacity is a 30-bit value, so the
        // cast is exact and keeps a negative `used` from becoming huge.
        if (static_cast<s32>(capacity) > used) {
            AppendCollectedElement(list, element);
            continue;
        }

        const u32 grown_capacity = capacity != 0 ? capacity * 2 : 1;
        // Dead guard from the original: capacity is a 30-bit value, so the
        // signed `capacity >= capacity * 2` test never skips the grow.
        if (static_cast<s32>(capacity) >= static_cast<s32>(grown_capacity)) {
            AppendCollectedElement(list, element);
            continue;
        }

        void* const ctx = list->ctx_14;
        if (ctx == nullptr || (capacity_word & kCapacityTags) != kGrowableTag) {
            continue;  // append reported as failed: no end advance, no link
        }

        void** const vtable = *reinterpret_cast<void***>(ctx);
        CollectedElement** const new_begin =
            static_cast<CollectedElement**>(reinterpret_cast<CollectionAllocateFn>(
                vtable[2])(ctx, grown_capacity * 4, kGrowAlignment));

        // Begin/end are re-read after the allocation, as the original does with
        // its second `ldm`.
        CollectedElement** const old_begin = list->begin_18;
        CollectedElement** const old_end = list->end_1c;
        u32 copied = 0;
        if (old_begin != old_end) {
            CollectedElement** dst = new_begin;
            for (CollectedElement** src = old_begin; src != old_end; ++src) {
                if (dst != nullptr) {
                    *dst = *src;
                }
                ++dst;
            }
            // Count again from memory: the original recomputes it after the
            // copy loop.
            copied = static_cast<u32>(
                CollectionElementCount(list->begin_18, list->end_1c));
        }

        CollectedElement** const release_block = list->begin_18;
        if (release_block != nullptr) {
            void* const release_ctx = list->ctx_14;
            void** const release_vtable = *reinterpret_cast<void***>(release_ctx);
            reinterpret_cast<CollectionReleaseFn>(
                release_vtable[3])(release_ctx, release_block);
        }

        list->begin_18 = new_begin;
        list->end_1c = reinterpret_cast<CollectedElement**>(
            reinterpret_cast<u32>(new_begin) + copied * 4);
        list->capacity_20 = (list->capacity_20 & kCapacityTags) | grown_capacity;

        AppendCollectedElement(list, element);
    }
    return source->count_28;
}

extern "C" u32 __h18_call_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5b38"); // 0x002b5b38
extern "C" u32 __h18_call_00153468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153468"); // 0x00153468
extern "C" u32 __h18_call_0015354c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015354c"); // 0x0015354c
// DECOMP_FUNC(0x0013a024, 432)
extern "C" u32 __h18_lift_0013a024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013a024");
extern "C" u32 __h18_lift_0013a024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr8(r0, r1);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0x8u), r1);
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr8((r0 + 0x6u), r1);
    _cfg_wr8((r0 + 0xau), r1);
    _cfg_wr8((r0 + 0x1u), r1);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr8((r0 + 0x9u), r1);
    _cfg_wr8((r0 + 0x3u), r1);
    _cfg_wr8((r0 + 0x7u), r1);
    _cfg_wr8((r0 + 0xbu), r1);
    r0 = __h18_call_002b5b38(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x38u);
    r7 = 0x0u;
    r5 = r0;
    r6 = r7;
    r8 = 0x1u;
L_0013a080:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r7)));
    _cfg_wr16((sp + 0x2u), r6);
    r12 = (r1) + ((r1 << 2u));
    _cfg_wr16(sp, r8);
    r0 = (r5) + ((r12 << 2u));
    r4 = r1;
    _cfg_wr16((r0 + 0x2u), r6);
    r3 = _cfg_rd16(sp);
    r2 = sp;
    _cfg_logic_f((r3) & (0x4u), N, Z);
    if (Z) { goto L_0013a0d4; }
    r3 = _cfg_rd16((sp + 0x6u));
    _cfg_wr16((r0 + 0x6u), r3);
    r3 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r0 + 0xcu), r3);
    r3 = _cfg_rd16((sp + 0xeu));
    _cfg_wr16((r0 + 0xeu), r3);
    r3 = _cfg_rd16((sp + 0x10u));
    _cfg_wr16((r0 + 0x10u), r3);
    r3 = _cfg_rd16((sp + 0x12u));
    _cfg_wr16((r0 + 0x12u), r3);
L_0013a0d4:;
    r3 = _cfg_rd16(sp);
    _cfg_logic_f((r3) & (0x2u), N, Z);
    if (!Z) { r3 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32((r0 + 0x8u), r3); }
    r0 = 0x4e6f64u;
    r0 = __h18_call_00153468(r0, r1, r2, r3);
    r1 = r4;
    _cfg_wr16((sp + 0x2u), r6);
    r3 = (r4) + ((r1 << 2u));
    r12 = (r3) + ((r1 << 3u));
    _cfg_wr16(sp, r8);
    r3 = (r5) + ((r12 << 2u));
    r2 = sp;
    _cfg_wr16((r3 + 0x2au), r6);
    r0 = _cfg_rd16(sp);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_0013a180; }
    r0 = _cfg_rd16((sp + 0x6u));
    _cfg_wr16((r3 + 0x2eu), r0);
    r0 = _cfg_rd16((sp + 0x1cu));
    _cfg_wr16((r3 + 0x44u), r0);
    r0 = _cfg_rd16((sp + 0x1eu));
    _cfg_wr16((r3 + 0x46u), r0);
    r0 = _cfg_rd16((sp + 0x20u));
    _cfg_wr16((r3 + 0x48u), r0);
    r0 = _cfg_rd16((sp + 0x22u));
    _cfg_wr16((r3 + 0x4au), r0);
    r0 = _cfg_rd16((sp + 0x24u));
    _cfg_wr16((r3 + 0x4cu), r0);
    r0 = _cfg_rd16((sp + 0x26u));
    _cfg_wr16((r3 + 0x4eu), r0);
    r0 = _cfg_rd16((sp + 0x28u));
    _cfg_wr16((r3 + 0x50u), r0);
    r0 = _cfg_rd16((sp + 0x2au));
    _cfg_wr16((r3 + 0x52u), r0);
    r0 = _cfg_rd16((sp + 0x2cu));
    _cfg_wr16((r3 + 0x54u), r0);
    r0 = _cfg_rd16((sp + 0x2eu));
    _cfg_wr16((r3 + 0x56u), r0);
    r0 = _cfg_rd16((sp + 0x30u));
    _cfg_wr16((r3 + 0x58u), r0);
    r0 = _cfg_rd16((sp + 0x32u));
    _cfg_wr16((r3 + 0x5au), r0);
L_0013a180:;
    r0 = _cfg_rd16(sp);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0013a1b4; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r3 + 0x30u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r3 + 0x34u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r3 + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r3 + 0x3cu), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r3 + 0x40u), r0);
L_0013a1b4:;
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015354c(r0, r1, r2, r3);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0013a080; }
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


// DECOMP_FUNC(0x001208b8, 452)
extern "C" u32 __h18_lift_001208b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001208b8");
extern "C" u32 __h18_lift_001208b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r9 = r2;
    r10 = r1;
    r0 = _cfg_rd32(r0);
    r8 = r6;
    r5 = r6;
    r7 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00120958; }
L_001208e4:;
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    { u32 _a = (r0 + (r5 << 2u)); u32 _wb = (r0 + (r5 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0012094c; }
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    { u32 _a = (r0 + (r5 << 2u)); u32 _wb = (r0 + (r5 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    _cfg_wr32(sp, r0);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_0012e320(r0, r1, r2, r3);
    r6 = (r6) | (r0);
L_0012094c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_001208e4; }
L_00120958:;
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    r7 = _cfg_rd32((r0 + 0xbcu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00120a00; }
L_0012096c:;
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0xc0u); u32 _wb = (r0 + 0xc0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012099c; }
    r0 = (r0) + ((r5 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (!Z) { r0 = (r0) + (r1); }
L_0012099c:;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) & (0x40u);
    r0 = (r0 >> 6u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_001209f4; }
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0xc0u); u32 _wb = (r0 + 0xc0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001209dc; }
    r0 = (r0) + ((r5 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (!Z) { r0 = (r0) + (r1); }
L_001209dc:;
    _cfg_wr32(sp, r0);
    r2 = r9;
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_0012dcc4(r0, r1, r2, r3);
    r6 = (r6) | (r0);
L_001209f4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0012096c; }
L_00120a00:;
    _cfg_logic_f((r6) & (0x2u), N, Z);
    if (!Z) { goto L_00120a74; }
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    r7 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00120a74; }
L_00120a1c:;
    r0 = _cfg_rd32(r4);
    { u32 _a = (r0 + 0xb8u); u32 _wb = (r0 + 0xb8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    { u32 _a = (r0 + (r5 << 2u)); u32 _wb = (r0 + (r5 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = (r0) & (0x8u);
    r0 = (r0 >> 3u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00120a68; }
    r1 = _cfg_rd32(r4);
    r3 = r9;
    r2 = r10;
    r0 = sp;
    r0 = __h18_call_0012de80(r0, r1, r2, r3);
L_00120a68:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_00120a1c; }
L_00120a74:;
    r0 = r6;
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

// DECOMP_FUNC(0x0012becc, 452)
extern "C" u32 __h18_lift_0012becc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012becc");
extern "C" u32 __h18_lift_0012becc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r7 = r2;
    r0 = _cfg_rd32(r3);
    r6 = r1;
    r2 = 0x4u;
    r1 = 0x148u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_0012bf18; }
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r7 = r0;
L_0012bf18:;
    r1 = r5;
    r0 = _cfg_rd32(r7);
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c088; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r9 = 0x1u;
    if (Z) { goto L_0012bf68; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012c088; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012c088; }
L_0012bf68:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012c088; }
    r2 = _cfg_rd32((r4 + 0x18u));
    { u32 _a = (r4 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r10 = 0x1u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012c064; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (((r0 << 1u)) >= 32u ? 0u : ((r6) << (((r0 << 1u)) & 31u))); }
    if (Z) { r6 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_0012c064; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012bfc4; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    r10 = r9;
    if (Z) { goto L_0012bfcc; }
L_0012bfc4:;
    r10 = r8;
    goto L_0012c07c;
L_0012bfcc:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r4) + (0x18u);
    r9 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_0012c02c; }
L_0012c000:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012c000; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r9, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_0012c02c:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c048; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012c048:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_0012c064:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0012c07c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012c088:;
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

// DECOMP_FUNC(0x00156720, 452)
extern "C" u32 __h18_lift_00156720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00156720");
extern "C" u32 __h18_lift_00156720(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r0 = 0x0u;
    { u32 _a = (r1 + 0x84u); u32 _wb = (r1 + 0x84u); r2 = _cfg_rd32(_a); r1 = _wb; }
    r12 = _cfg_rd32((r5 + 0x10u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r2) + (r1); }
    r1 = _cfg_rd32((r4 + 0x8u));
    if (Z) { r7 = r0; }
    r8 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = r8;
    r6 = (r3) + (_cfg_asr32(r12, 31u));
    if (Z) { goto L_0015678c; }
    r12 = _cfg_rd32((r1 + 0x10u));
    r3 = (r3) + (_cfg_asr32(r12, 31u));
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    { u32 _a = (r1 + 0x84u); u32 _wb = (r1 + 0x84u); r3 = _cfg_rd32(_a); r1 = _wb; }
    if (Z) { r2 = 0x1u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (r1); }
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z) { r8 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001567a8; }
L_0015678c:;
    r0 = r6;
    r0 = __h18_call_0015bc74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x2u; }
    if (Z) { r1 = 0x1u; }
    _cfg_wr8((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x44u), r6);
L_001567a8:;
    r9 = 0x4652a0u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001567d8; }
    r1 = (r7) + (0x38u);
    r0 = _cfg_rd32(r9);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r2 = r8;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = (r8) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r9, r0);
L_001567d8:;
    r1 = (r5) + (0x7cu);
    r0 = _cfg_rd32(r9);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = r2;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = (r8) & ~(0x3u);
    r2 = 0x0u;
    r0 = (r0) + (r1);
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    r3 = _cfg_rd32((r7 + 0x40u));
    r0 = (r3) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r7 = _cfg_rd32((r0 + 0x1cu));
    r12 = (r1) + (r0);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = r2;
    if (Z || (N != V)) { goto L_0015685c; }
L_00156828:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r12) + ((r1 << 2u));
    r8 = (r1) + (0x4u);
    r9 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00156850; }
    r8 = _cfg_rd32(r8);
    r1 = _cfg_rd16((r1 + 0x2u));
    r8 = (r8) & (0x1u);
    r2 = (r2) | ((((r1 & 0xFFu) >= 32u) ? 0u : (r8 << (r1 & 31u))));
L_00156850:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00156828; }
L_0015685c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r0) | (r2);
    _cfg_wr32((r4 + 0x14u), r0);
    if (Z) { goto L_001568d8; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = 0x0u;
    r0 = (r3) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r12 = _cfg_rd32((r0 + 0x1cu));
    r3 = (r2) + (r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = r1;
    if (Z || (N != V)) { goto L_001568cc; }
L_00156898:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r3) + ((r2 << 2u));
    r6 = (r2) + (0x4u);
    r7 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001568c0; }
    r6 = _cfg_rd32(r6);
    r2 = _cfg_rd16((r2 + 0x2u));
    r6 = (r6) & (0x1u);
    r1 = (r1) | ((((r2 & 0xFFu) >= 32u) ? 0u : (r6 << (r2 & 31u))));
L_001568c0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00156898; }
L_001568cc:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x2cu), r0);
L_001568d8:;
    _cfg_wr32((r4 + 0x8u), r5);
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

// DECOMP_FUNC(0x001db550, 456)
extern "C" u32 __h18_lift_001db550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db550");
extern "C" u32 __h18_lift_001db550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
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
    r0 = _cfg_asr32(r0, 1u);
    r0 = (0x0u) - (r0);
    r10 = r1;
    r9 = r2;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[20] = s[0];
    s[0] = r0;
    s[16] = s[1];
    s[18] = s[3];
    sp = (sp) - (0x7cu);
    s[21] = s[2];
    s[17] = 0x3f800000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x2cu), r0);
    s[22] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[18]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[23] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[21])); }
    r11 = r0;
    r4 = 0x0u;
    r6 = (r5) - (0x1u);
    if (Z || (N != V)) { goto L_001db650; }
L_001db5b8:;
    s[0] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[20]));
    s[1] = r6;
    s[24] = s[17];
    s[25] = s[17];
    r8 = 0x0u;
    r3 = (sp) + (0x64u);
    r7 = (sp) + (0x70u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = r11;
    _cfg_wr32((sp + 0x64u), s[0]);
    _cfg_wr32((sp + 0x68u), s[16]);
    _cfg_wr32((sp + 0x6cu), s[23]);
    _cfg_wr32((sp + 0x70u), s[0]);
    s[0] = s[19];
    _cfg_wr32((sp + 0x74u), s[16]);
    r1 = r8;
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x78u), s[0]);
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    r3 = r7;
    r2 = r11;
    r1 = r8;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    r2 = (sp) + (0xcu);
    s[5] = s[25];
    s[4] = s[24];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = r9;
    r0 = r10;
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00263254(r0, r1, r2, r3);
    s[22] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[18]));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001db5b8; }
L_001db650:;
    s[0] = _cfg_rd32((sp + 0x2cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[22] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    if (!Z && (N == V)) { s[23] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[20])); }
    if (Z || (N != V)) { goto L_001db708; }
L_001db66c:;
    s[1] = r6;
    s[0] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[21]));
    r0 = (sp) + (0x6cu);
    s[25] = s[17];
    s[24] = s[17];
    r8 = 0x0u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[22];
    _cfg_wr32((sp + 0x64u), s[23]);
    _cfg_wr32((sp + 0x68u), s[16]);
    _cfg_wr32((sp + 0x74u), s[16]);
    r3 = (sp) + (0x64u);
    r7 = (sp) + (0x70u);
    r2 = r11;
    r1 = r8;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[20]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x78u), s[0]);
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    r3 = r7;
    r2 = r11;
    r1 = r8;
    r0 = (sp) + (0x34u);
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    r2 = (sp) + (0x28u);
    s[5] = s[24];
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (sp) + (0x34u);
    s[4] = s[25];
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r1 = r9;
    r0 = r10;
    r0 = __h18_call_00263254(r0, r1, r2, r3);
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[18]));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_001db66c; }
L_001db708:;
    sp = (sp) + (0x7cu);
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
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001e2384, 472)
extern "C" u32 __h18_lift_001e2384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e2384");
extern "C" u32 __h18_lift_001e2384(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r8 = 0x447060u;
    r7 = 0x447e88u;
    r6 = r3;
    r4 = _cfg_rd32(r8);
    if (Z) { goto L_001e23f4; }
    r2 = r1;
    r3 = _cfg_rd32((r4 + 0x40u));
    r1 = r0;
    r0 = r3;
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = (r4) + (0x4c00u);
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x2bcu), s[0]);
    r2 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x2c0u), s[0]);
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x2c4u), s[0]);
    goto L_001e240c;
L_001e23f4:;
    r3 = _cfg_rd32(r7);
    r2 = (r4) + (0x4c00u);
    r2 = (r2) + (0x2bcu);
    r3 = (r3) + (0x1cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
L_001e240c:;
    r2 = r6;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = r5;
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x4u));
    r5 = (r4) + (0x4c00u);
    s[0] = r1;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x2c8u), s[3]);
    r1 = _cfg_rd16s((r0 + 0x6u));
    s[0] = r1;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x2ccu), s[4]);
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r0;
    r0 = (r4) + (0x4c00u);
    r0 = (r0) + (0x2bcu);
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x2d0u), s[5]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = (r4) + (0x4c00u);
    r0 = (r0) + (0x2bcu);
    r1 = (r4) + (0x4c00u);
    s[6] = _cfg_rd32(r0);
    r0 = (r4) + (0x4000u);
    r0 = (r0) + (0xec0u);
    r1 = (r1) + (0x2c8u);
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (r5) + (0x2d4u);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    r1 = 0x0u;
    _cfg_wr32((r5 + 0x2dcu), s[1]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = (r4) + (0x4c00u);
    s[3] = 0x3f800000u;
    r0 = (r0) + (0x2d4u);
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[2]);
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    s[1] = 0x41f00000u;
    r0 = (r4) + (0x4c00u);
    r0 = (r0) + (0x2e4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r4 = (r4) + (0x4c00u);
    _cfg_wr32((r5 + 0x2e0u), s[1]);
    r4 = (r4) + (0x2e8u);
    _cfg_wr32(r0, r1);
    r5 = (r5) + (0x2bcu);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    _cfg_wr32(r4, s[0]);
    r0 = _cfg_rd32(r7);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r2 = (r0) + (0x1cu);
    r0 = (r0) + (0x28u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = 0x5u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = _cfg_rd32(r8);
    r3 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V);
    if (Z) { goto L_001e2548; }
    _cfg_wr32((r0 + 0xd0u), r1);
    _cfg_wr32((r0 + 0xccu), r2);
    _cfg_wr32((r0 + 0xd4u), r1);
L_001e2548:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00123674, 484)
extern "C" u32 __h18_lift_00123674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123674");
extern "C" u32 __h18_lift_00123674(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r1;
    r0 = 0x4655c0u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002bf2b4(r0, r1, r2, r3);
    r7 = r0;
    { u32 _a = (r4 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r5 = (r5) & ~(r1);
    r1 = (r5) & (0x2000u);
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r0 = __h18_call_00137be8(r0, r1, r2, r3); }
    _cfg_logic_f((r5) & (0x80u), N, Z);
    r8 = 0x0u;
    if (Z) { goto L_001236c8; }
    r0 = 0x1c00u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1c00u), N, Z);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00136fcc(r0, r1, r2, r3); }
L_001236c8:;
    _cfg_logic_f((r5) & (0x100u), N, Z);
    r6 = 0x1u;
    if (Z) { goto L_001236e8; }
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_00132fc4(r0, r1, r2, r3); }
L_001236e8:;
    _cfg_logic_f((r5) & (0x200u), N, Z);
    if (Z) { goto L_0012370c; }
    r0 = 0x44e32cu;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_001423cc(r0, r1, r2, r3); }
L_0012370c:;
    r0 = 0x1e7fu;
    _cfg_logic_f((r0) & (r5), N, Z);
    if (Z) { goto L_00123738; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x18u), r6);
    r1 = r5;
    r0 = r4;
    if (Z) { _cfg_wr8((r4 + 0x19u), r6); }
    r0 = __h18_call_00133568(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
    _cfg_wr8((r4 + 0x19u), r8);
L_00123738:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0012374c; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x100000u);
    _cfg_wr32(r4, r0);
L_0012374c:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_00123760; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1800000u);
    _cfg_wr32(r4, r0);
L_00123760:;
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_00123774; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x600000u);
    _cfg_wr32(r4, r0);
L_00123774:;
    _cfg_logic_f((r5) & (0x10u), N, Z);
    if (Z) { goto L_00123788; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x10000u);
    _cfg_wr32(r4, r0);
L_00123788:;
    _cfg_logic_f((r5) & (0x20u), N, Z);
    if (Z) { goto L_0012379c; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x80000u);
    _cfg_wr32(r4, r0);
L_0012379c:;
    _cfg_logic_f((r5) & (0x40u), N, Z);
    if (Z) { goto L_001237b4; }
    r0 = _cfg_rd32(r4);
    r1 = 0x2004038u;
    r0 = (r0) & ~(r1);
    _cfg_wr32(r4, r0);
L_001237b4:;
    _cfg_logic_f((r5) & (0x80u), N, Z);
    if (Z) { goto L_001237c8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1c00u);
    _cfg_wr32(r4, r0);
L_001237c8:;
    _cfg_logic_f((r5) & (0x100u), N, Z);
    if (Z) { goto L_001237dc; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r4, r0);
L_001237dc:;
    _cfg_logic_f((r5) & (0x200u), N, Z);
    if (Z) { goto L_001237f4; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x8000u);
    r0 = (r0) & ~(0xc2u);
    _cfg_wr32(r4, r0);
L_001237f4:;
    _cfg_logic_f((r5) & (0x400u), N, Z);
    if (Z) { goto L_00123808; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x4u);
    _cfg_wr32(r4, r0);
L_00123808:;
    _cfg_logic_f((r5) & (0x800u), N, Z);
    if (Z) { goto L_0012381c; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x100u);
    _cfg_wr32(r4, r0);
L_0012381c:;
    _cfg_logic_f((r5) & (0x1000u), N, Z);
    if (Z) { goto L_00123830; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x200u);
    _cfg_wr32(r4, r0);
L_00123830:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r0) & ~(r5);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = __h18_call_002bf2b4(r0, r1, r2, r3);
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
