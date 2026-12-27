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

extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_002a232c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a232c"); // 0x002a232c
extern "C" u32 __h18_call_002bd448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd448"); // 0x002bd448
extern "C" u32 __h18_call_00360270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360270"); // 0x00360270
extern "C" u32 __h18_call_001564f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001564f0"); // 0x001564f0
extern "C" u32 __h18_call_00159ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00159ee4"); // 0x00159ee4
extern "C" u32 __h18_call_00361444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361444"); // 0x00361444
extern "C" u32 __h18_call_00356aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356aac"); // 0x00356aac


extern "C" u32 __h18_call_0026e910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e910"); // 0x0026e910
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4


extern "C" u32 __h18_call_0023fce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fce0"); // 0x0023fce0
extern "C" u32 __h18_call_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c"); // 0x0029423c
extern "C" u32 __h18_call_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284"); // 0x00295284
extern "C" u32 __h18_call_00295300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295300"); // 0x00295300


extern "C" u32 __h18_call_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd688"); // 0x002bd688
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002d595c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxRenderSystem_func_002d595c"); // 0x002d595c
extern "C" u32 __h18_call_0036ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036ee9c"); // 0x0036ee9c


extern "C" u32 __h18_call_0023cb44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023cb44"); // 0x0023cb44
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_0028a210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a210"); // 0x0028a210
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_003ae858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae858"); // 0x003ae858


extern "C" u32 __h18_call_0011bc90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bc90"); // 0x0011bc90
extern "C" u32 __h18_call_0011c754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011c754"); // 0x0011c754
extern "C" u32 __h18_call_001466bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001466bc"); // 0x001466bc
extern "C" u32 __h18_call_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5fbc"); // 0x002c5fbc
extern "C" u32 __h18_call_00358f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358f34"); // 0x00358f34
extern "C" u32 __h18_call_003591a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003591a8"); // 0x003591a8
extern "C" u32 __h18_call_003591e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003591e4"); // 0x003591e4
extern "C" u32 __h18_call_003df5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5a8"); // 0x003df5a8
extern "C" u32 __h18_call_003df5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5e0"); // 0x003df5e0


extern "C" u32 __h18_call_00241dc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241dc8"); // 0x00241dc8
extern "C" u32 __h18_call_0028ef28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028ef28"); // 0x0028ef28
extern "C" u32 __h18_call_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b668c"); // 0x002b668c


extern "C" u32 __h18_call_001390c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001390c0"); // 0x001390c0
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_00357698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357698"); // 0x00357698
extern "C" u32 __h18_call_0035f3a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f3a8"); // 0x0035f3a8


extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c



extern "C" u32 __h18_call_00239bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239bec"); // 0x00239bec
extern "C" u32 __h18_call_00239f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239f84"); // 0x00239f84
extern "C" u32 __h18_call_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239fac"); // 0x00239fac
extern "C" u32 __h18_call_0023a068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a068"); // 0x0023a068
extern "C" u32 __h18_call_0023a11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a11c"); // 0x0023a11c
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00240420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240420"); // 0x00240420
extern "C" u32 __h18_call_00245be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00245be8"); // 0x00245be8
extern "C" u32 __h18_call_00255108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255108"); // 0x00255108
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90"); // 0x00282a90
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00292310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00292310"); // 0x00292310
extern "C" u32 __h18_call_002956ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetField53C"); // 0x002956ac
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4db0"); // 0x002a4db0
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb54"); // 0x002adb54
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b668c"); // 0x002b668c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b67c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67c0"); // 0x002b67c0
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c57a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57a4"); // 0x002c57a4
extern "C" u32 __h18_call_002c57b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57b4"); // 0x002c57b4
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_00323c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00323c00"); // 0x00323c00
extern "C" u32 __h18_call_00349778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00349778"); // 0x00349778
extern "C" u32 __h18_call_003ae28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ae28c"); // 0x003ae28c
extern "C" u32 __h18_call_003ae340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae340"); // 0x003ae340
extern "C" u32 __h18_call_003aecb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aecb0"); // 0x003aecb0
extern "C" u32 __h18_call_003f5a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5a74"); // 0x003f5a74
extern "C" u32 __h18_call_003f5e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5e40"); // 0x003f5e40
extern "C" u32 __h18_call_003f6368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6368"); // 0x003f6368
extern "C" u32 __h18_call_003f680c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f680c"); // 0x003f680c


extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_003d9fc8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003d9fc8
extern "C" u32 engine_func_003db198(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003db198
extern "C" u32 engine_func_003db420(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003db420
extern "C" u32 engine_func_003dcb50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dcb50
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_002919d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002919d4
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_00291c3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291c3c
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 ui_func_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b85bc
extern "C" u32 ui_func_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1abc
extern "C" u32 ui_func_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1b64
extern "C" u32 ui_func_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1d3c
extern "C" u32 ui_func_003316d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003316d0


extern "C" void AsdGxRenderSystem_func_002d595c();
extern "C" void AsdTexture_func_002bd730();
extern "C" void StatusDown_GetField53C();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void battle_func_00282a90();
extern "C" void battle_func_0028df54();
extern "C" void battle_func_002b087c();
extern "C" void battle_func_002b6e10();
extern "C" void camp_func_0023cb44();
extern "C" void camp_func_00245be8();
extern "C" void camp_func_0028a210();
extern "C" void camp_func_0029ee4c();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002bb490();
extern "C" void camp_func_002c4450();
extern "C" void camp_func_003591a8();
extern "C" void camp_func_003bcbe0();
extern "C" void engine_func_0011bc90();
extern "C" void engine_func_0011c754();
extern "C" void engine_func_001390c0();
extern "C" void engine_func_00239bec();
extern "C" void engine_func_0023fce0();
extern "C" void engine_func_00241dc8();
extern "C" void engine_func_0027e964();
extern "C" void engine_func_0028c880();
extern "C" void engine_func_00292310();
extern "C" void engine_func_0029a2d0();
extern "C" void engine_func_002a232c();
extern "C" void engine_func_002a4db0();
extern "C" void engine_func_002adf14();
extern "C" void engine_func_002b5d0c();
extern "C" void engine_func_002b67c0();
extern "C" void engine_func_002bab5c();
extern "C" void engine_func_002bad80();
extern "C" void engine_func_002bd448(volatile u8* voice);
extern "C" void engine_func_002bd688();
extern "C" void engine_func_002c1f28();
extern "C" void engine_func_002c31d8();
extern "C" void engine_func_002c32f0();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_002c3b48();
extern "C" void engine_func_002c41e8();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c583c();
extern "C" void engine_func_002c5fbc();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_00349778();
extern "C" void engine_func_0036ee9c();
extern "C" void func_001466bc();
extern "C" void func_001564f0();
extern "C" void func_00159ee4();
extern "C" void func_00239fac();
extern "C" void func_0023a068();
extern "C" void func_0023a11c();
extern "C" void func_0023a270();
extern "C" void func_0028ef28();
extern "C" void func_002adb54();
extern "C" void func_002c57a4();
extern "C" void func_002c57b4();
extern "C" void func_00356aac();
extern "C" void func_00357698();
extern "C" void func_00358f34();
extern "C" void func_0035f3a8();
extern "C" void func_00360270();
extern "C" void func_00361444();
extern "C" void func_003ae340();
extern "C" void func_003ae858();
extern "C" void func_003aecb0();
extern "C" void func_003df5a8();
extern "C" void func_003df5e0();
extern "C" void func_003f5a74();
extern "C" void func_003f5e40();
extern "C" void func_003f6368();
extern "C" void func_003f680c();
extern "C" void nn_sdk_func_00239f84();
extern "C" void nn_sdk_func_002c4244();
extern "C" void nn_sdk_func_003591e4();
extern "C" void script_vm_func_0023ec3c();
extern "C" void script_vm_func_00240420();
extern "C" void script_vm_func_00255108();
extern "C" void script_vm_func_00295fac();
extern "C" void script_vm_func_00296020();
extern "C" void script_vm_func_00299064();
extern "C" void script_vm_func_002a7aa0();
extern "C" void script_vm_func_002b5f84();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_002c0ba8();
extern "C" void ui_func_0023ce64();
extern "C" void ui_func_00262b60();
extern "C" void ui_func_0026e910();
extern "C" void ui_func_00282b94();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_0029423c();
extern "C" void ui_func_00295208();
extern "C" void ui_func_00295284();
extern "C" void ui_func_00295300();
extern "C" void ui_func_00297004();
extern "C" void ui_func_002b668c();
extern "C" void ui_func_002bcf58();
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_00323c00();
extern "C" void ui_func_003ae28c();

// DECOMP_FUNC(0x00328d50, 320)
extern "C" u32 __h18_lift_00328d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00328d50");
extern "C" u32 __h18_lift_00328d50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = 0x23u;
    r1 = 0x6u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = 0x433158u;
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x414u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_00328e84; }
L_00328d88:;
    r1 = 0x6u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r5 = (r5) + ((r0 << 2u)); }
    if (!C) { goto L_00328de8; }
    r1 = _cfg_rd32(r8);
    r1 = (r1) + (0x400u);
    r1 = (r1) + (0x14u);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (r0);
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!C || Z) { r5 = r9; }
    if (!C || Z) { goto L_00328de8; }
    r0 = (r4) - (r0);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r3) + ((r0 << 2u));
L_00328de8:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00328e54; }
    r0 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328e10; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00328e54; }
L_00328e10:;
    r0 = _cfg_rd16s((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328e2c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00328e54; }
L_00328e2c:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328e4c; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00328e54; }
L_00328e4c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00328e54:;
    r4 = (r4) + (0x1u);
    r0 = 0x23u;
    r1 = 0x6u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x414u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00328d88; }
L_00328e84:;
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

// DECOMP_FUNC(0x00328ec4, 92)
extern "C" u32 __h18_lift_00328ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00328ec4");
extern "C" u32 __h18_lift_00328ec4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44dc20u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328f10; }
    r1 = 0xcf78u;
    r1 = _cfg_rd32((r1 + r0));
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 5u));
    r0 = (r0) + ((r1 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002956ac(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_00328f10:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003291d8, 128)
extern "C" u32 __h18_lift_003291d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003291d8");
extern "C" u32 __h18_lift_003291d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r7 = r5;
    r6 = 0x1u;
    r8 = 0x4332a0u;
    r9 = 0x2000000u;
L_003291f0:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r4 = (r8) + ((r0 << 2u));
    r0 = _cfg_rd8((r4 + 0x4au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00329244; }
    _cfg_wr32((r0 + 0xcu), r9);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x3cu), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x40u), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x38u), r7);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x48u), r6);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r7);
L_00329244:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V);
    if (!C) { goto L_003291f0; }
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

// DECOMP_FUNC(0x0032930c, 96)
extern "C" u32 __h18_lift_0032930c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032930c");
extern "C" u32 __h18_lift_0032930c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x84u);
    r1 = 0x4d8c20u;
    r2 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r4 = 0x4d8b40u;
    r5 = (sp) + (0x40u);
    r0 = (r4) + (0xe0u);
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
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00323c00(r0, r1, r2, r3);
    lr = (sp) + (0x40u);
    r4 = (r4) + (0xe0u);
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = (r0) | (0x800000u); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032b070, 68)
extern "C" u32 ui_func_0032b070(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dc88u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
    u32 t2 = ui_func_002c1d3c(t1, 0x0u, a2, a3);
    u32 t3 = ui_func_003316d0(t0, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
    u32 t5 = ui_func_002c1b64(t4, 0u, 0u, 0u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
    u32 t7 = ui_func_002c1abc(t6, 0u, 0u, 0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0032b5a0, 88)
extern "C" u32 script_vm_func_0032b5a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b85bc(0x3u, a1, a2, a3);
    u32 t1 = script_vm_func_00291c3c(t0, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00291be8(t1, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00291a5c(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    if (t4 == 0x0u) return t4;
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = battle_func_002c45b8(t5, 0x0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t8 = (t7 + 0x40u);
    u32 t9 = script_vm_func_002919d4(t8, 0u, 0u, 0u);
    u32 t10 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t11 = engine_func_002c4360(t10, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44cdf0u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0032c94c, 444)
extern "C" u32 __h18_lift_0032c94c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032c94c");
extern "C" u32 __h18_lift_0032c94c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = r0;
    r6 = r1;
    r9 = r4;
    r8 = r4;
    r7 = r4;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032caf8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032caf8; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032c99c; }
    r1 = 0x0u;
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_00292310(r0, r1, r2, r3);
L_0032c99c:;
    r2 = 0x44e098u;
    r3 = 0x4c53c4u;
    r1 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r3) + (0x0u); }
    if (Z) { goto L_0032c9c4; }
    r0 = 0x4c53c4u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r4 = (r3) + (0x20u); }
    if (Z) { goto L_0032c9c8; }
L_0032c9c4:;
    r0 = (r3) + (0x20u);
L_0032c9c8:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0032ca44; }
    _cfg_logic_f((r1) & (0x3cu), N, Z);
    if (!Z) { goto L_0032ca44; }
    r3 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { goto L_0032ca44; }
    _cfg_logic_f((r1) & (0x70u), N, Z);
    r3 = 0x2du;
    if (Z) { goto L_0032ca0c; }
    r1 = (r1) | (0x800u);
    r8 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r3);
L_0032ca04:;
    _cfg_wr32((r4 + 0x1cu), r1);
    goto L_0032ca44;
L_0032ca0c:;
    _cfg_logic_f((r1) & (0x800u), N, Z);
    if (Z) { goto L_0032ca34; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    goto L_0032ca04;
L_0032ca34:;
    r1 = (r1) | (0x8u);
    _cfg_wr32((r4 + 0x1cu), r1);
    r8 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r3);
L_0032ca44:;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r3 = (r1) | (r9); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_0032ca68; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { goto L_0032caac; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0032ca94; }
    goto L_0032caf8;
L_0032ca68:;
    r1 = (r1) | (0x5u);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x4u), r6);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x800u); }
    _cfg_wr32((r2 + 0x4u), r3);
    r7 = 0x1u;
    if (!Z) { _cfg_wr32((r0 + 0x1cu), r1); }
    goto L_0032caf8;
L_0032ca94:;
    _cfg_wr32((r4 + 0x10u), r5);
    r4 = (r4 + 0x10u);
    r0 = (r0) | (0x100u);
    _cfg_wr32((r4 + 0x8u), r6);
    r4 = (r4 + 0x8u);
    r7 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_0032caf8;
L_0032caac:;
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_0032caf8; }
    r3 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r3) & (0x238u), N, Z);
    if (Z) { goto L_0032cad8; }
    _cfg_wr32((r0 + 0x10u), r5);
    r0 = (r0 + 0x10u);
    r1 = (r1) | (0x100u);
    _cfg_wr32((r0 + 0x8u), r6);
    r0 = (r0 + 0x8u);
    r7 = 0x1u;
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_0032caf8;
L_0032cad8:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032caf8; }
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r2 + 0x4u), r0);
L_0032caf8:;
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

// DECOMP_FUNC(0x0032ff4c, 92)
extern "C" u32 __h18_lift_0032ff4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032ff4c");
extern "C" u32 __h18_lift_0032ff4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4c5830u;
L_0032ff58:;
    r0 = (r5) & (0xffu);
    r4 = _cfg_rd32((r6 + (r0 << 4u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032ff7c; }
L_0032ff68:;
    r0 = r4;
    r0 = __h18_call_0028ef28(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032ff68; }
L_0032ff7c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0032ff58; }
    r4 = 0x0u;
L_0032ff8c:;
    r0 = (r4) & (0xffu);
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0032ff8c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032ffa8, 124)
extern "C" u32 __h18_lift_0032ffa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0032ffa8");
extern "C" u32 __h18_lift_0032ffa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x44e1b8u;
    r0 = _cfg_rd8(r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00330018; }
    r0 = 0x4c5830u;
    r1 = 0x0u;
    r2 = 0x1u;
    r12 = (r0) + (0x8u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r0) + (0x18u);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r0) + (0x28u);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (r0) + (0x38u);
    _cfg_wr32((r0 + 0x30u), r1);
    _cfg_wr32((r0 + 0x34u), r1);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x40u), r1);
    _cfg_wr32((r0 + 0x44u), r1);
    r0 = (r0 + 0x44u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8(r3, r1);
L_00330018:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00330024, 68)
extern "C" u32 engine_func_00330024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dc88u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x530u)));
    u32 t2 = script_vm_func_002a755c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x52cu)));
    u32 t4 = engine_func_002c4360(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x528u)));
    u32 t6 = engine_func_002c4360(t5, 0u, 0u, 0u);
    u32 t7 = script_vm_func_002a497c(0xdu, 0u, 0u, 0u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dc88u));
    u32 t9 = engine_func_002c4360(t8, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43dc88u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003338fc, 20)
extern "C" void engine_func_003338fc() {
    *reinterpret_cast<u8*>(0x446fd0u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x00333be8, 132)
extern "C" u32 __h18_lift_00333be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00333be8");
extern "C" u32 __h18_lift_00333be8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x390u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00333c38; }
    r2 = _cfg_rd32((r1 + 0x38cu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00333c38; }
L_00333c14:;
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00333c28; }
    r0 = (r0) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333c28:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r0 = (r0) + (0x54u);
    if (C && !Z) { goto L_00333c14; }
L_00333c38:;
    r1 = 0x1u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r0 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00335414, 492)
extern "C" u32 __h18_lift_00335414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00335414");
extern "C" u32 __h18_lift_00335414(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r1 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
    r0 = _cfg_rd32((r0 + 0x8u));
    s[1] = s[17];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r4 = 0x0u;
L_00335444:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r0 << 4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335470; }
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
L_00335470:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00335444; }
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    r1 = _cfg_rd32((r0 + 0x8u));
    r8 = 0x40000092u;
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003354b0; }
    r2 = _cfg_rd32(r1);
    r2 = (r8) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = 0x0u; }
L_003354b0:;
    r7 = 0x0u;
    r2 = _cfg_rd32((r1 + 0xe0u));
    r1 = (r1 + 0xe0u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
L_003354c8:;
    r2 = (r5) + ((r5 << 2u));
    r2 = (r0) + ((r2 << 4u));
    r2 = (r2) + (0x10u);
    r3 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003355e8; }
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003355e8; }
    r2 = _cfg_rd32((r3 + 0x8u));
    r2 = _cfg_rd32((r2 + 0x2cu));
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033550c; }
    r3 = _cfg_rd32(r2);
    r3 = (r8) & ~(r3); _cfg_logic_f(r3, N, Z);
    if (!Z) { r2 = 0x0u; }
L_0033550c:;
    r3 = _cfg_rd32((r2 + 0xe0u));
    r2 = (r2 + 0xe0u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r3) + (r2); }
    r2 = _cfg_rd32((r1 + 0x18u));
    if (Z) { r12 = r7; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (!C || Z) { goto L_003355e8; }
L_0033552c:;
    r6 = _cfg_rd32((r1 + 0x1cu));
    r3 = (r1) + (0x1cu);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r6); }
    if (Z) { r3 = r7; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033555c; }
    r3 = (r3) + ((r2 << 4u));
    r4 = _cfg_rd32((r3 + 0x28u));
    r3 = (r3 + 0x28u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r3 = r7; }
    if (!Z) { r3 = (r3) + (r4); }
L_0033555c:;
    r3 = _cfg_rd32((r3 + 0x4u));
    _cfg_logic_f((r3) & (0x200u), N, Z);
    if (!Z) { goto L_003355d8; }
    r9 = _cfg_rd32((r12 + 0x1cu));
    r4 = (r12) + (0x1cu);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) + (r9); }
    if (Z) { r4 = r7; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335598; }
    r4 = (r4) + ((r2 << 4u));
    r9 = _cfg_rd32((r4 + 0x28u));
    r4 = (r4 + 0x28u);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r4 = r7; }
    if (!Z) { r4 = (r4) + (r9); }
L_00335598:;
    r4 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r4) & (0x200u), N, Z);
    if (Z) { goto L_003355d8; }
    r4 = (r3) | (0x240u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r3 = (r1) + (0x1cu);
    if (!Z) { r3 = (r3) + (r6); }
    if (Z) { r3 = r7; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003355d4; }
    r3 = (r3) + ((r2 << 4u));
    r6 = _cfg_rd32((r3 + 0x28u));
    r3 = (r3 + 0x28u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r3 = r7; }
    if (!Z) { r3 = (r3) + (r6); }
L_003355d4:;
    _cfg_wr32((r3 + 0x4u), r4);
L_003355d8:;
    r3 = _cfg_rd32((r1 + 0x18u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_0033552c; }
L_003355e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003354c8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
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

// DECOMP_FUNC(0x00335600, 212)
extern "C" u32 __h18_lift_00335600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00335600");
extern "C" u32 __h18_lift_00335600(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033562c; }
    r1 = _cfg_rd32(r0);
    r2 = 0x40000092u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = 0x0u; }
L_0033562c:;
    r3 = 0x0u;
    { u32 _a = (r0 + 0xe0u); u32 _wb = (r0 + 0xe0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r3; }
    r1 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!C || Z) { goto L_003356c8; }
L_00335650:;
    r12 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r12); }
    if (Z) { r2 = r3; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335680; }
    r4 = (r2) + ((r1 << 4u));
    { u32 _a = (r4 + 0x28u); u32 _wb = (r4 + 0x28u); r2 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = r3; }
    if (!Z) { r2 = (r2) + (r4); }
L_00335680:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x4u));
    r4 = (r2) & ~(0x240u);
    r2 = (r0) + (0x1cu);
    if (!Z) { r2 = (r2) + (r12); }
    if (Z) { r2 = r3; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003356b4; }
    r2 = (r2) + ((r1 << 4u));
    { u32 _a = (r2 + 0x28u); u32 _wb = (r2 + 0x28u); r12 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r2 = r3; }
    if (!Z) { r2 = (r2) + (r12); }
L_003356b4:;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r2 + 0x4u), r4);
    r2 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_00335650; }
L_003356c8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003356d4, 120)
extern "C" u32 __h18_lift_003356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003356d4");
extern "C" u32 __h18_lift_003356d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = 0x420338u;
    r7 = r4;
    _cfg_wr32(r6, r0);
L_003356ec:;
    r1 = (r4) + ((r4 << 2u));
    r0 = (r6) + ((r1 << 4u));
    r5 = (r0) + (0x10u);
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033570c; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r7);
L_0033570c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335720; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r7);
L_00335720:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003356ec; }
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00335740; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x8u), r7);
L_00335740:;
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

// DECOMP_FUNC(0x00336974, 132)
extern "C" u32 __h18_lift_00336974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00336974");
extern "C" u32 __h18_lift_00336974(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r4 = (r5) + (0x4000u);
    r0 = _cfg_rd32(r0);
    r4 = (r4) + (0x4a0u);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_003369b8; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { goto L_003369b8; }
    r0 = r5;
    r0 = __h18_call_00255108(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r1 = (r1) | (0x1000000u);
    _cfg_wr32(r4, r1);
L_003369b8:;
    r0 = 0x1fc8u;
    r1 = _cfg_rd32(r4);
    r2 = 0x1004u;
    r0 = _cfg_rd16s((r0 + r5));
    _cfg_logic_f((r1) & (r2), N, Z);
    if (!Z) { goto L_003369ec; }
    r1 = (r5) + (0x4900u);
    r2 = _cfg_rd16((r1 + 0x6cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r1 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_003369ec; }
L_003369ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00338294, 152)
extern "C" u32 __h18_lift_00338294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00338294");
extern "C" u32 __h18_lift_00338294(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x439ca8u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (r0) + (0x4900u);
    r2 = _cfg_rd16s((r4 + 0x68u));
    r12 = _cfg_rd16((r4 + 0x6au));
    r0 = _cfg_rd32(r3);
    r3 = (r12) - (r2);
    r5 = (r0) + (0x2100u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) + (r3); }
    r12 = _cfg_rd16s((r5 + 0x94u));
    r5 = _cfg_rd16s((r5 + 0x96u));
    if (!Z && (N == V)) { r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2))); }
    r2 = (r2) - (r12);
    r12 = (r3) - (r5);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003382f0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00338314; }
    goto L_00338308;
L_003382f0:;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r0 = __h18_call_003ae340(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00338314;
L_00338308:;
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r0 = __h18_call_003aecb0(r0, r1, r2, r3);
L_00338314:;
    r0 = _cfg_rd16((r4 + 0x68u));
    r1 = _cfg_rd16((r4 + 0x6au));
    _cfg_wr16((r4 + 0x6cu), r0);
    _cfg_wr16((r4 + 0x6eu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00338424, 136)
extern "C" u32 __h18_lift_00338424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00338424");
extern "C" u32 __h18_lift_00338424(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0033842c:;
    r12 = 0x48bcu;
    r3 = (r0) + ((r2 << 2u));
    r4 = _cfg_rd32((r12 + r3));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { goto L_00338488; }
    r3 = (r3) + (0x4000u);
    r3 = (r3) + (0x8c0u);
    r12 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_00338488; }
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0033842c; }
    r2 = 0x0u;
L_00338464:;
    r3 = (r0) + ((r2 << 2u));
    r3 = (r3) + (0x4800u);
    r3 = (r3) + (0xbcu);
    r3 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338490; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00338464; }
L_00338488:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_00338490:;
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0xbcu);
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033851c, 48)
extern "C" u32 script_vm_func_0033851c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x4u)));
    u32 t3 = (t2 == 0x5u) ? (0x0u) : (t2);
    u32 t4 = (t2 != 0x5u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x003387b8, 384)
extern "C" u32 __h18_lift_003387b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003387b8");
extern "C" u32 __h18_lift_003387b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00338910; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r5));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_00338910; }
    r0 = 0x416u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00338910; }
    r0 = 0x1fc6u;
    r0 = _cfg_rd16s((r0 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00338910; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338914; }
    r1 = 0x1fc0u;
    r0 = 0x4u;
    r2 = _cfg_rd32((r1 + r5));
L_00338814:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 6u));
    r4 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32(r4);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00338860; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00338860; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_00338860; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338910; }
    r0 = _cfg_rd16((r4 + 0xceu));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r0 + 0x16u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00338870; }
    goto L_00338910;
L_00338860:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00338814; }
    goto L_00338910;
L_00338870:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x10000000u), N, Z); }
    if (!Z) { goto L_00338910; }
    r2 = _cfg_rd32(r4);
    r1 = (r4) + (0x100u);
    r2 = (r2) | (0x10000000u);
    _cfg_wr32(r4, r2);
    r0 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_00338910; }
    r5 = (r5) + (0x4400u);
    r5 = (r5) + (0xa8u);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    if (!Z) { goto L_00338918; }
    r0 = _cfg_rd16((r1 + 0xb4u));
    r2 = 0x64u;
    r1 = _cfg_rd16s((r1 + 0xb6u));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r2))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    /* nop */
    if (N == V) { goto L_00338910; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    r2 = _cfg_rd8((r6 + 0x2u));
    r1 = 0x5u;
    r0 = (r0) + (r2);
    r5 = (r1) + ((r0 >> 1u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    if (N != V) { goto L_003388fc; }
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r5 = 0xau; }
L_003388fc:;
    r0 = 0x63u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop */
    if (Z || (N != V)) { goto L_00338918; }
L_00338910:;
    r0 = 0x0u;
L_00338914:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00338918:;
    r1 = _cfg_rd32(r4);
    r0 = 0x1u;
    r1 = (r1) | (0x100000u);
    _cfg_wr32(r4, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00338938, 80)
extern "C" u32 __h18_lift_00338938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338938");
extern "C" u32 __h18_lift_00338938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338968; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_00338980; }
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (!Z) { goto L_00338980; }
L_00338968:;
    r4 = (r4) + (0x4000u);
    r4 = (r4) + (0x9e0u);
    r0 = 0x2u;
    r1 = _cfg_rd32(r4);
    r0 = __h18_call_00245be8(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
L_00338980:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00338e6c, 196)
extern "C" u32 __h18_lift_00338e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338e6c");
extern "C" u32 __h18_lift_00338e6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xb4u);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00338f24; }
    r0 = 0x44b7u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00338f24; }
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00338ebc; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x1000u), N, Z); }
    if (!Z) { goto L_00338f24; }
L_00338ebc:;
    /* nop */
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00338f24; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (N == V) { goto L_00338f24; }
    r5 = (r4) + (0x4000u);
    r5 = (r5) + (0x4a0u);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8000000u), N, Z); }
    if (!Z) { goto L_00338f24; }
    r4 = (r4) + (0x4000u);
    r4 = (r4) + (0x9e0u);
    r0 = 0x0u;
    r1 = _cfg_rd32(r4);
    r0 = __h18_call_00245be8(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r5);
    r1 = (r1) | (0x8000000u);
    _cfg_wr32(r5, r1);
L_00338f24:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003391e4, 300)
extern "C" u32 __h18_lift_003391e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003391e4");
extern "C" u32 __h18_lift_003391e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x2c00u);
    r4 = (r4) + (0x338u);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033920c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
L_0033920c:;
    r7 = 0x0u;
L_00339210:;
    r4 = 0x0u;
    r0 = (r6) + ((r7 << 2u));
    r5 = (r0) + (0x2000u);
L_0033921c:;
    r3 = _cfg_rd32((r5 + 0x134u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00339280; }
    r0 = (r4) + ((r4 << 3u));
    r0 = (r6) + ((r0 << 3u));
    r0 = (r0) + (0x3580u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0))); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { goto L_00339280; }
L_0033924c:;
    r2 = (r6) + ((r0 << 1u));
    r2 = (r2) + (0x2100u);
    r12 = _cfg_rd16s((r2 + 0xdcu));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16s((r2 + 0xdeu)); }
    if (!Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_00339280; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0033924c; }
    r0 = r3;
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x134u), r8);
L_00339280:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033921c; }
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00339210; }
    r0 = (r6) + (0x3400u);
    r1 = 0xe10u;
    r0 = (r0) + (0x17cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r7 = 0x488cu;
    r4 = 0xa998u;
    r2 = (r6) + (0x1c00u);
    r0 = 0x0u;
    r1 = 0x2au;
    r2 = (r2) + (0x298u);
    r3 = (r6) + (0x1fc0u);
L_003392c4:;
    r5 = (r0) + ((r0 << 2u));
    r12 = _cfg_rd32(r2);
    r5 = (r5) + ((r0 << 6u));
    r6 = (r0) + ((r0 << 4u));
    r9 = (r7) + ((r5 << 2u));
    r5 = 0x0u;
    _cfg_wr32((r12 + r9), r8);
    r9 = (r6) + ((r0 << 6u));
    r6 = _cfg_rd32(r3);
    r9 = (r4) + ((r9 << 3u));
    r12 = r5;
    r6 = (r6) + (r9);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_003392c4; }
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

// DECOMP_FUNC(0x0033a014, 88)
extern "C" u32 __h18_lift_0033a014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a014");
extern "C" u32 __h18_lift_0033a014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4342c8u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a064; }
    r2 = (r2) + (0xcu);
    r3 = (r0) + (0x1c00u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r3) + (0x2a4u);
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xeb0u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = (r0) + (0x1c00u);
    r3 = _cfg_rd32(r1);
    r0 = (r0) + (0x2bcu);
    r3 = (r3) + (0x18u);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x24u));
    _cfg_wr32(r0, r1);
L_0033a064:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a06c, 88)
extern "C" u32 __h18_lift_0033a06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a06c");
extern "C" u32 __h18_lift_0033a06c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4342c8u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a0bc; }
    r3 = (r0) + (0x1c00u);
    r3 = (r3) + (0x2a4u);
    r2 = (r2) + (0xcu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xeb0u);
    r3 = _cfg_rd32(r1);
    r0 = (r0) + (0x1c00u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r2 = (r3) + (0x18u);
    r0 = (r0) + (0x2bcu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x24u), r0);
L_0033a0bc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a0c4, 92)
extern "C" u32 engine_func_0033a0c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x594u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t4 = engine_func_003db420(t3, t2, 0u, 0u);
    if (t4 == 0x0u) return t4;
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t6 = engine_func_003db198(t5, 0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t8 = engine_func_003d9fc8(t7, 0u, 0u, 0u);
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x594u)));
    u32 t10 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t11 = engine_func_003dcb50(t10, t9, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0033a120, 76)
extern "C" u32 __h18_lift_0033a120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033a120");
extern "C" u32 __h18_lift_0033a120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x100u);
    r4 = r0;
    r1 = 0x400a98u;
    r2 = 0x100u;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_00240420(r0, r1, r2, r3);
    r1 = 0x1c0u;
    r0 = sp;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    r1 = 0x4398u;
    _cfg_wr32((r1 + r4), r0);
    sp = (sp) + (0x100u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a4f8, 156)
extern "C" u32 __h18_lift_0033a4f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a4f8");
extern "C" u32 __h18_lift_0033a4f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1fc0u);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r3 = 0xd4u;
    r2 = _cfg_rd32(r0);
    r5 = 0x6eu;
    r0 = _cfg_rd16s((r2 + 0xd4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16s((r2 + 0x6eu)); }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r4 = 0x35cu; }
    if (Z) { goto L_0033a570; }
L_0033a524:;
    r12 = (r0) + ((r0 << 4u));
    r12 = (r12) + ((r0 << 6u));
    r6 = (r3) + ((r12 << 3u));
    r6 = _cfg_rd16s((r2 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0033a54c; }
    r1 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 6u));
    r0 = (r5) + ((r0 << 3u));
    goto L_0033a56c;
L_0033a54c:;
    r12 = (r4) + ((r12 << 3u));
    r12 = _cfg_rd16s((r2 + r12));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0033a578; }
    r1 = 0x2f6u;
    r3 = (r0) + ((r0 << 4u));
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
L_0033a56c:;
    r0 = _cfg_rd16s((r2 + r0));
L_0033a570:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0033a578:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0033a524; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (~(0x0u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033ae8c, 416)
extern "C" u32 __h18_lift_0033ae8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033ae8c");
extern "C" u32 __h18_lift_0033ae8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r8 = (r0) + (0x4000u);
    r7 = r0;
    r0 = _cfg_rd32((r8 + 0x38cu));
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033b020; }
L_0033aeac:;
    r0 = 0x1fe8u;
    r6 = (r7) + ((r5 << 3u));
    r2 = _cfg_rd32((r0 + r6));
    r0 = 0x0u;
L_0033aebc:;
    r1 = (r7) + ((r0 << 2u));
    r1 = (r1) + (0x2000u);
    r1 = _cfg_rd32((r1 + 0x134u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033aeec; }
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0033aeec; }
    r0 = (r7) + ((r0 << 2u));
    r0 = (r0) + (0x2000u);
    r4 = _cfg_rd32((r0 + 0x134u));
    goto L_0033aefc;
L_0033aeec:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0033aebc; }
    r4 = 0x0u;
L_0033aefc:;
    r6 = (r6) + (0x1c00u);
    r6 = (r6) + (0x3e4u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0033af3c; }
    r0 = r4;
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_0033af3c; }
    r0 = _cfg_rd32(r6);
    r1 = 0x7u;
    r0 = (r0) | (0x1u);
    _cfg_wr32(r6, r0);
    r0 = r4;
    r0 = __h18_call_0029423c(r0, r1, r2, r3);
L_0033af3c:;
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_0033b010; }
    r0 = r4;
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_0033b010; }
    r0 = r4;
    r0 = __h18_call_0023fce0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = (r5) + ((r5 << 3u));
    r0 = (r0) | (0x2u);
    _cfg_wr32(r6, r0);
    r1 = (r7) + ((r1 << 3u));
    r2 = _cfg_rd32((r4 + 0x4u));
    r0 = (r1) + (0x3400u);
    r0 = (r0) + (0x17cu);
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x14u), r1);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r0 + 0x2cu), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x34u), r1);
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r0 + 0x38u), r1);
    r1 = _cfg_rd8((r4 + 0x3cu));
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = _cfg_rd8((r4 + 0x3du));
    _cfg_wr8((r0 + 0x3du), r1);
    r1 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((r0 + 0x40u), r1);
    r1 = _cfg_rd32((r4 + 0x44u));
    _cfg_wr32((r0 + 0x44u), r1);
L_0033b010:;
    r0 = _cfg_rd32((r8 + 0x38cu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033aeac; }
L_0033b020:;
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
    return r0;
}

// DECOMP_FUNC(0x0033b2e0, 84)
extern "C" u32 __h18_lift_0033b2e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b2e0");
extern "C" u32 __h18_lift_0033b2e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439ca8u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ae28c(r0, r1, r2, r3);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r2 = 0x6u;
    r3 = 0x0u;
    r12 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = r0;
    r2 = r3;
    r0 = r3;
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b5f8, 232)
extern "C" u32 __h18_lift_0033b5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b5f8");
extern "C" u32 __h18_lift_0033b5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4u;
    r5 = 0x1c6u;
    r12 = (r0) + (0x1fc0u);
    r2 = (r0) + (0x2000u);
L_0033b60c:;
    r3 = _cfg_rd32((r2 + 0x314u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033b6d0; }
    r3 = (r3) - (0x1u);
    _cfg_wr32((r2 + 0x314u), r3);
    r6 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r6 = _cfg_rd32((r2 + 0x310u));
    if (Z) { goto L_0033b640; }
    r3 = _cfg_rd32((r6 + (r3 << 4u)));
    (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0033b60c; }
    goto L_0033b670;
L_0033b640:;
    r7 = _cfg_rd32((r6 + (r3 << 4u)));
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0033b670; }
    r3 = (r4) + ((r3 << 4u));
    r7 = _cfg_rd32(r12);
    r3 = _cfg_rd32((r6 + r3));
    r6 = (r3) + ((r3 << 4u));
    r3 = (r6) + ((r3 << 6u));
    r3 = (r5) + ((r3 << 3u));
    r3 = _cfg_rd16((r7 + r3));
    _cfg_logic_f((r3) & (0x1c0u), N, Z);
    if (!Z) { goto L_0033b60c; }
L_0033b670:;
    r5 = _cfg_rd32((r2 + 0x314u));
    r12 = _cfg_rd32((r2 + 0x310u));
    r3 = 0x8u;
    r0 = 0xcu;
    r12 = _cfg_rd32((r12 + (r5 << 4u)));
    _cfg_wr32(r1, r12);
    r5 = _cfg_rd32((r2 + 0x314u));
    r12 = _cfg_rd32((r2 + 0x310u));
    r4 = (r4) + ((r5 << 4u));
    r12 = _cfg_rd32((r12 + r4));
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = (r2) + (0x310u);
    r2 = (r2) + (0x310u);
    { u32 _b = r12;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + ((r12 << 4u));
    r3 = _cfg_rd32((r4 + r3));
    _cfg_wr32((r1 + 0x8u), r3);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + ((r3 << 4u));
    r0 = _cfg_rd32((r2 + r0));
    _cfg_wr32((r1 + 0xcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return r0;
L_0033b6d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b84c, 84)
extern "C" u32 __h18_lift_0033b84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b84c");
extern "C" u32 __h18_lift_0033b84c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3cu);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033b874; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_0033b874:;
    r0 = 0x420bf4u;
    r5 = (r4) - (0x3cu);
    _cfg_wr32((r4 - 0x34u), r0);
    r4 = (r4 - 0x34u);
    r0 = r4;
    r0 = __h18_call_0035f3a8(r0, r1, r2, r3);
    r0 = (r4) + (0x4u);
    /* nop/hint */
    r0 = __h18_call_00357698(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033c7f0, 92)
extern "C" u32 __h18_lift_0033c7f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c7f0");
extern "C" u32 __h18_lift_0033c7f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x43u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    if (C) { goto L_0033c820; }
    r1 = 0x49382cu;
    r1 = (r1) + ((r0 << 4u));
    r0 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0033c824; }
    r0 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c828; }
L_0033c820:;
    r0 = 0x0u;
L_0033c824:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0033c828:;
    _cfg_wr32(sp, r1);
    r3 = 0x19f990u;
    r0 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    r2 = 0x0u;
    r0 = __h18_call_002b67c0(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
// DECOMP_FUNC(0x0033c84c, 188)
extern "C" u32 __h18_lift_0033c84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c84c");
extern "C" u32 __h18_lift_0033c84c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r6 = sp;
    r2 = 0x0u;
    r5 = r6;
    r0 = 0x1u;
    r1 = 0x21u;
    _cfg_wr8(sp, r2);
L_0033c86c:;
    r2 = (r0) + (0x1u);
    _cfg_wr8((r5 + 0x1u), r0);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x2u);
    _cfg_wr8((r5 + 0x2u), r2);
    r5 = (r5 + 0x2u);
    if (!Z) { goto L_0033c86c; }
    r4 = 0x0u;
L_0033c888:;
    r1 = 0x42u;
    r0 = (r4) + (0x1u);
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r2 = _cfg_rd8((r6 + r0));
    r1 = _cfg_rd8((r6 + r4));
    _cfg_wr8((r6 + r4), r2);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x21u, N, Z, C, V);
    _cfg_wr8((r6 + r0), r1);
    if (N != V) { goto L_0033c888; }
    r7 = 0x49382cu;
    r4 = 0x0u;
L_0033c8b8:;
    r0 = _cfg_rd8((r6 + r4));
    r5 = (r7) + ((r0 << 4u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033c8ec; }
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033c8ec; }
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = (r5) + (0x8u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
L_0033c8ec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x43u, N, Z, C, V);
    if (N != V) { goto L_0033c8b8; }
    sp = (sp) + (0x44u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0033fa54, 80)
extern "C" u32 __h18_lift_0033fa54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033fa54");
extern "C" u32 __h18_lift_0033fa54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r1 = 0x888u;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r4 = 0x15eu;
L_0033fa68:;
    /* nop */
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r4 << 2u));
    r0 = _cfg_add_f(r0, 0x200u, N, Z, C, V);
    if (Z) { goto L_0033fa88; }
    r1 = _cfg_rd8(r0);
    r1 = (r1) | (0x20u);
    _cfg_wr8(r0, r1);
L_0033fa88:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x190u, N, Z, C, V);
    if (!C) { goto L_0033fa68; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033fd64, 292)
extern "C" u32 __h18_lift_0033fd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fd64");
extern "C" u32 __h18_lift_0033fd64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fe7c; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0033fe00; }
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fe7c; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0033fe7c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = (r0) + (0x9000u);
    r6 = r0;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fe7c; }
L_0033fdbc:;
    r0 = (r6) + (r4);
    r5 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r5 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033fdec; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033fdec; }
    r0 = _cfg_rd8s((r5 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0033fe64; }
L_0033fdec:;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033fdbc; }
    goto L_0033fe7c;
L_0033fe00:;
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_0033fe7c; }
    r8 = _cfg_rd16s((r0 + 0xceu));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033fe7c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = (r0) + (0x9000u);
    r5 = r0;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033fe7c; }
L_0033fe30:;
    r0 = (r5) + (r4);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033fe6c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x46u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (Z) { goto L_0033fe6c; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033fe6c; }
L_0033fe64:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0033fe6c:;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033fe30; }
L_0033fe7c:;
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

extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_003bcbe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcbe0"); // 0x003bcbe0
extern "C" u32 __h18_call_00296020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296020"); // 0x00296020
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
// DECOMP_FUNC(0x0033fe88, 276)
extern "C" u32 __h18_lift_0033fe88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033fe88");
extern "C" u32 __h18_lift_0033fe88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r5 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x18u;
    r0 = sp;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = 0x910bu;
    r4 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x9000u); }
    if (!Z) { r0 = (r0) + (0xf0u); }
    if (!Z) { r7 = sp; }
    if (Z) { goto L_0033ff80; }
L_0033fec8:;
    r1 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033fee0; }
    r2 = (r5) + (0x1u);
    _cfg_wr8((r7 + r5), r1);
    r5 = (r2) & (0xffu);
L_0033fee0:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_0033fec8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033ff80; }
L_0033fef4:;
    r0 = _cfg_rd8s((r7 + r4));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_0033ff74; }
    r0 = __h18_call_003bcbe0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033ff74; }
    r0 = r6;
    r0 = __h18_call_00296020(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0033ff74; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0033ff74; }
    r1 = 0xau;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0033ff74; }
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033ff8c; }
L_0033ff74:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_0033fef4; }
L_0033ff80:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0033ff8c:;
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x003439b0, 152)
extern "C" u32 __h18_lift_003439b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003439b0");
extern "C" u32 __h18_lift_003439b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x11dcu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x1000u);
    r2 = _cfg_rd8((r2 + r0));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00343a18; }
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r4 + 0x1ccu));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00343a18; }
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r4 + 0x1d0u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00343a18; }
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r4 + 0x1d4u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00343a18; }
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x1d8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00343a38; }
L_00343a18:;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r2 = (r4) + (0x1ccu);
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x1ccu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = _cfg_rd32((r0 + 0x52cu));
    r0 = r2;
    r0 = __h18_call_002b668c(r0, r1, r2, r3);
L_00343a38:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1dcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00343a48, 120)
extern "C" u32 __h18_lift_00343a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343a48");
extern "C" u32 __h18_lift_00343a48(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x11dcu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x1000u);
    r1 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[4] = _cfg_rd32((r4 + 0x1ccu)); }
    if (Z) { _cfg_vcmp_f(s[4], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00343a94; }
    s[4] = _cfg_rd32((r4 + 0x1d0u));
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[4] = _cfg_rd32((r4 + 0x1d4u)); }
    if (Z) { _cfg_vcmp_f(s[4], s[2], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[4] = _cfg_rd32((r4 + 0x1d8u)); }
    if (Z) { _cfg_vcmp_f(s[4], s[3], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_00343ab0; }
L_00343a94:;
    r1 = (r4) + (0x1ccu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r1 = (r0) + (0x1000u);
    r1 = (r1) + (0x1ccu);
    r2 = _cfg_rd32((r0 + 0x52cu));
    r0 = r2;
    r0 = __h18_call_002b668c(r0, r1, r2, r3);
L_00343ab0:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1dcu), r0);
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

// DECOMP_FUNC(0x00344094, 232)
extern "C" u32 __h18_lift_00344094(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("camp_func_00344094");
extern "C" u32 __h18_lift_00344094(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x28u);
    r12 = 0x8033u;
    r4 = r0;
    r0 = 0x81a5u;
    lr = (sp) + (0x4u);
    r6 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32(sp, r12);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r5 = r3;
    r2 = r1;
    r3 = 0x1908u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002d595c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r3 = 0x2020000u;
    r5 = 0x0u;
    r12 = (sp) + (0x14u);
    r2 = 0x1u;
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x10u), r5);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r1 = r0;
    _cfg_wr8((sp + 0x24u), r5);
    _cfg_wr32((sp + 0x20u), r5);
    _cfg_wr8((sp + 0x25u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = (sp) + (0xcu);
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((sp + 0x1cu), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x34u));
    r2 = (r2) & (0xffu);
    _cfg_wr32((sp + 0x20u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x14u));
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x18u));
    _cfg_wr32((sp + 0xcu), r2);
    r0 = __h18_call_0036ee9c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r1 = r0;
    r2 = r5;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002bd688(r0, r1, r2, r3);
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00344f2c, 568)
extern "C" u32 __h18_lift_00344f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344f2c");
extern "C" u32 __h18_lift_00344f2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r1;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_00345154; }
    r1 = _cfg_rd8s((r4 + 0x20u));
    r5 = 0x439ca8u;
    r7 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f70; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00345134; }
    goto L_0034514c;
L_00344f70:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_00345064; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x30u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x493560u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    if (Z) { goto L_00344fd4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00345000; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0034502c; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00345154; }
    goto L_00345048;
L_00344fd4:;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32(r5);
    r1 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_00345000:;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_0034502c:;
    r0 = _cfg_rd32(r5);
    r2 = 0x1u;
    r1 = 0x3u;
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_00345048:;
    r0 = _cfg_rd32(r5);
    r2 = 0x1u;
    r1 = 0x2u;
    r0 = __h18_call_0028a210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_00345064:;
    _cfg_logic_f((r1) & (0x2au), N, Z);
    if (Z) { goto L_00345154; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r4 + 0x28u));
    if (!Z) { r1 = 0x4u; }
    r0 = (r0) + (0x30u);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r2 = s[0];
    r0 = s[1];
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    if (Z) { goto L_003450c4; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { goto L_003450e0; }
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (Z) { goto L_003450fc; }
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00345154; }
    goto L_00345118;
L_003450c4:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r2 = 0x1u;
    r0 = __h18_call_0023cb44(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_003450e0:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_0023cb44(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_003450fc:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r2 = 0x3u;
    r0 = __h18_call_0023cb44(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345128;
L_00345118:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r2 = 0x2u;
    r0 = __h18_call_0023cb44(r0, r1, r2, r3);
L_00345128:;
    _cfg_wr16((r4 + 0x26u), r0);
    _cfg_wr8((r4 + 0x20u), r7);
    goto L_0034514c;
L_00345134:;
    r1 = _cfg_rd16s((r4 + 0x26u));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003ae858(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345154; }
L_0034514c:;
    _cfg_wr16((r4 + 0x2u), r7);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00345154:;
    _cfg_wr16((r4 + 0x2u), r6);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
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

// DECOMP_FUNC(0x00349a5c, 52)
extern "C" u32 __h18_lift_00349a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00349a5c");
extern "C" u32 __h18_lift_00349a5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x18u);
    r12 = 0x0u;
    r4 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r4);
    _cfg_wr32(_b + 16u, r12);
    }
    r3 = r0;
    r2 = (r4) + (0x1400u);
    r1 = 0x6752u;
    r0 = r12;
    r0 = __h18_call_00349778(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034d914, 404)
extern "C" u32 __h18_lift_0034d914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034d914");
extern "C" u32 __h18_lift_0034d914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r1) + ((r1 << 2u));
    r5 = r0;
    r2 = (r2) + ((r1 << 6u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x1e98u;
    r1 = _cfg_rd32((r1 + r0));
    r4 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x50u));
    r9 = 0x0u;
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_0034d9b4; }
    r1 = (r0) + (0x100u);
    r2 = 0x64u;
    r0 = _cfg_rd16((r1 + 0xb4u));
    r1 = _cfg_rd16s((r1 + 0xb6u));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r2))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x1eu;
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0xea0u);
    r3 = _cfg_rd32(r0);
    if (N == V) { goto L_0034d998; }
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    r0 = (r0 << 24u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0034d998:;
    r1 = 0x80u;
    r0 = 0x0u;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    r1 = (r0 << 24u);
    r1 = (r1) | ((r0 << 16u));
    r0 = (r1) | ((r0 << 8u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0034d9b4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034da98; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (Z) { goto L_0034da98; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0034da98; }
    r8 = 0x439ce0u;
    r1 = _cfg_rd8(r8);
    r0 = _cfg_rd8((r8 + 0x1u));
    r2 = _cfg_rd8((r8 + 0x2u));
    s[1] = r1;
    s[2] = r0;
    s[3] = r2;
    s[0] = _cfg_rd32((r8 + 0x14u));
    _cfg_wr32(sp, r9);
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[2] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    r3 = s[1];
    r2 = s[2];
    r0 = (r0) & (0xffu);
    r6 = (r3) & (0xffu);
    r7 = (r2) & (0xffu);
    r3 = _cfg_rd32((r4 + 0x98u));
    r2 = _cfg_rd32((r8 + 0x10u));
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    _cfg_wr32(sp, r9);
    r5 = r0;
    r3 = _cfg_rd32((r4 + 0x98u));
    r2 = _cfg_rd32((r8 + 0x10u));
    r1 = _cfg_rd8((r8 + 0x1u));
    r0 = r6;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    _cfg_wr32(sp, r9);
    r6 = (r0) & (0xffu);
    r3 = _cfg_rd32((r4 + 0x98u));
    r2 = _cfg_rd32((r8 + 0x10u));
    r1 = _cfg_rd8((r8 + 0x2u));
    r0 = r7;
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    r1 = _cfg_rd8((r8 + 0x3u));
    r2 = (r5 << 24u);
    r0 = (r0) & (0xffu);
    r2 = (r2) | ((r6 << 16u));
    r0 = (r2) | ((r0 << 8u));
    r0 = (r0) | (r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0034da98:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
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

// DECOMP_FUNC(0x0034dbc4, 88)
extern "C" u32 __h18_lift_0034dbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034dbc4");
extern "C" u32 __h18_lift_0034dbc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0034dbf4; }
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    if (Z) { goto L_0034dbfc; }
L_0034dbf4:;
    r0 = 0x0u;
L_0034dbf8:;
    return r0;
L_0034dbfc:;
    r0 = _cfg_rd16((r0 + 0x58u));
    r0 = (r0) & (0x800u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0034dbf8; }
    r0 = 0x40001u;
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034e344, 12)
extern "C" u32 __h18_lift_0034e344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0034e344");
extern "C" u32 __h18_lift_0034e344(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x404fd4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034e828, 256)
extern "C" u32 __h18_lift_0034e828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e828");
extern "C" u32 __h18_lift_0034e828(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = r1;
    r7 = r2;
    if (N != V) { goto L_0034e84c; }
    r8 = 0x44d0f8u;
    r1 = _cfg_rd32((r8 + 0x14u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0034e854; }
L_0034e84c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0034e854:;
    r1 = _cfg_rd32((r8 + 0x8u));
    r5 = 0x4c40f8u;
    r0 = ((r0 << 3u)) - (r0);
    r4 = (r1) + ((r0 << 4u));
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0034e90c; }
    r0 = _cfg_rd32((r8 + 0x18u));
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (Z) { goto L_0034e90c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034e8fc; }
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_002a4db0(r0, r1, r2, r3);
    r0 = 0x4c4104u;
    r1 = _cfg_rd32((r8 + 0x18u));
    r1 = (r1) & (0x3fu);
    r1 = (r1) + ((r1 << 1u));
    _cfg_wr32((r0 + (r1 << 2u)), r4);
    r1 = _cfg_rd32((r8 + 0x18u));
    r1 = (r1) & (0x3fu);
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x4u), r6);
    r1 = _cfg_rd32((r8 + 0x18u));
    r1 = (r1) & (0x3fu);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 2u));
    _cfg_wr32((r0 + 0x8u), r7);
    r0 = _cfg_rd32((r8 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r8 + 0x18u), r0);
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x50u), r0);
L_0034e8fc:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0034e90c:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0034e928, 608)
extern "C" u32 __h18_lift_0034e928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e928");
extern "C" u32 __h18_lift_0034e928(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r0 = 0x1u;
    r6 = 0x44d0f8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr8(r6, r0);
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034eb70; }
    r7 = 0x4c4104u;
    r11 = 0x11u;
    r10 = 0x4u;
    r8 = 0x0u;
L_0034e958:;
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a232c(r0, r1, r2, r3);
    r12 = _cfg_rd32((r6 + 0x14u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (C && !Z) { r4 = _cfg_rd32((r6 + 0x8u)); }
    if (!C || Z) { goto L_0034ea0c; }
L_0034e980:;
    r0 = ((r3 << 3u)) - (r3);
    r2 = (r4) + ((r0 << 4u));
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r2 + 0x4cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034ea00; }
    r1 = _cfg_rd32((r2 + 0x48u));
    r0 = _cfg_rd32((r2 + 0x4u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r11) + ((r1 << 3u));
    r1 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0034ea00; }
    r1 = _cfg_rd32((r2 + 0x48u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r10) + ((r1 << 3u));
    r5 = _cfg_rd32((r0 + r1));
    { u32 _a = (r2 + 0x60u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_add_f(r0, r5, N, Z, C, V);
    r1 = (r1) + (_cfg_asr32(r5, 31u)) + (C ? 1u : 0u);
    { u32 _a = (r2 + 0x60u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r2 + 0x4cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r2 + 0x4cu), r0);
    r0 = _cfg_rd32((r2 + 0x48u));
    r1 = _cfg_rd32((r2 + 0x38u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0x48u), r0);
    r0 = _cfg_rd32((r2 + 0x48u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x48u), r8); }
L_0034ea00:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!C) { goto L_0034e980; }
L_0034ea0c:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r1 = _cfg_rd32((r6 + 0x1cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { r9 = 0x10u; }
    if (C) { goto L_0034eb44; }
L_0034ea20:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) & (0x3fu);
    r0 = (r0) + ((r0 << 1u));
    r4 = _cfg_rd32((r7 + (r0 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034eb28; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_0034eb44; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) & (0x3fu);
    r1 = (r1) & (0x3fu);
    r0 = (r0) + ((r0 << 1u));
    r1 = (r1) + ((r1 << 1u));
    r0 = (r7) + ((r0 << 2u));
    r1 = (r7) + ((r1 << 2u));
    s[16] = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = __h18_call_002bd448(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r1 = 0x1u;
    _cfg_wr32(r0, s[16]);
    r2 = _cfg_rd32((r4 + 0x40u));
    r0 = r5;
    r0 = __h18_call_00360270(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x58u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_add_f(r2, r0, N, Z, C, V);
    r3 = (r3) + (0x0u) + (C ? 1u : 0u);
    { u32 _a = (r4 + 0x58u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd32((r4 + 0x44u));
    r1 = (r1) + ((r1 << 1u));
    r2 = (r10) + ((r1 << 3u));
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r1 + r2), r0);
    r1 = _cfg_rd32((r4 + 0x44u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r9) + ((r1 << 3u));
    _cfg_wr8((r0 + r1), r8);
    r1 = _cfg_rd32((r4 + 0x44u));
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r0 = __h18_call_001564f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x44u), r0);
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x44u), r8); }
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x50u), r0);
L_0034eb28:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = _cfg_rd32((r6 + 0x18u));
    r1 = _cfg_rd32((r6 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { goto L_0034ea20; }
L_0034eb44:;
    /* nop/hint */
    r0 = __h18_call_00159ee4(r0, r1, r2, r3);
    r0 = 0x4c40f8u;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x7a120u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034e958; }
L_0034eb70:;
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
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034eb88, 64)
extern "C" u32 __h18_lift_0034eb88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034eb88");
extern "C" u32 __h18_lift_0034eb88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0034eba0; }
    r1 = 0x44d0f8u;
    r2 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C) { goto L_0034ebac; }
L_0034eba0:;
    r0 = 0x0u;
    r1 = r0;
    return r0;
L_0034ebac:;
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x58u);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034fdd8, 136)
extern "C" u32 __h18_lift_0034fdd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034fdd8");
extern "C" u32 __h18_lift_0034fdd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0034fe54; }
    r5 = 0x5u;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
L_0034fe14:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0034fe4c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0034fe54; }
    r0 = 0x7a120u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0034fe14;
L_0034fe4c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0034fe54:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351d48, 12)
extern "C" u32 __h18_lift_00351d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d48");
extern "C" u32 __h18_lift_00351d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e9e8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351d80, 36)
extern "C" u32 __h18_lift_00351d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d80");
extern "C" u32 __h18_lift_00351d80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4206d0u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003f5a74(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351da4, 36)
extern "C" u32 __h18_lift_00351da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351da4");
extern "C" u32 __h18_lift_00351da4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4206f4u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003f6368(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351dd0, 36)
extern "C" u32 __h18_lift_00351dd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351dd0");
extern "C" u32 __h18_lift_00351dd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x420718u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003f680c(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351df4, 36)
extern "C" u32 __h18_lift_00351df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351df4");
extern "C" u32 __h18_lift_00351df4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x42074cu;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003f5e40(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351fc0, 76)
extern "C" u32 __h18_lift_00351fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351fc0");
extern "C" u32 __h18_lift_00351fc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x3e0042u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00352000; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00352000:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035200c, 88)
extern "C" u32 __h18_lift_0035200c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035200c");
extern "C" u32 __h18_lift_0035200c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r3 = 0x40006u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    r3 = 0x20u;
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0xcu), r2);
    _cfg_wr32((r4 + 0x4u), r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = 0x800402u;
    r0 = 0x4655f8u;
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352064, 96)
extern "C" u32 __h18_lift_00352064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352064");
extern "C" u32 __h18_lift_00352064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r3 = 0x240042u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r2);
    r2 = 0x800002u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x8u), r2);
    r0 = _cfg_get_tls();
    r5 = (r0) + (0x180u);
    { u32 _a = r5; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r0 + 0x180u), r2);
    r0 = (r0 + 0x180u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = r5; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003520c4, 60)
extern "C" u32 __h18_lift_003520c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003520c4");
extern "C" u32 __h18_lift_003520c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x50002u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352100, 80)
extern "C" u32 __h18_lift_00352100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352100");
extern "C" u32 __h18_lift_00352100(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x270002u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r1 = 0x800402u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x4655f8u;
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00352140; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00352140:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352150, 60)
extern "C" u32 __h18_lift_00352150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352150");
extern "C" u32 __h18_lift_00352150(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0xa0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00352184; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00352184:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035218c, 60)
extern "C" u32 __h18_lift_0035218c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035218c");
extern "C" u32 __h18_lift_0035218c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r0 = 0x70002u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x20u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003521c8, 80)
extern "C" u32 __h18_lift_003521c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003521c8");
extern "C" u32 __h18_lift_003521c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_get_tls();
    r1 = 0x10000u;
    _cfg_wr32((r5 + 0x80u), r1);
    r5 = (r5 + 0x80u);
    r1 = _cfg_get_tls();
    r4 = (r1) + (0x180u);
    r1 = 0x800002u;
    { u32 _a = r4; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4655f8u;
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = r4; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N == V) { r0 = _cfg_rd32((r5 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352218, 112)
extern "C" u32 __h18_lift_00352218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352218");
extern "C" u32 __h18_lift_00352218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = _cfg_get_tls();
    r2 = 0x2d0082u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    r2 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8((r4 + 0x4u), r2);
    r2 = _cfg_rd8((sp + 0xcu));
    _cfg_wr8((r4 + 0x8u), r2);
    r2 = 0x800002u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r4 + 0xcu), r2);
    r0 = _cfg_get_tls();
    r5 = (r0) + (0x180u);
    { u32 _a = r5; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r0 + 0x180u), r2);
    r0 = (r0 + 0x180u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = 0x4655f8u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = r5; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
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

// DECOMP_FUNC(0x0035230c, 92)
extern "C" u32 __h18_lift_0035230c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0035230c");
extern "C" u32 __h18_lift_0035230c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    { u32 _a = (sp + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_get_tls();
    r12 = 0x10040102u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    r12 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r12);
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x472a58u;
    r2 = 0xau;
    r1 = (r2) | ((r1 << 5u));
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352368, 112)
extern "C" u32 __h18_lift_00352368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00352368");
extern "C" u32 __h18_lift_00352368(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r1 = _cfg_rd32((sp + 0x24u));
    r12 = _cfg_rd32((sp + 0x20u));
    r4 = _cfg_get_tls();
    r5 = 0x10020104u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r5 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x4u), r5);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0xau;
    r5 = (r4) + (0x10u);
    r2 = (r3) | ((r1 << 5u));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r1 = (r1) + ((r1 << 1u));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x472a58u;
    r2 = 0xcu;
    r1 = (r2) | ((r1 << 7u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003523d8, 84)
extern "C" u32 __h18_lift_003523d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003523d8");
extern "C" u32 __h18_lift_003523d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r4 = _cfg_get_tls();
    r0 = 0x100900c0u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x472a58u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035241c; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035241c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035242c, 112)
extern "C" u32 __h18_lift_0035242c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0035242c");
extern "C" u32 __h18_lift_0035242c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = (sp) + (0x20u);
    r5 = r0;
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x10030142u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r2);
    r6 = _cfg_rd8((sp + 0xcu));
    _cfg_wr8((r4 + 0x8u), r6);
    r6 = (r4) + (0xcu);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r2) + ((r2 << 1u));
    r2 = 0xcu;
    r0 = (r2) | ((r0 << 7u));
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x472a58u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0035248c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0035248c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035249c, 108)
extern "C" u32 __h18_lift_0035249c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035249c");
extern "C" u32 __h18_lift_0035249c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_get_tls();
    r1 = 0x10050084u;
    r12 = 0xau;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r1 = _cfg_rd8((sp + 0x4u));
    _cfg_wr8((r4 + 0x4u), r1);
    r1 = (r12) | ((r3 << 7u));
    r12 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x8u), r3);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r3) + ((r3 << 1u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x472a58u;
    r2 = 0xcu;
    r1 = (r2) | ((r1 << 7u));
    _cfg_wr32((r4 + 0x14u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00352508, 100)
extern "C" u32 __h18_lift_00352508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00352508");
extern "C" u32 __h18_lift_00352508(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (sp) + (0x10u);
    r5 = r0;
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x10070102u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r2) + ((r2 << 1u));
    r2 = 0xcu;
    r0 = (r2) | ((r0 << 7u));
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x472a58u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00352560; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00352560:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003531e8, 192)
extern "C" u32 __h18_lift_003531e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003531e8");
extern "C" u32 __h18_lift_003531e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r0;
    r8 = r2;
    r9 = r1;
    r4 = 0x471a50u;
    r5 = 0x4e675cu;
    r6 = _cfg_rd32((sp + 0x20u));
    r7 = r3;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x40u;
    r1 = r12;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 6u));
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x40u;
    r1 = r9;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 6u));
    r0 = (r0) + (0x40u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x40u;
    r1 = r8;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 6u));
    r0 = (r0) + (0x80u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x40u;
    r1 = r7;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 6u));
    r0 = (r0) + (0xc0u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x40u;
    r1 = r6;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 6u));
    r0 = (r0) + (0x100u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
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

// DECOMP_FUNC(0x0035334c, 24)
extern "C" u32 func_0035334c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(0x471a50u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x471a50u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0035382c, 140)
extern "C" u32 __h18_lift_0035382c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035382c");
extern "C" u32 __h18_lift_0035382c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r2;
    r7 = r0;
    r1 = sp;
    r0 = __h18_call_003df5a8(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353890; }
    r0 = _cfg_rd32(sp);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003538a8; }
L_00353860:;
    r3 = 0x1u;
    r2 = r6;
    r1 = (sp) + (0x8u);
    r0 = r7;
    r0 = __h18_call_003df5e0(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00353890; }
    r0 = _cfg_rd16((sp + 0xeu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_00353898; }
    r0 = 0xc94138c0u;
L_00353890:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00353898:;
    r0 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_00353860; }
L_003538a8:;
    sp = (sp) + (0x14u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003538b8, 12)
extern "C" u32 __h18_lift_003538b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003538b8");
extern "C" u32 __h18_lift_003538b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4d4000u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00353a50, 124)
extern "C" u32 __h18_lift_00353a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00353a50");
extern "C" u32 __h18_lift_00353a50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (sp) + (0x18u);
    r12 = _cfg_rd32(r5);
    r7 = r1;
    r4 = 0x4e64c0u;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r12 = (r12) + (0x1u);
    _cfg_wr32(r5, r12);
    r12 = (r4) + (0xcu);
    r6 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r12 = (r4) + (0x4u);
    r0 = 0x40u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = (r4) - (0x200u);
    _cfg_wr32(r4, r0);
    r2 = 0x40u;
    r0 = (r4) + (0x14u);
    _cfg_wr8((r4 + 0x98u), r6);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r2 = 0x44u;
    r1 = r8;
    r0 = (r4) + (0x54u);
    _cfg_wr8((r4 + 0x53u), r6);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r7, r0);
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

// DECOMP_FUNC(0x003541e8, 256)
extern "C" u32 __h18_lift_003541e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003541e8");
extern "C" u32 __h18_lift_003541e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = r0;
    r0 = _cfg_rd32(r6);
    sp = (sp) - (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00239fac(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0035425c; }
    r5 = 0x4c7030u;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0035425c; }
    r6 = _cfg_rd32(sp);
    r2 = 0x44u;
    r0 = r5;
    r1 = (r6) + (0x54u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x98u));
    r2 = 0x0u;
    r1 = (r5) - (0x30u);
    _cfg_wr8((r5 + 0x44u), r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023a11c(r0, r1, r2, r3);
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00354270; }
L_0035425c:;
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00354270:;
    /* nop */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00354294; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003542a8; }
L_00354294:;
    r1 = 0xc9413891u;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003542a8:;
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd8((r0 + 0x98u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003542c8; }
    r1 = _cfg_rd8((r5 + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r0 + 0x98u), r1); }
L_003542c8:;
    r1 = 0x4c7000u;
    r0 = r4;
    r0 = __h18_call_0023a068(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354d80, 24)
extern "C" u32 func_00354d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e644u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00354e70, 128)
extern "C" u32 __h18_lift_00354e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354e70");
extern "C" u32 __h18_lift_00354e70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x30u);
    r4 = r1;
    r8 = r2;
    r7 = 0x200u;
    r0 = r1;
    r0 = __h18_call_00361444(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_00361444(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x1u;
    r3 = (sp) + (0x20u);
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x1cu), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r12 = (sp) + (0x14u);
    r0 = 0x44e650u;
    r3 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r7 = (sp) + (0x8u);
    r0 = (sp) + (0x28u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = __h18_call_00356aac(r0, r1, r2, r3);
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003555ac, 12)
extern "C" u32 __h18_lift_003555ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003555ac");
extern "C" u32 __h18_lift_003555ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0xe0c046f8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003555b8, 12)
extern "C" u32 __h18_lift_003555b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003555b8");
extern "C" u32 __h18_lift_003555b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0xe0c046f8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035569c, 12)
extern "C" u32 __h18_lift_0035569c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035569c");
extern "C" u32 __h18_lift_0035569c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0xe0c046f8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003558c8, 12)
extern "C" u32 __h18_lift_003558c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003558c8");
extern "C" u32 __h18_lift_003558c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0xe0c046f8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003566f8, 88)
extern "C" u32 __h18_lift_003566f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003566f8");
extern "C" u32 __h18_lift_003566f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r4) + (0x8u);
    r0 = 0x4209f8u;
    r7 = 0x0u;
    _cfg_wr32(r4, r0);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = (r5) | (r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00356740; }
    r0 = r4;
    r0 = __h18_call_00239f84(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r2 = r5;
    r3 = r6;
    r0 = sp;
    r0 = __h18_call_002adb54(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr32((r4 + 0xcu), r7);
L_00356740:;
    r0 = r4;
    _cfg_wr32((r4 + 0x4u), r7);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356750, 76)
extern "C" u32 __h18_lift_00356750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356750");
extern "C" u32 __h18_lift_00356750(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4d4358u;
    r4 = r2;
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00356780; }
    r1 = 0x420998u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00356780:;
    r0 = r4;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0xd8604659u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356930, 92)
extern "C" u32 __h18_lift_00356930(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00356930");
extern "C" u32 __h18_lift_00356930(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = (sp) + (0x28u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r9 = _cfg_rd32(_b + 16u);
    r12 = _cfg_rd32(_b + 20u);
    }
    r4 = _cfg_get_tls();
    r10 = 0x8080202u;
    r11 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r10);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    r10 = (r4) + (0x24u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r7);
    }
    r1 = (r11) | ((r7 << 14u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x18u), r8);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r10 = (r4) + (0x1cu);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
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

// DECOMP_FUNC(0x0035698c, 80)
extern "C" u32 __h18_lift_0035698c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0035698c");
extern "C" u32 __h18_lift_0035698c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = (sp) + (0x18u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r8 = 0x8040142u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r8);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r12);
    }
    r1 = (r6) | ((r12 << 14u));
    r6 = (r4) + (0x18u);
    r1 = (r1) | (0x2u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003569dc, 100)
extern "C" u32 __h18_lift_003569dc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003569dc");
extern "C" u32 __h18_lift_003569dc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = (sp) + (0x18u);
    r5 = r1;
    { u32 _b = r4;
    r7 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((sp + 0x20u));
    r4 = _cfg_get_tls();
    r8 = 0x80b0102u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r8);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = (r6) | ((r1 << 14u));
    r6 = (r4) + (0x14u);
    r1 = (r1) | (0x2u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r7);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356a38; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356a38:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356a40, 108)
extern "C" u32 __h18_lift_00356a40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00356a40");
extern "C" u32 __h18_lift_00356a40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r5 = _cfg_rd32((sp + 0x1cu));
    r7 = _cfg_rd32((sp + 0x18u));
    r4 = _cfg_get_tls();
    r8 = 0x80d0144u;
    _cfg_wr32((r4 + 0x80u), r8);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r7);
    }
    lr = (r4) + (0x10u);
    r2 = 0xau;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    lr = (r4) + (0x18u);
    r1 = (r2) | ((r1 << 4u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = 0xcu;
    lr = (r4) + (0x20u);
    r1 = (r1) | ((r12 << 4u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356aac, 88)
extern "C" u32 __h18_lift_00356aac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00356aac");
extern "C" u32 __h18_lift_00356aac(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = (sp) + (0x28u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r9 = _cfg_rd32(_b + 16u);
    r12 = _cfg_rd32(_b + 20u);
    }
    r4 = _cfg_get_tls();
    r10 = 0x84c0242u;
    r11 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r10);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    r10 = (r4) + (0x28u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = _cfg_rd8((sp + 0x40u));
    _cfg_wr8((r4 + 0x24u), r1);
    r1 = (r11) | ((r5 << 14u));
    r1 = (r1) | (0x2u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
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

// DECOMP_FUNC(0x00356b3c, 92)
extern "C" u32 __h18_lift_00356b3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00356b3c");
extern "C" u32 __h18_lift_00356b3c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = (sp) + (0x20u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = _cfg_get_tls();
    r8 = 0x8510242u;
    _cfg_wr32((r4 + 0x80u), r8);
    r4 = (r4 + 0x80u);
    { u32 _a = r1; r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    r10 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r12);
    }
    r1 = 0xau;
    r10 = (r4) + (0x28u);
    r1 = (r1) | ((r12 << 4u));
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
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

// DECOMP_FUNC(0x00356b98, 60)
extern "C" u32 __h18_lift_00356b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356b98");
extern "C" u32 __h18_lift_00356b98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r2 = 0x8520100u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356bd4, 116)
extern "C" u32 __h18_lift_00356bd4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00356bd4");
extern "C" u32 __h18_lift_00356bd4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = (sp) + (0x28u);
    r5 = r1;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r4 = (sp) + (0x38u);
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r10 = 0x80201c2u;
    r11 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r10);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    lr = (r4) + (0x14u);
    r1 = (r11) | ((r3 << 14u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    }
    r10 = (r4) + (0x20u);
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x1cu), r9);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356c40; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356c40:;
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

// DECOMP_FUNC(0x00356c48, 48)
extern "C" u32 __h18_lift_00356c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356c48");
extern "C" u32 __h18_lift_00356c48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r2 = 0x80a0040u;
    _cfg_wr32((r4 + 0x80u), r2);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356cb0, 88)
extern "C" u32 __h18_lift_00356cb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00356cb0");
extern "C" u32 __h18_lift_00356cb0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (sp) + (0x10u);
    r5 = r1;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r6 = 0x80200c2u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = 0xcu;
    r2 = (r2) | ((r12 << 4u));
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356d00; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356d00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356d34, 96)
extern "C" u32 __h18_lift_00356d34(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00356d34");
extern "C" u32 __h18_lift_00356d34(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = (sp) + (0x1cu);
    r5 = r1;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r12 = _cfg_rd32((sp + 0x18u));
    r4 = _cfg_get_tls();
    r7 = 0x8030102u;
    _cfg_wr32((r4 + 0x80u), r7);
    r4 = (r4 + 0x80u);
    r7 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = 0xau;
    r1 = (r2) | ((r1 << 4u));
    _cfg_wr32((r4 + 0x10u), r6);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356d8c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356d8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356dcc, 48)
extern "C" u32 __h18_lift_00356dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356dcc");
extern "C" u32 __h18_lift_00356dcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8050080u;
    r4 = (r4) + (0x80u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00356dfc, 84)
extern "C" u32 __h18_lift_00356dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356dfc");
extern "C" u32 __h18_lift_00356dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8010042u;
    r4 = (r4) + (0x80u);
    r12 = 0xcu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = 0x228u;
    r6 = (r4) + (0x8u);
    r1 = (r3) * (r1);
    r1 = (r12) | ((r1 << 4u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356e48; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356e48:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003576bc, 96)
extern "C" u32 __h18_lift_003576bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003576bc");
extern "C" u32 __h18_lift_003576bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_001390c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003576e0; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_003576e0:;
    r0 = (r4) - (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (C) { goto L_00357714; }
    r2 = 0x471b56u;
    r3 = _cfg_rd16(r2);
    r12 = ((r1) >= 32u ? 0u : ((r3) >> ((r1) & 31u)));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_00357714; }
    r12 = 0x1u;
    r1 = (r3) & ~(((r1 >= 32u) ? 0u : (r12 << (r1 & 31u))));
    _cfg_wr16(r2, r1);
L_00357714:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003577dc, 92)
extern "C" u32 __h18_lift_003577dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003577dc");
extern "C" u32 __h18_lift_003577dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x8u));
    r0 = 0x40b674u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_00357818; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = (r4) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357814; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r6, r5);
L_00357814:;
    _cfg_wr8((r4 + 0x8u), r5);
L_00357818:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = (r4 + 0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035782c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_0035782c:;
    r0 = (r4) - (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035798c, 112)
extern "C" u32 __h18_lift_0035798c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035798c");
extern "C" u32 __h18_lift_0035798c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00358f34(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = 0x4656cau;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003579f0; }
    r0 = __h18_call_003591e4(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003579f4; }
    r0 = __h18_call_003591a8(r0, r1, r2, r3);
    r0 = __h18_call_0011c754(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003579f4; }
    r6 = 0x1u;
    _cfg_wr8((r5 + 0x1u), r6);
    r0 = __h18_call_002c5fbc(r0, r1, r2, r3);
    r0 = __h18_call_0011bc90(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x4u), r0);
    r0 = __h18_call_001466bc(r0, r1, r2, r3);
    _cfg_wr8(r5, r6);
L_003579f0:;
    r0 = r4;
L_003579f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003579fc, 44)
extern "C" u32 __h18_lift_003579fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003579fc");
extern "C" u32 __h18_lift_003579fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4656cau;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00357a1c; }
    r0 = __h18_call_00239bec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357a20; }
L_00357a1c:;
    r0 = 0x1u;
L_00357a20:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
