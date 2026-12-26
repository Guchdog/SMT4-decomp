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

extern "C" u32 __h18_call_00131950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00131950"); // 0x00131950
extern "C" u32 __h18_call_00140b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00140b2c"); // 0x00140b2c
extern "C" u32 __h18_call_00141388(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00141388"); // 0x00141388
extern "C" u32 __h18_call_00145774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00145774"); // 0x00145774
extern "C" u32 __h18_call_00191730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00191730"); // 0x00191730
extern "C" u32 __h18_call_00193b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00193b64"); // 0x00193b64
extern "C" u32 __h18_call_00193e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00193e2c"); // 0x00193e2c
extern "C" u32 __h18_call_0021a0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a0a8"); // 0x0021a0a8
extern "C" u32 __h18_call_0024be90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024be90"); // 0x0024be90
extern "C" u32 __h18_call_0024f060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f060"); // 0x0024f060
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
extern "C" u32 __h18_call_00256ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00256ed8"); // 0x00256ed8
extern "C" u32 __h18_call_00256f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256f18"); // 0x00256f18
extern "C" u32 __h18_call_00256ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256ffc"); // 0x00256ffc
extern "C" u32 __h18_call_002571c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002571c8"); // 0x002571c8
extern "C" u32 __h18_call_00257554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257554"); // 0x00257554
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_00269768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269768"); // 0x00269768
extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00269e34"); // 0x00269e34
extern "C" u32 __h18_call_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028f758"); // 0x0028f758
extern "C" u32 __h18_call_002916d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002916d8"); // 0x002916d8
extern "C" u32 __h18_call_002918c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002918c4"); // 0x002918c4
extern "C" u32 __h18_call_00291950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291950"); // 0x00291950
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002941b4"); // 0x002941b4
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00296de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_00296de0"); // 0x00296de0
extern "C" u32 __h18_call_00297688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297688"); // 0x00297688
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002a7060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7060"); // 0x002a7060
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8d68"); // 0x002a8d68
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002af0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af0bc"); // 0x002af0bc
extern "C" u32 __h18_call_002af528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af528"); // 0x002af528
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b217c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b217c"); // 0x002b217c
extern "C" u32 __h18_call_002b22fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b22fc"); // 0x002b22fc
extern "C" u32 __h18_call_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b49a0"); // 0x002b49a0
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b780c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b780c"); // 0x002b780c
extern "C" u32 __h18_call_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b792c"); // 0x002b792c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002b9438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b9438"); // 0x002b9438
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002b9cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9cf8"); // 0x002b9cf8
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0"); // 0x002bd1b0
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b34"); // 0x002c2b34
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002f8174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f8174"); // 0x002f8174
extern "C" u32 __h18_call_00374240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00374240"); // 0x00374240


extern "C" u32 __h18_call_0010368c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("soundEffect_func_0010368c"); // 0x0010368c
extern "C" u32 __h18_call_00104df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00104df8"); // 0x00104df8
extern "C" u32 __h18_call_00105e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105e9c"); // 0x00105e9c
extern "C" u32 __h18_call_00106024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00106024"); // 0x00106024
extern "C" u32 __h18_call_001065f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001065f4"); // 0x001065f4
extern "C" u32 __h18_call_001246f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001246f4"); // 0x001246f4
extern "C" u32 __h18_call_00124b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00124b84"); // 0x00124b84
extern "C" u32 __h18_call_00124c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00124c48"); // 0x00124c48
extern "C" u32 __h18_call_00125d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00125d54"); // 0x00125d54
extern "C" u32 __h18_call_001260b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001260b8"); // 0x001260b8
extern "C" u32 __h18_call_001263e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001263e8"); // 0x001263e8
extern "C" u32 __h18_call_0017fb6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("MobiclipCtrl_func_0017fb6c"); // 0x0017fb6c
extern "C" u32 __h18_call_0017fdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0017fdb4"); // 0x0017fdb4
extern "C" u32 __h18_call_0018af58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0018af58"); // 0x0018af58
extern "C" u32 __h18_call_001a13d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a13d8"); // 0x001a13d8
extern "C" u32 __h18_call_0020fd8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020fd8c"); // 0x0020fd8c
extern "C" u32 __h18_call_0023cccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cccc"); // 0x0023cccc
extern "C" u32 __h18_call_0023cd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cd20"); // 0x0023cd20
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256ad8"); // 0x00256ad8
extern "C" u32 __h18_call_00256b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b04"); // 0x00256b04
extern "C" u32 __h18_call_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80"); // 0x00256b80
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_00262b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262b28"); // 0x00262b28
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a5ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5ca4"); // 0x002a5ca4
extern "C" u32 __h18_call_002a6108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6108"); // 0x002a6108
extern "C" u32 __h18_call_002b787c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b787c"); // 0x002b787c
extern "C" u32 __h18_call_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b792c"); // 0x002b792c
extern "C" u32 __h18_call_002b7978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7978"); // 0x002b7978
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bda10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bda10"); // 0x002bda10
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c5a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5a6c"); // 0x002c5a6c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002e143c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e143c"); // 0x002e143c
extern "C" u32 __h18_call_003285f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003285f0"); // 0x003285f0
extern "C" u32 __h18_call_0032b5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0032b5f8"); // 0x0032b5f8
extern "C" u32 __h18_call_0032bc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032bc14"); // 0x0032bc14
extern "C" u32 __h18_call_0032bda8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032bda8"); // 0x0032bda8
extern "C" u32 __h18_call_003338fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003338fc"); // 0x003338fc
extern "C" u32 __h18_call_00355fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00355fe0"); // 0x00355fe0
extern "C" u32 __h18_call_0035606c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035606c"); // 0x0035606c
extern "C" u32 __h18_call_003d6138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6138"); // 0x003d6138
extern "C" u32 __h18_call_003d63ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d63ec"); // 0x003d63ec
extern "C" u32 __h18_call_003d6438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6438"); // 0x003d6438
extern "C" u32 __h18_call_003d6478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6478"); // 0x003d6478
extern "C" u32 __h18_call_003d6708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6708"); // 0x003d6708
extern "C" u32 __h18_call_003d6da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6da8"); // 0x003d6da8
extern "C" u32 __h18_call_003d7338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7338"); // 0x003d7338
extern "C" u32 __h18_call_003d7418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7418"); // 0x003d7418
extern "C" u32 __h18_call_003d7470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7470"); // 0x003d7470
extern "C" u32 __h18_call_003d75e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d75e0"); // 0x003d75e0
extern "C" u32 __h18_call_003d86c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d86c0"); // 0x003d86c0
extern "C" u32 __h18_call_003d8a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d8a60"); // 0x003d8a60


extern "C" u32 __h18_call_00223fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223fc4"); // 0x00223fc4
extern "C" u32 __h18_call_0028889c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028889c"); // 0x0028889c
extern "C" u32 __h18_call_002888dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002888dc"); // 0x002888dc
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299034"); // 0x00299034
extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_00299084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299084"); // 0x00299084
extern "C" u32 __h18_call_0029909c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029909c"); // 0x0029909c
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_002990dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990dc"); // 0x002990dc
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_0029923c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029923c"); // 0x0029923c
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0032acb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032acb8"); // 0x0032acb8


extern "C" u32 __h18_call_0022e244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e244"); // 0x0022e244
extern "C" u32 __h18_call_0022e290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e290"); // 0x0022e290
extern "C" u32 __h18_call_0022e2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e2ec"); // 0x0022e2ec
extern "C" u32 __h18_call_0022e490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e490"); // 0x0022e490
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_0023ed24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ed24"); // 0x0023ed24
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_00254674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00254674"); // 0x00254674
extern "C" u32 __h18_call_00256078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256078"); // 0x00256078
extern "C" u32 __h18_call_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b920"); // 0x0025b920
extern "C" u32 __h18_call_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de94"); // 0x0027de94
extern "C" u32 __h18_call_002874e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002874e4"); // 0x002874e4
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a7540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7540"); // 0x002a7540
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7bd4"); // 0x002a7bd4
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c


extern "C" u32 __h18_call_00257c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257c84"); // 0x00257c84
extern "C" u32 __h18_call_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c74c"); // 0x0029c74c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029e01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e01c"); // 0x0029e01c
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029eb30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb30"); // 0x0029eb30
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029feac"); // 0x0029feac
extern "C" u32 __h18_call_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624"); // 0x002af624
extern "C" u32 __h18_call_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488"); // 0x002b7488
extern "C" u32 __h18_call_002d963c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d963c"); // 0x002d963c


extern "C" u32 __h18_call_0012f618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012f618"); // 0x0012f618
extern "C" u32 __h18_call_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794"); // 0x00235794
extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454"); // 0x00236454
extern "C" u32 __h18_call_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0"); // 0x002364b0
extern "C" u32 __h18_call_002841f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002841f0"); // 0x002841f0
extern "C" u32 __h18_call_0028fb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028fb14"); // 0x0028fb14
extern "C" u32 __h18_call_00293074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00293074"); // 0x00293074
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002931f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002931f0"); // 0x002931f0
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297e30"); // 0x00297e30
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a465c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocTexCtrl_func_002a465c"); // 0x002a465c
extern "C" u32 __h18_call_002a7144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7144"); // 0x002a7144
extern "C" u32 __h18_call_002a7170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7170"); // 0x002a7170
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002daf8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002daf8c"); // 0x002daf8c


extern "C" u32 __h18_call_0010d62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010d62c"); // 0x0010d62c
extern "C" u32 __h18_call_0010decc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010decc"); // 0x0010decc
extern "C" u32 __h18_call_001174d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001174d4"); // 0x001174d4
extern "C" u32 __h18_call_0012be48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012be48"); // 0x0012be48
extern "C" u32 __h18_call_0012ce8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012ce8c"); // 0x0012ce8c
extern "C" u32 __h18_call_0012d504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d504"); // 0x0012d504
extern "C" u32 __h18_call_0022686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022686c"); // 0x0022686c
extern "C" u32 __h18_call_00226948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226948"); // 0x00226948
extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00227918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227918"); // 0x00227918
extern "C" u32 __h18_call_0022abcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022abcc"); // 0x0022abcc
extern "C" u32 __h18_call_0022ac9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ac9c"); // 0x0022ac9c
extern "C" u32 __h18_call_0023a330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023a330"); // 0x0023a330
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_002462a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002462a0"); // 0x002462a0
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e658"); // 0x0027e658
extern "C" u32 __h18_call_0027f3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0027f3d4"); // 0x0027f3d4
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002aa504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aa504"); // 0x002aa504
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b540c"); // 0x002b540c
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bc210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bc210"); // 0x002bc210
extern "C" u32 __h18_call_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc26c"); // 0x002bc26c
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c43d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c43d4"); // 0x002c43d4
extern "C" u32 __h18_call_002c43f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c43f4"); // 0x002c43f4
extern "C" u32 __h18_call_002c50d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c50d0"); // 0x002c50d0
extern "C" u32 __h18_call_002c52f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c52f0"); // 0x002c52f0
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002e01f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e01f8"); // 0x002e01f8
extern "C" u32 __h18_call_002eb238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eb238"); // 0x002eb238
extern "C" u32 __h18_call_002eb300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002eb300"); // 0x002eb300
extern "C" u32 __h18_call_002eb39c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002eb39c"); // 0x002eb39c
extern "C" u32 __h18_call_0035a220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0035a220"); // 0x0035a220
extern "C" u32 __h18_call_0035a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0035a270"); // 0x0035a270
extern "C" u32 __h18_call_003ddffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddffc"); // 0x003ddffc



extern "C" u32 __h18_call_0010f72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f72c"); // 0x0010f72c
extern "C" u32 __h18_call_0010f73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f73c"); // 0x0010f73c
extern "C" u32 __h18_call_0010f7a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f7a4"); // 0x0010f7a4
extern "C" u32 __h18_call_0010f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f878"); // 0x0010f878
extern "C" u32 __h18_call_0010f888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f888"); // 0x0010f888
extern "C" u32 __h18_call_0010f8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f8dc"); // 0x0010f8dc
extern "C" u32 __h18_call_0010f9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f9bc"); // 0x0010f9bc
extern "C" u32 __h18_call_0010f9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f9f0"); // 0x0010f9f0
extern "C" u32 __h18_call_0010ffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ffac"); // 0x0010ffac
extern "C" u32 __h18_call_001c3500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001c3500"); // 0x001c3500
extern "C" u32 __h18_call_00207f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00207f84"); // 0x00207f84
extern "C" u32 __h18_call_002227dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002227dc"); // 0x002227dc
extern "C" u32 __h18_call_002272d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_002272d0"); // 0x002272d0
extern "C" u32 __h18_call_0022737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022737c"); // 0x0022737c
extern "C" u32 __h18_call_00227394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227394"); // 0x00227394
extern "C" u32 __h18_call_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022a4ec"); // 0x0022a4ec
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_002353e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002353e8"); // 0x002353e8
extern "C" u32 __h18_call_00239098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239098"); // 0x00239098
extern "C" u32 __h18_call_00239564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239564"); // 0x00239564
extern "C" u32 __h18_call_00239b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b84"); // 0x00239b84
extern "C" u32 __h18_call_00240e1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00240e1c"); // 0x00240e1c
extern "C" u32 __h18_call_00248790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248790"); // 0x00248790
extern "C" u32 __h18_call_0024f07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f07c"); // 0x0024f07c
extern "C" u32 __h18_call_002544fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002544fc"); // 0x002544fc
extern "C" u32 __h18_call_00254514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254514"); // 0x00254514
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_00259a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a54"); // 0x00259a54
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_00263408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_00263408"); // 0x00263408
extern "C" u32 __h18_call_002639f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_Init"); // 0x002639f4
extern "C" u32 __h18_call_00269e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00269e34"); // 0x00269e34
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_0026e85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026e85c"); // 0x0026e85c
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_0027de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de00"); // 0x0027de00
extern "C" u32 __h18_call_0027f3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0027f3d4"); // 0x0027f3d4
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_0028753c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028753c"); // 0x0028753c
extern "C" u32 __h18_call_0028756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028756c"); // 0x0028756c
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897fc"); // 0x002897fc
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_0028a210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a210"); // 0x0028a210
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028dc54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028dc54"); // 0x0028dc54
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00295f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f04"); // 0x00295f04
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029ba58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ba58"); // 0x0029ba58
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_0029fcac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fcac"); // 0x0029fcac
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a9414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a9414"); // 0x002a9414
extern "C" u32 __h18_call_002b2808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b2808"); // 0x002b2808
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf0a8"); // 0x002bf0a8
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c23e4"); // 0x002c23e4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c3b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c3b1c"); // 0x002c3b1c
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002cd9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cd9f4"); // 0x002cd9f4
extern "C" u32 __h18_call_002d9150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d9150"); // 0x002d9150
extern "C" u32 __h18_call_002fca44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fca44"); // 0x002fca44
extern "C" u32 __h18_call_00324154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00324154"); // 0x00324154
extern "C" u32 __h18_call_00363a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363a90"); // 0x00363a90
extern "C" u32 __h18_call_003bb2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bb2cc"); // 0x003bb2cc
extern "C" u32 __h18_call_003bb410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bb410"); // 0x003bb410
extern "C" u32 __h18_call_003bb980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003bb980"); // 0x003bb980
extern "C" u32 __h18_call_003bbd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bbd14"); // 0x003bbd14
extern "C" u32 __h18_call_003c8d38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8d38"); // 0x003c8d38
extern "C" u32 __h18_call_003e476c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e476c"); // 0x003e476c
extern "C" u32 __h18_call_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e971c"); // 0x003e971c


// Batch 44 A: exact raw code.bin wrappers; semantics are not reconstructed.

// DECOMP_FUNC(0x003065a0, 1232)
// Capstone ARM: 307 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void func_003065a0() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff1, 0xed2d8b02, 0xe24dd010, 0xe59d0018\n"
        ".word 0xe59d1018, 0xe280003c, 0xe8900081, 0xe5912034\n"
        ".word 0xe5908004, 0xe5973034, 0xe1520003, 0x9a000001\n"
        ".word 0xe3530000, 0x1a000121, 0xe5905000, 0xe2871024\n"
        ".word 0xe1a00007, 0xebfd8cc2, 0xe1a01000, 0xe59d0018\n"
        ".word 0xeddf8ae4, 0xe59f3390, 0xed9f8ae4, 0xe5900030\n"
        ".word 0xe20090ff, 0xe1a02400, 0xe1a04c20, 0xe1a02c22\n"
        ".word 0xee014a10, 0xe1a0c800, 0xee012a90, 0xe1a0cc2c\n"
        ".word 0xee00ca10, 0xee009a90, 0xeef82a41, 0xe1a02401\n"
        ".word 0xeeb81a61, 0xe1a04801, 0xeeb82a40, 0xeef81a60\n"
        ".word 0xe1a0cc21, 0xe1a09c22, 0xe1a04c24, 0xe20120ff\n"
        ".word 0xee220aa8, 0xe1a00003, 0xee211a28, 0xe2801c01\n"
        ".word 0xee620a28, 0xee611aa8, 0xed830a44, 0xee002a10\n"
        ".word 0xed831a45, 0xee01ca10, 0xedc30a46, 0xedc31a47\n"
        ".word 0xee014a90, 0xee009a90, 0xeeb82a41, 0xeeb81a61\n"
        ".word 0xeef81a40, 0xeef80a60, 0xee220a28, 0xee211a28\n"
        ".word 0xee611aa8, 0xee600aa8, 0xec810a04, 0xedd00a44\n"
        ".word 0xed900a40, 0xee200a20, 0xed800a40, 0xed900a41\n"
        ".word 0xedd00a45, 0xee200a20, 0xed800a41, 0xed900a42\n"
        ".word 0xedd00a46, 0xee200a20, 0xed800a42, 0xedd00a47\n"
        ".word 0xed900a43, 0xee200a20, 0xed800a43, 0xed930a40\n"
        ".word 0xedd31a41, 0xe2830f42, 0xee200a08, 0xee611a88\n"
        ".word 0xecd00a02, 0xee202a88, 0xee211a08, 0xeebc0ac0\n"
        ".word 0xeefc0ae1, 0xe5979038, 0xe597a080, 0xe3a04000\n"
        ".word 0xe3590000, 0xee101a10, 0xee100a90, 0xeefc0ac2\n"
        ".word 0xeebc0ac1, 0xe200c0ff, 0xe1a00c01, 0xe180080c\n"
        ".word 0xee102a90, 0xee101a10, 0xe20220ff, 0xe20110ff\n"
        ".word 0xe1800402, 0xe1800001, 0x9a0000ad, 0xe1a02400\n"
        ".word 0xe1a01800, 0xe1a02c22, 0xe58d2004, 0xe1a02c20\n"
        ".word 0xe1a01c21, 0xe20000ff, 0xe58d000c, 0xe58d1008\n"
        ".word 0xe58d2000, 0xe5952000, 0xe152000a, 0x2a000080\n"
        ".word 0xe1a0300a, 0xe2871060, 0xe287003c, 0xebfd8c54\n"
        ".word 0xe1a02000, 0xe1a03400, 0xe1a01c22, 0xe1a00800\n"
        ".word 0xe20220ff, 0xe1a03c23, 0xee022a10, 0xe1a00c20\n"
        ".word 0xee001a90, 0xee013a10, 0xee010a90, 0xecdd2a04\n"
        ".word 0xeeb82a42, 0xeeb00a68, 0xeef80a60, 0xeeb81a41\n"
        ".word 0xeef81a61, 0xeeb84a44, 0xeef82a62, 0xeeb83a43\n"
        ".word 0xeef83a63, 0xe59f1190, 0xee222a00, 0xe3c630ff\n"
        ".word 0xee600a80, 0xee211a00, 0xee611a80, 0xee244a00\n"
        ".word 0xee622a80, 0xee233a00, 0xee633a80, 0xe281ce11\n"
        ".word 0xe2816c01, 0xeccc0a04, 0xe1a0200c, 0xe2810c01\n"
        ".word 0xe1a0b006, 0xecc62a04, 0xe6ffe074, 0xedd10a40\n"
        ".word 0xed9c1a00, 0xee600a81, 0xedc10a40, 0xedd00a01\n"
        ".word 0xed921a01, 0xee600a81, 0xedc00a01, 0xedd00a02\n"
        ".word 0xed921a02, 0xee600a81, 0xedc00a02, 0xed9c1a03\n"
        ".word 0xedd00a03, 0xee600a81, 0xedc00a03, 0xed962a03\n"
        ".word 0xe5980004, 0xecdb0a03, 0xee222a08, 0xe080220e\n"
        ".word 0xee600a88, 0xee612a08, 0xee611a88, 0xeebc1ae0\n"
        ".word 0xeefc0ae2, 0xee110a10, 0xeebc1ae1, 0xee10ca90\n"
        ".word 0xeefc0ac2, 0xe1a00c00, 0xe20c60ff, 0xe1800806\n"
        ".word 0xee111a10, 0xe201c0ff, 0xee101a90, 0xe180040c\n"
        ".word 0xe20110ff, 0xe1800001, 0xe6bf6f30, 0xe6bfcf30\n"
        ".word 0xe6bfbf30, 0xe6bf1f30, 0xe1a06826, 0xe1a00c2b\n"
        ".word 0xee000a90, 0xe1a0c42c, 0xe1a06406, 0xe1833000\n"
        ".word 0xe2066cff, 0xe3c33cff, 0xe1a0c80c, 0xe1833006\n"
        ".word 0xe20cc8ff, 0xe3c338ff, 0xeef80a60, 0xe183300c\n"
        ".word 0xe3c304ff, 0xe1806c01, 0xe1a00806, 0xe1a01406\n"
        ".word 0xe1a00c20, 0xee010a10, 0xe1a01c21, 0xee202a80\n"
        ".word 0xe1a03c26, 0xee001a90, 0xee013a90, 0xeeb81a41\n"
        ".word 0xeef82a60, 0xeef81a61, 0xee222a00, 0xee610a00\n"
        ".word 0xee221a80, 0xee611a80, 0xed822a00, 0xee600a80\n"
        ".word 0xee211a00, 0xee210a80, 0xed820a03, 0xe2822004\n"
        ".word 0xecc20a02, 0xea00001e, 0x3b808081, 0x004ea81c\n"
        ".word 0x437f0000, 0xe59f00d0, 0xe5983004, 0xe6ff1074\n"
        ".word 0xe5d02000, 0xe0831201, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a00, 0xe5d02001\n"
        ".word 0xee002a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a01, 0xe5d02002, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a02, 0xe5d00003\n"
        ".word 0xee000a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a03, 0xe2844001, 0xe1540009, 0xe285502c\n"
        ".word 0x3affff5b, 0xe59d0018, 0xe2803020, 0xe2802010\n"
        ".word 0xe1a01000, 0xe1a00008, 0xebffc5da, 0xe5d700b9\n"
        ".word 0xe3500000, 0xe1d801b2, 0x13800c01, 0x03c00c01\n"
        ".word 0xe1c801b2, 0xe5970028, 0xe28dd010, 0xecbd8b02\n"
        ".word 0xe6ff1070, 0xe1a00008, 0xe8bd4ff8, 0xeafd2367\n"
        ".word 0xe28dd010, 0xecbd8b02, 0xe8bd8ff8, 0x00472560\n"
    );
}

// DECOMP_FUNC(0x003073d8, 1232)
// Capstone ARM: 307 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void func_003073d8() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff1, 0xed2d8b02, 0xe24dd010, 0xe59d0018\n"
        ".word 0xe59d1018, 0xe280003c, 0xe8900081, 0xe5912034\n"
        ".word 0xe5908004, 0xe5973034, 0xe1520003, 0x9a000001\n"
        ".word 0xe3530000, 0x1a000121, 0xe5905000, 0xe2871024\n"
        ".word 0xe1a00007, 0xebfd8934, 0xe1a01000, 0xe59d0018\n"
        ".word 0xeddf8ae4, 0xe59f3390, 0xed9f8ae4, 0xe5900030\n"
        ".word 0xe20090ff, 0xe1a02400, 0xe1a04c20, 0xe1a02c22\n"
        ".word 0xee014a10, 0xe1a0c800, 0xee012a90, 0xe1a0cc2c\n"
        ".word 0xee00ca10, 0xee009a90, 0xeef82a41, 0xe1a02401\n"
        ".word 0xeeb81a61, 0xe1a04801, 0xeeb82a40, 0xeef81a60\n"
        ".word 0xe1a0cc21, 0xe1a09c22, 0xe1a04c24, 0xe20120ff\n"
        ".word 0xee220aa8, 0xe1a00003, 0xee211a28, 0xe2801c01\n"
        ".word 0xee620a28, 0xee611aa8, 0xed830a44, 0xee002a10\n"
        ".word 0xed831a45, 0xee01ca10, 0xedc30a46, 0xedc31a47\n"
        ".word 0xee014a90, 0xee009a90, 0xeeb82a41, 0xeeb81a61\n"
        ".word 0xeef81a40, 0xeef80a60, 0xee220a28, 0xee211a28\n"
        ".word 0xee611aa8, 0xee600aa8, 0xec810a04, 0xedd00a44\n"
        ".word 0xed900a40, 0xee200a20, 0xed800a40, 0xed900a41\n"
        ".word 0xedd00a45, 0xee200a20, 0xed800a41, 0xed900a42\n"
        ".word 0xedd00a46, 0xee200a20, 0xed800a42, 0xedd00a47\n"
        ".word 0xed900a43, 0xee200a20, 0xed800a43, 0xed930a40\n"
        ".word 0xedd31a41, 0xe2830f42, 0xee200a08, 0xee611a88\n"
        ".word 0xecd00a02, 0xee202a88, 0xee211a08, 0xeebc0ac0\n"
        ".word 0xeefc0ae1, 0xe5979038, 0xe597a080, 0xe3a04000\n"
        ".word 0xe3590000, 0xee101a10, 0xee100a90, 0xeefc0ac2\n"
        ".word 0xeebc0ac1, 0xe200c0ff, 0xe1a00c01, 0xe180080c\n"
        ".word 0xee102a90, 0xee101a10, 0xe20220ff, 0xe20110ff\n"
        ".word 0xe1800402, 0xe1800001, 0x9a0000ad, 0xe1a02400\n"
        ".word 0xe1a01800, 0xe1a02c22, 0xe58d2004, 0xe1a02c20\n"
        ".word 0xe1a01c21, 0xe20000ff, 0xe58d000c, 0xe58d1008\n"
        ".word 0xe58d2000, 0xe5952000, 0xe152000a, 0x2a000080\n"
        ".word 0xe1a0300a, 0xe2871060, 0xe287003c, 0xebfd88c6\n"
        ".word 0xe1a02000, 0xe1a03400, 0xe1a01c22, 0xe1a00800\n"
        ".word 0xe20220ff, 0xe1a03c23, 0xee022a10, 0xe1a00c20\n"
        ".word 0xee001a90, 0xee013a10, 0xee010a90, 0xecdd2a04\n"
        ".word 0xeeb82a42, 0xeeb00a68, 0xeef80a60, 0xeeb81a41\n"
        ".word 0xeef81a61, 0xeeb84a44, 0xeef82a62, 0xeeb83a43\n"
        ".word 0xeef83a63, 0xe59f1190, 0xee222a00, 0xe3c630ff\n"
        ".word 0xee600a80, 0xee211a00, 0xee611a80, 0xee244a00\n"
        ".word 0xee622a80, 0xee233a00, 0xee633a80, 0xe281ce11\n"
        ".word 0xe2816c01, 0xeccc0a04, 0xe1a0200c, 0xe2810c01\n"
        ".word 0xe1a0b006, 0xecc62a04, 0xe6ffe074, 0xedd10a40\n"
        ".word 0xed9c1a00, 0xee600a81, 0xedc10a40, 0xedd00a01\n"
        ".word 0xed921a01, 0xee600a81, 0xedc00a01, 0xedd00a02\n"
        ".word 0xed921a02, 0xee600a81, 0xedc00a02, 0xed9c1a03\n"
        ".word 0xedd00a03, 0xee600a81, 0xedc00a03, 0xed962a03\n"
        ".word 0xe5980004, 0xecdb0a03, 0xee222a08, 0xe080220e\n"
        ".word 0xee600a88, 0xee612a08, 0xee611a88, 0xeebc1ae0\n"
        ".word 0xeefc0ae2, 0xee110a10, 0xeebc1ae1, 0xee10ca90\n"
        ".word 0xeefc0ac2, 0xe1a00c00, 0xe20c60ff, 0xe1800806\n"
        ".word 0xee111a10, 0xe201c0ff, 0xee101a90, 0xe180040c\n"
        ".word 0xe20110ff, 0xe1800001, 0xe6bf6f30, 0xe6bfcf30\n"
        ".word 0xe6bfbf30, 0xe6bf1f30, 0xe1a06826, 0xe1a00c2b\n"
        ".word 0xee000a90, 0xe1a0c42c, 0xe1a06406, 0xe1833000\n"
        ".word 0xe2066cff, 0xe3c33cff, 0xe1a0c80c, 0xe1833006\n"
        ".word 0xe20cc8ff, 0xe3c338ff, 0xeef80a60, 0xe183300c\n"
        ".word 0xe3c304ff, 0xe1806c01, 0xe1a00806, 0xe1a01406\n"
        ".word 0xe1a00c20, 0xee010a10, 0xe1a01c21, 0xee202a80\n"
        ".word 0xe1a03c26, 0xee001a90, 0xee013a90, 0xeeb81a41\n"
        ".word 0xeef82a60, 0xeef81a61, 0xee222a00, 0xee610a00\n"
        ".word 0xee221a80, 0xee611a80, 0xed822a00, 0xee600a80\n"
        ".word 0xee211a00, 0xee210a80, 0xed820a03, 0xe2822004\n"
        ".word 0xecc20a02, 0xea00001e, 0x3b808081, 0x004ea81c\n"
        ".word 0x437f0000, 0xe59f00d0, 0xe5983004, 0xe6ff1074\n"
        ".word 0xe5d02000, 0xe0831201, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a00, 0xe5d02001\n"
        ".word 0xee002a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a01, 0xe5d02002, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a02, 0xe5d00003\n"
        ".word 0xee000a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a03, 0xe2844001, 0xe1540009, 0xe2855030\n"
        ".word 0x3affff5b, 0xe59d0018, 0xe2803020, 0xe2802010\n"
        ".word 0xe1a01000, 0xe1a00008, 0xebffc24c, 0xe5d700b9\n"
        ".word 0xe3500000, 0xe1d801b2, 0x13800c01, 0x03c00c01\n"
        ".word 0xe1c801b2, 0xe5970028, 0xe28dd010, 0xecbd8b02\n"
        ".word 0xe6ff1070, 0xe1a00008, 0xe8bd4ff8, 0xeafd1fd9\n"
        ".word 0xe28dd010, 0xecbd8b02, 0xe8bd8ff8, 0x00472560\n"
    );
}

// DECOMP_FUNC(0x00316698, 1232)
// Capstone ARM: 307 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void func_00316698() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff1, 0xed2d8b02, 0xe24dd010, 0xe59d0018\n"
        ".word 0xe59d1018, 0xe280003c, 0xe8900081, 0xe5912034\n"
        ".word 0xe5908004, 0xe5973034, 0xe1520003, 0x9a000001\n"
        ".word 0xe3530000, 0x1a000121, 0xe5905000, 0xe2871024\n"
        ".word 0xe1a00007, 0xebfd4c84, 0xe1a01000, 0xe59d0018\n"
        ".word 0xeddf8ae4, 0xe59f3390, 0xed9f8ae4, 0xe5900030\n"
        ".word 0xe20090ff, 0xe1a02400, 0xe1a04c20, 0xe1a02c22\n"
        ".word 0xee014a10, 0xe1a0c800, 0xee012a90, 0xe1a0cc2c\n"
        ".word 0xee00ca10, 0xee009a90, 0xeef82a41, 0xe1a02401\n"
        ".word 0xeeb81a61, 0xe1a04801, 0xeeb82a40, 0xeef81a60\n"
        ".word 0xe1a0cc21, 0xe1a09c22, 0xe1a04c24, 0xe20120ff\n"
        ".word 0xee220aa8, 0xe1a00003, 0xee211a28, 0xe2801c01\n"
        ".word 0xee620a28, 0xee611aa8, 0xed830a44, 0xee002a10\n"
        ".word 0xed831a45, 0xee01ca10, 0xedc30a46, 0xedc31a47\n"
        ".word 0xee014a90, 0xee009a90, 0xeeb82a41, 0xeeb81a61\n"
        ".word 0xeef81a40, 0xeef80a60, 0xee220a28, 0xee211a28\n"
        ".word 0xee611aa8, 0xee600aa8, 0xec810a04, 0xedd00a44\n"
        ".word 0xed900a40, 0xee200a20, 0xed800a40, 0xed900a41\n"
        ".word 0xedd00a45, 0xee200a20, 0xed800a41, 0xed900a42\n"
        ".word 0xedd00a46, 0xee200a20, 0xed800a42, 0xedd00a47\n"
        ".word 0xed900a43, 0xee200a20, 0xed800a43, 0xed930a40\n"
        ".word 0xedd31a41, 0xe2830f42, 0xee200a08, 0xee611a88\n"
        ".word 0xecd00a02, 0xee202a88, 0xee211a08, 0xeebc0ac0\n"
        ".word 0xeefc0ae1, 0xe5979038, 0xe597a080, 0xe3a04000\n"
        ".word 0xe3590000, 0xee101a10, 0xee100a90, 0xeefc0ac2\n"
        ".word 0xeebc0ac1, 0xe200c0ff, 0xe1a00c01, 0xe180080c\n"
        ".word 0xee102a90, 0xee101a10, 0xe20220ff, 0xe20110ff\n"
        ".word 0xe1800402, 0xe1800001, 0x9a0000ad, 0xe1a02400\n"
        ".word 0xe1a01800, 0xe1a02c22, 0xe58d2004, 0xe1a02c20\n"
        ".word 0xe1a01c21, 0xe20000ff, 0xe58d000c, 0xe58d1008\n"
        ".word 0xe58d2000, 0xe5952000, 0xe152000a, 0x2a000080\n"
        ".word 0xe1a0300a, 0xe2871060, 0xe287003c, 0xebfd4c16\n"
        ".word 0xe1a02000, 0xe1a03400, 0xe1a01c22, 0xe1a00800\n"
        ".word 0xe20220ff, 0xe1a03c23, 0xee022a10, 0xe1a00c20\n"
        ".word 0xee001a90, 0xee013a10, 0xee010a90, 0xecdd2a04\n"
        ".word 0xeeb82a42, 0xeeb00a68, 0xeef80a60, 0xeeb81a41\n"
        ".word 0xeef81a61, 0xeeb84a44, 0xeef82a62, 0xeeb83a43\n"
        ".word 0xeef83a63, 0xe59f1190, 0xee222a00, 0xe3c630ff\n"
        ".word 0xee600a80, 0xee211a00, 0xee611a80, 0xee244a00\n"
        ".word 0xee622a80, 0xee233a00, 0xee633a80, 0xe281ce11\n"
        ".word 0xe2816c01, 0xeccc0a04, 0xe1a0200c, 0xe2810c01\n"
        ".word 0xe1a0b006, 0xecc62a04, 0xe6ffe074, 0xedd10a40\n"
        ".word 0xed9c1a00, 0xee600a81, 0xedc10a40, 0xedd00a01\n"
        ".word 0xed921a01, 0xee600a81, 0xedc00a01, 0xedd00a02\n"
        ".word 0xed921a02, 0xee600a81, 0xedc00a02, 0xed9c1a03\n"
        ".word 0xedd00a03, 0xee600a81, 0xedc00a03, 0xed962a03\n"
        ".word 0xe5980004, 0xecdb0a03, 0xee222a08, 0xe080220e\n"
        ".word 0xee600a88, 0xee612a08, 0xee611a88, 0xeebc1ae0\n"
        ".word 0xeefc0ae2, 0xee110a10, 0xeebc1ae1, 0xee10ca90\n"
        ".word 0xeefc0ac2, 0xe1a00c00, 0xe20c60ff, 0xe1800806\n"
        ".word 0xee111a10, 0xe201c0ff, 0xee101a90, 0xe180040c\n"
        ".word 0xe20110ff, 0xe1800001, 0xe6bf6f30, 0xe6bfcf30\n"
        ".word 0xe6bfbf30, 0xe6bf1f30, 0xe1a06826, 0xe1a00c2b\n"
        ".word 0xee000a90, 0xe1a0c42c, 0xe1a06406, 0xe1833000\n"
        ".word 0xe2066cff, 0xe3c33cff, 0xe1a0c80c, 0xe1833006\n"
        ".word 0xe20cc8ff, 0xe3c338ff, 0xeef80a60, 0xe183300c\n"
        ".word 0xe3c304ff, 0xe1806c01, 0xe1a00806, 0xe1a01406\n"
        ".word 0xe1a00c20, 0xee010a10, 0xe1a01c21, 0xee202a80\n"
        ".word 0xe1a03c26, 0xee001a90, 0xee013a90, 0xeeb81a41\n"
        ".word 0xeef82a60, 0xeef81a61, 0xee222a00, 0xee610a00\n"
        ".word 0xee221a80, 0xee611a80, 0xed822a00, 0xee600a80\n"
        ".word 0xee211a00, 0xee210a80, 0xed820a03, 0xe2822004\n"
        ".word 0xecc20a02, 0xea00001e, 0x3b808081, 0x004ea81c\n"
        ".word 0x437f0000, 0xe59f00d0, 0xe5983004, 0xe6ff1074\n"
        ".word 0xe5d02000, 0xe0831201, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a00, 0xe5d02001\n"
        ".word 0xee002a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a01, 0xe5d02002, 0xee002a10, 0xeeb80a40\n"
        ".word 0xee200a28, 0xee200a28, 0xed810a02, 0xe5d00003\n"
        ".word 0xee000a10, 0xeeb80a40, 0xee200a28, 0xee200a28\n"
        ".word 0xed810a03, 0xe2844001, 0xe1540009, 0xe2855030\n"
        ".word 0x3affff5b, 0xe59d0018, 0xe2803020, 0xe2802010\n"
        ".word 0xe1a01000, 0xe1a00008, 0xebff859c, 0xe5d700b9\n"
        ".word 0xe3500000, 0xe1d801b2, 0x13800c01, 0x03c00c01\n"
        ".word 0xe1c801b2, 0xe5970028, 0xe28dd010, 0xecbd8b02\n"
        ".word 0xe6ff1070, 0xe1a00008, 0xe8bd4ff8, 0xeafce329\n"
        ".word 0xe28dd010, 0xecbd8b02, 0xe8bd8ff8, 0x00472560\n"
    );
}

// DECOMP_FUNC(0x00189b24, 1248)
// Capstone ARM: 308 instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00189b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00189b24");
extern "C" u32 __h18_lift_00189b24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r1 = 0xc6u;
    r9 = 0x0u;
    r8 = r9;
    r0 = 0x43dd50u;
    r7 = _cfg_rd32(r0);
    r0 = (r7) + (0x400u);
    r0 = (r0) + (0x2c4u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r7) + (0x700u);
    r1 = 0x1f4u;
    r0 = (r0) + (0x8au);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r5 = 0x0u;
    r11 = (r7) + (0x500u);
    goto L_00189b78;
L_00189b6c:;
    r0 = 0x15eu;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (C) { goto L_00189b90; }
L_00189b78:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0029923c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189d6c; }
L_00189b90:;
    r0 = 0x15eu;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_00189bd8; }
    r0 = r5;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189d6c; }
    r0 = 0x7u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189bd8; }
    r0 = 0x214u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189d6c; }
L_00189bd8:;
    r0 = r5;
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189c00; }
    r0 = (r7) + ((r9 << 1u));
    r0 = (r0) + (0x600u);
    r9 = (r9) + (0x1u);
    _cfg_wr16((r0 + 0xc4u), r5);
    goto L_00189d6c;
L_00189c00:;
    r0 = _cfg_rd8((r11 + 0xf1u));
    r10 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00189d5c; }
    r0 = r5;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_00189d6c; }
    r0 = _cfg_rd8((r6 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_00189d6c; }
L_00189c34:;
    r2 = sp;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002990dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189c84; }
    r0 = r5;
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189c78; }
    r0 = r5;
    r0 = __h18_call_0029909c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189d6c; }
L_00189c78:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00189d6c; }
L_00189c84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00189c34; }
    r0 = r5;
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00189d54; }
    r0 = 0x19cu;
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00189d6c; }
    r0 = _cfg_rd8s((r11 + 0xf8u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00189d6c; case 1u: goto L_00189cfc; case 2u: goto L_00189d38; case 3u: goto L_00189d38; case 4u: goto L_00189d38; case 5u: goto L_00189d38; case 6u: goto L_00189d38; case 7u: goto L_00189d38; case 8u: goto L_00189d38; case 9u: goto L_00189d10; case 10u: goto L_00189d24; case 11u: goto L_00189d24; case 12u: goto L_00189d24; case 13u: goto L_00189d24; default: break; } }
    goto L_00189d38;
L_00189cfc:;
    r0 = 0x19cu;
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00189d6c; }
    goto L_00189d54;
L_00189d10:;
    r0 = 0x1aeu;
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00189d6c; }
    goto L_00189d54;
L_00189d24:;
    r0 = 0x1aeu;
    r0 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00189d6c; }
    goto L_00189d54;
L_00189d38:;
    r0 = (r6) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x9cu));
    r0 = _cfg_rd16((r0 + 0xaeu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r10 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00189d6c; }
L_00189d54:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00189d6c; }
L_00189d5c:;
    r0 = (r7) + ((r8 << 1u));
    r0 = (r0) + (0x700u);
    r8 = (r8) + (0x1u);
    _cfg_wr16((r0 + 0x8au), r5);
L_00189d6c:;
    r0 = (r5) + (0x1u);
    r5 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r5, 0x190u, N, Z, C, V);
    if (!C) { goto L_00189b6c; }
    r3 = 0x1e15ecu;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = 0x2u;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r4 = 0x1u;
    r0 = (r7) + (0x400u);
    r0 = (r0) + (0x1fcu);
    r3 = r4;
    r2 = 0xau;
    r1 = r9;
    r6 = r0;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = 0x1u;
    r2 = 0xau;
    r1 = r8;
    r0 = (r7) + (0x660u);
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0032acb8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00189e2c; }
L_00189dec:;
    r0 = (r7) + ((r4 << 1u));
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0xc4u));
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189e20; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00189e2c;
L_00189e20:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (N != V) { goto L_00189dec; }
L_00189e2c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00189e90; }
L_00189e38:;
    r0 = (r7) + ((r4 << 1u));
    r5 = (r0) + (0x700u);
    r0 = _cfg_rd16((r5 + 0x8au));
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00189e84; }
    r0 = _cfg_rd16((r5 + 0x8au));
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x6u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00189e84; }
    r1 = r4;
    r0 = (r7) + (0x660u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00189e90;
L_00189e84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00189e38; }
L_00189e90:;
    r0 = _cfg_rd8((r11 + 0xf1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00189fec; }
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    r0 = (r0) + (r5);
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00189efc; }
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r5 = (r5) + (r0);
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00189f14; }
L_00189efc:;
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    _cfg_wr32(r0, r4);
L_00189f14:;
    r0 = 0x0u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r6;
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x1u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (r5);
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00189fa0; }
    r0 = 0x1u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = (r7) + (0x660u);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r5 = (r5) + (r0);
    r0 = (r7) + (0x660u);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00189fb8; }
L_00189fa0:;
    r0 = 0x1u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = 0x1u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    _cfg_wr32(r0, r4);
L_00189fb8:;
    r0 = 0x1u;
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (r7) + (0x660u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00299034(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    sp = (sp) + (0x14u);
    r0 = (r7) + (0x660u);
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
    return __h18_call_0029d8c0(r0, r1, r2, r3);
L_00189fec:;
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

// DECOMP_FUNC(0x0031172c, 1308)
// Capstone ARM: 324 instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0031172c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031172c");
extern "C" u32 __h18_lift_0031172c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x84u);
    r4 = 0x0u;
    r10 = 0x64u;
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r6 = (r5) + (0x9000u);
    r6 = (r6) + (0x570u);
    r2 = (r1) + (0x9400u);
    r12 = _cfg_rd32(r6);
    r0 = (r1) + (0x9400u);
    r3 = (r1) + (0x9000u);
    (void)_cfg_sub_f(r12, 0xau, N, Z, C, V);
    r2 = (r2) + (0x16cu);
    r0 = (r0) + (0x2cu);
    r3 = (r3) + (0x3dcu);
    if (Z) { goto L_00311a14; }
    if (N == V) { goto L_003117b0; }
    r0 = 0x43dd68u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r9 = 0xau;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x9400u);
    r0 = (r0) + (0x174u);
    if (Z) { goto L_003117dc; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_003118b8; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { goto L_00311918; }
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00311c30; }
    goto L_00311980;
L_003117b0:;
    (void)_cfg_sub_f(r12, 0xbu, N, Z, C, V);
    if (Z) { goto L_00311ae0; }
    (void)_cfg_sub_f(r12, 0xcu, N, Z, C, V);
    if (Z) { goto L_00311b40; }
    (void)_cfg_sub_f(r12, 0xdu, N, Z, C, V);
    if (Z) { goto L_00311ba4; }
    (void)_cfg_sub_f(r12, 0x64u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8(r2, r4); }
    if (Z) { goto L_00311c34; }
    goto L_00311c30;
L_003117dc:;
    r1 = 0x95c4u;
    r10 = 0x1u;
    _cfg_wr8(r2, r10);
    r2 = (~(0x0u));
    _cfg_wr8((r1 + r5), r4);
    r1 = 0x50u;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r8 = 0x0u;
    /* nop */
    r0 = __h18_call_00324154(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0x45au; }
    r4 = 0x0u;
    if (!C || Z) { goto L_00311a0c; }
L_00311814:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_00248790(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00311894; }
    r1 = _cfg_rd16(r0);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003c8d38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00311894; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r1 = (r4) + ((r1 >> 29u));
    r2 = (r1) & ~(0x7u);
    r0 = (r0) + (_cfg_asr32(r1, 3u));
    r2 = (r4) - (r2);
    r1 = _cfg_rd8((r0 + 0x35u));
    r0 = (r0 + 0x35u);
    r2 = ((r2) >= 32u ? 0u : ((r10) << ((r2) & 31u)));
    _cfg_logic_f((r1) & (r2), N, Z);
    if (Z) { r1 = (r1) | (r2); }
    if (Z) { _cfg_wr8(r0, r1); }
    if (!Z) { goto L_00311894; }
    r0 = (r5) + (r8);
    r0 = (r0) + (0x9400u);
    r0 = (r0) + (0x174u);
    r2 = 0x1u;
    _cfg_wr8(r0, r4);
    r8 = (r8) + (0x1u);
    r1 = r2;
    r0 = r11;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_00311894:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_00311814; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00311a0c; }
L_003118a8:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    goto L_00311c30;
L_003118b8:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    _cfg_wr32(sp, r4);
    r12 = _cfg_rd32((r5 + 0x424u));
    r2 = r0;
    r3 = 0x5u;
    r1 = 0x1u;
    r0 = r12;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00311c30; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003118a8;
L_00311918:;
    r1 = 0x95c4u;
    r1 = _cfg_rd8s((r1 + r5));
    r0 = _cfg_rd8s((r1 + r0));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00248790(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16(r4);
    r1 = 0x1u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003118a8;
L_00311980:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    _cfg_wr32(sp, r4);
    r12 = _cfg_rd32((r5 + 0x424u));
    r2 = r0;
    r3 = 0x7u;
    r1 = 0x2u;
    r0 = r12;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00311c30; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = 0x95c4u;
    r1 = r0;
    r0 = _cfg_rd8((r0 + r5));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x50u, N, Z, C, V);
    _cfg_wr8((r1 + r5), r0);
    if (N == V) { goto L_00311a0c; }
    r1 = (r5) + (0x9400u);
    r1 = (r1) + (0x174u);
    r0 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x2u; }
    if (N == V) { goto L_00311ad8; }
L_00311a0c:;
    _cfg_wr32(r6, r9);
    goto L_00311c30;
L_00311a14:;
    _cfg_wr32(r0, r4);
    r9 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x50u;
    r0 = r3;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r1 = (r5) + (0x9000u);
    r0 = _cfg_rd32(r5);
    r1 = (r1) + (0x33cu);
    r0 = __h18_call_0029fcac(r0, r1, r2, r3);
    r8 = (r5) + (0x9300u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    _cfg_wr16((r8 + 0x38u), r0);
    if (Z || (N != V)) { goto L_00311c2c; }
L_00311a50:;
    r0 = (r5) + ((r4 << 1u));
    r7 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r7 + 0x3cu));
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00311ab8; }
    r0 = _cfg_rd16((r7 + 0x3cu));
    r0 = __h18_call_002cd9f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00311ab8; }
    r1 = _cfg_rd16((r7 + 0x3cu));
    r0 = _cfg_rd32(r5);
    r2 = sp;
    r0 = __h18_call_0029ba58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00311ab8; }
    r0 = _cfg_rd16((r7 + 0x3cu));
    r1 = (r5) + (r9);
    r1 = (r1) + (0x9000u);
    r9 = (r9) + (0x1u);
    _cfg_wr8((r1 + 0x3dcu), r0);
    r0 = _cfg_rd16((r7 + 0x3cu));
    r0 = __h18_call_002d9150(r0, r1, r2, r3);
L_00311ab8:;
    r0 = _cfg_rd16((r8 + 0x38u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00311a50; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32(r6); }
    if (!Z && (N == V)) { r0 = (r0) + (0x1u); }
    if (Z || (N != V)) { goto L_00311c2c; }
L_00311ad8:;
    _cfg_wr32(r6, r0);
    goto L_00311c30;
L_00311ae0:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    _cfg_wr32(sp, r4);
    r12 = _cfg_rd32((r5 + 0x424u));
    r2 = r0;
    r3 = 0x5u;
    r1 = 0x3u;
    r0 = r12;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00311c30; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x1u);
    goto L_00311ad8;
L_00311b40:;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8s((r0 + r3));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r0 + 0x1au));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x1au));
    r1 = 0x1u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003118a8;
L_00311ba4:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    _cfg_wr32(sp, r4);
    r12 = _cfg_rd32((r5 + 0x424u));
    r2 = r0;
    r3 = 0x7u;
    r1 = 0x4u;
    r0 = r12;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00311c30; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = (r5) + (0x9400u);
    r1 = (r1) + (0x2cu);
    r0 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x50u, N, Z, C, V);
    _cfg_wr32(r1, r0);
    if (N == V) { goto L_00311c2c; }
    r1 = (r5) + (0x9000u);
    r1 = (r1) + (0x3dcu);
    r0 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0xcu; }
    if (N == V) { goto L_00311ad8; }
L_00311c2c:;
    _cfg_wr32(r6, r10);
L_00311c30:;
    r0 = 0x0u;
L_00311c34:;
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
    return r0;
}

// DECOMP_FUNC(0x0023bcfc, 1328)
// Capstone ARM: 326 instructions through unconditional pop; 24 trailing data bytes.
extern "C" __attribute__((naked)) void func_0023bcfc() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe24dd05c, 0xe1a08000, 0xe1a03001\n"
        ".word 0xe3a02000, 0xe59fc4fc, 0xe59f04fc, 0xe59f54fc\n"
        ".word 0xe5a1c004, 0xe2816004, 0xe2811008, 0xe28d7024\n"
        ".word 0xe8810005, 0xe2811004, 0xe0854840, 0xe58d1004\n"
        ".word 0xe2810004, 0xe8870048, 0xe1a01002, 0xe4805004\n"
        ".word 0xe59fc4cc, 0xe8a00014, 0xe2803008, 0xe3a05000\n"
        ".word 0xe59cc000, 0xe58d3048, 0xe280300c, 0xe58d3030\n"
        ".word 0xe480c004, 0xe58d004c, 0xe5802004, 0xe2803008\n"
        ".word 0xe280000c, 0xe1a06005, 0xe58d3034, 0xe58dc050\n"
        ".word 0xe0662186, 0xe088c202, 0xe5bc2160, 0xe3520000\n"
        ".word 0x0a000075, 0xe3a02000, 0xe1a03002, 0xe1a07002\n"
        ".word 0xe3a04001, 0xe2855001, 0xe58d2008, 0xe58d200c\n"
        ".word 0xe08c9002, 0xe5d99004, 0xe2499002, 0xe359000e\n"
        ".word 0x379ff109, 0xea000016, 0x0023be0c, 0x0023be20\n"
        ".word 0x0023be30, 0x0023be30, 0x0023be0c, 0x0023be20\n"
        ".word 0x0023be30, 0x0023be30, 0x0023be0c, 0x0023be20\n"
        ".word 0x0023be30, 0x0023be30, 0x0023be0c, 0x0023be20\n"
        ".word 0xe3540002, 0xe2833001, 0xe3c33001, 0xb3a04002\n"
        ".word 0xea000003, 0xe3540004, 0xe2833003, 0xe3c33003\n"
        ".word 0xb3a04004, 0xe08c9102, 0xe58d9044, 0xe5999010\n"
        ".word 0xe3590000, 0x0a00003c, 0xe59da044, 0xe0833009\n"
        ".word 0xe59aa040, 0xe35a0000, 0xe1a0afc2, 0xba000027\n"
        ".word 0xe082beaa, 0xe28d9008, 0xe1a0a1cb, 0xe3cbb007\n"
        ".word 0xe042b00b, 0xe7b9a10a, 0xe1a0b10b, 0xe18aab11\n"
        ".word 0xe589a000, 0xe1a09fc1, 0xe08ca002, 0xe0819ea9\n"
        ".word 0xe5dab004, 0xe1a0a1c9, 0xe3c9e007, 0xe59d9048\n"
        ".word 0xe089910a, 0xe041a00e, 0xe599e000, 0xe1a0a10a\n"
        ".word 0xe18eba1b, 0xe589b000, 0xe3a0b00f, 0xe3c19007\n"
        ".word 0xe1a0ea1b, 0xe58d902c, 0xe59db004, 0xe2811001\n"
        ".word 0xe79b9009, 0xe1c9b00e, 0xe59d902c, 0xe59de004\n"
        ".word 0xe78eb009, 0xe59d9044, 0xe5999040, 0xe18bba19\n"
        ".word 0xe59d902c, 0xe59da004, 0xe78ab009, 0xea00000a\n"
        ".word 0xe082aeaa, 0xe3a0e00b, 0xe1a0b1ca, 0xe3caa007\n"
        ".word 0xe08ee129, 0xe28d9008, 0xe042a00a, 0xe7b9b10b\n"
        ".word 0xe1a0a10a, 0xe18baa1e, 0xe589a000, 0xe2822001\n"
        ".word 0xe352000c, 0xe2877001, 0x3affffa0, 0xe59d2050\n"
        ".word 0xe59cc000, 0xe0833004, 0xe2622000, 0xe2439001\n"
        ".word 0xe2444001, 0xe08c3182, 0xe1c92004, 0xe4803004\n"
        ".word 0xe1a03802, 0xe59d2008, 0xe4802004, 0xe1832e07\n"
        ".word 0xe59d300c, 0xe1822003, 0xe4802004, 0xe2866001\n"
        ".word 0xe356000c, 0x3affff81, 0xe0853085, 0xe59f2294\n"
        ".word 0xe1a03a03, 0xe2833602, 0xe1833002, 0xe59d204c\n"
        ".word 0xe3150001, 0xe5823000, 0x0a000001, 0xe3a02000\n"
        ".word 0xe4802004, 0xe59f6270, 0xe3a0c00b, 0xe3a04000\n"
        ".word 0xe3a07001, 0xe3a0500f, 0xe08c210c, 0xe0882102\n"
        ".word 0xe5f236a0, 0xe3530000, 0x0a00007d, 0xe8a00042\n"
        ".word 0xed920a03, 0xee103a10, 0xe3d39102, 0x0a000006\n"
        ".word 0xe1a09083, 0xe1a09c29, 0xe2499040, 0xe3590000\n"
        ".word 0xb1a03fa3, 0xb1a03b83, 0xba000004, 0xe1a0a483\n"
        ".word 0xe1a0bfa3, 0xe1a0382a, 0xe1833809, 0xe1833b8b\n"
        ".word 0xed920a04, 0xe1a03403, 0xe1a0ac23, 0xee103a10\n"
        ".word 0xe3d39102, 0x0a000006, 0xe1a09083, 0xe1a09c29\n"
        ".word 0xe2499040, 0xe3590000, 0xb1a03fa3, 0xb1a03b83\n"
        ".word 0xba000004, 0xe1a0b483, 0xe1a03fa3, 0xe1a0b82b\n"
        ".word 0xe18b9809, 0xe1893b83, 0xe18a3403, 0xe4803004\n"
        ".word 0xed920a03, 0xee103a10, 0xe3d39102, 0x0a000006\n"
        ".word 0xe1a09083, 0xe1a09c29, 0xe2499040, 0xe3590000\n"
        ".word 0xb1a03fa3, 0xb1a03b83, 0xba000004, 0xe1a0a483\n"
        ".word 0xe1a0bfa3, 0xe1a0382a, 0xe1833809, 0xe1833b8b\n"
        ".word 0xed920a02, 0xe1a09803, 0xee103a10, 0xe3d3a102\n"
        ".word 0x0a000006, 0xe1a0a083, 0xe1a0ac2a, 0xe24aa040\n"
        ".word 0xe35a0000, 0xb1a03fa3, 0xb1a03b83, 0xba000004\n"
        ".word 0xe1a0b483, 0xe1a03fa3, 0xe1a0b82b, 0xe18ba80a\n"
        ".word 0xe18a3b83, 0xe1a03423, 0xe6833019, 0xe4803004\n"
        ".word 0xed920a01, 0xee103a10, 0xe3d39102, 0x0a000006\n"
        ".word 0xe1a09083, 0xe1a09c29, 0xe2499040, 0xe3590000\n"
        ".word 0xb1a03fa3, 0xb1a03b83, 0xba000004, 0xe1a0a483\n"
        ".word 0xe1a03fa3, 0xe1a0a82a, 0xe18a9809, 0xe1893b83\n"
        ".word 0xed920a02, 0xe3c394ff, 0xee102a10, 0xe3d23102\n"
        ".word 0x0a000006, 0xe1a03082, 0xe1a03c23, 0xe2433040\n"
        ".word 0xe3530000, 0xb1a02fa2, 0xb1a02b82, 0xba000004\n"
        ".word 0xe1a0a482, 0xe1a02fa2, 0xe1a0a82a, 0xe18a3803\n"
        ".word 0xe1832b82, 0xe1892c02, 0xe8a00014, 0xe1a02fc1\n"
        ".word 0xe59d3004, 0xe0812ea2, 0xe3c22007, 0xe0833002\n"
        ".word 0xe0412002, 0xe5939000, 0xe1a02102, 0xe1c99215\n"
        ".word 0xe189221c, 0xe5832000, 0xe59d2030, 0xe2813010\n"
        ".word 0xe2811001, 0xe5922000, 0xe1823317, 0xe59d2030\n"
        ".word 0xe5823000, 0xe25cc001, 0x5affff7a, 0xe3a0320f\n"
        ".word 0xe2412001, 0xe0833e01, 0xe59d1024, 0xe382c20a\n"
        ".word 0xe581c000, 0xe59d1028, 0xe5812000, 0xe59d1034\n"
        ".word 0xe5911000, 0xe1812003, 0xe59d1034, 0xe5812000\n"
        ".word 0xe28dd05c, 0xe8bd8ff0, 0x000b02b9, 0x00010242\n"
        ".word 0x000f02bb, 0x0044e670, 0x800f0200, 0x803f0232\n"
    );
}

// DECOMP_FUNC(0x00341c74, 1356)
// Capstone ARM: 328 instructions through unconditional pop; 44 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00341c74() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d41f0, 0xe1a05000, 0xe5d00014, 0xe3500000\n"
        ".word 0x0a000063, 0xe2854b05, 0xe2856b01, 0xed940a81\n"
        ".word 0xedd40a7b, 0xe2866f5b, 0xee300a20, 0xed840a81\n"
        ".word 0xedd40a82, 0xed941a7c, 0xee301a81, 0xed841a82\n"
        ".word 0xedd40a83, 0xedd41a7d, 0xee700aa1, 0xedc40a83\n"
        ".word 0xedd41a84, 0xed942a7e, 0xee711a82, 0xedc41a84\n"
        ".word 0xedd41a85, 0xed942a7f, 0xee711a82, 0xedc41a85\n"
        ".word 0xedd41a86, 0xed942a80, 0xee711a82, 0xedc41a86\n"
        ".word 0xe595056c, 0xed800a16, 0xed801a1a, 0xedc00a1e\n"
        ".word 0xe5901088, 0xe3811b02, 0xe5801088, 0xe2851a01\n"
        ".word 0xe2811e61, 0xe5960000, 0xe1a08001, 0xebfbedfd\n"
        ".word 0xe5d50015, 0xe2857b05, 0xe2877f96, 0xe3500000\n"
        ".word 0x0a000010, 0xed940a96, 0xedd40a93, 0xe1a02007\n"
        ".word 0xe3a01000, 0xee300a20, 0xed840a96, 0xed940a97\n"
        ".word 0xedd40a94, 0xee300a20, 0xed840a97, 0xed940a98\n"
        ".word 0xedd40a95, 0xee300a20, 0xed840a98, 0xe5950020\n"
        ".word 0xe5900008, 0xebfd2aca, 0xe5950010, 0xe2800001\n"
        ".word 0xe350000a, 0xe5850010, 0x3a000021, 0xe3a00000\n"
        ".word 0xe5c50014, 0xe2840f87, 0xe2843f81, 0xe8900007\n"
        ".word 0xe8830007, 0xe2840f8a, 0xe2843e21, 0xe8900007\n"
        ".word 0xe8830007, 0xe2841f81, 0xe595056c, 0xe891000e\n"
        ".word 0xe5801058, 0xe5802068, 0xe5803078, 0xe5901088\n"
        ".word 0xe3811b02, 0xe5801088, 0xe5960000, 0xe1a01008\n"
        ".word 0xebfbedcc, 0xe5d50015, 0xe3500000, 0x0a000008\n"
        ".word 0xe2840f99, 0xe2844f96, 0xe8900007, 0xe8840007\n"
        ".word 0xe1a02007, 0xe5950020, 0xe3a01000, 0xe5900008\n"
        ".word 0xebfd2aa3, 0xe1a00005, 0xe8bd41f0, 0xe1a00000\n"
        ".word 0xe92d40f0, 0xe1a04000, 0xed2d8b08, 0xe24dd0a4\n"
        ".word 0xe5900004, 0xe0840100, 0xe590056c, 0xed909a16\n"
        ".word 0xedd09a1a, 0xed90aa1e, 0xe5940004, 0xe0840100\n"
        ".word 0xe590056c, 0xebfd9aba, 0xe59f1330, 0xeddf8acc\n"
        ".word 0xed9f8acc, 0xe5911000, 0xecd0aa03, 0xe3110001\n"
        ".word 0x1a000012, 0xe59f0314, 0xfafdf894, 0xe3500000\n"
        ".word 0x0a00000e, 0xe59f0310, 0xe2801010, 0xedc08a00\n"
        ".word 0xed808a01, 0xed808a02, 0xed808a03, 0xec818a02\n"
        ".word 0xe2801024, 0xed808a06, 0xed808a07, 0xed808a08\n"
        ".word 0xec818a02, 0xed808a0b, 0xe59f02d0, 0xe1a00000\n"
        ".word 0xe59f12d4, 0xe28d0050, 0xebfdf878, 0xed9f1ab3\n"
        ".word 0xe59f02cc, 0xee2a0a81, 0xee6b0a01, 0xee2b1a81\n"
        ".word 0xeeb40ac8, 0xeef1fa10, 0xeeb00ac0, 0xeef40ac8\n"
        ".word 0x33a03001, 0x23a03000, 0xee101a10, 0xeef1fa10\n"
        ".word 0xeef00ae0, 0xeeb41ac8, 0x33a0c001, 0x23a0c000\n"
        ".word 0xeef1fa10, 0xeeb01ac1, 0xeddf1aa2, 0x33a05001\n"
        ".word 0x23a05000, 0xe1510000, 0xba000003, 0xee300a61\n"
        ".word 0xee101a10, 0xe1510000, 0xaafffffb, 0xee101a90\n"
        ".word 0xe1510000, 0xba000003, 0xee700ae1, 0xee101a90\n"
        ".word 0xe1510000, 0xaafffffb, 0xee111a10, 0xe1510000\n"
        ".word 0xba000003, 0xee311a61, 0xee111a10, 0xe1510000\n"
        ".word 0xaafffffb, 0xeefc1ac0, 0xe59f622c, 0xe3530000\n"
        ".word 0xee110a90, 0xeefc1ae0, 0xe6ff0070, 0xee111a90\n"
        ".word 0xeefc1ac1, 0xe6ff1071, 0xee112a90, 0xee010a90\n"
        ".word 0xe20000ff, 0xe6ff2072, 0xee022a10, 0xe0860200\n"
        ".word 0xeef82a61, 0xee011a90, 0xe20110ff, 0xe20220ff\n"
        ".word 0xeeb82a42, 0xe0861201, 0xe0862202, 0xeef81a61\n"
        ".word 0xed923a00, 0xedd23a01, 0xee300a62, 0xedd12a01\n"
        ".word 0xe2822008, 0xee311a42, 0xecb02a01, 0xee700ae1\n"
        ".word 0xedd11a00, 0xe2811008, 0xec904a03, 0xe3a00000\n"
        ".word 0xecd15a02, 0xee002a24, 0xecd26a02, 0xee004a05\n"
        ".word 0xee401aa5, 0xee402a86, 0xee013a26, 0xee413a07\n"
        ".word 0x1eb12a42, 0xe35c0000, 0x1ef11a61, 0xe3550000\n"
        ".word 0x1eb13a43, 0xee221a23, 0xee644a23, 0xee633aa2\n"
        ".word 0xeef15a61, 0xee640a03, 0xee225a03, 0xee236a22\n"
        ".word 0xee223a22, 0xee642a22, 0xedcd3a14, 0xeeb02a60\n"
        ".word 0xeeb00a45, 0xed8d6a18, 0xed8d3a1d, 0xedcd2a1e\n"
        ".word 0xee112a21, 0xee101aa1, 0xee040aa1, 0xee454a21\n"
        ".word 0xed8d2a15, 0xed8d1a1a, 0xed8d0a16, 0xedcd4a19\n"
        ".word 0xedcd5a1c, 0xed9f0a45, 0xe58d005c, 0xe58d006c\n"
        ".word 0xe58d007c, 0xed8d8a04, 0xed8d8a05, 0xe28d2010\n"
        ".word 0xed8d0a06, 0xe28d1050, 0xe1a00002, 0xebfdad84\n"
        ".word 0xe2845b01, 0xe2855f4d, 0xe28d1010, 0xec859a03\n"
        ".word 0xe2840d15, 0xe28d2010, 0xec910a03, 0xe28d1050\n"
        ".word 0xee390a00, 0xee3a1a01, 0xee790aa0, 0xec800a03\n"
        ".word 0xe28d0010, 0xec808a02, 0xe1a00002, 0xed8d8a06\n"
        ".word 0xebfdad73, 0xe28d3010, 0xe2846b01, 0xe8930007\n"
        ".word 0xe2866f57, 0xe8860007, 0xebfe0c3d, 0xe1a07000\n"
        ".word 0xe1a03006, 0xe2842d15, 0xe1a01005, 0xebfdffdc\n"
        ".word 0xe28d003c, 0xe58d0000, 0xe5940004, 0xe28d3040\n"
        ".word 0xe28d209c, 0xe28d1038, 0xe0840100, 0xe590056c\n"
        ".word 0xebfd99e0, 0xeddd0a0e, 0xed9f1a15, 0xed9f0a15\n"
        ".word 0xe3a01001, 0xee600a81, 0xe1a00007, 0xee200a80\n"
        ".word 0xed8d0a0e, 0xeddd1a27, 0xed9d1a0f, 0xeddd0a10\n"
        ".word 0xebfdff9c, 0xe28dd0a4, 0xecbd8b08, 0xe8bd80f0\n"
        ".word 0x00476634, 0x3f800000, 0x00000000, 0x004efd6c\n"
        ".word 0x42230eac, 0x47800000, 0x47800000, 0x00407fc0\n"
        ".word 0xbf800000, 0x43340000, 0x3ea2f983\n"
    );
}

// DECOMP_FUNC(0x0033c960, 1368)
// Capstone ARM: 331 instructions through unconditional pop; 44 trailing data bytes.
extern "C" __attribute__((naked)) void ui_func_0033c960() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b08, 0xeef09a41, 0xeeb08b40\n"
        ".word 0xe24dd014, 0xe1a08000, 0xe1a06001, 0xe1a04002\n"
        ".word 0xeeb00a69, 0xebfe0b61, 0xed9f9ab5, 0xe59f92d4\n"
        ".word 0xeeb00a49, 0xe5990000, 0xebfdf6b3, 0xeebd0ac0\n"
        ".word 0xe5990000, 0xee107a10, 0xeeb00a49, 0xebfdf6ae\n"
        ".word 0xeefdaac0, 0xeeb00a49, 0xe5990000, 0xebfdf6aa\n"
        ".word 0xeebd9ac0, 0xe5995000, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xebfe2572, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe3a0a000, 0xe5952000, 0xe0851102, 0xe2822001\n"
        ".word 0xe5911008, 0xe0853102, 0xe5852000, 0xe5830008\n"
        ".word 0xe5d52018, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe595101c, 0xe12fff31, 0xe5c5a018, 0xee007a10\n"
        ".word 0xeebdaae8, 0xe3a02056, 0xe3a01014, 0xe3a00002\n"
        ".word 0xeeb80ac0, 0xed8daa00, 0xe58d6004, 0xee380a00\n"
        ".word 0xeebd0ac0, 0xee103a10, 0xebfe0a84, 0xe5990000\n"
        ".word 0xe2805a01, 0xe2855fab, 0xe5951000, 0xe0850101\n"
        ".word 0xe2411001, 0xe5900008, 0xe5851000, 0xe0851101\n"
        ".word 0xe5912008, 0xe5d51018, 0xe3510000, 0x01500002\n"
        ".word 0x0a000003, 0xe595101c, 0xe1a00002, 0xe12fff31\n"
        ".word 0xe5c5a018, 0xee007a10, 0xed8daa00, 0xe3a02057\n"
        ".word 0xe3a01014, 0xe3a00002, 0xe58d6004, 0xeeb80ac0\n"
        ".word 0xee380a00, 0xeebd0ac0, 0xee103a10, 0xebfe0a67\n"
        ".word 0xee007a10, 0xed8daa00, 0xe3a02058, 0xe3a01014\n"
        ".word 0xe3a00002, 0xe58d6004, 0xeeb80ac0, 0xee380a00\n"
        ".word 0xeebd0ac0, 0xee103a10, 0xebfe0a5c, 0xe594002c\n"
        ".word 0xe3500000, 0x0a000006, 0xe5940030, 0xe7940100\n"
        ".word 0xe6bf0070, 0xebfdcf1f, 0xe320f000, 0xe320f000\n"
        ".word 0xebfe0671, 0xeeb81aea, 0xe58da000, 0xedd80ac0\n"
        ".word 0xed980ac1, 0xe594003c, 0xe2863005, 0xe6bf0070\n"
        ".word 0xee381a01, 0xee700a81, 0xee301a28, 0xeebd0ae0\n"
        ".word 0xeefd0ac1, 0xee101a10, 0xee102a90, 0xebfde7d1\n"
        ".word 0xe320f000, 0xe320f000, 0xebfe08ed, 0xe5d40038\n"
        ".word 0xed9fba41, 0xeddfaa41, 0xe3500000, 0x13a05000\n"
        ".word 0x1a000056, 0xed940a0d, 0xeddf0a3d, 0xe3a05000\n"
        ".word 0xeddfba3c, 0xee20aa20, 0xea000030, 0xe5940030\n"
        ".word 0xe1a01009, 0xe0800005, 0xebfe256f, 0xeeb00a6a\n"
        ".word 0xe3550000, 0xe1a0a001, 0x0a000008, 0xe3590004\n"
        ".word 0xba000001, 0xe3550003, 0x0a00000d, 0xe3590003\n"
        ".word 0x0a000006, 0xe3590002, 0x0a000007, 0xea00000a\n"
        ".word 0xeeb00a6a, 0xedd40a0d, 0xee000aeb, 0xea000006\n"
        ".word 0xe3550003, 0x1a000004, 0xea000001, 0xe3550002\n"
        ".word 0x1a000001, 0xed940a0d, 0xee200a2b, 0xee200a29\n"
        ".word 0xebfe0ac2, 0xe0880185, 0xeef80ac9, 0xed900ac2\n"
        ".word 0xed901ac3, 0xe794110a, 0xee300a08, 0xee311a28\n"
        ".word 0xe2863005, 0xe6bf0071, 0xee701a4a, 0xeebd0ac1\n"
        ".word 0xee710aa0, 0xee102a10, 0xeebd0ae0, 0xee101a10\n"
        ".word 0xebfd2f6c, 0xe2855001, 0xe3550004, 0xaa000022\n"
        ".word 0xe594902c, 0xe2890001, 0xe1550000, 0xaa00001e\n"
        ".word 0xeaffffc9, 0x3e947ae1, 0x0044ea00, 0x00000000\n"
        ".word 0x3f800000, 0x40400000, 0x3e800000, 0xe5940030\n"
        ".word 0xe0800005, 0xebfe2534, 0xeeb81ac9, 0xe0880185\n"
        ".word 0xe7941101, 0xedd00ac2, 0xed900ac3, 0xe2863005\n"
        ".word 0xe6bf0071, 0xee300a28, 0xee381a01, 0xeebd0ac0\n"
        ".word 0xee700a81, 0xee102a10, 0xeefd0ae0, 0xee101a90\n"
        ".word 0xebfd2f4c, 0xe2855001, 0xe3550003, 0xaa000002\n"
        ".word 0xe594102c, 0xe1550001, 0xbaffffe7, 0xeeb00a69\n"
        ".word 0xebfe0a8a, 0xed9f0a68, 0xe3e000ff, 0xe3a05000\n"
        ".word 0xee290a80, 0xeddf9a65, 0xe26690fb, 0xeebc0ac0\n"
        ".word 0xee101a10, 0xe201a0ff, 0xe180b00a, 0xe0886205\n"
        ".word 0xe2860fca, 0xeeb09a6a, 0xec900a02, 0xeeb0aa4b\n"
        ".word 0xe59f116c, 0xee300a08, 0xee701aa8, 0xee009a90\n"
        ".word 0xeeb02a49, 0xe7912105, 0xe1a0100b, 0xeef80ae0\n"
        ".word 0xeebd1ac0, 0xeebd0ae1, 0xee110a10, 0xee201aa9\n"
        ".word 0xeef80ac0, 0xe0800007, 0xee010a90, 0xe3a00002\n"
        ".word 0xeeb80ae1, 0xeef01a4a, 0xebfe0683, 0xe3550000\n"
        ".word 0xe320f000, 0x0a000006, 0xe3550001, 0x0a00000d\n"
        ".word 0xe3550002, 0x0a000012, 0xe3550003, 0x1a000021\n"
        ".word 0xea000018, 0xe1d424de, 0xe28d0008, 0xe3520000\n"
        ".word 0x0a000011, 0xaa000008, 0xe59f10e8, 0xe2622000\n"
        ".word 0xfafe0691, 0xea000017, 0xe1d424df, 0xe28d0008\n"
        ".word 0xe3520000, 0x0a000008, 0xbafffff6, 0xe59f10c8\n"
        ".word 0xeafffff6, 0xe1d425d0, 0xe28d0008, 0xe3520000\n"
        ".word 0x0a000001, 0xaafffff8, 0xeaffffee, 0xe59f10ac\n"
        ".word 0xfafe0681, 0xea000007, 0xe5d40051, 0xe3500000\n"
        ".word 0x128f109c, 0x128d0008, 0x1afffff8, 0xe28f1098\n"
        ".word 0xe28d0008, 0xfafe0678, 0xe2866e33, 0xee019a10\n"
        ".word 0xec960a02, 0xeeb02a49, 0xe5d40040, 0xe28d2008\n"
        ".word 0xee701a08, 0xee300aa8, 0xe3500000, 0xeeb81ac1\n"
        ".word 0x11a0100b, 0x01a0100a, 0xeefd0ae1, 0xeebd0ac0\n"
        ".word 0xee211a29, 0xee100a90, 0xeef80ac0, 0xe0800007\n"
        ".word 0xee010a90, 0xe3a00002, 0xeeb80ae1, 0xeef01a4a\n"
        ".word 0xebfe0641, 0xe2855001, 0xe3550004, 0xbaffffa2\n"
        ".word 0xe28dd014, 0xecbd8b08, 0xe8bd8ff0, 0x437f0000\n"
        ".word 0x3b800000, 0x00434378, 0x004004e4, 0x004004ec\n"
        ".word 0x004004dc, 0x85827882, 0x00009382, 0x8f826d82\n"
        ".word 0x85828e82, 0x00000000\n"
    );
}

// DECOMP_FUNC(0x00102f18, 1388)
// Capstone ARM: 345 instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00102f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00102f18");
extern "C" u32 __h18_lift_00102f18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r11 = 0x4u;
    r0 = _cfg_rd32(sp);
    r8 = 0x4e3cf4u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103048; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x2u; }
    if (!Z && (N == V)) { r10 = 0x3u; }
    if (Z || (N != V)) { goto L_00103048; }
L_00102f4c:;
    r0 = _cfg_rd32(r8);
    r5 = _cfg_rd32((r0 + (r6 << 3u)));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103038; }
L_00102f5c:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { goto L_00102fb8; }
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00102f90; }
L_00102f74:;
    r1 = _cfg_rd16((r5 + 0x36u));
    r4 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr16((r0 + 0x36u), r1);
    r0 = __h18_call_002c43f4(r0, r1, r2, r3);
    r0 = r4; _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00102f74; }
L_00102f90:;
    r0 = _cfg_rd8((r5 + 0x98u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0010302c; case 1u: goto L_00102fb0; case 2u: goto L_00102fb0; case 3u: goto L_00102fb0; default: break; } }
    goto L_0010302c;
L_00102fb0:;
    _cfg_wr8((r5 + 0x98u), r11);
    goto L_0010302c;
L_00102fb8:;
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    if (!Z) { goto L_0010302c; }
    r1 = _cfg_rd32((r5 + 0x9cu));
    r0 = _cfg_rd8((r5 + 0x98u));
    r2 = (r1) + (0x1u);
    _cfg_wr32((r5 + 0xa0u), r1);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r5 + 0x9cu), r2);
    if (Z) { goto L_00102fe8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0010302c; }
    goto L_00102ffc;
L_00102fe8:;
    r0 = (r5) + (0x6cu);
    r0 = __h18_call_0010d62c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x98u), r9); }
    if (Z) { goto L_0010302c; }
L_00102ffc:;
    r0 = _cfg_rd16s((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr16((r5 + 0x34u), r0); }
    if (!Z && (N == V)) { goto L_0010302c; }
    r1 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r5 + 0x2cu), r7);
    _cfg_wr32((r5 + 0x30u), r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x28u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    _cfg_wr8((r5 + 0x98u), r10);
L_0010302c:;
    r5 = _cfg_rd32((r5 + 0x4cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00102f5c; }
L_00103038:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00102f4c; }
L_00103048:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x4e3d0cu; }
    if (!Z && (N == V)) { r10 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_001031f4; }
L_00103060:;
    r0 = _cfg_rd32(r8);
    r4 = _cfg_rd32((r0 + (r6 << 3u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001031e4; }
L_00103070:;
    r0 = _cfg_rd16s((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001031d8; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x200u, N, Z, C, V);
    if (N == V) { goto L_00103098; }
    r0 = _cfg_rd8((r9 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_001031d0; }
L_00103098:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_001031d8; }
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    _cfg_wr32((r8 + 0x8u), r4);
    if (!Z) { goto L_001031d8; }
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { goto L_00103114; }
    _cfg_wr32((r4 + 0x44u), r10);
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001030e4; }
L_001030c8:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r5 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr16((r0 + 0x36u), r1);
    r0 = __h18_call_002c43f4(r0, r1, r2, r3);
    r0 = r5; _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_001030c8; }
L_001030e4:;
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00103108; case 1u: goto L_00103104; case 2u: goto L_00103104; case 3u: goto L_00103104; default: break; } }
    goto L_00103108;
L_00103104:;
    _cfg_wr8((r4 + 0x98u), r11);
L_00103108:;
    r0 = 0x1u;
    _cfg_wr32((r8 + 0x8u), r7);
    goto L_001031d0;
L_00103114:;
    r1 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001031bc; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c43d4(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103158; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00103158; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x60u)); }
    if (Z) { r0 = __h18_call_002c50d0(r0, r1, r2, r3); }
L_00103158:;
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010319c; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0010319c; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010319c; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = 0x0u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
L_0010319c:;
    r0 = 0x0u;
    r0 = __h18_call_002c43d4(r0, r1, r2, r3);
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x44u), r5);
    if (Z) { goto L_00103204; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x3cu), r5); }
    if (!Z) { _cfg_wr32((r4 + 0x44u), r7); }
L_001031bc:;
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = 0x1u;
    r2 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x30u), r2);
L_001031cc:;
    _cfg_wr32((r8 + 0x8u), r7);
L_001031d0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001031dc; }
L_001031d8:;
    r4 = _cfg_rd32((r4 + 0x4cu));
L_001031dc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103070; }
L_001031e4:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00103060; }
L_001031f4:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103474; }
    goto L_00103258;
L_00103204:;
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010322c; }
L_00103210:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r5 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr16((r0 + 0x36u), r1);
    r0 = __h18_call_002c43f4(r0, r1, r2, r3);
    r0 = r5; _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00103210; }
L_0010322c:;
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00103250; case 1u: goto L_0010324c; case 2u: goto L_0010324c; case 3u: goto L_0010324c; default: break; } }
    goto L_00103250;
L_0010324c:;
    _cfg_wr8((r4 + 0x98u), r11);
L_00103250:;
    r0 = 0x0u;
    goto L_001031cc;
L_00103258:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x5u; }
    if (Z || (N != V)) { goto L_00103474; }
L_0010326c:;
    r0 = _cfg_rd32(r8);
    r4 = _cfg_rd32((r0 + (r6 << 3u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103464; }
L_0010327c:;
    r0 = _cfg_rd8((r4 + 0x98u));
    r5 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00103298; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0010345c; }
    goto L_001032b0;
L_00103298:;
    r1 = _cfg_rd32((r4 + 0xa0u));
    r0 = (r4) + (0x7cu);
    r0 = __h18_call_0010d62c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x98u), r9); }
    if (Z) { goto L_0010345c; }
L_001032b0:;
    r0 = _cfg_rd16s((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001033c4; }
    r1 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x28u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    _cfg_wr8((r4 + 0x98u), r7);
    r0 = _cfg_rd32((r4 + 0x28u));
    r3 = _cfg_rd32(r8);
    r2 = (((r0 >> 20u)) >= 32u ? 0u : ((r2) >> (((r0 >> 20u)) & 31u)));
    r1 = (((r0 << 12u)) >= 32u ? 0u : ((r1) << (((r0 << 12u)) & 31u)));
    r0 = _cfg_rd32((r3 + (r2 << 3u)));
    r1 = (((r1 >> 12u)) >= 32u ? 0u : ((r1) >> (((r1 >> 12u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103308; }
L_001032f0:;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0010330c; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001032f0; }
L_00103308:;
    r0 = r7;
L_0010330c:;
    r2 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103358; }
    r1 = _cfg_rd32((r2 + 0x58u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x5cu)); }
    if (Z) { _cfg_wr32((r2 + 0x58u), r1); }
    if (Z) { goto L_00103350; }
    r2 = _cfg_rd32((r1 + 0x5cu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_00103348; }
L_00103338:;
    r1 = r2;
    r2 = _cfg_rd32((r2 + 0x5cu));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_00103338; }
L_00103348:;
    r2 = _cfg_rd32((r0 + 0x5cu));
    _cfg_wr32((r1 + 0x5cu), r2);
L_00103350:;
    _cfg_wr32((r0 + 0x54u), r7);
    _cfg_wr32((r0 + 0x5cu), r7);
L_00103358:;
    r1 = _cfg_rd32((r4 + 0x50u));
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r4 + 0x4cu)); }
    r0 = (r3) + ((r0 << 3u));
    if (!Z) { _cfg_wr32((r1 + 0x4cu), r2); }
    if (Z) { r1 = _cfg_rd32((r4 + 0x4cu)); }
    if (Z) { _cfg_wr32(r0, r1); }
    r1 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x50u)); }
    if (!Z) { _cfg_wr32((r1 + 0x50u), r0); }
    if (Z) { r1 = _cfg_rd32((r4 + 0x50u)); }
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    _cfg_wr32((r4 + 0x4cu), r7);
    _cfg_wr32((r4 + 0x50u), r7);
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r8 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = __h18_call_0010decc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0010345c;
L_001033c4:;
    r1 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0) - (0x1u);
    _cfg_wr16((r4 + 0x36u), r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0010345c; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c43d4(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103414; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00103414; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x60u)); }
    if (Z) { r0 = __h18_call_002c50d0(r0, r1, r2, r3); }
L_00103414:;
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00103454; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00103454; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00103454; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r1 = 0x0u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
L_00103454:;
    r0 = 0x0u;
    r0 = __h18_call_002c43d4(r0, r1, r2, r3);
L_0010345c:;
    r4 = r5; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_0010327c; }
L_00103464:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010326c; }
L_00103474:;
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
    return r0;
}

// DECOMP_FUNC(0x0026f480, 1396)
// Capstone ARM: 346 instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0026f480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026f480");
extern "C" u32 __h18_lift_0026f480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r5 = r1;
    r6 = (r1) + (0x38u);
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x94u);
    r1 = (r1) + (0xeu);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r8 = 0x0u;
    r9 = (sp) + (0x10u);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = r8;
    r2 = (~(0x0u));
    r1 = 0x4u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0026f4e8; }
    r2 = 0x13u;
    r1 = (0x26f4e0u) + (0x314u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    goto L_0026f4f8;
L_0026f4e8:;
    r2 = 0xfu;
    r1 = (0x26f4f4u) + (0x314u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_0026f4f8:;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x4u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026f754; }
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002b49a0(r0, r1, r2, r3);
    r1 = (0x26f534u) + (0x2e4u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x34u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
L_0026f550:;
    r0 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x24u), r8); }
    if (Z) { goto L_0026f594; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16(r5);
    _cfg_wr16((r4 + 0x24u), r0);
L_0026f594:;
    r0 = _cfg_rd16((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x26u), r8); }
    if (Z) { goto L_0026f5d8; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0xcu));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x2u));
    _cfg_wr16((r4 + 0x26u), r0);
L_0026f5d8:;
    r0 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x28u), r8); }
    if (Z) { goto L_0026f61c; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x4u));
    _cfg_wr16((r4 + 0x28u), r0);
L_0026f61c:;
    r0 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x2au), r8); }
    if (Z) { goto L_0026f660; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x14u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x6u));
    _cfg_wr16((r4 + 0x2au), r0);
L_0026f660:;
    r0 = _cfg_rd16((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x2cu), r8); }
    if (Z) { goto L_0026f6a4; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x8u));
    _cfg_wr16((r4 + 0x2cu), r0);
L_0026f6a4:;
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x2eu), r8); }
    if (Z) { goto L_0026f6e8; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xau));
    _cfg_wr16((r4 + 0x2eu), r0);
L_0026f6e8:;
    r0 = _cfg_rd16((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x30u), r8); }
    if (Z) { goto L_0026f72c; }
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x20u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr16((r4 + 0x30u), r0);
L_0026f72c:;
    r0 = _cfg_rd16((r6 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f788; }
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026f794;
L_0026f754:;
    r0 = (0x26f75cu) + (0xc0u);
    r3 = 0x0u;
    r0 = _cfg_rd16(r0);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r2 = (~(0x0u));
    _cfg_wr16((sp + 0x10u), r0);
    _cfg_wr8((sp + 0x12u), r8);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026f550;
L_0026f788:;
    r0 = r9;
    r1 = (0x26f794u) + (0x8cu);
    r0 = __h18_call_0024f060(r0, r1, r2, r3);
L_0026f794:;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x38u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x1u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    s[16] = 0x0u;
    r1 = 0x1u;
    r0 = (sp) + (0x10u);
    s[0] = s[16];
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    r0 = _cfg_rd16((r6 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f82c; }
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026f838;
L_0026f82c:;
    r0 = r9;
    r1 = (0x26f838u) + (0x1b0u);
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
L_0026f838:;
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x40u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = 0x2u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x44u), s[0]);
L_0026f86c:;
    r0 = (r6) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f8c4; }
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    r7 = (r4) + ((r5 << 2u));
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r7 + 0x48u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x1u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = 0x1u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r7 + 0x68u), s[0]);
    goto L_0026f904;
L_0026f8c4:;
    r1 = (0x26f8ccu) - (0xacu);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r7 = (r4) + ((r5 << 2u));
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r7 + 0x48u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = 0x2u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r7 + 0x68u), s[0]);
L_0026f904:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0026f86c; }
    r0 = _cfg_rd16s((r4 + 0x88u));
    r1 = _cfg_rd16((r6 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0026f96c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f974; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f950; }
    r1 = 0x1u;
    r0 = __h18_call_002941b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026f950; }
    r0 = _cfg_rd16s((r4 + 0x88u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_0026f950:;
    r0 = _cfg_rd16s((r6 + 0x10u));
    r1 = 0x1u;
    _cfg_wr16((r4 + 0x88u), r0);
    r0 = __h18_call_00294568(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026f9a0;
L_0026f96c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026f9a0; }
L_0026f974:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f99c; }
    r1 = 0x1u;
    r0 = __h18_call_002941b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026f99c; }
    r0 = _cfg_rd16s((r4 + 0x88u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_0026f99c:;
    _cfg_wr16((r4 + 0x88u), r8);
L_0026f9a0:;
    r1 = 0x4028e8u;
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r4 + 0x8cu));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = 0x2u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x90u), s[0]);
    sp = (sp) + (0x94u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x003e919c, 1408)
// Capstone ARM: 343 instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_003e919c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e919c");
extern "C" u32 __h18_lift_003e919c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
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
    r6 = r0;
    r4 = r3;
    r7 = r1;
    r11 = r2;
    r8 = 0x0u;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    s[20] = s[0];
    r0 = _cfg_rd32(r0);
    r5 = _cfg_rd32(r0);
    _cfg_logic_f((r5) & (0x10000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32(r4); }
    if (!Z) { goto L_003e91f4; }
    s[0] = s[20];
    _cfg_logic_f((r5) & (0x40u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003e91f4; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e91f4:;
    s[19] = s[0];
    _cfg_logic_f((r5) & (0x20000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { goto L_003e9230; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { goto L_003e9230; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9230:;
    s[23] = s[0];
    _cfg_logic_f((r5) & (0x40000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { goto L_003e926c; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { goto L_003e926c; }
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e926c:;
    s[21] = s[0];
    _cfg_logic_f((r5) & (0x80000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { goto L_003e92a8; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x18u)); }
    if (!Z) { goto L_003e92a8; }
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0 + 0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e92a8:;
    s[17] = s[0];
    _cfg_logic_f((r5) & (0x100000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { goto L_003e92e4; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x1cu)); }
    if (!Z) { goto L_003e92e4; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e92e4:;
    s[22] = s[0];
    _cfg_logic_f((r5) & (0x200000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { goto L_003e9320; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x800u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x20u)); }
    if (!Z) { goto L_003e9320; }
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0 + 0x20u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9320:;
    s[24] = s[0];
    _cfg_logic_f((r5) & (0x800000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x18u)); }
    if (!Z) { goto L_003e935c; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x28u)); }
    if (!Z) { goto L_003e935c; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e935c:;
    s[16] = s[0];
    _cfg_logic_f((r5) & (0x1000000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { goto L_003e9398; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r3 = _cfg_rd32(r0);
    _cfg_logic_f((r3) & (0x4000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x2cu)); }
    if (!Z) { goto L_003e9398; }
    r3 = _cfg_rd32((r0 + 0x2cu));
    r0 = (r0 + 0x2cu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e9398:;
    s[18] = s[0];
    _cfg_logic_f((r5) & (0x2000000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x20u)); }
    if (!Z) { goto L_003e93d4; }
    r0 = _cfg_rd32(r6);
    s[0] = s[20];
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x8000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x30u)); }
    if (!Z) { goto L_003e93d4; }
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = (r0 + 0x30u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e93d4:;
    s[20] = s[0];
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    s[25] = 0x0u;
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_003e9474; }
    r0 = 0x476634u;
    s[26] = 0x3f800000u;
    r4 = r7;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003e9450; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003e9450; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[26]);
    _cfg_wr32((r0 + 0x4u), s[25]);
    _cfg_wr32((r0 + 0x8u), s[25]);
    _cfg_wr32((r0 + 0xcu), s[25]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[25]);
    _cfg_wr32((r0 + 0x1cu), s[25]);
    _cfg_wr32((r0 + 0x20u), s[25]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    }
    _cfg_wr32((r0 + 0x2cu), s[25]);
    r0 = 0x476634u;
    r0 = r0;
L_003e9450:;
    r1 = 0x4efd6cu;
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = 0x801u;
    _cfg_wr32((r4 + 0x30u), s[26]);
    _cfg_wr32((r4 + 0x34u), s[26]);
    _cfg_wr32((r4 + 0x38u), s[26]);
    _cfg_wr32((r4 + 0x3cu), r0);
    r4 = r7;
L_003e9474:;
    s[2] = 0x4222f983u;
    r0 = 0x47800000u;
    _cfg_wr32((r4 + 0x30u), s[19]);
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x34u), s[23]);
    _cfg_wr32((r4 + 0x38u), s[21]);
    _cfg_vcmp_f(s[0], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[25], N, Z, C, V);
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    r1 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[25], N, Z, C, V);
    if (!C) { r7 = 0x1u; }
    if (C) { r7 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003e94f0; }
L_003e94e0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r10 = s[0];
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (N == V) { goto L_003e94e0; }
L_003e94f0:;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003e950c; }
L_003e94fc:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r9 = s[1];
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (N == V) { goto L_003e94fc; }
L_003e950c:;
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003e9528; }
L_003e9518:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r5 = s[2];
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N == V) { goto L_003e9518; }
L_003e9528:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = ((r0) & 0xFFFFu);
    r3 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r3 = ((r3) & 0xFFFFu);
    s[4] = r3;
    r5 = (r3) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r0;
    r3 = 0x407fc0u;
    r0 = (r0) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r1 = (r3) + ((r1 << 4u));
    r0 = (r3) + ((r0 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[6] = _cfg_rd32((r1 + 0x4u));
    r3 = (r3) + ((r5 << 4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r3);
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r1;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x8u);
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x14u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    { u32 _b = r3;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[11] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32((-_cfg_f32(s[3])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    _cfg_wr32((r4 + 0x20u), s[9]);
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[8]));
    _cfg_wr32(r4, s[7]);
    s[4] = s[0];
    s[9] = s[10];
    _cfg_wr32((r4 + 0x10u), s[5]);
    _cfg_wr32((r4 + 0x24u), s[11]);
    _cfg_wr32((r4 + 0x28u), s[6]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[10]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x4u), s[4]);
    _cfg_wr32((r4 + 0x8u), s[9]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r4 + 0xcu), r8);
    _cfg_wr32((r4 + 0x1cu), r8);
    _cfg_wr32((r4 + 0x2cu), r8);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x1cu), s[18]);
    _cfg_wr32((r4 + 0x2cu), s[20]);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = 0x8u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e96cc; }
    r1 = (r1) & ~(0x600u);
    _cfg_wr32((r4 + 0x3cu), r1);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = (r4) + (0x30u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e96cc; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e96cc; }
    r1 = (r1) | (0x400u);
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd32(r0);
    r2 = r4;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = (r1) | (0x200u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r0); }
L_003e96cc:;
    r0 = r4;
    r0 = __h18_call_002364b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00236454(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00236420(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r0 = r11;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002292ac, 1476)
// Capstone ARM: 367 instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002292ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002292ac");
extern "C" u32 __h18_lift_002292ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x6cu);
    r7 = r0;
    r6 = r2;
    r4 = r3;
    if (Z) { goto L_002293a0; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { goto L_002293b0; }
    r0 = 0x434278u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { goto L_00229860; }
    r1 = (r6) + ((r6 << 2u));
    r2 = (r1) + ((r6 << 6u));
    _cfg_wr32(r0, r6);
    r0 = _cfg_rd32(r7);
    r1 = 0x1e98u;
    r1 = _cfg_rd32((r1 + r0));
    r5 = (r1) + ((r2 << 2u));
    r2 = 0x0u;
    r1 = r6;
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r1 = (sp) + (0x18u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0xe8u));
    r7 = r0;
    r2 = 0x64u;
    r0 = _cfg_rd16s((r0 + 0xeau));
    r2 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N == V) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x14u), r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x20u));
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    r0 = (r0) - (0x7u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002296e0; case 1u: goto L_002296e8; case 2u: goto L_002296e0; case 3u: goto L_002296e0; case 4u: goto L_002296e0; case 5u: goto L_002296e8; case 6u: goto L_002296e0; case 7u: goto L_002296e0; default: break; } }
    goto L_002296e8;
L_002293a0:;
    sp = (sp) + (0x6cu);
    r0 = 0x0u;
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
    return __h18_call_002eb238(r0, r1, r2, r3);
L_002293b0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00229860; }
    r0 = (sp) + (0x14u);
    r2 = (~(0x0u));
    r1 = r0;
    r3 = 0x2u;
    _cfg_wr32((sp + 0x14u), r2);
L_002293cc:;
    _cfg_wr32((r1 + 0x4u), r2);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0x8u), r2);
    r1 = (r1 + 0x8u);
    if (!Z) { goto L_002293cc; }
    r2 = 0x0u;
    r1 = r2;
L_002293e4:;
    r3 = (r4) + (r1);
    r3 = _cfg_rd8((r3 + 0x38u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00229448; }
    r3 = _cfg_rd32(r7);
    r12 = (r1) + ((r1 << 4u));
    r12 = (r12) + ((r1 << 6u));
    r3 = (r3) + (0x1fc0u);
    r3 = _cfg_rd32(r3);
    r3 = _cfg_rd32((r3 + (r12 << 3u)));
    _cfg_logic_f((r3) & (0x10u), N, Z);
    if (Z) { goto L_00229448; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00229438; }
L_00229420:;
    r12 = _cfg_rd32((r0 + (r3 << 2u)));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_00229440; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00229420; }
L_00229438:;
    _cfg_wr32((r0 + (r2 << 2u)), r1);
    r2 = (r2) + (0x1u);
L_00229440:;
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_00229454; }
L_00229448:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N != V) { goto L_002293e4; }
L_00229454:;
    r5 = 0x0u;
L_00229458:;
    r6 = (sp) + (0x14u);
    r1 = _cfg_rd32((r6 + (r5 << 2u)));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002296d8; }
    r0 = _cfg_rd32(r7);
    r3 = (r1) + ((r1 << 4u));
    r12 = 0x1fc0u;
    r1 = (r3) + ((r1 << 6u));
    r3 = _cfg_rd32((r12 + r0));
    r2 = 0x8u;
    r1 = (r2) + ((r1 << 3u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r3 + r1));
    _cfg_wr32((sp + 0x4u), r1);
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r0 = (sp) + (0x30u);
    r3 = 0xccu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = _cfg_rd32(r7);
    r2 = _cfg_rd32((r6 + (r5 << 2u)));
    r0 = (r0) + (0x1fc0u);
    r1 = (r2) + ((r2 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r2 << 6u));
    r1 = (r3) + ((r1 << 3u));
    r6 = (r0) + (r1);
    r1 = 0x64u;
    r0 = _cfg_rd16((r6 + 0xe8u));
    r2 = _cfg_rd16s((r6 + 0xeau));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r1))));
    r1 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N == V) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x40u), r0);
    r8 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x20u));
    r0 = (sp) + (0x44u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    r0 = (r0) - (0x7u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0022953c; case 1u: goto L_00229544; case 2u: goto L_0022953c; case 3u: goto L_0022953c; case 4u: goto L_0022953c; case 5u: goto L_00229544; case 6u: goto L_0022953c; case 7u: goto L_0022953c; default: break; } }
    goto L_00229544;
L_0022953c:;
    r8 = 0x0u;
    goto L_002295d4;
L_00229544:;
    r9 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r8;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002295d0; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r10 = (sp) + (0x8u);
    r3 = (~(0x0u));
    { u32 _b = r10;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r8;
    r0 = __h18_call_002462a0(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (!Z) { r9 = 0x3u; }
    if (!Z) { goto L_002295d0; }
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { r9 = 0x4u; }
    if (!Z) { goto L_002295d0; }
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r9 = 0x1u; }
    if (!Z) { goto L_002295d0; }
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    if (!Z) { r9 = 0x2u; }
    if (!Z) { goto L_002295d0; }
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (!Z) { r9 = 0x5u; }
L_002295d0:;
    r8 = r9;
L_002295d4:;
    r9 = 0x0u;
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    r10 = r9;
    r11 = r9;
    if (Z) { goto L_002295f8; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00229654; }
    goto L_00229694;
L_002295f8:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x44u), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x44u);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022963c; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x13u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x1u; }
    goto L_00229694;
L_0022963c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x12u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x1u; }
    goto L_00229694;
L_00229654:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0x44u);
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = (sp) + (0x48u);
    r0 = __h18_call_0022ac9c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) & (0xffu);
    r0 = __h18_call_0022abcc(r0, r1, r2, r3);
    r11 = r0;
L_00229694:;
    r0 = _cfg_rd16((r6 + 0xfau));
    r1 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x8u), r9);
    r0 = (r0) & (0x10u);
    _cfg_wr32((sp + 0x4u), r10);
    r0 = (((r0 >> 4u)) >= 32u ? 0u : ((r0) >> (((r0 >> 4u)) & 31u)));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = r8;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = (sp) + (0x30u);
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd16((r6 + 0x2u));
    r0 = r5;
    r0 = __h18_call_002eb300(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00229458; }
L_002296d8:;
    r0 = 0x2u;
    goto L_0022985c;
L_002296e0:;
    r5 = r10;
    goto L_00229770;
L_002296e8:;
    r5 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00229770; }
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0x8u);
    r1 = (sp) + (0x4u);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r8 = (sp) + (0x4u);
    r3 = (~(0x0u));
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r6;
    r0 = __h18_call_002462a0(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (!Z) { r5 = 0x3u; }
    if (!Z) { goto L_00229770; }
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { r5 = 0x4u; }
    if (!Z) { goto L_00229770; }
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r5 = 0x1u; }
    if (!Z) { goto L_00229770; }
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    if (!Z) { r5 = 0x2u; }
    if (!Z) { goto L_00229770; }
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (!Z) { r5 = 0x5u; }
L_00229770:;
    r8 = 0x0u;
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    r9 = r8;
    r11 = r8;
    if (Z) { goto L_00229794; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002297ec; }
    goto L_00229828;
L_00229794:;
    _cfg_wr32((sp + 0x28u), r10);
    _cfg_wr32((sp + 0xcu), r10);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x28u);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002297d4; }
    r1 = 0x13u;
    r0 = r6;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x1u; }
    goto L_00229828;
L_002297d4:;
    r1 = 0x12u;
    r0 = r6;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x1u; }
    goto L_00229828;
L_002297ec:;
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr32((sp + 0x28u), r10);
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = (sp) + (0x28u);
    r1 = (sp) + (0xcu);
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00227918(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x2cu);
    r0 = __h18_call_0022ac9c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) & (0xffu);
    r0 = __h18_call_0022abcc(r0, r1, r2, r3);
    r11 = r0;
L_00229828:;
    r0 = _cfg_rd16((r7 + 0xfau));
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = (r0) & (0x10u);
    _cfg_wr32(sp, r9);
    r0 = (((r0 >> 4u)) >= 32u ? 0u : ((r0) >> (((r0 >> 4u)) & 31u)));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = r5;
    r1 = _cfg_rd16((r7 + 0x2u));
    r3 = _cfg_rd32((sp + 0x14u));
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002eb39c(r0, r1, r2, r3);
    r0 = 0x1u;
L_0022985c:;
    r0 = __h18_call_002eb238(r0, r1, r2, r3);
L_00229860:;
    sp = (sp) + (0x6cu);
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

// DECOMP_FUNC(0x002b9710, 1512)
// Capstone ARM: 377 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002b9710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9710");
extern "C" u32 __h18_lift_002b9710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xccu);
    r0 = _cfg_rd8((r0 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9ce8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (N != V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N != V) { goto L_002b9ce8; }
    r7 = 0x476638u;
    _cfg_wr32((r4 + 0x34u), s[0]);
    s[19] = 0x0u;
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32(r7);
    r6 = 0x0u;
    r5 = r6;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002b97c4; }
    r0 = (r7) + (0x0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b97c4; }
    r0 = 0x4efd9cu;
    s[0] = s[19];
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    r0 = (r7) + (0x0u);
    r0 = r0;
L_002b97c4:;
    r1 = 0x4efd9cu;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002b9840; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b9840; }
    r0 = 0x4efd9cu;
    s[0] = s[19];
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    r0 = 0x476638u;
    r0 = r0;
L_002b9840:;
    r1 = 0x4efd9cu;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[17] = s[16];
    s[18] = s[16];
    s[0] = _cfg_rd32((r4 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x30u));
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x28u));
    r0 = s[0];
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x2cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V); }
    if (Z) { goto L_002b98ac; }
    r0 = _cfg_rd16s((r4 + 0x3au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[17] = s[0]; }
    if (Z) { s[18] = s[16]; }
    if (Z) { goto L_002b98a8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { s[17] = s[0]; }
    if (Z) { s[17] = s[16]; }
    s[18] = _cfg_rd32((r4 + 0x2cu));
L_002b98a8:;
    r6 = 0x1u;
L_002b98ac:;
    r0 = _cfg_rd8((r4 + 0x3du));
    s[20] = 0x4222f983u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9a88; }
    r0 = _cfg_rd8((r4 + 0x3cu));
    r7 = 0x2002u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9938; }
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1au));
    r2 = (sp) + (0x8u);
    r1 = (0x0u) - (r1);
    s[0] = r1;
    r0 = (0x0u) - (r0);
    s[2] = r0;
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x8u), r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), s[1]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_002b9938:;
    s[3] = _cfg_rd32((r4 + 0x40u));
    s[0] = s[16];
    r0 = 0x0u;
    s[2] = s[3];
    r1 = 0x3f800000u;
    r2 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x8u), s[1]);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), s[2]);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), s[0]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b99d8; }
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[0] = s[19];
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[1] = s[0];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = (sp) + (0x48u);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_002b99d8:;
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1cu));
    r12 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) + (_cfg_asr32(r2, 12u));
    s[0] = r1;
    r3 = _cfg_rd16s((r4 + 0x1au));
    s[1] = r0;
    s[3] = _cfg_rd32((r4 + 0x34u));
    r2 = (r3) + (_cfg_asr32(r12, 12u));
    r0 = (0x0u) - (r2);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x10u), r0);
    r2 = (sp) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x14u), s[1]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[0]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b9c14;
L_002b9a88:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd16s((r4 + 0x18u));
    r3 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd16s((r4 + 0x1au));
    r1 = (r0) + (_cfg_asr32(r1, 12u));
    s[0] = r1;
    r0 = (r2) + (_cfg_asr32(r3, 12u));
    s[2] = _cfg_rd32((r4 + 0x34u));
    s[1] = r0;
    r0 = 0x0u;
    r1 = 0x3f800000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x10u), r0);
    r7 = 0x2u;
    r2 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[1]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b9b3c; }
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[0] = s[19];
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[1] = s[0];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = (sp) + (0x48u);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_002b9b3c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9b9c; }
    _cfg_wr32((sp + 0x8u), s[17]);
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), s[18]);
    s[0] = s[16];
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), s[0]);
    r1 = 0x3f800000u;
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_002b9b9c:;
    r0 = _cfg_rd8((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b9c14; }
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1au));
    r2 = (sp) + (0x8u);
    r1 = (0x0u) - (r1);
    s[0] = r1;
    r0 = (0x0u) - (r0);
    s[2] = r0;
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x8u), r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), s[1]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_002b9c14:;
    r5 = 0x44ea00u;
    r1 = (sp) + (0x48u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002b9438(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r6);
    if (N != V) { goto L_002b9c5c; }
    r1 = _cfg_rd32(r4);
    r3 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002b9c6c;
L_002b9c5c:;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002b9c6c:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xb8u), s[16]);
    _cfg_wr32((sp + 0xbcu), s[16]);
    _cfg_wr32((sp + 0xc0u), s[16]);
    _cfg_wr32((sp + 0xc4u), s[16]);
    _cfg_wr32((sp + 0xa8u), s[16]);
    _cfg_wr32((sp + 0xacu), s[16]);
    _cfg_wr32((sp + 0xb0u), s[16]);
    _cfg_wr32((sp + 0xb4u), s[16]);
    _cfg_wr32((sp + 0x98u), s[16]);
    _cfg_wr32((sp + 0x9cu), s[16]);
    _cfg_wr32((sp + 0xa0u), s[16]);
    _cfg_wr32((sp + 0xa4u), s[16]);
    _cfg_wr32((sp + 0x88u), s[16]);
    _cfg_wr32((sp + 0x8cu), s[16]);
    _cfg_wr32((sp + 0x90u), s[16]);
    _cfg_wr32((sp + 0x94u), s[16]);
    r12 = 0x1u;
    r3 = (sp) + (0xb8u);
    r2 = (sp) + (0xa8u);
    r1 = (sp) + (0x98u);
    r0 = (sp) + (0x88u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002b217c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
L_002b9ce8:;
    sp = (sp) + (0xccu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00361c64, 1512)
// Capstone ARM: 376 instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00361c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361c64");
extern "C" u32 __h18_lift_00361c64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r0 = _cfg_rd32((sp + 0x94u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0 + 0xcu);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    r1 = (r1) - (r2);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_0036223c; }
    r0 = 0x421bb8u;
    _cfg_wr32((sp + 0x80u), r0);
L_00361c94:;
    r0 = _cfg_rd32((sp + 0x94u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x34u), r0);
    if (Z) { goto L_00362218; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = (r0) & (0xffu);
    r0 = _cfg_rd32((sp + 0x98u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00362218; }
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x14u), r0);
    if (Z || (N != V)) { goto L_00362218; }
L_00361ce0:;
    r0 = _cfg_rd32((sp + 0x94u));
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = r0 + (r1 * r3);
    r7 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003621fc; }
    r0 = _cfg_rd32((r7 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361da0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00361f68; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00362060; }
    r8 = _cfg_rd32((r0 + 0x10u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003621fc; }
L_00361d4c:;
    r2 = _cfg_rd32((r6 + 0x60u));
    r5 = r6;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361d74; }
    r0 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361d90; }
L_00361d74:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r5 + 0x44u));
    r2 = r4;
    r3 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00361d90:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00361d4c; }
    goto L_003621fc;
L_00361da0:;
    r0 = r7;
    r0 = __h18_call_00363a90(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x54u));
    r1 = (~(0x0u));
    _cfg_wr32((sp + 0x28u), r1);
    r5 = _cfg_rd32((sp + 0x34u));
    r8 = _cfg_rd32((r0 + 0x18u));
    r11 = 0x0u;
    r4 = r11;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003621fc; }
L_00361dcc:;
    r0 = _cfg_rd32((r7 + 0x24u));
    r1 = (r0) + ((r4 << 2u));
    r0 = 0x4091f4u;
    r6 = _cfg_rd32(r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_00361f58; }
    r2 = _cfg_rd32((r5 + 0x60u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361e28; }
    r0 = _cfg_rd32((r5 + 0x24u));
    r9 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (Z) { goto L_00361e1c; }
    r1 = r9;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r11 = (r0) ^ (0x1u);
    _cfg_wr32((sp + 0x28u), r9);
L_00361e1c:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00361f58; }
L_00361e28:;
    r2 = _cfg_rd32((r5 + 0x8u));
    r0 = (r2) + (0x14u);
    r3 = _cfg_rd32((r2 + 0x14u));
    r1 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361e60; }
    r0 = (r0) + ((r6 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r1); }
L_00361e60:;
    _cfg_wr32((sp + 0x30u), r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = (r2) + (0x14u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd32((r5 + 0x44u)); }
    if (!Z) { r1 = _cfg_rd32((r1 + (r6 << 2u))); }
    if (Z) { r1 = (sp) + (0x90u); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (r2); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r1);
    if (Z) { goto L_00361eb0; }
    r0 = (r0) + ((r6 << 4u));
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r2); }
L_00361eb0:;
    r2 = _cfg_rd32((r5 + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r9 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361f0c; }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = 0x0u;
    r2 = r6;
    { u32 _a = (sp + 0x38u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r7);
    r1 = (sp) + (0x38u);
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    if (Z) { goto L_00361f28; }
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(sp);
    r2 = r10;
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_00361f28;
L_00361f0c:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(sp);
    r2 = r6;
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0;
L_00361f28:;
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00361f58; }
    r0 = _cfg_rd32((r5 + 0x34u));
    r2 = _cfg_rd32(sp);
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = (sp) + (0x30u);
    r0 = __h18_call_003e971c(r0, r1, r2, r3);
L_00361f58:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00361dcc; }
    goto L_003621fc;
L_00361f68:;
    r5 = r7;
    { u32 _a = (r5 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x58u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00361fe8; }
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x4091f4u; }
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00361fe0; }
    goto L_00361fcc;
L_00361f98:;
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r1 + (r4 << 2u)));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00361fc8; }
    r2 = _cfg_rd32((r5 + 0x64u));
    r0 = r5;
    r1 = (r2) + ((r1 << 6u));
    r2 = _cfg_rd32(r5);
    r3 = _cfg_rd32((r2 + 0x18u));
    r2 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00361fc8:;
    r4 = (r4) + (0x1u);
L_00361fcc:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00361f98; }
L_00361fe0:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x58u), r0);
L_00361fe8:;
    r0 = _cfg_rd32((r7 + 0x54u));
    r5 = _cfg_rd32((sp + 0x34u));
    r4 = 0x0u;
    r8 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x4091f4u; }
    if (Z || (N != V)) { goto L_003621fc; }
L_00362004:;
    r0 = _cfg_rd32((r7 + 0x24u));
    r1 = _cfg_rd32(r9);
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (Z) { goto L_00362050; }
    r2 = _cfg_rd32((r5 + 0x60u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036203c; }
    r0 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362050; }
L_0036203c:;
    r0 = _cfg_rd32((r5 + 0x44u));
    r2 = r6;
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r7;
    r0 = __h18_call_003e476c(r0, r1, r2, r3);
L_00362050:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00362004; }
    goto L_003621fc;
L_00362060:;
    r9 = _cfg_rd32((r0 + 0x10u));
    r11 = 0x0u;
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r5 = r11;
    _cfg_wr32((sp + 0x28u), r0);
    if (Z || (N != V)) { goto L_003621fc; }
L_0036207c:;
    r2 = _cfg_rd32((r6 + 0x60u));
    r4 = r6;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003620c0; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r8 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { goto L_003620b4; }
    r1 = r8;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r11 = (r0) ^ (0x1u);
    _cfg_wr32((sp + 0x28u), r8);
L_003620b4:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003621f0; }
L_003620c0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r0;
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003620f4; }
    r0 = (r0) + ((r5 << 4u));
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r3); }
L_003620f4:;
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x14u);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32((r4 + 0x44u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + (r5 << 2u))); }
    if (Z) { r0 = (sp) + (0x90u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00362144; }
    r0 = (r1) + ((r5 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (!Z) { goto L_00362148; }
L_00362144:;
    r0 = 0x0u;
L_00362148:;
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003621a4; }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = 0x0u;
    r2 = r5;
    { u32 _a = (sp + 0x38u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r7);
    r1 = (sp) + (0x38u);
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    if (Z) { goto L_003621c0; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(sp);
    r2 = r10;
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    goto L_003621c0;
L_003621a4:;
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(sp);
    r2 = r5;
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0;
L_003621c0:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003621f0; }
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = _cfg_rd32(sp);
    r1 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_003e971c(r0, r1, r2, r3);
L_003621f0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (N != V) { goto L_0036207c; }
L_003621fc:;
    r0 = _cfg_rd32((sp + 0x94u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x14u), r0);
    if (N != V) { goto L_00361ce0; }
L_00362218:;
    r0 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = (r2) - (r1);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (N != V) { goto L_00361c94; }
L_0036223c:;
    sp = (sp) + (0x9cu);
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

// DECOMP_FUNC(0x0011f8f0, 1520)
// Capstone ARM: 378 instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0011f8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011f8f0");
extern "C" u32 __h18_lift_0011f8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    r4 = r1;
    r2 = 0x4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xb4u);
    r0 = _cfg_rd32(r1);
    r1 = 0x140u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (Z) { goto L_0011fecc; }
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = 0x4cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011fecc; }
    r1 = r4;
    r0 = __h18_call_0012be48(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r6) & ~(0xffu);
    r8 = (r0) | (0x1u);
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011f970; }
    r0 = r4;
    r0 = __h18_call_0012d504(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x10u), r0);
L_0011f970:;
    s[16] = r0;
    r0 = 0x0u;
    r1 = (r7) & ~(0xffu);
    r7 = (r1) | (0x1u);
    r1 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x2cu), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x20u), r0);
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x3cu), r1);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x44u), r0);
    _cfg_wr32((sp + 0x48u), r0);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x54u), r0);
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((sp + 0x5cu));
    r1 = _cfg_rd32((sp + 0x4cu));
    r11 = (sp) + (0x10u);
    r0 = (r0) & (0xc0000000u);
    r1 = (r1) & (0xc0000000u);
    r0 = (r0) & ~(0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4cu), r1);
    _cfg_wr32((sp + 0xb0u), r0);
    r6 = _cfg_rd32((r5 + 0xcu));
    r0 = r4;
    _cfg_wr32((sp + 0x10u), r4);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0011fa28; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0011fa28:;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0xb0u));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (Z) { goto L_0011fa80; }
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((sp + 0x54u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x58u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x5cu));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x50u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (sp) + (0x50u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0011fa80:;
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fab0; }
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = _cfg_rd32((sp + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fab0:;
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0xb0u), r0);
    r6 = _cfg_rd32(r5);
    r0 = r4;
    r11 = (sp) + (0x80u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x80u), r4);
    if (Z) { goto L_0011fae8; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0011fae8:;
    _cfg_wr32((sp + 0x84u), r0);
    _cfg_wr32((sp + 0x88u), r0);
    r0 = _cfg_rd32((sp + 0x8cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x8cu), r0);
    r0 = _cfg_rd32((sp + 0xb0u));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (Z) { goto L_0011fb40; }
    r1 = (sp) + (0x80u);
    r0 = _cfg_rd32((sp + 0x24u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0x84u), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x88u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x8cu), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x80u), r0);
    r0 = (sp) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0011fb40:;
    r0 = _cfg_rd32((sp + 0x84u));
    _cfg_wr32((sp + 0x88u), r0);
    r0 = _cfg_rd32((sp + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fb70; }
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = _cfg_rd32((sp + 0x84u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fb70:;
    r0 = (sp) + (0x30u);
    _cfg_wr32((sp + 0xb0u), r0);
    r6 = _cfg_rd32((r5 + 0x8u));
    r0 = r4;
    r11 = (sp) + (0x70u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x70u), r4);
    if (Z) { goto L_0011fba8; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0011fba8:;
    _cfg_wr32((sp + 0x74u), r0);
    _cfg_wr32((sp + 0x78u), r0);
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32((sp + 0xb0u));
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (Z) { goto L_0011fc00; }
    r1 = (sp) + (0x70u);
    r0 = _cfg_rd32((sp + 0x34u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0x74u), r0);
    r0 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((sp + 0x78u), r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x70u), r0);
    r0 = (sp) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0011fc00:;
    r0 = _cfg_rd32((sp + 0x74u));
    _cfg_wr32((sp + 0x78u), r0);
    r0 = _cfg_rd32((sp + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x74u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fc30; }
    r0 = _cfg_rd32((sp + 0x70u));
    r1 = _cfg_rd32((sp + 0x74u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fc30:;
    r5 = _cfg_rd32((r5 + 0x4u));
    r0 = r4;
    r11 = (sp) + (0x40u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = (sp) + (0x60u);
    if (Z) { r0 = 0x0u; }
    _cfg_wr32((sp + 0x60u), r4);
    if (Z) { goto L_0011fc64; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0011fc64:;
    _cfg_wr32((sp + 0x64u), r0);
    _cfg_wr32((sp + 0x68u), r0);
    r0 = _cfg_rd32((sp + 0x6cu));
    (void)_cfg_sub_f(r11, r6, N, Z, C, V);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    r0 = (r0) & ~(0xc0000000u);
    r5 = 0x0u;
    _cfg_wr32((sp + 0x6cu), r0);
    if (Z) { goto L_0011fcbc; }
    r1 = (sp) + (0x60u);
    r0 = _cfg_rd32((sp + 0x44u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((sp + 0x64u), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x68u), r0);
    r0 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32((sp + 0x60u), r0);
    r0 = (sp) + (0x40u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0011fcbc:;
    r0 = _cfg_rd32((sp + 0x64u));
    _cfg_wr32((sp + 0x68u), r0);
    r0 = _cfg_rd32((sp + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x64u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fcec; }
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd32((sp + 0x64u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fcec:;
    r0 = 0x420e2cu;
    r1 = (r8) & (0xffu);
    r2 = (r4) & ~(0xffu);
    r6 = (r2) | (r1);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0xcu), r6);
    _cfg_wr8((r9 + 0x10u), r5);
    _cfg_wr8((r9 + 0x11u), r5);
    _cfg_wr8((r9 + 0x12u), r0);
    _cfg_wr8((r9 + 0x13u), r0);
    _cfg_wr32((r9 + 0x14u), r5);
    _cfg_wr32((r9 + 0x18u), r5);
    _cfg_wr32((r9 + 0x1cu), r5);
    r1 = (r4) & ~(0xffu);
    _cfg_wr32((r9 + 0x20u), r5);
    r11 = (r1) | (r7);
    _cfg_wr32((r9 + 0x24u), r5);
    r1 = (sp) + (0x20u);
    r0 = (r9) + (0x40u);
    _cfg_wr32((r9 + 0x28u), r5);
    r0 = __h18_call_0012ce8c(r0, r1, r2, r3);
    r4 = (r0) - (0x40u);
    r1 = 0x1fffu;
    r0 = (r0) + (0xc0u);
    r0 = __h18_call_002b540c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x12cu), s[16]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x130u), r11);
    if (Z) { goto L_0011fd98; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r6)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = r5;
    if (Z) { goto L_0011fd98; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fd98:;
    r0 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x54u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fdc8; }
    r0 = _cfg_rd32((sp + 0x50u));
    r1 = _cfg_rd32((sp + 0x54u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fdc8:;
    r0 = _cfg_rd32((sp + 0x44u));
    _cfg_wr32((sp + 0x48u), r0);
    r0 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x44u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fdf8; }
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x44u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fdf8:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x34u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fe28; }
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32((sp + 0x34u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fe28:;
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x24u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fe58; }
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fe58:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011fe94; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r7)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = r5;
    if (Z) { goto L_0011fe94; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fe94:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r8))); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011fec8; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011fec8:;
    r0 = r4;
L_0011fecc:;
    sp = (sp) + (0xb4u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038a688, 1544)
// Capstone ARM: 383 instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0038a688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0038a688");
extern "C" u32 __h18_lift_0038a688(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x5cu);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r0);
    r0 = (r0) & (0x10u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0038ac78; }
    r0 = 0x433180u;
    r5 = 0x44ea00u;
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x0u;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x8u), s[0]);
    r4 = _cfg_rd32(r5);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r6 = 0x0u;
    r2 = (r0) + (0x1u);
    r3 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0038a720; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0038a720:;
    r0 = (r8) + (0x440u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r2 = (r1) + (0x100u);
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0038a7b4; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0038a7b4:;
    s[0] = _cfg_rd32((sp + 0x8u));
    r0 = (r8) + (0x400u);
    r0 = (r0) + (0x158u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0038a81c; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0038a81c:;
    s[0] = _cfg_rd32((sp + 0x8u));
    r0 = (r8) + (0x440u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0038a878; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0038a878:;
    r0 = (r8) + (0x440u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038ac78; }
    r0 = (r8) + (0x440u);
    r0 = _cfg_rd8s((r0 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038ac78; }
    r0 = _cfg_rd32(r8);
    r0 = (r0) & (0x20u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0038ac78; }
    r0 = (r8) + (0x400u);
    r0 = (r0) + (0xccu);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r6 = (r0) + (r1);
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r4 = _cfg_rd32(r0);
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
    if (Z) { goto L_0038a928; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0038a928:;
    r0 = _cfg_rd32((r8 + 0x10u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038a94c; }
    r1 = 0xe1u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_0038a95c;
L_0038a94c:;
    r1 = 0xe0u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
L_0038a95c:;
    r0 = _cfg_rd8((r8 + 0x414u));
    r11 = 0x15u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0038a978; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0038a9d0; }
    goto L_0038ab18;
L_0038a978:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0x13u;
    r2 = 0xdfu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0xeu;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = 0xdeu;
    r1 = 0xeu;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038ab18;
L_0038a9d0:;
    r1 = 0x3ff704u;
    r2 = 0x48u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x418u));
    r1 = 0xcccccccdu;
    r10 = 0x0u;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (r0 >> 2u);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 29u));
    r1 = (r1) & ~(0x7u);
    r7 = (r0) - (r1);
    r1 = (r7) + (0x7u);
    r0 = (r0) + (0x4u);
    r2 = _cfg_asr32(r1, 31u);
    r2 = (r1) + ((r2 >> 29u));
    r2 = (r2) & ~(0x7u);
    r1 = (r1) - (r2);
    _cfg_wr32((sp + 0x58u), r1);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 29u));
    r1 = (r1) & ~(0x7u);
    r9 = (r0) - (r1);
    r0 = (r9) + (0x7u);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 29u));
    r1 = (r1) & ~(0x7u);
    r0 = (r0) - (r1);
    _cfg_wr32((sp + 0xcu), r0);
L_0038aa48:;
    r4 = 0x0u;
    r6 = (r10) + ((r10 << 1u));
L_0038aa50:;
    r0 = (r6) + (r4);
    r1 = (sp) + (0x10u);
    r1 = (r1) + ((r0 << 3u));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r12 = _cfg_rd32(r1);
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    r3 = (r3) + (r12);
    r1 = (r1) + (r2);
    if (!Z) { goto L_0038aab8; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x155u;
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038ab00;
L_0038aab8:;
    r12 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((sp + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_0038aaec; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x156u;
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038ab00;
L_0038aaec:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x154u;
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0038ab00:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0038aa50; }
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0038aa48; }
L_0038ab18:;
    r0 = _cfg_rd32((r8 + 0x10u));
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z || (N != V)) { r5 = 0x6bu; }
    if (!Z && (N == V)) { r5 = 0x69u; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0038ab8c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!Z && (N == V)) { r6 = 0x6u; }
    if (Z || (N != V)) { goto L_0038abfc; }
L_0038ab44:;
    r1 = (r5) + (r4);
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x8u));
    s[0] = s[16];
    _cfg_wr32((sp + 0x4u), r4);
    r1 = (r1) + (r0);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32((r8 + 0x41cu));
    r3 = 0x13u;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038ab44; }
    goto L_0038abfc;
L_0038ab8c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x320202ffu; }
    if (!Z && (N == V)) { s[17] = 0x0u; }
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0038abfc; }
L_0038aba0:;
    r1 = (r5) + (r4);
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    r1 = _cfg_rd32((sp + 0x8u));
    s[0] = r12;
    s[2] = s[17];
    r3 = (r2) + (r1);
    r0 = (r8) + ((r4 << 7u));
    s[4] = s[16];
    r2 = (r0) + (0x14u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r3;
    s[3] = s[2];
    r1 = r6;
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038aba0; }
L_0038abfc:;
    r5 = 0x44ea00u;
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
    if (Z) { goto L_0038ac48; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0038ac48:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_0038ac78:;
    sp = (sp) + (0x5cu);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00153f8c, 1552)
// Capstone ARM: 385 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00153f8c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a06000, 0xe1a05001, 0xe3a02004\n"
        ".word 0xed2d8b02, 0xe24dd010, 0xe5910000, 0xe3a01070\n"
        ".word 0xe5903008, 0xe1a00005, 0xe12fff33, 0xe3500000\n"
        ".word 0x0a000170, 0xe1a04000, 0xe3a00001, 0xe584000c\n"
        ".word 0xe59f03d0, 0xe3a01000, 0xe5841008, 0xe8840021\n"
        ".word 0xe3a0a001, 0xe5841010, 0xe5841014, 0xe5841018\n"
        ".word 0xe594201c, 0xe5841020, 0xe59f33b8, 0xe2022103\n"
        ".word 0xe3c22103, 0xe584201c, 0xe5841024, 0xe5841028\n"
        ".word 0xe594202c, 0xe59fc3a0, 0xed9f8ae4, 0xe2022103\n"
        ".word 0xe3c22103, 0xe584202c, 0xe5843030, 0xe584c034\n"
        ".word 0xeddf8add, 0xed848a0f, 0xed848a0e, 0xedc48a10\n"
        ".word 0xe2843044, 0xe59f2368, 0xe59f0370, 0xe3a05000\n"
        ".word 0xec838a02, 0xe5841050, 0xe584204c, 0xe5841054\n"
        ".word 0xe5c4a058, 0xe5c41059, 0xe5c4105a, 0xe5840000\n"
        ".word 0xe5c4105b, 0xe5c4105c, 0xe5c4105d, 0xe5841060\n"
        ".word 0xe5841064, 0xe5841068, 0xe594106c, 0xe2011103\n"
        ".word 0xe3c11103, 0xe584106c, 0xe5960000, 0xe5967008\n"
        ".word 0xe5968004, 0xe1d690dc, 0xe5840054, 0xedc48a10\n"
        ".word 0xed848a11, 0xe5901014, 0xe5841048, 0xed848a0f\n"
        ".word 0xed848a0e, 0xe5d00010, 0xe3500000, 0x02821000\n"
        ".word 0x0a000002, 0xe3500001, 0x059f12e4, 0x1a000000\n"
        ".word 0xe584104c, 0xe5c4a058, 0xe5940004, 0xe1a01108\n"
        ".word 0xe5902000, 0xe5923008, 0xe3a02004, 0xe12fff33\n"
        ".word 0xe1b01000, 0x03855102, 0xe2150102, 0x4a000055\n"
        ".word 0xe5943004, 0xe58d1004, 0xe58d1008, 0xe59d100c\n"
        ".word 0xe2840010, 0xe1a0200d, 0xe2011103, 0xe1811008\n"
        ".word 0xe3c11103, 0xe1500002, 0xe58d3000, 0xe58d100c\n"
        ".word 0x0a000009, 0xe5908004, 0xe89d100e, 0xe58d8004\n"
        ".word 0xe5908008, 0xe58d8008, 0xe590800c, 0xe58d800c\n"
        ".word 0xe5908000, 0xe58d8000, 0xe880100e, 0xe59d0004\n"
        ".word 0xe58d0008, 0xe59d0000, 0xe3500000, 0x159d0004\n"
        ".word 0x13500000, 0x0a000004, 0xe59d0000, 0xe59d1004\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe5940004\n"
        ".word 0xe1a01107, 0xe5902000, 0xe5923008, 0xe3a02004\n"
        ".word 0xe12fff33, 0xe1b01000, 0x03855102, 0xe2150102\n"
        ".word 0x4a000028, 0xe594c004, 0xe58d1004, 0xe58d1008\n"
        ".word 0xe59d100c, 0xe2840020, 0xe1a0200d, 0xe2011103\n"
        ".word 0xe1811007, 0xe3c11103, 0xe1500002, 0xe58dc000\n"
        ".word 0xe58d100c, 0x0a00000f, 0xedd01a01, 0xed9d2a01\n"
        ".word 0xed9d0a02, 0xedcd1a01, 0xedd01a02, 0xee011a10\n"
        ".word 0xedcd1a02, 0xedd01a03, 0xee00ca90, 0xedcd1a03\n"
        ".word 0xedd01a00, 0xedcd1a00, 0xed802a01, 0xed800a02\n"
        ".word 0xed801a03, 0xedc00a00, 0xe59d0004, 0xe58d0008\n"
        ".word 0xe59d0000, 0xe3500000, 0x159d0004, 0x13500000\n"
        ".word 0x0a000004, 0xe59d0000, 0xe59d1004, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe2150102, 0x4a0000c4\n"
        ".word 0xe3590000, 0x0a0000c2, 0xe5940004, 0xe1a01307\n"
        ".word 0xe5902000, 0xe5923008, 0xe3a02004, 0xe12fff33\n"
        ".word 0xe1b01000, 0x0a00004b, 0xe5943004, 0xe58d1004\n"
        ".word 0xe58d1008, 0xe59d100c, 0xe2840060, 0xe1a0200d\n"
        ".word 0xe2011103, 0xe1811007, 0xe3c11103, 0xe1500002\n"
        ".word 0xe58d3000, 0xe58d100c, 0x0a000009, 0xe5905004\n"
        ".word 0xe89d100e, 0xe58d5004, 0xe5905008, 0xe58d5008\n"
        ".word 0xe590500c, 0xe58d500c, 0xe5905000, 0xe58d5000\n"
        ".word 0xe880100e, 0xe1cd00d4, 0xe1510000, 0x80412000\n"
        ".word 0xe0413000, 0x81a02c82, 0x81a02fa2, 0x93a02000\n"
        ".word 0xe2821001, 0xe08a2343, 0xe1520001, 0xda000002\n"
        ".word 0xe2811002, 0xe1520001, 0xcafffffc, 0xe58d0008\n"
        ".word 0xe59d0000, 0xe3500000, 0x159d1004, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5960000, 0xe5941068, 0xe5942064, 0xe5908018\n"
        ".word 0xe0410002, 0xe1580340, 0xaa00001a, 0xe3580000\n"
        ".word 0xb3a08000, 0xe1580340, 0xb0681340, 0xb2011001\n"
        ".word 0xa3a01000, 0xe0811008, 0xe1510340, 0xe1a03008\n"
        ".word 0xaa000002, 0xe2811002, 0xe1510340, 0xbafffffc\n"
        ".word 0xe0821303, 0xea000075, 0x004210b0, 0x3f800000\n"
        ".word 0x00000000, 0x0015555c, 0x00421ca0, 0x00421cd4\n"
        ".word 0x004211b8, 0x00151404, 0xe3a00102, 0xe3500000\n"
        ".word 0xaaffffb0, 0xea00006a, 0xe594006c, 0xe3c00103\n"
        ".word 0xe1500008, 0xaa000008, 0xe5940060, 0xe3500000\n"
        ".word 0x0a000003, 0xe594006c, 0xe2000103, 0xe3500101\n"
        ".word 0x0a00000f, 0xe594006c, 0xe3c08103, 0xe1c406d4\n"
        ".word 0xe0410000, 0xe1a05340, 0xe1550008, 0xb59f7170\n"
        ".word 0xb59f9170, 0xaa000053, 0xe5940064, 0xe0906305\n"
        ".word 0x0a00004d, 0xe5970000, 0xe3100001, 0x1a000043\n"
        ".word 0xea00002e, 0xe5940060, 0xe1a01308, 0xe5902000\n"
        ".word 0xe5923008, 0xe3a02020, 0xe12fff33, 0xe2845064\n"
        ".word 0xe1a0a000, 0xe8950220, 0xe3a06000, 0xe1550009\n"
        ".word 0x11a0600a, 0x0a000012, 0xe1b00006, 0x0a000009\n"
        ".word 0xe1a07006, 0xe1a01005, 0xeb05af0a, 0xe2851030\n"
        ".word 0xe2870030, 0xe891000e, 0xe8800006, 0xe5873038\n"
        ".word 0xe595103c, 0xe587103c, 0xe2855040, 0xe1550009\n"
        ".word 0xe2866040, 0x1affffef, 0xe1c406d4, 0xe0410000\n"
        ".word 0xe1a06340, 0xe5941064, 0xe3510000, 0x0a000003\n"
        ".word 0xe5940060, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe08a1306, 0xe5841068, 0xe584a064, 0xe594006c\n"
        ".word 0xe2001103, 0xe1811008, 0xe584106c, 0xeaffffc2\n"
        ".word 0xe59f008c, 0xfa05aef3, 0xe3500000, 0xe320f000\n"
        ".word 0x0a00000e, 0xe59f0080, 0xe2801010, 0xedc08a00\n"
        ".word 0xed808a01, 0xed808a02, 0xed808a03, 0xec818a02\n"
        ".word 0xe2801024, 0xed808a06, 0xed808a07, 0xed808a08\n"
        ".word 0xec818a02, 0xed808a0b, 0xe59f0044, 0xe1a00000\n"
        ".word 0xe59f1044, 0xe1a00006, 0xeb05aed6, 0xedc68a0c\n"
        ".word 0xedc68a0d, 0xedc68a0e, 0xe586903c, 0xe2855001\n"
        ".word 0xe1550008, 0xbaffffab, 0xe5940064, 0xe0801308\n"
        ".word 0xe5841068, 0xe1a00004, 0xe28dd010, 0xecbd8b02\n"
        ".word 0xe8bd87f0, 0x00476634, 0x00000801, 0x004efd6c\n"
    );
}

// DECOMP_FUNC(0x003883c8, 1556)
// Capstone ARM: 388 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003883c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003883c8");
extern "C" u32 __h18_lift_003883c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r4 = r3;
    r8 = r2;
    r9 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x104u);
    r0 = _cfg_rd8((r3 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003889cc; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (N != V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N != V) { goto L_003889cc; }
    r7 = 0x476638u;
    _cfg_wr32((r4 + 0x34u), s[0]);
    s[19] = 0x0u;
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32(r7);
    r6 = 0x0u;
    r5 = r6;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00388480; }
    r0 = (r7) + (0x0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00388480; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[19]);
    _cfg_wr32((r0 + 0x8u), s[19]);
    _cfg_wr32((r0 + 0xcu), s[19]);
    _cfg_wr32((r0 + 0x10u), s[19]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[19]);
    _cfg_wr32((r0 + 0x1cu), s[19]);
    _cfg_wr32((r0 + 0x20u), s[19]);
    _cfg_wr32((r0 + 0x24u), s[19]);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[19]);
    _cfg_wr32((r0 + 0x30u), s[19]);
    _cfg_wr32((r0 + 0x34u), s[19]);
    _cfg_wr32((r0 + 0x38u), s[19]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    r0 = (r7) + (0x0u);
    r0 = r0;
L_00388480:;
    r1 = 0x4efd9cu;
    r0 = (sp) + (0x48u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003884f8; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003884f8; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[19]);
    _cfg_wr32((r0 + 0x8u), s[19]);
    _cfg_wr32((r0 + 0xcu), s[19]);
    _cfg_wr32((r0 + 0x10u), s[19]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[19]);
    _cfg_wr32((r0 + 0x1cu), s[19]);
    _cfg_wr32((r0 + 0x20u), s[19]);
    _cfg_wr32((r0 + 0x24u), s[19]);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[19]);
    _cfg_wr32((r0 + 0x30u), s[19]);
    _cfg_wr32((r0 + 0x34u), s[19]);
    _cfg_wr32((r0 + 0x38u), s[19]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    r0 = 0x476638u;
    r0 = r0;
L_003884f8:;
    r1 = 0x4efd9cu;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[17] = s[16];
    s[18] = s[16];
    s[0] = _cfg_rd32((r4 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x30u));
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x28u));
    r0 = s[0];
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x2cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V); }
    if (Z) { goto L_00388564; }
    r0 = _cfg_rd16s((r4 + 0x3au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[17] = s[0]; }
    if (Z) { s[18] = s[16]; }
    if (Z) { goto L_00388560; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { s[17] = s[0]; }
    if (Z) { s[17] = s[16]; }
    s[18] = _cfg_rd32((r4 + 0x2cu));
L_00388560:;
    r6 = 0x1u;
L_00388564:;
    r0 = _cfg_rd8((r4 + 0x3du));
    s[20] = 0x4222f983u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00388740; }
    r0 = _cfg_rd8((r4 + 0x3cu));
    r7 = 0x2002u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003885f0; }
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1au));
    r2 = (sp) + (0x8u);
    r1 = (0x0u) - (r1);
    s[0] = r1;
    r0 = (0x0u) - (r0);
    s[2] = r0;
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x8u), r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), s[1]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_003885f0:;
    s[3] = _cfg_rd32((r4 + 0x40u));
    s[1] = s[16];
    r0 = 0x0u;
    s[2] = s[3];
    r1 = 0x3f800000u;
    r2 = (sp) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), s[2]);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), s[1]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00388690; }
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[0] = s[19];
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[1] = s[0];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = (sp) + (0x48u);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_00388690:;
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1cu));
    r12 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) + (_cfg_asr32(r2, 12u));
    s[1] = r1;
    r3 = _cfg_rd16s((r4 + 0x1au));
    s[0] = r0;
    s[3] = _cfg_rd32((r4 + 0x34u));
    r2 = (r3) + (_cfg_asr32(r12, 12u));
    r0 = (0x0u) - (r2);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x10u), r0);
    r2 = (sp) + (0x8u);
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[2]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[1]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003888cc;
L_00388740:;
    r3 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd16s((r4 + 0x18u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16s((r4 + 0x1au));
    r0 = (r0) + (_cfg_asr32(r3, 12u));
    s[0] = r0;
    r1 = (r1) + (_cfg_asr32(r2, 12u));
    s[1] = _cfg_rd32((r4 + 0x34u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r1;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0x8u), r1);
    r7 = 0x2u;
    r2 = (sp) + (0x8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x14u), s[1]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003887f4; }
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[0] = s[19];
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[1] = s[0];
    r0 = __h18_call_002b22fc(r0, r1, r2, r3);
    r1 = (sp) + (0x48u);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_003887f4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00388854; }
    _cfg_wr32((sp + 0x8u), s[17]);
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), s[18]);
    s[0] = s[16];
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), s[0]);
    r1 = 0x3f800000u;
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r2 = (sp) + (0x8u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_00388854:;
    r0 = _cfg_rd8((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003888cc; }
    r1 = _cfg_rd16s((r4 + 0x18u));
    r0 = _cfg_rd16s((r4 + 0x1au));
    r2 = (sp) + (0x8u);
    r1 = (0x0u) - (r1);
    s[0] = r1;
    r0 = (0x0u) - (r0);
    s[1] = r0;
    r0 = 0x0u;
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0xcu), r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x8u), r1);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), s[1]);
    _cfg_wr32((sp + 0x28u), r0);
    { u32 _a = (sp + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x34u), s[19]);
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_003888cc:;
    r10 = 0x44ea00u;
    r1 = (sp) + (0x48u);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002b9438(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00388950; }
    r0 = r9;
    r2 = r8;
    r1 = 0x15u;
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd32((r0 + 0x4u)); }
    r0 = _cfg_rd32(r4);
    if (Z) { r5 = r11; }
    r1 = r8;
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = 0x0u;
    r2 = r3;
    _cfg_wr32(sp, r0);
    r1 = r7;
    r0 = (sp) + (0xc8u);
    r0 = __h18_call_002a7060(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = r6;
    r1 = (sp) + (0xc8u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a8d68(r0, r1, r2, r3);
L_00388950:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xb8u), s[16]);
    _cfg_wr32((sp + 0xbcu), s[16]);
    _cfg_wr32((sp + 0xc0u), s[16]);
    _cfg_wr32((sp + 0xc4u), s[16]);
    _cfg_wr32((sp + 0xa8u), s[16]);
    _cfg_wr32((sp + 0xacu), s[16]);
    _cfg_wr32((sp + 0xb0u), s[16]);
    _cfg_wr32((sp + 0xb4u), s[16]);
    _cfg_wr32((sp + 0x98u), s[16]);
    _cfg_wr32((sp + 0x9cu), s[16]);
    _cfg_wr32((sp + 0xa0u), s[16]);
    _cfg_wr32((sp + 0xa4u), s[16]);
    _cfg_wr32((sp + 0x88u), s[16]);
    _cfg_wr32((sp + 0x8cu), s[16]);
    _cfg_wr32((sp + 0x90u), s[16]);
    _cfg_wr32((sp + 0x94u), s[16]);
    r12 = 0x1u;
    r3 = (sp) + (0xb8u);
    r2 = (sp) + (0xa8u);
    r1 = (sp) + (0x98u);
    r0 = (sp) + (0x88u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r11);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002b217c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
L_003889cc:;
    sp = (sp) + (0x104u);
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
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001dd178, 1600)
// Capstone ARM: 398 instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_001dd178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dd178");
extern "C" u32 __h18_lift_001dd178(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[696];
    _cfg_zero_sp(sp_buf, 696u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 696));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    sp = (sp) - (0x234u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001dd1c0; case 1u: goto L_001dd410; case 2u: goto L_001dd508; case 3u: goto L_001dd550; case 4u: goto L_001dd590; case 5u: goto L_001dd5a4; case 6u: goto L_001dd790; case 7u: goto L_001dd610; case 8u: goto L_001dd624; case 9u: goto L_001dd778; default: break; } }
    goto L_001dd7a4;
L_001dd1c0:;
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dd408; }
    r1 = r11;
    r0 = 0x8u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd1f0; }
    r1 = 0x420a8cu;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_001dd1f0:;
    r10 = 0x0u;
    _cfg_wr32((r4 + 0x5cu), r0);
    r8 = (r0) + (0x4u);
    r7 = (0x1dd204u) + (0x2ccu);
    r6 = (sp) + (0x4u);
    r0 = (sp) + (0x220u);
    _cfg_wr32((sp + 0x220u), r10);
    _cfg_wr32((sp + 0x224u), r10);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9427u)(r0, r1, r2, r3);
    r9 = 0x105u;
L_001dd218:;
    r2 = (sp) + (0x220u);
    r0 = r7;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9409u)(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001dd258; }
    r2 = r0;
    r3 = (sp) + (0x220u);
    r1 = r7;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c6389u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x2u); }
    if (!Z) { r7 = (r7) + (r5); }
    if (!Z) { goto L_001dd218; }
L_001dd258:;
    r1 = (sp) + (0x4u);
    r0 = r8;
    _cfg_wr16(r6, r10);
    r0 = __h18_call_00355fe0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!N) { goto L_001dd280; }
    r1 = 0x1dd27cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_001dd280:;
    r0 = _cfg_rd32((r4 + 0x5cu));
    r2 = (sp) + (0x8u);
    r3 = 0x1u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0035606c(r0, r1, r2, r3);
    r2 = 0x1dd2a0u;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = r2; }
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd2d0; }
    r0 = _cfg_rd8((sp + 0x224u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dd280; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x60u), r0);
    goto L_001dd280;
L_001dd2d0:;
    r5 = _cfg_rd32((r4 + 0x5cu));
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_00262b28(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
    r1 = _cfg_rd32((r4 + 0x60u));
    r0 = 0x228u;
    r0 = (r1) * (r0);
    r1 = r11;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x64u), r0);
    r0 = _cfg_rd32((r4 + 0x5cu));
    r5 = 0x0u;
    r8 = (0x1dd308u) + (0x1c8u);
    r11 = (r0) + (0x4u);
    r7 = (sp) + (0x4u);
    r0 = (sp) + (0x220u);
    _cfg_wr32((sp + 0x220u), r10);
    _cfg_wr32((sp + 0x224u), r10);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9427u)(r0, r1, r2, r3);
L_001dd31c:;
    r2 = (sp) + (0x220u);
    r1 = r9;
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9409u)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_001dd35c; }
    r2 = r0;
    r3 = (sp) + (0x220u);
    r1 = r8;
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c6389u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (0x2u); }
    if (!Z) { r8 = (r8) + (r6); }
    if (!Z) { goto L_001dd31c; }
L_001dd35c:;
    r1 = (sp) + (0x4u);
    r0 = r11;
    _cfg_wr16(r7, r10);
    r0 = __h18_call_00355fe0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!N) { goto L_001dd384; }
    r1 = 0x1dd380u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_001dd384:;
    r7 = 0x21cu;
L_001dd388:;
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = (r5) + ((r5 << 2u));
    r6 = (r1) + ((r5 << 6u));
    r3 = 0x1u;
    r2 = (r0) + ((r6 << 3u));
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0035606c(r0, r1, r2, r3);
    r1 = 0x1dd3b4u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd3dc; }
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = (r7) + ((r6 << 3u));
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = (r5) + (0x1u); }
    goto L_001dd388;
L_001dd3dc:;
    r5 = _cfg_rd32((r4 + 0x5cu));
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_00262b28(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r10);
    r0 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd404; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001dd404:;
    _cfg_wr32((r4 + 0x5cu), r10);
L_001dd408:;
    r0 = 0x1u;
    goto L_001dd4c4;
L_001dd410:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd448; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x68u), r0);
    if (N != V) { r0 = _cfg_rd32((r4 + 0x60u)); }
    if (N != V) { r0 = (r0) - (0x1u); }
    if (N == V) { goto L_001dd7a4; }
L_001dd440:;
    _cfg_wr32((r4 + 0x68u), r0);
    goto L_001dd7a4;
L_001dd448:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd47c; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd32((r4 + 0x60u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x68u), r0);
    if (N == V) { r0 = 0x0u; }
    if (N != V) { goto L_001dd7a4; }
    goto L_001dd440;
L_001dd47c:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd4f0; }
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd32((r4 + 0x64u));
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r2 = 0x40u;
    r1 = (r1) + ((r0 << 3u));
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00262a55u)(r0, r1, r2, r3);
    r2 = (sp) + (0x8u);
    r1 = (0x1dd4bcu) + (0x24u);
    r0 = (r4) + (0x1bu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x2u;
L_001dd4c4:;
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_001dd7a4;
L_001dd4f0:;
    r0 = 0x2u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x9u; }
    if (!Z) { goto L_001dd4c4; }
    goto L_001dd7a4;
L_001dd508:;
    r1 = 0x44d048u;
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
    r0 = __h18_call_00104df8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e143c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0020fd8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0018af58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0017fb6c(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x10u), r0);
L_001dd550:;
    r0 = (r4) + (0x1bu);
    r0 = __h18_call_0032b5f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    _cfg_wr32((r4 + 0x14u), r0);
    if (Z) { goto L_001dd588; }
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    goto L_001dd4c4;
L_001dd588:;
    r0 = 0x7u;
    goto L_001dd4c4;
L_001dd590:;
    /* nop/hint */
    r0 = __h18_call_001a13d8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
L_001dd5a4:;
    /* nop/hint */
    r0 = __h18_call_0032bc14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd5d0; }
    r0 = 0x9u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd6a4; }
    goto L_001dd6b8;
L_001dd5d0:;
    r0 = _cfg_rd8((r4 + 0x19u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd608; }
    r1 = 0x0u;
    r2 = (~(0x0u));
    r0 = r1;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0x6u;
    /* nop/hint */
    goto L_001dd4c4;
L_001dd608:;
    r0 = 0x7u;
    _cfg_wr32((r4 + 0x10u), r0);
L_001dd610:;
    /* nop/hint */
    r0 = __h18_call_0032bda8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
L_001dd624:;
    /* nop/hint */
    r0 = __h18_call_0017fdb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00106024(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00105e9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0010368c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001065f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c5a6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003338fc(r0, r1, r2, r3);
    r1 = 0x44d048u;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
    r1 = _cfg_rd8((r4 + 0x5bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dd4c4; }
    r0 = 0x9u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd8((r4 + 0x19u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dd7a4; }
    goto L_001dd714;
L_001dd6a4:;
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dd700; }
L_001dd6b8:;
    r0 = _cfg_rd8((r4 + 0x1au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd700; }
    r0 = _cfg_rd8((r4 + 0x19u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd608; }
    r1 = 0x0u;
    r2 = (~(0x0u));
    r0 = r1;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x6cu), s[0]);
    goto L_001dd4c4;
L_001dd700:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001dd7a4; }
    goto L_001dd610;
L_001dd714:;
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dd74c; }
    r2 = (~(0x0u));
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dd7a4;
L_001dd74c:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dd7a4;
L_001dd778:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_001dd7a8; }
    goto L_001dd7a4;
L_001dd790:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dd588; }
L_001dd7a4:;
    r0 = 0x0u;
L_001dd7a8:;
    sp = (sp) + (0x234u);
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

// DECOMP_FUNC(0x00371d68, 1600)
// Capstone ARM: 397 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void func_00371d68() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff8, 0xe1a05000, 0xe3a0a000, 0xe59f0620\n"
        ".word 0xe5850000, 0xe5d511f7, 0xe3a00002, 0xe1d00001\n"
        ".word 0x1a000004, 0xe585a17c, 0xe585a180, 0xe5950184\n"
        ".word 0xe2000103, 0xe5850184, 0xe5950174, 0xe5954170\n"
        ".word 0xe5956004, 0xe1540000, 0x0a00000c, 0xe5940000\n"
        ".word 0xe3500000, 0x10801004, 0xe5960000, 0x01a0100a\n"
        ".word 0xe590200c, 0xe1a00006, 0xe12fff32, 0xe5962000\n"
        ".word 0xe1a00006, 0xe1a01004, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5959158, 0xe3590000, 0x0a000023, 0xe2894008\n"
        ".word 0xe8940110, 0xe1540008, 0x0a00000f, 0xe5946000\n"
        ".word 0xe5967004, 0xe3570000, 0x0a000008, 0xe5960000\n"
        ".word 0xe5901004, 0xe1a00006, 0xe12fff31, 0xe5970000\n"
        ".word 0xe1a01006, 0xe590200c, 0xe1a00007, 0xe12fff32\n"
        ".word 0xe2844004, 0xe1540008, 0x1affffef, 0xe5991008\n"
        ".word 0xe589100c, 0xe5990004, 0xe1b02000, 0x13510000\n"
        ".word 0x0a000003, 0xe5920000, 0xe590300c, 0xe1a00002\n"
        ".word 0xe12fff33, 0xe5990000, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01009, 0xe12fff32, 0xe585a158, 0xe595915c\n"
        ".word 0xe3590000, 0x0a000022, 0xe2894008, 0xe8940110\n"
        ".word 0xe1540008, 0x0a00000f, 0xe5946000, 0xe5967004\n"
        ".word 0xe3570000, 0x0a000008, 0xe5960000, 0xe5901004\n"
        ".word 0xe1a00006, 0xe12fff31, 0xe5970000, 0xe1a01006\n"
        ".word 0xe590200c, 0xe1a00007, 0xe12fff32, 0xe2844004\n"
        ".word 0xe1540008, 0x1affffef, 0xe5991008, 0xe589100c\n"
        ".word 0xe5990004, 0xe3500000, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe5990000\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01009, 0xe12fff32\n"
        ".word 0xe585a15c, 0xe5d501f7, 0xe3a0b001, 0xe1db0000\n"
        ".word 0x0a000015, 0xe2854f59, 0xe8940090, 0xe1540007\n"
        ".word 0x0a00000f, 0xe5946000, 0xe3560000, 0x0a000009\n"
        ".word 0xe5960000, 0xe5901000, 0xe1a00006, 0xe12fff31\n"
        ".word 0xe5960004, 0xe5901000, 0xe591200c, 0xe1a01006\n"
        ".word 0xe12fff32, 0xe584a000, 0xe2844004, 0xe1540007\n"
        ".word 0x1affffef, 0xe5950164, 0xe5850168, 0xe5954148\n"
        ".word 0xe3540000, 0x0a000009, 0xe5940000, 0xe5901000\n"
        ".word 0xe1a00004, 0xe12fff31, 0xe5940004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01004, 0xe12fff32, 0xe585a148\n"
        ".word 0xe5954150, 0xe3540000, 0x0a000009, 0xe5940000\n"
        ".word 0xe5901000, 0xe1a00004, 0xe12fff31, 0xe5940004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01004, 0xe12fff32\n"
        ".word 0xe585a150, 0xe2854f82, 0xe1c400d0, 0xe3500000\n"
        ".word 0xe5851210, 0x15941004, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe2444010\n"
        ".word 0xe1c400d0, 0xe3500000, 0xe5841008, 0x15941004\n"
        ".word 0x13510000, 0x0a000002, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe534500c, 0xe3550000, 0x15d40004\n"
        ".word 0x13500000, 0x0a000008, 0xe5950000, 0xe5901000\n"
        ".word 0xe1a00005, 0xe12fff31, 0xe5950004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01005, 0xe12fff32, 0xe2444074\n"
        ".word 0xe2841004, 0xe8910006, 0xe1520001, 0x80420001\n"
        ".word 0xe0423001, 0x81a00e00, 0xe08b31c3, 0x81a00fa0\n"
        ".word 0x93a00000, 0xe2800001, 0xe1530000, 0xc0422001\n"
        ".word 0xc08b21c2, 0xda000002, 0xe2800002, 0xe1520000\n"
        ".word 0xcafffffc, 0xe5841008, 0xe5940000, 0xe3500000\n"
        ".word 0x13510000, 0x0a000002, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe2444018, 0xe1c400d0, 0xe3500000\n"
        ".word 0xe5841008, 0x15941004, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe59f0294\n"
        ".word 0xe2448e16, 0xe5040160, 0xe5149030, 0xe3590000\n"
        ".word 0x0a000022, 0xe2894008, 0xe8940090, 0xe1540007\n"
        ".word 0x0a00000f, 0xe5945000, 0xe5956004, 0xe3560000\n"
        ".word 0x0a000008, 0xe5950000, 0xe5901004, 0xe1a00005\n"
        ".word 0xe12fff31, 0xe5960000, 0xe1a01005, 0xe590200c\n"
        ".word 0xe1a00006, 0xe12fff32, 0xe2844004, 0xe1540007\n"
        ".word 0x1affffef, 0xe5991008, 0xe589100c, 0xe5990004\n"
        ".word 0xe3500000, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe5990000, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01009, 0xe12fff32, 0xe588a130\n"
        ".word 0xe598300c, 0xe59f01f0, 0xe3530000, 0x12831018\n"
        ".word 0xe5880000, 0x18910006, 0x0a000024, 0xe1510002\n"
        ".word 0x15910000, 0x11500008, 0x12811004, 0x1afffffa\n"
        ".word 0xe1510002, 0xe1a00001, 0x0a000015, 0xe2801004\n"
        ".word 0xe0422001, 0xe1a0c142, 0xe35c0000, 0xda000010\n"
        ".word 0xe1b0ce82, 0x5a000003, 0xe591c000, 0xe2811004\n"
        ".word 0xe15c0008, 0x1480c004, 0xe1b021c2, 0x0a000008\n"
        ".word 0xe5914000, 0xe1540008, 0x14804004, 0xe5b1c004\n"
        ".word 0xe2811004, 0xe15c0008, 0x1480c004, 0xe2522001\n"
        ".word 0x1afffff6, 0xe593101c, 0xe583001c, 0xe1510000\n"
        ".word 0x13a01001, 0x03a01000, 0xe3510000, 0x1588a00c\n"
        ".word 0xe5989034, 0xe3590000, 0x0a000022, 0xe2894008\n"
        ".word 0xe8940090, 0xe1540007, 0x0a00000f, 0xe5945000\n"
        ".word 0xe5956004, 0xe3560000, 0x0a000008, 0xe5950000\n"
        ".word 0xe5901004, 0xe1a00005, 0xe12fff31, 0xe5960000\n"
        ".word 0xe1a01005, 0xe590200c, 0xe1a00006, 0xe12fff32\n"
        ".word 0xe2844004, 0xe1540007, 0x1affffef, 0xe5991008\n"
        ".word 0xe589100c, 0xe5990004, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5990000, 0xe5901000, 0xe591200c, 0xe1a01009\n"
        ".word 0xe12fff32, 0xe588a034, 0xe5b84028, 0xe3540000\n"
        ".word 0x15d80004, 0x13500000, 0x0a000008, 0xe5940000\n"
        ".word 0xe5901000, 0xe1a00004, 0xe12fff31, 0xe5940004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01004, 0xe12fff32\n"
        ".word 0xe2480010, 0xe2483018, 0xe8900005, 0xe3a01001\n"
        ".word 0xe0422000, 0xe08bc142, 0xe35c0001, 0xc08bc142\n"
        ".word 0xda000006, 0xe5902000, 0xe2811001, 0xe2800004\n"
        ".word 0xe3520000, 0x1582a00c, 0xe15c0001, 0xcafffff8\n"
        ".word 0xe5930008, 0xe2834004, 0xe583000c, 0xe5930004\n"
        ".word 0xe3500000, 0x15941004, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe2440014\n"
        ".word 0xe8bd8ff8, 0x00421434, 0x00420e80, 0x00421510\n"
    );
}

// DECOMP_FUNC(0x00113708, 1616)
// Capstone ARM: 399 instructions through unconditional pop; 20 trailing data bytes.
extern "C" __attribute__((naked)) void ui_func_00113708() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe1a07000, 0xe59f839c, 0xed2d8b0a\n"
        ".word 0xe24dd054, 0xe5984000, 0xeddf8ae4, 0xe3540000\n"
        ".word 0x0a000182, 0xe5940014, 0xeddfaae1, 0xe3a010ff\n"
        ".word 0xe3500000, 0xe3a05000, 0xda000025, 0xe2600000\n"
        ".word 0xe0800180, 0xe0816080, 0xe3560000, 0xb3a06000\n"
        ".word 0xe3570000, 0x0a000060, 0xe5980004, 0xe2400010\n"
        ".word 0xe3500000, 0xe5880004, 0xb5885004, 0xe5980008\n"
        ".word 0xe2400010, 0xe3500000, 0xe5880008, 0xb5885008\n"
        ".word 0xe598000c, 0xe240000a, 0xe3500000, 0xe588000c\n"
        ".word 0xb588500c, 0xe5980010, 0xe240000a, 0xe3500000\n"
        ".word 0xe5880010, 0xb5885010, 0xe5980014, 0xe2400004\n"
        ".word 0xe3500000, 0xe5880014, 0xb5885014, 0xe5980018\n"
        ".word 0xe2400008, 0xe3500000, 0xe5880018, 0xb5885018\n"
        ".word 0xea000041, 0xe5940010, 0xe350000a, 0xb5885004\n"
        ".word 0xba000004, 0xe240200a, 0xe0822082, 0xe35200ff\n"
        ".word 0xe5882004, 0xc5881004, 0xe3500014, 0xb5885008\n"
        ".word 0xba000004, 0xe1a02180, 0xe24220a0, 0xe35200ff\n"
        ".word 0xe5882008, 0xc5881008, 0xe3500006, 0xb588500c\n"
        ".word 0xba000004, 0xe2402006, 0xe0622182, 0xe35200ff\n"
        ".word 0xe588200c, 0xc588100c, 0xe0802100, 0xe35200ff\n"
        ".word 0xe5882010, 0xc5881010, 0xe3500008, 0xb5885014\n"
        ".word 0xba00000c, 0xe3a01040, 0xe2400008, 0xe3500028\n"
        ".word 0xe5881014, 0xaa000007, 0xee000a10, 0xed9f1a91\n"
        ".word 0xeddf0a91, 0xeef81ac0, 0xeeb00a6a, 0xeb004210\n"
        ".word 0xeebd0ac0, 0xed880a05, 0xe5940010, 0xe3500019\n"
        ".word 0xba00000f, 0xe3a01030, 0xe350003c, 0xe5881018\n"
        ".word 0xaa00000c, 0xe2400019, 0xee000a10, 0xed9f1a83\n"
        ".word 0xeddf0a83, 0xeef81ac0, 0xeeb00a6a, 0xeb004200\n"
        ".word 0xeefd0ac0, 0xee100a90, 0xe3500000, 0xe5880018\n"
        ".word 0xaa000000, 0xe5885018, 0xe3a060ff, 0xe59f91e8\n"
        ".word 0xed9f9a78, 0xe3a01000, 0xe3a00001, 0xe5994000\n"
        ".word 0xeb06c99f, 0xe2844a01, 0xe2844f93, 0xe5941000\n"
        ".word 0xe2812001, 0xe0843101, 0xe5931008, 0xe0843102\n"
        ".word 0xe5842000, 0xe5830008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01510000, 0x0a000002, 0xe594101c, 0xe12fff31\n"
        ".word 0xe5c45018, 0xe5994000, 0xe3a02000, 0xe3a01007\n"
        ".word 0xe3a00006, 0xeb06c994, 0xe2844a01, 0xe2844fab\n"
        ".word 0xe5941000, 0xe2812001, 0xe0843101, 0xe5931008\n"
        ".word 0xe0843102, 0xe5842000, 0xe5830008, 0xe5d42018\n"
        ".word 0xe3520000, 0x01510000, 0x0a000002, 0xe594101c\n"
        ".word 0xe12fff31, 0xe5c45018, 0xe5990000, 0xeb06c083\n"
        ".word 0xe5984000, 0xed9fba4d, 0xed9fca4d, 0xe3e0a0ff\n"
        ".word 0xe5d40f62, 0xeeb08a4c, 0xeef00a4b, 0xe3500000\n"
        ".word 0xe186b00a, 0xeddfba47, 0xe2846c0f, 0x0d9f8a46\n"
        ".word 0xed9f0a46, 0xeb0698c9, 0xeecb0a80, 0xe3570000\n"
        ".word 0xee881a00, 0x1a000003, 0xe5d60064, 0xe3500000\n"
        ".word 0x15941008, 0x1a000000, 0xe5941004, 0xe3a00001\n"
        ".word 0xedd11a05, 0xed910a06, 0xe581003c, 0xeef81ae1\n"
        ".word 0xeeb80ac0, 0xe5810040, 0xe5990000, 0xee81aa21\n"
        ".word 0xeec09a80, 0xeb06b8c6, 0xeeb00a6a, 0xeeb08a4c\n"
        ".word 0xeef01a6b, 0xedcd9a03, 0xe1a0300b, 0xed8d0a02\n"
        ".word 0xe1a02003, 0xeef03a48, 0xeef07a69, 0xeeb07a4a\n"
        ".word 0xeef06a40, 0xeeb06a4a, 0xeef05a40, 0xeeb05a63\n"
        ".word 0xeef04a61, 0xeeb04a40, 0xeeb03a40, 0xeef02a40\n"
        ".word 0xeeb02a40, 0xeeb01a40, 0xeef00a40, 0xed8d0a01\n"
        ".word 0xe1a01002, 0xed8d0a00, 0xe1a00001, 0xeb069aa5\n"
        ".word 0xe5994000, 0xe3a02000, 0xe3a01001, 0xe3a00006\n"
        ".word 0xeb06c941, 0xe2844a01, 0xe2844fab, 0xe5941000\n"
        ".word 0xe0842101, 0xe5921008, 0xea00000d, 0x0043e278\n"
        ".word 0x3f610000, 0x00000000, 0x42200000, 0x42800000\n"
        ".word 0x42700000, 0x42400000, 0x40f00000, 0x0044ea00\n"
        ".word 0x3f800000, 0x43700000, 0x43c80000, 0x43f00000\n"
        ".word 0x40000000, 0xe5820008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01510000, 0x0a000002, 0xe594101c, 0xe12fff31\n"
        ".word 0xe5c45018, 0xe598000c, 0xe3a01002, 0xe180400a\n"
        ".word 0xe3a00005, 0xeb06b8b0, 0xe3a06002, 0xe1a01000\n"
        ".word 0xe5806038, 0xe5990000, 0xeb06b881, 0xeeb00a6a\n"
        ".word 0xeeb01a68, 0xeef03a48, 0xeef01a6b, 0xed9f7a7e\n"
        ".word 0xed8d9a03, 0xe1a03004, 0xed8d7a02, 0xe1a02003\n"
        ".word 0xeef07a40, 0xeef06a40, 0xeeb06a40, 0xeef05a41\n"
        ".word 0xeeb05a63, 0xeef04a61, 0xeeb04a41, 0xeeb03a40\n"
        ".word 0xeef02a41, 0xeeb02a40, 0xeef00a40, 0xed8d9a01\n"
        ".word 0xe1a01002, 0xed8d0a00, 0xe1a00001, 0xeb069a61\n"
        ".word 0xe59f01a8, 0xe5900000, 0xe3100001, 0x1a000017\n"
        ".word 0xe59f0198, 0xfa06b148, 0xe3500000, 0xe320f000\n"
        ".word 0x0a000012, 0xe59f0188, 0xe2801010, 0xed80ba00\n"
        ".word 0xedc0aa01, 0xedc0aa02, 0xedc0aa03, 0xecc1aa02\n"
        ".word 0xe2801024, 0xedc0aa06, 0xedc0aa07, 0xedc0aa08\n"
        ".word 0xecc1aa02, 0xedc0aa0b, 0xedc0aa0c, 0xedc0aa0d\n"
        ".word 0xe2800038, 0xecc0aa02, 0xe59f0140, 0xe1a00000\n"
        ".word 0xe59f113c, 0xe28d0010, 0xeb06b0fa, 0xe5990000\n"
        ".word 0xe28d1010, 0xeb069605, 0xe3a01003, 0xe3a00005\n"
        ".word 0xeb06b86d, 0xe1a01000, 0xe5806038, 0xe5990000\n"
        ".word 0xeb06b83f, 0xeeb00a6a, 0xeeb01a68, 0xe5980014\n"
        ".word 0xeddf0a40, 0xeef03a48, 0xeef01a6b, 0xed9f7a3e\n"
        ".word 0xedcd0a03, 0xed8d7a02, 0xe180000a, 0xec8d0a02\n"
        ".word 0xe1a03000, 0xeef07a40, 0xeef06a40, 0xeeb06a40\n"
        ".word 0xeef05a41, 0xeeb05a63, 0xeef04a61, 0xeeb04a41\n"
        ".word 0xeeb03a40, 0xeef02a41, 0xeeb02a40, 0xeef00a40\n"
        ".word 0xe1a02003, 0xe1a01002, 0xeb069a1e, 0xe5990000\n"
        ".word 0xe320f000, 0xeb06b7ac, 0xe5990000, 0xe2804a01\n"
        ".word 0xe2844fab, 0xe5940000, 0xe0841100, 0xe2400001\n"
        ".word 0xe5911008, 0xe5840000, 0xe0840100, 0xe5d42018\n"
        ".word 0xe5900008, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe594101c, 0xe12fff31, 0xe5c45018, 0xe5990000\n"
        ".word 0xe2804a01, 0xe2844f93, 0xe5940000, 0xe0841100\n"
        ".word 0xe2400001, 0xe5911008, 0xe5840000, 0xe0840100\n"
        ".word 0xe5d42018, 0xe5900008, 0xe3520000, 0x01510000\n"
        ".word 0x0a000002, 0xe594101c, 0xe12fff31, 0xe5c45018\n"
        ".word 0xe28dd054, 0xecbd8b0a, 0xe8bd8ff0, 0x41480000\n"
        ".word 0x00476638, 0x004efd9c, 0x40700000, 0x40c80000\n"
    );
}

// DECOMP_FUNC(0x001929bc, 1640)
// Capstone ARM: 409 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_001929bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001929bc");
extern "C" u32 __h18_lift_001929bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r5 = (r4) + (0x200u);
    r7 = 0x0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xcu);
    r6 = (r4) + (0x300u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd16((r5 + 0xccu));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00192a54; }
    _cfg_wr16((r5 + 0xccu), r7);
    _cfg_wr16((r5 + 0xceu), r7);
    r0 = _cfg_rd16((r6 + 0xeau));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16((r6 + 0xeau), r0);
    _cfg_wr32((r4 + 0x2d4u), s[16]);
    _cfg_wr32((r4 + 0x2d8u), s[16]);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x2dcu), s[16]);
    if (!Z && (N == V)) { goto L_00192a3c; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00193014; }
    r1 = _cfg_rd32((r0 + 0x384u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r7); }
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00291950(r0, r1, r2, r3);
L_00192a3c:;
    sp = (sp) + (0xcu);
    r1 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00193b64(r0, r1, r2, r3);
L_00192a54:;
    r1 = r4;
    r0 = r1;
    r0 = __h18_call_00193e2c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x380u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192ee0; }
    r0 = (r4) + (0x120u);
    r3 = (r4) + (0x2d4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[18] = 0x3dcccccdu;
    s[17] = 0x3c23d70au;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
    r0 = _cfg_rd8((r4 + 0x380u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00192ab0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00192d9c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00192bb8; }
    goto L_00192e88;
L_00192ab0:;
    r1 = _cfg_rd32((r4 + 0x15cu));
    r2 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x158u));
    s[2] = _cfg_rd32((r4 + 0x34cu));
    r2 = 0x1u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x34cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = (r4) + (0x348u);
    r1 = (r4) + (0x160u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x350u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x370u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x370u), s[1]);
    s[0] = _cfg_rd32((r4 + 0x374u));
    s[2] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x374u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x378u));
    s[3] = _cfg_rd32((sp + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0x378u), s[2]);
    _cfg_wr32((sp + 0x4u), s[0]);
    s[3] = _cfg_rd32((r4 + 0x378u));
    _cfg_wr32((sp + 0x8u), s[3]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32(sp, s[1]);
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[0] = _cfg_rd32((r0 + 0x14u));
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002916d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x120u));
    s[1] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x124u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x128u));
    s[1] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x128u), s[0]);
    goto L_00192e88;
L_00192bb8:;
    r1 = _cfg_rd32((r4 + 0x15cu));
    r2 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x158u));
    s[2] = _cfg_rd32((r4 + 0x120u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_rd32((r4 + 0x348u));
    if (C) { goto L_00192c18; }
    r2 = 0x1u;
    r0 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    _cfg_wr32((r4 + 0x348u), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x348u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    goto L_00192c3c;
L_00192c18:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r2 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x348u), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x348u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
L_00192c3c:;
    s[0] = _cfg_rd32((r4 + 0x124u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x34cu));
    if (C) { goto L_00192c78; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r2 = 0x1u;
    r0 = r2;
    _cfg_wr32((r4 + 0x34cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x34cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    goto L_00192c9c;
L_00192c78:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r2 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x34cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
L_00192c9c:;
    s[0] = _cfg_rd32((r4 + 0x128u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r4 + 0x350u));
    if (C) { goto L_00192ce4; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r2 = 0x1u;
    r0 = r2;
    _cfg_wr32((r4 + 0x350u), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x350u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    goto L_00192d08;
L_00192ce4:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r2 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x350u), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x350u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
L_00192d08:;
    _cfg_wr32((sp + 0x4u), s[19]);
    r1 = (r4) + (0x160u);
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    _cfg_wr32(sp, s[2]);
    _cfg_wr32((sp + 0x4u), s[1]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002916d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x120u));
    s[1] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x124u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x128u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x128u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x140u));
    r0 = _cfg_rd32((r4 + 0x354u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
    goto L_00192e88;
L_00192d9c:;
    r1 = _cfg_rd32((r4 + 0x15cu));
    r2 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x158u));
    s[2] = _cfg_rd32((r4 + 0x34cu));
    r2 = 0x1u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x34cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x154u));
    r0 = __h18_call_002918c4(r0, r1, r2, r3);
    r0 = (r4) + (0x348u);
    r1 = (r4) + (0x160u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x350u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x8u), s[3]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32(sp, s[1]);
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x354u));
    s[0] = _cfg_rd32((r0 + 0x14u));
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002916d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x120u));
    s[1] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x120u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x124u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x128u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x128u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x140u));
    r0 = _cfg_rd32((r4 + 0x354u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
L_00192e88:;
    r0 = (r4) + (0x33cu);
    s[0] = _cfg_rd32((r4 + 0x344u));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00192eb4; }
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00192ebc; }
L_00192eb4:;
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x344u), s[0]);
L_00192ebc:;
    s[1] = _cfg_rd32((r4 + 0x120u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x33cu), s[2]);
    _cfg_wr32((r4 + 0x120u), s[0]);
    r0 = _cfg_rd8((r4 + 0x380u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x64u)); }
    if (Z) { goto L_00192eec; }
L_00192ee0:;
    s[0] = _cfg_rd32((r4 + 0x1f0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
L_00192eec:;
    _cfg_logic_f((r0) & (0xffu), N, Z);
    _cfg_wr8((r4 + 0x3e8u), r0);
    if (Z) { goto L_00192f70; }
    r2 = 0x60u;
    r1 = (r4) + (0x26cu);
    r0 = (r4) + (0x388u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = (r4) + (0x1e4u);
    r3 = _cfg_rd8((r4 + 0x3e8u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r0 = s[0];
    r1 = s[1];
    r2 = s[2];
    s[0] = 0x3f800000u;
    r0 = (r3) | ((r0 << 24u));
    r1 = (r1 << 16u);
    r1 = (r1) | ((r2 << 8u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x39cu), r0);
    _cfg_wr32((r4 + 0x3b4u), r0);
    _cfg_wr32((r4 + 0x3ccu), r0);
    _cfg_wr32((r4 + 0x3e4u), r0);
    _cfg_wr32((r4 + 0x394u), s[16]);
    _cfg_wr32((r4 + 0x398u), s[16]);
    _cfg_wr32((r4 + 0x3acu), s[16]);
    _cfg_wr32((r4 + 0x3b0u), s[0]);
    _cfg_wr32((r4 + 0x3c4u), s[0]);
    _cfg_wr32((r4 + 0x3c8u), s[16]);
    _cfg_wr32((r4 + 0x3dcu), s[0]);
    _cfg_wr32((r4 + 0x3e0u), s[0]);
L_00192f70:;
    r1 = _cfg_rd16s((r5 + 0xceu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00193008; }
    r0 = _cfg_rd8((r4 + 0x131u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!C) { goto L_00192ffc; }
    r2 = _cfg_rd16((r5 + 0xd0u));
    r3 = _cfg_rd32((r4 + 0x268u));
    r12 = 0x20u;
    r6 = (r2) + ((r2 << 2u));
    r12 = (r12) + ((r6 << 3u));
    r12 = _cfg_rd32((r3 + r12));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00192ffc; }
    r6 = (r2) + (0x1u);
    r2 = (r1) - (r12);
    r1 = ((r6) & 0xFFFFu);
    _cfg_wr16((r5 + 0xd0u), r1);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr16((r5 + 0xceu), r2);
    if (C && !Z) { goto L_00192fe4; }
    r1 = _cfg_rd8((r4 + 0x130u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_wr16((r5 + 0xd0u), r7); }
    if (!Z) { goto L_00192fe4; }
    r0 = (r0) - (0x1u);
    r1 = (~(0x0u));
    _cfg_wr16((r5 + 0xd0u), r0);
    _cfg_wr16((r5 + 0xceu), r1);
L_00192fe4:;
    r0 = _cfg_rd16((r5 + 0xd0u));
    r1 = 0x24u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r3 + r0));
    _cfg_wr32((r4 + 0x12cu), r0);
L_00192ffc:;
    r0 = _cfg_rd16((r5 + 0xceu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xceu), r0);
L_00193008:;
    r0 = _cfg_rd16((r5 + 0xccu));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xccu), r0);
L_00193014:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0013e658, 1644)
// Capstone ARM: 410 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void func_0013e658() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff7, 0xe24dd020, 0xe1a04000, 0xe2825020\n"
        ".word 0xe3a09000, 0xe58d2000, 0xe5920020, 0xe3500000\n"
        ".word 0x0a000110, 0xe0800080, 0xe3a02004, 0xe1a01100\n"
        ".word 0xe59d0024, 0xe5900000, 0xe5903008, 0xe59d0024\n"
        ".word 0xe12fff33, 0xe5953000, 0xe1a02000, 0xe59dc024\n"
        ".word 0xe58d200c, 0xe58d2010, 0xe59d2014, 0xe284000c\n"
        ".word 0xe28d1008, 0xe2022103, 0xe1822003, 0xe3c22103\n"
        ".word 0xe1500001, 0xe58dc008, 0xe58d2014, 0x0a00000b\n"
        ".word 0xe28d6008, 0xe5905004, 0xe896100a, 0xe58d500c\n"
        ".word 0xe5905008, 0xe58d5010, 0xe590500c, 0xe58d5014\n"
        ".word 0xe5905000, 0xe58d5008, 0xe580200c, 0xe880100a\n"
        ".word 0xe59d800c, 0xe59d6010, 0xe1a05008, 0xe1580006\n"
        ".word 0x0a000011, 0xe5957004, 0xe2850004, 0xe3570000\n"
        ".word 0x15d00004, 0x13500000, 0x0a000008, 0xe5970000\n"
        ".word 0xe5901000, 0xe1a00007, 0xe12fff31, 0xe5970004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01007, 0xe12fff32\n"
        ".word 0xe285500c, 0xe1550006, 0x1affffed, 0xe59d0008\n"
        ".word 0xe58d8010, 0xe3500000, 0x159d100c, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe59d0000, 0xe5941010, 0xe59f8528, 0xe3e0a000\n"
        ".word 0xe5906020, 0xe5940014, 0xe0400001, 0xe0c01098\n"
        ".word 0xe1a010c0, 0xe0410fc0, 0xe1500006, 0xda00001f\n"
        ".word 0xe3560000, 0xb3a06000, 0xe1a05006, 0xe1500005\n"
        ".word 0xda00003a, 0xe5940010, 0xe0851085, 0xe0800101\n"
        ".word 0xe5b07004, 0xe3570000, 0x15d00004, 0x13500000\n"
        ".word 0x0a000008, 0xe5970000, 0xe5901000, 0xe1a00007\n"
        ".word 0xe12fff31, 0xe5970004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01007, 0xe12fff32, 0xe5940014, 0xe5941010\n"
        ".word 0xe2855001, 0xe0400001, 0xe0c01098, 0xe1a010c0\n"
        ".word 0xe0410fc0, 0xe1500005, 0xcaffffe5, 0xea00001f\n"
        ".word 0xe5940018, 0xe3c00103, 0xe1560000, 0xda000008\n"
        ".word 0xe594000c, 0xe3500000, 0x0a000003, 0xe5940018\n"
        ".word 0xe2000103, 0xe3500101, 0x0a000029, 0xe5940018\n"
        ".word 0xe3c06103, 0xe5940014, 0xe5941010, 0xe0400001\n"
        ".word 0xe0c01098, 0xe1a010c0, 0xe0411fc0, 0xe1560001\n"
        ".word 0xc3a02001, 0xda000009, 0xe5940010, 0xe0813081\n"
        ".word 0xe0900103, 0x0a000002, 0xe5809004, 0xe580a000\n"
        ".word 0xe5c02008, 0xe2811001, 0xe1510006, 0xbafffff5\n"
        ".word 0xe5940010, 0xe0861086, 0xe3a06000, 0xe0800101\n"
        ".word 0xe5840014, 0xe59d0000, 0xe5b01024, 0xe3510000\n"
        ".word 0x10800001, 0xe59d1000, 0x01a00009, 0xe5911020\n"
        ".word 0xe080b101, 0xe59d0000, 0xe5b01024, 0xe3510000\n"
        ".word 0x10815000, 0x01a05009, 0xe155000b, 0x1a00002f\n"
        ".word 0xea00006c, 0xe594000c, 0xe0861086, 0xe1a01101\n"
        ".word 0xe5902000, 0xe5923008, 0xe3a02020, 0xe12fff33\n"
        ".word 0xe1c421d0, 0xe1a05000, 0xe3a07000, 0xe1520003\n"
        ".word 0x0a000012, 0xe3500000, 0x0a000006, 0xe592c000\n"
        ".word 0xe580c000, 0xe592c004, 0xe580c004, 0xe5d2c008\n"
        ".word 0xe5c0c008, 0xe5829004, 0xe282200c, 0xe1520003\n"
        ".word 0xe280000c, 0x1afffff2, 0xe5940014, 0xe5941010\n"
        ".word 0xe0400001, 0xe0c01098, 0xe1a010c0, 0xe0417fc0\n"
        ".word 0xe5941010, 0xe3510000, 0x0a000003, 0xe594000c\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe0870087\n"
        ".word 0xe5845010, 0xe0850100, 0xe5840014, 0xe5941018\n"
        ".word 0xe2011103, 0xe1810006, 0xe5840018, 0xeaffffa8\n"
        ".word 0xe5940010, 0xe0869086, 0xe59d1024, 0xe0800109\n"
        ".word 0xe2808004, 0xe5950000, 0xe3500000, 0x10800005\n"
        ".word 0xeb0032b6, 0xe3a01001, 0xe3c720ff, 0xe182a001\n"
        ".word 0xe28d2018, 0xe1580002, 0xe3a07000, 0xe58d0018\n"
        ".word 0xe5cd101c, 0x0a000007, 0xe5981000, 0xe1a02000\n"
        ".word 0xe59d001c, 0xe58d1018, 0xe5d81004, 0xe5cd101c\n"
        ".word 0xe5c80004, 0xe5882000, 0xe59d0018, 0xe3500000\n"
        ".word 0x0a00000c, 0xe5dd001c, 0xe59d8018, 0xe3500000\n"
        ".word 0x0a000008, 0xe5980000, 0xe5901000, 0xe1a00008\n"
        ".word 0xe12fff31, 0xe5980004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01008, 0xe12fff32, 0xe3570000, 0x16af007a\n"
        ".word 0x13500000, 0x0a000008, 0xe5970000, 0xe5901000\n"
        ".word 0xe1a00007, 0xe12fff31, 0xe5970004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01007, 0xe12fff32, 0xe5940010\n"
        ".word 0xe3e01000, 0xe2855004, 0xe155000b, 0xe2866001\n"
        ".word 0xe7801109, 0x1affffc1, 0xe59d0000, 0xe2805018\n"
        ".word 0xe5900018, 0xe3500000, 0x0a00003a, 0xe1a01180\n"
        ".word 0xe59d0024, 0xe3a02004, 0xe5900000, 0xe5903008\n"
        ".word 0xe59d0024, 0xe12fff33, 0xe595c000, 0xe1a01000\n"
        ".word 0xe59d3024, 0xe58d100c, 0xe58d1010, 0xe59d1014\n"
        ".word 0xe284001c, 0xe28d2008, 0xe2011103, 0xe181100c\n"
        ".word 0xe3c11103, 0xe1500002, 0xe58d3008, 0xe58d1014\n"
        ".word 0x0a00000b, 0xe28d600c, 0xe5905004, 0xe8961006\n"
        ".word 0xe58d500c, 0xe5905008, 0xe58d5010, 0xe590500c\n"
        ".word 0xe58d5014, 0xe5905000, 0xe58d5008, 0xe4803004\n"
        ".word 0xe8801006, 0xe28d100c, 0xe3a03001, 0xe8910005\n"
        ".word 0xe1a0c000, 0xe1520000, 0x80421000, 0xe0422000\n"
        ".word 0x81a01e01, 0xe08321c2, 0x81a01fa1, 0x93a01000\n"
        ".word 0xe2811001, 0xe1520001, 0xda000002, 0xe2811002\n"
        ".word 0xe1520001, 0xcafffffc, 0xe58d0010, 0xe59d0008\n"
        ".word 0xe3500000, 0x11b0100c, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe59d0000, 0xe2805028\n"
        ".word 0xe5900028, 0xe3500000, 0x0a000038, 0xe1a01180\n"
        ".word 0xe59d0024, 0xe3a02004, 0xe5900000, 0xe5903008\n"
        ".word 0xe59d0024, 0xe12fff33, 0xe5951000, 0xe1a03000\n"
        ".word 0xe58d3004, 0xe58d3008, 0xe59d300c, 0xe59dc024\n"
        ".word 0xe284002c, 0xe2033103, 0xe1811003, 0xe1a0200d\n"
        ".word 0xe3c11103, 0xe1500002, 0xe58dc000, 0xe58d100c\n"
        ".word 0x0a00000a, 0xe5904004, 0xe89d100c, 0xe58d4004\n"
        ".word 0xe5904008, 0xe58d4008, 0xe590400c, 0xe58d400c\n"
        ".word 0xe5904000, 0xe58d4000, 0xe580100c, 0xe880100c\n"
        ".word 0xe3a03001, 0xe1cd00d4, 0xe1510000, 0x80412000\n"
        ".word 0xe041c000, 0x81a02e02, 0x81a02fa2, 0x93a02000\n"
        ".word 0xe2821001, 0xe08321cc, 0xe1520001, 0xda000002\n"
        ".word 0xe2811002, 0xe1520001, 0xcafffffc, 0xe58d0008\n"
        ".word 0xe59d0000, 0xe3500000, 0x159d1004, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe28dd02c, 0xe8bd8ff0, 0x2aaaaaab\n"
    );
}

// DECOMP_FUNC(0x002475e4, 1664)
// Capstone ARM: 415 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4");
extern "C" u32 __h18_lift_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = 0x0u;
    r1 = 0x64u;
    _cfg_wr16((sp + 0x8u), r1);
    _cfg_wr16((sp + 0xau), r0);
    _cfg_wr16(sp, r0);
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16((sp + 0xcu), r0);
    _cfg_wr8((sp + 0x11u), r0);
    _cfg_wr8((sp + 0x1cu), r0);
    _cfg_wr16((sp + 0x2u), r0);
    _cfg_wr16((sp + 0x6u), r0);
    _cfg_wr8((sp + 0x12u), r0);
    _cfg_wr8((sp + 0x1du), r0);
    _cfg_wr8((sp + 0x20u), r0);
    _cfg_wr8((sp + 0x13u), r0);
    _cfg_wr8((sp + 0x14u), r0);
    _cfg_wr16((sp + 0x18u), r0);
    _cfg_wr8((sp + 0x1eu), r0);
    _cfg_wr8((sp + 0xeu), r0);
    _cfg_wr16((sp + 0x16u), r0);
    _cfg_wr16((sp + 0x1au), r0);
    _cfg_wr8((sp + 0x1fu), r0);
    _cfg_wr8((sp + 0x10u), r0);
    _cfg_wr8((sp + 0xfu), r0);
    r5 = r2;
    r0 = 0x218u;
    r6 = (r2) + (0xccu);
    r0 = _cfg_rd16s((r0 + r5));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00247b9c; case 1u: goto L_0024769c; case 2u: goto L_00247a58; case 3u: goto L_00247a58; case 4u: goto L_00247b9c; case 5u: goto L_00247b9c; case 6u: goto L_00247b9c; case 7u: goto L_00247b9c; case 8u: goto L_00247b34; case 9u: goto L_00247b88; case 10u: goto L_00247b88; case 11u: goto L_00247b88; default: break; } }
    goto L_00247b9c;
L_0024769c:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x6u), N, Z);
    if (Z) { goto L_00247854; }
    r0 = 0x14eu;
    r0 = _cfg_rd16s((r0 + r6));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002476c4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00247a4c; }
    goto L_0024774c;
L_002476c4:;
    r0 = _cfg_rd32((r5 + 0x278u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0x18u), r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x54u));
    r1 = (((r1 >> 20u)) >= 32u ? 0u : ((r1) >> (((r1 >> 20u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd8((r0 + 0x59u));
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd32((r0 + 0x54u));
    r1 = (r1) & ~(0xfc00u);
    _cfg_wr16((sp + 0xau), r1);
    r1 = _cfg_rd8((r0 + 0x58u));
    r1 = (r1) & (0xfu);
    _cfg_wr8((sp + 0x1fu), r1);
    r1 = _cfg_rd8((r0 + 0x58u));
    r1 = (((r1 >> 4u)) >= 32u ? 0u : ((r1) >> (((r1 >> 4u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r1);
    r1 = _cfg_rd8((r0 + 0x5au));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd8((r0 + 0x5bu));
    _cfg_wr8((sp + 0x11u), r1);
    r1 = _cfg_rd8((r0 + 0x5cu));
    _cfg_wr8((sp + 0x12u), r1);
    r1 = _cfg_rd8((r0 + 0xa4u));
    _cfg_wr8((sp + 0x14u), r1);
    r1 = _cfg_rd8((r0 + 0x6cu));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd8((r0 + 0x6du));
    _cfg_wr8((sp + 0xeu), r1);
    r1 = _cfg_rd8((r0 + 0x6fu));
    _cfg_wr8((sp + 0x10u), r1);
    r0 = _cfg_rd8((r0 + 0x6eu));
    goto L_0024784c;
L_0024774c:;
    r0 = _cfg_rd32((r5 + 0x278u));
    r0 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr16((sp + 0x18u), r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x59u));
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd8((r4 + 0x58u));
    r0 = (r0) & (0xfu);
    _cfg_wr8((sp + 0x1fu), r0);
    r0 = _cfg_rd8((r4 + 0x58u));
    r0 = (((r0 >> 4u)) >= 32u ? 0u : ((r0) >> (((r0 >> 4u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r0);
    r0 = _cfg_rd8((r4 + 0xa4u));
    _cfg_wr8((sp + 0x14u), r0);
    r0 = _cfg_rd32((r5 + 0x278u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00247800; }
    r1 = _cfg_rd32((r0 + 0x54u));
    r1 = (((r1 >> 20u)) >= 32u ? 0u : ((r1) >> (((r1 >> 20u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd8((r0 + 0x5au));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd8((r0 + 0x5bu));
    _cfg_wr8((sp + 0x11u), r1);
    r1 = _cfg_rd8((r0 + 0x5cu));
    _cfg_wr8((sp + 0x12u), r1);
    r1 = _cfg_rd8((r0 + 0x6cu));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd8((r4 + 0x6du));
    _cfg_wr8((sp + 0xeu), r1);
    r1 = _cfg_rd8((r4 + 0x6fu));
    _cfg_wr8((sp + 0x10u), r1);
    r1 = _cfg_rd8((r4 + 0x6eu));
    _cfg_wr8((sp + 0xfu), r1);
    r1 = _cfg_rd32((r4 + 0x54u));
    r0 = _cfg_rd32((r0 + 0x54u));
    r1 = (r1) & ~(0xfc00u);
    r0 = (r0) & ~(0xfc00u);
    r0 = (r0) + (r1);
    _cfg_wr16((sp + 0xau), r0);
    goto L_00247a4c;
L_00247800:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (((r0 >> 20u)) >= 32u ? 0u : ((r0) >> (((r0 >> 20u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd8((r4 + 0x5au));
    _cfg_wr16((sp + 0x6u), r0);
    r0 = _cfg_rd8((r4 + 0x5bu));
    _cfg_wr8((sp + 0x11u), r0);
    r0 = _cfg_rd8((r4 + 0x5cu));
    _cfg_wr8((sp + 0x12u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) & ~(0xfc00u);
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd8((r4 + 0x6cu));
    _cfg_wr16((sp + 0xcu), r0);
    r0 = _cfg_rd8((r4 + 0x6du));
    _cfg_wr8((sp + 0xeu), r0);
    r0 = _cfg_rd8((r4 + 0x6fu));
    _cfg_wr8((sp + 0x10u), r0);
    r0 = _cfg_rd8((r4 + 0x6eu));
L_0024784c:;
    _cfg_wr8((sp + 0xfu), r0);
    goto L_00247a4c;
L_00247854:;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_002478c8; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0xau));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 27u)) >= 32u ? 0u : ((r1) << (((r1 << 27u)) & 31u)));
    r1 = (((r1 >> 28u)) >= 32u ? 0u : ((r1) >> (((r1 >> 28u)) & 31u)));
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd16((r0 + 0x12u));
    _cfg_wr16((sp + 0xau), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 24u)) >= 32u ? 0u : ((r1) << (((r1 << 24u)) & 31u)));
    r1 = (((r1 >> 29u)) >= 32u ? 0u : ((r1) >> (((r1 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x1fu), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 21u)) >= 32u ? 0u : ((r1) << (((r1 << 21u)) & 31u)));
    r1 = (((r1 >> 29u)) >= 32u ? 0u : ((r1) >> (((r1 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r1);
    r1 = _cfg_rd8((r0 + 0xbu));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd8((r0 + 0xcu));
    _cfg_wr8((sp + 0x11u), r1);
    r1 = _cfg_rd8((r0 + 0xdu));
    _cfg_wr8((sp + 0x12u), r1);
    r0 = _cfg_rd8((r0 + 0xfu));
    _cfg_wr8((sp + 0x14u), r0);
    goto L_00247a4c;
L_002478c8:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00247950; }
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x19u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r1 = _cfg_rd16((r0 + 0x16u));
    r1 = (((r1 >> 12u)) >= 32u ? 0u : ((r1) >> (((r1 >> 12u)) & 31u)));
    _cfg_wr16(sp, r1);
    r0 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x18u));
    r0 = (r0) & (0x7u);
    _cfg_wr8((sp + 0x1fu), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x18u));
    r0 = (((r0 << 26u)) >= 32u ? 0u : ((r0) << (((r0 << 26u)) & 31u)));
    r0 = (((r0 >> 29u)) >= 32u ? 0u : ((r0) >> (((r0 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x1au));
    _cfg_wr16((sp + 0x6u), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x1bu));
    _cfg_wr8((sp + 0x11u), r0);
    r0 = _cfg_rd32((r5 + 0x284u));
    r0 = _cfg_rd8((r0 + 0x1cu));
    _cfg_wr8((sp + 0x12u), r0);
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xfu));
    _cfg_wr8((sp + 0x14u), r0);
    goto L_00247a4c;
L_00247950:;
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00247a4c; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002479e0; }
    r1 = _cfg_rd16s((r6 + 0x6u));
    r0 = _cfg_rd16s((r6 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r2 = (((r2 << 10u)) >= 32u ? 0u : ((r2) << (((r2 << 10u)) & 31u)));
    r2 = (((r2 >> 27u)) >= 32u ? 0u : ((r2) >> (((r2 >> 27u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (((r2 << 21u)) >= 32u ? 0u : ((r2) << (((r2 << 21u)) & 31u)));
    r2 = (((r2 >> 28u)) >= 32u ? 0u : ((r2) >> (((r2 >> 28u)) & 31u)));
    _cfg_wr16(sp, r2);
    r2 = _cfg_rd16((r0 + 0x12u));
    _cfg_wr16((sp + 0xau), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (((r2 << 18u)) >= 32u ? 0u : ((r2) << (((r2 << 18u)) & 31u)));
    r2 = (((r2 >> 29u)) >= 32u ? 0u : ((r2) >> (((r2 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x1fu), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (((r2 << 15u)) >= 32u ? 0u : ((r2) << (((r2 << 15u)) & 31u)));
    r2 = (((r2 >> 29u)) >= 32u ? 0u : ((r2) >> (((r2 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r2);
    r2 = _cfg_rd8((r0 + 0xcu));
    _cfg_wr16((sp + 0x6u), r2);
    r2 = _cfg_rd8((r0 + 0xdu));
    _cfg_wr8((sp + 0x11u), r2);
    r0 = _cfg_rd8((r0 + 0xeu));
    _cfg_wr8((sp + 0x14u), r1);
    _cfg_wr8((sp + 0x12u), r0);
    goto L_00247a4c;
L_002479e0:;
    r0 = _cfg_rd32((r5 + 0x280u));
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0xau));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 27u)) >= 32u ? 0u : ((r1) << (((r1 << 27u)) & 31u)));
    r1 = (((r1 >> 28u)) >= 32u ? 0u : ((r1) >> (((r1 >> 28u)) & 31u)));
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd16((r0 + 0x12u));
    _cfg_wr16((sp + 0xau), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 24u)) >= 32u ? 0u : ((r1) << (((r1 << 24u)) & 31u)));
    r1 = (((r1 >> 29u)) >= 32u ? 0u : ((r1) >> (((r1 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x1fu), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    r1 = (((r1 << 21u)) >= 32u ? 0u : ((r1) << (((r1 << 21u)) & 31u)));
    r1 = (((r1 >> 29u)) >= 32u ? 0u : ((r1) >> (((r1 >> 29u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r1);
    r1 = _cfg_rd8((r0 + 0xbu));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd8((r0 + 0xcu));
    _cfg_wr8((sp + 0x11u), r1);
    r1 = _cfg_rd8((r0 + 0xdu));
    _cfg_wr8((sp + 0x12u), r1);
    r0 = _cfg_rd8((r0 + 0xfu));
    _cfg_wr8((sp + 0x14u), r0);
L_00247a4c:;
    r0 = 0x0u;
    _cfg_wr16((sp + 0x4u), r0);
    goto L_00247b9c;
L_00247a58:;
    r0 = 0x14eu;
    r4 = _cfg_rd16s((r0 + r6));
L_00247a60:;
    r0 = r4;
    _cfg_wr16((sp + 0x16u), r4);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00247b18; }
    r1 = _cfg_rd32((r0 + 0x28u));
    r2 = (((r1 << 23u)) >= 32u ? 0u : ((r2) << (((r1 << 23u)) & 31u)));
    r3 = (((r1 << 15u)) >= 32u ? 0u : ((r3) << (((r1 << 15u)) & 31u)));
    r1 = (((r2 >> 28u)) >= 32u ? 0u : ((r1) >> (((r2 >> 28u)) & 31u)));
    r2 = (((r3 >> 27u)) >= 32u ? 0u : ((r2) >> (((r3 >> 27u)) & 31u)));
    _cfg_wr16(sp, r1);
    _cfg_wr16((sp + 0x2u), r2);
    r1 = _cfg_rd8((r0 + 0x23u));
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd8((r0 + 0x3eu));
    _cfg_wr8((sp + 0x1du), r1);
    r1 = _cfg_rd8((r0 + 0x3fu));
    _cfg_wr8((sp + 0x1eu), r1);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (((r1 << 11u)) >= 32u ? 0u : ((r1) << (((r1 << 11u)) & 31u)));
    r1 = (((r1 >> 28u)) >= 32u ? 0u : ((r1) >> (((r1 >> 28u)) & 31u)));
    _cfg_wr8((sp + 0x1fu), r1);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (((r1 << 7u)) >= 32u ? 0u : ((r1) << (((r1 << 7u)) & 31u)));
    r1 = (((r1 >> 28u)) >= 32u ? 0u : ((r1) >> (((r1 >> 28u)) & 31u)));
    _cfg_wr8((sp + 0x20u), r1);
    r1 = _cfg_rd8((r0 + 0x2eu));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd8((r0 + 0x2fu));
    _cfg_wr8((sp + 0x11u), r1);
    r1 = _cfg_rd8((r0 + 0x30u));
    _cfg_wr8((sp + 0x12u), r1);
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = (r1) & (0x7fu);
    _cfg_wr8((sp + 0x13u), r1);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (((r1 >> 25u)) >= 32u ? 0u : ((r1) >> (((r1 >> 25u)) & 31u)));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd8((r0 + 0x40u));
    _cfg_wr8((sp + 0xeu), r1);
    r1 = _cfg_rd8((r0 + 0x42u));
    _cfg_wr8((sp + 0x10u), r1);
    r0 = _cfg_rd8((r0 + 0x41u));
    _cfg_wr8((sp + 0xfu), r0);
    goto L_00247b9c;
L_00247b18:;
    r0 = (r4) - (0xff00u);
    r0 = _cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (!Z) { goto L_00247b9c; }
    r0 = 0x1u;
    _cfg_wr8((sp + 0x1fu), r0);
    _cfg_wr8((sp + 0x20u), r0);
    goto L_00247b9c;
L_00247b34:;
    r0 = 0x14eu;
    r0 = _cfg_rd16s((r0 + r6));
    _cfg_wr16((sp + 0x1au), r0);
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00247a60; }
    r1 = _cfg_rd8((r0 + 0x6au));
    r2 = 0x3u;
    _cfg_wr16((sp + 0x4u), r2);
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (!Z) { r1 = 0x3u; }
    if (Z) { r1 = 0x2u; }
    _cfg_wr16(sp, r1);
    r0 = _cfg_rd8((r0 + 0x6au));
    r1 = 0x1u;
    _cfg_wr8((sp + 0x1fu), r1);
    r0 = (r0) & (0x7fu);
    _cfg_wr8((sp + 0x13u), r0);
    _cfg_wr8((sp + 0x20u), r1);
    goto L_00247b9c;
L_00247b88:;
    r0 = 0x1u;
    r1 = (~(0x0u));
    _cfg_wr16((sp + 0x16u), r1);
    _cfg_wr8((sp + 0x1fu), r0);
    _cfg_wr8((sp + 0x20u), r0);
L_00247b9c:;
    r0 = _cfg_rd16(sp);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00247bc0; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00247bc4; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00247bc8; }
L_00247bc0:;
    r0 = 0x1u;
L_00247bc4:;
    _cfg_wr8((sp + 0x1cu), r0);
L_00247bc8:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x6u), N, Z);
    if (!Z) { r0 = 0x64u; }
    if (!Z) { goto L_00247c44; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00247bf4; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((sp + 0x8u), r0);
    goto L_00247c48;
L_00247bf4:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x284u)); }
    if (!Z) { r0 = _cfg_rd16((r0 + 0x1eu)); }
    if (!Z) { goto L_00247c44; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00247c48; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00247c34; }
    r1 = _cfg_rd16s((r6 + 0x6u));
    r0 = _cfg_rd16s((r6 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00247c40;
L_00247c34:;
    r0 = _cfg_rd32((r5 + 0x280u));
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
L_00247c40:;
    r0 = _cfg_rd16((r0 + 0x10u));
L_00247c44:;
    _cfg_wr16((sp + 0x8u), r0);
L_00247c48:;
    r2 = 0x22u;
    r1 = sp;
    r0 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003659ec, 1668)
// Capstone ARM: 413 instructions through unconditional pop; 16 trailing data bytes.
extern "C" __attribute__((naked)) void func_003659ec() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff8, 0xe1a05000, 0xe3a0a000, 0xe59f0660\n"
        ".word 0xe5850000, 0xe5954228, 0xe3540000, 0x0a000009\n"
        ".word 0xe5940000, 0xe5901000, 0xe1a00004, 0xe12fff31\n"
        ".word 0xe5940004, 0xe5901000, 0xe591200c, 0xe1a01004\n"
        ".word 0xe12fff32, 0xe585a228, 0xe5b54220, 0xe3540000\n"
        ".word 0x15d50004, 0x13500000, 0x0a000008, 0xe5940000\n"
        ".word 0xe5901000, 0xe1a00004, 0xe12fff31, 0xe5940004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01004, 0xe12fff32\n"
        ".word 0xe59f05f0, 0xe5250220, 0xe3a00002, 0xe5d511f7\n"
        ".word 0xe1d00001, 0x1a000004, 0xe585a17c, 0xe585a180\n"
        ".word 0xe5950184, 0xe2000103, 0xe5850184, 0xe2852e17\n"
        ".word 0xe5951004, 0xe892000c, 0xe1a00005, 0xeb002ecb\n"
        ".word 0xe5959158, 0xe3590000, 0x0a000022, 0xe2894008\n"
        ".word 0xe8940110, 0xe1540008, 0x0a00000f, 0xe5946000\n"
        ".word 0xe5967004, 0xe3570000, 0x0a000008, 0xe5960000\n"
        ".word 0xe5901004, 0xe1a00006, 0xe12fff31, 0xe5970000\n"
        ".word 0xe1a01006, 0xe590200c, 0xe1a00007, 0xe12fff32\n"
        ".word 0xe2844004, 0xe1540008, 0x1affffef, 0xe5991008\n"
        ".word 0xe589100c, 0xe5990004, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5990000, 0xe5901000, 0xe591200c, 0xe1a01009\n"
        ".word 0xe12fff32, 0xe585a158, 0xe595915c, 0xe3590000\n"
        ".word 0x0a000022, 0xe2894008, 0xe8940110, 0xe1540008\n"
        ".word 0x0a00000f, 0xe5946000, 0xe5967004, 0xe3570000\n"
        ".word 0x0a000008, 0xe5960000, 0xe5901004, 0xe1a00006\n"
        ".word 0xe12fff31, 0xe5970000, 0xe1a01006, 0xe590200c\n"
        ".word 0xe1a00007, 0xe12fff32, 0xe2844004, 0xe1540008\n"
        ".word 0x1affffef, 0xe5991008, 0xe589100c, 0xe5990004\n"
        ".word 0xe3500000, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe5990000, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01009, 0xe12fff32, 0xe585a15c\n"
        ".word 0xe5d501f7, 0xe3a0b001, 0xe1db0000, 0x0a000015\n"
        ".word 0xe2854f59, 0xe8940090, 0xe1540007, 0x0a00000f\n"
        ".word 0xe5946000, 0xe3560000, 0x0a000009, 0xe5960000\n"
        ".word 0xe5901000, 0xe1a00006, 0xe12fff31, 0xe5960004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01006, 0xe12fff32\n"
        ".word 0xe584a000, 0xe2844004, 0xe1540007, 0x1affffef\n"
        ".word 0xe5950164, 0xe5850168, 0xe5954148, 0xe3540000\n"
        ".word 0x0a000009, 0xe5940000, 0xe5901000, 0xe1a00004\n"
        ".word 0xe12fff31, 0xe5940004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01004, 0xe12fff32, 0xe585a148, 0xe5954150\n"
        ".word 0xe3540000, 0x0a000009, 0xe5940000, 0xe5901000\n"
        ".word 0xe1a00004, 0xe12fff31, 0xe5940004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01004, 0xe12fff32, 0xe585a150\n"
        ".word 0xe2854f82, 0xe1c400d0, 0xe3500000, 0xe5851210\n"
        ".word 0x15941004, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe2444010, 0xe1c400d0\n"
        ".word 0xe3500000, 0xe5841008, 0x15941004, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe534500c, 0xe3550000, 0x15d40004, 0x13500000\n"
        ".word 0x0a000008, 0xe5950000, 0xe5901000, 0xe1a00005\n"
        ".word 0xe12fff31, 0xe5950004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01005, 0xe12fff32, 0xe2444074, 0xe2841004\n"
        ".word 0xe8910006, 0xe1520001, 0x80420001, 0xe0423001\n"
        ".word 0x81a00e00, 0xe08b31c3, 0x81a00fa0, 0x93a00000\n"
        ".word 0xe2800001, 0xe1530000, 0xc0422001, 0xc08b21c2\n"
        ".word 0xda000002, 0xe2800002, 0xe1520000, 0xcafffffc\n"
        ".word 0xe5841008, 0xe5940000, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe2444018, 0xe1c400d0, 0xe3500000, 0xe5841008\n"
        ".word 0x15941004, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe59f029c, 0xe2448e16\n"
        ".word 0xe5040160, 0xe5149030, 0xe3590000, 0x0a000022\n"
        ".word 0xe2894008, 0xe8940090, 0xe1540007, 0x0a00000f\n"
        ".word 0xe5945000, 0xe5956004, 0xe3560000, 0x0a000008\n"
        ".word 0xe5950000, 0xe5901004, 0xe1a00005, 0xe12fff31\n"
        ".word 0xe5960000, 0xe1a01005, 0xe590200c, 0xe1a00006\n"
        ".word 0xe12fff32, 0xe2844004, 0xe1540007, 0x1affffef\n"
        ".word 0xe5991008, 0xe589100c, 0xe5990004, 0xe3500000\n"
        ".word 0x13510000, 0x0a000002, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe5990000, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01009, 0xe12fff32, 0xe588a130, 0xe59f01fc\n"
        ".word 0xe598300c, 0xe5880000, 0xe3530000, 0x0a000027\n"
        ".word 0xe2831018, 0xe8910006, 0xe1a00002, 0xe1510000\n"
        ".word 0x15914000, 0x11540008, 0x12811004, 0x1afffffa\n"
        ".word 0xe1510002, 0xe1a00001, 0x0a000015, 0xe2801004\n"
        ".word 0xe0422001, 0xe1a0c142, 0xe35c0000, 0xda000010\n"
        ".word 0xe1b0ce82, 0x5a000003, 0xe591c000, 0xe2811004\n"
        ".word 0xe15c0008, 0x1480c004, 0xe1b021c2, 0x0a000008\n"
        ".word 0xe591c000, 0xe15c0008, 0x1480c004, 0xe5b1c004\n"
        ".word 0xe2811004, 0xe15c0008, 0x1480c004, 0xe2522001\n"
        ".word 0x1afffff6, 0xe593101c, 0xe583001c, 0xe1510000\n"
        ".word 0x13a01001, 0x03a01000, 0xe3510000, 0x1588a00c\n"
        ".word 0xe5989034, 0xe3590000, 0x0a000022, 0xe2894008\n"
        ".word 0xe8940090, 0xe1540007, 0x0a00000f, 0xe5945000\n"
        ".word 0xe5956004, 0xe3560000, 0x0a000008, 0xe5950000\n"
        ".word 0xe5901004, 0xe1a00005, 0xe12fff31, 0xe5960000\n"
        ".word 0xe1a01005, 0xe590200c, 0xe1a00006, 0xe12fff32\n"
        ".word 0xe2844004, 0xe1540007, 0x1affffef, 0xe5991008\n"
        ".word 0xe589100c, 0xe5990004, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5990000, 0xe5901000, 0xe591200c, 0xe1a01009\n"
        ".word 0xe12fff32, 0xe588a034, 0xe5b84028, 0xe3540000\n"
        ".word 0x15d80004, 0x13500000, 0x0a000008, 0xe5940000\n"
        ".word 0xe5901000, 0xe1a00004, 0xe12fff31, 0xe5940004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01004, 0xe12fff32\n"
        ".word 0xe2480010, 0xe2482018, 0xe8900009, 0xe3a01001\n"
        ".word 0xe0433000, 0xe08bc143, 0xe35c0001, 0xc08bc143\n"
        ".word 0xda000006, 0xe5903000, 0xe2811001, 0xe2800004\n"
        ".word 0xe3530000, 0x1583a00c, 0xe15c0001, 0xcafffff8\n"
        ".word 0xe5920008, 0xe2824004, 0xe582000c, 0xe5920004\n"
        ".word 0xe3500000, 0x15941004, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe2440014\n"
        ".word 0xe8bd8ff8, 0x00420e4c, 0x00421434, 0x00420e80\n"
        ".word 0x00421510\n"
    );
}

// DECOMP_FUNC(0x002983dc, 1688)
// Capstone ARM: 413 instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc");
extern "C" u32 __h18_lift_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x3000u);
    r4 = r0;
    sp = (sp) - (0xcu);
    r7 = r1;
    r0 = _cfg_rd32((r6 + 0x48u));
    r5 = r2;
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { goto L_00298424; }
    r0 = 0x1u;
    r2 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x4u;
    r0 = (r4) + (0x3000u);
    r1 = r3;
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_00298424:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V); }
    if (!Z) { goto L_00298444; }
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_00298444:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x24u, N, Z, C, V); }
    if (!Z) { goto L_00298468; }
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_00298468:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002984a8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002984a8; }
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_002984a8:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_002984f4; }
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) - (0x8u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_002984d8; }
    r0 = r4;
    r0 = __h18_call_002931f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002984f4;
L_002984d8:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32((r6 + 0x5cu));
    r0 = r4;
    r0 = __h18_call_00297e30(r0, r1, r2, r3);
L_002984f4:;
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (Z) { goto L_0029852c; }
    (void)_cfg_sub_f(r7, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00298550; }
    (void)_cfg_sub_f(r7, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0xau, N, Z, C, V); }
    if (Z) { goto L_00298550; }
    (void)_cfg_sub_f(r7, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0xcu, N, Z, C, V); }
    if (Z) { goto L_00298550; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_00298564; }
    goto L_00298590;
L_0029852c:;
    r0 = 0x10u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xaeu; }
    if (Z) { r0 = 0xafu; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00298590;
L_00298550:;
    r0 = 0x0u;
    r0 = __h18_call_00293074(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00298590;
L_00298564:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r0 = __h18_call_00293074(r0, r1, r2, r3);
L_00298590:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x48u)); }
    r9 = 0x0u;
    r8 = (r4) + (0x5700u);
    if (!Z) { _cfg_wr32((r6 + 0x4cu), r0); }
    _cfg_wr32((r6 + 0x44u), r9);
    _cfg_wr32((r6 + 0x48u), r7);
    r0 = _cfg_rd16s((r8 + 0x14u));
    r5 = r9;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002985d4; }
L_002985bc:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0x14u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002985bc; }
L_002985d4:;
    r0 = (r4) + (0x5700u);
    _cfg_wr16((r8 + 0x14u), r9);
    r9 = r7;
    r2 = (~(0x0u));
    r1 = 0x40u;
    r0 = (r0) + (0x16u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00298614; }
    (void)_cfg_sub_f(r9, 0x8u, N, Z, C, V);
    if (Z) { goto L_00298698; }
L_00298604:;
    (void)_cfg_sub_f(r9, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0xcu, N, Z, C, V); }
    if (Z) { goto L_00298698; }
    goto L_0029880c;
L_00298614:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00298a48; }
    r0 = (0x8u) - (r6);
    r1 = (0x7u) - (r6);
    r8 = (r0) + ((r0 >> 31u));
    r7 = (r4) + (0x5700u);
    r10 = (r1) + ((r1 >> 31u));
L_00298650:;
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (Z) { r0 = (r5) + (_cfg_asr32(r8, 1u)); }
    if (Z) { r1 = (r0) + (0x100u); }
    if (Z) { r1 = (r1) + (0x6u); }
    if (!Z) { r0 = (r5) + (_cfg_asr32(r10, 1u)); }
    if (!Z) { r1 = (r0) + (0xffu); }
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x16u), r0);
    r0 = _cfg_rd16((r7 + 0x14u));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r7 + 0x14u), r0);
    if (N != V) { goto L_00298650; }
    goto L_00298604;
L_00298698:;
    r8 = (r4) + (0x3000u);
    r0 = _cfg_rd32((r8 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0029871c; }
    r0 = (0x8u) - (r6);
    r1 = (0x7u) - (r6);
    r11 = (r0) + ((r0 >> 31u));
    r7 = (r4) + (0x5700u);
    r10 = (r1) + ((r1 >> 31u));
L_002986d8:;
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (Z) { r0 = (r5) + (_cfg_asr32(r11, 1u)); }
    if (Z) { r1 = (r0) + (0x100u); }
    if (Z) { r1 = (r1) + (0x6u); }
    if (!Z) { r0 = (r5) + (_cfg_asr32(r10, 1u)); }
    if (!Z) { r1 = (r0) + (0xffu); }
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x16u), r0);
    r0 = _cfg_rd16((r7 + 0x14u));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r7 + 0x14u), r0);
    if (N != V) { goto L_002986d8; }
L_0029871c:;
    r7 = (r4) + (0x3400u);
    r7 = (r7) + (0xcu);
    r5 = 0x0u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r4) + (0x5700u); }
    if (Z || (N != V)) { goto L_00298794; }
L_0029873c:;
    r0 = _cfg_rd32((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xc2u; }
    if (Z) { goto L_00298758; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xbbu; }
    if (!Z) { r0 = 0xb3u; }
L_00298758:;
    r1 = (r0) + (r5);
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0x2cu), r0);
    r0 = _cfg_rd16((r6 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x14u), r0);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0029873c; }
L_00298794:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0029880c; }
    r0 = _cfg_rd32((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029885c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00298898; }
    r1 = 0x196u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = (r4) + (0x5700u);
    r1 = 0x194u;
    _cfg_wr16((r5 + 0x26u), r0);
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x28u), r0);
    r1 = 0x195u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x2au), r0);
L_002987fc:;
    r0 = (r4) + (0x5700u);
    r1 = _cfg_rd16((r0 + 0x14u));
    r1 = (r1) + (0x3u);
    _cfg_wr16((r0 + 0x14u), r1);
L_0029880c:;
    (void)_cfg_sub_f(r9, 0x13u, N, Z, C, V);
    if (Z) { goto L_002988d4; }
    (void)_cfg_sub_f(r9, 0x22u, N, Z, C, V);
    if (Z) { goto L_00298824; }
L_0029881c:;
    (void)_cfg_sub_f(r9, 0x2du, N, Z, C, V);
    if (!Z) { goto L_00298a48; }
L_00298824:;
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r5 = 0x0u;
    r7 = r0;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r4) + (0x5700u); }
    if (Z || (N != V)) { goto L_00298a48; }
L_00298844:;
    r0 = (r4) + (r5);
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd8((r0 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00298a30; }
    goto L_00298a0c;
L_0029885c:;
    r1 = 0x199u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = (r4) + (0x5700u);
    r1 = 0x197u;
    _cfg_wr16((r5 + 0x26u), r0);
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x28u), r0);
    r1 = 0x198u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x2au), r0);
    /* nop/hint */
    goto L_002987fc;
L_00298898:;
    r1 = 0x193u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r5 = (r4) + (0x5700u);
    r1 = 0x191u;
    _cfg_wr16((r5 + 0x26u), r0);
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x28u), r0);
    r1 = 0x192u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x2au), r0);
    /* nop/hint */
    goto L_002987fc;
L_002988d4:;
    r1 = 0x1b3u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r6 = (r4) + (0x5700u);
    r8 = (r4) + (0x5400u);
    _cfg_wr16((r6 + 0x38u), r0);
    r0 = _cfg_rd16((r6 + 0x14u));
    r8 = (r8) + (0x358u);
    r5 = 0x0u;
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x14u), r0);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x19fu; }
    if (!Z && (N == V)) { r11 = (r10) - (0x1u); }
    if (Z || (N != V)) { goto L_00298a48; }
L_00298914:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 3u));
    r7 = (r4) + ((r0 << 2u));
    r0 = (r7) + (0x5700u);
    r1 = _cfg_rd8((r0 + 0x78u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002989f8; }
    r0 = _cfg_rd16((r0 + 0x60u));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002989cc; }
    r0 = _cfg_rd8((r6 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029896c; }
    r1 = 0x1a0u;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    _cfg_wr16((r1 + 0x3au), r0);
    goto L_002989ec;
L_0029896c:;
    r7 = (r7) + (0x4000u);
    r7 = (r7) + (0x1780u);
    r0 = _cfg_rd32(r7);
    r1 = (r0) - (0x100u);
    r1 = (r1) - (0x4au);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C && !Z) { r0 = (r0) - (0x100u); }
    if (C && !Z) { r0 = (r0) - (0x65u); }
    if (C && !Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (C && !Z) { goto L_002989b0; }
    r1 = r10;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    _cfg_wr16((r1 + 0x3au), r0);
    goto L_002989ec;
L_002989b0:;
    r1 = r11;
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    _cfg_wr16((r1 + 0x3au), r0);
    goto L_002989ec;
L_002989cc:;
    r7 = (r7) + (0x4000u);
    r7 = (r7) + (0x1780u);
    r0 = 0x15u;
    r1 = _cfg_rd32(r7);
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    _cfg_wr16((r1 + 0x3au), r0);
L_002989ec:;
    r0 = _cfg_rd16((r6 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x14u), r0);
L_002989f8:;
    r0 = _cfg_rd32(r8);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00298914; }
    goto L_0029881c;
L_00298a0c:;
    r1 = (r5) + (0x36u);
    r0 = 0x15u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x5700u);
    _cfg_wr16((r1 + 0x4eu), r0);
    r0 = _cfg_rd16((r6 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x14u), r0);
L_00298a30:;
    r5 = (r5) + (0x1u);
    r0 = r7;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00298844; }
L_00298a48:;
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

// DECOMP_FUNC(0x00374e60, 1700)
// Capstone ARM: 422 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void battle_func_00374e60() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff7, 0xe1a07001, 0xe1a06002, 0xe59f03bc\n"
        ".word 0xe59f93c0, 0xe59fa3c0, 0xe2801008, 0xed2d8b06\n"
        ".word 0xe24dde11, 0xe28ab501, 0xe5903004, 0xe590c000\n"
        ".word 0xe8910032, 0xe5900014, 0xe58d30fc, 0xe3a03000\n"
        ".word 0xe58d010c, 0xe28d0c01, 0xe58dc0f8, 0xe8800032\n"
        ".word 0xe28d10f8, 0xe592001c, 0xe59f2374, 0xe20000ff\n"
        ".word 0xe7910100, 0xe5991000, 0xe3800a01, 0xe281c008\n"
        ".word 0xe8810005, 0xe589c000, 0xe58d30e8, 0xe58d30ec\n"
        ".word 0xe58d30f0, 0xe5970014, 0xe5968168, 0xe3c00c06\n"
        ".word 0xe3580001, 0xc3802a02, 0xd3c02a02, 0xe5870014\n"
        ".word 0xe3c20b02, 0xe3580002, 0xe5870014, 0xc3800901\n"
        ".word 0xd3c00901, 0xe5870014, 0xe3a00000, 0xe3580000\n"
        ".word 0xe1a05000, 0xe58d004c, 0xda000166, 0xed9faac3\n"
        ".word 0xed9f9ac3, 0xeddfaac3, 0xeddf9ac3, 0xe0851085\n"
        ".word 0xe0811185, 0xe3a00f5b, 0xe0800181, 0xe0864000\n"
        ".word 0xe5d40025, 0xe3500000, 0x0a00014c, 0xe5d40024\n"
        ".word 0xe3500000, 0x0a00001e, 0xe2840010, 0xec900a05\n"
        ".word 0xe594000c, 0xe20010ff, 0xe28d0080, 0xebfffcb7\n"
        ".word 0xe28dc080, 0xe89c000f, 0xe28dc090, 0xe88d000f\n"
        ".word 0xe89c000f, 0xe28dc010, 0xe88c000f, 0xe28dc0a0\n"
        ".word 0xe89c000f, 0xe28dc020, 0xe88c000f, 0xe284c028\n"
        ".word 0xe89d000f, 0xe88c000f, 0xe28dc010, 0xe89c000f\n"
        ".word 0xe284c038, 0xe88c000f, 0xe28dc020, 0xe89c000f\n"
        ".word 0xe284c048, 0xe88c000f, 0xe3a01000, 0xe5c41024\n"
        ".word 0xea000006, 0xe2840028, 0xe28dc020, 0xec900a08\n"
        ".word 0xe2840048, 0xec8d0a08, 0xe890000f, 0xe88c000f\n"
        ".word 0xe5940004, 0xe20000ff, 0xe3500005, 0x379ff100\n"
        ".word 0xea0000ef, 0x00375028, 0x0037536c, 0x003753bc\n"
        ".word 0x00375054, 0x003750c8, 0xed940a00, 0xe28d00e8\n"
        ".word 0xe0800105, 0xeeb80ac0, 0xe3a01001, 0xed800a00\n"
        ".word 0xe5972014, 0xe2850009, 0xe1820011, 0xe5870014\n"
        ".word 0xea0000df, 0xe5940008, 0xe59d1128, 0xe3500000\n"
        ".word 0xb59d0128, 0xe2811040, 0xa591106c, 0xb59000a4\n"
        ".word 0xa7910100, 0xe59d100c, 0xe3550000, 0xe2804f52\n"
        ".word 0x058d1070, 0x158d1078, 0xe59d101c, 0xe2802f8a\n"
        ".word 0x058d1074, 0x158d107c, 0xed8d9a03, 0xe1a0100d\n"
        ".word 0xed8d9a07, 0xe1a00001, 0xebfcbff2, 0xe1a0100d\n"
        ".word 0xe1a02004, 0xe1a00001, 0xebfcbfee, 0xe3a00001\n"
        ".word 0xe58d004c, 0xea0000c2, 0xe5940008, 0xe59d1128\n"
        ".word 0xe3500000, 0xe2811040, 0xb59d0128, 0xa591106c\n"
        ".word 0xb59040a4, 0xa7914100, 0xe59d000c, 0xe58d0070\n"
        ".word 0xe59d001c, 0xe58d0074, 0xed8d9a03, 0xed8d9a07\n"
        ".word 0xe1a00004, 0xeb01c3d9, 0xeeb08a40, 0xe1a00004\n"
        ".word 0xeb01c3cf, 0xe5940260, 0xeef08a40, 0xe5901000\n"
        ".word 0xe5911014, 0xe12fff31, 0xe58d0040, 0xe28d0088\n"
        ".word 0xe2841f8a, 0xebfd2bde, 0xe59d0040, 0xe5900000\n"
        ".word 0xe3500102, 0x0a000043, 0xe3500202, 0x0a000002\n"
        ".word 0xe3500101, 0x1a000079, 0xea000073, 0xee380ac8\n"
        ".word 0xe59f00e8, 0xe28d10b8, 0xe5900000, 0xe58d1084\n"
        ".word 0xe3100001, 0xee8a8a00, 0x1a000015, 0xe59f00cc\n"
        ".word 0xfafd2bd3, 0xe3500000, 0xe320f000, 0x0a000010\n"
        ".word 0xeef00a4a, 0xe59f00b8, 0xeeb00a49, 0xe2801010\n"
        ".word 0xedc00a00, 0xed800a01, 0xed800a02, 0xed800a03\n"
        ".word 0xec810a02, 0xe2801024, 0xed800a06, 0xed800a07\n"
        ".word 0xed800a08, 0xec810a02, 0xed800a0b, 0xe59f007c\n"
        ".word 0xe1a00000, 0xe59f1078, 0xe59d0084, 0xebfd2bb4\n"
        ".word 0xed8d8a2e, 0xe3a00000, 0xe58d00bc, 0xe58d00c0\n"
        ".word 0xe58d00c4, 0xe58d00c8, 0xed8d8a33, 0xe58d00d0\n"
        ".word 0xe58d00d4, 0xe58d00d8, 0xe58d00dc, 0xed8d8a38\n"
        ".word 0xe1a0100d, 0xe58d00e4, 0xe28d20b8, 0xe1a00001\n"
        ".word 0xebfcbf94, 0xe320f000, 0xe320f000, 0xea000043\n"
        ".word 0x0041057c, 0x000a0080, 0x004652a0, 0x804f02c0\n"
        ".word 0x3f800000, 0x00000000, 0xbf800000, 0x40000000\n"
        ".word 0x00476634, 0x004efd6c, 0xee380ac8, 0xe51f1014\n"
        ".word 0xe28d0038, 0xe5911000, 0xe58d00e4, 0xe3110001\n"
        ".word 0xee8a8a00, 0x1a000015, 0xe51f0030, 0xfafd2b94\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000010, 0xeef00a4a\n"
        ".word 0xe51f0044, 0xeeb00a49, 0xe2801010, 0xedc00a00\n"
        ".word 0xed800a01, 0xed800a02, 0xed800a03, 0xec810a02\n"
        ".word 0xe2801024, 0xed800a06, 0xed800a07, 0xed800a08\n"
        ".word 0xec810a02, 0xed800a0b, 0xe51f0080, 0xe1a00000\n"
        ".word 0xe51f1084, 0xe59d00e4, 0xebfd2b75, 0xed8d8a0e\n"
        ".word 0xe3a00000, 0xe58d003c, 0xe58d0040, 0xe58d0044\n"
        ".word 0xe58d0048, 0xed8d8a13, 0xe58d0050, 0xe58d0054\n"
        ".word 0xe58d0058, 0xe58d005c, 0xed8d8a18, 0xe1a0100d\n"
        ".word 0xe58d0064, 0xe28d2038, 0xe1a00001, 0xebfcbf55\n"
        ".word 0xe320f000, 0xe320f000, 0xea000004, 0xee780ac8\n"
        ".word 0xe28d00b0, 0xee8a0aa0, 0xee680a00, 0xec800a02\n"
        ".word 0xe1a0100d, 0xe28d2088, 0xe1a00001, 0xebfcbf49\n"
        ".word 0xe1a0100d, 0xe2842f52, 0xe1a00001, 0xebfcbf45\n"
        ".word 0xe3a00001, 0xe58d004c, 0xea000019, 0xee000a10\n"
        ".word 0xe28d00e8, 0xe0800105, 0xeeb80a40, 0xee300a29\n"
        ".word 0xed800a00, 0xe59d0128, 0xe59000a4, 0xe3500000\n"
        ".word 0x0a00000f, 0xe2801f5e, 0xe28d4020, 0xec910a08\n"
        ".word 0xe2801f66, 0xec8d0a08, 0xe891000e, 0xe59001a4\n"
        ".word 0xe58d002c, 0xe884000e, 0xea000005, 0xee000a10\n"
        ".word 0xe28d00e8, 0xe0800105, 0xeeb80a40, 0xee300a29\n"
        ".word 0xed800a00, 0xe59fc11c, 0xe5993000, 0xe3550002\n"
        ".word 0xe3a0e003, 0x03a0e002, 0xe0850085, 0xe35e0001\n"
        ".word 0xe1a0400d, 0xe280212e, 0x0a000006, 0xe35e0002\n"
        ".word 0x0a00000b, 0xe35e0003, 0x0a000010, 0xe35e0004\n"
        ".word 0x1a00001e, 0xea000015, 0xe1a01004, 0xe2830008\n"
        ".word 0xe8830404, 0xebfcb177, 0xe5990000, 0xe2800018\n"
        ".word 0xea000015, 0xe1a01004, 0xe2830008, 0xe8830804\n"
        ".word 0xebfcb17d, 0xe5990000, 0xe2800028, 0xea00000e\n"
        ".word 0xe8831004, 0xe1a01004, 0xe59f209c, 0xe2830008\n"
        ".word 0xebfcb198, 0xe5990000, 0xe2800040, 0xea000006\n"
        ".word 0xe8831004, 0xe1a01004, 0xe59f2080, 0xe2830008\n"
        ".word 0xebfcb1b1, 0xe5990000, 0xe2800050, 0xe5890000\n"
        ".word 0xe2855001, 0xe1580005, 0xcafffea7, 0xe59d004c\n"
        ".word 0xe3500000, 0x0a000007, 0xe5990000, 0xe3a0214e\n"
        ".word 0xe28d1070, 0xe8a00404, 0xebfcb152, 0xe5990000\n"
        ".word 0xe2800018, 0xe5890000, 0xe5990000, 0xe3a0212a\n"
        ".word 0xe28d10e8, 0xe8a00404, 0xebfcb1ae, 0xe5990000\n"
        ".word 0xe2800018, 0xe5890000, 0xe28dde11, 0xecbd8b06\n"
        ".word 0xe28dd00c, 0xe8bd8ff0, 0x000f02c0, 0x00bf02c1\n"
        ".word 0x00ff02c1\n"
    );
}

// DECOMP_FUNC(0x003e2ffc, 1732)
// Capstone ARM: 429 instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_003e2ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2ffc");
extern "C" u32 __h18_lift_003e2ffc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r5 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r3 = 0x0u;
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
    r6 = 0x0u;
    s[2] = s[0];
    r10 = r3;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    sp = (sp) - (0x10u);
    r5 = r6;
    r3 = r6;
    lr = r6;
    r12 = r6;
    r4 = r6;
    r7 = r6;
    r8 = r6;
    if (Z) { goto L_003e359c; }
    r7 = _cfg_rd32((r0 + 0xcu));
    r9 = 0x8057u;
    r6 = _cfg_rd32((r0 + 0x14u));
    s[6] = 0x437f0000u;
    (void)_cfg_sub_f(r7, r9, N, Z, C, V);
    s[7] = 0x41f80000u;
    s[5] = 0x3f000000u;
    r9 = (r7) - (r9);
    if (Z) { goto L_003e32ac; }
    if (N == V) { goto L_003e30c0; }
    r7 = (r7) - (0x6000u);
    r7 = _cfg_sub_f(r7, 0x50u, N, Z, C, V);
    if (Z) { goto L_003e31cc; }
    r7 = (r7) - (0x2000u);
    r7 = _cfg_sub_f(r7, 0x6u, N, Z, C, V);
    if (!Z) { goto L_003e3588; }
    goto L_003e3488;
L_003e30c0:;
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e30d8; }
    r7 = (r9) - (0xd00u);
    r7 = _cfg_sub_f(r7, 0xbu, N, Z, C, V);
    if (!Z) { goto L_003e3588; }
    goto L_003e33c4;
L_003e30d8:;
    s[4] = _cfg_rd32(r2);
    r3 = 0x20u;
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[1]; }
    if (!Z && (N == V)) { goto L_003e3100; }
    s[3] = s[0];
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[4] = s[0]; }
L_003e3100:;
    s[3] = s[5];
    s[7] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[4] = s[0];
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    r12 = s[3];
    s[3] = s[1];
    r12 = (r12) & (0xffu);
    _cfg_vcmp_f(s[7], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[3]; }
    if (!Z && (N == V)) { goto L_003e313c; }
    _cfg_vcmp_f(s[7], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[4] = s[7]; }
L_003e313c:;
    s[7] = s[5];
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[4] = static_cast<u32>(_cfg_f32(s[7]));
    s[7] = s[0];
    r7 = s[4];
    s[4] = s[3];
    s[3] = _cfg_rd32((r2 + 0x8u));
    r7 = (r7) & (0xffu);
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e317c; }
    s[8] = s[7];
    _cfg_vcmp_f(s[3], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[7]; }
L_003e317c:;
    s[8] = s[5];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[3] = static_cast<u32>(_cfg_f32(s[8]));
    r9 = s[3];
    s[3] = _cfg_rd32((r2 + 0xcu));
    r9 = (r9) & (0xffu);
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003e32a4; }
    _cfg_vcmp_f(s[3], s[7], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[7]; }
L_003e31ac:;
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[3] = static_cast<u32>(_cfg_f32(s[5]));
    r2 = s[3];
    r2 = (r2) & (0xffu);
    r2 = (r2) | ((r9 << 8u));
    r2 = (r2) | ((r7 << 16u));
    r12 = (r2) | ((r12 << 24u));
    goto L_003e3588;
L_003e31cc:;
    s[4] = _cfg_rd32(r2);
    r3 = 0x20u;
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[1]; }
    if (!Z && (N == V)) { goto L_003e31f4; }
    s[3] = s[0];
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[4] = s[0]; }
L_003e31f4:;
    s[3] = s[5];
    s[7] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[6])));
    s[4] = s[0];
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    r12 = s[3];
    s[3] = s[1];
    r12 = (r12) & (0xffu);
    _cfg_vcmp_f(s[7], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[7] = s[3]; }
    if (!Z && (N == V)) { goto L_003e3234; }
    s[8] = s[4];
    _cfg_vcmp_f(s[7], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[7] = s[4]; }
L_003e3234:;
    s[8] = s[5];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
    s[7] = static_cast<u32>(_cfg_f32(s[8]));
    s[8] = s[3];
    s[3] = s[4];
    r7 = s[7];
    s[7] = _cfg_rd32((r2 + 0x8u));
    r7 = (r7) & (0xffu);
    _cfg_vcmp_f(s[7], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[8]; }
    if (!Z && (N == V)) { goto L_003e3270; }
    _cfg_vcmp_f(s[7], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[3] = s[7]; }
L_003e3270:;
    s[7] = s[5];
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[3] = static_cast<u32>(_cfg_f32(s[7]));
    r9 = s[3];
    s[3] = _cfg_rd32((r2 + 0xcu));
    r9 = (r9) & (0xffu);
    _cfg_vcmp_f(s[3], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[8]; }
    if (!Z && (N == V)) { goto L_003e31ac; }
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003e31ac; }
L_003e32a4:;
    s[3] = s[4];
    goto L_003e31ac;
L_003e32ac:;
    s[3] = _cfg_rd32(r2);
    r3 = 0x10u;
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[1]; }
    if (!Z && (N == V)) { goto L_003e32d4; }
    s[4] = s[0];
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[0]; }
L_003e32d4:;
    s[4] = s[5];
    s[6] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[4]));
    s[4] = s[1];
    _cfg_vcmp_f(s[6], s[4], N, Z, C, V);
    r12 = s[3];
    s[3] = s[0];
    r12 = (r12) & (0xffu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e3310; }
    _cfg_vcmp_f(s[6], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[3] = s[6]; }
L_003e3310:;
    s[6] = s[5];
    s[8] = s[0];
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[6]));
    r7 = s[3];
    s[3] = _cfg_rd32((r2 + 0x8u));
    r7 = (r7) & (0xffu);
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e334c; }
    s[6] = s[8];
    _cfg_vcmp_f(s[3], s[6], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[8]; }
L_003e334c:;
    s[6] = s[5];
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[6]));
    s[6] = _cfg_rd32((r2 + 0xcu));
    _cfg_vcmp_f(s[6], s[4], N, Z, C, V);
    r9 = s[3];
    s[3] = s[8];
    r9 = (r9) & (0xffu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e3384; }
    _cfg_vcmp_f(s[6], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[3] = s[6]; }
L_003e3384:;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[3];
    r2 = (r2) & (0xffu);
    r2 = (r2) | ((r9 << 1u));
    r2 = (r2) | ((r7 << 6u));
    r2 = (r2) | ((r12 << 11u));
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) | ((r2 << 16u));
    goto L_003e3588;
L_003e33c4:;
    s[4] = _cfg_rd32(r2);
    r3 = 0x10u;
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[1]; }
    if (!Z && (N == V)) { goto L_003e33ec; }
    s[3] = s[0];
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[4] = s[0]; }
L_003e33ec:;
    s[3] = s[5];
    s[6] = s[0];
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[7])));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    r12 = s[3];
    s[3] = s[1];
    r12 = (r12) & (0xffu);
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[4] = s[3]; }
    if (!Z && (N == V)) { goto L_003e342c; }
    s[8] = s[6];
    _cfg_vcmp_f(s[4], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[4] = s[6]; }
L_003e342c:;
    s[8] = s[5];
    s[9] = 0x427c0000u;
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[9])));
    s[4] = static_cast<u32>(_cfg_f32(s[8]));
    r7 = s[4];
    s[4] = _cfg_rd32((r2 + 0x8u));
    r7 = (r7) & (0xffu);
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003e3464; }
    _cfg_vcmp_f(s[4], s[6], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[6]; }
    if (C) { s[3] = s[4]; }
L_003e3464:;
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[5]));
    r2 = s[3];
    r2 = (r2) & (0xffu);
    r2 = (r2) | ((r7 << 5u));
    r2 = (r2) | ((r12 << 11u));
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) | ((r2 << 16u));
    goto L_003e3588;
L_003e3488:;
    s[4] = _cfg_rd32(r2);
    s[3] = s[1];
    r3 = 0x10u;
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003e34b4; }
    s[3] = s[0];
    _cfg_vcmp_f(s[4], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = s[0]; }
    if (C) { s[3] = s[4]; }
L_003e34b4:;
    s[4] = s[5];
    s[7] = 0x41700000u;
    s[6] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[4]));
    s[4] = s[1];
    _cfg_vcmp_f(s[6], s[4], N, Z, C, V);
    r12 = s[3];
    s[3] = s[0];
    r12 = (r12) & (0xffu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e34f4; }
    _cfg_vcmp_f(s[6], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[3] = s[6]; }
L_003e34f4:;
    s[6] = s[5];
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[6]));
    s[6] = _cfg_rd32((r2 + 0x8u));
    _cfg_vcmp_f(s[6], s[4], N, Z, C, V);
    r7 = s[3];
    s[3] = s[0];
    r7 = (r7) & (0xffu);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[6] = s[4]; }
    if (!Z && (N == V)) { goto L_003e3530; }
    s[8] = s[3];
    _cfg_vcmp_f(s[6], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[6] = s[3]; }
L_003e3530:;
    s[8] = s[5];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[6]) * _cfg_f32(s[7])));
    s[6] = static_cast<u32>(_cfg_f32(s[8]));
    r9 = s[6];
    s[6] = _cfg_rd32((r2 + 0xcu));
    r9 = (r9) & (0xffu);
    _cfg_vcmp_f(s[6], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[3] = s[4]; }
    if (!Z && (N == V)) { goto L_003e3564; }
    _cfg_vcmp_f(s[6], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[3] = s[6]; }
L_003e3564:;
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[3] = static_cast<u32>(_cfg_f32(s[5]));
    r2 = s[3];
    r2 = (r2) & (0xffu);
    r2 = (r2) | ((r9 << 4u));
    r2 = (r2) | ((r7 << 8u));
    r2 = (r2) | ((r12 << 12u));
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) | ((r2 << 16u));
L_003e3588:;
    r2 = (r0) + (0x4u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) * (r7);
    r2 = (r2) * (r3);
    r7 = (r2 >> 3u);
L_003e359c:;
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (Z) { goto L_003e368c; }
    r5 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3678; }
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) - (0x8100u);
    r1 = _cfg_sub_f(r1, 0xa5u, N, Z, C, V);
    if (Z) { goto L_003e35dc; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[3] = 0x4b7fffffu;
    if (Z) { goto L_003e3618; }
    r1 = (r1) - (0x700u);
    r1 = _cfg_sub_f(r1, 0x4bu, N, Z, C, V);
    if (Z) { goto L_003e3648; }
    goto L_003e3678;
L_003e35dc:;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    lr = 0x10u;
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_003e35fc; }
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = s[2]; }
L_003e35fc:;
    s[1] = 0x477fff00u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    r1 = ((r1) & 0xFFFFu);
    r4 = (r1) | ((r1 << 16u));
    goto L_003e3678;
L_003e3618:;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    lr = 0x18u;
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_003e3638; }
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = s[2]; }
L_003e3638:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r4 = s[0];
    goto L_003e3678;
L_003e3648:;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    lr = 0x20u;
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_003e3668; }
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = s[2]; }
L_003e3668:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    r4 = (r1) | ((r10 << 24u));
L_003e3678:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = (r1) * (r0);
    r0 = (r0) * (lr);
    r8 = (r0 >> 3u);
L_003e368c:;
    r9 = (sp) + (0x8u);
    r2 = r12;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, lr);
    }
    r1 = r7;
    r0 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_00374240(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x003a5984, 1736)
// Capstone ARM: 430 instructions through unconditional pop; 16 trailing data bytes.
extern "C" __attribute__((naked)) void shop_func_003a5984() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d5ff0, 0xe1a04000, 0xe3a01000, 0xe1a00001\n"
        ".word 0xebfbe3c9, 0xebfbd22f, 0xe3500000, 0x0a00004e\n"
        ".word 0xe2847b57, 0xe2877f52, 0xe5970000, 0xe3500000\n"
        ".word 0x0a000010, 0xebfc21eb, 0xe3500000, 0x0a00019c\n"
        ".word 0xe5970000, 0xe5901008, 0xe591100c, 0xe3510000\n"
        ".word 0xaa000008, 0xe3a01001, 0xebfbeb39, 0xed9f0aef\n"
        ".word 0xe5970000, 0xeddf0aee, 0xeeb01a40, 0xe3a01000\n"
        ".word 0xe5900008, 0xebfbd22c, 0xe5940860, 0xe2845e86\n"
        ".word 0xe3500003, 0x0a000037, 0xe3500005, 0x03a00002\n"
        ".word 0x13a00000, 0xebfbd180, 0xe1a00004, 0xebfa28cb\n"
        ".word 0xe1a06000, 0xe1a00004, 0xebfa28b1, 0xe5940860\n"
        ".word 0xe0801080, 0xe0610280, 0xe0840100, 0xe5900888\n"
        ".word 0xe3500000, 0xda000002, 0xebfb65ae, 0xe3500000\n"
        ".word 0x13a06001, 0xe5940860, 0xe0801580, 0xe0802080\n"
        ".word 0xe0620280, 0xe0841081, 0xe0840100, 0xe2818b03\n"
        ".word 0xe2800d22, 0xe2888094, 0xebfa3747, 0xe0889100\n"
        ".word 0xe5940860, 0xe3a08000, 0xe3a0a001, 0xe3500008\n"
        ".word 0x0a000008, 0xe1a00009, 0xebfa2d3d, 0xe1d920b0\n"
        ".word 0xe1a01000, 0xe1a00002, 0xebfa2cbf, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000010, 0xe3560000, 0x0a00000e\n"
        ".word 0xebfa33df, 0xe3a01009, 0xe1a00004, 0xebfa2341\n"
        ".word 0xe320f000, 0xe320f000, 0xea000152, 0xe1a00004\n"
        ".word 0xe8bd5ff0, 0xeafa2899, 0xe3a00001, 0xebfbd14a\n"
        ".word 0xe320f000, 0xe320f000, 0xeaffffc6, 0xe320f000\n"
        ".word 0xebfa286f, 0xe59f929c, 0xe3500000, 0x1a00000b\n"
        ".word 0xe2846801, 0xe2866c5d, 0xe1d604fc, 0xebfbdf75\n"
        ".word 0xe3500006, 0xe320f000, 0x0a000004, 0xebfa2858\n"
        ".word 0xe3500000, 0xe320f000, 0x1a00009c, 0xea00004c\n"
        ".word 0xe5940010, 0xe3500000, 0x0a000002, 0xe3500001\n"
        ".word 0x0a000004, 0xea000006, 0xe5940860, 0xe3500007\n"
        ".word 0x0a000133, 0xea000002, 0xe5940860, 0xe3500007\n"
        ".word 0x0a00012f, 0xe5940860, 0xe3500000, 0x1a00000d\n"
        ".word 0xe5d40014, 0xe3500000, 0x1a000007, 0xe5940018\n"
        ".word 0xe3500008, 0x0a000004, 0xe3a00e41, 0xebfc6c00\n"
        ".word 0xe3500000, 0xe320f000, 0x1a000002, 0xe5940010\n"
        ".word 0xe3500001, 0x1a00011e, 0xe5940860, 0xe3500003\n"
        ".word 0x03a00000, 0x0bfbce6b, 0xe5940860, 0xe3500004\n"
        ".word 0x03a00001, 0x0bfbce67, 0xe5940860, 0xe3500005\n"
        ".word 0x03a00002, 0x0bfbce63, 0xe3a00000, 0xe320f000\n"
        ".word 0xebfbcf5e, 0xe5940860, 0xe5c4801e, 0xe5c4801f\n"
        ".word 0xe3500000, 0x1a00000a, 0xe5d40014, 0xe3500000\n"
        ".word 0x1a000104, 0xe5940018, 0xe3500008, 0x0a000101\n"
        ".word 0xe3a00e41, 0xebfc6bde, 0xe3500000, 0xe320f000\n"
        ".word 0x0a0000fc, 0xe5940860, 0xe7990180, 0xe5850000\n"
        ".word 0xebfa2810, 0xe3a01001, 0xe1a00004, 0xebfa2a05\n"
        ".word 0xe5950000, 0xe3500003, 0x0a000002, 0xe3500005\n"
        ".word 0x0a00009d, 0xea00009a, 0xe3a00001, 0xebfbd0ea\n"
        ".word 0xea0000ec, 0xe1d604fe, 0xebfbdf1e, 0xe3500006\n"
        ".word 0xe320f000, 0x0a000049, 0xebfb422f, 0xe3500000\n"
        ".word 0x15d4001e, 0x13500000, 0x0a0000d9, 0xe3a00000\n"
        ".word 0xebfa2cb6, 0xe3a01001, 0xe2840fea, 0xebfa35c7\n"
        ".word 0xe320f000, 0xe320f000, 0xebfa3346, 0xe2845b57\n"
        ".word 0xe2855f49, 0xe3a0b004, 0xe5950000, 0xe3a09003\n"
        ".word 0xe3500003, 0x0a00000b, 0xe3500001, 0x0585b000\n"
        ".word 0x0a000008, 0xebfbdc02, 0xe3a00000, 0xe5859000\n"
        ".word 0xebfa2a7c, 0xe5970000, 0xe3500000, 0x0a000001\n"
        ".word 0xebfc0765, 0xe5878000, 0xe594085c, 0xebfa3734\n"
        ".word 0xe2840b02, 0xe2800028, 0xebfa3722, 0xe1d605f0\n"
        ".word 0xe3a05000, 0xe3500000, 0xda000005, 0xe320f000\n"
        ".word 0xebfc4cb3, 0xe1d605f0, 0xe2855001, 0xe1500005\n"
        ".word 0xcafffff9, 0xe3e00000, 0xe1c685b0, 0xe1c604bc\n"
        ".word 0xe1c604be, 0xe5848008, 0xe5849004, 0xe5940860\n"
        ".word 0xe59f6044, 0xe2843a15, 0xe2842b57, 0xe3500007\n"
        ".word 0xe3a0c002, 0xe2833ed6, 0xe2822f4f, 0x379ff100\n"
        ".word 0xea0000a8, 0x003a5ee8, 0x003a5ee8, 0x003a5ee8\n"
        ".word 0x003a5f70, 0x003a5f70, 0x003a5f70, 0x003a5f70\n"
        ".word 0x00000000, 0xc6fa0000, 0x0044df98, 0x323232ff\n"
        ".word 0xe5940010, 0xe3500000, 0x0a000002, 0xe3500001\n"
        ".word 0x0a000004, 0xea000006, 0xe5940860, 0xe3500007\n"
        ".word 0x0a000097, 0xea000002, 0xe5940860, 0xe3500007\n"
        ".word 0x0a000093, 0xe5940860, 0xe3500000, 0x1a00000d\n"
        ".word 0xe5d40014, 0xe3500000, 0x1a000007, 0xe5940018\n"
        ".word 0xe3500008, 0x0a000004, 0xe3a00e41, 0xebfc6b64\n"
        ".word 0xe3500000, 0xe320f000, 0x1a000002, 0xe5940010\n"
        ".word 0xe3500001, 0x1a000082, 0xe5940860, 0xe3500003\n"
        ".word 0x03a00000, 0x0bfbcdcf, 0xe5940860, 0xe3500004\n"
        ".word 0x03a00001, 0x0bfbcdcb, 0xe5940860, 0xe3500005\n"
        ".word 0x03a00002, 0x0bfbcdc7, 0xe3a00000, 0xe320f000\n"
        ".word 0xebfbcec2, 0xe5940860, 0xe5c4801e, 0xe3500000\n"
        ".word 0x1a00000a, 0xe5d40014, 0xe3500000, 0x1a000069\n"
        ".word 0xe5940018, 0xe3500008, 0x0a000066, 0xe3a00e41\n"
        ".word 0xebfc6b43, 0xe3500000, 0xe320f000, 0x0a000061\n"
        ".word 0xe5940860, 0xe0890180, 0xe5900004, 0xe5850000\n"
        ".word 0xebfa2774, 0xe3a01001, 0xe1a00004, 0xebfa2969\n"
        ".word 0xe5950000, 0xe3500003, 0x0affff66, 0xe3500005\n"
        ".word 0x0a000001, 0xe3a00000, 0xeaffff63, 0xe3a00002\n"
        ".word 0xeaffff61, 0xe2841b57, 0xe2811f57, 0xe5838000\n"
        ".word 0xe3500001, 0xe5818000, 0x0581a000, 0x0a000001\n"
        ".word 0xe3500002, 0x0581c000, 0xe59f0128, 0xe0845000\n"
        ".word 0xe5c5a000, 0xe5920000, 0xe3500001, 0xda000010\n"
        ".word 0xe5940160, 0xe28f1e11, 0xebfbac39, 0xe5942168\n"
        ".word 0xe1a01000, 0xe1a00002, 0xebfbc4a8, 0xe5940168\n"
        ".word 0xe320f000, 0xebf7e01b, 0xe3a01001, 0xe1a00004\n"
        ".word 0xebfa225e, 0xe1a01006, 0xe3a00000, 0xe5849008\n"
        ".word 0xebfbe468, 0xe5c58000, 0xea00002e, 0xe2841b57\n"
        ".word 0xe2811f56, 0xe583a000, 0xe3500004, 0xe5818000\n"
        ".word 0x0581a000, 0x0a000004, 0xe3500005, 0x0581c000\n"
        ".word 0x0a000001, 0xe3500006, 0x05819000, 0xe2845b57\n"
        ".word 0xe2855f59, 0xe5c5a000, 0xe5920000, 0xe3500001\n"
        ".word 0xdaffffeb, 0xe5940160, 0xe28f107c, 0xebfbac14\n"
        ".word 0xe5942168, 0xe1a01000, 0xe1a00002, 0xebfbc483\n"
        ".word 0xe5940168, 0xe320f000, 0xebf7dff6, 0xe3a01002\n"
        ".word 0xe1a00004, 0xebfa2239, 0xe1a01006, 0xe3a00000\n"
        ".word 0xe584b008, 0xebfbe443, 0xe320f000, 0xe320f000\n"
        ".word 0xeaffffd7, 0xe320f000, 0xebfac1cf, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000003, 0xebfa3289, 0xe1a00004\n"
        ".word 0xe320f000, 0xebfa26e4, 0xe1a00004, 0xe8bd5ff0\n"
        ".word 0xeafa2663, 0xe8bd9ff0, 0x00015d65, 0x706f6873\n"
        ".word 0x326e695f, 0x00000000\n"
    );
}

// DECOMP_FUNC(0x00364820, 1764)
// Capstone ARM: 436 instructions through unconditional pop; 20 trailing data bytes.
extern "C" __attribute__((naked)) void func_00364820() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff8, 0xe1a05000, 0xe3a04000, 0xe1a0a004\n"
        ".word 0xe59f06b8, 0xe5850000, 0xe5950244, 0xe5951240\n"
        ".word 0xe0400001, 0xe1540140, 0xaa000014, 0xe5950240\n"
        ".word 0xe0806104, 0xe5967000, 0xe3570000, 0x0a000009\n"
        ".word 0xe5970000, 0xe5901000, 0xe1a00007, 0xe12fff31\n"
        ".word 0xe5970004, 0xe5901000, 0xe591200c, 0xe1a01007\n"
        ".word 0xe12fff32, 0xe586a000, 0xe2850d09, 0xe2844001\n"
        ".word 0xe8900003, 0xe0410000, 0xe1540140, 0xbaffffea\n"
        ".word 0xe59f164c, 0xe2854f8f, 0xe585124c, 0xe5950240\n"
        ".word 0xe5850244, 0xe595023c, 0xe3500000, 0x15941004\n"
        ".word 0x13510000, 0x0a000002, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe5140010, 0xe2445014, 0xe504000c\n"
        ".word 0xe5140014, 0xe3500000, 0x15951004, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe59f05f0, 0xe5250228, 0xe3a00002, 0xe5d511f7\n"
        ".word 0xe1d00001, 0x1a000004, 0xe585a17c, 0xe585a180\n"
        ".word 0xe5950184, 0xe2000103, 0xe5850184, 0xe2852e17\n"
        ".word 0xe5951004, 0xe892000c, 0xe1a00005, 0xeb003326\n"
        ".word 0xe5959158, 0xe3590000, 0x0a000022, 0xe2894008\n"
        ".word 0xe8940110, 0xe1540008, 0x0a00000f, 0xe5946000\n"
        ".word 0xe5967004, 0xe3570000, 0x0a000008, 0xe5960000\n"
        ".word 0xe5901004, 0xe1a00006, 0xe12fff31, 0xe5970000\n"
        ".word 0xe1a01006, 0xe590200c, 0xe1a00007, 0xe12fff32\n"
        ".word 0xe2844004, 0xe1540008, 0x1affffef, 0xe5991008\n"
        ".word 0xe589100c, 0xe5990004, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe5990000, 0xe5901000, 0xe591200c, 0xe1a01009\n"
        ".word 0xe12fff32, 0xe585a158, 0xe595915c, 0xe3590000\n"
        ".word 0x0a000022, 0xe2894008, 0xe8940110, 0xe1540008\n"
        ".word 0x0a00000f, 0xe5946000, 0xe5967004, 0xe3570000\n"
        ".word 0x0a000008, 0xe5960000, 0xe5901004, 0xe1a00006\n"
        ".word 0xe12fff31, 0xe5970000, 0xe1a01006, 0xe590200c\n"
        ".word 0xe1a00007, 0xe12fff32, 0xe2844004, 0xe1540008\n"
        ".word 0x1affffef, 0xe5991008, 0xe589100c, 0xe5990004\n"
        ".word 0xe3500000, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe5990000, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01009, 0xe12fff32, 0xe585a15c\n"
        ".word 0xe5d501f7, 0xe3a0b001, 0xe1db0000, 0x0a000015\n"
        ".word 0xe2854f59, 0xe8940090, 0xe1540007, 0x0a00000f\n"
        ".word 0xe5946000, 0xe3560000, 0x0a000009, 0xe5960000\n"
        ".word 0xe5901000, 0xe1a00006, 0xe12fff31, 0xe5960004\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01006, 0xe12fff32\n"
        ".word 0xe584a000, 0xe2844004, 0xe1540007, 0x1affffef\n"
        ".word 0xe5950164, 0xe5850168, 0xe5954148, 0xe3540000\n"
        ".word 0x0a000009, 0xe5940000, 0xe5901000, 0xe1a00004\n"
        ".word 0xe12fff31, 0xe5940004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01004, 0xe12fff32, 0xe585a148, 0xe5954150\n"
        ".word 0xe3540000, 0x0a000009, 0xe5940000, 0xe5901000\n"
        ".word 0xe1a00004, 0xe12fff31, 0xe5940004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01004, 0xe12fff32, 0xe585a150\n"
        ".word 0xe2854f82, 0xe1c400d0, 0xe3500000, 0xe5851210\n"
        ".word 0x15941004, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe2444010, 0xe1c400d0\n"
        ".word 0xe3500000, 0xe5841008, 0x15941004, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe534500c, 0xe3550000, 0x15d40004, 0x13500000\n"
        ".word 0x0a000008, 0xe5950000, 0xe5901000, 0xe1a00005\n"
        ".word 0xe12fff31, 0xe5950004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01005, 0xe12fff32, 0xe2444074, 0xe2841004\n"
        ".word 0xe8910006, 0xe1520001, 0x80420001, 0xe0423001\n"
        ".word 0x81a00e00, 0xe08b31c3, 0x81a00fa0, 0x93a00000\n"
        ".word 0xe2800001, 0xe1530000, 0xc0422001, 0xc08b21c2\n"
        ".word 0xda000002, 0xe2800002, 0xe1520000, 0xcafffffc\n"
        ".word 0xe5841008, 0xe5940000, 0xe3500000, 0x13510000\n"
        ".word 0x0a000002, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe2444018, 0xe1c400d0, 0xe3500000, 0xe5841008\n"
        ".word 0x15941004, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe59f029c, 0xe2448e16\n"
        ".word 0xe5040160, 0xe5149030, 0xe3590000, 0x0a000022\n"
        ".word 0xe2894008, 0xe8940090, 0xe1540007, 0x0a00000f\n"
        ".word 0xe5945000, 0xe5956004, 0xe3560000, 0x0a000008\n"
        ".word 0xe5950000, 0xe5901004, 0xe1a00005, 0xe12fff31\n"
        ".word 0xe5960000, 0xe1a01005, 0xe590200c, 0xe1a00006\n"
        ".word 0xe12fff32, 0xe2844004, 0xe1540007, 0x1affffef\n"
        ".word 0xe5991008, 0xe589100c, 0xe5990004, 0xe3500000\n"
        ".word 0x13510000, 0x0a000002, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe5990000, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01009, 0xe12fff32, 0xe588a130, 0xe598300c\n"
        ".word 0xe59f01f8, 0xe3530000, 0x12831018, 0xe5880000\n"
        ".word 0x18910006, 0x0a000024, 0xe1510002, 0x1591c000\n"
        ".word 0x115c0008, 0x12811004, 0x1afffffa, 0xe1510002\n"
        ".word 0xe1a00001, 0x0a000015, 0xe2801004, 0xe0422001\n"
        ".word 0xe1a0c142, 0xe35c0000, 0xda000010, 0xe1b0ce82\n"
        ".word 0x5a000003, 0xe591c000, 0xe2811004, 0xe15c0008\n"
        ".word 0x1480c004, 0xe1b021c2, 0x0a000008, 0xe591c000\n"
        ".word 0xe15c0008, 0x1480c004, 0xe5b1c004, 0xe2811004\n"
        ".word 0xe15c0008, 0x1480c004, 0xe2522001, 0x1afffff6\n"
        ".word 0xe593101c, 0xe583001c, 0xe1510000, 0x13a01001\n"
        ".word 0x03a01000, 0xe3510000, 0x1588a00c, 0xe5989034\n"
        ".word 0xe3590000, 0x0a000022, 0xe2894008, 0xe8940090\n"
        ".word 0xe1540007, 0x0a00000f, 0xe5945000, 0xe5956004\n"
        ".word 0xe3560000, 0x0a000008, 0xe5950000, 0xe5901004\n"
        ".word 0xe1a00005, 0xe12fff31, 0xe5960000, 0xe1a01005\n"
        ".word 0xe590200c, 0xe1a00006, 0xe12fff32, 0xe2844004\n"
        ".word 0xe1540007, 0x1affffef, 0xe5991008, 0xe589100c\n"
        ".word 0xe5990004, 0xe3500000, 0x13510000, 0x0a000002\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe5990000\n"
        ".word 0xe5901000, 0xe591200c, 0xe1a01009, 0xe12fff32\n"
        ".word 0xe588a034, 0xe5b84028, 0xe3540000, 0x15d80004\n"
        ".word 0x13500000, 0x0a000008, 0xe5940000, 0xe5901000\n"
        ".word 0xe1a00004, 0xe12fff31, 0xe5940004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01004, 0xe12fff32, 0xe2480010\n"
        ".word 0xe2483018, 0xe8900005, 0xe3a01001, 0xe0422000\n"
        ".word 0xe08bc142, 0xe35c0001, 0xc08bc142, 0xda000006\n"
        ".word 0xe5902000, 0xe2811001, 0xe2800004, 0xe3520000\n"
        ".word 0x1582a00c, 0xe15c0001, 0xcafffff8, 0xe5930008\n"
        ".word 0xe2834004, 0xe583000c, 0xe5930004, 0xe3500000\n"
        ".word 0x15941004, 0x13510000, 0x0a000002, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe2440014, 0xe8bd8ff8\n"
        ".word 0x00420de4, 0x00421ca0, 0x00421434, 0x00420e80\n"
        ".word 0x00421510\n"
    );
}

// DECOMP_FUNC(0x003de10c, 1776)
// Capstone ARM: 439 instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_003de10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de10c");
extern "C" u32 __h18_lift_003de10c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r7 = r0;
    r8 = r1;
    r5 = r2;
    r10 = r3;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((r5 + 0x50u));
    r2 = 0x1u;
    r1 = r5;
    r0 = (r0) & (0x10u);
    r6 = (((r0 >> 4u)) >= 32u ? 0u : ((r6) >> (((r0 >> 4u)) & 31u)));
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e658(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_003de7dc; }
    r11 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (Z) { goto L_003de1a8; }
    r0 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de7dc; }
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003de7dc; }
L_003de180:;
    r0 = 0x434290u;
    r3 = r8;
    r2 = 0x0u;
    r1 = r11;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x33u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    goto L_003de7dc;
L_003de1a8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r0) | (0x80000u); }
    r1 = 0x439960u;
    if (Z) { _cfg_wr32((r5 + 0x50u), r0); }
    r0 = (r10) + ((r10 << 1u));
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32((sp + 0x20u), r0);
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003de2b8; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = _cfg_rd32((sp + 0x5cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003de2b8; }
    r0 = 0x435d18u;
    r2 = 0x2u;
    r10 = 0xfu;
    r3 = r8;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x3000u);
    _cfg_wr32((r0 + 0x48u), r5);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) | (0x8000u);
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r7) + (0x2u);
    _cfg_wr32((sp + 0xcu), r2);
    r0 = (r0) + (r1);
    r1 = 0x434290u;
    r2 = 0xc0u;
    _cfg_wr32((sp + 0x8u), r2);
    r2 = 0x1u;
    _cfg_wr32((sp + 0x2cu), r2);
    r12 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de260; }
L_003de254:;
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003de254; }
L_003de260:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r2 = 0x0u;
    r0 = r12;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x2cu));
    r1 = 0xbu;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr16((r0 + 0x26u), r2);
    r0 = 0x4342c8u;
    r2 = 0x0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x634u));
    r0 = (r0) | (0x2000000u);
    _cfg_wr32((r1 + 0x634u), r0);
    r0 = 0x435d48u;
    r1 = r5;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e658(r0, r1, r2, r3);
L_003de2b8:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003de2d8; }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x3000u);
    r0 = _cfg_rd32((r1 + 0x28u));
    r0 = (r0) | (0x8000u);
    _cfg_wr32((r1 + 0x28u), r0);
L_003de2d8:;
    (void)_cfg_sub_f(r10, 0x10u, N, Z, C, V);
    if (!C) { switch (r10) { case 0u: goto L_003de324; case 1u: goto L_003de324; case 2u: goto L_003de4b4; case 3u: goto L_003de4b4; case 4u: goto L_003de4b4; case 5u: goto L_003de4b4; case 6u: goto L_003de4b4; case 7u: goto L_003de4b4; case 8u: goto L_003de4b4; case 9u: goto L_003de4b4; case 10u: goto L_003de4b4; case 11u: goto L_003de4b4; case 12u: goto L_003de4b4; case 13u: goto L_003de4b4; case 14u: goto L_003de4b4; case 15u: goto L_003de774; default: break; } }
    goto L_003de7c4;
L_003de324:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r10 = 0x434290u;
    r4 = 0x0u;
    r0 = (r0) + (r7);
    r3 = r8;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r2 = r4;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    r2 = r5;
    _cfg_wr32((r0 + 0x38u), r4);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = r8;
    r0 = (r0) + (r7);
    r0 = __h18_call_00226948(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x5cu));
    r0 = (r7) + (0x5u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (r0) + (r1);
    r3 = r8;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1bu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8(r0);
    if (!Z) { r9 = (r9) + (0x1c00u); }
    if (!Z) { r9 = (r9) + (0x298u); }
    r1 = (r1) + (0x1u);
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32((r5 + 0xf8u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r5 + 0xf8u), r0);
    if (Z) { goto L_003de7c4; }
L_003de3cc:;
    r0 = _cfg_rd32(r9);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r6 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r6 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x10u), N, Z); }
    if (Z) { goto L_003de4a4; }
    r0 = _cfg_rd16s((r6 + 0x62u));
    r1 = _cfg_rd16s((r5 + 0x62u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_003de4a4; }
    r0 = _cfg_rd32((r6 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_003de4a4; }
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = 0x0u;
    r2 = r1;
    r0 = (r0) + (r7);
    _cfg_wr32((sp + 0xcu), r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r3 = r8;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r6);
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = r6;
    _cfg_wr32((r0 + 0x4cu), r1);
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = r8;
    r0 = (r0) + (r7);
    r0 = __h18_call_00226948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = _cfg_rd32((sp + 0x1cu));
    r3 = r8;
    r2 = 0x0u;
    r0 = (r0) + (r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1bu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    r1 = _cfg_rd8(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32((r6 + 0xf8u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r6 + 0xf8u), r0);
L_003de4a4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003de3cc; }
    goto L_003de7c4;
L_003de4b4:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r4 = 0x0u;
    r3 = r8;
    r0 = (r0) + (r7);
    r2 = r4;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r2 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r10, 0x9u, N, Z, C, V);
    _cfg_wr32((r0 + 0x38u), r4);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r3 = r10;
    r2 = r5;
    r0 = (r0) + (r7);
    r1 = r8;
    if (Z) { goto L_003de5c4; }
    r0 = __h18_call_003ddffc(r0, r1, r2, r3);
L_003de508:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    r3 = r8;
    r1 = _cfg_rd8(r0);
    r2 = 0x0u;
    r1 = (r1) + (0x1u);
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32((r5 + 0xf8u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r5 + 0xf8u), r0);
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = _cfg_rd16((r1 + 0xau));
    r0 = (r0) + (r1);
    r1 = (r0) + (r7);
    r0 = 0x434290u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r0;
    r0 = 0x17u;
    if (!Z) { r9 = (r9) + (0x1c00u); }
    _cfg_wr8((r1 + 0x4u), r0);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r9 = (r9) + (0x298u); }
    _cfg_wr32((r1 + 0x28u), r10);
    if (Z) { goto L_003de7c4; }
L_003de580:;
    r0 = _cfg_rd32(r9);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r6 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r6 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x10u), N, Z); }
    if (Z) { goto L_003de744; }
    r1 = _cfg_rd16s((r6 + 0x62u));
    r0 = _cfg_rd16s((r5 + 0x62u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_003de744; }
    r0 = _cfg_rd32((r6 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003de5d8; }
    goto L_003de744;
L_003de5c4:;
    /* nop/hint */
    r0 = __h18_call_0022686c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003de508;
L_003de5d8:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = 0x0u;
    r2 = r1;
    r0 = (r0) + (r7);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r3 = r8;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r6);
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r10, 0x9u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4cu), r1);
    r0 = _cfg_rd32((r6 + 0x5cu));
    if (Z) { goto L_003de754; }
    r12 = (r0) + (r7);
    r0 = _cfg_rd32((r6 + 0x50u));
    r3 = r8;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003de6e8; }
    r0 = 0x434290u;
    lr = _cfg_rd32(r0);
    r0 = _cfg_rd32((lr + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de670; }
L_003de648:;
    r2 = _cfg_rd8((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x25u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r0 + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (Z) { goto L_003de6e8; }
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003de648; }
L_003de670:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r2 = 0x0u;
    r0 = lr;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r0);
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x10u));
    if (N != V) { r1 = 0x0u; }
    r2 = 0x25u;
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32(sp);
    _cfg_wr8((r0 + 0x4u), r2);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x14u), r6);
    r2 = _cfg_rd32(sp);
    _cfg_wr32((r2 + 0x28u), r10);
    r0 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd32(sp);
    _cfg_wr16((r1 + 0x24u), r0);
L_003de6e8:;
    r0 = _cfg_rd32((sp + 0x20u));
    r3 = r8;
    r2 = 0x0u;
    r1 = _cfg_rd16((r0 + 0xau));
    r0 = _cfg_rd32((r6 + 0x5cu));
    r0 = (r0) + (r1);
    r0 = (r0) + (r7);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x17u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x28u), r10);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    r1 = _cfg_rd8(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r0, r1);
    r0 = _cfg_rd32((r6 + 0xf8u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r6 + 0xf8u), r0);
L_003de744:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003de580; }
    goto L_003de7c4;
L_003de754:;
    r0 = (r0) + (r7);
    r3 = r10;
    r2 = r6;
    r1 = r8;
    r0 = __h18_call_0022686c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003de6e8;
L_003de774:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (!Z) { goto L_003de7c4; }
    r0 = 0x434290u;
    r3 = r8;
    r2 = 0x0u;
    r1 = r11;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = 0x8u;
    r1 = 0x28u;
    _cfg_wr32((r0 + 0x88u), r2);
    _cfg_wr8((r6 + 0x4u), r1);
    _cfg_wr32((r6 + 0x14u), r5);
    r1 = _cfg_rd32(r4);
    r1 = (r1) | (0x8000000u);
    _cfg_wr32(r4, r1);
L_003de7c4:;
    r0 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de7dc; }
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003de180; }
L_003de7dc:;
    sp = (sp) + (0x34u);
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

// DECOMP_FUNC(0x002b1590, 1788)
// Capstone ARM: 446 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002b1590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1590");
extern "C" u32 __h18_lift_002b1590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[10] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[9] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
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
    s[2] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[7]));
    r5 = s[0];
    r8 = r1;
    r11 = 0x4e31a0u;
    r1 = (r5) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = (((r5 >> 31u)) >= 32u ? 0u : ((r1) >> (((r5 >> 31u)) & 31u))); }
    sp = (sp) - (0x44u);
    r9 = r2;
    r10 = r3;
    if (Z) { r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b15ec; }
    r2 = (((r5 << 1u)) >= 32u ? 0u : ((r2) << (((r5 << 1u)) & 31u)));
    r1 = (((r5 << 9u)) >= 32u ? 0u : ((r1) << (((r5 << 9u)) & 31u)));
    r2 = (((r2 >> 24u)) >= 32u ? 0u : ((r2) >> (((r2 >> 24u)) & 31u)));
    r12 = (((r5 >> 31u)) >= 32u ? 0u : ((r12) >> (((r5 >> 31u)) & 31u)));
    r2 = _cfg_rd32((r11 + (r2 << 2u)));
    r1 = (((r1 >> 16u)) >= 32u ? 0u : ((r1) >> (((r1 >> 16u)) & 31u)));
    r1 = (r1) | ((r12 << 23u));
    r1 = (r1) | (r2);
L_002b15ec:;
    r4 = s[1];
    _cfg_wr32((sp + 0x18u), r1);
    r1 = (r4) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = (((r4 >> 31u)) >= 32u ? 0u : ((r1) >> (((r4 >> 31u)) & 31u))); }
    if (Z) { r4 = (((r1 << 23u)) >= 32u ? 0u : ((r4) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b1624; }
    r12 = (((r4 << 1u)) >= 32u ? 0u : ((r12) << (((r4 << 1u)) & 31u)));
    r2 = (((r4 << 9u)) >= 32u ? 0u : ((r2) << (((r4 << 9u)) & 31u)));
    r12 = (((r12 >> 24u)) >= 32u ? 0u : ((r12) >> (((r12 >> 24u)) & 31u)));
    r4 = (((r4 >> 31u)) >= 32u ? 0u : ((r4) >> (((r4 >> 31u)) & 31u)));
    r12 = _cfg_rd32((r11 + (r12 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r1 = (r2) | ((r4 << 23u));
    r4 = (r12) | (r1);
L_002b1624:;
    r1 = s[10];
    r2 = (r1) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b1658; }
    r5 = (((r1 << 1u)) >= 32u ? 0u : ((r5) << (((r1 << 1u)) & 31u)));
    r2 = (((r1 << 9u)) >= 32u ? 0u : ((r2) << (((r1 << 9u)) & 31u)));
    r5 = (((r5 >> 24u)) >= 32u ? 0u : ((r5) >> (((r5 >> 24u)) & 31u)));
    r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u)));
    r5 = _cfg_rd32((r11 + (r5 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r1 = (r2) | ((r1 << 23u));
    r1 = (r1) | (r5);
L_002b1658:;
    r12 = s[9];
    _cfg_wr32((sp + 0x28u), r1);
    r1 = (r12) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r1 = (((r12 >> 31u)) >= 32u ? 0u : ((r1) >> (((r12 >> 31u)) & 31u))); }
    if (Z) { r5 = (((r1 << 23u)) >= 32u ? 0u : ((r5) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b1690; }
    r5 = (((r12 << 1u)) >= 32u ? 0u : ((r5) << (((r12 << 1u)) & 31u)));
    r2 = (((r12 << 9u)) >= 32u ? 0u : ((r2) << (((r12 << 9u)) & 31u)));
    r5 = (((r5 >> 24u)) >= 32u ? 0u : ((r5) >> (((r5 >> 24u)) & 31u)));
    r12 = (((r12 >> 31u)) >= 32u ? 0u : ((r12) >> (((r12 >> 31u)) & 31u)));
    r5 = _cfg_rd32((r11 + (r5 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r1 = (r2) | ((r12 << 23u));
    r5 = (r5) | (r1);
L_002b1690:;
    r3 = s[8];
    r2 = (r3) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r1 = (((r3 >> 31u)) >= 32u ? 0u : ((r1) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r12 = (((r1 << 23u)) >= 32u ? 0u : ((r12) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b16c4; }
    r12 = (((r3 << 1u)) >= 32u ? 0u : ((r12) << (((r3 << 1u)) & 31u)));
    r2 = (((r3 << 9u)) >= 32u ? 0u : ((r2) << (((r3 << 9u)) & 31u)));
    r12 = (((r12 >> 24u)) >= 32u ? 0u : ((r12) >> (((r12 >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    r12 = _cfg_rd32((r11 + (r12 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r2 = (r2) | ((r3 << 23u));
    r12 = (r12) | (r2);
L_002b16c4:;
    r7 = s[4];
    lr = _cfg_rd32((r11 + 0x1fcu));
    r2 = (r7) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r1 = (((r7 >> 31u)) >= 32u ? 0u : ((r1) >> (((r7 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b16fc; }
    r3 = (((r7 << 1u)) >= 32u ? 0u : ((r3) << (((r7 << 1u)) & 31u)));
    r2 = (((r7 << 9u)) >= 32u ? 0u : ((r2) << (((r7 << 9u)) & 31u)));
    r3 = (((r3 >> 24u)) >= 32u ? 0u : ((r3) >> (((r3 >> 24u)) & 31u)));
    r7 = (((r7 >> 31u)) >= 32u ? 0u : ((r7) >> (((r7 >> 31u)) & 31u)));
    r3 = _cfg_rd32((r11 + (r3 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r2 = (r2) | ((r7 << 23u));
    r1 = (r3) | (r2);
L_002b16fc:;
    r6 = s[5];
    _cfg_wr32((sp + 0x38u), r1);
    r2 = (r6) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r1 = (((r6 >> 31u)) >= 32u ? 0u : ((r1) >> (((r6 >> 31u)) & 31u))); }
    if (Z) { r6 = (((r1 << 23u)) >= 32u ? 0u : ((r6) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b1734; }
    r7 = (((r6 << 1u)) >= 32u ? 0u : ((r7) << (((r6 << 1u)) & 31u)));
    r3 = (((r6 << 9u)) >= 32u ? 0u : ((r3) << (((r6 << 9u)) & 31u)));
    r7 = (((r7 >> 24u)) >= 32u ? 0u : ((r7) >> (((r7 >> 24u)) & 31u)));
    r6 = (((r6 >> 31u)) >= 32u ? 0u : ((r6) >> (((r6 >> 31u)) & 31u)));
    r7 = _cfg_rd32((r11 + (r7 << 2u)));
    r3 = (((r3 >> 16u)) >= 32u ? 0u : ((r3) >> (((r3 >> 16u)) & 31u)));
    r2 = (r3) | ((r6 << 23u));
    r6 = (r7) | (r2);
L_002b1734:;
    r2 = s[2];
    r3 = (r2) & ~(0x80000000u); _cfg_logic_f(r3, N, Z);
    if (Z) { r1 = (((r2 >> 31u)) >= 32u ? 0u : ((r1) >> (((r2 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b1768; }
    r7 = (((r2 << 1u)) >= 32u ? 0u : ((r7) << (((r2 << 1u)) & 31u)));
    r3 = (((r2 << 9u)) >= 32u ? 0u : ((r3) << (((r2 << 9u)) & 31u)));
    r7 = (((r7 >> 24u)) >= 32u ? 0u : ((r7) >> (((r7 >> 24u)) & 31u)));
    r2 = (((r2 >> 31u)) >= 32u ? 0u : ((r2) >> (((r2 >> 31u)) & 31u)));
    r7 = _cfg_rd32((r11 + (r7 << 2u)));
    r3 = (((r3 >> 16u)) >= 32u ? 0u : ((r3) >> (((r3 >> 16u)) & 31u)));
    r2 = (r3) | ((r2 << 23u));
    r1 = (r7) | (r2);
L_002b1768:;
    _cfg_wr32((sp + 0x2cu), r1);
    r1 = s[3];
    r2 = (r1) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u))); }
    if (Z) { r7 = (((r1 << 23u)) >= 32u ? 0u : ((r7) << (((r1 << 23u)) & 31u))); }
    if (Z) { goto L_002b17a0; }
    r3 = (((r1 << 1u)) >= 32u ? 0u : ((r3) << (((r1 << 1u)) & 31u)));
    r2 = (((r1 << 9u)) >= 32u ? 0u : ((r2) << (((r1 << 9u)) & 31u)));
    r3 = (((r3 >> 24u)) >= 32u ? 0u : ((r3) >> (((r3 >> 24u)) & 31u)));
    r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u)));
    r3 = _cfg_rd32((r11 + (r3 << 2u)));
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    r1 = (r2) | ((r1 << 23u));
    r7 = (r3) | (r1);
L_002b17a0:;
    r1 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd32((sp + 0x38u));
    lr = (((lr << 8u)) >= 32u ? 0u : ((lr) << (((lr << 8u)) & 31u)));
    r3 = (r1) | ((r4 << 24u));
    r1 = (((r12 << 16u)) >= 32u ? 0u : ((r1) << (((r12 << 16u)) & 31u)));
    lr = (lr) | ((r12 >> 16u));
    r12 = (r2) | ((r6 << 24u));
    _cfg_wr32((sp + 0x3cu), r1);
    r2 = (((r6 >> 8u)) >= 32u ? 0u : ((r2) >> (((r6 >> 8u)) & 31u)));
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = (r1) | ((r4 >> 8u));
    r3 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x34u), r1);
    _cfg_wr32((sp + 0x30u), lr);
    _cfg_wr32((sp + 0x10u), r12);
    _cfg_wr32((sp + 0x14u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, lr);
    }
    r3 = _cfg_rd32(r0);
    r12 = (r3) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r3 << 23u)) >= 32u ? 0u : ((r1) << (((r3 << 23u)) & 31u))); }
    if (Z) { goto L_002b1818; }
    lr = (((r3 << 1u)) >= 32u ? 0u : ((lr) << (((r3 << 1u)) & 31u)));
    r12 = (((r3 << 9u)) >= 32u ? 0u : ((r12) << (((r3 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r3 = (r12) | ((r3 << 23u));
    r1 = (lr) | (r3);
L_002b1818:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = r1;
    r12 = (r3) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r12 = (((r3 << 23u)) >= 32u ? 0u : ((r12) << (((r3 << 23u)) & 31u))); }
    if (Z) { goto L_002b1850; }
    lr = (((r3 << 1u)) >= 32u ? 0u : ((lr) << (((r3 << 1u)) & 31u)));
    r12 = (((r3 << 9u)) >= 32u ? 0u : ((r12) << (((r3 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r3 = (r12) | ((r3 << 23u));
    r12 = (lr) | (r3);
L_002b1850:;
    r3 = _cfg_rd32((r0 + 0x8u));
    lr = (r3) & ~(0x80000000u); _cfg_logic_f(lr, N, Z);
    if (Z) { r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r3 = (((r3 << 23u)) >= 32u ? 0u : ((r3) << (((r3 << 23u)) & 31u))); }
    if (Z) { goto L_002b1884; }
    r1 = (((r3 << 1u)) >= 32u ? 0u : ((r1) << (((r3 << 1u)) & 31u)));
    lr = (((r3 << 9u)) >= 32u ? 0u : ((lr) << (((r3 << 9u)) & 31u)));
    r1 = (((r1 >> 24u)) >= 32u ? 0u : ((r1) >> (((r1 >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    r1 = _cfg_rd32((r11 + (r1 << 2u)));
    lr = (((lr >> 16u)) >= 32u ? 0u : ((lr) >> (((lr >> 16u)) & 31u)));
    r3 = (lr) | ((r3 << 23u));
    r3 = (r3) | (r1);
L_002b1884:;
    r0 = _cfg_rd32((r0 + 0xcu));
    lr = (r0) & ~(0x80000000u); _cfg_logic_f(lr, N, Z);
    if (Z) { lr = (((r0 >> 31u)) >= 32u ? 0u : ((lr) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { lr = (((lr << 23u)) >= 32u ? 0u : ((lr) << (((lr << 23u)) & 31u))); }
    if (Z) { goto L_002b18b8; }
    r1 = (((r0 << 1u)) >= 32u ? 0u : ((r1) << (((r0 << 1u)) & 31u)));
    lr = (((r0 << 9u)) >= 32u ? 0u : ((lr) << (((r0 << 9u)) & 31u)));
    r1 = (((r1 >> 24u)) >= 32u ? 0u : ((r1) >> (((r1 >> 24u)) & 31u)));
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    r1 = _cfg_rd32((r11 + (r1 << 2u)));
    lr = (((lr >> 16u)) >= 32u ? 0u : ((lr) >> (((lr >> 16u)) & 31u)));
    lr = (lr) | ((r0 << 23u));
    lr = (lr) | (r1);
L_002b18b8:;
    r1 = (sp) + (0x1cu);
    r0 = (((lr << 8u)) >= 32u ? 0u : ((r0) << (((lr << 8u)) & 31u)));
    lr = (((r3 << 16u)) >= 32u ? 0u : ((lr) << (((r3 << 16u)) & 31u)));
    r3 = (r0) | ((r3 >> 16u));
    r0 = (r2) | ((r12 << 24u));
    r12 = (lr) | ((r12 >> 8u));
    _cfg_wr32((sp + 0x24u), r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (sp) + (0x10u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a9414(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r12 = _cfg_rd32((sp + 0x38u));
    r1 = (((r7 >> 8u)) >= 32u ? 0u : ((r1) >> (((r7 >> 8u)) & 31u)));
    r3 = (r0) | ((r5 << 24u));
    r0 = _cfg_rd32((sp + 0x3cu));
    r12 = (r12) | ((r7 << 24u));
    _cfg_wr32((sp + 0x18u), r1);
    r0 = (r0) | ((r5 >> 8u));
    _cfg_wr32((sp + 0x3cu), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x10u), r12);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r3 = _cfg_rd32(r8);
    r12 = (r3) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r0 = (((r3 >> 31u)) >= 32u ? 0u : ((r0) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1954; }
    lr = (((r3 << 1u)) >= 32u ? 0u : ((lr) << (((r3 << 1u)) & 31u)));
    r12 = (((r3 << 9u)) >= 32u ? 0u : ((r12) << (((r3 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r3 = (r12) | ((r3 << 23u));
    r0 = (lr) | (r3);
L_002b1954:;
    r3 = _cfg_rd32((r8 + 0x4u));
    r1 = r0;
    r12 = (r3) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u))); }
    if (Z) { r3 = (((r3 << 23u)) >= 32u ? 0u : ((r3) << (((r3 << 23u)) & 31u))); }
    if (Z) { goto L_002b198c; }
    lr = (((r3 << 1u)) >= 32u ? 0u : ((lr) << (((r3 << 1u)) & 31u)));
    r12 = (((r3 << 9u)) >= 32u ? 0u : ((r12) << (((r3 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r3 = (((r3 >> 31u)) >= 32u ? 0u : ((r3) >> (((r3 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r3 = (r12) | ((r3 << 23u));
    r3 = (r3) | (lr);
L_002b198c:;
    r0 = _cfg_rd32((r8 + 0x8u));
    r12 = (r0) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r12 = (((r0 >> 31u)) >= 32u ? 0u : ((r12) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r12 = (((r12 << 23u)) >= 32u ? 0u : ((r12) << (((r12 << 23u)) & 31u))); }
    if (Z) { goto L_002b19c0; }
    lr = (((r0 << 1u)) >= 32u ? 0u : ((lr) << (((r0 << 1u)) & 31u)));
    r12 = (((r0 << 9u)) >= 32u ? 0u : ((r12) << (((r0 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r12 = (r12) | ((r0 << 23u));
    r12 = (r12) | (lr);
L_002b19c0:;
    r0 = r12;
    r12 = _cfg_rd32((r8 + 0xcu));
    r8 = (r12) & ~(0x80000000u); _cfg_logic_f(r8, N, Z);
    if (Z) { r12 = (((r12 >> 31u)) >= 32u ? 0u : ((r12) >> (((r12 >> 31u)) & 31u))); }
    if (Z) { r12 = (((r12 << 23u)) >= 32u ? 0u : ((r12) << (((r12 << 23u)) & 31u))); }
    if (Z) { goto L_002b19f8; }
    lr = (((r12 << 1u)) >= 32u ? 0u : ((lr) << (((r12 << 1u)) & 31u)));
    r8 = (((r12 << 9u)) >= 32u ? 0u : ((r8) << (((r12 << 9u)) & 31u)));
    lr = (((lr >> 24u)) >= 32u ? 0u : ((lr) >> (((lr >> 24u)) & 31u)));
    r12 = (((r12 >> 31u)) >= 32u ? 0u : ((r12) >> (((r12 >> 31u)) & 31u)));
    lr = _cfg_rd32((r11 + (lr << 2u)));
    r8 = (((r8 >> 16u)) >= 32u ? 0u : ((r8) >> (((r8 >> 16u)) & 31u)));
    r12 = (r8) | ((r12 << 23u));
    r12 = (r12) | (lr);
L_002b19f8:;
    r8 = (((r0 << 16u)) >= 32u ? 0u : ((r8) << (((r0 << 16u)) & 31u)));
    r12 = (((r12 << 8u)) >= 32u ? 0u : ((r12) << (((r12 << 8u)) & 31u)));
    r8 = (r8) | ((r3 >> 8u));
    r12 = (r12) | ((r0 >> 16u));
    r3 = (r1) | ((r3 << 24u));
    lr = (sp) + (0x1cu);
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_002a9414(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) | ((r4 << 24u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = (r2) | ((r6 << 24u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32(r9);
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r3 = (((r0 << 23u)) >= 32u ? 0u : ((r3) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1a84; }
    r1 = (((r0 << 1u)) >= 32u ? 0u : ((r1) << (((r0 << 1u)) & 31u)));
    r3 = (((r0 << 9u)) >= 32u ? 0u : ((r3) << (((r0 << 9u)) & 31u)));
    r1 = (((r1 >> 24u)) >= 32u ? 0u : ((r1) >> (((r1 >> 24u)) & 31u)));
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u)));
    r1 = _cfg_rd32((r11 + (r1 << 2u)));
    r0 = (((r3 >> 16u)) >= 32u ? 0u : ((r0) >> (((r3 >> 16u)) & 31u)));
    r0 = (r0) | ((r2 << 23u));
    r3 = (r1) | (r0);
L_002b1a84:;
    r0 = _cfg_rd32((r9 + 0x4u));
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r2 = (((r0 << 23u)) >= 32u ? 0u : ((r2) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1ab8; }
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r1 = (((r0 << 9u)) >= 32u ? 0u : ((r1) << (((r0 << 9u)) & 31u)));
    r2 = (((r2 >> 24u)) >= 32u ? 0u : ((r2) >> (((r2 >> 24u)) & 31u)));
    r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u)));
    r2 = _cfg_rd32((r11 + (r2 << 2u)));
    r1 = (((r1 >> 16u)) >= 32u ? 0u : ((r1) >> (((r1 >> 16u)) & 31u)));
    r0 = (r1) | ((r0 << 23u));
    r2 = (r2) | (r0);
L_002b1ab8:;
    r1 = _cfg_rd32((r9 + 0x8u));
    r0 = (r1) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (((r1 >> 31u)) >= 32u ? 0u : ((r0) >> (((r1 >> 31u)) & 31u))); }
    if (Z) { r12 = (((r0 << 23u)) >= 32u ? 0u : ((r12) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1aec; }
    r4 = (((r1 << 1u)) >= 32u ? 0u : ((r4) << (((r1 << 1u)) & 31u)));
    r12 = (((r1 << 9u)) >= 32u ? 0u : ((r12) << (((r1 << 9u)) & 31u)));
    r4 = (((r4 >> 24u)) >= 32u ? 0u : ((r4) >> (((r4 >> 24u)) & 31u)));
    r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u)));
    r4 = _cfg_rd32((r11 + (r4 << 2u)));
    r12 = (((r12 >> 16u)) >= 32u ? 0u : ((r12) >> (((r12 >> 16u)) & 31u)));
    r0 = (r12) | ((r1 << 23u));
    r12 = (r4) | (r0);
L_002b1aec:;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = (r1) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = (((r1 >> 31u)) >= 32u ? 0u : ((r0) >> (((r1 >> 31u)) & 31u))); }
    if (Z) { r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1b20; }
    r6 = (((r1 << 1u)) >= 32u ? 0u : ((r6) << (((r1 << 1u)) & 31u)));
    r4 = (((r1 << 9u)) >= 32u ? 0u : ((r4) << (((r1 << 9u)) & 31u)));
    r6 = (((r6 >> 24u)) >= 32u ? 0u : ((r6) >> (((r6 >> 24u)) & 31u)));
    r1 = (((r1 >> 31u)) >= 32u ? 0u : ((r1) >> (((r1 >> 31u)) & 31u)));
    r6 = _cfg_rd32((r11 + (r6 << 2u)));
    r4 = (((r4 >> 16u)) >= 32u ? 0u : ((r4) >> (((r4 >> 16u)) & 31u)));
    r0 = (r4) | ((r1 << 23u));
    r0 = (r0) | (r6);
L_002b1b20:;
    r1 = (((r12 << 16u)) >= 32u ? 0u : ((r1) << (((r12 << 16u)) & 31u)));
    r1 = (r1) | ((r2 >> 8u));
    r0 = (((r0 << 8u)) >= 32u ? 0u : ((r0) << (((r0 << 8u)) & 31u)));
    r0 = (r0) | ((r12 >> 16u));
    r2 = (r3) | ((r2 << 24u));
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x1cu), r2);
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a9414(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = (r0) | ((r5 << 24u));
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = (sp) + (0xcu);
    r2 = (r0) | ((r7 << 24u));
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32(r10);
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r3 = (((r0 << 23u)) >= 32u ? 0u : ((r3) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1bb4; }
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r1 = (((r0 << 9u)) >= 32u ? 0u : ((r1) << (((r0 << 9u)) & 31u)));
    r3 = (((r2 >> 24u)) >= 32u ? 0u : ((r3) >> (((r2 >> 24u)) & 31u)));
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u)));
    r3 = _cfg_rd32((r11 + (r3 << 2u)));
    r0 = (((r1 >> 16u)) >= 32u ? 0u : ((r0) >> (((r1 >> 16u)) & 31u)));
    r0 = (r0) | ((r2 << 23u));
    r3 = (r3) | (r0);
L_002b1bb4:;
    r0 = _cfg_rd32((r10 + 0x4u));
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r1 = (((r0 << 23u)) >= 32u ? 0u : ((r1) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1be8; }
    r1 = (((r0 << 1u)) >= 32u ? 0u : ((r1) << (((r0 << 1u)) & 31u)));
    r2 = (((r0 << 9u)) >= 32u ? 0u : ((r2) << (((r0 << 9u)) & 31u)));
    r12 = (((r1 >> 24u)) >= 32u ? 0u : ((r12) >> (((r1 >> 24u)) & 31u)));
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u)));
    r12 = _cfg_rd32((r11 + (r12 << 2u)));
    r0 = (((r2 >> 16u)) >= 32u ? 0u : ((r0) >> (((r2 >> 16u)) & 31u)));
    r0 = (r0) | ((r1 << 23u));
    r1 = (r12) | (r0);
L_002b1be8:;
    r0 = _cfg_rd32((r10 + 0x8u));
    r2 = (r0) & ~(0x80000000u); _cfg_logic_f(r2, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r2 = (((r0 << 23u)) >= 32u ? 0u : ((r2) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1c1c; }
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r12 = (((r0 << 9u)) >= 32u ? 0u : ((r12) << (((r0 << 9u)) & 31u)));
    r4 = (((r2 >> 24u)) >= 32u ? 0u : ((r4) >> (((r2 >> 24u)) & 31u)));
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u)));
    r4 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = (((r12 >> 16u)) >= 32u ? 0u : ((r0) >> (((r12 >> 16u)) & 31u)));
    r0 = (r0) | ((r2 << 23u));
    r2 = (r4) | (r0);
L_002b1c1c:;
    r0 = _cfg_rd32((r10 + 0xcu));
    r12 = (r0) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (Z) { r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u))); }
    if (Z) { goto L_002b1c50; }
    r12 = (((r0 << 1u)) >= 32u ? 0u : ((r12) << (((r0 << 1u)) & 31u)));
    r4 = (((r0 << 9u)) >= 32u ? 0u : ((r4) << (((r0 << 9u)) & 31u)));
    r5 = (((r12 >> 24u)) >= 32u ? 0u : ((r5) >> (((r12 >> 24u)) & 31u)));
    r12 = (((r0 >> 31u)) >= 32u ? 0u : ((r12) >> (((r0 >> 31u)) & 31u)));
    r5 = _cfg_rd32((r11 + (r5 << 2u)));
    r0 = (((r4 >> 16u)) >= 32u ? 0u : ((r0) >> (((r4 >> 16u)) & 31u)));
    r0 = (r0) | ((r12 << 23u));
    r0 = (r0) | (r5);
L_002b1c50:;
    r3 = (r3) | ((r1 << 24u));
    r12 = (((r0 << 8u)) >= 32u ? 0u : ((r12) << (((r0 << 8u)) & 31u)));
    r0 = (((r2 << 16u)) >= 32u ? 0u : ((r0) << (((r2 << 16u)) & 31u)));
    r0 = (r0) | ((r1 >> 8u));
    r4 = (sp) + (0x20u);
    r2 = (r12) | ((r2 >> 16u));
    _cfg_wr32((sp + 0x1cu), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a9414(r0, r1, r2, r3);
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
    return r0;
}

// DECOMP_FUNC(0x00344830, 1788)
// Capstone ARM: 446 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00344830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344830");
extern "C" u32 __h18_lift_00344830(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r1;
    r8 = 0x4342c8u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd16s((r1 + 0x4au));
    r5 = (r0) + (0x400u);
    r5 = (r5) + (0x168u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_003448b8; }
    r0 = _cfg_rd32((r0 + 0x760u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C) { goto L_003448ac; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r8);
    r2 = 0x1u;
    r0 = __h18_call_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003448ac; }
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { goto L_003448ac; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_00256b04(r0, r1, r2, r3);
L_003448ac:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    r0 = __h18_call_00256ad8(r0, r1, r2, r3);
L_003448b8:;
    r0 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00344f1c; case 1u: goto L_00344f1c; case 2u: goto L_00344f1c; case 3u: goto L_00344f1c; case 4u: goto L_00344f1c; case 5u: goto L_00344f1c; case 6u: goto L_00344f1c; case 7u: goto L_00344f1c; case 8u: goto L_00344f1c; case 9u: goto L_00344930; case 10u: goto L_003449b4; case 11u: goto L_003449e0; case 12u: goto L_00344a58; case 13u: goto L_00344a58; case 14u: goto L_00344adc; case 15u: goto L_00344adc; case 16u: goto L_00344bf8; case 17u: goto L_00344c28; case 18u: goto L_00344c5c; case 19u: goto L_00344f1c; case 20u: goto L_00344f1c; case 21u: goto L_00344c8c; case 22u: goto L_00344d20; case 23u: goto L_00344d50; case 24u: goto L_00344dd0; case 25u: goto L_00344e54; default: break; } }
    goto L_00344f1c;
L_00344930:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r0 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_00344f1c; }
    r0 = _cfg_rd32(r8);
    s[1] = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd8((r1 + 0x3cu));
    r2 = _cfg_rd32((r0 + 0x570u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    r1 = 0x434310u;
    s[0] = r2;
    r2 = _cfg_rd16s((r4 + 0x48u));
    s[2] = _cfg_rd32(r1);
    if (Z) { r1 = 0x434314u; }
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    if (Z) { s[2] = _cfg_rd32(r1); }
    r1 = _cfg_rd16s((r4 + 0x24u));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[0] = r1;
    r1 = _cfg_rd32((r4 + 0x28u));
    sp = (sp) + (0x10u);
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[4] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1])); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0023cd20(r0, r1, r2, r3);
L_003449b4:;
    r0 = _cfg_rd16s((r4 + 0x24u));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    s[0] = r0;
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
    r3 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0023cccc(r0, r1, r2, r3);
L_003449e0:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_00344f1c; }
    r0 = _cfg_rd32(r8);
    s[0] = 0x3f800000u;
    r1 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r1) & (0x22000u), N, Z);
    if (Z) { goto L_00344a24; }
    r1 = (r0) + (0x400u);
    s[2] = 0x0u;
    s[1] = _cfg_rd32((r1 + 0x1c4u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = 0xbf800000u; }
L_00344a24:;
    r1 = _cfg_rd16s((r4 + 0x24u));
    r2 = (r0) + (0x400u);
    s[1] = r1;
    s[2] = _cfg_rd32((r2 + 0x2c8u));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    sp = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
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
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    return __h18_call_003d86c0(r0, r1, r2, r3);
L_00344a58:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344a94; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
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
    return __h18_call_003d75e0(r0, r1, r2, r3);
L_00344a94:;
    r0 = _cfg_rd32(r8);
    s[1] = r5;
    s[2] = r6;
    r1 = (r0) + (0x580u);
    s[3] = r7;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[0] = r1;
    r1 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = r2;
    r2 = _cfg_rd16s((r4 + 0x48u));
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = r3;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    return __h18_call_003d75e0(r0, r1, r2, r3);
L_00344adc:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    s[17] = s[0];
    s[16] = s[2];
    s[18] = s[1];
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00344b3c; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r0 + 0x580u));
    r0 = _cfg_rd32((r0 + 0x588u));
    s[17] = r1;
    s[16] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_00344b58; }
L_00344b3c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd8((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00344b58; }
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x588u));
    s[16] = r0;
L_00344b58:;
    s[0] = s[17];
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r8);
    s[2] = s[16];
    r0 = __h18_call_003d8a60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), s[16]);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r3 = sp;
    r2 = r0;
    r1 = 0x0u;
    r0 = r3;
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    s[2] = _cfg_rd32(sp);
    s[3] = 0x43480000u;
    s[1] = 0x3bda740eu;
    s[0] = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[3], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    r0 = s[3];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    r0 = _cfg_rd32(r8);
    if (!Z && (N == V)) { s[3] = 0x3f800000u; }
    r1 = (r0) + (0x400u);
    _cfg_wr32((r1 + 0x2c8u), s[3]);
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    sp = (sp) + (0x10u);
    s[2] = s[0];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[1] = s[0];
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_003d7418(r0, r1, r2, r3);
L_00344bf8:;
    r0 = _cfg_rd16s((r4 + 0x24u));
    r1 = 0x4398e8u;
    r2 = _cfg_rd16s((r4 + 0x48u));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r4 + 0x28u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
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
    return __h18_call_003d7470(r0, r1, r2, r3);
L_00344c28:;
    r0 = _cfg_rd16s((r4 + 0x24u));
    r1 = 0x4398e8u;
    r3 = _cfg_rd16s((r4 + 0x26u));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r4 + 0x28u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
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
    return __h18_call_003d7338(r0, r1, r2, r3);
L_00344c5c:;
    r0 = _cfg_rd16s((r4 + 0x24u));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    s[0] = r0;
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
    s[1] = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = s[1];
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_003d6da8(r0, r1, r2, r3);
L_00344c8c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    s[1] = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32(r8);
    s[3] = 0xbc23d70au;
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r0 + 0x570u));
    s[0] = r1;
    r1 = _cfg_rd16s((r4 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[0] = r1;
    r1 = 0x434310u;
    s[2] = _cfg_rd32(r1);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32((r4 + 0x28u));
    s[5] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    sp = (sp) + (0x10u);
    s[0] = _cfg_u32(-(_cfg_f32(s[4]) * _cfg_f32(s[3])));
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1])); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_003d63ec(r0, r1, r2, r3);
L_00344d20:;
    r0 = _cfg_rd16s((r4 + 0x24u));
    s[1] = 0x3c23d70au;
    r2 = _cfg_rd16s((r4 + 0x48u));
    s[0] = r0;
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return __h18_call_003d6438(r0, r1, r2, r3);
L_00344d50:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_00344f1c; }
    r0 = _cfg_rd32(r8);
    s[0] = 0x3f800000u;
    r1 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r1) & (0x22000u), N, Z);
    if (Z) { goto L_00344d94; }
    r1 = (r0) + (0x400u);
    s[2] = 0x0u;
    s[1] = _cfg_rd32((r1 + 0x1c4u));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = 0xbf800000u; }
L_00344d94:;
    r1 = _cfg_rd16s((r4 + 0x24u));
    s[3] = 0x3c23d70au;
    r2 = (r0) + (0x400u);
    s[1] = r1;
    s[2] = _cfg_rd32((r2 + 0x2c8u));
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    sp = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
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
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    return __h18_call_003d6478(r0, r1, r2, r3);
L_00344dd0:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344e0c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r8);
    sp = (sp) + (0x10u);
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
    return __h18_call_003d6138(r0, r1, r2, r3);
L_00344e0c:;
    r0 = _cfg_rd32(r8);
    s[1] = r5;
    s[2] = r6;
    r1 = (r0) + (0x580u);
    s[3] = r7;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[0] = r1;
    r1 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = r2;
    r2 = _cfg_rd16s((r4 + 0x48u));
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = r3;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    return __h18_call_003d6138(r0, r1, r2, r3);
L_00344e54:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00344f1c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    s[16] = s[0];
    s[17] = s[2];
    s[18] = s[1];
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00344ea4; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r0 + 0x580u));
    r0 = _cfg_rd32((r0 + 0x588u));
    s[16] = r1;
    s[17] = r0;
L_00344ea4:;
    r2 = _cfg_rd16s((r4 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32(r8);
    s[0] = s[16];
    s[2] = s[17];
    r0 = __h18_call_003d6708(r0, r1, r2, r3);
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[18]);
    _cfg_wr32((sp + 0x8u), s[17]);
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r3 = sp;
    r2 = r0;
    r1 = 0x0u;
    r0 = r3;
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    s[1] = _cfg_rd32(sp);
    s[2] = 0x43480000u;
    s[0] = 0x3bda740eu;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    r0 = _cfg_rd32(r8);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    r0 = (r0) + (0x400u);
    _cfg_wr32((r0 + 0x2c8u), s[0]);
L_00344f1c:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x001893fc, 1832)
// Capstone ARM: 454 instructions through unconditional pop; 16 trailing data bytes.
extern "C" __attribute__((naked)) void camp_func_001893fc() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d5ff0, 0xe24ddd4a, 0xe28d9b03, 0xe3a0a000\n"
        ".word 0xe59f1700, 0xe59f5700, 0xe289900c, 0xe5917000\n"
        ".word 0xe0874180, 0xe2846a01, 0xe5961390, 0xe1a02881\n"
        ".word 0xe1a00f21, 0xe3500001, 0xe1a028a2, 0x0a000002\n"
        ".word 0xe3500003, 0x0a000009, 0xea00000b, 0xe1a00002\n"
        ".word 0xeb049cf4, 0xe1a01000, 0xe1a02005, 0xe1a00009\n"
        ".word 0xeb04cebd, 0xe320f000, 0xe320f000, 0xea000002\n"
        ".word 0xe1a01009, 0xe1a00002, 0xeb045165, 0xe28d0a01\n"
        ".word 0xe28d8004, 0xe5809258, 0xe5960394, 0xe5961390\n"
        ".word 0xe1a02001, 0xe1a00f00, 0xe1801121, 0xe1a00102\n"
        ".word 0xe1a01f21, 0xe3510001, 0xe1a008a0, 0x0a000005\n"
        ".word 0xe3510003, 0x01a01008, 0x0b045155, 0xe320f000\n"
        ".word 0xe320f000, 0xea000005, 0xe320f000, 0xeb049cd5\n"
        ".word 0xe1a01000, 0xe1a02005, 0xe1a00008, 0xeb04ce9e\n"
        ".word 0xe5960394, 0xe5961390, 0xe1a02008, 0xe1a00780\n"
        ".word 0xe18018a1, 0xe28d0a01, 0xe1a058a1, 0xe28d1a01\n"
        ".word 0xe5808268, 0xe5970000, 0xe5911258, 0xeb08fd82\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000012, 0xe5961390\n"
        ".word 0xe2843a01, 0xe5970000, 0xe2833e39, 0xe1a02101\n"
        ".word 0xe1a01881, 0xe1a028a2, 0xe1a018a1, 0xeb08ffe8\n"
        ".word 0xe3500000, 0x13a0a001, 0x1a000006, 0xe5961394\n"
        ".word 0xe3e02802, 0xe0022105, 0xe3c11b7f, 0xe3c11fff\n"
        ".word 0xe1811002, 0xe5861394, 0xe5960390, 0xe3a04001\n"
        ".word 0xe1540f20, 0x1a000005, 0xe28d0b03, 0xe1d005b2\n"
        ".word 0xeb044a83, 0xe320f000, 0xe320f000, 0xeb044a36\n"
        ".word 0xe5960394, 0xe5961390, 0xe1a00f00, 0xe1800121\n"
        ".word 0xe1540f20, 0x1a000004, 0xe1dd04ba, 0xeb044a78\n"
        ".word 0xe320f000, 0xe320f000, 0xeb044a2b, 0xe320f000\n"
        ".word 0xeb044bb6, 0xe1a04000, 0xe2860e39, 0xe8900003\n"
        ".word 0xe1a01781, 0xe18108a0, 0xe1a008a0, 0xeb0455ca\n"
        ".word 0xe3500000, 0xe5960394, 0xe5961390, 0x03a0b001\n"
        ".word 0x13a0b000, 0xe1a00780, 0xe18008a1, 0xe3a02000\n"
        ".word 0xe1a018a0, 0xe1a00004, 0xeb044b97, 0xe35a0000\n"
        ".word 0xe320f000, 0x0a0000f9, 0xe5960394, 0xe5961390\n"
        ".word 0xe28d8b01, 0xe2888f82, 0xe1a00780, 0xe18008a1\n"
        ".word 0xe3a03000, 0xe1a018a0, 0xe28d0c06, 0xe1c014be\n"
        ".word 0xe28d0a01, 0xe58d8000, 0xe597c000, 0xe5b01258\n"
        ".word 0xe5902010, 0xe1a0000c, 0xeb044c5b, 0xe28d0c06\n"
        ".word 0xe1d004be, 0xeb049c6f, 0xe28d1b01, 0xe2811f95\n"
        ".word 0xe1a04000, 0xec910a08, 0xe284104c, 0xe28d0b01\n"
        ".word 0xe2800f9d, 0xe284306c, 0xe3a02c05, 0xec810a08\n"
        ".word 0xe288108c, 0xec900a08, 0xe284008c, 0xec830a08\n"
        ".word 0xeb04ce2d, 0xe28d2a01, 0xe3a00000, 0xe5820214\n"
        ".word 0xe5820218, 0xe582021c, 0xe5820220, 0xe5820224\n"
        ".word 0xe5820228, 0xe582022c, 0xe5820230, 0xe5820234\n"
        ".word 0xe5820238, 0xe582023c, 0xe5820240, 0xe5820244\n"
        ".word 0xe5820248, 0xe2871a09, 0xe582024c, 0xe2810020\n"
        ".word 0xe2828f8e, 0xec900a08, 0xe2820e21, 0xec800a08\n"
        ".word 0xe5913044, 0xe591c040, 0xe1c104d8, 0xe5823234\n"
        ".word 0xe582c230, 0xe8880003, 0xe1a00005, 0xeb04bf11\n"
        ".word 0xe1a09000, 0xe3a05000, 0xe0898085, 0xe1d803bc\n"
        ".word 0xe3500000, 0x0a000010, 0xeb045536, 0xe5d00003\n"
        ".word 0xe3100020, 0x0a00000c, 0xe28d0a01, 0xe1d823bc\n"
        ".word 0xe3a01020, 0xe2800e21, 0xeb044e49, 0xe3500000\n"
        ".word 0xe320f000, 0x1a000004, 0xe28d0a01, 0xe1d813bc\n"
        ".word 0xe2800e21, 0xe0800085, 0xe1c013b0, 0xe2855001\n"
        ".word 0xe3550008, 0xbaffffe7, 0xe2866e39, 0xe8960003\n"
        ".word 0xe1a01781, 0xe18108a0, 0xe1a008a0, 0xeb04bef1\n"
        ".word 0xe5d00002, 0xe3500033, 0x128d8a01, 0x13a05000\n"
        ".word 0x12888e21, 0x0a00000d, 0xe0846085, 0xe1d603b4\n"
        ".word 0xeb045514, 0xe5d00003, 0xe3100020, 0x0a000036\n"
        ".word 0xe1d623b4, 0xe3a01020, 0xe1a00008, 0xeb044e28\n"
        ".word 0xe3500000, 0xe320f000, 0x1a00002d, 0xea000029\n"
        ".word 0xe28d9a01, 0xe2899e21, 0xe59f3320, 0xe3a02002\n"
        ".word 0xe3a01020, 0xe1a00009, 0xfb04b9bf, 0xe1a00004\n"
        ".word 0xe320f000, 0xeb044cdf, 0xe1a05000, 0xe3a06000\n"
        ".word 0xe0898086, 0xe1d820b0, 0xe3520000, 0x0a000011\n"
        ".word 0xe3a01008, 0xe2840034, 0xeb044e11, 0xe3500000\n"
        ".word 0xe320f000, 0x1a00000b, 0xe3550000, 0xe3a00000\n"
        ".word 0xda000006, 0xe0841080, 0xe1d113b4, 0xe3510000\n"
        ".word 0x0a000008, 0xe2800001, 0xe1550000, 0xcafffff8\n"
        ".word 0xe1500005, 0x0a000053, 0xe2866001, 0xe3560020\n"
        ".word 0xbaffffe6, 0xea00004f, 0xe1d810b0, 0xe0842080\n"
        ".word 0xe1c213b4, 0xeafffff5, 0xe1d603b4, 0xe0881085\n"
        ".word 0xe1c103b0, 0xe3a00000, 0xe1c603b4, 0xe2855001\n"
        ".word 0xe3550008, 0xbaffffbf, 0xe59f3260, 0xe3a02002\n"
        ".word 0xe3a01008, 0xe2840034, 0xfb04b98f, 0xe59f324c\n"
        ".word 0xe3a02002, 0xe3a01020, 0xe1a00008, 0xfb04b98a\n"
        ".word 0xe1a00004, 0xe320f000, 0xeb044caa, 0xe2509000\n"
        ".word 0xe3a05000, 0xc1a06008, 0xda000032, 0xe0848085\n"
        ".word 0xe1d803b4, 0xe3500000, 0x1a00002b, 0xe28d0c12\n"
        ".word 0xe1d001b0, 0xe3500000, 0x0a000027, 0xe3550004\n"
        ".word 0xa3a00000, 0xba00001b, 0xe0861080, 0xe1d120b0\n"
        ".word 0xe3520000, 0x0a000005, 0xe1d110b2, 0xe3510000\n"
        ".word 0x0a000012, 0xe2800002, 0xe3500020, 0xbafffff5\n"
        ".word 0xe2400001, 0xe6ff0070, 0xeb04dc9c, 0xe0860080\n"
        ".word 0xe3a01000, 0xe1d020b0, 0xe59f31b0, 0xe1c823b4\n"
        ".word 0xe1c010b0, 0xe3a02002, 0xe3a01020, 0xe1a00006\n"
        ".word 0xfb04b961, 0xe320f000, 0xe320f000, 0xea00000a\n"
        ".word 0xe2800001, 0xeaffffed, 0xe28d1c12, 0xe1c803b4\n"
        ".word 0xe3a02000, 0xe1c121b0, 0xe59f3170, 0xe3a02002\n"
        ".word 0xe3a01020, 0xe1a00006, 0xfb04b953, 0xe2855001\n"
        ".word 0xe1550009, 0xbaffffcc, 0xe1a00004, 0xeb044be0\n"
        ".word 0xe5970000, 0xe1a01004, 0xeb044a61, 0xe1a01000\n"
        ".word 0xe2870b25, 0xe2800058, 0xe2877b25, 0xe5801000\n"
        ".word 0xe5d40048, 0xe287705c, 0xe5870000, 0xea000030\n"
        ".word 0xe59f011c, 0xe19000b7, 0xeb049b86, 0xe2871901\n"
        ".word 0xe2811d9b, 0xe1a04000, 0xe891136e, 0xe284e04c\n"
        ".word 0xe2870b19, 0xe88e136e, 0xe2871b19, 0xe2875a06\n"
        ".word 0xe2811fb9, 0xe2855e6f, 0xe59032e0, 0xe59002fc\n"
        ".word 0xe8911006, 0xe2849070, 0xe8950160, 0xe5840088\n"
        ".word 0xe584306c, 0xe8891006, 0xe284307c, 0xe3a02c05\n"
        ".word 0xe2871c67, 0xe284008c, 0xe8830160, 0xeb04cd3a\n"
        ".word 0xe1a00004, 0xe320f000, 0xeb044c46, 0xe1a02080\n"
        ".word 0xe2871b19, 0xe2811faa, 0xe2840034, 0xeb04cd32\n"
        ".word 0xe1a00004, 0xe320f000, 0xeb044bad, 0xe5970000\n"
        ".word 0xe1a01004, 0xeb044a2e, 0xe2871b25, 0xe2811058\n"
        ".word 0xe2877b25, 0xe5810000, 0xe5d40048, 0xe287705c\n"
        ".word 0xe5870000, 0xe1d400be, 0xe1d411b0, 0xe35b0000\n"
        ".word 0xe1c402ba, 0xe1c412bc, 0x11d404b6, 0x1b0449a6\n"
        ".word 0xe3a01001, 0xe3a00026, 0xeb044984, 0xe35a0000\n"
        ".word 0xe320f000, 0x0a000002, 0xe3a01001, 0xe3a00027\n"
        ".word 0xeb04497e, 0xe1a00004, 0xeb04495e, 0xe28ddd4a\n"
        ".word 0xe1a0000a, 0xe8bd9ff0, 0x0043dd68, 0x00000604\n"
        ".word 0x002dca40, 0x000066ba\n"
    );
}

// DECOMP_FUNC(0x0029d100, 1984)
// Capstone ARM: 490 instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0029d100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_0029d100");
extern "C" u32 __h18_lift_0029d100(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[3328];
    _cfg_zero_sp(sp_buf, 3328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 3312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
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
    r4 = r1;
    r5 = r2;
    r10 = 0x43d9b0u;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0xc70u);
    r0 = _cfg_rd32((sp + 0xcd0u));
    _cfg_wr8(r10, r0);
    r0 = _cfg_rd32((sp + 0xc98u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xc48u), r0);
    if (Z) { goto L_0029d144; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x2u; }
    if (!Z) { goto L_0029d154; }
    goto L_0029d150;
L_0029d144:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_0029d154; }
L_0029d150:;
    r5 = 0x1u;
L_0029d154:;
    r0 = _cfg_rd32((sp + 0xcd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c583c(r0, r1, r2, r3); }
    r6 = _cfg_rd32((sp + 0xc98u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = (sp) + (0x20u);
    r7 = 0x0u;
    if (Z) { goto L_0029d18c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029d1a4; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0029d2a0; }
    goto L_0029d1bc;
L_0029d18c:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r7 = r4;
    /* nop/hint */
    goto L_0029d2a0;
L_0029d1a4:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0029d29c;
L_0029d1bc:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = 0x910bu;
    r5 = 0x0u;
    r2 = r5;
    r3 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0029d21c; }
L_0029d1dc:;
    r1 = (r0) + (r2);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029d20c; }
    r12 = (r1) + ((r1 << 7u));
    r1 = (r12) + ((r1 << 8u));
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x90u);
    r7 = _cfg_rd16((r1 + 0x46u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { goto L_0029d220; }
L_0029d20c:;
    r1 = (r2) + (0x1u);
    r2 = ((r1) & 0xFFFFu);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_0029d1dc; }
L_0029d21c:;
    r1 = r5;
L_0029d220:;
    r2 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x6cu), r5);
    _cfg_wr32((sp + 0x70u), r5);
    _cfg_wr32((sp + 0x74u), r5);
    _cfg_wr32((sp + 0x78u), r5);
    _cfg_wr32((sp + 0x7cu), r5);
    _cfg_wr32((sp + 0x80u), r5);
    _cfg_wr32((sp + 0x84u), r5);
    _cfg_wr32((sp + 0x88u), r5);
    _cfg_wr32((sp + 0x8cu), r5);
    _cfg_wr32((sp + 0x90u), r5);
    _cfg_wr32((sp + 0x94u), r5);
    r1 = 0x500u;
    r0 = (r4) + (0x8cu);
    _cfg_wr32((sp + 0x98u), r5);
    _cfg_wr32((sp + 0x9cu), r5);
    _cfg_wr32((sp + 0xa0u), r5);
    _cfg_wr32((sp + 0xa4u), r5);
    _cfg_wr32((sp + 0xa8u), r5);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x38u));
    r0 = r4;
    r0 = __h18_call_0024be90(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
L_0029d29c:;
    r7 = r4;
L_0029d2a0:;
    r0 = _cfg_rd16s((r7 + 0xeu));
    r2 = _cfg_rd16s((r7 + 0x12u));
    r3 = _cfg_rd16s((r7 + 0x14u));
    s[0] = r0;
    r12 = _cfg_rd16s((r7 + 0x16u));
    r4 = _cfg_rd16s((r7 + 0x18u));
    r5 = _cfg_rd16s((r7 + 0x1au));
    r3 = (r3) + (r2);
    r1 = _cfg_rd16s((r7 + 0x10u));
    r2 = (r12) + (r4);
    r2 = (r2) + (r3);
    r0 = (r2) + (r5);
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = r1;
    s[0] = r0;
    r1 = 0x0u;
    r0 = 0x22u;
    s[19] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[24] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_rd32((r0 + 0x10u));
    r0 = (r0) + (0x8u);
    s[20] = 0x3c23d70au;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = _cfg_rd8(r10);
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[23] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[20]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[22] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[17] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[20]));
    s[21] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    if (Z) { goto L_0029d3ac; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0029d3ac:;
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[18]));
    s[1] = s[23];
    s[16] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[17]));
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[17] = s[0];
    s[1] = s[21];
    s[0] = s[16];
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    s[1] = s[22];
    s[0] = s[24];
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0]));
    r5 = 0x0u;
    r6 = (sp) + (0xc00u);
    r4 = r5;
    r6 = (r6) + (0x34u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x1cu), s[0]);
    r0 = _cfg_rd8((r7 + 0x48u));
    _cfg_wr32((sp + 0xc4cu), r0);
L_0029d400:;
    r1 = (r4) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    _cfg_wr8((r6 + r4), r0);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029d400; }
    r1 = 0x1u;
    r0 = 0x22u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = 0x4022ccu;
    r8 = r0;
    r3 = (sp) + (0xc50u);
    r1 = 0x51eb851fu;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0x90u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r0 = _cfg_rd32((r8 + 0x4u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd32((r8 + 0xcu));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0x6u), r0);
    r0 = _cfg_rd32(r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd32((r8 + 0x10u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0xeu), r0);
    r0 = _cfg_rd32((r8 + 0x14u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0x12u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    _cfg_wr16((sp + 0x16u), r0);
    r0 = _cfg_rd8(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c583c(r0, r1, r2, r3); }
    r4 = 0x0u;
    r11 = (sp) + (0xc50u);
    r9 = sp;
L_0029d4ec:;
    r0 = _cfg_rd8((r11 + r4));
    r3 = 0x0u;
    r1 = _cfg_rd8((r6 + r0));
    r0 = r3;
L_0029d4fc:;
    r2 = _cfg_rd8((r9 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0029d518; }
    r0 = (r9) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x2u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    goto L_0029d524;
L_0029d518:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0029d4fc; }
L_0029d524:;
    r0 = _cfg_rd8(r10);
    r5 = (r5) + (r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c583c(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029d4ec; }
    s[0] = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    r0 = (sp) + (0xc00u);
    r5 = (sp) + (0x400u);
    s[1] = _cfg_rd32((r0 + 0x4cu));
    r5 = (r5) + (0x224u);
    r0 = _cfg_rd32((sp + 0xc98u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = _cfg_rd8(r10);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c583c(r0, r1, r2, r3); }
    r4 = 0x0u;
L_0029d5a8:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d608; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d608; }
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = 0x2u;
    r6 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r6, 0x1fu, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x1fu; }
    r0 = 0x22u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + (r6 << 2u)));
    r1 = _cfg_rd8(r10);
    r9 = (r9) + (r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c583c(r0, r1, r2, r3); }
L_0029d608:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029d5a8; }
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r8 = 0x0u;
    r5 = r0;
    r6 = r8;
L_0029d628:;
    r4 = (r7) + ((r6 << 1u));
    r0 = _cfg_rd16((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d6c4; }
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d6c4; }
    r0 = _cfg_rd8((r0 + 0x3u));
    r1 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (C && !Z) { r1 = 0x0u; }
    if (!C || Z) { goto L_0029d6c4; }
L_0029d65c:;
    r2 = (r5) + ((r1 << 1u));
    r3 = _cfg_rd16((r2 + 0x3cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d678; }
    r12 = _cfg_rd16((r4 + 0x34u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (Z) { goto L_0029d6bc; }
L_0029d678:;
    r2 = _cfg_rd16((r2 + 0x3eu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d6b0; }
    r3 = _cfg_rd16((r4 + 0x34u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_0029d6b0; }
    r1 = (r1) + (0x1u);
    goto L_0029d6bc;
L_0029d6b0:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029d65c; }
L_0029d6bc:;
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z) { r8 = (r0) & (0x1fu); }
L_0029d6c4:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029d628; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N != V) { r8 = 0x0u; }
    if (N != V) { goto L_0029d6e4; }
    (void)_cfg_sub_f(r8, 0x1fu, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x1fu; }
L_0029d6e4:;
    r1 = 0x2u;
    r0 = 0x22u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = _cfg_rd32((r0 + (r8 << 2u)));
    r0 = _cfg_rd8(r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d720; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0029d720:;
    r1 = 0x3u;
    r0 = 0x22u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xc48u));
    r3 = 0xcccdu;
    r2 = _cfg_rd16((r1 + 0x3au));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = (r2) * (r3);
    r2 = _cfg_rd32((sp + 0x1cu));
    r1 = (r2) * (r1);
    r2 = (r9) * (r12);
    r12 = r1 + (r11 * r5);
    r0 = r2 + (r4 * r0);
    r1 = (r3 >> 19u);
    r0 = (r0) + (r12);
    r4 = (r0) * (r1);
    r0 = __h18_call_00297688(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0xcd0u));
    if (Z) { r4 = (r4) + ((r4 << 1u)); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d7cc; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0029d7cc:;
    r0 = 0x2du;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d7fc; }
    s[0] = r4;
    s[1] = 0x3f000000u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r4 = s[0];
    goto L_0029d888;
L_0029d7fc:;
    r0 = 0x2cu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d82c; }
    s[0] = r4;
    s[1] = 0x3f4ccccdu;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r4 = s[0];
    goto L_0029d888;
L_0029d82c:;
    r0 = 0x2bu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d85c; }
    s[0] = r4;
    s[1] = 0x3f666666u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r4 = s[0];
    goto L_0029d888;
L_0029d85c:;
    r0 = 0x2au;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029d888; }
    s[0] = r4;
    s[1] = 0x3f733333u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r4 = s[0];
L_0029d888:;
    sp = (sp) + (0xc70u);
    r0 = 0x5f5e0ffu;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C && !Z) { r4 = r0; }
    sp = (sp) + (0x10u);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001545cc, 1988)
// Capstone ARM: 496 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void func_001545cc() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4030, 0xe1b05000, 0xe24dd014, 0x0a0001e9\n"
        ".word 0xe5d50004, 0xe350003c, 0x379ff100, 0xea0001e2\n"
        ".word 0x00154d78, 0x00154d78, 0x001546dc, 0x001546ec\n"
        ".word 0x0015470c, 0x0015471c, 0x00154730, 0x0015475c\n"
        ".word 0x001547a4, 0x00154774, 0x00154784, 0x00154794\n"
        ".word 0x00154820, 0x00154830, 0x00154848, 0x00154870\n"
        ".word 0x0015488c, 0x001548a4, 0x001548b8, 0x001548d0\n"
        ".word 0x001548e8, 0x00154908, 0x00154920, 0x00154950\n"
        ".word 0x0015496c, 0x00154988, 0x001549a0, 0x001549b8\n"
        ".word 0x001549d0, 0x001549e8, 0x00154a00, 0x00154a1c\n"
        ".word 0x00154a34, 0x00154a4c, 0x00154a68, 0x00154a80\n"
        ".word 0x00154a98, 0x00154ab0, 0x00154ad4, 0x00154ae8\n"
        ".word 0x00154b00, 0x00154b34, 0x00154d78, 0x00154b50\n"
        ".word 0x00154b78, 0x00154bc0, 0x00154bd8, 0x00154bf0\n"
        ".word 0x00154c08, 0x00154c28, 0x00154c48, 0x00154c68\n"
        ".word 0x00154c84, 0x00154ca0, 0x00154cbc, 0x00154cdc\n"
        ".word 0x00154cfc, 0x00154d18, 0x00154d38, 0x00154d68\n"
        ".word 0xe5951010, 0xe3a00001, 0xe5c10000, 0xea0001a2\n"
        ".word 0xe5950010, 0xe5901000, 0xe5911008, 0xe12fff31\n"
        ".word 0xe5951014, 0xe3a00001, 0xe5c10000, 0xea00019a\n"
        ".word 0xe5950010, 0xe5901000, 0xe591100c, 0xea000002\n"
        ".word 0xe5950010, 0xe5901000, 0xe5911010, 0xe12fff31\n"
        ".word 0xea000191, 0xe5d50014, 0xe3500000, 0x0a000002\n"
        ".word 0xe5950010, 0xed9f0ab4, 0xed800a05, 0xe5950010\n"
        ".word 0xe5901000, 0xe5911014, 0xe12fff31, 0xea000186\n"
        ".word 0xe5950010, 0xe1d511d4, 0xe5902000, 0xe5922018\n"
        ".word 0xe12fff32, 0xea000180, 0xe5950010, 0xe5d51014\n"
        ".word 0xe5c01034, 0xea00017c, 0xe5950010, 0xe5d51015\n"
        ".word 0xe5c01035, 0xea000178, 0xe5950010, 0xe5d51014\n"
        ".word 0xe5c0102e, 0xea000174, 0xe1c501d0, 0xe5801014\n"
        ".word 0xe5950010, 0xe5951018, 0xe5801018, 0xe5950010\n"
        ".word 0xe595101c, 0xe580101c, 0xe5950010, 0xe5951020\n"
        ".word 0xe5801020, 0xe5950010, 0xe5951024, 0xe5801024\n"
        ".word 0xe5950010, 0xe5951028, 0xed950a0b, 0xeb000c74\n"
        ".word 0xe5950010, 0xe5951030, 0xe3a04000, 0xe5801030\n"
        ".word 0xe0852104, 0xe5950010, 0xe20410ff, 0xed920a0d\n"
        ".word 0xeb000c6e, 0xe2844001, 0xe3540002, 0xbafffff7\n"
        ".word 0xea000155, 0xe5950010, 0xe3a01000, 0xe5c01010\n"
        ".word 0xea000151, 0xe2850010, 0xe890000f, 0xeb000fe5\n"
        ".word 0xe320f000, 0xe320f000, 0xea00014b, 0xe595103c\n"
        ".word 0xe2850038, 0xe2853028, 0xe1cd00f0, 0xe1c501d0\n"
        ".word 0xe2852018, 0xeb00100b, 0xe320f000, 0xe320f000\n"
        ".word 0xea000141, 0xe2850010, 0xe8900007, 0xe20110ff\n"
        ".word 0xeb000fc3, 0xe320f000, 0xe320f000, 0xea00013a\n"
        ".word 0xe5950010, 0xed950a05, 0xed800a19, 0xe320f000\n"
        ".word 0xe320f000, 0xea000134, 0xe1c501d0, 0xe5c01075\n"
        ".word 0xe320f000, 0xe320f000, 0xea00012f, 0xe1d511d4\n"
        ".word 0xe5950010, 0xe5c0105c, 0xe320f000, 0xe320f000\n"
        ".word 0xea000129, 0xe2850010, 0xe8900007, 0xeb000fa9\n"
        ".word 0xe320f000, 0xe320f000, 0xea000123, 0xe2851018\n"
        ".word 0xe5950010, 0xe8910006, 0xe6bf2072, 0xeb000ef4\n"
        ".word 0xe320f000, 0xe320f000, 0xea00011b, 0xe1c501d8\n"
        ".word 0xe6bf1071, 0xeb000f03, 0xe320f000, 0xe320f000\n"
        ".word 0xea000115, 0xe1c501d0, 0xeb000eb6, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000110, 0xe2851018, 0xe8910006\n"
        ".word 0xe6bf2072, 0xeb000b1e, 0xe320f000, 0xe320f000\n"
        ".word 0xea000109, 0xe2850010, 0xe8900007, 0xe20220ff\n"
        ".word 0xeb000e81, 0xe320f000, 0xe320f000, 0xea000102\n"
        ".word 0xe595301c, 0xe1d521d8, 0xe1c501d0, 0xeb000eb2\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000fb, 0xed950a06\n"
        ".word 0xe1c501d0, 0xeb000ea0, 0xe320f000, 0xe320f000\n"
        ".word 0xea0000f5, 0xed950a06, 0xe1c501d0, 0xeb000e8f\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000ef, 0xed950a06\n"
        ".word 0xe1c501d0, 0xeb000e62, 0xe320f000, 0xe320f000\n"
        ".word 0xea0000e9, 0xed950a06, 0xe1c501d0, 0xeb000f1e\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000e3, 0xed950a06\n"
        ".word 0xe1c501d0, 0xeb000e8e, 0xe320f000, 0xe320f000\n"
        ".word 0xea0000dd, 0xed950a06, 0xe1c501d0, 0xeb000ebf\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000d7, 0x00000000\n"
        ".word 0xed950a06, 0xe1c501d0, 0xeb000eac, 0xe320f000\n"
        ".word 0xe320f000, 0xea0000d0, 0xed950a06, 0xe1c501d0\n"
        ".word 0xeb000eac, 0xe320f000, 0xe320f000, 0xea0000ca\n"
        ".word 0xe2850010, 0xed950a07, 0xe8900007, 0xeb000f04\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000c3, 0xe2850010\n"
        ".word 0xe8900007, 0xeb000eb0, 0xe320f000, 0xe320f000\n"
        ".word 0xea0000bd, 0xe1d521d8, 0xe1c501d0, 0xeb000ed1\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000b7, 0xe5d52018\n"
        ".word 0xe1c501d0, 0xeb000f16, 0xe320f000, 0xe320f000\n"
        ".word 0xea0000b1, 0xe1c502d0, 0xe20000ff, 0xe1cd00f0\n"
        ".word 0xe2850010, 0xe890000f, 0xeb000b9f, 0xe320f000\n"
        ".word 0xe320f000, 0xea0000a8, 0xe1c501d0, 0xe5c0105e\n"
        ".word 0xe320f000, 0xe320f000, 0xea0000a3, 0xe1d511d4\n"
        ".word 0xe5950010, 0xe5c0105d, 0xe320f000, 0xe320f000\n"
        ".word 0xea00009d, 0xe1c502d0, 0xe1d521df, 0xe5d5301e\n"
        ".word 0xe1cd00f8, 0xe2850010, 0xe58d2004, 0xe58d3000\n"
        ".word 0xe8900007, 0xe1d531bc, 0xeb000d8e, 0xe320f000\n"
        ".word 0xe320f000, 0xea000090, 0xe2850010, 0xe890000f\n"
        ".word 0xe20220ff, 0xeb000dd3, 0xe320f000, 0xe320f000\n"
        ".word 0xea000089, 0xe1d508b0, 0xe2853060, 0xe2852018\n"
        ".word 0xe58d0000, 0xe1d511d4, 0xe5950010, 0xeb000bad\n"
        ".word 0xe320f000, 0xe320f000, 0xea00007f, 0xe2851044\n"
        ".word 0xe1d504dc, 0xe8910006, 0xe2853024, 0xe58d0010\n"
        ".word 0xe28d0004, 0xe58d200c, 0xe880000a, 0xe595001c\n"
        ".word 0xe58d0000, 0xe5952018, 0xe5953020, 0xe1d511d4\n"
        ".word 0xe5950010, 0xeb000cf2, 0xe320f000, 0xe320f000\n"
        ".word 0xea00006d, 0xed950a06, 0xe1c501d0, 0xeb000d47\n"
        ".word 0xe320f000, 0xe320f000, 0xea000067, 0xed950a06\n"
        ".word 0xe1c501d0, 0xeb000cd7, 0xe320f000, 0xe320f000\n"
        ".word 0xea000061, 0xed950a06, 0xe1c501d0, 0xeb000d4a\n"
        ".word 0xe320f000, 0xe320f000, 0xea00005b, 0xe320f000\n"
        ".word 0xeb053600, 0xe2851010, 0xe8910006, 0xeb000f3f\n"
        ".word 0xe320f000, 0xe320f000, 0xea000053, 0xe320f000\n"
        ".word 0xeb0535f8, 0xe5951010, 0xe320f000, 0xeb0535f1\n"
        ".word 0xe320f000, 0xe320f000, 0xea00004b, 0xe320f000\n"
        ".word 0xeb0535f0, 0xe5951010, 0xe320f000, 0xeb0535e7\n"
        ".word 0xe320f000, 0xe320f000, 0xea000043, 0xe5952014\n"
        ".word 0xe5d51010, 0xe59f0114, 0xeb000b0b, 0xe320f000\n"
        ".word 0xe320f000, 0xea00003c, 0xe5952014, 0xe5d51010\n"
        ".word 0xe59f00f8, 0xeb000ad2, 0xe320f000, 0xe320f000\n"
        ".word 0xea000035, 0xe5952014, 0xe5d51010, 0xe59f00dc\n"
        ".word 0xeb000ae4, 0xe320f000, 0xe320f000, 0xea00002e\n"
        ".word 0xe5952014, 0xe5d51010, 0xe59f00c0, 0xe2853018\n"
        ".word 0xeb000a5b, 0xe320f000, 0xe320f000, 0xea000026\n"
        ".word 0xe5952014, 0xe5d51010, 0xe59f00a0, 0xe2853018\n"
        ".word 0xeb000a87, 0xe320f000, 0xe320f000, 0xea00001e\n"
        ".word 0xe5952018, 0xe5d51010, 0xe59f0080, 0xeb000a2f\n"
        ".word 0xe320f000, 0xe320f000, 0xea000017, 0xe320f000\n"
        ".word 0xeb059953, 0xe5951010, 0xe320f000, 0xeb000b2a\n"
        ".word 0xe320f000, 0xe320f000, 0xea00000f, 0xe1c501d0\n"
        ".word 0xe5911000, 0xe1500001, 0x1a00000b, 0xe320f000\n"
        ".word 0xeb059983, 0xe5951018, 0xe3a02001, 0xeb001c55\n"
        ".word 0xe320f000, 0xe320f000, 0xea000003, 0xe1c501d0\n"
        ".word 0xe5911000, 0xe1500001, 0x0afffff3, 0xe5955000\n"
        ".word 0xe3550000, 0x1afffe15, 0xe28dd014, 0xe8bd8030\n"
        ".word 0x004ea168\n"
    );
}

// DECOMP_FUNC(0x00274230, 2008)
// Capstone ARM: 501 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void script_vm_func_00274230() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d41f0, 0xe59f54e0, 0xed2d8b02, 0xe24dd010\n"
        ".word 0xe5951000, 0xe5910190, 0xe3500000, 0xda000009\n"
        ".word 0xe591018c, 0xe3700001, 0x0a000006, 0xe281101c\n"
        ".word 0xec910a03, 0xebff9f7e, 0xe5950000, 0xe5901190\n"
        ".word 0xe2411001, 0xe5801190, 0xe5950000, 0xe2800c01\n"
        ".word 0xe5d01034, 0xe3510000, 0x0a0001da, 0xe5d00098\n"
        ".word 0xe3500000, 0x13a04000, 0x0a000011, 0xe5951000\n"
        ".word 0xe0810104, 0xe59021a8, 0xe590319c, 0xe1520003\n"
        ".word 0x0a000007, 0xe3540000, 0x13540001, 0xe580219c\n"
        ".word 0xe5910194, 0x13540002, 0x03a03d07, 0xe20410ff\n"
        ".word 0xeb033eee, 0xe2844001, 0xe3540003, 0xbaffffee\n"
        ".word 0xea000023, 0xe320f000, 0xeb0108ff, 0xe5951000\n"
        ".word 0xe1d020b6, 0xe1a04000, 0xe2810c01, 0xe1d03bb4\n"
        ".word 0xe1530002, 0x0a000004, 0xe1c02bb4, 0xe5910194\n"
        ".word 0xe3a02d07, 0xe3a01000, 0xeb0080f5, 0xe5951000\n"
        ".word 0xe1d420b8, 0xe2810c01, 0xe1d03bb6, 0xe1530002\n"
        ".word 0x0a000004, 0xe1c02bb6, 0xe5910194, 0xe3a02d07\n"
        ".word 0xe3a01001, 0xeb0080ea, 0xe5950000, 0xe1d410ba\n"
        ".word 0xe2802c01, 0xe1d23bb8, 0xe1530001, 0x0a000004\n"
        ".word 0xe1c21bb8, 0xe5900194, 0xe3a02d07, 0xe3a01002\n"
        ".word 0xeb0080df, 0xe5950000, 0xe5900194, 0xeb008d67\n"
        ".word 0xe5950000, 0xe59f7398, 0xeddf8ae4, 0xe5901000\n"
        ".word 0xe351001d, 0x13510021, 0x0a000002, 0xe5d71022\n"
        ".word 0xe3510000, 0x0a000009, 0xedcd8a00, 0xed9f0add\n"
        ".word 0xe1a0100d, 0xed8d0a01, 0xedcd8a02, 0xe5900194\n"
        ".word 0xeb007f55, 0xe320f000, 0xe320f000, 0xea000011\n"
        ".word 0xe280101c, 0xe891000e, 0xe88d000e, 0xe1a0100d\n"
        ".word 0xe5900194, 0xeb007f4c, 0xeeb00a68, 0xe5950000\n"
        ".word 0xedd00a13, 0xeeb01a40, 0xe5900194, 0xeb030404\n"
        ".word 0xed9f0ac9, 0xe5950000, 0xeeb01a40, 0xeef00a40\n"
        ".word 0xe5900194, 0xeb007f24, 0xe5950000, 0xe3a06000\n"
        ".word 0xe5d0105c, 0xe3510000, 0x1a000005, 0xe5900194\n"
        ".word 0xeb0303c5, 0xe5951000, 0xe5912054, 0xe1500002\n"
        ".word 0x0a00000a, 0xe5950000, 0xeeb00a68, 0xe5c0605c\n"
        ".word 0xe5806060, 0xe5901054, 0xedd00a16, 0xe5900194\n"
        ".word 0xebfe6e87, 0xe5950000, 0xedc08a19, 0xea000046\n"
        ".word 0xe5910060, 0xe2800001, 0xe5810060, 0xe5910194\n"
        ".word 0xeb002dcd, 0xe5950000, 0xeeb08a40, 0xed9f1aa7\n"
        ".word 0xed9f0aa7, 0xe5901054, 0xe3510002, 0x0a000002\n"
        ".word 0xe3510012, 0x0a000019, 0xea000035, 0xe5901064\n"
        ".word 0xeddf0aa0, 0xe3510101, 0xaa000003, 0xee180a10\n"
        ".word 0xe3500101, 0xaeb00a41, 0xaa000005, 0xe59f0268\n"
        ".word 0xe1510000, 0xaa00002a, 0xee181a10, 0xe1510000\n"
        ".word 0xba000027, 0xe320f000, 0xebff9ec3, 0xe320f000\n"
        ".word 0xe320f000, 0xebff9e6f, 0xe3e00000, 0xe320f000\n"
        ".word 0xeb002e82, 0xe320f000, 0xe320f000, 0xea00001c\n"
        ".word 0xe5900064, 0xe59f1224, 0xe1500001, 0xaa000002\n"
        ".word 0xee182a10, 0xe1520001, 0xaa000005, 0xe59f1210\n"
        ".word 0xe1500001, 0xaa000005, 0xee182a10, 0xe1520001\n"
        ".word 0xba000002, 0xeef00a40, 0xeeb00a41, 0xeaffffe4\n"
        ".word 0xe3500441, 0xaa000002, 0xee181a10, 0xe3510441\n"
        ".word 0xaa000005, 0xe59f11dc, 0xe1500001, 0xaa000004\n"
        ".word 0xee180a10, 0xe1500001, 0xba000001, 0xeef00a40\n"
        ".word 0xeaffffd7, 0xe5950000, 0xed808a19, 0xe5951000\n"
        ".word 0xe5910178, 0xe3500000, 0x1591217c, 0x13520000\n"
        ".word 0x0a000114, 0xe5912164, 0xe3520000, 0x0a000111\n"
        ".word 0xe5d72018, 0xe3a08001, 0xe3520000, 0x0a000012\n"
        ".word 0xe5901000, 0xe3110002, 0x1a000004, 0xe3811002\n"
        ".word 0xe5801000, 0xe5900008, 0xe590002c, 0xe5c061f6\n"
        ".word 0xe5950000, 0xe590017c, 0xe5901000, 0xe3110002\n"
        ".word 0x1a00008e, 0xe3811002, 0xe5801000, 0xe5900008\n"
        ".word 0xe590002c, 0xe5c061f6, 0xea000088, 0xe5d11182\n"
        ".word 0xe3510000, 0xe5901000, 0xe2012002, 0x0a000007\n"
        ".word 0xe3520000, 0x0a00000c, 0xe3c11002, 0xe5801000\n"
        ".word 0xe5900008, 0xe590002c, 0xe5c081f6, 0xea000006\n"
        ".word 0xe3520000, 0x1a000004, 0xe3811002, 0xe5801000\n"
        ".word 0xe5900008, 0xe590002c, 0xe5c061f6, 0xe5950000\n"
        ".word 0xe280101c, 0xe891000e, 0xe88d000e, 0xe1a0200d\n"
        ".word 0xe5900178, 0xe3a01000, 0xe5900008, 0xeb006089\n"
        ".word 0xe5950000, 0xeeb00a68, 0xe5901178, 0xedd00a13\n"
        ".word 0xeeb01a40, 0xe5910008, 0xe3a01000, 0xeb006077\n"
        ".word 0xe5950000, 0xe5d01183, 0xe3510000, 0x0a000013\n"
        ".word 0xe5900178, 0xeeb00a68, 0xe3a01001, 0xe5900008\n"
        ".word 0xeb00c4e3, 0xe5950000, 0xeeb00a68, 0xe3a01001\n"
        ".word 0xe5900178, 0xe5900008, 0xeb004b08, 0xe5950000\n"
        ".word 0xeeb00a68, 0xe3a01001, 0xe5900178, 0xe5900008\n"
        ".word 0xeb00c48e, 0xe5950000, 0xe5c06183, 0xe5c06184\n"
        ".word 0xe5951000, 0xe591017c, 0xe3500000, 0x0a000047\n"
        ".word 0xe5d11180, 0xe3510000, 0xea00000b, 0x00447e88\n"
        ".word 0x00000000, 0x0049f91c, 0xc7c34f80, 0x3f800000\n"
        ".word 0xc1a00000, 0x41a00000, 0x42200000, 0x41300000\n"
        ".word 0x41f00000, 0x42940000, 0x42500000, 0xe5901000\n"
        ".word 0xe2012002, 0x0a000007, 0xe3520000, 0x0a00000c\n"
        ".word 0xe3c11002, 0xe5801000, 0xe5900008, 0xe590002c\n"
        ".word 0xe5c081f6, 0xea000006, 0xe3520000, 0x1a000004\n"
        ".word 0xe3811002, 0xe5801000, 0xe5900008, 0xe590002c\n"
        ".word 0xe5c061f6, 0xe5950000, 0xe280101c, 0xe891000e\n"
        ".word 0xe88d000e, 0xe1a0200d, 0xe590017c, 0xe3a01000\n"
        ".word 0xe5900008, 0xeb00603b, 0xe5950000, 0xeeb00a68\n"
        ".word 0xe590117c, 0xedd00a13, 0xeeb01a40, 0xe5910008\n"
        ".word 0xe3a01000, 0xeb006029, 0xe5950000, 0xe5d01181\n"
        ".word 0xe3510000, 0x0a000011, 0xe5c06181, 0xe590017c\n"
        ".word 0xeeb00a68, 0xe3a01000, 0xe5900008, 0xeb00c494\n"
        ".word 0xe5950000, 0xeeb00a68, 0xe3a01000, 0xe590017c\n"
        ".word 0xe5900008, 0xeb004ab9, 0xe5950000, 0xeeb00a68\n"
        ".word 0xe3a01000, 0xe590017c, 0xe5900008, 0xeb00c43f\n"
        ".word 0xe5950000, 0xe59f41c8, 0xe5901170, 0xe3510000\n"
        ".word 0x1a00002f, 0xe5900164, 0xe3500000, 0x0a00002c\n"
        ".word 0xe5d4107c, 0xe3510000, 0xe5901000, 0xe2012002\n"
        ".word 0x0a000007, 0xe3520000, 0x0a000007, 0xe3c11002\n"
        ".word 0xe5801000, 0xe5900008, 0xe590002c, 0xe5c081f6\n"
        ".word 0xea000001, 0xe3520000, 0x0a000026, 0xe5951000\n"
        ".word 0xe281201c, 0xe5910164, 0xe3a01000, 0xe5900008\n"
        ".word 0xeb006000, 0xe5950000, 0xeeb00a68, 0xe5901164\n"
        ".word 0xedd00a13, 0xeeb01a40, 0xe5910008, 0xe3a01000\n"
        ".word 0xeb005fee, 0xe5950000, 0xe2801f5a, 0xe8910006\n"
        ".word 0xe1510002, 0x0a00000a, 0xe580116c, 0xe5900164\n"
        ".word 0xeeb00a68, 0xe5900008, 0xeb00c459, 0xe5950000\n"
        ".word 0xeeb00a68, 0xe5b02164, 0xe5901004, 0xe5920008\n"
        ".word 0xeb004a7e, 0xe5d400a0, 0xe3500000, 0x0a000039\n"
        ".word 0xe59701a4, 0xe3500002, 0x05d40099, 0x03500000\n"
        ".word 0x1a00002e, 0xea000008, 0xe3812002, 0xe5802000\n"
        ".word 0xe5900008, 0xe1a01006, 0xe590002c, 0xe5c061f6\n"
        ".word 0xe5950000, 0xe5806168, 0xeaffffe2, 0xe597036c\n"
        ".word 0xe3500000, 0x0a000021, 0xe2870e29, 0xe3a02007\n"
        ".word 0xe8900003, 0xebff9d39, 0xe5951000, 0xe5810174\n"
        ".word 0xe3a01001, 0xeb00af53, 0xe5950000, 0xe2872f6a\n"
        ".word 0xe3a01000, 0xe5900174, 0xe5900008, 0xeb005fc5\n"
        ".word 0xe5950000, 0xeeb01a68, 0xeeb00a68, 0xedd70a6d\n"
        ".word 0xe5900174, 0xe3a01000, 0xe5900008, 0xeb005fb3\n"
        ".word 0xe5950000, 0xeeb00a68, 0xe3a01000, 0xe5900174\n"
        ".word 0xe5900008, 0xeb00c422, 0xe5950000, 0xeeb00a68\n"
        ".word 0xe3a01000, 0xe5900174, 0xe5900008, 0xeb004a47\n"
        ".word 0xe59701a4, 0xe2800001, 0xe3500032, 0xe58701a4\n"
        ".word 0xc5c761a0, 0xc58761a4, 0xe28dd010, 0xecbd8b02\n"
        ".word 0xe8bd81f0, 0x0049fa1c\n"
    );
}

// DECOMP_FUNC(0x001ae434, 2016)
// Capstone ARM: 488 instructions through unconditional pop; 64 trailing data bytes.
extern "C" u32 __h18_lift_001ae434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ae434");
extern "C" u32 __h18_lift_001ae434(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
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
    r4 = r2;
    r1 = 0x65u;
    r0 = _cfg_rd32((sp + 0x44u));
    r5 = 0x43da90u;
    r8 = 0x50bu;
    r2 = (r0) - (0x11u);
    r0 = 0x0u;
    r9 = r0;
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32(r5);
    r7 = (r8) & ~(r1);
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    r10 = (r7) | (_cfg_asr32(r1, 3u));
    r11 = (r8) | (_cfg_asr32(r1, 3u));
    if (!C) { switch (r2) { case 0u: goto L_001ae498; case 1u: goto L_001ae540; case 2u: goto L_001ae600; case 3u: goto L_001ae6a8; case 4u: goto L_001ae74c; case 5u: goto L_001ae7f8; case 6u: goto L_001ae8a4; default: break; } }
    goto L_001ae944;
L_001ae498:;
    r2 = (r0) + (0x2a4u);
    r9 = (r0) + (0x1c00u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x27cu);
    r2 = 0x4u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f1u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x509u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r8;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16(r0);
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae540:;
    r2 = (r0) + (0x308u);
    r9 = (r0) + (0x1c00u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x36cu);
    r2 = 0x4u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f2u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r7;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x50cu;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x50du;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x2u));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae600:;
    r2 = (r0) + (0x36cu);
    r9 = (r0) + (0x2000u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x5cu);
    r2 = 0x4u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f3u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r7;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r8;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x4u));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae6a8:;
    r2 = (r0) + (0x3d0u);
    _cfg_wr32((sp + 0x34u), r2);
    r9 = (r0) + (0x20c0u);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x5u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f4u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r11;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x6u));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae74c:;
    r2 = (r0) + (0x400u);
    r2 = (r2) + (0x34u);
    r9 = (r0) + (0x2000u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x1b0u);
    r2 = 0x5u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f5u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r11;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x8u));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae7f8:;
    r2 = (r0) + (0x400u);
    r2 = (r2) + (0x98u);
    r9 = (r0) + (0x2000u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x2a0u);
    r2 = 0x5u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f6u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r11;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0xau));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ae944;
L_001ae8a4:;
    r2 = (r0) + (0x400u);
    r2 = (r2) + (0xfcu);
    r9 = (r0) + (0x2000u);
    _cfg_wr32((sp + 0x34u), r2);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = _cfg_rd32((sp + 0x48u));
    r9 = (r9) + (0x390u);
    r2 = 0x5u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x4f7u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = r11;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0xcu));
    r6 = (sp) + (0x44u);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
L_001ae944:;
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = _cfg_rd32((sp + 0x44u));
    r2 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = 0x402884u;
    r10 = _cfg_rd32(r5);
    r6 = 0x0u;
    r7 = 0x7u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    }
    r0 = r6;
    r11 = (sp) + (0xcu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    }
L_001ae974:;
    r2 = _cfg_rd32((r11 + (r0 << 2u)));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_001ae988; }
    r6 = r0;
    goto L_001ae994;
L_001ae988:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001ae974; }
L_001ae994:;
    r5 = r6;
    r8 = 0x0u;
L_001ae99c:;
    r5 = (r5) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = (r7) - (0x1u); }
    r0 = _cfg_rd32((r11 + (r5 << 2u)));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V); }
    if (!Z) { goto L_001ae9cc; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001aea30; }
L_001ae9cc:;
    r0 = (r5) + ((r5 << 3u));
    r0 = (r0) + ((r5 << 4u));
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (0x2a4u);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001aea30; }
    r8 = 0x6au;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x4f8u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = (r5) + (0x400u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) + (0xfau);
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001aea3c;
L_001aea30:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    if (N != V) { goto L_001ae99c; }
L_001aea3c:;
    r5 = 0x0u;
L_001aea40:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (N == V) { r6 = 0x0u; }
    r0 = _cfg_rd32((r11 + (r6 << 2u)));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V); }
    if (!Z) { goto L_001aea70; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001aead4; }
L_001aea70:;
    r0 = (r6) + ((r6 << 3u));
    r0 = (r0) + ((r6 << 4u));
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (0x2a4u);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001aead4; }
    r5 = 0x6au;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r3 = _cfg_rd32((sp + 0x2cu));
    r2 = 0x4f9u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = (r6) + (0x500u);
    r3 = _cfg_rd32((sp + 0x2cu));
    r2 = (r2) + (0x1u);
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001aeae0;
L_001aead4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_001aea40; }
L_001aeae0:;
    r5 = 0x6au;
    r3 = _cfg_rd32((sp + 0x48u));
    r2 = 0x508u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x48u));
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r2 = 0x510u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = 0x0u;
L_001aeb18:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = (r0) + (r5);
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_001aeb6c; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r6 = (sp) + (0x44u);
    r0 = (r9) + ((r0 << 1u));
    r1 = (r5) + (0x2u);
    r2 = _cfg_rd16(r0);
    _cfg_wr32(sp, r4);
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002841f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (N != V) { goto L_001aeb18; }
L_001aeb6c:;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = _cfg_rd32((sp + 0x48u));
    r3 = 0x0u;
    r2 = r4;
    r0 = __h18_call_0028fb14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001aebcc; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r9) + ((r0 << 1u));
    r5 = _cfg_rd16(r0);
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r2 = r5;
    r5 = (sp) + (0x44u);
    r1 = (r0) + (0x2u);
    _cfg_wr32(sp, r4);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002daf8c(r0, r1, r2, r3);
L_001aebcc:;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001a6c88, 2104)
// Capstone ARM: 525 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void camp_func_001a6c88() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe59f04bc, 0xed2d8b04, 0xe24dd084\n"
        ".word 0xe5908000, 0xe2880034, 0xeb0460b5, 0xe1a06000\n"
        ".word 0xe2880034, 0xeb0460af, 0xe1a05000, 0xe5d805c4\n"
        ".word 0xe3a07065, 0xe2884c05, 0xe3500000, 0x12880b01\n"
        ".word 0x12800f7f, 0x02880e66, 0x1288ab01, 0x128aafb1\n"
        ".word 0xe58d0038, 0x0288ac07, 0x028aa08a, 0xe1a03006\n"
        ".word 0xe3a02008, 0xe3a01029, 0xe3a00002, 0xe88d00a0\n"
        ".word 0xeb046216, 0xe5d400c4, 0xe1a03006, 0xe3500000\n"
        ".word 0x0a000005, 0xe3a02009, 0xe3a01029, 0xe3a00002\n"
        ".word 0xe88d00a0, 0xeb04620d, 0xea000004, 0xe3a0200a\n"
        ".word 0xe3a01029, 0xe3a00002, 0xe88d00a0, 0xeb046207\n"
        ".word 0xe1a03006, 0xe3a0200b, 0xe3a01029, 0xe3a00002\n"
        ".word 0xe88d00a0, 0xeb046201, 0xe5d410c4, 0xe3a0006a\n"
        ".word 0xe1a03006, 0xe3510000, 0xe58d0004, 0xe58d5000\n"
        ".word 0x0a000006, 0xe3a02082, 0xe3a01029, 0xe3a00002\n"
        ".word 0xeb0461b8, 0xe320f000, 0xe320f000, 0xea000003\n"
        ".word 0xe3a02083, 0xe3a01029, 0xe3a00002, 0xeb0461b1\n"
        ".word 0xe59d0038, 0xe3a04000, 0xeb03dacf, 0xe3500000\n"
        ".word 0xed9f8ae9, 0xeddf8ae9, 0xcd9f9ae9, 0xda000082\n"
        ".word 0xe5980004, 0xe3500002, 0x1a000004, 0xe59d0038\n"
        ".word 0xeb03e11e, 0xe1500004, 0xe320f000, 0x0a000074\n"
        ".word 0xe59d0038, 0xeb03e11f, 0xe0800004, 0xe284109e\n"
        ".word 0xe08a0080, 0xe1d090b0, 0xe3a00029, 0xeb046235\n"
        ".word 0xe3590000, 0xe1a07000, 0x0a000069, 0xe3a0109c\n"
        ".word 0xe3a00029, 0xeb04622f, 0xe3a01000, 0xe58d1000\n"
        ".word 0xe1d020fa, 0xe1d710fa, 0xe1d730f8, 0xe1d000f8\n"
        ".word 0xe0811002, 0xe0812005, 0xe0800003, 0xe0801006\n"
        ".word 0xe3a0306f, 0xe1a00009, 0xeb002240, 0xe58d0000\n"
        ".word 0xe3a0109b, 0xe3a00029, 0xeb04621e, 0xe1a0b000\n"
        ".word 0xe3a01000, 0xe1a00009, 0xeb045859, 0xe1a02000\n"
        ".word 0xe28f1e2f, 0xe28d0040, 0xfa045e61, 0xe1d700fa\n"
        ".word 0xe1db10fa, 0xe1d720f8, 0xe1db30f8, 0xe0800001\n"
        ".word 0xe0800005, 0xe0821003, 0xe0811006, 0xee000a90\n"
        ".word 0xee001a10, 0xeeb02a68, 0xeef01a48, 0xeeb01a49\n"
        ".word 0xe59d1000, 0xeef80ae0, 0xeeb80ac0, 0xe28d2040\n"
        ".word 0xe3a00002, 0xeb045e2e, 0xe3a0109a, 0xe3a00029\n"
        ".word 0xeb046200, 0xe1d030fa, 0xe1d710fa, 0xe1d720f8\n"
        ".word 0xe1d000f8, 0xe0811003, 0xe3a0306f, 0xe0800002\n"
        ".word 0xe0812005, 0xe0801006, 0xe1a00009, 0xeb03d019\n"
        ".word 0xe3a0109d, 0xe3a00029, 0xeb0461f2, 0xe1a0b000\n"
        ".word 0xe1a00009, 0xeb038687, 0xe3500000, 0xe320f000\n"
        ".word 0x0a000010, 0xe1d700fa, 0xe1db10fa, 0xe3a0200f\n"
        ".word 0xe0800001, 0xe0800005, 0xe3a01074, 0xe1cd00f0\n"
        ".word 0xe1d700f8, 0xe1db10f8, 0xe0800001, 0xe0803006\n"
        ".word 0xe3a01029, 0xe3a00002, 0xeb046180, 0xe320f000\n"
        ".word 0xe320f000, 0xea000012, 0xe1a00009, 0xeb03866b\n"
        ".word 0xe3500000, 0xe320f000, 0x0a00000d, 0xe1d700fa\n"
        ".word 0xe1db10fa, 0xe3a02010, 0xe0800001, 0xe0800005\n"
        ".word 0xe3a01074, 0xe1cd00f0, 0xe1d700f8, 0xe1db10f8\n"
        ".word 0xe0800001, 0xe0803006, 0xe3a01029, 0xe3a00002\n"
        ".word 0xeb04616a, 0xe59d0038, 0xe2844001, 0xeb03da4a\n"
        ".word 0xe1500004, 0xe320f000, 0xcaffff7c, 0xe59d0038\n"
        ".word 0xeb03da45, 0xe3500000, 0xe320f000, 0xda000119\n"
        ".word 0xe5980004, 0xe3500002, 0x13500006, 0x0a000005\n"
        ".word 0xe3500007, 0x13500008, 0x0a000002, 0xe3500009\n"
        ".word 0x1350000a, 0x1a00010f, 0xe59d0038, 0xeb03e08f\n"
        ".word 0xe1a07000, 0xe28010b5, 0xe3a00029, 0xeb0461ad\n"
        ".word 0xe1a04000, 0xe59d0038, 0xeb03e08e, 0xe0800007\n"
        ".word 0xe08a0080, 0xe1d000b0, 0xe58d0008, 0xe28800c0\n"
        ".word 0xed900a08, 0xe320f000, 0xe320f000, 0xeb0461b1\n"
        ".word 0xe1d410fa, 0xe3a00097, 0xe58d0004, 0xe0811005\n"
        ".word 0xe58d1000, 0xe1d400f8, 0xe3a02011, 0xe3a01029\n"
        ".word 0xe0803006, 0xe3a00002, 0xeb046138, 0xeeb00a68\n"
        ".word 0xe320f000, 0xeb0461a3, 0xe1d400fa, 0xe3a0109c\n"
        ".word 0xe3a020ab, 0xe0800005, 0xe1cd00f0, 0xe1d400f8\n"
        ".word 0xe3a01029, 0xe0803006, 0xe3a00002, 0xeb0460ed\n"
        ".word 0xe0880087, 0xe2800c09, 0xe1d00dfc, 0xeb03da10\n"
        ".word 0xe3500001, 0x13500002, 0x13500006, 0xe1d400fa\n"
        ".word 0xe3a010a1, 0xe0800005, 0xe1cd00f0, 0xe1d400f8\n"
        ".word 0xe0803006, 0x0a000093, 0xe3a020ac, 0xe3a01029\n"
        ".word 0xe3a00002, 0xeb0460db, 0xe3a010ac, 0xe3a00029\n"
        ".word 0xeb046174, 0xe1a09000, 0xe2880f53, 0xeb045f9c\n"
        ".word 0xe58d000c, 0xe2880f53, 0xeb045f96, 0xe59fb048\n"
        ".word 0xe58d0004, 0xe3a00003, 0xe59b1000, 0xe2817a01\n"
        ".word 0xe2877fc3, 0xe5971000, 0xe0872101, 0xe5921008\n"
        ".word 0xe5820008, 0xe5d72018, 0xe3520000, 0x03510003\n"
        ".word 0x0a00000a, 0xea000005, 0x0043dd50, 0x00000000\n"
        ".word 0x3f800000, 0x3ee66666, 0x00007325, 0x0044ea00\n"
        ".word 0xe597101c, 0xe12fff31, 0xe3a00000, 0xe5c70018\n"
        ".word 0xe3a0a001, 0xe58da000, 0xe599000c, 0xe1d410fa\n"
        ".word 0xe1d930fa, 0xe1d970f8, 0xe1d4c0f8, 0xe1d090f2\n"
        ".word 0xe1d020f0, 0xe0810003, 0xe08c3007, 0xe0801005\n"
        ".word 0xe0830006, 0xe1a03009, 0xeb03cc98, 0xe59d0004\n"
        ".word 0xe1d410fa, 0xe3a020a6, 0xe0800005, 0xe0800001\n"
        ".word 0xe88d0005, 0xe59d000c, 0xe1d410f8, 0xe3a020ae\n"
        ".word 0xe0800006, 0xe0813000, 0xe3a01029, 0xe3a00002\n"
        ".word 0xeb04609c, 0xe59b1000, 0xe3a00000, 0xe2817a01\n"
        ".word 0xe2877fc3, 0xe5971000, 0xe0872101, 0xe5921008\n"
        ".word 0xe5820008, 0xe5d72018, 0xe3520000, 0x03510000\n"
        ".word 0x0a000003, 0xe597101c, 0xe12fff31, 0xe3a00000\n"
        ".word 0xe5c70018, 0xe3a010b3, 0xe3a00029, 0xeb046125\n"
        ".word 0xe58da000, 0xe1d020fa, 0xe1d410fa, 0xe1d430f8\n"
        ".word 0xe1d000f8, 0xe0811002, 0xe0812005, 0xe0800003\n"
        ".word 0xe0801006, 0xe59d0008, 0xe3a030ab, 0xeb002137\n"
        ".word 0xe1a09000, 0xe3a010b2, 0xe3a00029, 0xeb046115\n"
        ".word 0xe1a07000, 0xe59d0008, 0xe3a01000, 0xeb045750\n"
        ".word 0xe1a02000, 0xe24f1f4d, 0xe28d0040, 0xfa045d58\n"
        ".word 0xe1d400fa, 0xe1d720fa, 0xe1d410f8, 0xe1d730f8\n"
        ".word 0xe0800002, 0xe0800005, 0xe0811003, 0xe0811006\n"
        ".word 0xee000a10, 0xee011a10, 0xeeb02a68, 0xeef01a48\n"
        ".word 0xe28d2040, 0xe1a01009, 0xeef80ac0, 0xeeb80ac1\n"
        ".word 0xe3a00003, 0xed9f1a76, 0xeb045d25, 0xe59d0008\n"
        ".word 0xe320f000, 0xeb03c772, 0xe1d410fa, 0xe3500000\n"
        ".word 0xe3a000ab, 0xe0811005, 0xe58d0004, 0xe58d1000\n"
        ".word 0xe1d400f8, 0xe0803006, 0x0a00000d, 0xe3a020b0\n"
        ".word 0xe3a01029, 0xe3a00002, 0xeb04604e, 0xe320f000\n"
        ".word 0xe320f000, 0xea00000a, 0xe3a020ad, 0xe3a01029\n"
        ".word 0xe3a00002, 0xeb046047, 0xe320f000, 0xe320f000\n"
        ".word 0xeaffff68, 0xe3a020af, 0xe3a01029, 0xe3a00002\n"
        ".word 0xeb046040, 0xe3a010b1, 0xe3a00029, 0xeb0460d9\n"
        ".word 0xe1d030fa, 0xe1d410fa, 0xe1d420f8, 0xe1d000f8\n"
        ".word 0xe0811003, 0xe3a030b0, 0xe0800002, 0xe0812005\n"
        ".word 0xe0801006, 0xe59d0008, 0xeb03cef2, 0xe3a010b4\n"
        ".word 0xe3a00029, 0xeb0460cb, 0xe1a07000, 0xe59d0008\n"
        ".word 0xeb038560, 0xe3500000, 0xe3a090b0, 0x0a00000f\n"
        ".word 0xe1d400fa, 0xe1d710fa, 0xe3a0200f, 0xe0800001\n"
        ".word 0xe0800005, 0xe88d0201, 0xe1d400f8, 0xe1d710f8\n"
        ".word 0xe0800001, 0xe0803006, 0xe3a01029, 0xe3a00002\n"
        ".word 0xeb04605a, 0xe320f000, 0xe320f000, 0xea000011\n"
        ".word 0xe59d0008, 0xeb038545, 0xe3500000, 0xe320f000\n"
        ".word 0x0a00000c, 0xe1d400fa, 0xe1d710fa, 0xe3a02010\n"
        ".word 0xe0800001, 0xe0800005, 0xe88d0201, 0xe1d400f8\n"
        ".word 0xe1d710f8, 0xe0800001, 0xe0803006, 0xe3a01029\n"
        ".word 0xe3a00002, 0xeb046045, 0xe2880c09, 0xe28d7020\n"
        ".word 0xe1d02ff4, 0xe1d01ff2, 0xe3a0c000, 0xe3a03097\n"
        ".word 0xe887100e, 0xe3a02087, 0xe3a03085, 0xe1d00ff6\n"
        ".word 0xe3a08089, 0xe28d9014, 0xe58d001c, 0xe58d300c\n"
        ".word 0xe58d2010, 0xe3a04088, 0xe3a01086, 0xe58d8000\n"
        ".word 0xe28d0004, 0xe8890012, 0xe3a0c08b, 0xe3a0708a\n"
        ".word 0xe8801080, 0xe3a03029, 0xe59d0038, 0xe1a02005\n"
        ".word 0xe1a01006, 0xeb03a5e1, 0xe28dd084, 0xecbd8b04\n"
        ".word 0xe8bd8ff0, 0x3ea3d70a\n"
    );
}

// DECOMP_FUNC(0x0033d660, 2240)
// Capstone ARM: 559 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0033d660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_0033d660");
extern "C" u32 __h18_lift_0033d660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r8 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0xfcu);
    s[25] = s[0];
    r0 = _cfg_rd32((r0 + 0x10u));
    r9 = _cfg_rd32((sp + 0x178u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033df0c; }
    r2 = _cfg_rd16((r0 + 0x6u));
    r0 = (r3) & (0xffu);
    _cfg_wr32((sp + 0xf8u), r0);
    r0 = (r3) & ~(0xffu);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x150u), r0);
    if (Z || (N != V)) { goto L_0033df0c; }
    r0 = _cfg_rd32((r8 + 0x1cu));
    r2 = 0x2u;
    r2 = (r2) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd16((r0 + r2));
    r7 = _cfg_rd16(r1);
    r1 = (r7) - (0x1u);
    r11 = (r0) + (r1);
    (void)_cfg_sub_f(r7, r11, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033df0c; }
    r10 = (sp) + (0x10u);
    s[19] = 0x3c23d70au;
    s[28] = 0x43800000u;
    s[29] = 0x3b360b61u;
    s[22] = 0x3f800000u;
    s[24] = 0x3f000000u;
    s[23] = 0x80000000u;
    s[27] = 0x42800000u;
    s[26] = 0x0u;
    s[30] = 0x43810000u;
L_0033d6f4:;
    r0 = _cfg_rd32((r8 + 0x18u));
    r1 = (r7) + ((r7 << 2u));
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    r6 = (r0) + ((r1 << 3u));
    if (Z) { goto L_0033d718; }
    (void)_cfg_sub_f(r9, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0033d728; }
    goto L_0033d734;
L_0033d718:;
    r0 = _cfg_rd8((r6 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033df00; }
    goto L_0033d734;
L_0033d728:;
    r0 = _cfg_rd8((r6 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033df00; }
L_0033d734:;
    r1 = _cfg_rd8((r6 + 0x23u));
    r3 = _cfg_rd8((r6 + 0x22u));
    r12 = _cfg_rd32((sp + 0xf8u));
    s[0] = r1;
    r2 = 0x51eb851fu;
    r0 = _cfg_rd32((sp + 0x150u));
    r3 = (r3) * (r12);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r3)); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r5 = (r0) | ((r2 >> 5u));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[0] = _cfg_rd32(r6);
    _cfg_wr32((sp + 0x58u), s[0]);
    s[1] = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((sp + 0x5cu), s[1]);
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((sp + 0x60u), r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32((sp + 0x64u), r0);
    r0 = _cfg_rd32((sp + 0x17cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033d7a4; }
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x58u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x5cu), s[0]);
L_0033d7a4:;
    r0 = _cfg_rd8((r6 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033d7cc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033d810; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0033d854; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0033d8e8; }
    goto L_0033d898;
L_0033d7cc:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r4 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_0033d8e8; }
    goto L_0033d8d8;
L_0033d810:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r0);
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
    if (Z) { goto L_0033d8e8; }
    goto L_0033d8d8;
L_0033d854:;
    r0 = 0x44ea00u;
    r2 = 0x2u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r0);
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
    if (Z) { goto L_0033d8e8; }
    goto L_0033d8d8;
L_0033d898:;
    r0 = 0x44ea00u;
    r2 = 0x1u;
    r1 = 0x0u;
    r4 = _cfg_rd32(r0);
    r0 = 0x5u;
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
    if (Z) { goto L_0033d8e8; }
L_0033d8d8:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0033d8e8:;
    r1 = _cfg_rd8((r6 + 0x24u));
    r0 = _cfg_rd32((r8 + 0x14u));
    r4 = 0x18u;
    r1 = (r4) + ((r1 << 5u));
    r1 = _cfg_rd32((r0 + r1));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0033de98; }
    r3 = _cfg_rd16((r6 + 0x20u));
    r2 = _cfg_rd8((r6 + 0x24u));
    r1 = _cfg_rd32((r8 + 0x14u));
    s[0] = r3;
    _cfg_wr32((sp + 0x40u), r5);
    r0 = (r4) + ((r2 << 5u));
    s[16] = s[25];
    r0 = _cfg_rd32((r1 + r0));
    r5 = _cfg_rd32((sp + 0x184u));
    s[17] = _cfg_u32(static_cast<float>(s[0]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xecu), r0);
    if (Z) { goto L_0033df00; }
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0033d9b0; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033d9b0; }
    r0 = 0x4efd6cu;
    s[0] = s[26];
    _cfg_wr32(r0, s[22]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[22]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[22]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_0033d9b0:;
    r1 = 0x4efd6cu;
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    s[0] = s[26];
    _cfg_vcmp_f(s[17], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0033d9ec; }
    r0 = _cfg_rd32((sp + 0x180u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_0033d9ec; }
    r0 = _cfg_rd32((sp + 0x180u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { goto L_0033db48; }
L_0033d9ec:;
    r0 = (sp) + (0x58u);
    r1 = 0x3f800000u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = 0x0u;
    s[18] = s[23];
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x68u), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[24])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[24])));
    _cfg_wr32((sp + 0x70u), r0);
    r2 = (sp) + (0x98u);
    s[20] = _cfg_u32((-_cfg_f32(s[0])));
    s[21] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((sp + 0x74u), s[20]);
    { u32 _a = (sp + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), s[21]);
    _cfg_wr32((sp + 0x88u), r0);
    { u32 _a = (sp + 0x8cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x94u), s[18]);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x180u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x68u), s[0]);
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), r0);
    goto L_0033da9c;
L_0033da9c:;
    _cfg_wr32((sp + 0x78u), r0);
    _cfg_wr32((sp + 0x7cu), s[1]);
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), r0);
    _cfg_wr32((sp + 0x88u), r0);
    _cfg_wr32((sp + 0x8cu), r0);
    _cfg_wr32((sp + 0x90u), s[22]);
    r2 = (sp) + (0x98u);
    _cfg_wr32((sp + 0x94u), r0);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[0] = s[28]; s[1] = s[29];
    r1 = 0x1u;
    r0 = (sp) + (0x68u);
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = s[26];
    s[0] = s[26];
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r2 = (sp) + (0x98u);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[2] = _cfg_u32((-_cfg_f32(s[20])));
    r0 = 0x0u;
    s[1] = _cfg_u32((-_cfg_f32(s[21])));
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x68u), r1);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), s[2]);
    { u32 _a = (sp + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x80u), r0);
    s[0] = _cfg_u32((-_cfg_f32(s[18])));
    _cfg_wr32((sp + 0x84u), s[1]);
    _cfg_wr32((sp + 0x88u), r0);
    { u32 _a = (sp + 0x8cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (sp) + (0x98u);
    _cfg_wr32((sp + 0x94u), s[0]);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
L_0033db48:;
    r0 = (sp) + (0x58u);
    s[3] = _cfg_rd32((sp + 0x60u));
    s[2] = _cfg_rd32((sp + 0x64u));
    r1 = 0x3f800000u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x68u), r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[24])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x70u), r0);
    s[17] = s[23];
    s[21] = s[26];
    r2 = (sp) + (0x98u);
    s[18] = _cfg_u32((-_cfg_f32(s[0])));
    s[20] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((sp + 0x74u), s[18]);
    { u32 _a = (sp + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), s[20]);
    _cfg_wr32((sp + 0x88u), r0);
    { u32 _a = (sp + 0x8cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x94u), s[17]);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[0] = s[27];
    s[2] = s[21];
    s[1] = s[21];
    r0 = (sp) + (0x68u);
    r1 = 0x1u;
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r2 = (sp) + (0x98u);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r4 = 0x433d98u;
    r0 = 0x0u;
    r2 = (sp) + (0x98u);
    r1 = (sp) + (0x68u);
    s[0] = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x68u), s[22]);
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), r0);
    _cfg_wr32((sp + 0x78u), r0);
    _cfg_wr32((sp + 0x7cu), s[22]);
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), r0);
    _cfg_wr32((sp + 0x88u), r0);
    _cfg_wr32((sp + 0x8cu), r0);
    _cfg_wr32((sp + 0x90u), s[0]);
    _cfg_wr32((sp + 0x94u), r0);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x64u));
    r0 = 0x0u;
    r1 = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x68u), r1);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), s[21]);
    { u32 _a = (sp + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), s[21]);
    _cfg_wr32((sp + 0x88u), r0);
    { u32 _a = (sp + 0x8cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (sp) + (0x98u);
    _cfg_wr32((sp + 0x94u), s[0]);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[2] = _cfg_u32((-_cfg_f32(s[18])));
    r0 = 0x0u;
    s[1] = _cfg_u32((-_cfg_f32(s[20])));
    r1 = 0x3f800000u;
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x68u), r1);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), s[2]);
    { u32 _a = (sp + 0x78u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x80u), r0);
    s[0] = _cfg_u32((-_cfg_f32(s[17])));
    _cfg_wr32((sp + 0x84u), s[1]);
    _cfg_wr32((sp + 0x88u), r0);
    { u32 _a = (sp + 0x8cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (sp) + (0x98u);
    _cfg_wr32((sp + 0x94u), s[0]);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x68u), s[16]);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), r0);
    _cfg_wr32((sp + 0x78u), r0);
    _cfg_wr32((sp + 0x7cu), s[16]);
    _cfg_wr32((sp + 0x80u), r0);
    _cfg_wr32((sp + 0x84u), r0);
    _cfg_wr32((sp + 0x88u), r0);
    _cfg_wr32((sp + 0x8cu), r0);
    _cfg_wr32((sp + 0x90u), s[16]);
    r2 = (sp) + (0x98u);
    _cfg_wr32((sp + 0x94u), r0);
    r1 = (sp) + (0x68u);
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x58u));
    s[0] = _cfg_rd32((sp + 0x5cu));
    _cfg_wr32((sp + 0x10u), s[1]);
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x18u), s[21]);
    s[2] = _cfg_rd32((sp + 0x64u));
    _cfg_wr32((sp + 0x1cu), s[1]);
    r1 = (sp) + (0x34u);
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x20u), s[3]);
    _cfg_wr32((sp + 0x24u), s[21]);
    s[2] = _cfg_rd32((sp + 0x60u));
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x28u), s[2]);
    _cfg_wr32((sp + 0x2cu), s[0]);
    _cfg_wr32((sp + 0x30u), s[21]);
    _cfg_wr32((sp + 0x3cu), s[21]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    if (Z) { goto L_0033dd68; }
    s[0] = s[30];
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x10u), s[1]);
    _cfg_wr32((sp + 0x1cu), s[1]);
    _cfg_wr32((sp + 0x28u), s[0]);
    _cfg_wr32((sp + 0x34u), s[0]);
L_0033dd68:;
    r0 = _cfg_rd32((sp + 0x14cu));
    r4 = 0x0u;
    s[1] = _cfg_rd32((r0 + 0x4u));
    r0 = 0x433d98u;
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x14cu));
    s[17] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[16] = _cfg_rd32(r0);
    s[18] = _cfg_rd32((r0 + 0x8u));
L_0033dd90:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (sp) + (0x98u);
    r5 = (r10) + ((r0 << 2u));
    r2 = r5;
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((r5 + 0x8u), s[0]);
    if (N != V) { goto L_0033dd90; }
    r0 = (r6) + (0x18u);
    r6 = (r6) + (0x10u);
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((sp + 0xecu));
    { u32 _b = r6;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[6] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    r0 = 0x433d98u;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_rd32((r0 + 0x8u));
    r0 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x38u), s[4]);
    _cfg_wr32((sp + 0x2cu), s[4]);
    _cfg_wr32((sp + 0x20u), s[4]);
    _cfg_wr32((sp + 0x14u), s[4]);
    s[0] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[8]));
    s[15] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[7]));
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[0]);
    s[13] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[9]));
    _cfg_wr32((sp + 0x4u), s[13]);
    _cfg_wr32(sp, s[0]);
    r3 = _cfg_rd32((sp + 0x40u));
    s[11] = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_rd32((sp + 0x10u));
    r2 = r3;
    r1 = r2;
    s[12] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32((-_cfg_f32(s[4])));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x24u);
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x30u);
    s[10] = s[1];
    s[7] = s[1];
    s[14] = s[12];
    { u32 _b = r0;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    r0 = r1;
    s[4] = s[10];
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0033df00;
L_0033de98:;
    r1 = _cfg_rd8((r6 + 0x27u));
    r0 = _cfg_rd32((sp + 0x184u));
    r3 = 0x1u;
    r2 = (r1) & (0x2u);
    r12 = (sp) + (0xcu);
    r1 = (r1) & (0x1u);
    r2 = (r2 >> 1u);
    _cfg_wr32((sp + 0x8u), r3);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[2] = s[25];
    r0 = _cfg_rd32((sp + 0x180u));
    _cfg_wr32(sp, r5);
    s[1] = s[16];
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16((r6 + 0x20u));
    r2 = _cfg_rd8((r6 + 0x24u));
    r1 = _cfg_rd32((r8 + 0x14u));
    s[0] = r0;
    r3 = (r6) + (0x10u);
    r2 = (r4) + ((r2 << 5u));
    r12 = _cfg_rd32((r1 + r2));
    r1 = _cfg_rd32((sp + 0x14cu));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r2 = (sp) + (0x58u);
    r0 = r12;
    r0 = __h18_call_00191730(r0, r1, r2, r3);
L_0033df00:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r11, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033d6f4; }
L_0033df0c:;
    sp = (sp) + (0xfcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x0030ca24, 2284)
// Capstone ARM: 571 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_0030ca24() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe1a09000, 0xed2d8b10, 0xe24dd024\n"
        ".word 0xe5907020, 0xe590b004, 0xe590000c, 0xe58d0018\n"
        ".word 0xe1c941d8, 0xe597a0b8, 0xe35a0000, 0x0a00022b\n"
        ".word 0xe2872010, 0xe5970020, 0xe892100c, 0xe2876004\n"
        ".word 0xe597101c, 0xe58d001c, 0xe5d7009c, 0xeddf9ae2\n"
        ".word 0xe58d0020, 0xe59f0384, 0xed979a37, 0xed97aa36\n"
        ".word 0xed97ba00, 0xedd7ba03, 0xec96ca02, 0xe580100c\n"
        ".word 0xe880100c, 0xebfe591f, 0xe59d001c, 0xe3500000\n"
        ".word 0x0a000007, 0xe5990010, 0xe59d101c, 0xe1510000\n"
        ".word 0xca000003, 0xe3a00000, 0xe58d0004, 0xe58d0000\n"
        ".word 0xea000036, 0xe5990010, 0xed9f8acd, 0xe3500000\n"
        ".word 0x1a000015, 0xe5d700bd, 0xe3500000, 0x0a000012\n"
        ".word 0xeeb00a69, 0xedd70a0a, 0xe3a00001, 0xe58d0004\n"
        ".word 0xeef40ac0, 0xeef1fa10, 0xdd990a01, 0xda000008\n"
        ".word 0xe3a00000, 0xebfcfbcd, 0xed971a0a, 0xedd90a01\n"
        ".word 0xee381a41, 0xeef80a60, 0xee200a01, 0xee200a20\n"
        ".word 0xeebd0ac0, 0xed8d0a00, 0xea00001c, 0xeeb00a69\n"
        ".word 0xedd70a0a, 0xe3a00000, 0xe58d0004, 0xeef40ac0\n"
        ".word 0xeef1fa10, 0xda00000a, 0xebfcfbbc, 0xedd71a0a\n"
        ".word 0xedd70a09, 0xed991a05, 0xee781a61, 0xeef80a60\n"
        ".word 0xee200a21, 0xee001a80, 0xed891a05, 0xeeb00a41\n"
        ".word 0xea000004, 0xed970a09, 0xedd90a05, 0xeeb80a40\n"
        ".word 0xee300a80, 0xed890a05, 0xeef00ac0, 0xeefd0ae0\n"
        ".word 0xedcd0a00, 0xeef80ae0, 0xee300a60, 0xed890a05\n"
        ".word 0xe35b0000, 0xe3a06000, 0x9a0001d4, 0xed9ffa95\n"
        ".word 0xeddfea95, 0xeddffa95, 0xeddfda95, 0xed9fea95\n"
        ".word 0xe5940010, 0xe150000a, 0xba000007, 0xe59d001c\n"
        ".word 0xe1a01004, 0xe3500000, 0x13e00001, 0x03e00000\n"
        ".word 0xe5840010, 0xe1a00009, 0xebfcfb77, 0xe5948010\n"
        ".word 0xe3780002, 0x0a0001bc, 0xe3780001, 0x0a00002b\n"
        ".word 0xee008a10, 0xecd40a04, 0xe2060001, 0xe2401001\n"
        ".word 0xe28d0008, 0xeeb80ac0, 0xecc00a04, 0xe5d700e4\n"
        ".word 0xe1100001, 0x0a00015b, 0xeef00a6d, 0xee6a1a00\n"
        ".word 0xed951a02, 0xee011ae0, 0xee610a00, 0xecd51a02\n"
        ".word 0xed951a04, 0xee318a82, 0xee091a40, 0xedd51a03\n"
        ".word 0xee710aa0, 0xed858a00, 0xed950a05, 0xee310a00\n"
        ".word 0xed850a04, 0xeeb00a4e, 0xee20da80, 0xeeb00a4d\n"
        ".word 0xebfea9ca, 0xee608a08, 0xeeb00a4d, 0xedd5aa04\n"
        ".word 0xebfea9e0, 0xee200a08, 0xe59fc18c, 0xeef00a69\n"
        ".word 0xe59d0018, 0xe28c1f42, 0xedcc8a40, 0xedccaa41\n"
        ".word 0xe3100001, 0xec810a02, 0x1a000174, 0xea00013f\n"
        ".word 0xe59d0000, 0xe3500000, 0x0a00018b, 0xe3a00000\n"
        ".word 0xebfcfb5e, 0xeeb01a4f, 0xeeb0da6f, 0xeef00a6d\n"
        ".word 0xeeb08a4e, 0xee601a01, 0xed970a38, 0xee3d2a40\n"
        ".word 0xee210a80, 0xee221a01, 0xee010a20, 0xee200a08\n"
        ".word 0xeef08a40, 0xebfea9c3, 0xee00aa90, 0xe28710c8\n"
        ".word 0xe2060001, 0xecd11a02, 0xe2401001, 0xeeb81ae0\n"
        ".word 0xee610a80, 0xee220a00, 0xedc50a00, 0xee300a60\n"
        ".word 0xeec00a01, 0xedc50a01, 0xe5d700e4, 0xe1100001\n"
        ".word 0xe3a00000, 0x0a000039, 0xebfcfb40, 0xeeb01a40\n"
        ".word 0xed970a35, 0xedd70a34, 0xee7d1a40, 0xee411a00\n"
        ".word 0xee200ae1, 0xe3a00000, 0xed850a02, 0xebfcfb37\n"
        ".word 0xeef00a40, 0xeeb00a6e, 0xeeb0ea48, 0xee200a80\n"
        ".word 0xed850a03, 0xeeb00a68, 0xebfea988, 0xedd70a32\n"
        ".word 0xedd71a33, 0xee01aa10, 0xee600a80, 0xee210a80\n"
        ".word 0xeeb81ac1, 0xedc50a04, 0xee300a60, 0xeec00a01\n"
        ".word 0xedc50a05, 0xeef00a4e, 0xed950a03, 0xed958a00\n"
        ".word 0xee200a20, 0xebfea979, 0xeef00a4e, 0xee60aa08\n"
        ".word 0xed950a03, 0xedd58a04, 0xee200a20, 0xebfea98d\n"
        ".word 0xee200a08, 0xe59f8040, 0xeef00a69, 0xe59d0018\n"
        ".word 0xe2881f42, 0xedc8aa40, 0xedc88a41, 0xe3100001\n"
        ".word 0xec810a02, 0x1a000041, 0xea000011, 0x00000000\n"
        ".word 0x004ea91c, 0x3f8ccccd, 0x40490fdb, 0x40c90fdb\n"
        ".word 0x3f800000, 0x3f000000, 0x4222f983, 0x004ea81c\n"
        ".word 0xe320f000, 0xebfcfb05, 0xeeb01a40, 0xed970a35\n"
        ".word 0xedd70a34, 0xee7d1a40, 0xee411a00, 0xee210aa0\n"
        ".word 0xeaffffc3, 0xe2880d05, 0xedd81a40, 0xedd82a53\n"
        ".word 0xed982a41, 0xed986a57, 0xed983a54, 0xed984a55\n"
        ".word 0xed985a56, 0xe2881c01, 0xec900a03, 0xe1a02008\n"
        ".word 0xedd86a5b, 0xedd83a58, 0xee210a80, 0xee610aa0\n"
        ".word 0xee211a81, 0xee611aa2, 0xedd12a02, 0xedd84a59\n"
        ".word 0xedd85a5a, 0xe2823f45, 0xe2820e11, 0xee020a03\n"
        ".word 0xee420a04, 0xee021a05, 0xee421a06, 0xee020aa3\n"
        ".word 0xee420aa4, 0xee021aa5, 0xee421aa6, 0xec810a04\n"
        ".word 0xed82ba44, 0xedc2ba47, 0xec83ca02, 0xed922a44\n"
        ".word 0xe2822c01, 0xee300a02, 0xed820a00, 0xed900a01\n"
        ".word 0xee300a80, 0xed820a01, 0xed900a02, 0xee310a00\n"
        ".word 0xed820a02, 0xed900a03, 0xee310a80, 0xed820a03\n"
        ".word 0xe2880c01, 0xe890000e, 0xe598010c, 0xe584000c\n"
        ".word 0xe3a00000, 0xe884000e, 0xebfcfac8, 0xedd70a1b\n"
        ".word 0xe59d0020, 0xee3d1a60, 0xe3500002, 0xee001a20\n"
        ".word 0xed851a06, 0x0a000018, 0xe3a00000, 0xebfcfabf\n"
        ".word 0xedd70a26, 0xe59d0020, 0xee3d1a60, 0xe3500001\n"
        ".word 0xee001a20, 0x1d1f0a58, 0xed851a08, 0x1d850a07\n"
        ".word 0x1a000010, 0xe3a00000, 0xebfcfab4, 0xeef00a6e\n"
        ".word 0xe3a00000, 0xee200a20, 0xed850a07, 0xebfcfa82\n"
        ".word 0xe3100001, 0xe320f000, 0x0a000006, 0xed950a08\n"
        ".word 0xeeb10a40, 0xed850a08, 0xea000002, 0xed1f0a6a\n"
        ".word 0xed850a07, 0xed85da08, 0xe59d1004, 0xe3a00000\n"
        ".word 0xec940a04, 0xe3510000, 0xe5840010, 0xe28d0008\n"
        ".word 0xec800a04, 0x0a000053, 0xe3a00000, 0xebfcfa6e\n"
        ".word 0xe1a0100a, 0xe320f000, 0xebfee70b, 0xee011a10\n"
        ".word 0xeeb00a6d, 0xedd50a04, 0xeeb88a41, 0xee291a08\n"
        ".word 0xee211a08, 0xee410a40, 0xedc50a04, 0xedd58a00\n"
        ".word 0xed950a01, 0xeef00a4e, 0xee408a08, 0xedc58a00\n"
        ".word 0xed950a03, 0xee200a20, 0xebfea8e0, 0xeef00a4e\n"
        ".word 0xee20da28, 0xed950a03, 0xedd5aa04, 0xee200a20\n"
        ".word 0xebfea8f4, 0xee200a28, 0xe59d0018, 0xeef00a69\n"
        ".word 0xed88da40, 0xe3100001, 0xedc8aa41, 0xe2880f42\n"
        ".word 0xe2881c01, 0xec800a02, 0x1a000027, 0xe2880d05\n"
        ".word 0xeef01a4d, 0xec900a03, 0xe2882f53, 0xe2880f55\n"
        ".word 0xecd22a02, 0xeeb02a6a, 0xee210a80, 0xee610aa0\n"
        ".word 0xee211a81, 0xee6d1a22, 0xecd03a07, 0xe2882e11\n"
        ".word 0xe1a00002, 0xe2882f45, 0xedd12a02, 0xee020a03\n"
        ".word 0xee420a23, 0xee021a04, 0xee4a1aa4, 0xee020a85\n"
        ".word 0xee420aa5, 0xee021a86, 0xee421aa6, 0xec810a04\n"
        ".word 0xed88ba44, 0xedc8ba47, 0xec82ca02, 0xed902a00\n"
        ".word 0xee300a02, 0xed810a00, 0xed900a01, 0xee300a80\n"
        ".word 0xed810a01, 0xed900a02, 0xee310a00, 0xed810a02\n"
        ".word 0xed900a03, 0xee310a80, 0xed810a03, 0xe1a00001\n"
        ".word 0xeebd0ac8, 0xe891000e, 0xe590000c, 0xe584000c\n"
        ".word 0xe884000e, 0xed840a04, 0xe5942010, 0xe28d3008\n"
        ".word 0xe1a01007, 0xe1a00004, 0xebfcf9d0, 0xed940a06\n"
        ".word 0xedd50a06, 0xe59d0004, 0xee200a20, 0xe3500000\n"
        ".word 0xed840a06, 0xed940a07, 0xedd50a08, 0xee200a20\n"
        ".word 0xed840a07, 0xedd50a07, 0xee300a20, 0xed840a07\n"
        ".word 0x0a000008, 0xe1a01004, 0xe1a00009, 0xebfcf9a3\n"
        ".word 0xe320f000, 0xe320f000, 0xebfd72cd, 0xe5941010\n"
        ".word 0xe0800001, 0xe5840010, 0xe59d0000, 0xe2400001\n"
        ".word 0xe58d0000, 0xea000054, 0xee2a1a00, 0xeef01a6d\n"
        ".word 0xedd50a02, 0xee410a21, 0xee600a80, 0xeafffea2\n"
        ".word 0xeddc0a50, 0xeddc1a40, 0xed9c0a51, 0xed9c1a52\n"
        ".word 0xee610aa0, 0xeddc2a53, 0xee210a80, 0xee211a81\n"
        ".word 0xee611aa2, 0xeddc6a54, 0xed9c2a41, 0xed9c6a55\n"
        ".word 0xeddc4a57, 0xeddc5a56, 0xee420a26, 0xe28c1c01\n"
        ".word 0xee020a06, 0xee021a25, 0xee421a24, 0xed9c5a58\n"
        ".word 0xedd12a02, 0xeddc3a59, 0xe28c0d05, 0xe1a0200c\n"
        ".word 0xee420a85, 0xed904a0b, 0xee020aa3, 0xed903a0a\n"
        ".word 0xee421a84, 0xe2823f45, 0xee021a83, 0xe2820e11\n"
        ".word 0xedc10a00, 0xed810a01, 0xe2811008, 0xec811a02\n"
        ".word 0xed82ba44, 0xedc2ba47, 0xec83ca02, 0xed922a44\n"
        ".word 0xe2822c01, 0xee700a82, 0xedc20a00, 0xedd00a01\n"
        ".word 0xee300a20, 0xed820a01, 0xed900a02, 0xee310a00\n"
        ".word 0xed820a02, 0xed900a03, 0xee310a80, 0xed820a03\n"
        ".word 0xe28c0c01, 0xe28d3008, 0xec900a04, 0xe1a02008\n"
        ".word 0xe1a01007, 0xe1a00004, 0xec840a04, 0xebfcf973\n"
        ".word 0xedd40a06, 0xed950a06, 0xe1a01004, 0xe1a00009\n"
        ".word 0xee200a80, 0xed840a06, 0xedd40a07, 0xed950a08\n"
        ".word 0xee200a80, 0xed840a07, 0xedd50a07, 0xee300a20\n"
        ".word 0xed840a07, 0xebfcf743, 0xe320f000, 0xe320f000\n"
        ".word 0xebfd7273, 0xe0800008, 0xe5840010, 0xe2866001\n"
        ".word 0xe156000b, 0xe2855024, 0xe2844028, 0x3afffe2f\n"
        ".word 0xe28dd024, 0xecbd8b10, 0xe8bd8ff0\n"
    );
}

// DECOMP_FUNC(0x0031fab0, 2288)
// Capstone ARM: 571 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_0031fab0() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd0ac, 0xe5909040\n"
        ".word 0xe5901034, 0xe5992034, 0xe1510002, 0xda000001\n"
        ".word 0xe3520000, 0x1a00022d, 0xe599204c, 0xe590003c\n"
        ".word 0xe58d2004, 0xe599a038, 0xe5906000, 0xe5900004\n"
        ".word 0xe3520000, 0x0a000225, 0xe5d92055, 0xe3520000\n"
        ".word 0x0a000001, 0xe3510000, 0x0a000060, 0xe3a01000\n"
        ".word 0xe58d1088, 0xe5991050, 0xe58d1084, 0xe5901008\n"
        ".word 0xed9f8af9, 0xe5b14030, 0xe5915008, 0xe5901054\n"
        ".word 0xe3811021, 0xe5801054, 0xe5990058, 0xebfc9cad\n"
        ".word 0xe59f73c8, 0xe5971100, 0xe58d10a8, 0xe5971104\n"
        ".word 0xe58d1044, 0xe5971108, 0xe58d1048, 0xe597010c\n"
        ".word 0xe58d004c, 0xe599005c, 0xebfc9ca2, 0xed9d0a01\n"
        ".word 0xe5971100, 0xed991a11, 0xeef81ac0, 0xeeb80ac0\n"
        ".word 0xedd90a12, 0xe58d1090, 0xe5971104, 0xe35a0000\n"
        ".word 0xe3a08000, 0xe58d1068, 0xe5971108, 0xee211a21\n"
        ".word 0xee601a80, 0xe58d1098, 0xe597010c, 0xe58d0070\n"
        ".word 0xed990a1c, 0xed999a1f, 0xed8d0a1f, 0xeefd0ac1\n"
        ".word 0xeebd0ae1, 0xe5d90054, 0xe58d002c, 0xedcd0a14\n"
        ".word 0xed8d0a08, 0xda0001ed, 0xe59d1004, 0xeef0da48\n"
        ".word 0xee100a10, 0xeddffaca, 0xeddfeaca, 0xed9ffaca\n"
        ".word 0xed9feaca, 0xe0410000, 0xe58d005c, 0xe5967000\n"
        ".word 0xe3770002, 0x0a0001db, 0xe3770001, 0x0a000023\n"
        ".word 0xe59d1004, 0xe1510007, 0xdeb00a6d, 0xd3a00000\n"
        ".word 0xca000063, 0xe3a01000, 0xe0802080, 0xe6bf3f31\n"
        ".word 0xe6bfcf31, 0xe6bfbf31, 0xe0842102, 0xe6bf7f31\n"
        ".word 0xe0851100, 0xed820a00, 0xed820a01, 0xe1a0bc2b\n"
        ".word 0xed820a02, 0xe1a03823, 0xe5c1b000, 0xe1a0c42c\n"
        ".word 0xe5c13001, 0xe2800001, 0xe5c1c002, 0xe3500004\n"
        ".word 0xe5c17003, 0xbaffffea, 0xe59d002c, 0xe3500000\n"
        ".word 0x13e00000, 0x03e00001, 0xe5860000, 0xea0001b9\n"
        ".word 0xe3a01001, 0xe58d1088, 0xe58da084, 0xeaffff9e\n"
        ".word 0xe59d0084, 0xe3500000, 0x0a0001b2, 0xe3a00000\n"
        ".word 0xebfcaf63, 0xeef00a6f, 0xe3a00000, 0xee200a20\n"
        ".word 0xed860a02, 0xebfcaf5e, 0xeef08a4e, 0xedd90a1e\n"
        ".word 0xedd91a1d, 0xe3a00000, 0xee381ae0, 0xee001a20\n"
        ".word 0xee210a21, 0xed860a01, 0xebfcaf28, 0xe3100001\n"
        ".word 0xe320f000, 0x0a000002, 0xed960a01, 0xeeb10a40\n"
        ".word 0xed860a01, 0xeeb00a6d, 0xe3a00000, 0xed860a03\n"
        ".word 0xebfcaf4b, 0xed9d1a1f, 0xedd90a1b, 0xed992a1a\n"
        ".word 0xeef81ac1, 0xee381ae0, 0xe3a00000, 0xee001a20\n"
        ".word 0xee210a02, 0xeec00a21, 0xedc60a04, 0xebfcaf40\n"
        ".word 0xed991a19, 0xedd91a18, 0xe59d0088, 0xee780ac1\n"
        ".word 0xe3500000, 0xe3a00000, 0xee400a01, 0xee210aa0\n"
        ".word 0xed860a05, 0x05860000, 0x0a00000d, 0xebfcaf07\n"
        ".word 0xe59d1004, 0xe320f000, 0xebfe9ba4, 0xe1a00001\n"
        ".word 0xe5861000, 0xe59d107c, 0xebfe98f3, 0xee001a10\n"
        ".word 0xe286100c, 0xecd10a02, 0xeeb80ac0, 0xee410a00\n"
        ".word 0xedc60a03, 0xe59d0084, 0xe2400001, 0xe58d0084\n"
        ".word 0xea000170, 0xeeb01a6d, 0xedd60a01, 0xee007a10\n"
        ".word 0xe59d107c, 0xeef40ac1, 0xeef1fa10, 0xeeb80ac0\n"
        ".word 0xeeb01a6e, 0xee691a00, 0xce410a81, 0xde410ac1\n"
        ".word 0xe1570001, 0xee200a80, 0xedd60a02, 0xee300a80\n"
        ".word 0xaa000003, 0xe286000c, 0xecd00a02, 0xee700a81\n"
        ".word 0xedc60a03, 0xe59f0118, 0xe59fb100, 0xecd00a04\n"
        ".word 0xe28b0c01, 0xe28b1e11, 0xe1a02001, 0xecc00a04\n"
        ".word 0xe28b0c01, 0xecc10a04, 0xe1a01000, 0xedd60a03\n"
        ".word 0xed9b1a40, 0xee211a20, 0xed8b1a40, 0xed9b1a41\n"
        ".word 0xee211a20, 0xed8b1a41, 0xed9b1a42, 0xee211a20\n"
        ".word 0xed8b1a42, 0xed9b1a43, 0xee610a20, 0xedcb0a43\n"
        ".word 0xedd22a03, 0xed9b2a40, 0xecd20a03, 0xe28b2f41\n"
        ".word 0xeeb0da42, 0xecd2ba03, 0xecc00a03, 0xedcb2a43\n"
        ".word 0xedd60a05, 0xed9b1a40, 0xee211a20, 0xed8b1a40\n"
        ".word 0xed9b1a41, 0xee211a20, 0xed8b1a41, 0xed9b1a42\n"
        ".word 0xee211a20, 0xed8b1a42, 0xed9b1a43, 0xee610a20\n"
        ".word 0xedcb0a43, 0xeef00a4f, 0xec91aa03, 0xedd19a03\n"
        ".word 0xee200a20, 0xed8d0a03, 0xebfe5d35, 0xeef08a40\n"
        ".word 0xed9d0a03, 0xebfe5d4c, 0xeef00a48, 0xeeb01a48\n"
        ".word 0xedcb8a40, 0xedcb0a41, 0xed8b0a42, 0xed8b1a43\n"
        ".word 0xedcb8a48, 0xedcb0a49, 0xed8b0a4a, 0xed8b1a4b\n"
        ".word 0xed9b0a42, 0xeddb0a40, 0xea000006, 0x00000000\n"
        ".word 0x004ea81c, 0x40c90fdb, 0x3f000000, 0x4222f983\n"
        ".word 0x3f800000, 0x00472520, 0xed8b0a40, 0xeeb10a60\n"
        ".word 0xe28b0c01, 0xed8b0a42, 0xe8900006, 0xee103a10\n"
        ".word 0xe59bc10c, 0xe28b0e11, 0xe880100e, 0xe28b0c01\n"
        ".word 0xe28b1e12, 0xedcb9a43, 0xec80aa03, 0xe28b0c01\n"
        ".word 0xeddb0a44, 0xed9b0a40, 0xee200a20, 0xed8b0a40\n"
        ".word 0xed9b0a41, 0xeddb0a45, 0xee200a20, 0xed8b0a41\n"
        ".word 0xeddb0a42, 0xed9b0a46, 0xee200a80, 0xed8b0a42\n"
        ".word 0xeddb0a47, 0xed9b0a43, 0xee200a20, 0xed8b0a43\n"
        ".word 0xec912a04, 0xe28b1c01, 0xec900a04, 0xec802a04\n"
        ".word 0xeeb02a4d, 0xe28b0f45, 0xed8b2a44, 0xecc0ba03\n"
        ".word 0xeddb2a44, 0xed9b2a40, 0xe59f03cc, 0xee222a22\n"
        ".word 0xed8b2a40, 0xed9b2a41, 0xeddb2a45, 0xee222a22\n"
        ".word 0xed8b2a41, 0xed9b2a42, 0xeddb2a46, 0xee222a22\n"
        ".word 0xed8b2a42, 0xeddb2a47, 0xed9b2a43, 0xee222a22\n"
        ".word 0xed8b2a43, 0xec912a04, 0xe28b1e12, 0xec812a04\n"
        ".word 0xe28b1c01, 0xec810a04, 0xe28b1e11, 0xec810a04\n"
        ".word 0xec800a04, 0xed840a06, 0xe5901004, 0xe584101c\n"
        ".word 0xe5901008, 0xe5841020, 0xed9b2a44, 0xeeb12a42\n"
        ".word 0xed8b2a44, 0xed9b2a45, 0xeeb12a42, 0xed8b2a45\n"
        ".word 0xed9b2a46, 0xe28b1e11, 0xe28b2e11, 0xeeb12a42\n"
        ".word 0xed8b2a46, 0xec912a04, 0xe28b1c01, 0xec802a04\n"
        ".word 0xed842a09, 0xe5903004, 0xe5843028, 0xe5903008\n"
        ".word 0xe584302c, 0xec810a04, 0xe28b1c01, 0xec820a04\n"
        ".word 0xed9b0a40, 0xeddb0a48, 0xee300a20, 0xed8b0a40\n"
        ".word 0xed9b0a41, 0xeddb0a49, 0xee300a20, 0xed8b0a41\n"
        ".word 0xed9b0a42, 0xeddb0a4a, 0xee300a20, 0xed8b0a42\n"
        ".word 0xed9b0a43, 0xeddb0a4b, 0xee300a20, 0xed8b0a43\n"
        ".word 0xed9b0a44, 0xeeb10a40, 0xed8b0a44, 0xed9b0a45\n"
        ".word 0xeeb10a40, 0xed8b0a45, 0xed9b0a46, 0xeeb10a40\n"
        ".word 0xed8b0a46, 0xec910a04, 0xec800a04, 0xed840a00\n"
        ".word 0xe5901004, 0xe5841004, 0xe5901008, 0xe5841008\n"
        ".word 0xed9b0a44, 0xeddb0a48, 0xe28b1e11, 0xee300a20\n"
        ".word 0xed8b0a44, 0xed9b0a45, 0xeddb0a49, 0xee300a20\n"
        ".word 0xed8b0a45, 0xed9b0a46, 0xeddb0a4a, 0xee300a20\n"
        ".word 0xed8b0a46, 0xed9b0a47, 0xeddb0a4b, 0xee300a20\n"
        ".word 0xed8b0a47, 0xec910a04, 0xec800a04, 0xed840a03\n"
        ".word 0xe5901004, 0xe5841010, 0xe5901008, 0xe59d0050\n"
        ".word 0xe5841014, 0xe1570000, 0xaa000004, 0xee007a90\n"
        ".word 0xed9d0a14, 0xeeb81ac0, 0xeef80ae0, 0xea00000a\n"
        ".word 0xe59d0020, 0xe1500007, 0xaeb00a4e, 0xaa000007\n"
        ".word 0xe59d0004, 0xe59d105c, 0xe0400007, 0xee001a10\n"
        ".word 0xee000a90, 0xeeb81ac0, 0xeef80ae0, 0xee800a81\n"
        ".word 0xe51f02a4, 0xe890100e, 0xe28b0e11, 0xe880100e\n"
        ".word 0xe28b0c01, 0xeddb0a44, 0xee600a80, 0xedcb0a44\n"
        ".word 0xeddb0a45, 0xee600a80, 0xedcb0a45, 0xeddb0a46\n"
        ".word 0xee600a80, 0xedcb0a46, 0xeddb0a47, 0xee200a80\n"
        ".word 0xed8b0a47, 0xeddd0a1a, 0xed9d1a26, 0xeddd1a1c\n"
        ".word 0xed9d0a24, 0xec800a04, 0xed9b0a40, 0xeddb0a44\n"
        ".word 0xee200a20, 0xed8b0a40, 0xed9b0a41, 0xeddb0a45\n"
        ".word 0xee200a20, 0xed8b0a41, 0xed9b0a42, 0xeddb0a46\n"
        ".word 0xee200a20, 0xed8b0a42, 0xeddb0a47, 0xed9b0a43\n"
        ".word 0xee200a20, 0xed8b0a43, 0xebfc9acd, 0xe6bf3f30\n"
        ".word 0xe6bf1f30, 0xe6bf2f30, 0xe1a03c23, 0xe5c53000\n"
        ".word 0xe1a01821, 0xe5c51001, 0xe1a02422, 0xe6bf1f30\n"
        ".word 0xe5c52002, 0xe6bf3f30, 0xe5c51003, 0xe6bf1f30\n"
        ".word 0xe6bf2f30, 0xe1a03c23, 0xe1a01821, 0xe5c53004\n"
        ".word 0xe6bfcf30, 0xe1a02422, 0xe5c51005, 0xe5c52006\n"
        ".word 0xe5c5c007, 0xe28d1044, 0xeddd1a2a, 0xe28b0f41\n"
        ".word 0xec910a03, 0xedcb1a40, 0xec800a03, 0xe28b0e11\n"
        ".word 0xe28bbc01, 0xedd00a00, 0xed9b0a00, 0xee200a20\n"
        ".word 0xed8b0a00, 0xed9b0a01, 0xedd00a01, 0xee200a20\n"
        ".word 0xed8b0a01, 0xed9b0a02, 0xedd00a02, 0xee200a20\n"
        ".word 0xed8b0a02, 0xedd00a03, 0xed9b0a03, 0xee200a20\n"
        ".word 0xed8b0a03, 0xebfc9a9e, 0xe6bf3f30, 0xe6bfcf30\n"
        ".word 0xe6bfbf30, 0xe1a03c23, 0xe5c53008, 0xe1a0c82c\n"
        ".word 0xe5c5c009, 0xe6bf2f30, 0xe1a0b42b, 0xe5c5b00a\n"
        ".word 0xe6bfcf30, 0xe5c5200b, 0xe6bf1f30, 0xe6bf2f30\n"
        ".word 0xe1a0cc2c, 0xe1a01821, 0xe5c5c00c, 0xe6bf3f30\n"
        ".word 0xe1a02422, 0xe5c5100d, 0xe5c5200e, 0xe2870001\n"
        ".word 0xe5c5300f, 0xe5860000, 0xe2888001, 0xe158000a\n"
        ".word 0xe2866018, 0xe2844030, 0xe2855010, 0xbafffe1a\n"
        ".word 0xe28dd0ac, 0xecbd8b10, 0xe8bd8ff0, 0x00472550\n"
    );
}

// DECOMP_FUNC(0x002e5c18, 2340)
// Capstone ARM: 585 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_002e5c18() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe1a09000, 0xed2d8b10, 0xe24dd084\n"
        ".word 0xe5908020, 0xe590b004, 0xe590000c, 0xe58d0048\n"
        ".word 0xe598a0b8, 0xe599401c, 0xe5995018, 0xe35a0000\n"
        ".word 0x0a000238, 0xe5980020, 0xeddf8ab5, 0xe58d0080\n"
        ".word 0xe5d8009c, 0xe58d0064, 0xe598000c, 0xed98aa39\n"
        ".word 0xedd8aa38, 0xec98ba03, 0xe58d0010, 0xe59d0080\n"
        ".word 0xe3500000, 0x0a000007, 0xe5990010, 0xe59d1080\n"
        ".word 0xe1510000, 0xca000003, 0xe3a00000, 0xe58d007c\n"
        ".word 0xe58d0078, 0xea000036, 0xe5990010, 0xed9f8aa1\n"
        ".word 0xe3500000, 0x1a000015, 0xe5d800bd, 0xe3500000\n"
        ".word 0x0a000012, 0xeeb00a68, 0xedd80a0a, 0xe3a00001\n"
        ".word 0xe58d007c, 0xeef40ac0, 0xeef1fa10, 0xd58db078\n"
        ".word 0xda000027, 0xe3a00000, 0xebfd9757, 0xed981a0a\n"
        ".word 0xedd90a01, 0xee381a41, 0xeef80a60, 0xee200a01\n"
        ".word 0xee200a20, 0xeebd0ac0, 0xed8d0a1e, 0xea00001c\n"
        ".word 0xeeb00a68, 0xedd80a0a, 0xe3a00000, 0xe58d007c\n"
        ".word 0xeef40ac0, 0xeef1fa10, 0xda00000a, 0xebfd9746\n"
        ".word 0xe2880024, 0xedd90a05, 0xec901a02, 0xeeb81a41\n"
        ".word 0xee781a61, 0xee200a21, 0xee410a00, 0xedc90a05\n"
        ".word 0xeeb00a60, 0xea000004, 0xed980a09, 0xedd90a05\n"
        ".word 0xeeb80a40, 0xee300a80, 0xed890a05, 0xeef00ac0\n"
        ".word 0xeefd0ae0, 0xedcd0a1e, 0xeef80ae0, 0xee300a60\n"
        ".word 0xed890a05, 0xe35b0000, 0xe3a06000, 0x9a0001e9\n"
        ".word 0xeeb0da68, 0xeddffa68, 0xeddfda68, 0xed9ffa68\n"
        ".word 0xeddfea68, 0xed9fea68, 0xe5950010, 0xe150000a\n"
        ".word 0xba000007, 0xe59d0080, 0xe1a01005, 0xe3500000\n"
        ".word 0x13e00001, 0x03e00000, 0xe5850010, 0xe1a00009\n"
        ".word 0xebfd9700, 0xe5957010, 0xe3770002, 0x0a0001d0\n"
        ".word 0xe3770001, 0x0a00005a, 0xee007a10, 0xe895000f\n"
        ".word 0xe28dc068, 0xeef00a6e, 0xe88c000f, 0xeeb80ac0\n"
        ".word 0xe2840020, 0xed942a07, 0xec901a02, 0xee6a2a80\n"
        ".word 0xee4a1a40, 0xee022aa0, 0xedc41a09, 0xedd40a05\n"
        ".word 0xedd41a06, 0xee700aa1, 0xee220a00, 0xedc40a05\n"
        ".word 0xee319a00, 0xed940a03, 0xebfd8a06, 0xed940a04\n"
        ".word 0xe320f000, 0xebfd89eb, 0xe320f000, 0xe320f000\n"
        ".word 0xebfd897d, 0xeeb00a4e, 0xed948a05, 0xee69ca00\n"
        ".word 0xeeb00a6c, 0xebff4550, 0xee609a08, 0xeeb09a4d\n"
        ".word 0xeeb00a6c, 0xebff4566, 0xee200a08, 0xe59f20cc\n"
        ".word 0xe59d0048, 0xe2821c01, 0xedc29a40, 0xed829a41\n"
        ".word 0xe3100001, 0xe2820d05, 0xed820a42, 0xedc28a43\n"
        ".word 0xedd21a50, 0xed920a40, 0xed923a51, 0xedd24a52\n"
        ".word 0xed926a53, 0xee601a21, 0xee203a03, 0xee604a24\n"
        ".word 0xee200a06, 0xed922a54, 0xedd20a41, 0xedd23a55\n"
        ".word 0xed925a56, 0xedd26a57, 0xedd22a58, 0xee401a82\n"
        ".word 0xee003aa3, 0xee404a85, 0xee000aa6, 0xed911a02\n"
        ".word 0xed904a09, 0xedd05a0a, 0xed907a0b, 0xe2823c01\n"
        ".word 0xe1a0e003, 0xee411a22, 0xee013a04, 0xee414a25\n"
        ".word 0xee010a07, 0xedc11a00, 0xed813a01, 0xedc14a02\n"
        ".word 0xed810a03, 0xed930a02, 0xecde0a02, 0x0a00015b\n"
        ".word 0xea00015e, 0x00000000, 0x3f8ccccd, 0x40000000\n"
        ".word 0x40490fdb, 0x3f800000, 0x3f000000, 0x4222f983\n"
        ".word 0x004ea81c, 0xe59d0078, 0xe3500000, 0x0a000170\n"
        ".word 0xe3a00000, 0xebfd96b8, 0xeeb09a4f, 0xedd80a33\n"
        ".word 0xedd81a32, 0xe3a00000, 0xee391a60, 0xee001a20\n"
        ".word 0xee218a21, 0xebfd96b0, 0xedd80a35, 0xed982a34\n"
        ".word 0xee01aa10, 0xee791a60, 0xed848a05, 0xe3a00000\n"
        ".word 0xeeb81ac1, 0xee401a20, 0xee210a82, 0xee300a48\n"
        ".word 0xeec00a01, 0xedc40a06, 0xebfd96a3, 0xedd80a37\n"
        ".word 0xedd81a36, 0xe3a00000, 0xee391a60, 0xee001a20\n"
        ".word 0xee210a21, 0xed840a07, 0xebfd969b, 0xeddf0af5\n"
        ".word 0xeeb09a4d, 0xe3a00000, 0xee200a20, 0xed840a08\n"
        ".word 0xed849a09, 0xebfd9694, 0xeef09a6e, 0xeef0ca6f\n"
        ".word 0xe3a00000, 0xee300a69, 0xee200a2c, 0xee200a2d\n"
        ".word 0xed840a03, 0xebfd968c, 0xee300a69, 0xee200a2c\n"
        ".word 0xee200a2d, 0xed840a04, 0xed940a03, 0xebfd8989\n"
        ".word 0xed940a04, 0xe320f000, 0xebfd896e, 0xe320f000\n"
        ".word 0xe320f000, 0xebfd8900, 0xeef0ca4e, 0xed940a08\n"
        ".word 0xee200a2c, 0xebff44d4, 0xee609a08, 0xed940a08\n"
        ".word 0xee200a2c, 0xebff44ea, 0xee200a08, 0xe51f7124\n"
        ".word 0xe59d0048, 0xe2871c01, 0xedc79a40, 0xed879a41\n"
        ".word 0xe3100001, 0xed870a42, 0xedc78a43, 0xedd71a50\n"
        ".word 0xed970a40, 0xed973a51, 0xedd74a52, 0xed976a53\n"
        ".word 0xee601a21, 0xee203a03, 0xee604a24, 0xee200a06\n"
        ".word 0xed972a54, 0xedd70a41, 0xedd73a55, 0xed975a56\n"
        ".word 0xedd76a57, 0xedd72a58, 0xee401a82, 0xee003aa3\n"
        ".word 0xee404a85, 0xee000aa6, 0xed911a02, 0xed974a59\n"
        ".word 0xedd75a5a, 0xed977a5b, 0xee411a22, 0xee013a04\n"
        ".word 0xee414a25, 0xee010a07, 0xedc11a00, 0xed813a01\n"
        ".word 0xedc14a02, 0xed810a03, 0x1a000020, 0xeef00a4b\n"
        ".word 0xe59d3010, 0xeeb00a6b, 0xeeb01a4c, 0xe1a00007\n"
        ".word 0xedc40a00, 0xeef00a6b, 0xe2800c01, 0xe2871e11\n"
        ".word 0xedc40a01, 0xeef00a4c, 0xedc40a02, 0xeef00a4b\n"
        ".word 0xedc70a44, 0xed870a45, 0xed871a46, 0xe587311c\n"
        ".word 0xed900a00, 0xedd70a44, 0xee300a20, 0xed800a00\n"
        ".word 0xed900a01, 0xedd70a45, 0xee300a20, 0xed800a01\n"
        ".word 0xed900a02, 0xedd70a46, 0xee300a20, 0xed800a02\n"
        ".word 0xedd10a03, 0xed900a03, 0xee300a20, 0xed800a03\n"
        ".word 0xe2870c01, 0xe890000e, 0xe597010c, 0xe585000c\n"
        ".word 0xe3a00000, 0xe885000e, 0xebfd9627, 0xeeb08a4f\n"
        ".word 0xedd80a1b, 0xe59d0064, 0xe3500002, 0xee381a60\n"
        ".word 0xee001a20, 0xed841a0a, 0x0a000018, 0xe3a00000\n"
        ".word 0xebfd961d, 0xedd80a26, 0xe59d0064, 0xee381a60\n"
        ".word 0xe3500001, 0xee001a20, 0x1eb00a49, 0xed841a0c\n"
        ".word 0x1d840a0b, 0x1a000010, 0xe3a00000, 0xebfd9612\n"
        ".word 0xeddf0a6d, 0xe3a00000, 0xee200a20, 0xed840a0b\n"
        ".word 0xebfd95e0, 0xe3100001, 0xe320f000, 0x0a000006\n"
        ".word 0xed940a0c, 0xeeb10a40, 0xed840a0c, 0xea000002\n"
        ".word 0xeeb00a49, 0xed840a0b, 0xed848a0c, 0xe895500c\n"
        ".word 0xe3a00000, 0xe59d107c, 0xe5850010, 0xe28d0068\n"
        ".word 0xe3510000, 0xe880500c, 0x0a000070, 0xe3a00000\n"
        ".word 0xebfd95cc, 0xe1a0100a, 0xe320f000, 0xebff8269\n"
        ".word 0xee001a10, 0xeeb01a6e, 0xedd40a09, 0xeeb88a40\n"
        ".word 0xee2a0a08, 0xee200a08, 0xee400a41, 0xedc40a09\n"
        ".word 0xedd49a05, 0xed940a06, 0xee409a08, 0xedc49a05\n"
        ".word 0xed940a08, 0xee200a2c, 0xebff443f, 0xee600a29\n"
        ".word 0xedcd0a08, 0xed940a08, 0xee200a2c, 0xebff4454\n"
        ".word 0xee200a29, 0xe59d0048, 0xeddd0a08, 0xe2873c01\n"
        ".word 0xedc70a40, 0xed879a41, 0xe3100001, 0xe2870d05\n"
        ".word 0xe2871c01, 0xed870a42, 0xedc78a43, 0xedd72a40\n"
        ".word 0xed977a53, 0xed970a41, 0xed976a57, 0xed973a54\n"
        ".word 0xed974a55, 0xed975a56, 0xedd30a02, 0xedd76a5b\n"
        ".word 0xedd73a58, 0xedd74a59, 0xedd75a5a, 0xec901a03\n"
        ".word 0xee221a81, 0xee621aa1, 0xee222a82, 0xee622a87\n"
        ".word 0xee001a03, 0xee401a04, 0xee002a05, 0xee402a06\n"
        ".word 0xee001aa3, 0xee401aa4, 0xee002aa5, 0xee402aa6\n"
        ".word 0xec831a04, 0x1a000026, 0xe1a02001, 0xe2820004\n"
        ".word 0xed923a00, 0xeddd0a04, 0xed920a03, 0xe2871f45\n"
        ".word 0xec902a02, 0xe1a0c002, 0xed873a44, 0xed870a47\n"
        ".word 0xeeb00a4b, 0xec812a02, 0xeef01a4c, 0xeeb01a6b\n"
        ".word 0xe2873e11, 0xed8c0a00, 0xedcc0a03, 0xe28cc004\n"
        ".word 0xe2872c01, 0xec8c1a02, 0xed970a40, 0xedd70a44\n"
        ".word 0xee300a20, 0xea000001, 0x3fc90fdb, 0x40c90fdb\n"
        ".word 0xed870a40, 0xed970a41, 0xedd70a45, 0xee300a20\n"
        ".word 0xed870a41, 0xed920a02, 0xedd30a02, 0xee300a20\n"
        ".word 0xed820a02, 0xedd30a03, 0xed920a03, 0xee300a20\n"
        ".word 0xed820a03, 0xe2870c01, 0xeebd0ac8, 0xe890000e\n"
        ".word 0xe597010c, 0xee002a90, 0xe585000c, 0xe885000e\n"
        ".word 0xed941a09, 0xee700a81, 0xedc50a01, 0xed850a04\n"
        ".word 0xe5952010, 0xe28d3068, 0xe1a01008, 0xe1a00005\n"
        ".word 0xebfd9511, 0xed950a06, 0xedd40a0a, 0xe59d007c\n"
        ".word 0xee200a20, 0xe3500000, 0xed850a06, 0xed950a07\n"
        ".word 0xedd40a0c, 0xee200a20, 0xed850a07, 0xedd40a0b\n"
        ".word 0xee300a20, 0xed850a07, 0x0a000008, 0xe1a01005\n"
        ".word 0xe1a00009, 0xebfd94e4, 0xe320f000, 0xe320f000\n"
        ".word 0xebfe0e0e, 0xe5951010, 0xe0800001, 0xe5850010\n"
        ".word 0xe59d0078, 0xe2400001, 0xe58d0078, 0xea000020\n"
        ".word 0xecd41a03, 0xee700aa1, 0xee311a02, 0xee300a22\n"
        ".word 0xe28d3068, 0xe1a02007, 0xe1a01008, 0xe1a00005\n"
        ".word 0xedc50a00, 0xedd40a09, 0xee710a20, 0xedc50a01\n"
        ".word 0xed850a02, 0xebfd94e8, 0xedd50a06, 0xed940a0a\n"
        ".word 0xe1a01005, 0xe1a00009, 0xee200a80, 0xed850a06\n"
        ".word 0xedd50a07, 0xed940a0c, 0xee600a80, 0xedc50a07\n"
        ".word 0xed940a0b, 0xee300a80, 0xed850a07, 0xebfd92b8\n"
        ".word 0xe320f000, 0xe320f000, 0xebfe0de8, 0xe0800007\n"
        ".word 0xe5850010, 0xe2866001, 0xe156000b, 0xe2844034\n"
        ".word 0xe2855028, 0x3afffe1b, 0xe28dd084, 0xecbd8b10\n"
        ".word 0xe8bd8ff0\n"
    );
}

// DECOMP_FUNC(0x0036b5b0, 2392)
// Capstone ARM: 598 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_0036b5b0() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff3, 0xe1a06001, 0xe3a0b000, 0xed2d8b02\n"
        ".word 0xe24dd03c, 0xe59d0044, 0xe5909008, 0xe289001c\n"
        ".word 0xe599101c, 0xe3510000, 0x10800001, 0xe5991018\n"
        ".word 0x01a0000b, 0xe080a101, 0xe599101c, 0xe289001c\n"
        ".word 0xe3510000, 0x10817000, 0x01a0700b, 0xe157000a\n"
        ".word 0x0a000071, 0xe5970000, 0xe3500000, 0x10800007\n"
        ".word 0x01a0000b, 0xe3500000, 0x0a000068, 0xe2860048\n"
        ".word 0xe1c040d4, 0xe5971000, 0xe3510000, 0x10818007\n"
        ".word 0x01a0800b, 0xe1540005, 0x0a000010, 0xe5940000\n"
        ".word 0xe5901008, 0xe5b1000c, 0xe3500000, 0x10900001\n"
        ".word 0x0a000008, 0xe5982004, 0xe2881004, 0xe3520000\n"
        ".word 0x10911002, 0x0a000003, 0xebfcfc61, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000001, 0xe2844004, 0xeaffffec\n"
        ".word 0xe5960050, 0xe1540000, 0x0a00004c, 0xe5970000\n"
        ".word 0xe1a0300b, 0xed948a00, 0xe3500000, 0x10803007\n"
        ".word 0xe59d0044, 0xedd38a00, 0xe280501c, 0xe5901024\n"
        ".word 0xe5902020, 0xe5900028, 0xe0412002, 0xe3c01103\n"
        ".word 0xe15101c2, 0xca000036, 0xe3510000, 0x03a04001\n"
        ".word 0x11a04081, 0xe3c00103, 0xe1500004, 0xaa000030\n"
        ".word 0xe5950000, 0xe3500000, 0x0a000034, 0xe595000c\n"
        ".word 0xe2000103, 0xe3500101, 0x1a000030, 0xe5950000\n"
        ".word 0xe1a01184, 0xe5902000, 0xe5923008, 0xe3a02020\n"
        ".word 0xe12fff33, 0xe58d0000, 0xe1c500d4, 0xe3a08000\n"
        ".word 0xe1500001, 0x159d2000, 0x0a00000c, 0xe3520000\n"
        ".word 0x0a000002, 0xec900a02, 0xed820a00, 0xedc20a01\n"
        ".word 0xe2800008, 0xe1500001, 0xe2822008, 0x1afffff6\n"
        ".word 0xe5950008, 0xe5951004, 0xe0400001, 0xe1a081c0\n"
        ".word 0xe5951004, 0xe3510000, 0x0a000004, 0xe5953000\n"
        ".word 0xe5930000, 0xe590200c, 0xe1a00003, 0xe12fff32\n"
        ".word 0xe59d0000, 0xe59d1000, 0xe0800188, 0xe5850008\n"
        ".word 0xe5851004, 0xe595000c, 0xe2000103, 0xe1800004\n"
        ".word 0xe585000c, 0xe5950008, 0xe3500000, 0x1dc08a00\n"
        ".word 0x1d808a01, 0xe5950008, 0xe2800008, 0xe5850008\n"
        ".word 0xe2877004, 0xe157000a, 0x1affff8d, 0xe599102c\n"
        ".word 0xe289002c, 0xe3510000, 0x10800001, 0xe5991028\n"
        ".word 0x01a0000b, 0xe080a101, 0xe599102c, 0xe289002c\n"
        ".word 0xe3510000, 0x10817000, 0x01a0700b, 0xe157000a\n"
        ".word 0x0a000071, 0xe5970000, 0xe3500000, 0x10800007\n"
        ".word 0x01a0000b, 0xe3500000, 0x0a000068, 0xe2860058\n"
        ".word 0xe1c040d4, 0xe5971000, 0xe3510000, 0x10818007\n"
        ".word 0x01a0800b, 0xe1540005, 0x0a000010, 0xe5940000\n"
        ".word 0xe5901008, 0xe5b1000c, 0xe3500000, 0x10900001\n"
        ".word 0x0a000008, 0xe5981004, 0xe2882004, 0xe3510000\n"
        ".word 0x10911002, 0x0a000003, 0xebfcfbe1, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000001, 0xe2844004, 0xeaffffec\n"
        ".word 0xe5960060, 0xe1540000, 0x0a00004c, 0xe5970000\n"
        ".word 0xe1a0300b, 0xed948a00, 0xe3500000, 0x10803007\n"
        ".word 0xe59d0044, 0xedd38a00, 0xe280502c, 0xe5901034\n"
        ".word 0xe5902030, 0xe5900038, 0xe0412002, 0xe3c01103\n"
        ".word 0xe15101c2, 0xca000036, 0xe3510000, 0x03a04001\n"
        ".word 0x11a04081, 0xe3c00103, 0xe1500004, 0xaa000030\n"
        ".word 0xe5950000, 0xe3500000, 0x0a000034, 0xe595000c\n"
        ".word 0xe2000103, 0xe3500101, 0x1a000030, 0xe5950000\n"
        ".word 0xe1a01184, 0xe5902000, 0xe5923008, 0xe3a02020\n"
        ".word 0xe12fff33, 0xe58d0008, 0xe1c500d4, 0xe3a08000\n"
        ".word 0xe1500001, 0x159d2008, 0x0a00000c, 0xe3520000\n"
        ".word 0x0a000002, 0xec900a02, 0xed820a00, 0xedc20a01\n"
        ".word 0xe2800008, 0xe1500001, 0xe2822008, 0x1afffff6\n"
        ".word 0xe5950008, 0xe5951004, 0xe0400001, 0xe1a081c0\n"
        ".word 0xe5951004, 0xe3510000, 0x0a000004, 0xe5953000\n"
        ".word 0xe5930000, 0xe590200c, 0xe1a00003, 0xe12fff32\n"
        ".word 0xe59d0008, 0xe59d1008, 0xe0800188, 0xe5850008\n"
        ".word 0xe5851004, 0xe595000c, 0xe2000103, 0xe1800004\n"
        ".word 0xe585000c, 0xe5950008, 0xe3500000, 0x1dc08a00\n"
        ".word 0x1d808a01, 0xe5950008, 0xe2800008, 0xe5850008\n"
        ".word 0xe2877004, 0xe157000a, 0x1affff8d, 0xe3a00000\n"
        ".word 0xe58d0030, 0xe5991024, 0xe2890024, 0xe3510000\n"
        ".word 0x10800001, 0xe5991020, 0x01a0000b, 0xe0800101\n"
        ".word 0xe58d001c, 0xe5b90024, 0xe59d101c, 0xe3500000\n"
        ".word 0x10800009, 0x01a0000b, 0xe1500001, 0x11a0a00b\n"
        ".word 0xe58d0010, 0x0a000137, 0xe59d0030, 0xe59d1044\n"
        ".word 0xe0802080, 0xe58d2034, 0xe5910010, 0xe0800102\n"
        ".word 0xe590b004, 0xe58ba00c, 0xe58ba010, 0xe59b2018\n"
        ".word 0xe58b201c, 0xe59b1044, 0xe58b1048, 0xe59d0010\n"
        ".word 0xe5901000, 0xe3510000, 0x10812000, 0x01a0200a\n"
        ".word 0xe1a01002, 0xe5b23008, 0xe5911004, 0xe3530000\n"
        ".word 0x10822003, 0x01a0200a, 0xe0829101, 0xe5901000\n"
        ".word 0xe3510000, 0x10800001, 0x01a0000a, 0xe5b01008\n"
        ".word 0xe3510000, 0x10817000, 0x01a0700a, 0xe1570009\n"
        ".word 0x0a000100, 0xe5970000, 0xe3500000, 0x10800007\n"
        ".word 0x01a0000a, 0xe3500000, 0x0a0000f7, 0xe28610a8\n"
        ".word 0xe1c140d4, 0xe5971000, 0xe3510000, 0x10818007\n"
        ".word 0x01a0800a, 0xe1540005, 0x0a000010, 0xe5940000\n"
        ".word 0xe5900008, 0xe5b0100c, 0xe3510000, 0x10900001\n"
        ".word 0x0a000008, 0xe5982004, 0xe2881004, 0xe3520000\n"
        ".word 0x10911002, 0x0a000003, 0xebfcfb39, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000001, 0xe2844004, 0xeaffffec\n"
        ".word 0xe59600b0, 0xe2861098, 0xe1540000, 0x15940000\n"
        ".word 0x158b000c, 0xe1c140d4, 0xe5970000, 0xe3500000\n"
        ".word 0x10808007, 0x01a0800a, 0xe1540005, 0x0a000010\n"
        ".word 0xe5940000, 0xe5901008, 0xe5b1000c, 0xe3500000\n"
        ".word 0x10900001, 0x0a000008, 0xe5981004, 0xe2882004\n"
        ".word 0xe3510000, 0x10911002, 0x0a000003, 0xebfcfb1c\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000001, 0xe2844004\n"
        ".word 0xeaffffec, 0xe59600a0, 0xe1540000, 0x15940000\n"
        ".word 0x158b0010, 0xe2860088, 0xe1c040d4, 0xe5970000\n"
        ".word 0xe3500000, 0x10808007, 0x01a0800a, 0xe1540005\n"
        ".word 0x0a000010, 0xe5940000, 0xe5900008, 0xe5b0100c\n"
        ".word 0xe3510000, 0x10900001, 0x0a000008, 0xe5982004\n"
        ".word 0xe2881004, 0xe3520000, 0x10911002, 0x0a000003\n"
        ".word 0xebfcfaff, 0xe3500000, 0xe320f000, 0x0a000001\n"
        ".word 0xe2844004, 0xeaffffec, 0xe5960090, 0xe1540000\n"
        ".word 0x0a000042, 0xe59b101c, 0xe59b2018, 0xe59b0020\n"
        ".word 0xed948a00, 0xe0411002, 0xe3c02103, 0xe1520141\n"
        ".word 0xe28b5014, 0xca000033, 0xe3520000, 0x03a08001\n"
        ".word 0x11a08082, 0xe3c00103, 0xe1500008, 0xaa00002d\n"
        ".word 0xe5950000, 0xe3500000, 0x0a000030, 0xe595000c\n"
        ".word 0xe2000103, 0xe3500101, 0x1a00002c, 0xe5950000\n"
        ".word 0xe1a01108, 0xe5902000, 0xe5923008, 0xe3a02020\n"
        ".word 0xe12fff33, 0xe58d0000, 0xe1c500d4, 0xe3a04000\n"
        ".word 0xe1500001, 0x159d2000, 0x0a00000a, 0xe3520000\n"
        ".word 0x1d900a00, 0xe2800004, 0x1d820a00, 0xe1500001\n"
        ".word 0xe2822004, 0x1afffff8, 0xe5951008, 0xe5952004\n"
        ".word 0xe0411002, 0xe1a04141, 0xe5951004, 0xe3510000\n"
        ".word 0x0a000003, 0xe5950000, 0xe5902000, 0xe592200c\n"
        ".word 0xe12fff32, 0xe59d0000, 0xed9d0a00, 0xe0800104\n"
        ".word 0xed850a01, 0xe5850008, 0xe595000c, 0xe2000103\n"
        ".word 0xe1800008, 0xe585000c, 0xe5950008, 0xe3500000\n"
        ".word 0x1d808a00, 0xe5950008, 0xe2800004, 0xe5850008\n"
        ".word 0xe2860078, 0xe1c040d4, 0xe5971000, 0xe3510000\n"
        ".word 0x10818007, 0x01a0800a, 0xe1540005, 0x0a000010\n"
        ".word 0xe5940000, 0xe5900008, 0xe5b0100c, 0xe3510000\n"
        ".word 0x10900001, 0x0a000008, 0xe5982004, 0xe2881004\n"
        ".word 0xe3520000, 0x10911002, 0x0a000003, 0xebfcfaa0\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000001, 0xe2844004\n"
        ".word 0xeaffffec, 0xe5960080, 0xe1540000, 0x0a000042\n"
        ".word 0xe59b1048, 0xe59b2044, 0xe59b004c, 0xed948a00\n"
        ".word 0xe0411002, 0xe3c02103, 0xe1520141, 0xe28b5040\n"
        ".word 0xca000033, 0xe3520000, 0x03a08001, 0x11a08082\n"
        ".word 0xe3c00103, 0xe1500008, 0xaa00002d, 0xe5950000\n"
        ".word 0xe3500000, 0x0a000030, 0xe595000c, 0xe2000103\n"
        ".word 0xe3500101, 0x1a00002c, 0xe5950000, 0xe1a01108\n"
        ".word 0xe5902000, 0xe5923008, 0xe3a02020, 0xe12fff33\n"
        ".word 0xe58d0000, 0xe1c500d4, 0xe3a04000, 0xe1500001\n"
        ".word 0x159d2000, 0x0a00000a, 0xe3520000, 0x1d900a00\n"
        ".word 0xe2800004, 0x1d820a00, 0xe1500001, 0xe2822004\n"
        ".word 0x1afffff8, 0xe5951008, 0xe5952004, 0xe0411002\n"
        ".word 0xe1a04141, 0xe5951004, 0xe3510000, 0x0a000003\n"
        ".word 0xe5950000, 0xe5902000, 0xe592200c, 0xe12fff32\n"
        ".word 0xe59d0000, 0xed9d0a00, 0xe0800104, 0xed850a01\n"
        ".word 0xe5850008, 0xe595000c, 0xe2000103, 0xe1800008\n"
        ".word 0xe585000c, 0xe5950008, 0xe3500000, 0x1d808a00\n"
        ".word 0xe5950008, 0xe2800004, 0xe5850008, 0xe2877004\n"
        ".word 0xe1570009, 0x1afffefe, 0xe59d0010, 0xe5901000\n"
        ".word 0xe3510000, 0x10800001, 0xe59d1044, 0x01a0000a\n"
        ".word 0xe5902000, 0xe59d0034, 0xe5911010, 0xe0810100\n"
        ".word 0xe59d1030, 0xe2811001, 0xe58d1030, 0xe5802000\n"
        ".word 0xe59d0010, 0xe59d101c, 0xe2800004, 0xe1500001\n"
        ".word 0xe58d0010, 0x1afffec7, 0xe28dd03c, 0xecbd8b02\n"
        ".word 0xe28dd008, 0xe8bd8ff0\n"
    );
}

// DECOMP_FUNC(0x0034ccc0, 2492)
// Capstone ARM: 620 instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0034ccc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034ccc0");
extern "C" u32 __h18_lift_0034ccc0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x88u);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0034d664; case 1u: goto L_0034cce8; default: break; } }
    goto L_0034d664;
L_0034cce8:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d664; }
    r1 = _cfg_rd32((sp + 0x98u));
    r2 = _cfg_rd16((r1 + 0x40u));
    r1 = _cfg_rd32((r1 + 0x28u));
    r0 = __h18_call_003285f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x98u));
    s[18] = 0x0u;
    s[19] = 0x3f800000u;
    r10 = 0x0u;
    _cfg_wr32((r1 + 0x8u), r0);
    r11 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x4210b0u;
    _cfg_wr32((sp + 0x58u), r0);
    r0 = 0x421ca0u;
    _cfg_wr32((sp + 0x30u), r0);
    r0 = 0x421cd4u;
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = 0x4211b8u;
    _cfg_wr32((sp + 0x3cu), r0);
L_0034cd40:;
    r0 = _cfg_rd32((r11 + 0x24u));
    r5 = (sp) + (0x5cu);
    r0 = _cfg_rd32((r0 + (r10 << 2u)));
    r0 = _cfg_rd32((r0 + 0x8u));
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r1) + (r0); }
    r0 = _cfg_rd32((r11 + 0x4u));
    if (Z) { r4 = 0x0u; }
    _cfg_wr32((sp + 0x74u), r4);
    r0 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r0 + 0x68u); u32 _wb = (r0 + 0x68u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    _cfg_wr32((sp + 0x5cu), r0);
    if (Z) { goto L_0034cdc0; }
    r0 = r4;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034cdc0; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    if (!Z) { goto L_0034cdc4; }
L_0034cdc0:;
    r5 = 0x0u;
L_0034cdc4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d490; }
    r1 = _cfg_rd32((r11 + 0x24u));
    r4 = 0x0u;
    r3 = (r0) & ~(0xffu);
    r3 = (r3) | (r4);
    r1 = _cfg_rd32((r1 + (r10 << 2u)));
    r6 = _cfg_rd32((r5 + 0x18u));
    r3 = (r3) & ~(0xffu);
    r0 = (r3) | (0x1u);
    r1 = _cfg_rd32((r1 + 0x228u));
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x78u), r1);
    r0 = _cfg_rd32((r1 + 0x8u));
    r9 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r8 = r0;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x70u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_0034d420; }
    _cfg_wr32((r0 + 0x4u), r8);
    r0 = (r0 + 0x4u);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r7 + 0xcu), r1);
    r1 = _cfg_rd32((sp + 0x58u));
    s[17] = s[18];
    s[16] = s[19];
    _cfg_wr32(r7, r1);
    _cfg_wr32((r7 + 0x10u), r4);
    _cfg_wr32((r7 + 0x14u), r4);
    _cfg_wr32((r7 + 0x18u), r4);
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = (r7) + (0x4cu);
    r8 = 0x1u;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r7 + 0x1cu), r1);
    _cfg_wr32((r7 + 0x20u), r4);
    _cfg_wr32((r7 + 0x24u), r4);
    _cfg_wr32((r7 + 0x28u), r4);
    r1 = _cfg_rd32((r7 + 0x2cu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r7 + 0x2cu), r1);
    r2 = _cfg_rd32((sp + 0x30u));
    r1 = 0x15555cu;
    _cfg_wr32((r7 + 0x30u), r2);
    r3 = _cfg_rd32((sp + 0x4cu));
    r2 = (r7) + (0x40u);
    _cfg_wr32((r7 + 0x34u), r3);
    _cfg_wr32((r7 + 0x3cu), s[17]);
    _cfg_wr32((r7 + 0x38u), s[17]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r7 + 0x48u), s[16]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r7 + 0x54u), r4);
    _cfg_wr8((r7 + 0x58u), r8);
    _cfg_wr8((r7 + 0x59u), r4);
    _cfg_wr8((r7 + 0x5au), r4);
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32(r7, r0);
    _cfg_wr8((r7 + 0x5bu), r4);
    _cfg_wr8((r7 + 0x5cu), r4);
    _cfg_wr8((r7 + 0x5du), r4);
    _cfg_wr32((r7 + 0x60u), r4);
    _cfg_wr32((r7 + 0x64u), r4);
    _cfg_wr32((r7 + 0x68u), r4);
    r1 = _cfg_rd32((r7 + 0x6cu));
    r0 = (r7) + (0x40u);
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r7 + 0x6cu), r1);
    r1 = _cfg_rd32((sp + 0x20u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    _cfg_wr32((sp + 0x40u), r1);
    _cfg_wr32((r7 + 0x54u), r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r7 + 0x48u), r0);
    _cfg_wr32((r7 + 0x3cu), s[17]);
    _cfg_wr32((r7 + 0x38u), s[17]);
    r0 = _cfg_rd8((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x15555cu; }
    if (Z) { goto L_0034cf34; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x151404u; }
    if (!Z) { goto L_0034cf38; }
L_0034cf34:;
    _cfg_wr32((r7 + 0x4cu), r0);
L_0034cf38:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x58u), r0);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = (r9 << 2u);
    r2 = 0x4u;
    r12 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r12 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    if (Z) { r4 = (r4) | (0x80000000u); }
    r1 = (r4) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0034d0f8; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r12 = (sp) + (0x8u);
    r1 = (r7) + (0x10u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r8);
    r8 = _cfg_rd32((sp + 0x14u));
    r8 = (r8) & (0xc0000000u);
    r8 = (r8) | (r9);
    r8 = (r8) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x14u), r8);
    if (Z) { goto L_0034cfcc; }
    r12 = _cfg_rd32((r1 + 0x4u));
    { u32 _a = (sp + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0xcu), r12);
    r12 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x10u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0x14u), r12);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x8u), r12);
    _cfg_wr32((r1 + 0xcu), r8);
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(r1, s[0]);
L_0034cfcc:;
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0xcu)); }
    _cfg_wr32((sp + 0x10u), r0);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034d008; }
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r0;
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0034d008:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = (r6 << 2u);
    r2 = 0x4u;
    r8 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r8 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x80000000u); }
    r1 = (r4) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0034d0f8; }
    r2 = _cfg_rd32((r7 + 0x4u));
    r1 = (r7) + (0x20u);
    r8 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x20u), r2);
    r2 = _cfg_rd32((sp + 0x2cu));
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    _cfg_wr32((sp + 0x24u), r0);
    r12 = (r2) & (0xc0000000u);
    r2 = (r12) | (r6);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r2);
    if (Z) { goto L_0034d098; }
    r0 = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x24u));
    s[2] = _cfg_rd32((sp + 0x28u));
    s[0] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    s[3] = r2;
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x20u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_0034d098:;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x24u)); }
    _cfg_wr32((sp + 0x28u), r0);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034d0f8; }
    goto L_0034d0d8;
L_0034d0d8:;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32((r1 + 0xcu));
    r1 = r0;
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_0034d0f8:;
    r1 = (r4) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0034d41c; }
    r0 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d41c; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = (r6 << 6u);
    r2 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0034d25c; }
L_0034d12c:;
    r3 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x14u));
    r0 = (r7) + (0x60u);
    r2 = (sp) + (0x8u);
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r3);
    _cfg_wr32((sp + 0x14u), r1);
    if (Z) { goto L_0034d1a0; }
    r2 = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xcu));
    s[2] = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((sp + 0x10u));
    s[1] = r3;
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x14u), r2);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), s[2]);
    _cfg_wr32(r0, s[1]);
L_0034d1a0:;
    r1 = (sp) + (0xcu);
    r2 = 0x1u;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = r0;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { r1 = (r3) - (r0); }
    r3 = (r3) - (r0);
    if (C && !Z) { r1 = (r1 << 25u); }
    r2 = (r2) + (_cfg_asr32(r3, 6u));
    if (C && !Z) { r1 = (r1 >> 31u); }
    if (!C || Z) { r1 = 0x0u; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034d1e4; }
L_0034d1d8:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0034d1d8; }
L_0034d1e4:;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034d208; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0034d208:;
    r0 = _cfg_rd32((r7 + 0x68u));
    r3 = _cfg_rd32((r7 + 0x64u));
    r8 = _cfg_rd32((r5 + 0x18u));
    r0 = (r0) - (r3);
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 6u), N, Z, C, V);
    if (N == V) { goto L_0034d26c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N != V) { r8 = 0x0u; }
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 6u), N, Z, C, V);
    r2 = r8;
    if (N != V) { r1 = (_cfg_asr32(r0, 6u)) - (r2); }
    if (N != V) { r1 = (r1) & (0x1u); }
    if (N == V) { r1 = 0x0u; }
    r1 = (r1) + (r8);
    (void)_cfg_sub_f(r1, _cfg_asr32(r0, 6u), N, Z, C, V);
    if (N == V) { goto L_0034d254; }
L_0034d248:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r0, 6u), N, Z, C, V);
    if (N != V) { goto L_0034d248; }
L_0034d254:;
    r1 = (r3) + ((r2 << 6u));
    goto L_0034d418;
L_0034d25c:;
    r0 = 0x80000000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0034d12c; }
    goto L_0034d41c;
L_0034d26c:;
    r0 = _cfg_rd32((r7 + 0x6cu));
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N == V) { goto L_0034d2a0; }
    r0 = _cfg_rd32((r7 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d298; }
    r0 = _cfg_rd32((r7 + 0x6cu));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0034d2d8; }
L_0034d298:;
    r0 = _cfg_rd32((r7 + 0x6cu));
    r8 = (r0) & ~(0xc0000000u);
L_0034d2a0:;
    { u32 _a = (r7 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r1) - (r0);
    r4 = _cfg_asr32(r0, 6u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { r6 = 0x476634u; }
    if (N != V) { r9 = 0x801u; }
    if (N == V) { goto L_0034d410; }
L_0034d2bc:;
    r1 = _cfg_rd32((r7 + 0x64u));
    r5 = _cfg_add_f(r1, (r4 << 6u), N, Z, C, V);
    if (Z) { goto L_0034d404; }
    r1 = _cfg_rd32(r6);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_0034d3e8; }
    goto L_0034d39c;
L_0034d2d8:;
    r0 = _cfg_rd32((r7 + 0x60u));
    r1 = (r8 << 6u);
    r2 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r4 = (r7) + (0x64u);
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x0u;
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd32(sp); }
    if (Z) { goto L_0034d358; }
L_0034d30c:;
    r6 = r5; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0034d338; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    r3 = (r6) + (0x30u);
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
    r0 = _cfg_rd32((r4 + 0x3cu));
    _cfg_wr32((r6 + 0x3cu), r0);
L_0034d338:;
    r4 = (r4) + (0x40u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    r5 = (r5) + (0x40u);
    if (!Z) { goto L_0034d30c; }
    r1 = _cfg_rd32((r7 + 0x68u));
    r2 = _cfg_rd32((r7 + 0x64u));
    r1 = (r1) - (r2);
    r5 = _cfg_asr32(r1, 6u);
L_0034d358:;
    r1 = _cfg_rd32((r7 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d374; }
    r0 = _cfg_rd32((r7 + 0x60u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0034d374:;
    r0 = _cfg_rd32(sp);
    r2 = (r0) + ((r5 << 6u));
    r1 = r0;
    r0 = (r7) + (0x64u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r7 + 0x6cu));
    r0 = (r0) & (0xc0000000u);
    r1 = (r0) | (r8);
    _cfg_wr32((r7 + 0x6cu), r1);
    goto L_0034d2a0;
L_0034d39c:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034d3e8; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x8u), s[17]);
    _cfg_wr32((r0 + 0xcu), s[17]);
    _cfg_wr32((r0 + 0x10u), s[17]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x1cu), s[17]);
    _cfg_wr32((r0 + 0x20u), s[17]);
    _cfg_wr32((r0 + 0x24u), s[17]);
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = 0x476634u;
    r0 = r0;
L_0034d3e8:;
    r1 = 0x4efd6cu;
    r0 = r5;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), s[16]);
    _cfg_wr32((r5 + 0x34u), s[16]);
    _cfg_wr32((r5 + 0x38u), s[16]);
    _cfg_wr32((r5 + 0x3cu), r9);
L_0034d404:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_0034d2bc; }
L_0034d410:;
    r0 = _cfg_rd32((r7 + 0x64u));
    r1 = (r0) + ((r8 << 6u));
L_0034d418:;
    _cfg_wr32((r7 + 0x68u), r1);
L_0034d41c:;
    r4 = r7;
L_0034d420:;
    r1 = _cfg_rd32((sp + 0x78u));
    r2 = _cfg_rd32(r4);
    r0 = r4;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x24u));
    r3 = _cfg_rd32((r0 + (r10 << 2u)));
    r1 = _cfg_rd32((r3 + 0x228u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d484; }
    { u32 _a = (r3 + 0x28u); u32 _wb = (r3 + 0x28u); r1 = _cfg_rd32(_a); r3 = _wb; }
    r2 = _cfg_rd32((r3 + 0x204u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0034d484; }
    r3 = _cfg_rd32((r1 + 0x10u));
    r12 = _cfg_rd32((r1 + 0xcu));
    r3 = (r3) - (r12);
    (void)_cfg_sub_f(r2, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (N == V) { goto L_0034d484; }
    r3 = _cfg_rd32((r1 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034d484; }
    r2 = (r3) * (r2);
    r1 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r1 + (r2 << 2u)), r4);
L_0034d484:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r0 + 0xcu), r4);
L_0034d490:;
    r0 = _cfg_rd32((r11 + 0x4u));
    r4 = _cfg_rd32((sp + 0x74u));
    r5 = (sp) + (0x60u);
    r1 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r1 + 0x70u); u32 _wb = (r1 + 0x70u); r0 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    _cfg_wr32((sp + 0x60u), r0);
    if (Z) { goto L_0034d4f0; }
    r0 = r4;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034d4f0; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (!Z) { goto L_0034d4f4; }
L_0034d4f0:;
    r0 = 0x0u;
L_0034d4f4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d5e8; }
    r1 = _cfg_rd32((r11 + 0x24u));
    r2 = 0x1u;
    r6 = (sp) + (0x18u);
    r7 = 0x0u;
    r1 = _cfg_rd32((r1 + (r10 << 2u)));
    r5 = _cfg_rd32((r1 + 0x148u));
    r1 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x10u));
    _cfg_wr8((sp + 0x24u), r2);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), r1);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x74u;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = r7; }
    if (Z) { goto L_0034d578; }
    r1 = r4;
    r0 = __h18_call_002a6108(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s((sp + 0x24u));
    r1 = r6;
    _cfg_wr32(sp, r0);
    r0 = r4;
    { u32 _a = (sp + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a5ca4(r0, r1, r2, r3);
L_0034d578:;
    r2 = _cfg_rd32(r4);
    r0 = r4;
    r1 = r5;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x24u));
    r0 = _cfg_rd32((r0 + (r10 << 2u)));
    r1 = _cfg_rd32((r0 + 0x148u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d5dc; }
    r1 = _cfg_rd32((r0 + 0x14cu));
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0034d5dc; }
    r3 = _cfg_rd32((r0 + 0x10u));
    r12 = _cfg_rd32((r0 + 0xcu));
    r3 = (r3) - (r12);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (N == V) { goto L_0034d5dc; }
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034d5dc; }
    r1 = (r3) * (r1);
    r0 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r0 + (r1 << 2u)), r4);
L_0034d5dc:;
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r0 + 0x18u), r4);
L_0034d5e8:;
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0034cd40; }
    r0 = _cfg_rd32((sp + 0x98u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x98u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034d658; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32(r1);
    _cfg_wr8((r1 + 0x1f6u), r0);
    r1 = _cfg_rd32((sp + 0x98u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0x1f6u), r0);
    r1 = _cfg_rd32((sp + 0x98u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr8((r1 + 0x1f6u), r0);
L_0034d658:;
    r1 = _cfg_rd32((sp + 0x98u));
    r0 = 0x2u;
    _cfg_wr32((r1 + 0x2cu), r0);
L_0034d664:;
    sp = (sp) + (0x88u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002e653c, 2496)
// Capstone ARM: 623 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_002e653c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe1a09000, 0xed2d8b10, 0xe24dd0cc\n"
        ".word 0xe5906020, 0xe590b004, 0xe590000c, 0xe58d0064\n"
        ".word 0xe596a0b8, 0xe599401c, 0xe5995018, 0xe35a0000\n"
        ".word 0x0a00025e, 0xe5960020, 0xeddf9af5, 0xe58d00c0\n"
        ".word 0xe5d6009c, 0xeef0ea69, 0xe58d00c4, 0xe2860004\n"
        ".word 0xed96aa3c, 0xedd6aa3b, 0xed96da00, 0xec90ba02\n"
        ".word 0xe596000c, 0xe58d001c, 0xe59d00c0, 0xedd6ca04\n"
        ".word 0xedd6da05, 0xe3500000, 0xe5960018, 0xe58d0088\n"
        ".word 0xed96ca07, 0x0a000007, 0xe5990010, 0xe59d10c0\n"
        ".word 0xe1510000, 0xca000003, 0xe3a00000, 0xe58d00bc\n"
        ".word 0xe58d00b8, 0xea000036, 0xe5990010, 0xed9f8ad9\n"
        ".word 0xe3500000, 0x1a000015, 0xe5d600bd, 0xe3500000\n"
        ".word 0x0a000012, 0xeeb00a69, 0xedd60a0a, 0xe3a00001\n"
        ".word 0xe58d00bc, 0xeef40ac0, 0xeef1fa10, 0xd58db0b8\n"
        ".word 0xda000027, 0xe3a00000, 0xebfd9506, 0xed961a0a\n"
        ".word 0xedd90a01, 0xee381a41, 0xeef80a60, 0xee200a01\n"
        ".word 0xee200a20, 0xeebd0ac0, 0xed8d0a2e, 0xea00001c\n"
        ".word 0xeeb00a69, 0xedd60a0a, 0xe3a00000, 0xe58d00bc\n"
        ".word 0xeef40ac0, 0xeef1fa10, 0xda00000a, 0xebfd94f5\n"
        ".word 0xe2860024, 0xedd90a05, 0xec901a02, 0xeeb81a41\n"
        ".word 0xee781a61, 0xee200a21, 0xee410a00, 0xedc90a05\n"
        ".word 0xeeb00a60, 0xea000004, 0xed960a09, 0xedd90a05\n"
        ".word 0xeeb80a40, 0xee300a80, 0xed890a05, 0xeef00ac0\n"
        ".word 0xeefd0ae0, 0xedcd0a2e, 0xeef80ae0, 0xee300a60\n"
        ".word 0xed890a05, 0xe35b0000, 0xe3a07000, 0x9a000207\n"
        ".word 0xedcdda15, 0xe59d0088, 0xed9ffa9f, 0xeddffa9f\n"
        ".word 0xe58d0038, 0xed8dca0d, 0xe5950010, 0xe150000a\n"
        ".word 0xba000007, 0xe59d00c0, 0xe1a01005, 0xe3500000\n"
        ".word 0x13e00001, 0x03e00000, 0xe5850010, 0xe1a00009\n"
        ".word 0xebfd94af, 0xe5958010, 0xe3780002, 0x0a0001ee\n"
        ".word 0xe3780001, 0x0a000023, 0xee008a10, 0xe895000f\n"
        ".word 0xe28dc0a8, 0xeef00a6f, 0xe88c000f, 0xeeb80ac0\n"
        ".word 0xe2840028, 0xedd42a07, 0xed943a0c, 0xec901a02\n"
        ".word 0xee2a2a80, 0xee421a20, 0xee720a83, 0xee4a0a40\n"
        ".word 0xee210a80, 0xedc40a07, 0xedd41a08, 0xedd40a09\n"
        ".word 0xee310a00, 0xee710aa0, 0xedc40a08, 0xeef00a4f\n"
        ".word 0xee608a20, 0xeeb00a68, 0xebff4306, 0xedd40a08\n"
        ".word 0xed948a07, 0xee209a20, 0xeeb00a68, 0xebff431b\n"
        ".word 0xedd40a08, 0xe59d0064, 0xee608a20, 0xe3100001\n"
        ".word 0x0a00017b, 0xea0001ad, 0xe59d00b8, 0xe3500000\n"
        ".word 0x0a0001c5, 0xe3a00000, 0xebfd949e, 0xe28600cc\n"
        ".word 0xeddf8a63, 0xec901a02, 0xe3a00000, 0xee780ae1\n"
        ".word 0xee400a21, 0xee208a81, 0xebfd9496, 0xedd61a36\n"
        ".word 0xed962a35, 0xee01aa10, 0xee780ae1, 0xed848a08\n"
        ".word 0xe3a00000, 0xeeb81ac1, 0xee400a21, 0xee200a82\n"
        ".word 0xee300a48, 0xeec00a01, 0xedc40a09, 0xebfd9489\n"
        ".word 0xeddf0a50, 0xe3a00000, 0xee200a20, 0xed840a0a\n"
        ".word 0xebfd9484, 0xe28600dc, 0xecd00a02, 0xe3a00000\n"
        ".word 0xee781ac1, 0xee401a01, 0xee210aa0, 0xed840a0b\n"
        ".word 0xebfd947c, 0xed961a3a, 0xedd61a39, 0xee780ac1\n"
        ".word 0xeef08a4f, 0xee400a01, 0xee200aa1, 0xed840a0c\n"
        ".word 0xed940a0a, 0xee200a28, 0xebff42ca, 0xeeb0ea40\n"
        ".word 0xed940a0a, 0xed9f9a32, 0xee200a28, 0xebff42df\n"
        ".word 0xeef08a40, 0xe3a00000, 0xebfd946a, 0xed961a32\n"
        ".word 0xe59f30c4, 0xe59d0064, 0xee201a01, 0xeeb00a4e\n"
        ".word 0xeef00a6e, 0xe2832e11, 0xe2831c01, 0xe283cc01\n"
        ".word 0xe3100001, 0xed841a07, 0xed830a40, 0xed839a41\n"
        ".word 0xedc38a42, 0xedc30a43, 0xed838a44, 0xed838a45\n"
        ".word 0xed838a46, 0xed839a47, 0xedd30a40, 0xed930a44\n"
        ".word 0xee200a80, 0xed830a40, 0xedd30a41, 0xed920a01\n"
        ".word 0xee200a80, 0xed810a01, 0xed910a02, 0xedd20a02\n"
        ".word 0xee200a20, 0xed810a02, 0xedd20a03, 0xed910a03\n"
        ".word 0xee200a20, 0xed810a03, 0xed940a07, 0xed8c0a01\n"
        ".word 0x1a00005a, 0xe2838000, 0xe2882f41, 0xed9d0a22\n"
        ".word 0xe2880c01, 0xec928a02, 0xed98ea40, 0xedd89a43\n"
        ".word 0xea000006, 0x00000000, 0x3f8ccccd, 0x4222f983\n"
        ".word 0x3f000000, 0x3f800000, 0x40c90fdb, 0x004ea81c\n"
        ".word 0xeef00a4d, 0xedc40a00, 0xeef00a4b, 0xedc40a01\n"
        ".word 0xeef00a6b, 0xedc40a02, 0xeef00a6c, 0xedc40a03\n"
        ".word 0xeddd0a15, 0xedc40a04, 0xeddd0a0e, 0xedc40a05\n"
        ".word 0xeddd0a0d, 0xedc40a06, 0xeef00a6c, 0xedc00a00\n"
        ".word 0xedc0da01, 0xed800a02, 0xed80ca03, 0xebfef157\n"
        ".word 0xed88ea40, 0xedc89a43, 0xe2882f41, 0xe2881c01\n"
        ".word 0xec828a02, 0xe2883e11, 0xed980a50, 0xed981a40\n"
        ".word 0xedd81a51, 0xedd80a52, 0xee210a00, 0xedd88a53\n"
        ".word 0xee611a21, 0xee610a20, 0xee211a28, 0xed986a54\n"
        ".word 0xed982a41, 0xedd83a55, 0xedd85a57, 0xedd84a56\n"
        ".word 0xee020a06, 0xed983a58, 0xee421a23, 0xee420a24\n"
        ".word 0xee021a25, 0xedd12a02, 0xed984a59, 0xedd86a5b\n"
        ".word 0xed985a5a, 0xed9d8a07, 0xee020a83, 0xeeb02a4d\n"
        ".word 0xee421a84, 0xee420a85, 0xee021aa6, 0xeeb07b4b\n"
        ".word 0xe2880e11, 0xe2882c01, 0xed810a00, 0xedc11a01\n"
        ".word 0xe2811008, 0xecc10a02, 0xeca32a01, 0xec837a03\n"
        ".word 0xed902a00, 0xee300a02, 0xed820a00, 0xed900a01\n"
        ".word 0xee310a80, 0xed820a01, 0xed900a02, 0xee300a80\n"
        ".word 0xed820a02, 0xed900a03, 0xee310a00, 0xed820a03\n"
        ".word 0xe51f013c, 0xe2801c01, 0xe590010c, 0xe891000e\n"
        ".word 0xe585000c, 0xe3a00000, 0xe885000e, 0xebfd93e1\n"
        ".word 0xedd60a1b, 0xed1f8a5a, 0xe59d00c4, 0xee381a60\n"
        ".word 0xe3500002, 0xee001a20, 0xed841a0d, 0x0d849a0e\n"
        ".word 0x0d848a0f, 0x0a000016, 0xe3a00000, 0xebfd93d5\n"
        ".word 0xedd60a26, 0xe59d00c4, 0xee381a60, 0xe3500001\n"
        ".word 0xee001a20, 0xed841a0f, 0x1d849a0e, 0x1a00000c\n"
        ".word 0xe3a00000, 0xebfd93cb, 0xed5f0a6e, 0xe3a00000\n"
        ".word 0xee200a20, 0xed840a0e, 0xebfd9399, 0xe3100001\n"
        ".word 0xe320f000, 0x0a000002, 0xed940a0f, 0xeeb10a40\n"
        ".word 0xed840a0f, 0xe895110c, 0xe3a00000, 0xe59d10bc\n"
        ".word 0xe5850010, 0xe28d00a8, 0xe3510000, 0xe880110c\n"
        ".word 0x0a000030, 0xe3a00000, 0xebfd9389, 0xe1a0100a\n"
        ".word 0xe320f000, 0xebff8026, 0xee021a90, 0xed940a07\n"
        ".word 0xed942a0c, 0xeeb01a6f, 0xedd41a08, 0xedd40a09\n"
        ".word 0xeeb89a62, 0xeeb08a4f, 0xee6a2a09, 0xee020a09\n"
        ".word 0xee401a89, 0xedd40a0a, 0xee622a89, 0xedc41a08\n"
        ".word 0xee020ac1, 0xed840a07, 0xee200a88, 0xebff41f9\n"
        ".word 0xedd40a08, 0xedd48a07, 0xee200a20, 0xeeb0ea40\n"
        ".word 0xed940a0a, 0xee200a08, 0xebff420c, 0xedd40a08\n"
        ".word 0xe59d0064, 0xee208a20, 0xe3100001, 0x0a00002d\n"
        ".word 0xeeb00a4e, 0xe59f0300, 0xed800a00, 0xedc08a01\n"
        ".word 0xed808a02, 0xedc09a03, 0xe51f02a4, 0xeebd0ac9\n"
        ".word 0xe2801c01, 0xe590010c, 0xe891000e, 0xe585000c\n"
        ".word 0xe885000e, 0xed850a04, 0xe5952010, 0xe28d30a8\n"
        ".word 0xe1a01006, 0xe1a00005, 0xebfd930e, 0xed950a06\n"
        ".word 0xedd40a0d, 0xe59d00bc, 0xee200a20, 0xe3500000\n"
        ".word 0xed850a06, 0xed950a07, 0xedd40a0f, 0xee200a20\n"
        ".word 0xed850a07, 0xedd40a0e, 0xee300a20, 0xed850a07\n"
        ".word 0x0a000008, 0xe1a01005, 0xe1a00009, 0xebfd92e1\n"
        ".word 0xe320f000, 0xe320f000, 0xebfe0c0b, 0xe5951010\n"
        ".word 0xe0800001, 0xe5850010, 0xe59d00b8, 0xe2400001\n"
        ".word 0xe58d00b8, 0xea00008c, 0xeeb00a6c, 0xe51f8348\n"
        ".word 0xe59d1088, 0xed880a40, 0xedc8da41, 0xe5881108\n"
        ".word 0xed88ca43, 0xebfef095, 0xeeb00a4e, 0xed9d3a07\n"
        ".word 0xe2883c01, 0xe2882d05, 0xe1a01003, 0xed880a40\n"
        ".word 0xedc88a41, 0xed888a42, 0xedc89a43, 0xedd11a00\n"
        ".word 0xedd88a53, 0xed914a01, 0xed987a57, 0xed988a54\n"
        ".word 0xed985a55, 0xed986a56, 0xedd13a02, 0xedd27a0b\n"
        ".word 0xedd24a08, 0xedd25a09, 0xedd26a0a, 0xeeb02b4b\n"
        ".word 0xec920a03, 0xe288ce11, 0xe1a0300c, 0xe2888c01\n"
        ".word 0xee210a80, 0xee610aa0, 0xee211a81, 0xee611aa8\n"
        ".word 0xee040a08, 0xee440a05, 0xee041a06, 0xee441a07\n"
        ".word 0xee030aa4, 0xee430aa5, 0xee031aa6, 0xee431aa7\n"
        ".word 0xeef03a4d, 0xec810a04, 0xecec3a01, 0xec8c2a03\n"
        ".word 0xed932a00, 0xee300a02, 0xed880a00, 0xed930a01\n"
        ".word 0xee300a80, 0xed880a01, 0xed930a02, 0xee310a00\n"
        ".word 0xed880a02, 0xed930a03, 0xee310a80, 0xed880a03\n"
        ".word 0xeaffff98, 0xe284100c, 0xe59f014c, 0xec910a04\n"
        ".word 0xec800a04, 0xebfef059, 0xe59f213c, 0xe282c004\n"
        ".word 0xed829a00, 0xedc29a03, 0xe2823040, 0xec8c8a02\n"
        ".word 0xe2821000, 0xedd31a00, 0xed910a00, 0xed933a01\n"
        ".word 0xedd34a02, 0xed936a03, 0xee601a21, 0xee203a03\n"
        ".word 0xee604a24, 0xee200a06, 0xed932a04, 0xedd10a01\n"
        ".word 0xedd33a05, 0xed935a06, 0xedd36a07, 0xe1a00003\n"
        ".word 0xee401a82, 0xee003aa3, 0xee404a85, 0xee000aa6\n"
        ".word 0xedd32a08, 0xed911a02, 0xed904a09, 0xedd05a0a\n"
        ".word 0xed937a0b, 0xe2812000, 0xee411a22, 0xee013a04\n"
        ".word 0xee414a25, 0xee010a07, 0xedc11a00, 0xed813a01\n"
        ".word 0xedc14a02, 0xed810a03, 0xedd29a03, 0xec920a03\n"
        ".word 0xecd41a03, 0xee309a21, 0xee308a82, 0xee718a22\n"
        ".word 0xe285c004, 0xe28d30a8, 0xe1a02008, 0xe1a01006\n"
        ".word 0xe1a00005, 0xed859a00, 0xec8c8a02, 0xebfd9279\n"
        ".word 0xedd50a06, 0xed940a0d, 0xe1a01005, 0xe1a00009\n"
        ".word 0xee200a80, 0xed850a06, 0xed950a07, 0xedd40a0f\n"
        ".word 0xee600a20, 0xedc50a07, 0xed940a0e, 0xee300a80\n"
        ".word 0xed850a07, 0xebfd9049, 0xe320f000, 0xe320f000\n"
        ".word 0xebfe0b79, 0xe0800008, 0xe5850010, 0xe2877001\n"
        ".word 0xe157000b, 0xe2844040, 0xe2855028, 0x3afffdfd\n"
        ".word 0xe28dd0cc, 0xecbd8b10, 0xe8bd8ff0, 0x004ea91c\n"
    );
}

// DECOMP_FUNC(0x00190d48, 2536)
// Capstone ARM: 634 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void ui_func_00190d48() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe3a03006, 0xe3a02010, 0xe59f0324\n"
        ".word 0xe59f1324, 0xed2d8b02, 0xe24ddf4b, 0xe5905004\n"
        ".word 0xe3a00000, 0xe58d000c, 0xe58d0014, 0xe28d0030\n"
        ".word 0xfa04d476, 0xe3a08000, 0xed9f8ac0, 0xeddf8ac0\n"
        ".word 0xe1a04008, 0xe1a0a008, 0xe0857104, 0xe5d70494\n"
        ".word 0xe3500000, 0x0a00004f, 0xe0640184, 0xe0800100\n"
        ".word 0xe0856100, 0xe5d600b9, 0xe3500000, 0x0a000049\n"
        ".word 0xe28d0028, 0xe3a09001, 0xe7c09004, 0xe2860034\n"
        ".word 0xeb04b86b, 0xe1a0b000, 0xe2860034, 0xe1d001f8\n"
        ".word 0xe08b1000, 0xe28d0090, 0xe7801104, 0xe2860034\n"
        ".word 0xeb04b860, 0xe1a0b000, 0xe2860034, 0xe1d001fa\n"
        ".word 0xe08b1000, 0xe28d00a8, 0xe7801104, 0xe2860034\n"
        ".word 0xed900a08, 0xee200a08, 0xe28d30d4, 0xe28d0030\n"
        ".word 0xe0800204, 0xe28d20c4, 0xe28db0cc, 0xeebc0ac0\n"
        ".word 0xee101a10, 0xe201c0ff, 0xe24c1c01, 0xe7c3c004\n"
        ".word 0xe201c8ff, 0xe2016cff, 0xe1a03c21, 0xe1a0c82c\n"
        ".word 0xee003a90, 0xe1a06426, 0xee01ca10, 0xe20110ff\n"
        ".word 0xee016a90, 0xee001a10, 0xeeb82a60, 0xeef80a41\n"
        ".word 0xeeb81a61, 0xeef81a40, 0xee220a28, 0xee600aa8\n"
        ".word 0xee211a28, 0xee611aa8, 0xec800a04, 0xe7c29004\n"
        ".word 0xe7cb9004, 0xe5d70494, 0xe3500012, 0x13500011\n"
        ".word 0x07c2a004, 0x07cba004, 0x0a00000c, 0xe3500007\n"
        ".word 0x1350000a, 0x0a000008, 0xe350000b, 0x1350000c\n"
        ".word 0x0a000005, 0xe350000d, 0x1350000e, 0x0a000002\n"
        ".word 0xe350000f, 0x13500010, 0x1a000000, 0xe7c2a004\n"
        ".word 0xe2888001, 0xea000001, 0xe28d0028, 0xe7c0a004\n"
        ".word 0xe2844001, 0xe3540006, 0xbaffffa6, 0xe3580000\n"
        ".word 0x0a000209, 0xe59f018c, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe5904000, 0xe3a00006, 0xeb04d423, 0xe2844a01\n"
        ".word 0xe2844fab, 0xe5941000, 0xe0842101, 0xe5921008\n"
        ".word 0xe5820008, 0xe5d42018, 0xe3520000, 0x01510000\n"
        ".word 0x0a000002, 0xe594101c, 0xe12fff31, 0xe5c4a018\n"
        ".word 0xe3a04000, 0xe28d8090, 0xe28db0a8, 0xe28d9028\n"
        ".word 0xe7d90004, 0xe3500000, 0x0a00007d, 0xe28d1030\n"
        ".word 0xe0811204, 0xe7987104, 0xe79b6104, 0xe3a00001\n"
        ".word 0xec910a04, 0xe28d10e0, 0xe28d30e0, 0xe28d2c01\n"
        ".word 0xec810a04, 0xe28d1c01, 0xec810a04, 0xe28d10f0\n"
        ".word 0xec810a04, 0xe28d1e11, 0xec810a04, 0xe28d10f0\n"
        ".word 0xe58d0004, 0xe28d0e11, 0xe58da000, 0xeb048470\n"
        ".word 0xe0850104, 0xe5d00494, 0xe3500007, 0x1350000a\n"
        ".word 0x0a00001d, 0xe350000b, 0x1350000c, 0x0a00001a\n"
        ".word 0xe350000d, 0x1350000e, 0x0a000017, 0xe350000f\n"
        ".word 0x13500010, 0x0a000014, 0xe3500011, 0x0a000026\n"
        ".word 0xe3500008, 0x0a00002f, 0xe3500009, 0xe0850004\n"
        ".word 0xe5d004b8, 0x0a000041, 0xe3500000, 0xe3a0000b\n"
        ".word 0xe1a03007, 0xe58d0004, 0xe58d6000, 0x0a000048\n"
        ".word 0xe3a02004, 0xe3a01012, 0xe3a00002, 0xeb04b909\n"
        ".word 0xe320f000, 0xe320f000, 0xea000045, 0xe0850004\n"
        ".word 0xe5d004b8, 0xe3500000, 0x0a00000f, 0xe3a0000b\n"
        ".word 0xe3a02002, 0xe58d0004, 0xe1a03007, 0xe3a01012\n"
        ".word 0xe1a00002, 0xe58d6000, 0xeb04b938, 0xe320f000\n"
        ".word 0xe320f000, 0xea000036, 0x0043da28, 0x0014144c\n"
        ".word 0x437f0000, 0x3b808081, 0x0044ea00, 0xe3a0000b\n"
        ".word 0xe58d0004, 0xe1a03007, 0xe3a02000, 0xe3a01012\n"
        ".word 0xe3a00002, 0xe58d6000, 0xeb04b928, 0xe320f000\n"
        ".word 0xe320f000, 0xea000026, 0xe0850004, 0xe1a03007\n"
        ".word 0xe5d004b8, 0xe58d6000, 0xe3500000, 0xe3a0000b\n"
        ".word 0xe58d0004, 0x0a000006, 0xe3a02005, 0xe3a01012\n"
        ".word 0xe3a00002, 0xeb04b919, 0xe320f000, 0xe320f000\n"
        ".word 0xea000017, 0xe3a02003, 0xe3a01012, 0xe3a00002\n"
        ".word 0xeb04b912, 0xe320f000, 0xe320f000, 0xea000010\n"
        ".word 0xe3500000, 0x1affffcc, 0xe3a0000b, 0xe58d0004\n"
        ".word 0xe1a03007, 0xe3a02006, 0xe3a01012, 0xe3a00002\n"
        ".word 0xe58d6000, 0xeb04b905, 0xe320f000, 0xe320f000\n"
        ".word 0xea000003, 0xe3a02002, 0xe3a01012, 0xe1a00002\n"
        ".word 0xeb04b8c0, 0xe2844001, 0xe3540006, 0xbaffff7b\n"
        ".word 0xe51f00e0, 0xe3a02000, 0xe3a01007, 0xe5904000\n"
        ".word 0xe3a00006, 0xeb04d388, 0xe2844a01, 0xe2844fab\n"
        ".word 0xe5941000, 0xe0842101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d42018, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe594101c, 0xe12fff31, 0xe5c4a018, 0xed9d8a0c\n"
        ".word 0xe3a04000, 0xe7d90004, 0xe3500000, 0x0a000103\n"
        ".word 0xe28d0030, 0xe0800204, 0xe28d1090, 0xed900a00\n"
        ".word 0xe7917104, 0xe28d10a8, 0xeeb48a40, 0xe7916104\n"
        ".word 0xe28d10d4, 0xe7d1a004, 0xeef1fa10, 0x0a000016\n"
        ".word 0xeeb08a40, 0xe2800004, 0xe28d2f47, 0xec900a03\n"
        ".word 0xe3a01001, 0xed8d8a46, 0xed8d8a42, 0xe3a00000\n"
        ".word 0xec820a03, 0xe28d2f43, 0xed8d8a3e, 0xe28d3f46\n"
        ".word 0xec820a03, 0xe28d20fc, 0xed8d8a3a, 0xec820a03\n"
        ".word 0xe28d20ec, 0xec820a03, 0xe28d2f42, 0xe1cd00f0\n"
        ".word 0xe28d10f8, 0xe28d00e8, 0xeb0483c9, 0xe28d00c4\n"
        ".word 0xe28d10cc, 0xe19000d4, 0xe19180d4, 0xe1a0b007\n"
        ".word 0xe3500000, 0x0a0000ca, 0xe0850104, 0xe5d00494\n"
        ".word 0xe3500005, 0x0a00000e, 0xe3500006, 0x0a000015\n"
        ".word 0xe3500001, 0x0a00001c, 0xe3500002, 0x0a000022\n"
        ".word 0xe3500003, 0x0a000028, 0xe3500004, 0x0a000030\n"
        ".word 0xe3500008, 0x0a000036, 0xe3500009, 0x0a0000ab\n"
        ".word 0xea00003f, 0xe0850004, 0xe5d004b8, 0xe3500000\n"
        ".word 0x13a0000a, 0x03a00009, 0xe58d000c, 0xe3a0000f\n"
        ".word 0xe58d0014, 0xea000036, 0xe0850004, 0xe5d004b8\n"
        ".word 0xe3500000, 0x13a00008, 0x03a00007, 0xe58d000c\n"
        ".word 0xe3a00010, 0xe58d0014, 0xea00002d, 0xe0850004\n"
        ".word 0xe5d004b8, 0xe3500000, 0x13a00006, 0x03a00005\n"
        ".word 0xe58d000c, 0xe3a0000b, 0xeafffff5, 0xe0850004\n"
        ".word 0xe5d004b8, 0xe3500000, 0x13a00006, 0x03a00005\n"
        ".word 0xe58d000c, 0xe3a0000c, 0xeaffffed, 0xe0850004\n"
        ".word 0xe5d004b8, 0xe3500000, 0x0a000001, 0xe3a00006\n"
        ".word 0xea000000, 0xe3a00005, 0xe58d000c, 0xe3a0000d\n"
        ".word 0xeaffffe3, 0xe0850004, 0xe5d004b8, 0xe3500000\n"
        ".word 0x13a00006, 0x03a00005, 0xe58d000c, 0xe3a0000e\n"
        ".word 0xeaffffdb, 0xe0850004, 0xe3a01057, 0xe5d004b8\n"
        ".word 0xe3500000, 0x13a00006, 0x03a00005, 0xe58d000c\n"
        ".word 0xe3a0000e, 0xe58d0014, 0xe3a00012, 0xeb04b8c5\n"
        ".word 0xe1d0b0f8, 0xe3a0000c, 0xe58d0004, 0xe59d200c\n"
        ".word 0xe1a0300b, 0xe3a01012, 0xe3a00002, 0xe58d6000\n"
        ".word 0xeb04b820, 0xe0850004, 0xe5d004b8, 0xe3500000\n"
        ".word 0x0a000063, 0xe1a00c2a, 0xee000a10, 0xe20a18ff\n"
        ".word 0xe20a2cff, 0xe1a00821, 0xe1a01422, 0xee011a10\n"
        ".word 0xeef82a40, 0xee000a10, 0xee00aa90, 0xe3a01001\n"
        ".word 0xe3a00000, 0xeef81a41, 0xe28d3f46, 0xeeb82a40\n"
        ".word 0xe28d2f42, 0xee220aa8, 0xeef82a60, 0xee610aa8\n"
        ".word 0xee221a28, 0xed8d0a46, 0xee621aa8, 0xed8d1a47\n"
        ".word 0xedcd0a48, 0xedcd1a49, 0xed8d0a42, 0xed8d1a43\n"
        ".word 0xedcd0a44, 0xedcd1a45, 0xed8d0a3e, 0xed8d1a3f\n"
        ".word 0xedcd0a40, 0xedcd1a41, 0xed8d0a3a, 0xed8d1a3b\n"
        ".word 0xedcd0a3c, 0xedcd1a3d, 0xe1cd00f0, 0xe28d10f8\n"
        ".word 0xe28d00e8, 0xeb04833a, 0xe3a01010, 0xe58d1004\n"
        ".word 0xe58d6000, 0xe59d2014, 0xe1a0300b, 0xe3a01012\n"
        ".word 0xe3a00002, 0xeb04b7eb, 0xe24a0c01, 0xe28d2e12\n"
        ".word 0xe1a01c20, 0xee001a10, 0xe20018ff, 0xe28d30e8\n"
        ".word 0xe1a01821, 0xeeb80a40, 0xee208a28, 0xee001a10\n"
        ".word 0xe2001cff, 0xe20000ff, 0xe1a01421, 0xee000a90\n"
        ".word 0xe28d00f0, 0xeeb80a40, 0xed8d8a3a, 0xeef80a60\n"
        ".word 0xee201a28, 0xee001a10, 0xe3a01001, 0xee600aa8\n"
        ".word 0xeeb80a40, 0xed8d1a3b, 0xed8d8a3e, 0xed8d1a3f\n"
        ".word 0xee200a28, 0xec800a02, 0xe28d0c01, 0xed8d8a42\n"
        ".word 0xed8d1a43, 0xec800a02, 0xe28d0e11, 0xed8d8a46\n"
        ".word 0xed8d1a47, 0xec800a02, 0xe3a00000, 0xec820a02\n"
        ".word 0xe28d20f8, 0xe1cd00f0, 0xe28d1f42, 0xe28d0f46\n"
        ".word 0xeb048307, 0xe320f000, 0xe320f000, 0xea00000c\n"
        ".word 0xe0850004, 0xe5d004b8, 0xe3500000, 0x0affff78\n"
        ".word 0xeaffff75, 0xe3a01010, 0xe58d1004, 0xe58d6000\n"
        ".word 0xe59d2014, 0xe1a0300b, 0xe3a01012, 0xe3a00002\n"
        ".word 0xeb04b7b0, 0xe3580000, 0x0a00000c, 0xe0850104\n"
        ".word 0xe2800b01, 0xe1d009b6, 0xe20000ff, 0xeb056a5b\n"
        ".word 0xe3a0100d, 0xe1a02000, 0xe58d1004, 0xe1a03007\n"
        ".word 0xe3a01012, 0xe3a00002, 0xe58d6000, 0xeb04b7a1\n"
        ".word 0xe2844001, 0xe3540006, 0xbafffef5, 0xe51f755c\n"
        ".word 0xe3a02000, 0xe3a01001, 0xe3a00006, 0xe5974000\n"
        ".word 0xeb04d269, 0xe2844a01, 0xe2844fab, 0xe5941000\n"
        ".word 0xe0842101, 0xe5921008, 0xe5820008, 0xe5d42018\n"
        ".word 0xe3520000, 0x01510000, 0x0a000003, 0xe594101c\n"
        ".word 0xe12fff31, 0xe3a00000, 0xe5c40018, 0xed9d8a0c\n"
        ".word 0xe3a04000, 0xe1a06004, 0xe28d8030, 0xe3a0a001\n"
        ".word 0xe7d90004, 0xe3500000, 0x0a00001e, 0xe0880204\n"
        ".word 0xed900a00, 0xeeb48a40, 0xeef1fa10, 0x0a000014\n"
        ".word 0xeeb08a40, 0xe2800004, 0xe28d1f45, 0xec900a03\n"
        ".word 0xe28d3e11, 0xed8d8a44, 0xed8d8a40, 0xe28d2c01\n"
        ".word 0xec810a03, 0xe28d1f41, 0xed8d8a3c, 0xe28d00e0\n"
        ".word 0xec810a03, 0xe28d10f4, 0xed8d8a38, 0xec810a03\n"
        ".word 0xe28d10e4, 0xec810a03, 0xe28d10f0, 0xe88d0440\n"
        ".word 0xeb0482af, 0xe0640184, 0xe0800100, 0xe0850100\n"
        ".word 0xe2800034, 0xeb04238c, 0xe2844001, 0xe3540006\n"
        ".word 0xbaffffda, 0xe5974000, 0xe3a02000, 0xe3a01007\n"
        ".word 0xe3a00006, 0xeb04d22c, 0xe2844a01, 0xe2844fab\n"
        ".word 0xe5941000, 0xe0842101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d42018, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe594101c, 0xe12fff31, 0xe5c46018, 0xe28ddf4b\n"
        ".word 0xecbd8b02, 0xe8bd8ff0\n"
    );
}

// DECOMP_FUNC(0x002653ac, 2552)
// Capstone ARM: 634 instructions through unconditional pop; 16 trailing data bytes.
extern "C" __attribute__((naked)) void script_vm_func_002653ac() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe59f63fc, 0xed2d8b10, 0xe24ddf71\n"
        ".word 0xe5960000, 0xe3500000, 0x0a00026f, 0xe58d01a8\n"
        ".word 0xe5900a9c, 0xe3500000, 0x0a00026b, 0xeb017f8e\n"
        ".word 0xeddf0af5, 0xeddf8af5, 0xedcd0a32, 0xedcd0a33\n"
        ".word 0xedcd8a34, 0xed9f0af2, 0xedcd0a35, 0xed8d0a36\n"
        ".word 0xedcd8a37, 0xedcd8a3a, 0xe28d10e0, 0xe2802068\n"
        ".word 0xec810a02, 0xe28d1090, 0xed8d0a3b, 0xed8d0a3c\n"
        ".word 0xedcd8a3d, 0xedcd0a22, 0xedcd0a23, 0xe28d40c8\n"
        ".word 0xec810a02, 0xe28d10a0, 0xed8d0a26, 0xed8d0a27\n"
        ".word 0xe28d5088, 0xec810a02, 0xe28010a8, 0xed8d0a2a\n"
        ".word 0xed8d0a2b, 0xed8d0a2c, 0xed8d0a2d, 0xe28d0048\n"
        ".word 0xeb014765, 0xeddd5a17, 0xeddd7a1c, 0xed9d7a1d\n"
        ".word 0xeddd2a16, 0xee25caa7, 0xed9d6a19, 0xe28d1078\n"
        ".word 0xee259a87, 0xed9dfa1a, 0xee62eaa7, 0xecd11a02\n"
        ".word 0xe28d1050, 0xed9d3a18, 0xeddd6a1b, 0xee268a27\n"
        ".word 0xee260a0f, 0xecd13a02, 0xee659a8f, 0xeddd0a21\n"
        ".word 0xe28d1048, 0xee23aa26, 0xed9d1a20, 0xee62ba87\n"
        ".word 0xecd14a02, 0xee63da07, 0xee2cea20, 0xed8d9a47\n"
        ".word 0xedcdea3e, 0xed8d8a40, 0xed8d0a3f, 0xedcd9a31\n"
        ".word 0xed8daa41, 0xe28d1f43, 0xee23ba0f, 0xecc1ba02\n"
        ".word 0xee6bba81, 0xee29da01, 0xee66aa26, 0xee62faa6\n"
        ".word 0xee0dea82, 0xee6eca82, 0xed8d0a2f, 0xedcd9a30\n"
        ".word 0xee4bba20, 0xee0ada20, 0xee2fcaa0, 0xee0aea81\n"
        ".word 0xee49ca81, 0xee6ffa81, 0xeddd9a43, 0xee48ba21\n"
        ".word 0xee08da02, 0xee09ca21, 0xee2e8a24, 0xee2e9aa0\n"
        ".word 0xee4aca21, 0xee69ea82, 0xeddd9a30, 0xee00ca02\n"
        ".word 0xee058a2b, 0xee0d9aa1, 0xed9d0a44, 0xee49eaa0\n"
        ".word 0xee40fa21, 0xed9d0a2f, 0xee038a8c, 0xee009a01\n"
        ".word 0xee4aeaa1, 0xee4bfa02, 0xee048a2c, 0xee048acd\n"
        ".word 0xee058a49, 0xee038aee, 0xee048a6f, 0xeeb48a68\n"
        ".word 0xeef1fa10, 0x0a00008f, 0xee66ca02, 0xee27caa0\n"
        ".word 0xee66baa0, 0xee6fda20, 0xee239a20, 0xee22aaa0\n"
        ".word 0xee67fa82, 0xee678aa1, 0xee63aa21, 0xee22ba82\n"
        ".word 0xee45cae0, 0xeef00a4c, 0xeddf9a7b, 0xee47da61\n"
        ".word 0xee069a41, 0xee06aa61, 0xee46fac1, 0xee470a41\n"
        ".word 0xee4f8a41, 0xedcdca42, 0xee890a88, 0xee268aa1\n"
        ".word 0xee05bae1, 0xee659a81, 0xee631a8a, 0xedcd0a2e\n"
        ".word 0xee25caa0, 0xee64caa0, 0xeef00a6b, 0xee22eaaf\n"
        ".word 0xee65ea28, 0xee0f8a42, 0xee439a42, 0xee470a42\n"
        ".word 0xee43caed, 0xee05eae8, 0xee43eac8, 0xedcd0a07\n"
        ".word 0xeef0ba60, 0xeef00a4c, 0xed9dca07, 0xee44ca68\n"
        ".word 0xee22da8c, 0xee23ca2d, 0xee430a6b, 0xee63baab\n"
        ".word 0xedcdca43, 0xeef0ca49, 0xed9d2a07, 0xee05daed\n"
        ".word 0xee06ca28, 0xeef08a41, 0xed9d1a42, 0xee65da2d\n"
        ".word 0xee44ba2f, 0xee42aae8, 0xee658a09, 0xed9d9a42\n"
        ".word 0xee44da08, 0xee438a81, 0xeeb01a61, 0xee641a0b\n"
        ".word 0xee23bacb, 0xee44dac2, 0xee041a2a, 0xee448a29\n"
        ".word 0xee441ac9, 0xee04bae9, 0xeeb09a6c, 0xee041ac9\n"
        ".word 0xee451a4a, 0xee05ba6a, 0xed8dba06, 0xed9d9a41\n"
        ".word 0xee059ae7, 0xee460a6f, 0xee06da48, 0xee03ea08\n"
        ".word 0xed9d8a40, 0xeddd7a3f, 0xed9d2a31, 0xee038a47\n"
        ".word 0xee427ac7, 0xee022ae6, 0xedddca43, 0xeef09a60\n"
        ".word 0xeddd0a2e, 0xee2cba80, 0xeddd5a3e, 0xee02cae0\n"
        ".word 0xeddd2a47, 0xee65ca08, 0xee2d7a80, 0xee462a66\n"
        ".word 0xee435a4f, 0xee63daa7, 0xee24fa02, 0xee44eaef\n"
        ".word 0xee63fac2, 0xee45ba60, 0xee21aa80, 0xee691a80\n"
        ".word 0xee61aa00, 0xee43caa2, 0xee283a80, 0xee44da25\n"
        ".word 0xee04fae2, 0xee2c6a00, 0xee44fac9, 0xee2b1a80\n"
        ".word 0xeddd8a06, 0xedcd1a12, 0xee6d0a00, 0xee44ca09\n"
        ".word 0xee2e2a00, 0xee44dac8, 0xee05fa67, 0xee6e6a80\n"
        ".word 0xee45fa65, 0xed8d1a13, 0xed8d3a14, 0xee688a80\n"
        ".word 0xee6c2a80, 0xee6d1a80, 0xee2f1a00, 0xee2f0a80\n"
        ".word 0xedcd2a15, 0xed8d6a16, 0xed8dba17, 0xedcdaa18\n"
        ".word 0xedcd1a19, 0xedcd0a1a, 0xed8d7a1b, 0xed8daa1c\n"
        ".word 0xed8d1a1d, 0xea000003, 0x00447060, 0x3f800000\n"
        ".word 0x00000000, 0xbf800000, 0xed8d2a1e, 0xedcd6a1f\n"
        ".word 0xedcd8a20, 0xed8d0a21, 0xed1fda09, 0xe3a01000\n"
        ".word 0xeddd8a1f, 0xe0810081, 0xeddd5a13, 0xe0842100\n"
        ".word 0xeddd6a17, 0xedd20a01, 0xeddd7a1b, 0xed9d5a20\n"
        ".word 0xee688aa0, 0xee655aa0, 0xed9d3a21, 0xed9d9a1e\n"
        ".word 0xed920a02, 0xed921a00, 0xee666aa0, 0xee677aa0\n"
        ".word 0xee093a01, 0xeddd3a14, 0xee458a00, 0xeddd1a15\n"
        ".word 0xed9d6a12, 0xed9d4a18, 0xed9d2a19, 0xed9d7a16\n"
        ".word 0xeddd4a1c, 0xeddd2a1d, 0xed9d8a1a, 0xee461a01\n"
        ".word 0xee435a80, 0xee072a01, 0xee446a00, 0xee482a01\n"
        ".word 0xee447a80, 0xee383a83, 0xe0850100, 0xe2811001\n"
        ".word 0xe3510004, 0xee351aa1, 0xee760a82, 0xee771aa2\n"
        ".word 0xee8d0a03, 0xee211a00, 0xee600a80, 0xee210a80\n"
        ".word 0xed821a00, 0xedc20a01, 0xed820a02, 0xedd00a01\n"
        ".word 0xeddd3a1f, 0xed901a00, 0xed900a02, 0xee235aa0\n"
        ".word 0xed9d7a20, 0xed9d2a21, 0xeddd9a1e, 0xeddd4a13\n"
        ".word 0xed9d9a17, 0xed9d4a1b, 0xeddd1a15, 0xeddd8a12\n"
        ".word 0xed9d3a19, 0xed9d8a16, 0xeddd2a1d, 0xeddd7a1a\n"
        ".word 0xee092a81, 0xee644aa0, 0xee693a20, 0xee244a20\n"
        ".word 0xee481a81, 0xee083a01, 0xee472a81, 0xee075a00\n"
        ".word 0xeddd6a14, 0xed9d6a18, 0xeddd5a1c, 0xee464a80\n"
        ".word 0xee463a00, 0xee054a80, 0xee352a02, 0xee741aa1\n"
        ".word 0xee730a83, 0xee341a22, 0xee8d0a02, 0xee611a80\n"
        ".word 0xee600a80, 0xee210a00, 0xedc01a00, 0xedc00a01\n"
        ".word 0xed800a02, 0xbaffffa5, 0xe28d0088, 0xedddca2a\n"
        ".word 0xec900a03, 0xe28d00c8, 0xecd01a03, 0xe28d0094\n"
        ".word 0xec905a03, 0xee711ac0, 0xee322a60, 0xee722ac1\n"
        ".word 0xee354a40, 0xee764a41, 0xee357ae0, 0xe28d00ec\n"
        ".word 0xee623a84, 0xee626a24, 0xee213a87, 0xee413ae4\n"
        ".word 0xee426ac7, 0xee023a44, 0xed9d7a28, 0xee264aa6\n"
        ".word 0xee034aa3, 0xee034a03, 0xeef14ac4, 0xee8d4a24\n"
        ".word 0xee269a84, 0xeddd6a29, 0xee238a04, 0xee638a84\n"
        ".word 0xee363ae0, 0xee773a40, 0xee3c4ac1, 0xee699a00\n"
        ".word 0xee23aa22, 0xee634a82, 0xee647a21, 0xee489aa0\n"
        ".word 0xee04aa42, 0xee434a61, 0xee437ae2, 0xeddd2a35\n"
        ".word 0xee489a01, 0xee6a1a0a, 0xee471aa7, 0xee441aa4\n"
        ".word 0xeeb12ae1, 0xeecd1a02, 0xed9d2a37, 0xee6aba21\n"
        ".word 0xee67aaa1, 0xee24aaa1, 0xecd03a03, 0xee751a62\n"
        ".word 0xee343ac2, 0xee2bca80, 0xed9d0a36, 0xee355ac0\n"
        ".word 0xee765a42, 0xee637a21, 0xee0acaa0, 0xee740a40\n"
        ".word 0xee0aca01, 0xee331ae2, 0xee20baa5, 0xee216a05\n"
        ".word 0xee03ba45, 0xee417a65, 0xee006ae1, 0xee6b0a0b\n"
        ".word 0xee470aa7, 0xee460a06, 0xeef11ae0, 0xee8d1a21\n"
        ".word 0xee6b0a01, 0xee27fa81, 0xee66ea01, 0xe28d00e0\n"
        ".word 0xe3a04000, 0xeef0fa60, 0xee600aa2, 0xee4f0a00\n"
        ".word 0xee4e0a82, 0xedcd0a6d, 0xed9d3a3a, 0xecd01a02\n"
        ".word 0xee745ac3, 0xee7c2ac3, 0xee730ae1, 0xee361ac2\n"
        ".word 0xee345a42, 0xee370a61, 0xee224aa0, 0xee614a25\n"
        ".word 0xee603a05, 0xee004a65, 0xee424ac5, 0xee413a60\n"
        ".word 0xee240aa4, 0xee040a04, 0xee030aa3, 0xeef10ac0\n"
        ".word 0xee8d1a20, 0xee240a81, 0xee640a01, 0xee231a81\n"
        ".word 0xed8d0a5f, 0xee200a21, 0xedcd0a10, 0xed8d1a61\n"
        ".word 0xee000a82, 0xee010a03, 0xed8d0a6f, 0xe59d01a8\n"
        ".word 0xe5900a9c, 0xe5900004, 0xe3500000, 0xda00009a\n"
        ".word 0xed5fdada, 0xed9fba9b, 0xed9fea9b, 0xeef0ca6d\n"
        ".word 0xe59f0268, 0xe28d5f41, 0xedcdca3e, 0xedcdca3f\n"
        ".word 0xedcdca40, 0xe5900000, 0xe3100001, 0x1a000010\n"
        ".word 0xe59f0248, 0xfa01695f, 0xe3500000, 0xe320f000\n"
        ".word 0x0a00000b, 0xe59f0238, 0xe280100c, 0xed80da00\n"
        ".word 0xedc0ca01, 0xedc0ca02, 0xecc1ca02, 0xedc0ca05\n"
        ".word 0xedc0ca06, 0xe280001c, 0xecc0ca02, 0xe59f020c\n"
        ".word 0xe1a00000, 0xe59f1208, 0xe1a00005, 0xeb008215\n"
        ".word 0xedcdca4a, 0xedcdca4b, 0xedcdca4c, 0xe28d00f8\n"
        ".word 0xe58d003c, 0xe51f0404, 0xe0841204, 0xeef00a4d\n"
        ".word 0xeeb00a6c, 0xe5900000, 0xe080e181, 0xe28e0b02\n"
        ".word 0xe59ecaac, 0xe2800fad, 0xe59e2ab0, 0xee01ca10\n"
        ".word 0xe8900d81, 0xe28e9b02, 0xe2899fb3, 0xe59e1ac8\n"
        ".word 0xee212a20, 0xee012a10, 0xe58d1010, 0xe59e1ad8\n"
        ".word 0xe59e6ad4, 0xe28eeb02, 0xe8990220, 0xe28eefb7\n"
        ".word 0xee612a20, 0xee010a10, 0xe58d11c0, 0xe89e400a\n"
        ".word 0xe28d00fc, 0xee013a90, 0xee213a20, 0xee011a10\n"
        ".word 0xee03ea90, 0xee611aa0, 0xee211a20, 0xee633aa0\n"
        ".word 0xee700a02, 0xee302a22, 0xee702a03, 0xee210a0b\n"
        ".word 0xedcd0a3e, 0xee211a8b, 0xec802a02, 0xe28d0f45\n"
        ".word 0xe59d1010, 0xe58d6120, 0xee631a8b, 0xe8800222\n"
        ".word 0xe28d0f41, 0xe8800d80, 0xe28d0f4b, 0xe59d11c0\n"
        ".word 0xe58d1124, 0xed8d0a4a, 0xec801a02, 0xe59d003c\n"
        ".word 0xebfb9c2c, 0xeddd2a4a, 0xed9d2a4b, 0xed9d1a3e\n"
        ".word 0xeddd0a3f, 0xeef42ac2, 0xeddd1a40, 0xed9d0a4c\n"
        ".word 0xeef1fa10, 0xceb02a62, 0xeeb42ac0, 0xeef1fa10\n"
        ".word 0xceb00a42, 0xee292a01, 0xee200a0e, 0xee082aa0\n"
        ".word 0xee082a21, 0xee322a69, 0xeeb42ac0, 0xeef1fa10\n"
        ".word 0x8a000020, 0xee2b2a81, 0xee0a2aa0, 0xee0a2a21\n"
        ".word 0xee322a4c, 0xeeb42ac0, 0xeef1fa10, 0x8a000019\n"
        ".word 0xeeb02a6f, 0xeddd2a6d, 0xee222a01, 0xee0f2a20\n"
        ".word 0xee0e2aa1, 0xee322a62, 0xeeb42ac0, 0xeef1fa10\n"
        ".word 0x8a000010, 0xed9d2a5f, 0xee221a01, 0xed9d2a10\n"
        ".word 0xee021a20, 0xeddd0a61, 0xee001aa1, 0xeddd0a6f\n"
        ".word 0xee710a60, 0xeef40ac0, 0xeef1fa10, 0x8a000005\n"
        ".word 0xe3a01001, 0xe1a00004, 0xeb000012, 0xe320f000\n"
        ".word 0xe320f000, 0xea000002, 0xe3a01000, 0xe1a00004\n"
        ".word 0xeb00000c, 0xe59d01a8, 0xe2844001, 0xe5900a9c\n"
        ".word 0xe5900004, 0xe1500004, 0xcaffff67, 0xe28ddf71\n"
        ".word 0xecbd8b10, 0xe8bd8ff0, 0x3f000000, 0x3fb504f3\n"
        ".word 0x00476630, 0x004efd48\n"
    );
}

// DECOMP_FUNC(0x002dea00, 2560)
// Capstone ARM: 640 instructions through unconditional pop; 0 trailing data bytes.
extern "C" u32 __h18_lift_002dea00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002dea00");
extern "C" u32 __h18_lift_002dea00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[624];
    _cfg_zero_sp(sp_buf, 624u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 624));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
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
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x1ecu);
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r5 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = (r0 + 0x90u); u32 _wb = (r0 + 0x90u); r11 = _cfg_rd32(_a); r0 = _wb; }
    r9 = _cfg_rd32((r0 + 0x80u));
    (void)_cfg_sub_f(r5, r11, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002dea64; }
    r0 = _cfg_rd8((r4 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002df3f4; }
    r0 = 0x0u;
    r5 = r0;
    _cfg_wr32((r4 + 0x2cu), r0);
L_002dea64:;
    s[0] = r5;
    r2 = (r4) + (0x10u);
    r1 = r4;
    r0 = r9;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_rd32((r4 + 0x20u));
    r0 = __h18_call_0021a0a8(r0, r1, r2, r3);
    r3 = r11;
    r2 = r5;
    r1 = (r4) + (0x54u);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x24u));
    s[0] = 0x3b808081u;
    r1 = r0;
    r0 = 0x4ea81cu;
    r12 = (r2 << 8u);
    lr = (r2 << 16u);
    r3 = (r2 >> 24u);
    r12 = (r12 >> 24u);
    lr = (lr >> 24u);
    s[2] = r3;
    r2 = (r2) & (0xffu);
    s[3] = r12;
    s[4] = lr;
    s[1] = r2;
    r2 = (r0) + (0x110u);
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    r12 = (r1 << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    r12 = (r12 >> 24u);
    lr = (r0) + (0x100u);
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x118u), s[4]);
    _cfg_wr32((r0 + 0x11cu), s[3]);
    s[3] = r12;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r2 = (r1 << 8u);
    r3 = (r2 >> 24u);
    r2 = (r1 >> 24u);
    r1 = (r1) & (0xffu);
    s[1] = r2;
    s[2] = r3;
    s[4] = r1;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x10cu), s[0]);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(lr, s[0]);
    s[0] = _cfg_rd32((lr + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((lr + 0x4u), s[0]);
    s[0] = _cfg_rd32((lr + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((lr + 0x8u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x11cu));
    s[0] = _cfg_rd32((lr + 0xcu));
    r0 = (r0) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((lr + 0xcu), s[0]);
    s[0] = 0x437f0000u;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r1 = (r1) & (0xffu);
    r0 = (r0) | ((r1 << 16u));
    r2 = s[1];
    r3 = s[0];
    r2 = (r2) & (0xffu);
    r3 = (r3) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r3);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r2 = (r1 >> 24u);
    r1 = (r3 >> 16u);
    r3 = (r4) & ~(0xffu);
    r2 = (r2) | (r3);
    r3 = _cfg_rev32(r0);
    r1 = (r1 << 8u);
    r1 = (r1) & (0xff00u);
    r3 = (r3 >> 8u);
    r2 = (r2) & ~(0xff00u);
    r1 = (r1) | (r2);
    r3 = (r3 << 16u);
    r0 = _cfg_rev32(r0);
    r3 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r1 = (r1) | (r3);
    r1 = (r1) & ~(0xff000000u);
    r0 = (r1) | ((r0 << 24u));
    _cfg_wr32((r9 + 0x50u), r0);
    r2 = r11;
    r1 = r5;
    r0 = (r4) + (0x64u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0xc0u));
    r2 = r11;
    r1 = r5;
    s[24] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = (r4) + (0xd0u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[30] = s[0];
    r2 = r11;
    r1 = r5;
    r0 = (r4) + (0xfcu);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[31] = s[0];
    r2 = r11;
    r1 = r5;
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[23] = s[0];
    r0 = _cfg_rd32((r4 + 0x144u));
    s[20] = 0x41800000u;
    s[19] = 0x3d800000u;
    s[25] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002dedb8; }
    r1 = r5;
    r0 = __h18_call_002571c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x144u));
    r1 = (sp) + (0x180u);
    r0 = __h18_call_00256ffc(r0, r1, r2, r3);
    r1 = (sp) + (0x1b0u);
    r10 = _cfg_rd32((sp + 0x194u));
    s[9] = _cfg_rd32((sp + 0x188u));
    s[8] = _cfg_rd32((sp + 0x18cu));
    s[10] = _cfg_rd32((sp + 0x190u));
    r12 = 0x0u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (sp) + (0x198u);
    r5 = r12;
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r1 = (sp) + (0x180u);
    s[7] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    { u32 _b = r1;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    }
    r6 = r12;
    r7 = r12;
    s[23] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x118u), s[2]);
    s[21] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[19]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x1e4u), s[7]);
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x4u), r10);
    s[22] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[19]));
    s[2] = static_cast<u32>(_cfg_f32(s[2]));
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[2];
    r0 = s[3];
    r12 = (r12) | (r1);
    r3 = s[0];
    r1 = s[2];
    r5 = (r5) | (r0);
    r8 = (r6) | (r0);
    r7 = (r7) | (r1);
    r2 = s[1];
    r0 = (r3 << 16u);
    r1 = (r3 << 16u);
    r3 = ((r12) & 0xFFFFu);
    r6 = (r2 << 16u);
    r12 = ((r8) & 0xFFFFu);
    r3 = (r3) | (r6);
    r0 = (r0) | (r12);
    _cfg_wr32((sp + 0x50u), r3);
    r3 = ((r7) & 0xFFFFu);
    _cfg_wr32((sp + 0x130u), r0);
    r0 = (r3) | (r1);
    r5 = ((r5) & 0xFFFFu);
    r1 = (sp) + (0x134u);
    r2 = (r5) | ((r2 << 16u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r10;
    goto L_002deeb0;
L_002dedb8:;
    r0 = _cfg_rd32((r4 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002deeb8; }
    r2 = (sp) + (0x1c4u);
    r1 = r5;
    r0 = __h18_call_00256f18(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x1ccu));
    s[0] = _cfg_rd32((sp + 0x1d0u));
    r0 = 0x0u;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = (r0) | (r0);
    r6 = (sp) + (0x1c4u);
    r7 = ((r2) & 0xFFFFu);
    r1 = r0;
    r5 = r0;
    r3 = (r0) | (r0);
    r12 = (r0 << 16u);
    { u32 _b = r6;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (r7) | ((r0 << 16u));
    r11 = _cfg_rd32((sp + 0x1d4u));
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x118u), s[1]);
    _cfg_wr32((sp + 0x1e4u), s[0]);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[5])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[4])));
    r2 = ((r3) & 0xFFFFu);
    s[17] = s[25];
    _cfg_wr32((r9 + 0x4u), r11);
    r0 = s[0];
    r3 = s[1];
    s[18] = s[17];
    s[0] = r0;
    s[1] = r3;
    r6 = (r5) | (r0);
    r8 = (r1) | (r0);
    r1 = (sp) + (0x130u);
    r2 = (r2) | ((r3 << 16u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r10 = s[1];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_asr32(r10, 5u);
    r7 = s[0];
    s[0] = r0;
    r0 = ((r6) & 0xFFFFu);
    r0 = (r0) | ((r3 << 16u));
    r5 = _cfg_asr32(r7, 5u);
    s[1] = r5;
    r5 = ((r8) & 0xFFFFu);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r12 = (r12) | (r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = r11;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[21] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    s[22] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
L_002deeb0:;
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    goto L_002def60;
L_002deeb8:;
    r1 = (sp) + (0x1b8u);
    r0 = r9;
    r0 = __h18_call_002f8174(r0, r1, r2, r3);
    r5 = (sp) + (0x1b8u);
    r2 = 0x0u;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r7 = (r2) | (r2);
    s[2] = 0x3d000000u;
    r5 = (r2 << 16u);
    r0 = (r0 << 4u);
    r1 = (r1 << 4u);
    s[0] = r0;
    s[1] = r1;
    r6 = (r2) | (r0);
    r3 = (r2) | (r0);
    r0 = (r2) | (r2);
    r12 = (r2 << 16u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = ((r0) & 0xFFFFu);
    r2 = (r1 << 16u);
    s[17] = s[25];
    r7 = ((r7) & 0xFFFFu);
    r3 = ((r3) & 0xFFFFu);
    r0 = (r0) | ((r1 << 16u));
    r6 = ((r6) & 0xFFFFu);
    r5 = (r5) | (r7);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    r2 = (r2) | (r3);
    r1 = (sp) + (0x134u);
    r12 = (r12) | (r6);
    _cfg_wr32((sp + 0x130u), r2);
    _cfg_wr32((sp + 0x50u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    s[18] = s[17];
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[22] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[0] = _cfg_rd32((sp + 0x1b8u));
    _cfg_wr32((sp + 0x118u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1bcu));
    _cfg_wr32((sp + 0x1e4u), s[0]);
L_002def60:;
    s[26] = s[25];
    s[0] = _cfg_rd32((r4 + 0x128u));
    s[20] = _cfg_rd32((r4 + 0x12cu));
    s[19] = _cfg_rd32((r4 + 0x130u));
    s[29] = s[0];
    r0 = _cfg_rd32((r9 + 0x8u));
    _cfg_vcmp_f(s[0], s[26], N, Z, C, V);
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r8 = _cfg_rd32(_a); r0 = _wb; }
    /* vmrs apsr_nzcv, fpscr */
    r10 = _cfg_rd32((r0 + 0xcu));
    if (Z) { _cfg_vcmp_f(s[20], s[26], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002defac; }
    s[25] = s[26];
    _cfg_vcmp_f(s[19], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[27] = s[25]; }
    if (Z) { s[28] = s[25]; }
    if (Z) { goto L_002defdc; }
L_002defac:;
    s[1] = s[29];
    s[2] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[20]) * _cfg_f32(s[20])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[19]) * _cfg_f32(s[19])));
    s[3] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[25] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    s[27] = s[1];
    s[28] = s[0];
L_002defdc:;
    s[2] = 0x3f000000u;
    r0 = (r4) + (0xc8u);
    r5 = (sp) + (0x8u);
    s[3] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0xe8u);
    s[17] = _cfg_u32(_cfg_f32(s[17]) - (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) - (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[22]));
    _cfg_wr32((sp + 0xe0u), s[0]);
    _cfg_wr32((sp + 0xe4u), s[26]);
    _cfg_wr32((sp + 0xf0u), s[26]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((sp + 0xf4u), s[1]);
    _cfg_wr32((sp + 0xf8u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[22]));
    _cfg_wr32((sp + 0xfcu), s[26]);
    r0 = 0x476638u;
    _cfg_wr32((sp + 0x100u), s[0]);
    _cfg_wr32((sp + 0x104u), s[2]);
    _cfg_wr32((sp + 0x108u), s[26]);
    _cfg_wr32((sp + 0x10cu), s[0]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002df0b4; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002df0b4; }
    r0 = 0x4efd9cu;
    s[0] = s[26];
    s[1] = 0x3f800000u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476638u;
    r0 = r0;
L_002df0b4:;
    r1 = 0x4efd9cu;
    r0 = r5;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    s[0] = s[30];
    s[1] = s[31];
    r2 = (sp) + (0x8u);
    r1 = (sp) + (0x1d8u);
    r0 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x1d8u), s[0]);
    _cfg_wr32((sp + 0x1dcu), s[24]);
    _cfg_wr32((sp + 0x1e0u), s[1]);
    r0 = __h18_call_00256ed8(r0, r1, r2, r3);
    s[0] = 0x4222f983u;
    s[17] = s[26];
    s[18] = 0xbf800000u;
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    r1 = (sp) + (0x158u);
    r0 = (sp) + (0x154u);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[21] = 0x3f800000u;
    s[1] = _cfg_rd32((sp + 0x158u));
    s[2] = _cfg_rd32((sp + 0x154u));
    r3 = (sp) + (0x80u);
    s[3] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[1]));
    s[0] = s[1];
    r2 = (sp) + (0x8u);
    r1 = (sp) + (0x60u);
    r0 = r2;
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[21])));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[18]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[17]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x60u), s[0]);
    s[7] = s[3];
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[6] = s[4];
    s[8] = s[5];
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[9] = s[3];
    _cfg_wr32((sp + 0x64u), s[9]);
    _cfg_wr32((sp + 0x68u), s[6]);
    _cfg_wr32((sp + 0x6cu), s[17]);
    _cfg_wr32((sp + 0x70u), s[7]);
    _cfg_wr32((sp + 0x74u), s[1]);
    _cfg_wr32((sp + 0x78u), s[8]);
    _cfg_wr32((sp + 0x7cu), s[17]);
    _cfg_wr32((sp + 0x88u), s[0]);
    _cfg_wr32((sp + 0x8cu), s[17]);
    _cfg_wr32((sp + 0x90u), s[17]);
    _cfg_wr32((sp + 0x94u), s[17]);
    _cfg_wr32((sp + 0x98u), s[17]);
    _cfg_wr32((sp + 0x9cu), s[21]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r6 = (sp) + (0xa0u);
    r7 = (sp) + (0xe0u);
    r11 = 0x4u;
    r5 = 0x0u;
    _cfg_wr32((sp + 0x48u), r1);
L_002df1c8:;
    r1 = _cfg_rd32((sp + 0x48u));
    r2 = r7;
    r0 = r6;
    r0 = __h18_call_00257554(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r11, N, Z, C, V);
    r6 = (r6) + (0x10u);
    r7 = (r7) + (0xcu);
    if (!C) { goto L_002df1c8; }
    r0 = _cfg_rd32((sp + 0x118u));
    r1 = _cfg_rd32((sp + 0x1e4u));
    s[15] = s[27];
    s[18] = s[28];
    r0 = (r0 << 4u);
    s[0] = r0;
    r2 = (r1 << 4u);
    s[1] = r2;
    s[3] = 0x3f000000u;
    s[2] = _cfg_rd32((r4 + 0x138u));
    r0 = _cfg_rd32((sp + 0x50u));
    s[11] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0x134u));
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_rd32((sp + 0x138u));
    r3 = _cfg_rd32((sp + 0x138u));
    r12 = _cfg_rd32((sp + 0x134u));
    r5 = _cfg_rd32((sp + 0x134u));
    r6 = _cfg_rd32((sp + 0x130u));
    r7 = _cfg_rd32((sp + 0x130u));
    s[12] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[3]));
    s[15] = _cfg_u32(_cfg_f32(s[15]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    r0 = ((r0) & 0xFFFFu);
    r2 = ((r2) & 0xFFFFu);
    r12 = ((r12) & 0xFFFFu);
    r6 = ((r6) & 0xFFFFu);
    r1 = (r1 >> 16u);
    r3 = (r3 >> 16u);
    r5 = (r5 >> 16u);
    r7 = (r7 >> 16u);
    s[4] = s[29];
    s[13] = r0;
    s[14] = r1;
    s[5] = r2;
    s[7] = r3;
    s[8] = r12;
    s[9] = r5;
    s[10] = r6;
    s[0] = r7;
    s[6] = _cfg_rd32((sp + 0xa0u));
    goto L_002df2bc;
L_002df2bc:;
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[17]) * _cfg_f32(s[1])));
    s[15] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[21]) / _cfg_f32(s[12]));
    s[12] = _cfg_u32(static_cast<float>(s[0]));
    s[13] = _cfg_u32(static_cast<float>(s[13]));
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    s[8] = _cfg_u32(static_cast<float>(s[8]));
    s[10] = _cfg_u32(static_cast<float>(s[10]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[14] = _cfg_u32(static_cast<float>(s[14]));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    s[9] = _cfg_u32(static_cast<float>(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[21]) / _cfg_f32(s[11]));
    s[11] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[15]) * _cfg_f32(s[3])));
    s[15] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[4]));
    s[6] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[2]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[1]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[2]));
    _cfg_wr32(r8, s[15]);
    s[10] = _cfg_rd32((sp + 0xa4u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x4u), s[10]);
    s[10] = _cfg_rd32((sp + 0xa8u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    _cfg_wr32((r8 + 0x8u), s[10]);
    s[10] = _cfg_rd32((sp + 0xb0u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    _cfg_wr32((r8 + 0xcu), s[10]);
    s[10] = _cfg_rd32((sp + 0xb4u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x10u), s[10]);
    s[10] = _cfg_rd32((sp + 0xb8u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    _cfg_wr32((r8 + 0x14u), s[10]);
    s[10] = _cfg_rd32((sp + 0xc0u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    _cfg_wr32((r8 + 0x18u), s[10]);
    s[10] = _cfg_rd32((sp + 0xc4u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x1cu), s[10]);
    s[10] = _cfg_rd32((sp + 0xc8u));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[11]));
    _cfg_wr32((r8 + 0x20u), s[10]);
    s[10] = _cfg_rd32((sp + 0xd0u));
    s[4] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    _cfg_wr32((r8 + 0x24u), s[4]);
    s[4] = _cfg_rd32((sp + 0xd4u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x28u), s[0]);
    s[0] = _cfg_rd32((sp + 0xd8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[11]));
    _cfg_wr32((r8 + 0x2cu), s[0]);
    _cfg_wr32((r10 + 0x18u), s[3]);
    _cfg_wr32((r10 + 0x1cu), s[6]);
    _cfg_wr32((r10 + 0x10u), s[5]);
    _cfg_wr32((r10 + 0x14u), s[7]);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r10 = (r10) + (0x8u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, s[8]);
    _cfg_wr32(_b + 4u, s[9]);
    }
    r0 = _cfg_rd8((r4 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r9);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r9, r0);
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r9;
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_002df3f4:;
    sp = (sp) + (0x1ecu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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

// DECOMP_FUNC(0x00313aac, 2692)
// Capstone ARM: 670 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00313aac() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd0a4, 0xe5909040\n"
        ".word 0xe5901034, 0xe5992034, 0xe1510002, 0xda000001\n"
        ".word 0xe3520000, 0x1a000290, 0xe599204c, 0xe590003c\n"
        ".word 0xe58d2004, 0xe599a038, 0xe5906000, 0xe5900004\n"
        ".word 0xe3520000, 0x0a000288, 0xe5d92055, 0xe3520000\n"
        ".word 0x0a000001, 0xe3510000, 0x0a00005c, 0xe3a01000\n"
        ".word 0xe58d1090, 0xe5991050, 0xe58d1064, 0xe5901008\n"
        ".word 0xeddf8af9, 0xe5b14030, 0xe5915008, 0xe5901054\n"
        ".word 0xe3811021, 0xe5801054, 0xe5990058, 0xe3c004ff\n"
        ".word 0xebfcccad, 0xe59f73c4, 0xe5971100, 0xe58d1050\n"
        ".word 0xe5971104, 0xe58d1024, 0xe5971108, 0xe58d1028\n"
        ".word 0xe597010c, 0xe58d002c, 0xe599005c, 0xe3c004ff\n"
        ".word 0xebfccca1, 0xed9d0a01, 0xe2891044, 0xe35a0000\n"
        ".word 0xeef81ac0, 0xeeb82ac0, 0xecd10a02, 0xe3a08000\n"
        ".word 0xe5971100, 0xe58d1058, 0xe5971104, 0xee200aa1\n"
        ".word 0xee610a02, 0xe58d1070, 0xe5971108, 0xe58d1078\n"
        ".word 0xe597010c, 0xe28d1034, 0xeebd0ac0, 0xeefd0ae0\n"
        ".word 0xe58d0074, 0xe5d90054, 0xed999a1f, 0xe58d0094\n"
        ".word 0xec810a02, 0xda000250, 0xe59d1004, 0xeef0fa68\n"
        ".word 0xee100a90, 0xe0410000, 0xe58d009c, 0xe5967000\n"
        ".word 0xe3770002, 0x0a000242, 0xe3770001, 0x0a000023\n"
        ".word 0xe59d0004, 0xe1500007, 0xdeb00a6f, 0xd3a00000\n"
        ".word 0xca000058, 0xe3a02000, 0xe0801080, 0xe6bf3f32\n"
        ".word 0xe6bfcf32, 0xe6bf7f32, 0xe1a0ec23, 0xe0843101\n"
        ".word 0xe6bfbf32, 0xe0852100, 0xed830a00, 0xed830a01\n"
        ".word 0xed830a02, 0xe1a0c82c, 0xe5c2e000, 0xe1a07427\n"
        ".word 0xe5c2c001, 0xe2800001, 0xe5c27002, 0xe3500005\n"
        ".word 0xe5c2b003, 0xbaffffea, 0xe59d0094, 0xe3500000\n"
        ".word 0x13e00000, 0x03e00001, 0xe5860000, 0xea000220\n"
        ".word 0xe3a01001, 0xe58d1090, 0xe58da064, 0xeaffffa2\n"
        ".word 0xe59d0064, 0xe3500000, 0x0a000219, 0xe3a00000\n"
        ".word 0xebfcdf68, 0xeddf0a9a, 0xe3a00000, 0xee200a20\n"
        ".word 0xed860a02, 0xebfcdf63, 0xedd90a1e, 0xed9f8a95\n"
        ".word 0xedd91a1d, 0xe3a00000, 0xee381a60, 0xee001a20\n"
        ".word 0xee210a21, 0xed860a01, 0xebfcdf2d, 0xe3100001\n"
        ".word 0xe320f000, 0x0a000002, 0xed960a01, 0xeeb10a40\n"
        ".word 0xed860a01, 0xe3a00000, 0xebfcdf52, 0xedd90a1c\n"
        ".word 0xedd91a1b, 0xe3a00000, 0xee381a60, 0xee001a20\n"
        ".word 0xee210a21, 0xed860a03, 0xebfcdf4a, 0xed991a1a\n"
        ".word 0xedd91a18, 0xe59d0090, 0xee780a41, 0xe3500000\n"
        ".word 0xe3a00000, 0xee400a01, 0xee210aa0, 0xed860a04\n"
        ".word 0xed990a19, 0xee200a20, 0xed860a05, 0x05860000\n"
        ".word 0x0a000004, 0xebfcdf0e, 0xe59d1004, 0xe320f000\n"
        ".word 0xebfecbab, 0xe5861000, 0xe59d0064, 0xe2400001\n"
        ".word 0xe58d0064, 0xea0001e2, 0xeeb01a6f, 0xedd60a01\n"
        ".word 0xee007a10, 0xe59f0194, 0xe59fb180, 0xeef40ac1\n"
        ".word 0xe28b1e11, 0xe1a02001, 0xeef1fa10, 0xeeb80ac0\n"
        ".word 0xed9f1a5d, 0xedd62a02, 0xee691a00, 0xce410a81\n"
        ".word 0xde410ac1, 0xee200a80, 0xecd00a04, 0xe28b0c01\n"
        ".word 0xecc00a04, 0xecc10a04, 0xe28b1c01, 0xee320a80\n"
        ".word 0xedd60a03, 0xed9b1a40, 0xe1a00001, 0xee211a20\n"
        ".word 0xed8b1a40, 0xed9b1a41, 0xee211a20, 0xed8b1a41\n"
        ".word 0xed9b1a42, 0xee211a20, 0xed8b1a42, 0xed9b1a43\n"
        ".word 0xee610a20, 0xedcb0a43, 0xeddb5a40, 0xed9b4a41\n"
        ".word 0xeddb4a42, 0xed9b5a43, 0xeeb0fa65, 0xecd20a04\n"
        ".word 0xeeb0ea44, 0xeef0ea64, 0xeef0da45, 0xecc10a03\n"
        ".word 0xed8b2a43, 0xedd60a04, 0xed9b1a40, 0xee211a20\n"
        ".word 0xed8b1a40, 0xed9b1a41, 0xee211a20, 0xed8b1a41\n"
        ".word 0xed9b1a42, 0xee211a20, 0xed8b1a42, 0xed9b1a43\n"
        ".word 0xee610a20, 0xedcb0a43, 0xedd60a05, 0xed9b1a44\n"
        ".word 0xee211a20, 0xed8b1a44, 0xed9b1a45, 0xee211a20\n"
        ".word 0xed8b1a45, 0xed9b1a46, 0xee211a20, 0xed8b1a46\n"
        ".word 0xed9b1a47, 0xee610a20, 0xedcb0a47, 0xecd09a04\n"
        ".word 0xec92ca03, 0xeddf0a1e, 0xedd2ba03, 0xee200a20\n"
        ".word 0xed8d0a06, 0xebfe8d3b, 0xeeb08a40, 0xed9d0a06\n"
        ".word 0xebfe8d52, 0xeeb01a68, 0xeef00a68, 0xed8b8a40\n"
        ".word 0xe28b1f42, 0xe28b0c01, 0xed8b1a41, 0xec810a02\n"
        ".word 0xe28b1f4a, 0xed8b8a48, 0xed8b1a49, 0xec810a02\n"
        ".word 0xed9b0a42, 0xeddb0a40, 0xed8b0a40, 0xeeb10a60\n"
        ".word 0xed8b0a42, 0xee10ca10, 0xea000006, 0x00000000\n"
        ".word 0x004ea81c, 0x40c90fdb, 0x3f800000, 0x3f000000\n"
        ".word 0x00472520, 0x4222f983, 0xe59b110c, 0xe1c020d0\n"
        ".word 0xe28b0e11, 0xe58b111c, 0xe880100c, 0xe28b0c01\n"
        ".word 0xe28b1f41, 0xecc09a04, 0xe28b0c01, 0xeef05a6d\n"
        ".word 0xeddb0a44, 0xed9b0a40, 0xeeb04a4f, 0xeef04a4e\n"
        ".word 0xee200a20, 0xeeb05a6e, 0xed8b0a40, 0xed9b0a41\n"
        ".word 0xeddb0a45, 0xee200a20, 0xed8b0a41, 0xed9b0a42\n"
        ".word 0xeddb0a46, 0xee200a20, 0xed8b0a42, 0xeddb0a47\n"
        ".word 0xed9b0a43, 0xee200a20, 0xed8b0a43, 0xed9b2a40\n"
        ".word 0xed9b0a43, 0xec911a02, 0xedcbba43, 0xec80ca03\n"
        ".word 0xe28b0e12, 0xeddb2a44, 0xeddb0a40, 0xee600aa2\n"
        ".word 0xedcb0a40, 0xeddb0a41, 0xeddb2a45, 0xee600aa2\n"
        ".word 0xedcb0a41, 0xeddb0a42, 0xeddb2a46, 0xee600aa2\n"
        ".word 0xedcb0a42, 0xeddb0a47, 0xeddb2a43, 0xee620aa0\n"
        ".word 0xedcb0a43, 0xe890100a, 0xe28b0c01, 0xeddb3a40\n"
        ".word 0xeddb0a41, 0xed9b3a42, 0xeddb2a43, 0xe59b212c\n"
        ".word 0xe880100a, 0xe28b1e11, 0xe58b210c, 0xec814a04\n"
        ".word 0xeddb4a44, 0xed9b4a40, 0xee244a24, 0xed8b4a40\n"
        ".word 0xed9b4a41, 0xeddb4a45, 0xee244a24, 0xed8b4a41\n"
        ".word 0xed9b4a42, 0xeddb4a46, 0xee244a24, 0xed8b4a42\n"
        ".word 0xeddb4a47, 0xed9b4a43, 0xe28b1c01, 0xe28b0e12\n"
        ".word 0xee244a24, 0xed8b4a43, 0xe891500c, 0xe28b1f41\n"
        ".word 0xe880500c, 0xed8b2a40, 0xed8b0a43, 0xe59f04a4\n"
        ".word 0xec811a02, 0xe28b1f45, 0xed8b2a44, 0xed8b0a47\n"
        ".word 0xec811a02, 0xe2801004, 0xed802a00, 0xed800a03\n"
        ".word 0xec811a02, 0xed842a06, 0xe5901004, 0xe584101c\n"
        ".word 0xe5901008, 0xe5841020, 0xed9b0a44, 0xe28b1e11\n"
        ".word 0xeeb10a40, 0xed8b0a44, 0xed9b0a45, 0xeeb10a40\n"
        ".word 0xed8b0a45, 0xed9b0a46, 0xeeb10a40, 0xed8b0a46\n"
        ".word 0xe891100c, 0xe59b111c, 0xe580100c, 0xe880100c\n"
        ".word 0xe5842030, 0xe5901004, 0xe5841034, 0xe5901008\n"
        ".word 0xe5841038, 0xedcb3a40, 0xedcb0a41, 0xed8b3a42\n"
        ".word 0xedcb2a43, 0xedcb3a44, 0xedcb0a45, 0xed8b3a46\n"
        ".word 0xedcb2a47, 0xed9b0a40, 0xeddb0a48, 0xee300a20\n"
        ".word 0xed8b0a40, 0xed9b0a41, 0xeddb0a49, 0xee300a20\n"
        ".word 0xed8b0a41, 0xed9b0a42, 0xeddb0a4a, 0xee300a20\n"
        ".word 0xed8b0a42, 0xeddb0a4b, 0xed9b0a43, 0xee300a20\n"
        ".word 0xed8b0a43, 0xed9b0a44, 0xeeb10a40, 0xed8b0a44\n"
        ".word 0xed9b0a45, 0xeeb10a40, 0xed8b0a45, 0xed9b0a46\n"
        ".word 0xe28b1c01, 0xeeb10a40, 0xed8b0a46, 0xe59bc100\n"
        ".word 0xe1c120d4, 0xe59b110c, 0xe580100c, 0xe580c000\n"
        ".word 0xe1c020f4, 0xe584c000, 0xe5901004, 0xe5841004\n"
        ".word 0xe5901008, 0xe5841008, 0xed9b0a44, 0xeddb0a48\n"
        ".word 0xee300a20, 0xed8b0a44, 0xed9b0a45, 0xeddb0a49\n"
        ".word 0xee300a20, 0xed8b0a45, 0xed9b0a46, 0xeddb0a4a\n"
        ".word 0xee300a20, 0xed8b0a46, 0xeddb0a4b, 0xed9b0a47\n"
        ".word 0xee300a20, 0xed8b0a47, 0xe59d1034, 0xe1570001\n"
        ".word 0xe28b1e11, 0xe891100c, 0xe59b111c, 0xe580100c\n"
        ".word 0xe880100c, 0xe584200c, 0xe5901004, 0xe5841010\n"
        ".word 0xe5900008, 0xe5840014, 0xaa000004, 0xee007a90\n"
        ".word 0xed9d0a0d, 0xeeb80ac0, 0xeef80ae0, 0xea00000a\n"
        ".word 0xe59d0038, 0xe1500007, 0xad1f8ace, 0xaa000007\n"
        ".word 0xe59d0004, 0xe59d109c, 0xe0400007, 0xee001a10\n"
        ".word 0xee000a90, 0xeeb80ac0, 0xeef80ae0, 0xee808a80\n"
        ".word 0xe51f0358, 0xe890100e, 0xe28b0e11, 0xe880100e\n"
        ".word 0xe28b0c01, 0xed9b0a44, 0xee200a08, 0xed8b0a44\n"
        ".word 0xed9b0a45, 0xee200a08, 0xed8b0a45, 0xed9b0a46\n"
        ".word 0xee200a08, 0xed8b0a46, 0xed9b0a47, 0xee200a08\n"
        ".word 0xed8b0a47, 0xeddd0a1c, 0xed9d1a1e, 0xeddd1a1d\n"
        ".word 0xed9d0a16, 0xec800a04, 0xed9b0a40, 0xeddb0a44\n"
        ".word 0xee200a20, 0xed8b0a40, 0xed9b0a41, 0xeddb0a45\n"
        ".word 0xee200a20, 0xed8b0a41, 0xed9b0a42, 0xeddb0a46\n"
        ".word 0xee200a20, 0xed8b0a42, 0xeddb0a47, 0xed9b0a43\n"
        ".word 0xee200a20, 0xed8b0a43, 0xebfccaa2, 0xe6bf3f30\n"
        ".word 0xe6bf1f30, 0xe6bf2f30, 0xe1a03c23, 0xe1a01821\n"
        ".word 0xe5c53000, 0xe1a02422, 0xe5c51001, 0xe6bf0f30\n"
        ".word 0xe5c52002, 0xe5c50003, 0xe28d2024, 0xe5951000\n"
        ".word 0xe28b0f41, 0xec920a03, 0xe5851004, 0xeddd1a14\n"
        ".word 0xedcb1a40, 0xec800a03, 0xe28b0e11, 0xe28bbc01\n"
        ".word 0xedd00a00, 0xed9b0a00, 0xee200a20, 0xed8b0a00\n"
        ".word 0xed9b0a01, 0xedd00a01, 0xee200a20, 0xed8b0a01\n"
        ".word 0xed9b0a02, 0xedd00a02, 0xee200a20, 0xed8b0a02\n"
        ".word 0xedd00a03, 0xed9b0a03, 0xee200a20, 0xed8b0a03\n"
        ".word 0xebfcca7c, 0xe3180001, 0xe320f000, 0x0a000028\n"
        ".word 0xe38034ff, 0xed9f0a5c, 0xe6bf0f33, 0xe6bf1f33\n"
        ".word 0xee280a00, 0xe1a0cc20, 0xe285b00c, 0xe5c5c00c\n"
        ".word 0xe6bf2f33, 0xe1a01821, 0xe5c5100d, 0xe1a02422\n"
        ".word 0xe5c5200e, 0xe6bf3f33, 0xeebc0ac0, 0xe5c5300f\n"
        ".word 0xee100a10, 0xe1a0bc00, 0xe6bfcf3b, 0xe6bf1f3b\n"
        ".word 0xe6bf2f3b, 0xe1a0cc2c, 0xe5c5c008, 0xe1a01821\n"
        ".word 0xe5c51009, 0xe1a02422, 0xe5c5200a, 0xe6bf3f3b\n"
        ".word 0xe6bf0f3b, 0xe6bf1f3b, 0xe6bf2f3b, 0xe5c5300b\n"
        ".word 0xe1a0cc20, 0xe1a01821, 0xe5c5c010, 0xe6bf3f3b\n"
        ".word 0xe1a02422, 0xe5c51011, 0xe5c52012, 0xe5c53013\n"
        ".word 0xea000027, 0xed9f0a35, 0xe3803101, 0xe285b00c\n"
        ".word 0xee280a00, 0xe6bf0f33, 0xe6bf1f33, 0xe6bf2f33\n"
        ".word 0xe1a0cc20, 0xe5c5c00c, 0xe1a01821, 0xe5c5100d\n"
        ".word 0xe1a02422, 0xe5c5200e, 0xeebc0ac0, 0xe6bf3f33\n"
        ".word 0xe5c5300f, 0xee100a10, 0xe1a0bc00, 0xe6bfcf3b\n"
        ".word 0xe6bf1f3b, 0xe6bf2f3b, 0xe1a0cc2c, 0xe5c5c008\n"
        ".word 0xe1a01821, 0xe5c51009, 0xe1a02422, 0xe5c5200a\n"
        ".word 0xe6bf3f3b, 0xe6bf0f3b, 0xe6bf1f3b, 0xe6bf2f3b\n"
        ".word 0xe5c5300b, 0xe1a0cc20, 0xe1a01821, 0xe5c5c010\n"
        ".word 0xe6bf3f3b, 0xe1a02422, 0xe5c51011, 0xe5c52012\n"
        ".word 0xe5c53013, 0xe320f000, 0xebfd55ef, 0xe0800007\n"
        ".word 0xe5860000, 0xe2888001, 0xe158000a, 0xe2866018\n"
        ".word 0xe284403c, 0xe2855014, 0xbafffdb3, 0xe28dd0a4\n"
        ".word 0xecbd8b10, 0xe8bd8ff0, 0x00472550, 0x43000000\n"
        ".word 0x437f0000\n"
    );
}

// DECOMP_FUNC(0x00125174, 2716)
// Capstone ARM: 678 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00125174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00125174");
extern "C" u32 __h18_lift_00125174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    r8 = 0x4dad80u;
    r9 = 0x464af0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x3cu);
    r0 = _cfg_rd32(r8);
    s[16] = 0x3c8efa35u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001251fc; }
    r0 = (r9) + (0x0u);
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32((r9 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001252b8; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x260u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001251d8; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_001251d8:;
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x8u), r1);
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r0 + 0x10u), s[0]);
L_001251fc:;
    r0 = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00125268; }
    r0 = _cfg_rd32((r9 + 0x8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r5 = _cfg_rd32((r9 + 0x2cu)); }
    if (Z) { goto L_001252d0; }
    r0 = __h18_call_00145774(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x260u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125244; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_00125244:;
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r0 + 0x8u), r1);
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r0 + 0x10u), s[0]);
L_00125268:;
    r11 = 0x464b8cu;
    r4 = 0x0u;
    r10 = (r11) - (0x8u);
    r7 = (r11) - (0x10u);
L_00125278:;
    r0 = (r4) + ((r4 << 1u));
    r5 = (r8) + ((r0 << 3u));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012529c; }
    r0 = 0x464b74u;
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00125b6c; }
L_0012529c:;
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012542c; }
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125614; }
    goto L_001252e8;
L_001252b8:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00140b2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001251fc;
L_001252d0:;
    r0 = _cfg_rd32((r9 + 0x2cu));
    r1 = 0x1u;
    r0 = __h18_call_00140b2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00125268;
L_001252e8:;
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r3 = _cfg_rd32((r11 + (r4 << 2u)));
    r6 = (r0) + (0x14u);
    _cfg_wr32((sp + 0x18u), r3);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001252fc:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_001252fc; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125328; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x18u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_00125328:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125350; }
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_00125350:;
    r0 = 0x464ba4u;
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    _cfg_wr32((sp + 0x1cu), r3);
    r6 = (r0) + (0x14u);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_00125368:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_00125368; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125394; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x1cu);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_00125394:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001253bc; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_001253bc:;
    r0 = 0x464bacu;
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    _cfg_wr32((sp + 0x20u), r3);
    r6 = (r0) + (0x14u);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001253d4:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_001253d4; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125400; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x20u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_00125400:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125608; }
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    goto L_00125608;
L_0012542c:;
    r0 = _cfg_rd8((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125614; }
    r0 = 0x464b94u;
    r1 = _cfg_rd32((r10 + (r4 << 2u)));
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r6 = (r1) + (0x14u);
    _cfg_wr32((sp + 0x24u), r3);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_00125450:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_00125450; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012547c; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x24u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_0012547c:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001254a4; }
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_001254a4:;
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r3 = _cfg_rd32((r11 + (r4 << 2u)));
    r6 = (r0) + (0x14u);
    _cfg_wr32((sp + 0x28u), r3);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001254b8:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_001254b8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001254e4; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x28u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_001254e4:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012550c; }
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_0012550c:;
    r0 = 0x464ba4u;
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    r6 = (r0) + (0x14u);
    goto L_00125540;
L_00125540:;
    _cfg_wr32((sp + 0x2cu), r3);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_00125548:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_00125548; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125574; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x2cu);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_00125574:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012559c; }
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_0012559c:;
    r0 = 0x464bacu;
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r10 + (r4 << 2u)));
    _cfg_wr32((sp + 0x30u), r3);
    r6 = (r0) + (0x14u);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_001255b4:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_001255b4; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001255e0; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x30u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_001255e0:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125608; }
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
L_00125608:;
    r1 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = _cfg_rd32((r7 + (r4 << 2u)));
    r0 = __h18_call_002c2b34(r0, r1, r2, r3);
L_00125614:;
    r0 = _cfg_rd32((r7 + (r4 << 2u)));
    r0 = __h18_call_00131950(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125868; }
    r0 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125b6c; }
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125664; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001256ec; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001256ec; }
L_00125664:;
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001256ec; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_001256bc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_001256ec; }
L_001256bc:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(sp); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_001256ec; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0xcu), r0);
L_001256ec:;
    r0 = 0x464ba4u;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125720; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001257a8; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001257a8; }
L_00125720:;
    _cfg_wr32((sp + 0x4u), r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001257a8; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_00125778; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_001257a8; }
L_00125778:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_001257a8; }
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0xcu), r0);
L_001257a8:;
    r0 = 0x464bacu;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001257dc; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125b60; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00125b60; }
L_001257dc:;
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125b60; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_00125834; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_00125b60; }
L_00125834:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(sp); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_00125b60; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0xcu), r0);
    goto L_00125b60;
L_00125868:;
    r0 = _cfg_rd8((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125b6c; }
    r0 = 0x464b94u;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001258a8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125930; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00125930; }
L_001258a8:;
    _cfg_wr32((sp + 0xcu), r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125930; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_00125900; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_00125930; }
L_00125900:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0xcu)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_00125930; }
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0xcu), r0);
L_00125930:;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125960; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001259e8; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001259e8; }
L_00125960:;
    _cfg_wr32((sp + 0x8u), r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001259e8; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_001259b8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_001259e8; }
L_001259b8:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_001259e8; }
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r1 + 0xcu), r0);
L_001259e8:;
    r0 = 0x464ba4u;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125a1c; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125aa4; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00125aa4; }
L_00125a1c:;
    _cfg_wr32((sp + 0x8u), r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125aa4; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_00125a74; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_00125aa4; }
L_00125a74:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_00125aa4; }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0xcu), r1);
L_00125aa4:;
    r0 = 0x464bacu;
    r6 = _cfg_rd32((r10 + (r4 << 2u)));
    r5 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125ad8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00125b60; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00125b60; }
L_00125ad8:;
    _cfg_wr32((sp + 0x4u), r5);
    r0 = _cfg_rd32((r5 + 0xcu));
    r6 = (r6) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00125b60; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r6) + (0x4u);
    r1 = (r1) - (r2);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    r3 = 0x1u;
    if (!Z && (N == V)) { goto L_00125b30; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0 << 1u); }
    if (Z) { r1 = 0x1u; }
    r0 = r5;
    r0 = __h18_call_002af528(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    /* nop/hint */
    if (Z) { goto L_00125b60; }
L_00125b30:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8u), r0);
    if (Z) { goto L_00125b60; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0xcu), r1);
L_00125b60:;
    r1 = _cfg_rd32((r10 + (r4 << 2u)));
    r0 = _cfg_rd32((r7 + (r4 << 2u)));
    r0 = __h18_call_002c2b34(r0, r1, r2, r3);
L_00125b6c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00125278; }
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00125b98; }
    r0 = _cfg_rd32((r9 + 0x44u));
    r0 = __h18_call_002af0bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x20u));
    /* nop/hint */
    r0 = __h18_call_002af0bc(r0, r1, r2, r3);
L_00125b98:;
    r0 = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r9 + 0x2cu)); }
    if (!Z && (N == V)) { r0 = __h18_call_002af0bc(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00125bec; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00125bec; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r0 = (r0) + (0x400u);
    r1 = (r9) + (0x24u);
    s[1] = _cfg_rd32((r0 + 0x100u));
    s[0] = _cfg_rd32((r0 + 0x104u));
    r0 = 0x464bb4u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd32((r9 + 0x20u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00141388(r0, r1, r2, r3);
L_00125bec:;
    r0 = 0x0u;
    _cfg_wr32((r9 + 0xcu), r0);
    r0 = _cfg_rd32((r9 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x1cu), r0);
    sp = (sp) + (0x3cu);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002d065c, 2736)
// Capstone ARM: 683 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_002d065c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xe1a09000, 0xed2d8b10, 0xe24dd03c\n"
        ".word 0xe5908020, 0xe590a004, 0xe590000c, 0xe58d0020\n"
        ".word 0xe1c941d8, 0xe59810b8, 0xe3510000, 0x0a00029b\n"
        ".word 0xe3100001, 0x159f03e8, 0x02880008, 0x0dd8ba00\n"
        ".word 0x0dd88a01, 0x1dd0ba00, 0x1dd08a01, 0x12800008\n"
        ".word 0xed9f9af4, 0xecd0aa02, 0xe5980020, 0xe58d1028\n"
        ".word 0xe58d000c, 0xed980a36, 0xed8d0a01, 0xe5d8009c\n"
        ".word 0xe58d0024, 0xe59d000c, 0xedd8ca39, 0xe3500000\n"
        ".word 0x0a000007, 0xe5990010, 0xe59d100c, 0xe1510000\n"
        ".word 0xca000003, 0xe3a00000, 0xe58d0000, 0xe58d0008\n"
        ".word 0xea000036, 0xe5990010, 0xed9f8adf, 0xe3500000\n"
        ".word 0x1a000015, 0xe5d800bd, 0xe3500000, 0x0a000012\n"
        ".word 0xeeb00a49, 0xedd80a0a, 0xe3a00001, 0xe58d0000\n"
        ".word 0xeef40ac0, 0xeef1fa10, 0xd58da008, 0xda000027\n"
        ".word 0xe3a00000, 0xebfdecbf, 0xed981a0a, 0xedd90a01\n"
        ".word 0xee381a41, 0xeef80a60, 0xee200a01, 0xee200a20\n"
        ".word 0xeebd0ac0, 0xed8d0a02, 0xea00001c, 0xeeb00a49\n"
        ".word 0xedd80a0a, 0xe3a00000, 0xe58d0000, 0xeef40ac0\n"
        ".word 0xeef1fa10, 0xda00000a, 0xebfdecae, 0xe2880024\n"
        ".word 0xedd90a05, 0xec901a02, 0xeeb81a41, 0xee781a61\n"
        ".word 0xee200a21, 0xee410a00, 0xedc90a05, 0xeeb00a60\n"
        ".word 0xea000004, 0xed980a09, 0xedd90a05, 0xeeb80a40\n"
        ".word 0xee300a80, 0xed890a05, 0xeef00ac0, 0xeefd0ae0\n"
        ".word 0xedcd0a02, 0xeef80ae0, 0xee300a60, 0xed890a05\n"
        ".word 0xe35a0000, 0xe3a06000, 0x9a000244, 0xeef0da49\n"
        ".word 0xeddfeaa6, 0xed9feaa6, 0xed9fcaa6, 0xed9ffaa6\n"
        ".word 0xeddffaa6, 0xe5940010, 0xe59d1028, 0xe1500001\n"
        ".word 0xba000007, 0xe59d000c, 0xe1a01004, 0xe3500000\n"
        ".word 0x13e00001, 0x03e00000, 0xe5840010, 0xe1a00009\n"
        ".word 0xebfdec67, 0xe5947010, 0xe3770002, 0x0a00022a\n"
        ".word 0xe3770001, 0x0a00010f, 0xe894000f, 0xe28db010\n"
        ".word 0xe88b000f, 0xe5941010, 0xe59d0004, 0xed95aa03\n"
        ".word 0xe1500001, 0xda000003, 0xeeb00a4a, 0xedd50a04\n"
        ".word 0xee300a20, 0xed850a03, 0xee007a10, 0xed958a05\n"
        ".word 0xeeb01a6d, 0xe59f3218, 0xeeb80ac0, 0xe2831e12\n"
        ".word 0xe2830e11, 0xe2832c01, 0xee0c8a80, 0xeeb48ac1\n"
        ".word 0xeef1fa10, 0xecd51a03, 0xeef00a4b, 0xed839a4b\n"
        ".word 0x3eb08a41, 0xecc11a03, 0xe2831c01, 0xe1a0c001\n"
        ".word 0xec943a04, 0xe1a0e00c, 0xeeb00a6a, 0xec803a04\n"
        ".word 0xe2830c01, 0xed839a43, 0xecc11a03, 0xe2831e11\n"
        ".word 0xedd31a40, 0xe1a0b001, 0xe2833c01, 0xee611a88\n"
        ".word 0xedc01a00, 0xedd01a01, 0xee611a88, 0xedc01a01\n"
        ".word 0xedd01a02, 0xee611a88, 0xedc01a02, 0xedd01a03\n"
        ".word 0xee611a88, 0xedc01a03, 0xedd11a00, 0xed9c2a00\n"
        ".word 0xe28e0008, 0xee711a82, 0xedc11a00, 0xedd11a01\n"
        ".word 0xed9c2a01, 0xee711a82, 0xedc11a01, 0xedd11a02\n"
        ".word 0xed9c2a02, 0xee711a82, 0xedc11a02, 0xed9c2a03\n"
        ".word 0xedd11a03, 0xee711a82, 0xedc11a03, 0xedceba00\n"
        ".word 0xedce8a01, 0xec800a02, 0xed920a00, 0xeddb0a00\n"
        ".word 0xee300a60, 0xed820a00, 0xed920a01, 0xeddb0a01\n"
        ".word 0xee300a60, 0xed820a01, 0xed920a02, 0xeddb0a02\n"
        ".word 0xee300a60, 0xed820a02, 0xeddb0a03, 0xed920a03\n"
        ".word 0xee300a60, 0xed820a03, 0xecb30a01, 0xecd31a02\n"
        ".word 0xee600a00, 0xeef02a60, 0xee412aa1, 0xee422a02\n"
        ".word 0xeef19ae2, 0xeef49aca, 0xeef1fa10, 0xda0001a8\n"
        ".word 0xee410aa1, 0xeef01a41, 0xe59f00c8, 0xee420a02\n"
        ".word 0xeeb11ae0, 0xeeb41ae1, 0xeef1fa10, 0xda000007\n"
        ".word 0xeec01a01, 0xed902a01, 0xedd00a02, 0xedc01a00\n"
        ".word 0xee820a01, 0xed800a01, 0xee802a81, 0xed802a02\n"
        ".word 0xe59f0094, 0xe2401010, 0xe8905808, 0xe2410010\n"
        ".word 0xe2812000, 0xe8815808, 0xed900a00, 0xedd22a00\n"
        ".word 0xed901a01, 0xedd21a01, 0xee200a22, 0xedd00a02\n"
        ".word 0xee211a21, 0xed922a02, 0xe3a00000, 0xee600a82\n"
        ".word 0xee300a01, 0xee302a20, 0xeeb0da42, 0xebfdebf9\n"
        ".word 0xeef00a4f, 0xeeb01a6f, 0xe59f0038, 0xe280b000\n"
        ".word 0xe28b1010, 0xee001a20, 0xedd01a00, 0xe281e000\n"
        ".word 0xea00000a, 0x004ea800, 0x00000000, 0x3f8ccccd\n"
        ".word 0x3f000000, 0x3f800000, 0x40000000, 0x3d99999a\n"
        ".word 0x3f6ccccd, 0x004ea81c, 0x004ea91c, 0x004ea93c\n"
        ".word 0xeeb02a4d, 0xe58de034, 0xe280e000, 0xe28e2020\n"
        ".word 0xe2823000, 0xe280c000, 0xee211a02, 0xe58d3030\n"
        ".word 0xe58dc02c, 0xe281c000, 0xe1a0300e, 0xee390aca\n"
        ".word 0xee211a0c, 0xee780a40, 0xee611a81, 0xedc01a00\n"
        ".word 0xedd01a01, 0xee611a81, 0xedc01a01, 0xedd01a02\n"
        ".word 0xee611a81, 0xedc01a02, 0xedd01a03, 0xee211a81\n"
        ".word 0xed801a03, 0xed911a00, 0xeddb1a00, 0xee311a61\n"
        ".word 0xed811a00, 0xed911a01, 0xeddb1a01, 0xee311a61\n"
        ".word 0xed811a01, 0xed911a02, 0xeddb1a02, 0xee311a61\n"
        ".word 0xed811a02, 0xeddb1a03, 0xed911a03, 0xe281b000\n"
        ".word 0xee311a61, 0xed811a03, 0xe24e1c01, 0xe59de034\n"
        ".word 0xec9e1a03, 0xec851a03, 0xec941a04, 0xec831a04\n"
        ".word 0xed921a00, 0xee211a20, 0xed821a00, 0xed921a01\n"
        ".word 0xee211a20, 0xed821a01, 0xed921a02, 0xee211a20\n"
        ".word 0xed821a02, 0xed921a03, 0xee610a20, 0xedc20a03\n"
        ".word 0xe59d202c, 0xe59d3030, 0xedd20a00, 0xed931a00\n"
        ".word 0xee700a81, 0xedc20a00, 0xe59d202c, 0xe59d3030\n"
        ".word 0xedd20a01, 0xed931a01, 0xee700a81, 0xedc20a01\n"
        ".word 0xe59d202c, 0xe59d3030, 0xedd20a02, 0xed931a02\n"
        ".word 0xee700a81, 0xedc20a02, 0xe59d3030, 0xe59d202c\n"
        ".word 0xed931a03, 0xedd20a03, 0xee700a81, 0xedc20a03\n"
        ".word 0xeddc0a00, 0xee600a80, 0xedcc0a00, 0xeddc0a01\n"
        ".word 0xee600a80, 0xedcc0a01, 0xeddc0a02, 0xee600a80\n"
        ".word 0xedcc0a02, 0xeddc0a03, 0xee200a80, 0xed8c0a03\n"
        ".word 0xed900a00, 0xeddb0a00, 0xee300a20, 0xed800a00\n"
        ".word 0xed900a01, 0xeddb0a01, 0xee300a20, 0xed800a01\n"
        ".word 0xed900a02, 0xeddb0a02, 0xee300a20, 0xed800a02\n"
        ".word 0xeddb0a03, 0xed900a03, 0xee300a20, 0xed800a03\n"
        ".word 0xe2810c01, 0xe591110c, 0xe890000d, 0xe584100c\n"
        ".word 0xe884000d, 0xea000100, 0xe59d0008, 0xe3500000\n"
        ".word 0x0a000115, 0xe3a00000, 0xebfdeb6a, 0xeeb0aa6e\n"
        ".word 0xe3a00000, 0xee300a4a, 0xee609a0c, 0xebfdeb65\n"
        ".word 0xee300a4a, 0xe3a00000, 0xee208a0c, 0xebfdeb61\n"
        ".word 0xee300a4a, 0xe51f7228, 0xe2870c01, 0xedc79a40\n"
        ".word 0xed878a41, 0xe2872c01, 0xee200a0c, 0xed870a42\n"
        ".word 0xed879a43, 0xed970a42, 0xec901a02, 0xee610a01\n"
        ".word 0xee410aa1, 0xeef01a6d, 0xee400a00, 0xeeb10ae0\n"
        ".word 0xeeb40ae1, 0xeef1fa10, 0xda000007, 0xeec11a00\n"
        ".word 0xed902a01, 0xedd00a02, 0xedc01a00, 0xee821a00\n"
        ".word 0xed801a01, 0xee802a80, 0xed802a02, 0xed920a02\n"
        ".word 0xe3a00000, 0xecd20a02, 0xed850a02, 0xecc50a02\n"
        ".word 0xebfdeb40, 0xeef09a4e, 0xedd80a38, 0xedd81a37\n"
        ".word 0xe3a00000, 0xee391ae0, 0xee001a20, 0xee210a21\n"
        ".word 0xeeb00ac0, 0xed850a05, 0xebfdeb36, 0xedd80a33\n"
        ".word 0xedd81a32, 0xe3a00000, 0xee391ae0, 0xee001a20\n"
        ".word 0xee218a21, 0xebfdeb2f, 0xedd80a35, 0xed982a34\n"
        ".word 0xed9d1a01, 0xee791ae0, 0xe59d0000, 0xeeb81ac1\n"
        ".word 0xed858a03, 0xe3500000, 0xe3a00000, 0xee401a20\n"
        ".word 0xee619a82, 0xee390ac8, 0xeec00a01, 0xedc50a04\n"
        ".word 0x05840010, 0x0a000017, 0xebfdeaf1, 0xe59d1028\n"
        ".word 0xe320f000, 0xebffd78e, 0xee001a10, 0xe5841010\n"
        ".word 0xedd50a03, 0xeeb01a6d, 0xeef81ac0, 0xed950a04\n"
        ".word 0xeeb40ac1, 0xee400a21, 0xeef1fa10, 0xedc50a03\n"
        ".word 0xcef40ae9, 0xcef1fa10, 0xca000004, 0xeeb40ac1\n"
        ".word 0xeef1fa10, 0x3ef40ae9, 0x3ef1fa10, 0x2a000000\n"
        ".word 0xedc59a03, 0xed958a03, 0xe3a00000, 0xebfdeb05\n"
        ".word 0xeeb0da4a, 0xe3a00000, 0xeef00a4d, 0xee300a60\n"
        ".word 0xee20aa0c, 0xebfdeaff, 0xeef00a4d, 0xe3a00000\n"
        ".word 0xee300a60, 0xee609a0c, 0xebfdeafa, 0xeef00a4d\n"
        ".word 0xed87aa40, 0xedc79a41, 0xe2870c01, 0xeef09a6d\n"
        ".word 0xee300a60, 0xee200a0c, 0xed870a42, 0xed879a43\n"
        ".word 0xed970a42, 0xec901a02, 0xee610a01, 0xee410aa1\n"
        ".word 0xee400a00, 0xeeb10ae0, 0xeeb40ae9, 0xeef1fa10\n"
        ".word 0xda000007, 0xeeb02a61, 0xeec11a00, 0xedd00a02\n"
        ".word 0xedc01a00, 0xee821a00, 0xed801a01, 0xee802a80\n"
        ".word 0xed802a02, 0xe59d0020, 0xe2871f42, 0xe3100001\n"
        ".word 0xec910a02, 0xe2870c01, 0xe2871f42, 0xec901a02\n"
        ".word 0xee200a08, 0xee600a88, 0xee211a08, 0xee611a88\n"
        ".word 0xec810a02, 0xec801a02, 0x1a000015, 0xedc7ba44\n"
        ".word 0xedc78a45, 0xe2873f46, 0xe2872e11, 0xecc3aa02\n"
        ".word 0xe2870c01, 0xed970a40, 0xedd70a44, 0xee300a20\n"
        ".word 0xed870a40, 0xed970a41, 0xedd70a45, 0xee300a20\n"
        ".word 0xed870a41, 0xed970a42, 0xedd70a46, 0xee300a20\n"
        ".word 0xed870a42, 0xedd20a03, 0xed970a43, 0xee300a20\n"
        ".word 0xed800a03, 0xe2870c01, 0xe890000e, 0xe597010c\n"
        ".word 0xe584000c, 0xe3a00000, 0xe884000e, 0xebfdeab5\n"
        ".word 0xeeb08a4e, 0xedd80a1b, 0xe59d0024, 0xe3500002\n"
        ".word 0xee381a60, 0xee001a20, 0xed851a06, 0x0dc59a07\n"
        ".word 0x0d858a08, 0x0a000016, 0xe3a00000, 0xebfdeaa9\n"
        ".word 0xedd80a26, 0xe59d0024, 0xee381a60, 0xe3500001\n"
        ".word 0xee001a20, 0xed851a08, 0x1dc59a07, 0x1a00000c\n"
        ".word 0xe3a00000, 0xebfdea9f, 0xeddf0a4f, 0xe3a00000\n"
        ".word 0xee200a20, 0xed850a07, 0xebfdea6d, 0xe3100001\n"
        ".word 0xe320f000, 0x0a000002, 0xed950a08, 0xeeb10a40\n"
        ".word 0xed850a08, 0xe1a03004, 0xe5942010, 0xe1a01008\n"
        ".word 0xe1a00003, 0xebfdea1b, 0xed940a06, 0xedd50a06\n"
        ".word 0xe59d0000, 0xee200a20, 0xe3500000, 0xed840a06\n"
        ".word 0xed940a07, 0xedd50a08, 0xee200a20, 0xed840a07\n"
        ".word 0xedd50a07, 0xee300a20, 0xed840a07, 0x0a000008\n"
        ".word 0xe1a01004, 0xe1a00009, 0xebfde9ee, 0xe320f000\n"
        ".word 0xe320f000, 0xebfe6318, 0xe5941010, 0xe0800001\n"
        ".word 0xe5840010, 0xe59d0008, 0xe2400001, 0xe58d0008\n"
        ".word 0xea00001d, 0xe51f05d8, 0xe2801e11, 0xe590011c\n"
        ".word 0xe891000e, 0xe584000c, 0xe884000e, 0xe28d3010\n"
        ".word 0xe1a02007, 0xe1a01008, 0xe1a00004, 0xebfde9f5\n"
        ".word 0xedd40a06, 0xed950a06, 0xe1a01004, 0xe1a00009\n"
        ".word 0xee200a80, 0xed840a06, 0xed940a07, 0xedd50a08\n"
        ".word 0xee200a20, 0xed840a07, 0xedd50a07, 0xee300a20\n"
        ".word 0xed840a07, 0xebfde7c5, 0xe320f000, 0xe320f000\n"
        ".word 0xebfe62f5, 0xe0800007, 0xe5840010, 0xe2866001\n"
        ".word 0xe156000a, 0xe2855024, 0xe2844028, 0x3afffdc0\n"
        ".word 0xe28dd03c, 0xecbd8b10, 0xe8bd8ff0, 0x40c90fdb\n"
    );
}

// DECOMP_FUNC(0x0021f5e8, 2832)
// Capstone ARM: 696 instructions through unconditional pop; 48 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_0021f5e8() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff3, 0xe24dd064, 0xe3a07000, 0xe1a09001\n"
        ".word 0xeb028eef, 0xe59d1064, 0xe5912000, 0xe1a01000\n"
        ".word 0xe59d0064, 0xeb028db7, 0xeb028ee9, 0xe58d0010\n"
        ".word 0xe3a00000, 0xe58d0014, 0xe58d0018, 0xe59d001c\n"
        ".word 0xe2000103, 0xe3c00103, 0xe3800101, 0xe58d001c\n"
        ".word 0xe59d0064, 0xe5900000, 0xe5b01050, 0xe3510000\n"
        ".word 0x10800001, 0x03a00000, 0xe3500000, 0x1280501c\n"
        ".word 0xe59d0064, 0x03a05000, 0xe5900000, 0xe590004c\n"
        ".word 0xe085b200, 0xe155000b, 0x0a000123, 0xe0890289\n"
        ".word 0xe0800389, 0xe59f2a48, 0xe59f1a40, 0xe3a06000\n"
        ".word 0xe282cea1, 0xe2813ea1, 0xe08cc100, 0xe0833100\n"
        ".word 0xe0822100, 0xe081a100, 0xe58d205c, 0xe58d3058\n"
        ".word 0xe58dc054, 0xe595100c, 0xe285000c, 0xe3510000\n"
        ".word 0x10814000, 0x01a04006, 0xeb028ebd, 0xe1a08000\n"
        ".word 0xe320f000, 0xeb028ec1, 0xe3a01001, 0xe28de03c\n"
        ".word 0xe5cd1024, 0xe58d6030, 0xe58d6034, 0xe58d6038\n"
        ".word 0xe88e0042, 0xe28de028, 0xe3a03008, 0xe3a0c004\n"
        ".word 0xe88e1008, 0xe1a02000, 0xe5cd1044, 0xe28d0020\n"
        ".word 0xe1a01008, 0xe58d4020, 0xeb028e9c, 0xe59f89b4\n"
        ".word 0xe1b04000, 0x0a000008, 0xe5940000, 0xe5901008\n"
        ".word 0xe1a00004, 0xe12fff31, 0xe1500008, 0x0a000003\n"
        ".word 0xe5900000, 0xe3500000, 0x1afffffa, 0xe1a04006\n"
        ".word 0xe59d1018, 0xe59d3014, 0xe59d001c, 0xe3570000\n"
        ".word 0xe0411003, 0x01a07004, 0xe3c00103, 0xe1500141\n"
        ".word 0xe28d2010, 0xca000007, 0xe3500000, 0x11a01080\n"
        ".word 0x03a01001, 0xe1a00002, 0xeb023f68, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000005, 0xe59d0018, 0xe3500000\n"
        ".word 0x15804000, 0xe59d0018, 0xe2800004, 0xe58d0018\n"
        ".word 0xe1b00004, 0x0a000030, 0xe5901000, 0xe5911008\n"
        ".word 0xe12fff31, 0xe59f1910, 0xe1500001, 0x01a08004\n"
        ".word 0x02814000, 0x1a000028, 0xe5980000, 0xe5901008\n"
        ".word 0xe1a00008, 0xe12fff31, 0xe1500004, 0x0a000003\n"
        ".word 0xe5900000, 0xe3500000, 0x1afffffa, 0xe1a08006\n"
        ".word 0xe1da00f0, 0xe285100c, 0xe08a0100, 0xe5808264\n"
        ".word 0xe595000c, 0xe3500000, 0x10811000, 0x01a01006\n"
        ".word 0xe5b1000c, 0xe3500000, 0x10800001, 0xeb028e99\n"
        ".word 0xe6bf2070, 0xe595000c, 0xe285100c, 0xe1da40f0\n"
        ".word 0xe3500000, 0x10811000, 0x01a01006, 0xe5b1000c\n"
        ".word 0xe3500000, 0x10811000, 0xe0840084, 0xe0800204\n"
        ".word 0x03a01000, 0xe08a0100, 0xe2800004, 0xeb0299e2\n"
        ".word 0xe2840001, 0xe1ca00b0, 0xea0000a0, 0xe1b00004\n"
        ".word 0x0a000033, 0xe5901000, 0xe5911008, 0xe12fff31\n"
        ".word 0xe59f1848, 0xe1500001, 0x01a08004, 0x02814000\n"
        ".word 0x1a00002b, 0xe5980000, 0xe5901008, 0xe1a00008\n"
        ".word 0xe12fff31, 0xe1500004, 0x0a000003, 0xe5900000\n"
        ".word 0xe3500000, 0x1afffffa, 0xe1a08006, 0xe59d005c\n"
        ".word 0xe1d010f0, 0xe0800101, 0xe285100c, 0xe5808264\n"
        ".word 0xe595000c, 0xe3500000, 0x10811000, 0x01a01006\n"
        ".word 0xe5b1000c, 0xe3500000, 0x10800001, 0xeb028e65\n"
        ".word 0xe6bf2070, 0xe595000c, 0xe285100c, 0xe59d305c\n"
        ".word 0xe3500000, 0x10811000, 0x01a01006, 0xe1d340f0\n"
        ".word 0xe5b1000c, 0xe3500000, 0x10811000, 0xe0840084\n"
        ".word 0xe0800204, 0x03a01000, 0xe0830100, 0xe2800004\n"
        ".word 0xeb0299ad, 0xe59d105c, 0xe2840001, 0xe1c100b0\n"
        ".word 0xea00006a, 0xe1b00004, 0x0a000033, 0xe5901000\n"
        ".word 0xe5911008, 0xe12fff31, 0xe1a01000, 0xe59f0770\n"
        ".word 0xe1510000, 0x01a08004, 0x02804000, 0x1a00002a\n"
        ".word 0xe5980000, 0xe5901008, 0xe1a00008, 0xe12fff31\n"
        ".word 0xe1500004, 0x0a000003, 0xe5900000, 0xe3500000\n"
        ".word 0x1afffffa, 0xe1a08006, 0xe59d0058, 0xe1d010f0\n"
        ".word 0xe0800101, 0xe285100c, 0xe5808264, 0xe595000c\n"
        ".word 0xe3500000, 0x10811000, 0x01a01006, 0xe5b1000c\n"
        ".word 0xe3500000, 0x10800001, 0xeb028e2e, 0xe6bf2070\n"
        ".word 0xe595000c, 0xe285100c, 0xe59d3058, 0xe3500000\n"
        ".word 0x10811000, 0x01a01006, 0xe1d340f0, 0xe5b1000c\n"
        ".word 0xe3500000, 0x10811000, 0xe0840084, 0xe0800204\n"
        ".word 0x03a01000, 0xe0830100, 0xe2800004, 0xeb029976\n"
        ".word 0xe59d1058, 0xe2840001, 0xea000033, 0xe1b00004\n"
        ".word 0x0a000032, 0xe5901000, 0xe5911008, 0xe12fff31\n"
        ".word 0xe59f16a0, 0xe1500001, 0x01a08004, 0x02814000\n"
        ".word 0x1a00002a, 0xe5980000, 0xe5901008, 0xe1a00008\n"
        ".word 0xe12fff31, 0xe1500004, 0x0a000003, 0xe5900000\n"
        ".word 0xe3500000, 0x1afffffa, 0xe1a08006, 0xe59d0054\n"
        ".word 0xe1d010f0, 0xe0800101, 0xe285100c, 0xe5808264\n"
        ".word 0xe595000c, 0xe3500000, 0x10811000, 0x01a01006\n"
        ".word 0xe5b1000c, 0xe3500000, 0x10800001, 0xeb028df9\n"
        ".word 0xe6bf2070, 0xe595000c, 0xe285100c, 0xe59d3054\n"
        ".word 0xe3500000, 0x10811000, 0x01a01006, 0xe1d340f0\n"
        ".word 0xe5b1000c, 0xe3500000, 0x10811000, 0xe0840084\n"
        ".word 0xe0800204, 0x03a01000, 0xe0830100, 0xe2800004\n"
        ".word 0xeb029941, 0xe59d1054, 0xe2840001, 0xe1c100b0\n"
        ".word 0xe2855010, 0xe155000b, 0x1afffee9, 0xe59d0064\n"
        ".word 0xe5900000, 0xe5b01058, 0xe3510000, 0x10800001\n"
        ".word 0x03a00000, 0xe3500000, 0x1280501c, 0xe59d0064\n"
        ".word 0x03a05000, 0xe5900000, 0xe5900054, 0xe085a200\n"
        ".word 0xe155000a, 0x0a000054, 0xe59f059c, 0xe0891109\n"
        ".word 0xe3a07000, 0xe3a0b001, 0xe0804101, 0xe595100c\n"
        ".word 0xe285000c, 0xe3510000, 0x10816000, 0x01a06007\n"
        ".word 0xeb028d93, 0xe1a08000, 0xe320f000, 0xeb028d97\n"
        ".word 0xe28dc028, 0xe3a01008, 0xe3a03004, 0xe5cdb024\n"
        ".word 0xe88c008a, 0xe28d1038, 0xe58d7034, 0xe8810880\n"
        ".word 0xe1a02000, 0xe28d0020, 0xe1a01008, 0xe58d7040\n"
        ".word 0xe5cdb044, 0xe58d6020, 0xeb028d74, 0xe59f8514\n"
        ".word 0xe1b06000, 0x0a000008, 0xe5960000, 0xe5901008\n"
        ".word 0xe1a00006, 0xe12fff31, 0xe1500008, 0x0a000003\n"
        ".word 0xe5900000, 0xe3500000, 0x1afffffa, 0xe1a06007\n"
        ".word 0xe59d2018, 0xe59d3014, 0xe59d101c, 0xe28d0010\n"
        ".word 0xe0422003, 0xe3c11103, 0xe1510142, 0xca000006\n"
        ".word 0xe3510000, 0x03a01001, 0x11a01081, 0xeb023e43\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000005, 0xe59d0018\n"
        ".word 0xe3500000, 0x15806000, 0xe59d0018, 0xe2800004\n"
        ".word 0xe58d0018, 0xe59f84a4, 0xe3560000, 0x0a000008\n"
        ".word 0xe5960000, 0xe5901008, 0xe1a00006, 0xe12fff31\n"
        ".word 0xe1500008, 0x0a000003, 0xe5900000, 0xe3500000\n"
        ".word 0x1afffffa, 0xe1a06007, 0xe1d400f0, 0xe2855010\n"
        ".word 0xe155000a, 0xe0840100, 0xe5806004, 0xe1d400b0\n"
        ".word 0xe2800001, 0xe1c400b0, 0x1affffaf, 0xe59d5014\n"
        ".word 0xe59d6018, 0xe1a07005, 0xe1550006, 0x0a00000b\n"
        ".word 0xe1570006, 0xe1a04007, 0x0a000005, 0xe5950000\n"
        ".word 0xe5941000, 0xebfcc125, 0xe2844004, 0xe1540006\n"
        ".word 0x1afffff9, 0xe2855004, 0xe1550006, 0x1afffff3\n"
        ".word 0xe1a00009, 0xeb02120d, 0xe1a07000, 0xe1a00009\n"
        ".word 0xeb021206, 0xe1a08000, 0xe28d0014, 0xe8900050\n"
        ".word 0xe1540006, 0x0a00002f, 0xe5941000, 0xe591000c\n"
        ".word 0xe3500000, 0x1a000028, 0xe597000c, 0xe1a05001\n"
        ".word 0xe3500000, 0x0a000005, 0xe1500001, 0x0a000022\n"
        ".word 0xeb023e35, 0xe3500000, 0xe320f000, 0x1a00001e\n"
        ".word 0xe595100c, 0xe1a0a005, 0xe287b010, 0xe3510000\n"
        ".word 0x1a000019, 0xe59b200c, 0xe59b3008, 0xe59b1010\n"
        ".word 0xe28b5004, 0xe0422003, 0xe3c11103, 0xe1510142\n"
        ".word 0xe3a00001, 0xca000007, 0xe3510000, 0x03a01001\n"
        ".word 0x11a01081, 0xe1a00005, 0xeb023de8, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000008, 0xe5951008, 0xe3510000\n"
        ".word 0x1581a000, 0xe5951008, 0xe3500000, 0xe2811004\n"
        ".word 0xe5851008, 0x159b0000, 0x158a000c, 0xe2844004\n"
        ".word 0xe1540006, 0x1affffcf, 0xe28d0014, 0xe8900050\n"
        ".word 0xe1540006, 0x0a00002f, 0xe5941000, 0xe591000c\n"
        ".word 0xe3500000, 0x1a000028, 0xe598000c, 0xe1a05001\n"
        ".word 0xe3500000, 0x0a000005, 0xe1500001, 0x0a000022\n"
        ".word 0xeb023e01, 0xe3500000, 0xe320f000, 0x1a00001e\n"
        ".word 0xe595100c, 0xe1a07005, 0xe288a010, 0xe3510000\n"
        ".word 0x1a000019, 0xe59a200c, 0xe59a3008, 0xe59a1010\n"
        ".word 0xe28a5004, 0xe0422003, 0xe3c11103, 0xe1510142\n"
        ".word 0xe3a00001, 0xca000007, 0xe3510000, 0x03a01001\n"
        ".word 0x11a01081, 0xe1a00005, 0xeb023db4, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000008, 0xe5951008, 0xe3510000\n"
        ".word 0x15817000, 0xe5951008, 0xe3500000, 0xe2811004\n"
        ".word 0xe5851008, 0x159a0000, 0x1587000c, 0xe2844004\n"
        ".word 0xe1540006, 0x1affffcf, 0xe59d0064, 0xe5900000\n"
        ".word 0xe5b01060, 0xe3510000, 0x10800001, 0x03a00000\n"
        ".word 0xe3500000, 0x1280501c, 0xe59d0064, 0x03a05000\n"
        ".word 0xe5900000, 0xe590005c, 0xe085a200, 0xe155000a\n"
        ".word 0x0a000070, 0xe59f0218, 0xe3a0b000, 0xe0804309\n"
        ".word 0xe595100c, 0xe285000c, 0xe3510000, 0x10816000\n"
        ".word 0x01a0600b, 0xeb028cb9, 0xe58d0008, 0xe320f000\n"
        ".word 0xeb028caf, 0xe3a03001, 0xe28d2054, 0xe5cd303c\n"
        ".word 0xe1a0700b, 0xe58db048, 0xe58db04c, 0xe58db050\n"
        ".word 0xe8820088, 0xe28d2040, 0xe3a08008, 0xe3a0c004\n"
        ".word 0xe8821100, 0xe1a01000, 0xe59d2008, 0xe28d0038\n"
        ".word 0xe5cd305c, 0xe58d6038, 0xeb028c90, 0xe59f81a4\n"
        ".word 0xe1b06000, 0x0a000008, 0xe5960000, 0xe5901008\n"
        ".word 0xe1a00006, 0xe12fff31, 0xe1500008, 0x0a000003\n"
        ".word 0xe5900000, 0xe3500000, 0x1afffffa, 0xe1a06007\n"
        ".word 0xe5941008, 0xe5942004, 0xe594000c, 0xe0412002\n"
        ".word 0xe3c01103, 0xe1510142, 0xca000033, 0xe3510000\n"
        ".word 0x03a07001, 0x11a07081, 0xe3c00103, 0xe1500007\n"
        ".word 0xaa00002d, 0xe5940000, 0xe3500000, 0x0a000030\n"
        ".word 0xe594000c, 0xe2000103, 0xe3500101, 0x1a00002c\n"
        ".word 0xe5940000, 0xe1a01107, 0xe5902000, 0xe5923008\n"
        ".word 0xe3a02020, 0xe12fff33, 0xe1a08000, 0xe1c400d4\n"
        ".word 0xe3a02000, 0xe58d2020, 0xe1500001, 0x11a02008\n"
        ".word 0x0a00000a, 0xe3520000, 0x1590c000, 0xe2800004\n"
        ".word 0x1582c000, 0xe1500001, 0xe2822004, 0x1afffff8\n"
        ".word 0xe1c400d4, 0xe0410000, 0xe1a00140, 0xe58d0020\n"
        ".word 0xe5941004, 0xe3510000, 0x0a000003, 0xe5940000\n"
        ".word 0xe5902000, 0xe592200c, 0xe12fff32, 0xe59d0020\n"
        ".word 0xe0881100, 0xe5841008, 0xe5848004, 0xe594000c\n"
        ".word 0xe2000103, 0xe1801007, 0xe584100c, 0xe5940008\n"
        ".word 0xe3500000, 0x15806000, 0xe5940008, 0xe2800004\n"
        ".word 0xe5840008, 0xe59f0070, 0xe2855010, 0xe155000a\n"
        ".word 0xe7806109, 0x1affff91, 0xe59d0014, 0xe58d0018\n"
        ".word 0xe59d0010, 0xe3500000, 0x159d0014, 0x13500000\n"
        ".word 0x0a000004, 0xe59d0010, 0xe59d1014, 0xe5902000\n"
        ".word 0xe592200c, 0xe12fff32, 0xe28dd06c, 0xe8bd8ff0\n"
        ".word 0x004d9880, 0x004d9d88, 0x0044e858, 0x00471f18\n"
        ".word 0x00472048, 0x004722d0, 0x00472110, 0x004daca0\n"
        ".word 0x00472030, 0x004dace0, 0x00472238, 0x00464aac\n"
    );
}

// DECOMP_FUNC(0x00314680, 2924)
// Capstone ARM: 728 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00314680() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd094, 0xe5907040\n"
        ".word 0xe5901034, 0xe5972034, 0xe1510002, 0xda000001\n"
        ".word 0xe3520000, 0x1a0002ca, 0xe597204c, 0xe590003c\n"
        ".word 0xe58d2000, 0xe597a038, 0xe5906000, 0xe5900004\n"
        ".word 0xe3520000, 0x0a0002c2, 0xe5d72055, 0xe3520000\n"
        ".word 0x0a000001, 0xe3510000, 0x0a00005b, 0xe3a01000\n"
        ".word 0xe58d1084, 0xe5971050, 0xe58d107c, 0xe5901008\n"
        ".word 0xed9f9acb, 0xe5b14030, 0xe5915008, 0xe5901054\n"
        ".word 0xe3811021, 0xe5801054, 0xe5970058, 0xebfcc9b9\n"
        ".word 0xe59f8310, 0xe5981100, 0xe58d1058, 0xe5981104\n"
        ".word 0xe58d1070, 0xe5981108, 0xe58d1088, 0xe598010c\n"
        ".word 0xe58d0078, 0xe597005c, 0xebfcc9ae, 0xed9d0a00\n"
        ".word 0xed971a11, 0xedd70a12, 0xeef81ac0, 0xeeb82ac0\n"
        ".word 0xe5d70054, 0xedd8ca40, 0xed98ba41, 0xed98ca42\n"
        ".word 0xedd8aa43, 0xedd7ba28, 0xe58d0074, 0xe35a0000\n"
        ".word 0xee210a21, 0xee600a82, 0xe3a09000, 0xeebd0ac0\n"
        ".word 0xeefd0ae0, 0xed8d0a10, 0xedcd0a03, 0xda000290\n"
        ".word 0xe59d1000, 0xeef0da49, 0xee100a90, 0xed9ffaa2\n"
        ".word 0xeddffaa2, 0xeddfeaa2, 0xed9feaa2, 0xed9faaa2\n"
        ".word 0xe0410000, 0xe58d008c, 0xe5968000, 0xe3780002\n"
        ".word 0x0a00027d, 0xe3780001, 0x0a000023, 0xe59d0000\n"
        ".word 0xe1500008, 0xdeb00a6d, 0xd3a00000, 0xca000097\n"
        ".word 0xe3a01000, 0xe0802080, 0xe6bf3f31, 0xe6bfcf31\n"
        ".word 0xe6bfbf31, 0xe0842102, 0xe6bf8f31, 0xe0851100\n"
        ".word 0xed820a00, 0xed820a01, 0xe1a0bc2b, 0xed820a02\n"
        ".word 0xe1a03823, 0xe5c1b000, 0xe1a0c42c, 0xe5c13001\n"
        ".word 0xe2800001, 0xe5c1c002, 0xe3500004, 0xe5c18003\n"
        ".word 0xbaffffea, 0xe59d0074, 0xe3500000, 0x13e00000\n"
        ".word 0x03e00001, 0xe5860000, 0xea00025b, 0xe3a01001\n"
        ".word 0xe58d1084, 0xe58da07c, 0xeaffffa3, 0xe59d007c\n"
        ".word 0xe3500000, 0x0a000254, 0xe3a00000, 0xebfcdc74\n"
        ".word 0xeef00a4f, 0xe3a00000, 0xee200a20, 0xed860a01\n"
        ".word 0xebfcdc6f, 0xeef08a4e, 0xedd70a1b, 0xedd71a1a\n"
        ".word 0xe3a00000, 0xee381ae0, 0xee001a20, 0xee218a21\n"
        ".word 0xebfcdc67, 0xedd70a1d, 0xed972a1c, 0xed9d1a00\n"
        ".word 0xee781ae0, 0xed868a03, 0xeeb81ac1, 0xe3a00000\n"
        ".word 0xee401a20, 0xee210a82, 0xee700a48, 0xee800a81\n"
        ".word 0xed860a04, 0xebfcdc5a, 0xedd70a1f, 0xedd71a1e\n"
        ".word 0xe3a00000, 0xee381ae0, 0xee001a20, 0xee218a21\n"
        ".word 0xebfcdc53, 0xedd70a21, 0xed972a20, 0xed9d1a00\n"
        ".word 0xee781ae0, 0xed868a05, 0xeeb81ac1, 0xe3a00000\n"
        ".word 0xee401a20, 0xee210a82, 0xee300a48, 0xeec00a01\n"
        ".word 0xedc60a06, 0xebfcdc46, 0xedd70a23, 0xedd71a22\n"
        ".word 0xe3a00000, 0xee381ae0, 0xee001a20, 0xee218a21\n"
        ".word 0xebfcdc3f, 0xedd70a25, 0xed972a24, 0xed9d1a00\n"
        ".word 0xee781ae0, 0xed868a07, 0xeeb81ac1, 0xe3a00000\n"
        ".word 0xee401a20, 0xee210a82, 0xee300a48, 0xeec00a01\n"
        ".word 0xedc60a08, 0xebfcdc32, 0xedd70a19, 0xedd71a18\n"
        ".word 0xe3a00000, 0xee381ae0, 0xee001a20, 0xee210a21\n"
        ".word 0xed860a09, 0xebfcdc2a, 0xedd70a27, 0xedd71a26\n"
        ".word 0xe59d0084, 0xee381ae0, 0xe3500000, 0xe3a00000\n"
        ".word 0xee001a20, 0xee210a21, 0xed860a02, 0x05860000\n"
        ".word 0x0a000013, 0xebfcdbf1, 0xe59d1000, 0xe320f000\n"
        ".word 0xebfec88e, 0xee001a10, 0xedd61a03, 0xed963a04\n"
        ".word 0xed961a05, 0xedd62a06, 0xedd60a07, 0xeeb80a40\n"
        ".word 0xed962a08, 0xee431a00, 0xee021a80, 0xee420a00\n"
        ".word 0xeebd0ac0, 0xedc61a03, 0xed861a05, 0xedc60a07\n"
        ".word 0xed860a00, 0xe59d007c, 0xe2400001, 0xe58d007c\n"
        ".word 0xea0001e5, 0x00000000, 0x004ea81c, 0x40c90fdb\n"
        ".word 0x3f000000, 0x4222f983, 0x3f800000, 0x437f0000\n"
        ".word 0xee008a10, 0xe2860004, 0xeef01a6f, 0xecd00a02\n"
        ".word 0xedd68a07, 0xedd69a05, 0xeeb80ac0, 0xee2b2a80\n"
        ".word 0xee021a21, 0xee210a00, 0xee300a80, 0xeef00a6e\n"
        ".word 0xee20da20, 0xeeb00a4d, 0xebfe8a49, 0xeeb08a40\n"
        ".word 0xeeb00a4d, 0xebfe8a60, 0xeeb04a4e, 0xeef01a40\n"
        ".word 0xee281a28, 0xee602a28, 0xee600a29, 0xe51f207c\n"
        ".word 0xee340a68, 0xeeb02a6d, 0xee683a29, 0xe2820c01\n"
        ".word 0xed821a40, 0xed820a41, 0xedc22a42, 0xed824a43\n"
        ".word 0xed923a40, 0xed920a41, 0xedd22a42, 0xee231a03\n"
        ".word 0xee001a00, 0xee021aa2, 0xeeb10ac1, 0xeeb40ac2\n"
        ".word 0xeef1fa10, 0xda000006, 0xeec34a00, 0xed901a01\n"
        ".word 0xedc04a00, 0xee813a00, 0xed803a01, 0xee821a80\n"
        ".word 0xed801a02, 0xe51f30e4, 0xeef12a48, 0xeeb01a49\n"
        ".word 0xe2831c01, 0xeeb00a49, 0xe8915804, 0xe2831e12\n"
        ".word 0xe59f06b8, 0xe8815804, 0xe2831c01, 0xecc11a03\n"
        ".word 0xe2831c01, 0xed932a40, 0xedd61a09, 0xee222a21\n"
        ".word 0xed832a40, 0xed932a41, 0xee222a21, 0xed832a41\n"
        ".word 0xed932a42, 0xee222a21, 0xed832a42, 0xed932a43\n"
        ".word 0xee621a21, 0xedc31a43, 0xecd11a04, 0xe2831f41\n"
        ".word 0xedc33a40, 0xec810a03, 0xe2831e11, 0xecc11a04\n"
        ".word 0xe2831c01, 0xed935a44, 0xedd34a40, 0xee744a85\n"
        ".word 0xedc34a40, 0xedd34a41, 0xed935a45, 0xee744a85\n"
        ".word 0xedc34a41, 0xedd34a42, 0xed935a46, 0xee744a85\n"
        ".word 0xedc34a42, 0xed935a47, 0xedd34a43, 0xee744a85\n"
        ".word 0xedc34a43, 0xe8911004, 0xe593110c, 0xe593b108\n"
        ".word 0xe580100c, 0xe580b008, 0xe8801004, 0xe5842018\n"
        ".word 0xe5901004, 0xe584101c, 0xe5901008, 0xe5841020\n"
        ".word 0xed935a44, 0xedd34a40, 0xee744ac5, 0xedc34a40\n"
        ".word 0xedd34a41, 0xed935a45, 0xee744ac5, 0xedc34a41\n"
        ".word 0xedd34a42, 0xed935a46, 0xee744ac5, 0xedc34a42\n"
        ".word 0xed935a47, 0xedd34a43, 0xee744ac5, 0xedc34a43\n"
        ".word 0xed935a44, 0xedd34a40, 0xe2831c01, 0xee744ac5\n"
        ".word 0xedc34a40, 0xedd34a41, 0xed935a45, 0xee744ac5\n"
        ".word 0xedc34a41, 0xedd34a42, 0xed935a46, 0xee744ac5\n"
        ".word 0xedc34a42, 0xed935a47, 0xedd34a43, 0xee744ac5\n"
        ".word 0xedc34a43, 0xe8911004, 0xe593110c, 0xe593b108\n"
        ".word 0xe580100c, 0xe580b008, 0xe8801004, 0xe5842024\n"
        ".word 0xe5901004, 0xe5841028, 0xe5901008, 0xe584102c\n"
        ".word 0xe2831e12, 0xe8915804, 0xe2831e11, 0xe8815804\n"
        ".word 0xe2831f41, 0xe2832e11, 0xed935a44, 0xedd64a03\n"
        ".word 0xe283ee11, 0xee255a24, 0xed835a44, 0xed935a45\n"
        ".word 0xee255a24, 0xed835a45, 0xed935a46, 0xee255a24\n"
        ".word 0xed835a46, 0xed935a47, 0xee654a24, 0xedc34a47\n"
        ".word 0xedc33a40, 0xec810a03, 0xe2831c01, 0xedd30a44\n"
        ".word 0xed930a40, 0xee300a20, 0xed830a40, 0xed930a41\n"
        ".word 0xedd30a45, 0xee300a20, 0xed830a41, 0xed930a42\n"
        ".word 0xedd30a46, 0xee300a20, 0xed830a42, 0xedd30a47\n"
        ".word 0xed930a43, 0xee300a20, 0xed810a03, 0xe2831c01\n"
        ".word 0xecc21a04, 0xe58d2018, 0xe59dc018, 0xe2832c01\n"
        ".word 0xe58d2024, 0xed930a40, 0xeddc0a00, 0xe2832c01\n"
        ".word 0xe1a0b00e, 0xee300a20, 0xed830a40, 0xe59dc018\n"
        ".word 0xed930a41, 0xeddc0a01, 0xee300a20, 0xed830a41\n"
        ".word 0xe59dc018, 0xed930a42, 0xeddc0a02, 0xee300a20\n"
        ".word 0xed810a02, 0xe59dc018, 0xed910a03, 0xeddc0a03\n"
        ".word 0xe1a0c002, 0xee300a20, 0xed810a03, 0xe59d1024\n"
        ".word 0xec910a04, 0xec800a04, 0xed840a00, 0xe5901004\n"
        ".word 0xe5841004, 0xe5901008, 0xe5841008, 0xed920a00\n"
        ".word 0xedde0a00, 0xe2831c01, 0xee300a60, 0xed820a00\n"
        ".word 0xed920a01, 0xedde0a01, 0xee300a60, 0xed820a01\n"
        ".word 0xed920a02, 0xedde0a02, 0xee300a60, 0xed820a02\n"
        ".word 0xedde0a03, 0xed920a03, 0xee300a60, 0xed820a03\n"
        ".word 0xed9c0a00, 0xeddb0a00, 0xee300a60, 0xed8c0a00\n"
        ".word 0xed9c0a01, 0xeddb0a01, 0xee300a60, 0xed8c0a01\n"
        ".word 0xed9c0a02, 0xeddb0a02, 0xee300a60, 0xed8c0a02\n"
        ".word 0xeddb0a03, 0xed9c0a03, 0xee300a60, 0xed8c0a03\n"
        ".word 0xe8911006, 0xe593310c, 0xe580300c, 0xe8801006\n"
        ".word 0xe584100c, 0xe5901004, 0xe5841010, 0xe5900008\n"
        ".word 0xe5840014, 0xe286000c, 0xec900a02, 0xe2860014\n"
        ".word 0xee300a20, 0xed860a03, 0xec900a04, 0xe59d0040\n"
        ".word 0xee300a20, 0xee311a21, 0xe1580000, 0xed861a07\n"
        ".word 0xed860a05, 0xaa000005, 0xee008a10, 0xeddd0a10\n"
        ".word 0xeef80ae0, 0xeeb80ac0, 0xee804a20, 0xea000009\n"
        ".word 0xe59d000c, 0xe1580000, 0xda000006, 0xe59d0000\n"
        ".word 0xed9d0a23, 0xe0400008, 0xee000a90, 0xeeb80ac0\n"
        ".word 0xeef80ae0, 0xee804a80, 0xe59f02f4, 0xed9d0a1c\n"
        ".word 0xeddd0a22, 0xed9d1a1e, 0xed903a00, 0xedd03a01\n"
        ".word 0xe2800008, 0xeef02a6a, 0xecd04a02, 0xeef01a4b\n"
        ".word 0xe59f02d0, 0xeeb02a4c, 0xe59f12c8, 0xe288b001\n"
        ".word 0xec803a02, 0xe2800008, 0xe2412010, 0xecc04a02\n"
        ".word 0xe2823000, 0xe59f02ac, 0xed903a00, 0xee233a04\n"
        ".word 0xed803a00, 0xed903a01, 0xee233a04, 0xed803a01\n"
        ".word 0xed903a02, 0xee233a04, 0xed803a02, 0xed903a03\n"
        ".word 0xee233a04, 0xed803a03, 0xe2400010, 0xece0ca01\n"
        ".word 0xecc01a03, 0xe2820000, 0xed912a00, 0xedd21a00\n"
        ".word 0xee611a82, 0xedc21a00, 0xedd21a01, 0xed912a01\n"
        ".word 0xee611a82, 0xedc21a01, 0xedd21a02, 0xed912a02\n"
        ".word 0xee611a82, 0xedc21a02, 0xed912a03, 0xedd21a03\n"
        ".word 0xe2851004, 0xee611a82, 0xedc21a03, 0xe58d0008\n"
        ".word 0xedd31a00, 0xe1a00003, 0xee611a8a, 0xeefc1ae1\n"
        ".word 0xee112a90, 0xedd31a01, 0xee611a8a, 0xe1a02c02\n"
        ".word 0xeefc1ae1, 0xee113a90, 0xedd01a02, 0xe20330ff\n"
        ".word 0xee611a8a, 0xeefc1ae1, 0xee11ca90, 0xedd01a03\n"
        ".word 0xe20cc0ff, 0xee611a8a, 0xeefc1ae1, 0xee110a90\n"
        ".word 0xe20000ff, 0xe1822803, 0xe182240c, 0xe1800002\n"
        ".word 0xe6bf2f30, 0xe6bfef30, 0xe6bf3f30, 0xe1a0c822\n"
        ".word 0xe6bf2f30, 0xe1a0ec2e, 0xe5c5e000, 0xe1a08422\n"
        ".word 0xe5c5c001, 0xe6bfcf30, 0xe5c58002, 0xe5c5c003\n"
        ".word 0xe6bfcf30, 0xe6bf2f30, 0xe1a03423, 0xe1a0cc2c\n"
        ".word 0xe1a02822, 0xe5c1c000, 0xe5c12001, 0xe6bf2f30\n"
        ".word 0xe5c13002, 0xe5c12003, 0xe59d0008, 0xeddd1a16\n"
        ".word 0xe59f1160, 0xece01a01, 0xe2412010, 0xec800a03\n"
        ".word 0xe2850008, 0xedd10a00, 0xe58d0008, 0xed920a00\n"
        ".word 0xe2823000, 0xee200a20, 0xed820a00, 0xed920a01\n"
        ".word 0xedd10a01, 0xee200a20, 0xed820a01, 0xed920a02\n"
        ".word 0xedd10a02, 0xee200a20, 0xed820a02, 0xedd10a03\n"
        ".word 0xed920a03, 0xe285100c, 0xe58d1014, 0xee200a20\n"
        ".word 0xed820a03, 0xed930a01, 0xedd30a00, 0xee200a0a\n"
        ".word 0xee600a8a, 0xeebc0ac0, 0xeefc0ae0, 0xee101a10\n"
        ".word 0xed930a02, 0xee100a90, 0xe20110ff, 0xee200a0a\n"
        ".word 0xe1a00c00, 0xe1800801, 0xeebc0ac0, 0xee102a10\n"
        ".word 0xed930a03, 0xe20220ff, 0xee200a0a, 0xe1800402\n"
        ".word 0xeebc0ac0, 0xee103a10, 0xe20330ff, 0xe183e000\n"
        ".word 0xe6bf0f3e, 0xe1a01820, 0xe6bf0f3e, 0xe1a02420\n"
        ".word 0xe6bf0f3e, 0xe1a03820, 0xe6bf0f3e, 0xe1a0c420\n"
        ".word 0xe6bf0f3e, 0xe1a08c20, 0xe59d0008, 0xe5c08000\n"
        ".word 0xe59d0008, 0xe5c01001, 0xe59d0008, 0xe6bf1f3e\n"
        ".word 0xe5c02002, 0xe59d0008, 0xe5c01003, 0xe6bf0f3e\n"
        ".word 0xe59d1014, 0xe1a00c20, 0xe5c10000, 0xe59d1014\n"
        ".word 0xe6bf0f3e, 0xe5c13001, 0xe59d1014, 0xe5c1c002\n"
        ".word 0xe59d1014, 0xe5c10003, 0xe586b000, 0xe2899001\n"
        ".word 0xe159000a, 0xe2866028, 0xe2844030, 0xe2855010\n"
        ".word 0xbafffd78, 0xe28dd094, 0xecbd8b10, 0xe8bd8ff0\n"
        ".word 0x00472550, 0x00472520, 0x004ea92c\n"
    );
}

// DECOMP_FUNC(0x003fa05c, 2928)
// Capstone ARM: 731 instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003fa05c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003fa05c");
extern "C" u32 __h18_lift_003fa05c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x54u);
    r4 = r0;
    r7 = r2;
    r1 = _cfg_rd8(r2);
    r5 = _cfg_rd32((sp + 0x58u));
    _cfg_wr32((sp + 0x10u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fab90; }
L_003fa080:;
    r0 = _cfg_rd8s(r7);
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_003fa0a4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    if (Z) { goto L_003fab38; }
L_003fa098:;
    r5 = (r5) - (0x1u);
    _cfg_wr8(r4, r0);
    goto L_003fab38;
L_003fa0a4:;
    r0 = 0x0u;
    r1 = r7;
    r11 = r0;
    r9 = (~(0x0u));
    r3 = 0xau;
    r2 = 0x57u;
    _cfg_wr32((sp + 0x34u), r0);
L_003fa0c0:;
    r0 = _cfg_rd8s((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x34u)); }
    if (Z) { r0 = (r0) | (0x1u); }
    if (Z) { goto L_003fa164; }
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (Z) { goto L_003fa10c; }
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x34u)); }
    if (Z) { r0 = (r0) | (0x8u); }
    if (Z) { goto L_003fa164; }
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x34u)); }
    if (Z) { r0 = (r0) | (0x10u); }
    if (Z) { goto L_003fa164; }
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (Z) { goto L_003fa16c; }
    goto L_003fa120;
L_003fa10c:;
    r0 = _cfg_rd8((r7 - 0x1u));
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x34u)); }
    if (Z) { r0 = (r0) | (0x2u); }
    if (Z) { goto L_003fa164; }
L_003fa120:;
    r0 = _cfg_rd8s(r7);
    r0 = (r0) - (0x30u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C || Z) { r0 = (~(0x2fu)); }
    if (C && !Z) { goto L_003fa154; }
L_003fa134:;
    r12 = _cfg_rd8s(r7);
    lr = _cfg_rd8s((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    r6 = (r11) + ((r11 << 2u));
    r6 = (r0) + ((r6 << 1u));
    lr = (lr) - (0x30u);
    (void)_cfg_sub_f(lr, 0x9u, N, Z, C, V);
    r11 = (r12) + (r6);
    if (!C || Z) { goto L_003fa134; }
L_003fa154:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x2eu, N, Z, C, V);
    if (Z) { goto L_003fa198; }
    goto L_003fa1d8;
L_003fa164:;
    _cfg_wr32((sp + 0x34u), r0);
    goto L_003fa0c0;
L_003fa16c:;
    r0 = _cfg_rd32((sp + 0x60u));
    r7 = (r7) + (0x1u);
    r11 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003fa154; }
    r0 = _cfg_rd32((sp + 0x34u));
    r11 = (0x0u) - (r11);
    r0 = (r0) | (0x8u);
    _cfg_wr32((sp + 0x34u), r0);
    goto L_003fa154;
L_003fa198:;
    r0 = _cfg_rd8s((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (Z) { goto L_003fa1f0; }
    r0 = (r0) - (0x30u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C || Z) { r0 = (~(0x2fu)); }
    if (C && !Z) { goto L_003fa1d8; }
L_003fa1b8:;
    r12 = _cfg_rd8s(r7);
    lr = (r9) + ((r9 << 2u));
    r6 = _cfg_rd8s((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    r8 = (r0) + ((lr << 1u));
    r9 = (r12) + (r8);
    lr = (r6) - (0x30u);
    (void)_cfg_sub_f(lr, 0x9u, N, Z, C, V);
    if (!C || Z) { goto L_003fa1b8; }
L_003fa1d8:;
    r0 = _cfg_rd8s(r7);
    (void)_cfg_sub_f(r0, 0x68u, N, Z, C, V);
    if (Z) { goto L_003fa20c; }
    (void)_cfg_sub_f(r0, 0x6cu, N, Z, C, V);
    if (!Z) { goto L_003fa228; }
    goto L_003fa25c;
L_003fa1f0:;
    r0 = _cfg_rd32((sp + 0x60u));
    r7 = (r7) + (0x1u);
    r9 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r9 = (~(0x0u)); }
    goto L_003fa1d8;
L_003fa20c:;
    r0 = _cfg_rd8((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    (void)_cfg_sub_f(r0, 0x68u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x34u));
    if (Z) { r7 = (r7) + (0x1u); }
    if (!Z) { r0 = (r0) | (0x40u); }
    if (Z) { r0 = (r0) | (0x100u); }
L_003fa224:;
    _cfg_wr32((sp + 0x34u), r0);
L_003fa228:;
    r0 = _cfg_rd8s(r7);
    (void)_cfg_sub_f(r0, 0x6eu, N, Z, C, V);
    if (Z) { goto L_003faab8; }
    if (N == V) { goto L_003fa28c; }
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (Z) { goto L_003fa7dc; }
    if (!Z && (N == V)) { goto L_003fa278; }
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (Z) { goto L_003fab20; }
    (void)_cfg_sub_f(r0, 0x58u, N, Z, C, V);
    if (Z) { r2 = 0x37u; }
    if (!Z) { goto L_003fab40; }
    goto L_003fa2c0;
L_003fa25c:;
    r0 = _cfg_rd8((r7 + 0x1u));
    r7 = (r7 + 0x1u);
    (void)_cfg_sub_f(r0, 0x6cu, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x34u));
    if (Z) { r7 = (r7) + (0x1u); }
    if (!Z) { r0 = (r0) | (0x20u); }
    if (Z) { r0 = (r0) | (0x80u); }
    goto L_003fa224;
L_003fa278:;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x69u, N, Z, C, V); }
    if (!Z) { goto L_003fab40; }
    r0 = _cfg_rd32((sp + 0x34u));
    goto L_003fa2d0;
L_003fa28c:;
    (void)_cfg_sub_f(r0, 0x73u, N, Z, C, V);
    if (Z) { goto L_003fa900; }
    if (N == V) { goto L_003fa2b0; }
    (void)_cfg_sub_f(r0, 0x6fu, N, Z, C, V);
    if (Z) { r3 = 0x8u; }
    if (Z) { goto L_003fa2c4; }
    (void)_cfg_sub_f(r0, 0x70u, N, Z, C, V);
    if (!Z) { goto L_003fab40; }
    goto L_003fa7c8;
L_003fa2b0:;
    (void)_cfg_sub_f(r0, 0x75u, N, Z, C, V);
    if (Z) { goto L_003fa2c4; }
    (void)_cfg_sub_f(r0, 0x78u, N, Z, C, V);
    if (!Z) { goto L_003fab40; }
L_003fa2c0:;
    r3 = 0x10u;
L_003fa2c4:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) | (0x1000u);
    _cfg_wr32((sp + 0x34u), r0);
L_003fa2d0:;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r10 = 0x0u;
    if (Z) { goto L_003fa2e8; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((sp + 0x34u), r0);
L_003fa2e8:;
    r0 = _cfg_rd32((sp + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r9 = 0x1u; }
    if (N == V) { r0 = (r0) & ~(0x10u); }
    if (N == V) { _cfg_wr32((sp + 0x34u), r0); }
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) & (0x100u);
    if (Z) { goto L_003fa3e0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa32c; }
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = 0x0u;
    r12 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    r6 = (r12) & (0xffu);
    goto L_003fa380;
L_003fa32c:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003fa350; }
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = 0x0u;
    r12 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    r6 = ((r12) & 0xFFFFu);
    goto L_003fa380;
L_003fa350:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    r0 = _cfg_rd32((sp + 0x60u));
    if (Z) { goto L_003fa374; }
    r0 = (r0) + (0x7u);
    r0 = (r0) & ~(0x7u);
    r6 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    goto L_003fa37c;
L_003fa374:;
    r6 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r1 = 0x0u;
L_003fa37c:;
    _cfg_wr32((sp + 0x60u), r0);
L_003fa380:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) & ~(0x3u);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    _cfg_wr32((sp + 0x34u), r0);
    if (Z) { goto L_003fa4bc; }
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (Z) { goto L_003fa3a8; }
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_003fa3cc; }
    goto L_003fa4bc;
L_003fa3a8:;
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003fa3c4; }
    r0 = (r2) + (0x21u);
    r3 = 0x30u;
    _cfg_wr8((sp + 0x30u), r0);
    r10 = 0x2u;
    _cfg_wr8((sp + 0x31u), r3);
L_003fa3c4:;
    r8 = 0x0u;
    goto L_003fa59c;
L_003fa3cc:;
    r0 = 0x30u;
    r10 = 0x1u;
    r8 = 0x0u;
    _cfg_wr8((sp + 0x30u), r0);
    goto L_003fa4dc;
L_003fa3e0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa400; }
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r6, 31u)) >= 32u ? 31u : (_cfg_asr32(r6, 31u)));
    goto L_003fa454;
L_003fa400:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003fa420; }
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    goto L_003fa450;
L_003fa420:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    r0 = _cfg_rd32((sp + 0x60u));
    if (Z) { goto L_003fa448; }
    r0 = (r0) + (0x7u);
    r0 = (r0) & ~(0x7u);
    r6 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    goto L_003fa454;
L_003fa448:;
    r6 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    _cfg_wr32((sp + 0x60u), r0);
L_003fa450:;
    r1 = _cfg_asr32(r1, (_cfg_asr32(r6, 31u)) >= 32u ? 31u : (_cfg_asr32(r6, 31u)));
L_003fa454:;
    _cfg_logic_f((r1) & (0x80000000u), N, Z);
    if (Z) { goto L_003fa47c; }
    r0 = 0x2du;
    r12 = (~(r6));
    _cfg_wr8((sp + 0x30u), r0);
    r6 = _cfg_add_f(r12, 0x1u, N, Z, C, V);
    r0 = (~(r1));
    r10 = 0x1u;
    r1 = (r0) + (0x0u) + (C ? 1u : 0u);
    goto L_003fa4bc;
L_003fa47c:;
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003fa4bc; }
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003fa4a4; }
    r0 = 0x2bu;
    r10 = 0x1u;
    _cfg_wr8((sp + 0x30u), r0);
    goto L_003fa4bc;
L_003fa4a4:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003fa4bc; }
    r0 = 0x20u;
    r10 = 0x1u;
    _cfg_wr8((sp + 0x30u), r0);
L_003fa4bc:;
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_003fa4dc; }
    (void)_cfg_sub_f(r3, 0xau, N, Z, C, V);
    if (Z) { goto L_003fa510; }
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (!Z) { goto L_003fa5d4; }
    goto L_003fa59c;
L_003fa4dc:;
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = (sp) + (0x38u); }
    if (Z) { goto L_003fa5d4; }
L_003fa4e8:;
    r2 = (r6) & (0x7u);
    r3 = (((r1 << 29u)) >= 32u ? 0u : ((r3) << (((r1 << 29u)) & 31u)));
    r2 = (r2) + (0x30u);
    _cfg_wr8((r0 + r8), r2);
    r1 = (((r1 >> 3u)) >= 32u ? 0u : ((r1) >> (((r1 >> 3u)) & 31u)));
    r6 = (r3) | ((r6 >> 3u));
    r2 = (r6) | (r1); _cfg_logic_f(r2, N, Z);
    r8 = (r8) + (0x1u);
    if (!Z) { goto L_003fa4e8; }
    goto L_003fa5d4;
L_003fa510:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa560; }
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003fa5d4; }
L_003fa520:;
    r2 = 0xau;
    r3 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002aa504(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0xau;
    r6 = r0;
    { u64 _p = (static_cast<u64>(r6) * static_cast<u64>(r2)); r0 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_sub_f(r3, r0, N, Z, C, V);
    r2 = (r0) + (0x30u);
    r0 = (sp) + (0x38u);
    _cfg_wr8((r0 + r8), r2);
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    r8 = (r8) + (0x1u);
    if (!Z) { goto L_003fa520; }
    goto L_003fa5d4;
L_003fa560:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0xcccccccdu; }
    if (!Z) { r3 = (sp) + (0x38u); }
    if (Z) { goto L_003fa5d4; }
L_003fa570:;
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r6)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
    r1 = (0x0u) - (r0);
    r1 = (r1) + ((r1 << 2u));
    r1 = (r6) + ((r1 << 1u));
    r6 = r0; _cfg_logic_f(r6, N, Z);
    r0 = (r1) + (0x30u);
    _cfg_wr8((r3 + r8), r0);
    r8 = (r8) + (0x1u);
    if (!Z) { goto L_003fa570; }
    goto L_003fa5d4;
L_003fa59c:;
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r12 = (sp) + (0x38u); }
    if (Z) { goto L_003fa5d4; }
L_003fa5a8:;
    r0 = (r6) & (0xfu);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x30u); }
    r3 = (((r1 << 28u)) >= 32u ? 0u : ((r3) << (((r1 << 28u)) & 31u)));
    if (N == V) { r0 = (r0) + (r2); }
    _cfg_wr8((r12 + r8), r0);
    r1 = (((r1 >> 4u)) >= 32u ? 0u : ((r1) >> (((r1 >> 4u)) & 31u)));
    r6 = (r3) | ((r6 >> 4u));
    r0 = (r6) | (r1); _cfg_logic_f(r0, N, Z);
    r8 = (r8) + (0x1u);
    if (!Z) { goto L_003fa5a8; }
L_003fa5d4:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fa5fc; }
    r0 = _cfg_rd8((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (!Z) { goto L_003fa5fc; }
    r1 = (sp) + (0x38u);
    r0 = 0x30u;
    _cfg_wr8((r1 + r8), r0);
    r10 = 0x0u;
    r8 = (r8) + (0x1u);
L_003fa5fc:;
    r0 = _cfg_rd32((sp + 0x34u));
    r12 = (r9) - (r8);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003fa61c; }
    r0 = (r11) - (r8);
    r0 = (r0) - (r10);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!Z && (N == V)) { r12 = r0; }
L_003fa61c:;
    r0 = _cfg_rd32((sp + 0x34u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = (r11) - (r12); }
    r1 = (r10) + (r8);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r3 = (r11) - (r1);
    if (!Z) { goto L_003fa69c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    lr = 0x20u;
    if (Z || (N != V)) { goto L_003fa69c; }
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    r0 = r5;
    r1 = r3;
    if (C && !Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa694; }
    r1 = (r0) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr8(r4, lr); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003fa694; }
L_003fa678:;
    _cfg_wr8((r4 + r2), lr);
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r4 + r2), lr);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!C) { goto L_003fa678; }
L_003fa694:;
    r5 = (r5) - (r0);
    r4 = (r4) + (r3);
L_003fa69c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (sp) + (0x30u); }
    if (Z || (N != V)) { goto L_003fa6c8; }
L_003fa6a8:;
    r10 = (r10) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r1 + r10));
    if (!Z) { r5 = (r5) - (0x1u); }
    if (!Z) { _cfg_wr8(r4, r0); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r4 = (r4) + (0x1u);
    if (!Z && (N == V)) { goto L_003fa6a8; }
L_003fa6c8:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    lr = 0x30u;
    if (Z || (N != V)) { goto L_003fa728; }
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r0 = r5;
    if (C && !Z) { r0 = r12; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa720; }
    r1 = (r0) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr8(r4, lr); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003fa720; }
L_003fa704:;
    _cfg_wr8((r4 + r2), lr);
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r4 + r2), lr);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!C) { goto L_003fa704; }
L_003fa720:;
    r5 = (r5) - (r0);
    r4 = (r4) + (r12);
L_003fa728:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (sp) + (0x38u); }
    if (Z || (N != V)) { goto L_003fa754; }
L_003fa734:;
    r8 = (r8) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r1 + r8));
    if (!Z) { r5 = (r5) - (0x1u); }
    if (!Z) { _cfg_wr8(r4, r0); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = (r4) + (0x1u);
    if (!Z && (N == V)) { goto L_003fa734; }
L_003fa754:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) & (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x20u; }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003fa7c0; }
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    r0 = r5;
    if (C && !Z) { r0 = r3; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa7b8; }
    r1 = (r0) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr8(r4, r12); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003fa7b8; }
L_003fa79c:;
    _cfg_wr8((r4 + r2), r12);
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r4 + r2), r12);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!C) { goto L_003fa79c; }
L_003fa7b8:;
    r5 = (r5) - (r0);
    r4 = (r4) + (r3);
L_003fa7c0:;
    r7 = (r7) + (0x1u);
    goto L_003fab84;
L_003fa7c8:;
    r0 = _cfg_rd32((sp + 0x34u));
    r9 = 0x8u;
    r0 = (r0) | (0x4u);
    _cfg_wr32((sp + 0x34u), r0);
    goto L_003fa2c0;
L_003fa7dc:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003fab40; }
    r0 = _cfg_rd32((sp + 0x34u));
    r12 = (r11) - (0x1u);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r0 = _cfg_rd32((sp + 0x60u));
    r1 = (r0) + (0x4u);
    _cfg_wr32((sp + 0x60u), r1);
    lr = _cfg_rd32(r0);
    if (Z) { goto L_003fa87c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(lr)));
    if (!Z) { _cfg_wr8(r4, r0); }
    if (!Z) { r5 = (r5) - (0x1u); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r4 = (r4) + (0x1u);
    r3 = 0x20u;
    if (Z || (N != V)) { goto L_003fa7c0; }
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r0 = r5;
    if (C && !Z) { r0 = r12; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa870; }
    r1 = (r0) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr8(r4, r3); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003fa870; }
L_003fa854:;
    _cfg_wr8((r4 + r2), r3);
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r4 + r2), r3);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!C) { goto L_003fa854; }
L_003fa870:;
    r5 = (r5) - (r0);
    r4 = (r4) + (r12);
    goto L_003fa7c0;
L_003fa87c:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r2 = 0x30u; }
    if (Z) { r2 = 0x20u; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fa8e8; }
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r0 = r5;
    if (C && !Z) { r0 = r12; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa8e0; }
    r1 = (r0) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = 0x0u;
    if (Z) { r3 = 0x1u; }
    if (Z) { _cfg_wr8(r4, r2); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003fa8e0; }
L_003fa8c4:;
    _cfg_wr8((r4 + r3), r2);
    r3 = (r3) + (0x1u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r4 + r3), r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (!C) { goto L_003fa8c4; }
L_003fa8e0:;
    r5 = (r5) - (r0);
    r4 = (r4) + (r12);
L_003fa8e8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(lr)));
    if (!Z) { _cfg_wr8(r4, r0); }
    if (!Z) { r5 = (r5) - (0x1u); }
    r4 = (r4) + (0x1u);
    goto L_003fa7c0;
L_003fa900:;
    r1 = _cfg_rd32((sp + 0x60u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x4u);
    _cfg_wr32((sp + 0x60u), r0);
    r2 = _cfg_rd32(r1);
    r0 = 0x0u;
    if (N == V) { goto L_003fa93c; }
    r1 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa954; }
L_003fa928:;
    r0 = (r0) + (0x1u);
    r1 = _cfg_rd8((r2 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fa928; }
    goto L_003fa954;
L_003fa93c:;
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fa954; }
    r1 = _cfg_rd8((r2 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_003fa93c; }
L_003fa954:;
    r1 = _cfg_rd32((sp + 0x34u));
    r6 = (r11) - (r0);
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_003faa08; }
    r12 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fa9a4; }
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r3 = r5;
    if (C && !Z) { r3 = r0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r3; }
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_003fa99c; }
L_003fa988:;
    lr = _cfg_rd8(r2);
    r2 = (r2 + 0x1u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + r1), lr);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003fa988; }
L_003fa99c:;
    r5 = (r5) - (r3);
    r4 = (r4) + (r12);
L_003fa9a4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r3 = 0x20u;
    if (Z || (N != V)) { goto L_003fa7c0; }
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r1 = r5;
    if (C && !Z) { r1 = r6; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fa9fc; }
    r0 = (r1) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x1u; }
    if (Z) { _cfg_wr8(r4, r3); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_003fa9fc; }
L_003fa9e0:;
    _cfg_wr8((r4 + r2), r3);
    r2 = (r2) + (0x1u);
    r0 = (r0) + (0x2u);
    _cfg_wr8((r4 + r2), r3);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (!C) { goto L_003fa9e0; }
L_003fa9fc:;
    r5 = (r5) - (r1);
    r4 = (r4) + (r6);
    goto L_003fa7c0;
L_003faa08:;
    r1 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r12 = 0x30u; }
    if (Z) { r12 = 0x20u; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003faa74; }
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r1 = r5;
    if (C && !Z) { r1 = r6; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003faa6c; }
    r3 = (r1) & (0x1u);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    lr = 0x0u;
    if (Z) { lr = 0x1u; }
    if (Z) { _cfg_wr8(r4, r12); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (C) { goto L_003faa6c; }
L_003faa50:;
    _cfg_wr8((r4 + lr), r12);
    lr = (lr) + (0x1u);
    r3 = (r3) + (0x2u);
    _cfg_wr8((r4 + lr), r12);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    lr = (lr) + (0x1u);
    if (!C) { goto L_003faa50; }
L_003faa6c:;
    r5 = (r5) - (r1);
    r4 = (r4) + (r6);
L_003faa74:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fa7c0; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    r12 = r5;
    if (C && !Z) { r12 = r0; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r12; }
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_003faaac; }
L_003faa98:;
    lr = _cfg_rd8(r2);
    r2 = (r2 + 0x1u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + r3), lr);
    r3 = (r3) + (0x1u);
    if (!Z) { goto L_003faa98; }
L_003faaac:;
    r5 = (r5) - (r12);
    r4 = (r4) + (r0);
    goto L_003fa7c0;
L_003faab8:;
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r4) - (r0);
    if (!Z) { goto L_003fa7c0; }
    r1 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_003faaec; }
    r1 = _cfg_rd32((sp + 0x60u));
    r2 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    _cfg_wr32((sp + 0x60u), r1);
    _cfg_wr16(r2, r0);
    goto L_003fa7c0;
L_003faaec:;
    r1 = _cfg_rd32((sp + 0x34u));
    _cfg_logic_f((r1) & (0x80u), N, Z);
    r1 = _cfg_rd32((sp + 0x60u));
    if (Z) { goto L_003fab10; }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r3 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    _cfg_wr32((sp + 0x60u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_003fa7c0;
L_003fab10:;
    r2 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    _cfg_wr32((sp + 0x60u), r1);
    _cfg_wr32(r2, r0);
    goto L_003fa7c0;
L_003fab20:;
    r2 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (!Z) { goto L_003fab40; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    if (!Z) { goto L_003fa098; }
L_003fab38:;
    r4 = (r4) + (0x1u);
    goto L_003fab84;
L_003fab40:;
    r12 = (r7) - (r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003fab84; }
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    r3 = r5;
    if (C && !Z) { r3 = r12; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r3; }
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_003fab7c; }
L_003fab68:;
    lr = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + r2), lr);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003fab68; }
L_003fab7c:;
    r5 = (r5) - (r3);
    r4 = (r4) + (r12);
L_003fab84:;
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fa080; }
L_003fab90:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { _cfg_wr8(r4, r0); }
    if (!Z) { goto L_003fabb8; }
    r1 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fabb8; }
    r2 = (r1) - (0x1u);
    r1 = _cfg_rd32((sp + 0x10u));
    _cfg_wr8((r1 + r2), r0);
L_003fabb8:;
    r0 = _cfg_rd32((sp + 0x10u));
    sp = (sp) + (0x64u);
    r0 = (r4) - (r0);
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

// DECOMP_FUNC(0x00116954, 2944)
// Capstone ARM: 736 instructions through unconditional pop; 0 trailing data bytes.
extern "C" u32 __h18_lift_00116954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00116954");
extern "C" u32 __h18_lift_00116954(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x14u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r10 = 0x43e188u;
    r5 = r0;
    r1 = _cfg_rd32((r10 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00116994; }
    r0 = _cfg_rd8((r1 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116994; }
    r0 = _cfg_rd8((r1 + 0x7fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00124c48(r0, r1, r2, r3); }
L_00116994:;
    r0 = _cfg_rd8((r5 + 0x83u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001174c4; }
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x35u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001174c8; }
    r1 = 0x0u;
    r0 = 0xeu;
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = 0x44ea00u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x9u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00116a38; case 1u: goto L_00116a38; case 2u: goto L_00116a38; case 3u: goto L_00116a38; case 4u: goto L_00116a38; case 5u: goto L_00116a38; case 6u: goto L_00116a38; case 7u: goto L_00116a38; case 8u: goto L_00116a38; case 9u: goto L_00116a38; case 10u: goto L_00116a38; case 11u: goto L_00116f48; case 12u: goto L_00116eb4; case 13u: goto L_00116f48; case 14u: goto L_00116f48; case 15u: goto L_00116f48; case 16u: goto L_00116a38; case 17u: goto L_00116a38; case 18u: goto L_00116a38; default: break; } }
    goto L_00116f48;
L_00116a38:;
    r9 = 0x44ea00u;
    s[0] = 0x3e8a3d71u;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd8((r5 + 0x9u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    r4 = s[0];
    if (!Z) { goto L_00116ac8; }
    r0 = (r5) + (0xc4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r2 = (r1) + (0x100u);
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00116ac8:;
    r0 = r5;
    r0 = __h18_call_001260b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_00116f48; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116afc; }
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00116afc; }
    r0 = _cfg_rd8((r5 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116d98; }
L_00116afc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00116d98; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_001263e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00116b38; }
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00116c08; }
    r0 = _cfg_rd8((r5 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116c08; }
L_00116b38:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r0 = (r5) + (0x2f4u);
    /* nop/hint */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = (r0) + (r4);
    r0 = (r5) + (0x2f4u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r7 = r0;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x9u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00116c18; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_00116c80; }
    r6 = 0x49381cu;
    r0 = _cfg_rd8((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116bbc; }
    r0 = _cfg_rd8((r5 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116ce8; }
L_00116bbc:;
    r1 = 0x13u;
    r0 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r4;
    r2 = 0x7u;
    r1 = 0xeu;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x15u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = 0x6u;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00116bfc:;
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
L_00116c08:;
    r0 = _cfg_rd32((r5 + 0xcu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_00116f48; }
    goto L_00116d98;
L_00116c18:;
    r1 = 0xe1u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x13u;
    r2 = 0xdfu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xeu;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x15u;
    r2 = 0xdeu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xeu;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00116bfc;
L_00116c80:;
    r1 = 0xe0u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x13u;
    r2 = 0xdfu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xeu;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = 0x15u;
    r2 = 0xdeu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0xeu;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00116bfc;
L_00116ce8:;
    r0 = 0x13u;
    r7 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x116u;
    r3 = r4;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32(r9);
    r1 = 0x6u;
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x8u));
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x15u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x117u;
    r3 = r8;
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x6u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00116bfc;
L_00116d98:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116f48; }
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00116f48; }
    r0 = _cfg_rd32((r10 + 0x8u));
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116f54; }
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00116f54; }
    r0 = _cfg_rd32((r10 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00116f54; }
    r0 = (r5) + (0x2f4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r0) + (r4);
    r0 = (r5) + (0x2f4u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r6 = (r5) + (0x800u);
    r8 = 0x1au;
    s[0] = _cfg_rd32((r6 + 0x230u));
    r3 = r4;
    r2 = (r8) + (0x168u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32(r9);
    r1 = 0x6u;
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x228u));
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x230u));
    r2 = 0x183u;
    r3 = r7;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0xeu;
    r0 = 0x2u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x6u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    goto L_00116f44;
L_00116eb4:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = 0x3e8a3d71u;
    r4 = 0x0u;
L_00116ef4:;
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x37u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00116f30; }
    s[0] = s[16];
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = ((r4 << 3u)) - (r4);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r1 << 2u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x98u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00116f30:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00116ef4; }
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
L_00116f44:;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
L_00116f48:;
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001174c8; }
L_00116f54:;
    r0 = _cfg_rd8((r5 + 0x9u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00116fb0; case 1u: goto L_00116fb0; case 2u: goto L_00116fb0; case 3u: goto L_00116fb0; case 4u: goto L_00116fb0; case 5u: goto L_00116fb0; case 6u: goto L_00116fb0; case 7u: goto L_00116fb0; case 8u: goto L_00116fb0; case 9u: goto L_00116fb0; case 10u: goto L_001174c4; case 11u: goto L_001174c4; case 12u: goto L_001173b8; case 13u: goto L_001174c4; case 14u: goto L_001174c4; case 15u: goto L_001174c4; case 16u: goto L_00116fb0; case 17u: goto L_00116fb0; case 18u: goto L_00116fb0; default: break; } }
    goto L_001174c4;
L_00116fb0:;
    r0 = (r0) & (0xffu);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    r7 = r6;
    if (!C) { switch (r0) { case 0u: goto L_00117014; case 1u: goto L_00117014; case 2u: goto L_00117014; case 3u: goto L_00117014; case 4u: goto L_00117014; case 5u: goto L_00117014; case 6u: goto L_00117014; case 7u: goto L_00117020; case 8u: goto L_00117020; case 9u: goto L_0011702c; case 10u: goto L_00117034; case 11u: goto L_00117034; case 12u: goto L_00117034; case 13u: goto L_00117034; case 14u: goto L_00117034; case 15u: goto L_00117034; case 16u: goto L_00117014; case 17u: goto L_00117014; case 18u: goto L_00117014; default: break; } }
    goto L_00117034;
L_00117014:;
    r6 = 0x7d8u;
    r7 = 0x3u;
    goto L_00117034;
L_00117020:;
    r6 = 0x6bu;
    r7 = 0x7u;
    goto L_00117034;
L_0011702c:;
    r6 = 0x69u;
    r7 = 0x8u;
L_00117034:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r9 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_00117384; }
    r0 = __h18_call_00125d54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00117274; }
    r1 = 0x7d8u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[16] = 0x0u;
    r4 = r0;
    s[17] = 0x3f800000u;
    s[18] = 0x3eccccceu;
    _cfg_wr32(sp, s[16]);
    r0 = (sp) + (0x4u);
    r1 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    s[4] = s[16];
    r3 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    s[1] = r2;
    s[0] = r1;
    s[3] = r3;
    s[2] = r0;
    r3 = sp;
    r2 = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
    r1 = 0x7d9u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r3 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd16s(r1);
    s[1] = r2;
    s[0] = r0;
    s[3] = r3;
    s[2] = r1;
    r3 = sp;
    r2 = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
    _cfg_wr32(sp, s[17]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
    r1 = 0x7dau;
    _cfg_wr32((sp + 0xcu), s[18]);
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r3 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd16s(r1);
    s[1] = r2;
    s[0] = r0;
    s[3] = r3;
    s[2] = r1;
    r3 = sp;
    r2 = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
    r1 = 0x7dbu;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[4] = s[16];
    r3 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd16s(r1);
    s[1] = r2;
    s[0] = r0;
    s[3] = r3;
    s[2] = r1;
    r3 = sp;
    r2 = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = 0x42u;
    _cfg_wr32((sp + 0x8u), s[16]);
    _cfg_wr32((sp + 0xcu), s[18]);
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r1 + 0xau));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    s[1] = r2;
    s[2] = r3;
    s[0] = r1;
    s[4] = r0;
    r3 = sp;
    r2 = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = s[16];
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002b7978(r0, r1, r2, r3);
L_00117274:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_002bda10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_001172fc; }
    r10 = 0x7d8u;
    s[17] = 0x3e8a3d71u;
    s[16] = 0x3f800000u;
    r11 = 0x6u;
L_0011729c:;
    r1 = (r6) + (r4);
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[0] = s[17];
    r8 = r0;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd16s((r8 + 0x8u));
    (void)_cfg_sub_f(r6, r10, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd16s((r8 + 0xau)); }
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r11);
    r3 = 0x33u;
    r0 = s[0];
    s[0] = s[16];
    r1 = (r1) + (r0);
    if (Z) { r0 = 0xbeu; }
    if (Z) { r2 = (r0) + ((r4 << 4u)); }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_0011729c; }
L_001172fc:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_001246f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00117384; }
    r1 = 0x42u;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r9);
    s[0] = 0x3e8a3d71u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd16s(r0);
    s[1] = 0x3f000000u;
    r3 = 0x33u;
    s[2] = _cfg_rd32((r12 + 0x4cu));
    r0 = (r0) + ((r0 >> 31u));
    r0 = (r1) + (_cfg_asr32(r0, 1u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = (r0) - (0x1u);
    r0 = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    s[0] = 0x3f800000u;
    r0 = __h18_call_00124b84(r0, r1, r2, r3);
L_00117384:;
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    goto L_001174c0;
L_001173b8:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[0] = 0x3e8a3d71u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r5 + 0x4u));
    r9 = s[0];
    r0 = __h18_call_002b787c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = 0x8eu;
    r0 = 0xeu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16s((r0 + 0x8u));
    r11 = _cfg_rd16s((r0 + 0xau));
    s[16] = 0x3f800000u;
    r1 = _cfg_rd16s(r1);
    r4 = 0x0u;
    r1 = (r1) + ((r1 >> 31u));
    r10 = (r2) + (_cfg_asr32(r1, 1u));
L_00117424:;
    r7 = (r5) + (r4);
    r0 = _cfg_rd8((r7 + 0x37u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001174a8; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x400u);
    r6 = (r6) + (0x98u);
    r0 = r6;
    r8 = _cfg_rd8s((r6 + 0x87u));
    r0 = _cfg_rd8s((r0 + 0x88u));
    r0 = (r0) & (r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001174a8; }
    r0 = (r5) + ((r4 << 1u));
    r1 = _cfg_rd16s((r6 + 0x18u));
    r0 = _cfg_rd16s((r0 + 0x4cu));
    r12 = _cfg_rd8s((r7 + 0x3cu));
    r1 = (r1) + (r10);
    r3 = 0x6u;
    r0 = (r0) + ((r0 >> 31u));
    s[0] = s[16];
    r0 = (r1) - (_cfg_asr32(r0, 1u));
    r1 = (r0) + (r9);
    r0 = _cfg_rd16s((r6 + 0x1au));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x3du;
    r2 = (r0) + (r11);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
L_001174a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_00117424; }
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
L_001174c0:;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
L_001174c4:;
    r0 = 0x0u;
L_001174c8:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x00319bbc, 2972)
// Capstone ARM: 740 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00319bbc() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd09c, 0xe590a040\n"
        ".word 0xe5901034, 0xe59a2034, 0xe1510002, 0xda000001\n"
        ".word 0xe3520000, 0x1a0002d6, 0xe59a204c, 0xe590003c\n"
        ".word 0xe58d2004, 0xe59ab038, 0xe5906000, 0xe5900004\n"
        ".word 0xe3520000, 0x0a0002ce, 0xe5da2084, 0xed9f8abc\n"
        ".word 0xe3520000, 0x0a000012, 0xedda0a12, 0xed9d0a01\n"
        ".word 0xed9a1a11, 0xed8d0a0e, 0xeef81ac0, 0xee780a60\n"
        ".word 0xeeb80ac0, 0xee381a41, 0xe3a02000, 0xe58d2068\n"
        ".word 0xe3e02000, 0xe58d2064, 0xee600aa1, 0xee210a00\n"
        ".word 0xeefd0ae0, 0xeebd0ac0, 0xedcd0a12, 0xed8d0a03\n"
        ".word 0xea00000f, 0xe28a2044, 0xed9d0a01, 0xecd20a02\n"
        ".word 0xeef81ac0, 0xed8d0a1a, 0xeeb80ac0, 0xe3a02000\n"
        ".word 0xe58d2038, 0xe3a02001, 0xe58d2064, 0xee600aa1\n"
        ".word 0xee210a00, 0xeefd0ae0, 0xeebd0ac0, 0xedcd0a12\n"
        ".word 0xed8d0a03, 0xe5da2055, 0xe3520000, 0x0a000001\n"
        ".word 0xe3510000, 0x0a000056, 0xe3a01000, 0xe58d1080\n"
        ".word 0xe59a1050, 0xe58d107c, 0xe5901008, 0xeddf9a8d\n"
        ".word 0xe5b14030, 0xe5915008, 0xe5901054, 0xe3811021\n"
        ".word 0xe5801054, 0xe59a0058, 0xebfcb443, 0xe59f7218\n"
        ".word 0xe5971100, 0xe58d1090, 0xe5971104, 0xe58d1024\n"
        ".word 0xe5971108, 0xe58d1028, 0xe597010c, 0xe58d002c\n"
        ".word 0xe59a005c, 0xebfcb438, 0xe5971100, 0xe35b0000\n"
        ".word 0xe3a08000, 0xe58d1078, 0xe5971108, 0xedd7aa41\n"
        ".word 0xe58d1088, 0xe5da0054, 0xed97aa43, 0xedda8a20\n"
        ".word 0xe58d008c, 0xda00027e, 0xe59d000c, 0xeddfca6f\n"
        ".word 0xe59d1004, 0xeeb0ca69, 0xeeb00a6c, 0xeef0da48\n"
        ".word 0xeddfea6b, 0xed9ffa6b, 0xed9fea6b, 0xed9fba6b\n"
        ".word 0xee280a80, 0xe0410000, 0xe58d0098, 0xeeb0da40\n"
        ".word 0xe5967000, 0xe3770002, 0x0a000267, 0xe3770001\n"
        ".word 0x0a000023, 0xe59d0068, 0xe1570000, 0x0eb00a4c\n"
        ".word 0x03a00000, 0x1a00005e, 0xe3a01000, 0xe0802080\n"
        ".word 0xe6bf3f31, 0xe6bfcf31, 0xe6bf9f31, 0xe0842102\n"
        ".word 0xe6bf7f31, 0xe0851100, 0xed820a00, 0xed820a01\n"
        ".word 0xe1a09c29, 0xed820a02, 0xe1a03823, 0xe5c19000\n"
        ".word 0xe1a0c42c, 0xe5c13001, 0xe2800001, 0xe5c1c002\n"
        ".word 0xe3500004, 0xe5c17003, 0xbaffffea, 0xe59d008c\n"
        ".word 0xe3500000, 0x13e00000, 0x03e00001, 0xe5860000\n"
        ".word 0xea000245, 0xe3a01001, 0xe58d1080, 0xe58db07c\n"
        ".word 0xeaffffa8, 0xe59d007c, 0xe3500000, 0x0a00023e\n"
        ".word 0xe3a00000, 0xebfcc703, 0xeef00a6e, 0xe3a00000\n"
        ".word 0xee200a20, 0xed860a02, 0xed9a8a1b, 0xebfcc6fd\n"
        ".word 0xeeb09a6d, 0xed9a1a1a, 0xe3a00000, 0xee790a48\n"
        ".word 0xee400a08, 0xee200a81, 0xed860a03, 0xed9a8a1d\n"
        ".word 0xebfcc6f4, 0xee790a48, 0xed9a1a1c, 0xe3a00000\n"
        ".word 0xee400a08, 0xee200a81, 0xed860a04, 0xebfcc6ed\n"
        ".word 0xedda0a1f, 0xedda1a1e, 0xe3a00000, 0xee391a60\n"
        ".word 0xee001a20, 0xee210a21, 0xed860a01, 0xebfcc6e5\n"
        ".word 0xed9a1a19, 0xedda1a18, 0xe59d0080, 0xee790a41\n"
        ".word 0xe3500000, 0xee400a01, 0xee210aa0, 0xed860a05\n"
        ".word 0x0d9d0a0e, 0x0d860a00, 0x0a000005, 0xe3a00000\n"
        ".word 0xebfcc6ab, 0xe59d1004, 0xe320f000, 0xebfeb348\n"
        ".word 0xe5861000, 0xe59d007c, 0xe2400001, 0xe58d007c\n"
        ".word 0xea000209, 0x3f800000, 0x00000000, 0x004ea81c\n"
        ".word 0x3f000000, 0x40c90fdb, 0xbf000000, 0x4222f983\n"
        ".word 0x437f0000, 0xeef00a4c, 0xee007a10, 0xed961a02\n"
        ".word 0xeef40ae8, 0xeef1fa10, 0xeeb80ac0, 0xda000007\n"
        ".word 0xeef00a4d, 0xed962a01, 0xeef01a4f, 0xeec22a20\n"
        ".word 0xee620aa1, 0xeeb40ae0, 0xeef1fa10, 0xceb00a60\n"
        ".word 0xeef00a6c, 0xedd61a01, 0xed962a04, 0xee682a80\n"
        ".word 0xee421aa0, 0xee210a80, 0xee328a00, 0xeeb00a4e\n"
        ".word 0xee210a00, 0xeef0ba40, 0xebfe7506, 0xeeb09a40\n"
        ".word 0xeeb00a6b, 0xebfe751d, 0xe51fe094, 0xeef00a69\n"
        ".word 0xeeb01a69, 0xe28e0e11, 0xed8e9a40, 0xe28e3c01\n"
        ".word 0xedce0a41, 0xed8e0a42, 0xed8e1a43, 0xed8e9a44\n"
        ".word 0xedce0a45, 0xed8e0a46, 0xed8e1a47, 0xe58d0044\n"
        ".word 0xedde0a40, 0xed960a03, 0xe58d306c, 0xe28e2c01\n"
        ".word 0xee600a80, 0xe1a0c003, 0xe28e9c01, 0xe59f175c\n"
        ".word 0xedce0a40, 0xedde0a41, 0xee600a80, 0xedce0a41\n"
        ".word 0xedde0a42, 0xee600a80, 0xedce0a42, 0xedd20a03\n"
        ".word 0xee200a80, 0xed820a03, 0xe59d0044, 0xedd33a00\n"
        ".word 0xedd30a01, 0xed930a02, 0xed931a03, 0xe28e2e12\n"
        ".word 0xecd01a04, 0xe28e0e11, 0xeccc1a03, 0xed833a03\n"
        ".word 0xedd91a00, 0xee611a88, 0xedc91a00, 0xedd91a01\n"
        ".word 0xee611a88, 0xedc91a01, 0xedd91a02, 0xee611a88\n"
        ".word 0xedc91a02, 0xedd91a03, 0xee611a88, 0xedc91a03\n"
        ".word 0xe59d906c, 0xecd91a04, 0xecc21a04, 0xe890120c\n"
        ".word 0xe28e0c01, 0xe880120c, 0xedde1a40, 0xed9e2a42\n"
        ".word 0xeef11a61, 0xed8e2a40, 0xedce1a42, 0xedd61a05\n"
        ".word 0xed9e2a40, 0xee222a21, 0xed8e2a40, 0xed9e2a41\n"
        ".word 0xee222a21, 0xed8e2a41, 0xed9e2a42, 0xee222a21\n"
        ".word 0xed8e2a42, 0xed9e2a43, 0xe28e0c01, 0xe28e3c01\n"
        ".word 0xee621a21, 0xe28e2e11, 0xe28ecc01, 0xe28e9c01\n"
        ".word 0xedce1a43, 0xecd01a04, 0xe28e0e11, 0xedce3a40\n"
        ".word 0xedce0a41, 0xed8e0a42, 0xed8e1a43, 0xedde4a48\n"
        ".word 0xed9e4a40, 0xee344a24, 0xed8e4a40, 0xed9e4a41\n"
        ".word 0xedde4a49, 0xee344a24, 0xed8e4a41, 0xed9e4a42\n"
        ".word 0xedde4a4a, 0xee344a24, 0xed8e4a42, 0xedde4a4b\n"
        ".word 0xed9e4a43, 0xee344a24, 0xed8e4a43, 0xecc01a04\n"
        ".word 0xe28e0c01, 0xedde4a44, 0xed9e4a40, 0xee344a24\n"
        ".word 0xed8e4a40, 0xed9e4a41, 0xedde4a45, 0xee344a24\n"
        ".word 0xed8e4a41, 0xed9e4a42, 0xedde4a46, 0xee344a24\n"
        ".word 0xed8e4a42, 0xedde4a47, 0xed9e4a43, 0xee344a24\n"
        ".word 0xed804a03, 0xec934a04, 0xe28e3e11, 0xec814a04\n"
        ".word 0xed914a00, 0xed844a00, 0xe5910004, 0xe5840004\n"
        ".word 0xe5910008, 0xe5840008, 0xed9e4a40, 0xedd24a00\n"
        ".word 0xee344a64, 0xed8c4a00, 0xed9c4a01, 0xedd24a01\n"
        ".word 0xee344a64, 0xed8c4a01, 0xed9c4a02, 0xedd24a02\n"
        ".word 0xee344a64, 0xed8c4a02, 0xedd24a03, 0xed9c4a03\n"
        ".word 0xe28e2c01, 0xee344a64, 0xed8c4a03, 0xe1a0c002\n"
        ".word 0xed994a00, 0xedd34a00, 0xe28e0c01, 0xee344a64\n"
        ".word 0xed894a00, 0xed994a01, 0xedd34a01, 0xee344a64\n"
        ".word 0xed894a01, 0xed994a02, 0xedd34a02, 0xee344a64\n"
        ".word 0xed894a02, 0xedd34a03, 0xed994a03, 0xe28e3e12\n"
        ".word 0xee344a64, 0xed894a03, 0xec924a04, 0xe59f250c\n"
        ".word 0xec814a04, 0xe28e1c01, 0xe5922000, 0xe584200c\n"
        ".word 0xe59f24f8, 0xe5922004, 0xe5842010, 0xe59f24ec\n"
        ".word 0xe5922008, 0xe5842014, 0xedcc3a00, 0xedcc0a01\n"
        ".word 0xed8c0a02, 0xed8c1a03, 0xed900a00, 0xe28e2e11\n"
        ".word 0xe282c000, 0xeeb10a40, 0xe2829000, 0xed800a00\n"
        ".word 0xed900a01, 0xeeb10a40, 0xed800a01, 0xed900a02\n"
        ".word 0xeeb10a40, 0xed800a02, 0xed910a00, 0xedd30a00\n"
        ".word 0xee300a20, 0xed810a00, 0xed910a01, 0xedd30a01\n"
        ".word 0xee300a20, 0xed810a01, 0xedd30a02, 0xed910a02\n"
        ".word 0xee300a20, 0xed810a02, 0xedd30a03, 0xed910a03\n"
        ".word 0xe59d0048, 0xe59f3464, 0xee300a20, 0xe1570000\n"
        ".word 0xe28e0c01, 0xe280e000, 0xed810a03, 0xe2821000\n"
        ".word 0xecc21a04, 0xe2802000, 0xe58d105c, 0xed900a00\n"
        ".word 0xeddc0a00, 0xe2801000, 0xee300a20, 0xed800a00\n"
        ".word 0xed900a01, 0xeddc0a01, 0xee300a20, 0xed800a01\n"
        ".word 0xed900a02, 0xeddc0a02, 0xee300a20, 0xed800a02\n"
        ".word 0xeddc0a03, 0xed900a03, 0xe24ecc01, 0xe28ccc01\n"
        ".word 0xee300a20, 0xed800a03, 0xec9e0a04, 0xec830a04\n"
        ".word 0xed840a06, 0xe5930004, 0xe584001c, 0xe5930008\n"
        ".word 0xe5840020, 0xe59d005c, 0xed910a00, 0xedd00a00\n"
        ".word 0xee300a60, 0xed810a00, 0xe59d005c, 0xed910a01\n"
        ".word 0xedd00a01, 0xee300a60, 0xed810a01, 0xe59d005c\n"
        ".word 0xed910a02, 0xedd00a02, 0xee300a60, 0xed810a02\n"
        ".word 0xe59d005c, 0xed910a03, 0xedd00a03, 0xee300a60\n"
        ".word 0xed810a03, 0xed920a00, 0xedd90a00, 0xee300a60\n"
        ".word 0xed820a00, 0xed920a01, 0xedd90a01, 0xee300a60\n"
        ".word 0xed820a01, 0xed920a02, 0xedd90a02, 0xee300a60\n"
        ".word 0xed820a02, 0xedd90a03, 0xed920a03, 0xee300a60\n"
        ".word 0xed820a03, 0xe89c1007, 0xe8831007, 0xe5840024\n"
        ".word 0xe5930004, 0xe5840028, 0xe5930008, 0xe584002c\n"
        ".word 0xaa000005, 0xee007a10, 0xeddd0a12, 0xeef80ae0\n"
        ".word 0xeeb80ac0, 0xeec01a20, 0xea00000b, 0xe59d000c\n"
        ".word 0xe1570000, 0xdef01a6d, 0xda000007, 0xe59d0004\n"
        ".word 0xe59d1098, 0xe0400007, 0xee001a10, 0xee000a90\n"
        ".word 0xeeb80ac0, 0xeef80ae0, 0xeec01a80, 0xe59f02e0\n"
        ".word 0xe28d1024, 0xeddd2a22, 0xeef03a4a, 0xec904a04\n"
        ".word 0xeeb02a6a, 0xeeb03a4b, 0xe59d0064, 0xec910a03\n"
        ".word 0xe0879000, 0xe59f02bc, 0xec804a04, 0xed904a00\n"
        ".word 0xee244a21, 0xed804a00, 0xed904a01, 0xee244a21\n"
        ".word 0xed804a01, 0xed904a02, 0xee244a21, 0xed804a02\n"
        ".word 0xed904a03, 0xee641a21, 0xedc01a03, 0xe2400010\n"
        ".word 0xeddd1a1e, 0xedc03a03, 0xe2801010, 0xecc01a03\n"
        ".word 0xe2802000, 0xed912a00, 0xedd21a00, 0xe2803000\n"
        ".word 0xee611a82, 0xedc21a00, 0xedd21a01, 0xed912a01\n"
        ".word 0xee611a82, 0xedc21a01, 0xedd21a02, 0xed912a02\n"
        ".word 0xee611a82, 0xedc21a02, 0xed912a03, 0xedd21a03\n"
        ".word 0xe2851004, 0xee611a82, 0xedc21a03, 0xe58d0000\n"
        ".word 0xedd31a00, 0xe1a00003, 0xee611a83, 0xeefc1ae1\n"
        ".word 0xee112a90, 0xedd31a01, 0xee611a83, 0xe1a02c02\n"
        ".word 0xeefc1ae1, 0xee113a90, 0xedd01a02, 0xe20330ff\n"
        ".word 0xee611a83, 0xe1822803, 0xeefc1ae1, 0xee11ca90\n"
        ".word 0xedd01a03, 0xe20cc0ff, 0xee611a83, 0xe182240c\n"
        ".word 0xeefc1ae1, 0xee110a90, 0xe20000ff, 0xe1800002\n"
        ".word 0xe6bf2f30, 0xe1a0c822, 0xe6bfef30, 0xe6bf2f30\n"
        ".word 0xe6bf3f30, 0xe1a0ec2e, 0xe5c5e000, 0xe1a07422\n"
        ".word 0xe5c5c001, 0xe6bfcf30, 0xe5c57002, 0xe5c5c003\n"
        ".word 0xe6bfcf30, 0xe6bf2f30, 0xe1a03423, 0xe1a0cc2c\n"
        ".word 0xe1a02822, 0xe5c1c000, 0xe5c12001, 0xe6bf2f30\n"
        ".word 0xe5c13002, 0xe5c12003, 0xe59d0000, 0xeddd1a24\n"
        ".word 0xe59fc160, 0xe285100c, 0xece01a01, 0xe24c2010\n"
        ".word 0xec800a03, 0xe2850008, 0xeddc0a00, 0xe58d0000\n"
        ".word 0xed920a00, 0xe2823000, 0xee200a20, 0xed820a00\n"
        ".word 0xed920a01, 0xeddc0a01, 0xee200a20, 0xed820a01\n"
        ".word 0xed920a02, 0xeddc0a02, 0xee200a20, 0xed820a02\n"
        ".word 0xeddc0a03, 0xed920a03, 0xe58d101c, 0xee200a20\n"
        ".word 0xed820a03, 0xed930a01, 0xedd30a00, 0xee200a03\n"
        ".word 0xee600a83, 0xeebc0ac0, 0xeefc0ae0, 0xee101a10\n"
        ".word 0xed930a02, 0xee100a90, 0xe20110ff, 0xee200a03\n"
        ".word 0xe1a00c00, 0xe1800801, 0xeebc0ac0, 0xee102a10\n"
        ".word 0xed930a03, 0xe20220ff, 0xee200a03, 0xe1800402\n"
        ".word 0xeebc0ac0, 0xee103a10, 0xe20330ff, 0xe183e000\n"
        ".word 0xe6bf0f3e, 0xe1a01820, 0xe6bf0f3e, 0xe1a02420\n"
        ".word 0xe6bf0f3e, 0xe1a03820, 0xe6bf0f3e, 0xe1a0c420\n"
        ".word 0xe6bf0f3e, 0xe1a07c20, 0xe59d0000, 0xe5c07000\n"
        ".word 0xe59d0000, 0xe5c01001, 0xe59d0000, 0xe5c02002\n"
        ".word 0xe59d1000, 0xe6bf0f3e, 0xe5c10003, 0xe6bf0f3e\n"
        ".word 0xe59d101c, 0xe1a00c20, 0xe5c10000, 0xe59d101c\n"
        ".word 0xe6bf0f3e, 0xe5c13001, 0xe59d101c, 0xe5c1c002\n"
        ".word 0xe59d101c, 0xe5c10003, 0xe5869000, 0xe2888001\n"
        ".word 0xe158000b, 0xe2866018, 0xe2844030, 0xe2855010\n"
        ".word 0xbafffd8e, 0xe28dd09c, 0xecbd8b10, 0xe8bd8ff0\n"
        ".word 0x00472550, 0x00472520, 0x004ea92c\n"
    );
}

// DECOMP_FUNC(0x002f8b4c, 3012)
// Capstone ARM: 750 instructions through unconditional pop; 12 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_002f8b4c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd09c, 0xe5907040\n"
        ".word 0xe5901034, 0xe5972034, 0xe1510002, 0xda000001\n"
        ".word 0xe3520000, 0x1a0002e0, 0xe597204c, 0xe590003c\n"
        ".word 0xe58d2000, 0xe597a038, 0xe5906000, 0xe5900004\n"
        ".word 0xe3520000, 0x0a0002d8, 0xe5d72055, 0xe3520000\n"
        ".word 0x0a000001, 0xe3510000, 0x0a00005d, 0xe3a01000\n"
        ".word 0xe58d1044, 0xe5971050, 0xe58d107c, 0xe5901008\n"
        ".word 0xeddf9ad0, 0xe5b14030, 0xe5915008, 0xe5901054\n"
        ".word 0xe3811021, 0xe5801054, 0xe5970058, 0xe3c004ff\n"
        ".word 0xebfd3885, 0xe59f8320, 0xe5981100, 0xe58d1088\n"
        ".word 0xe5981104, 0xe58d1064, 0xe5981108, 0xe58d1080\n"
        ".word 0xe598010c, 0xe58d0074, 0xe597005c, 0xe3c004ff\n"
        ".word 0xebfd3879, 0xed9d0a00, 0xe2871044, 0xe2880f41\n"
        ".word 0xeef81ac0, 0xeeb82ac0, 0xecd10a02, 0xe35a0000\n"
        ".word 0xedd8ca40, 0xed98ba43, 0xedd7aa29, 0xe3a09000\n"
        ".word 0xecd0ba02, 0xe5d70054, 0xee200aa1, 0xee211a02\n"
        ".word 0xe58d008c, 0xeefd0ac0, 0xeebd0ac1, 0xedcd0a0d\n"
        ".word 0xed8d0a01, 0xda0002a4, 0xe59d1000, 0xeeb0da69\n"
        ".word 0xee100a10, 0xeddfeaa5, 0xed9ffaa5, 0xed9feaa5\n"
        ".word 0xeddfdaa5, 0xeddffaa5, 0xe0410000, 0xe58d0094\n"
        ".word 0xe5968000, 0xe3780002, 0x0a000291, 0xe3780001\n"
        ".word 0x0a000023, 0xe59d0000, 0xe1500008, 0xdeb00a4d\n"
        ".word 0xd3a00000, 0xca00009a, 0xe3a02000, 0xe0801080\n"
        ".word 0xe6bf3f32, 0xe6bfcf32, 0xe6bf8f32, 0xe1a0ec23\n"
        ".word 0xe0843101, 0xe6bfbf32, 0xe0852100, 0xed830a00\n"
        ".word 0xed830a01, 0xed830a02, 0xe1a0c82c, 0xe5c2e000\n"
        ".word 0xe1a08428, 0xe5c2c001, 0xe2800001, 0xe5c28002\n"
        ".word 0xe3500005, 0xe5c2b003, 0xbaffffea, 0xe59d008c\n"
        ".word 0xe3500000, 0x13e00000, 0x03e00001, 0xe5860000\n"
        ".word 0xea00026f, 0xe3a01001, 0xe58d1044, 0xe58da07c\n"
        ".word 0xeaffffa1, 0xe59d007c, 0xe3500000, 0x0a000268\n"
        ".word 0xe3a00000, 0xebfd4b3f, 0xeef00a6e, 0xe3a00000\n"
        ".word 0xee200a20, 0xed860a01, 0xebfd4b3a, 0xeef08a6d\n"
        ".word 0xedd70a1c, 0xedd71a1b, 0xe3a00000, 0xee381ae0\n"
        ".word 0xee001a20, 0xee218a21, 0xebfd4b32, 0xedd70a1e\n"
        ".word 0xed972a1d, 0xed9d1a00, 0xee781ae0, 0xed868a03\n"
        ".word 0xeeb81ac1, 0xe3a00000, 0xee401a20, 0xee210a82\n"
        ".word 0xee300a48, 0xeec00a01, 0xedc60a04, 0xebfd4b25\n"
        ".word 0xedd70a20, 0xedd71a1f, 0xe3a00000, 0xee381ae0\n"
        ".word 0xee001a20, 0xee218a21, 0xebfd4b1e, 0xed971a22\n"
        ".word 0xed972a21, 0xeddd0a00, 0xee781ac1, 0xed868a05\n"
        ".word 0xeef80ae0, 0xe3a00000, 0xee401a01, 0xee210a82\n"
        ".word 0xee300a48, 0xee801a20, 0xed861a06, 0xebfd4b11\n"
        ".word 0xedd70a24, 0xedd71a23, 0xe3a00000, 0xee381ae0\n"
        ".word 0xee001a20, 0xee218a21, 0xebfd4b0a, 0xedd70a26\n"
        ".word 0xed972a25, 0xed9d1a00, 0xee781ae0, 0xed868a07\n"
        ".word 0xeeb81ac1, 0xe3a00000, 0xee401a20, 0xee210a82\n"
        ".word 0xee300a48, 0xeec00a01, 0xedc60a08, 0xebfd4afd\n"
        ".word 0xed971a1a, 0xedd71a18, 0xe3a00000, 0xee780ac1\n"
        ".word 0xee400a01, 0xee210aa0, 0xed860a09, 0xed970a19\n"
        ".word 0xee200a20, 0xed860a0a, 0xebfd4af2, 0xedd70a28\n"
        ".word 0xedd71a27, 0xe59d0044, 0xee381ae0, 0xe3500000\n"
        ".word 0xe3a00000, 0xee001a20, 0xee210a21, 0xed860a02\n"
        ".word 0x05860000, 0x0a000013, 0xebfd4ab9, 0xe59d1000\n"
        ".word 0xe320f000, 0xebff3756, 0xee001a10, 0xedd62a03\n"
        ".word 0xed961a04, 0xed962a05, 0xedd60a06, 0xedd61a07\n"
        ".word 0xeeb80a40, 0xed963a08, 0xee412a00, 0xee002a80\n"
        ".word 0xee431a00, 0xeebd0ac0, 0xedc62a03, 0xed862a05\n"
        ".word 0xedc61a07, 0xed860a00, 0xe59d007c, 0xe2400001\n"
        ".word 0xe58d007c, 0xea0001f6, 0x00000000, 0x004ea81c\n"
        ".word 0x40c90fdb, 0x3f000000, 0x4222f983, 0x3f800000\n"
        ".word 0x43000000, 0xee008a10, 0xeeb01a4f, 0xedd61a02\n"
        ".word 0xedd60a01, 0xedd68a07, 0xed96aa05, 0xeeb80ac0\n"
        ".word 0xee2a2a80, 0xee421a01, 0xee210a80, 0xee700a80\n"
        ".word 0xeeb00a4e, 0xee209a80, 0xeeb00a49, 0xebfef911\n"
        ".word 0xeeb08a40, 0xeeb00a49, 0xebfef928, 0xeeb09a6d\n"
        ".word 0xee681a28, 0xee202a28, 0xe51fb074, 0xeeb01a40\n"
        ".word 0xee680a0a, 0xee792a68, 0xee200a0a, 0xe28b0c01\n"
        ".word 0xedcb1a40, 0xeef01a4d, 0xedcb2a41, 0xed8b2a42\n"
        ".word 0xed8b9a43, 0xeddb3a40, 0xeeb02a62, 0xeddb2a42\n"
        ".word 0xee233aa3, 0xee023a02, 0xee023aa2, 0xeeb12ac3\n"
        ".word 0xeeb42ae1, 0xeef1fa10, 0xda000007, 0xee834a82\n"
        ".word 0xe2801004, 0xecd12a02, 0xed804a00, 0xeec23a82\n"
        ".word 0xedc03a01, 0xeec32a02, 0xedc02a02, 0xe1a01000\n"
        ".word 0xe28b0e12, 0xe891500c, 0xeeb12a48, 0xe880500c\n"
        ".word 0xe28b0e11, 0xec811a03, 0xe591100c, 0xec801a03\n"
        ".word 0xe28b0c01, 0xe58b111c, 0xed961a09, 0xeddb1a40\n"
        ".word 0xe59f16e0, 0xee611a81, 0xedcb1a40, 0xeddb1a41\n"
        ".word 0xee611a81, 0xedcb1a41, 0xeddb1a42, 0xee611a81\n"
        ".word 0xedcb1a42, 0xeddb1a43, 0xee211a81, 0xed8b1a43\n"
        ".word 0xed961a0a, 0xeddb1a44, 0xee611a81, 0xedcb1a44\n"
        ".word 0xeddb1a45, 0xee611a81, 0xedcb1a45, 0xeddb1a46\n"
        ".word 0xee611a81, 0xedcb1a46, 0xeddb1a47, 0xee211a81\n"
        ".word 0xeef01a69, 0xed8b1a47, 0xeeb01a69, 0xec903a04\n"
        ".word 0xe28b0c01, 0xeddb5a44, 0xeddb2a45, 0xed9b5a46\n"
        ".word 0xed9b2a47, 0xed8b0a42, 0xedcb1a43, 0xecc00a02\n"
        ".word 0xed810a02, 0xedc11a03, 0xecc10a02, 0xedc40a09\n"
        ".word 0xe5910004, 0xe5840028, 0xed911a02, 0xe28b0e11\n"
        ".word 0xed841a0b, 0xec803a04, 0xeddb1a44, 0xed9b1a40\n"
        ".word 0xee311a21, 0xed8b1a40, 0xed9b1a41, 0xeddb1a45\n"
        ".word 0xee311a21, 0xed8b1a41, 0xeddb1a42, 0xed9b1a46\n"
        ".word 0xee311a81, 0xed8b1a42, 0xed9b1a47, 0xeddb1a43\n"
        ".word 0xee311a81, 0xed8b1a43, 0xeddb1a40, 0xed9b3a41\n"
        ".word 0xed9b1a42, 0xeddb3a43, 0xedc11a00, 0xed813a01\n"
        ".word 0xed811a02, 0xedc13a03, 0xedc41a06, 0xe5910004\n"
        ".word 0xe28b2f41, 0xe584001c, 0xe5910008, 0xe5840020\n"
        ".word 0xeddb1a44, 0xed9b1a40, 0xee311a61, 0xed8b1a40\n"
        ".word 0xeddb1a41, 0xed9b1a45, 0xee311ac1, 0xed8b1a41\n"
        ".word 0xed9b1a42, 0xeddb1a46, 0xee311a61, 0xed8b1a42\n"
        ".word 0xeddb1a47, 0xed9b1a43, 0xee311a61, 0xed8b1a43\n"
        ".word 0xed9b1a44, 0xeddb1a40, 0xee311ac1, 0xed8b1a40\n"
        ".word 0xed9b1a41, 0xeddb1a45, 0xee311a61, 0xed8b1a41\n"
        ".word 0xed9b1a42, 0xeddb1a46, 0xee311a61, 0xed8b1a42\n"
        ".word 0xed9b1a47, 0xeddb1a43, 0xee311ac1, 0xed8b1a43\n"
        ".word 0xed9b3a40, 0xeddb3a43, 0xec921a02, 0xe2812004\n"
        ".word 0xed813a00, 0xedc13a03, 0xec821a02, 0xe28b2e12\n"
        ".word 0xed843a0c, 0xe5910004, 0xe5840034, 0xe5910008\n"
        ".word 0xe5840038, 0xe28b0e11, 0xec921a02, 0xe28b2f4a\n"
        ".word 0xec923a02, 0xec801a02, 0xe28b0f46, 0xec803a02\n"
        ".word 0xed961a03, 0xeddb1a44, 0xee611a81, 0xedcb1a44\n"
        ".word 0xeddb1a45, 0xee611a81, 0xedcb1a45, 0xeddb1a46\n"
        ".word 0xee611a81, 0xe28b0c01, 0xedcb1a46, 0xeddb1a47\n"
        ".word 0xee211a81, 0xeef01a69, 0xed8b1a47, 0xeeb01a69\n"
        ".word 0xed8b0a42, 0xedcb1a43, 0xecc00a02, 0xe28b0c01\n"
        ".word 0xed9b0a40, 0xeddb0a44, 0xee300a20, 0xed8b0a40\n"
        ".word 0xed9b0a41, 0xeddb0a45, 0xee300a20, 0xed8b0a41\n"
        ".word 0xed9b0a42, 0xeddb0a46, 0xee300a20, 0xed8b0a42\n"
        ".word 0xeddb0a47, 0xed9b0a43, 0xee300a20, 0xed8b0a43\n"
        ".word 0xedcb5a44, 0xedcb2a45, 0xed8b5a46, 0xed8b2a47\n"
        ".word 0xeddb0a44, 0xed9b0a40, 0xee300a20, 0xed8b0a40\n"
        ".word 0xed9b0a41, 0xeddb0a45, 0xee300a20, 0xed8b0a41\n"
        ".word 0xed9b0a42, 0xeddb0a46, 0xee300a20, 0xed8b0a42\n"
        ".word 0xed9b0a47, 0xeddb0a43, 0xee300a80, 0xed8b0a43\n"
        ".word 0xe890100c, 0xe59b010c, 0xe581000c, 0xe881100c\n"
        ".word 0xe5842000, 0xe5910004, 0xe5840004, 0xe5910008\n"
        ".word 0xe5840008, 0xed9b0a40, 0xeddb0a44, 0xee300a60\n"
        ".word 0xed8b0a40, 0xed9b0a41, 0xeddb0a45, 0xee300a60\n"
        ".word 0xed8b0a41, 0xed9b0a42, 0xeddb0a46, 0xee300a60\n"
        ".word 0xed8b0a42, 0xeddb0a47, 0xed9b0a43, 0xee300a60\n"
        ".word 0xed8b0a43, 0xed9b0a40, 0xeddb0a44, 0xee300a60\n"
        ".word 0xed8b0a40, 0xed9b0a41, 0xeddb0a45, 0xee300a60\n"
        ".word 0xed8b0a41, 0xed9b0a42, 0xeddb0a46, 0xee300a60\n"
        ".word 0xed8b0a42, 0xeddb0a47, 0xed9b0a43, 0xee300a60\n"
        ".word 0xed8b0a43, 0xe59d0034, 0xe1580000, 0xe28b0c01\n"
        ".word 0xe890100c, 0xe59b010c, 0xe581000c, 0xe881100c\n"
        ".word 0xe584200c, 0xe5910004, 0xe5840010, 0xe5910008\n"
        ".word 0xe5840014, 0xe286000c, 0xec900a02, 0xe286001c\n"
        ".word 0xee300a20, 0xed860a03, 0xec900a02, 0xe2860014\n"
        ".word 0xee300a20, 0xed860a07, 0xec900a02, 0xee300a20\n"
        ".word 0xed860a05, 0xaa000004, 0xee008a90, 0xed9d0a0d\n"
        ".word 0xeeb80ac0, 0xeef80ae0, 0xea000008, 0xe59d0004\n"
        ".word 0xe1500008, 0xaa000006, 0xe59d0000, 0xed9d0a25\n"
        ".word 0xe0400008, 0xee000a90, 0xeeb80ac0, 0xeef80ae0\n"
        ".word 0xee809a80, 0xe59f02c0, 0xec900a04, 0xe28b0e11\n"
        ".word 0xec800a04, 0xe28b0f41, 0xed9b0a44, 0xee200a09\n"
        ".word 0xed8b0a44, 0xed9b0a45, 0xee200a09, 0xed8b0a45\n"
        ".word 0xed9b0a46, 0xee200a09, 0xed8b0a46, 0xed9b0a47\n"
        ".word 0xee200a09, 0xed8b0a47, 0xedcbca40, 0xed8bba43\n"
        ".word 0xecc0ba02, 0xed9b0a40, 0xeddb0a44, 0xee200a20\n"
        ".word 0xed8b0a40, 0xed9b0a41, 0xeddb0a45, 0xee200a20\n"
        ".word 0xed8b0a41, 0xed9b0a42, 0xeddb0a46, 0xee200a20\n"
        ".word 0xed8b0a42, 0xeddb0a47, 0xed9b0a43, 0xee200a20\n"
        ".word 0xed8b0a43, 0xebfd362f, 0xe6bf3f30, 0xe6bf1f30\n"
        ".word 0xe6bf2f30, 0xe1a03c23, 0xe5c53000, 0xe1a01821\n"
        ".word 0xe5c51001, 0xe1a02422, 0xe5c52002, 0xe6bf1f30\n"
        ".word 0xe6bf3f30, 0xe5c51003, 0xe6bf1f30, 0xe6bf2f30\n"
        ".word 0xe1a03c23, 0xe1a01821, 0xe5c53004, 0xe6bfcf30\n"
        ".word 0xe1a02422, 0xe5c51005, 0xe5c52006, 0xe5c5c007\n"
        ".word 0xeddd0a19, 0xed9d1a20, 0xeddd1a1d, 0xe28b0c01\n"
        ".word 0xed9d0a22, 0xec800a04, 0xe28b0e11, 0xe28bbc01\n"
        ".word 0xedd00a00, 0xed9b0a00, 0xee200a20, 0xed8b0a00\n"
        ".word 0xed9b0a01, 0xedd00a01, 0xee200a20, 0xed8b0a01\n"
        ".word 0xed9b0a02, 0xedd00a02, 0xee200a20, 0xed8b0a02\n"
        ".word 0xedd00a03, 0xed9b0a03, 0xee200a20, 0xed8b0a03\n"
        ".word 0xebfd3600, 0xe3190001, 0xe320f000, 0x0a000027\n"
        ".word 0xeeb00a6f, 0xe38034ff, 0xe6bfcf33, 0xe6bf1f33\n"
        ".word 0xe6bf2f33, 0xee290a00, 0xe1a0cc2c, 0xe5c5c00c\n"
        ".word 0xe1a01821, 0xe5c5100d, 0xe1a02422, 0xe5c5200e\n"
        ".word 0xe6bf3f33, 0xe5c5300f, 0xeebc0ac0, 0xee100a10\n"
        ".word 0xe1a0bc00, 0xe6bfcf3b, 0xe6bf2f3b, 0xe6bf3f3b\n"
        ".word 0xe1a0cc2c, 0xe5c5c008, 0xe1a02822, 0xe5c52009\n"
        ".word 0xe6bf1f3b, 0xe1a03423, 0xe5c5300a, 0xe6bf0f3b\n"
        ".word 0xe5c5100b, 0xe6bf1f3b, 0xe6bf2f3b, 0xe1a0cc20\n"
        ".word 0xe1a01821, 0xe5c5c010, 0xe6bf3f3b, 0xe1a02422\n"
        ".word 0xe5c51011, 0xe5c52012, 0xe5c53013, 0xea000026\n"
        ".word 0xed9f0a32, 0xe3803102, 0xee290a00, 0xe6bfcf33\n"
        ".word 0xe6bf1f33, 0xe6bf2f33, 0xe1a0cc2c, 0xe5c5c00c\n"
        ".word 0xe1a01821, 0xe5c5100d, 0xe1a02422, 0xe5c5200e\n"
        ".word 0xeebc0ac0, 0xe6bf3f33, 0xe5c5300f, 0xee100a10\n"
        ".word 0xe1a0bc00, 0xe6bfcf3b, 0xe6bf2f3b, 0xe6bf3f3b\n"
        ".word 0xe1a0cc2c, 0xe5c5c008, 0xe1a02822, 0xe5c52009\n"
        ".word 0xe6bf1f3b, 0xe1a03423, 0xe5c5300a, 0xe6bf0f3b\n"
        ".word 0xe5c5100b, 0xe6bf1f3b, 0xe6bf2f3b, 0xe1a0cc20\n"
        ".word 0xe1a01821, 0xe5c5c010, 0xe6bf3f3b, 0xe1a02422\n"
        ".word 0xe5c51011, 0xe5c52012, 0xe5c53013, 0xe2880001\n"
        ".word 0xe5860000, 0xe2899001, 0xe159000a, 0xe286602c\n"
        ".word 0xe284403c, 0xe2855014, 0xbafffd64, 0xe28dd09c\n"
        ".word 0xecbd8b10, 0xe8bd8ff0, 0x00472550, 0x00472520\n"
        ".word 0x437f0000\n"
    );
}

// DECOMP_FUNC(0x002b09b8, 3032)
// Capstone ARM: 758 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_002b09b8() {
    asm volatile(
        ".arm\n"
        ".word 0xe3e02000, 0xe3a01000, 0xe1a00000, 0xe92d4ff7\n"
        ".word 0xe1a04000, 0xe3a00000, 0xe1a09001, 0xe59fb2e8\n"
        ".word 0xed2d0b04, 0xed2d8b10, 0xeef0ba40, 0xeef0aa61\n"
        ".word 0xe24ddf4e, 0xed9f8ab5, 0xe5db1000, 0xe58d006c\n"
        ".word 0xeef0ea48, 0xeef0fa48, 0xe3510000, 0xe58d0070\n"
        ".word 0x0a000004, 0xe59f02b8, 0xed9d0a60, 0xe5900000\n"
        ".word 0xeb002693, 0xee70ba2b, 0xe5940014, 0xe3500000\n"
        ".word 0x15947010, 0x13570000, 0x0eb00a48, 0x0a0002d1\n"
        ".word 0xe59410a4, 0xe3a02000, 0xe58d211c, 0xe5902008\n"
        ".word 0xe3510000, 0xe58d2024, 0xed900a0a, 0xeeb0fa40\n"
        ".word 0x0a000003, 0xe5910008, 0xe58d011c, 0xed910a0a\n"
        ".word 0xeef0fa40, 0xeef4aa48, 0xeef1fa10, 0x03a00000\n"
        ".word 0x058d0034, 0x0a000009, 0xee1a0a90, 0xe35005fe\n"
        ".word 0x03a000ff, 0x0a000004, 0xed9f0a8e, 0xee2a0a80\n"
        ".word 0xeebc0ac0, 0xee100a10, 0xe20000ff, 0xe58d0034\n"
        ".word 0xe59f0224, 0xeeb0aa6b, 0xe3a0a0cd, 0xe890000e\n"
        ".word 0xe590000c, 0xe201c0ff, 0xee00ca10, 0xe20250ff\n"
        ".word 0xee005a90, 0xe203c0ff, 0xe20060ff, 0xee016a10\n"
        ".word 0xeeb82a40, 0xee00ca10, 0xeef81a60, 0xe3c110ff\n"
        ".word 0xe3c220ff, 0xe3c330ff, 0xe3c000ff, 0xee620a2a\n"
        ".word 0xeeb82a40, 0xeeb80a41, 0xee211aaa, 0xeefc0ae0\n"
        ".word 0xee621a2a, 0xee200a2a, 0xeebc1ac1, 0xee10ca90\n"
        ".word 0xeefc0ae1, 0xeebc0ac0, 0xee115a10, 0xe20cc0ff\n"
        ".word 0xe181100c, 0xe58d1108, 0xe20510ff, 0xe1811002\n"
        ".word 0xe58d1074, 0xee106a90, 0xee105a10, 0xe20610ff\n"
        ".word 0xe1811003, 0xe58d1128, 0xe20510ff, 0xe1800001\n"
        ".word 0xe58d010c, 0xe59400b0, 0xed9dca5f, 0xe59f516c\n"
        ".word 0xe1b01000, 0x159b2030, 0x05940038, 0x17920100\n"
        ".word 0xe59d2034, 0xe1800002, 0xe58d000c, 0xe59b6010\n"
        ".word 0xe1a03182, 0xe3560000, 0x10860181, 0xe1680583\n"
        ".word 0x1590c004, 0xe0861181, 0xe59430a0, 0xe594500c\n"
        ".word 0xe1a06728, 0xe58d6114, 0xe5d11000, 0xe1a00102\n"
        ".word 0x03a0c000, 0xe1600a80, 0xe58d107c, 0xe0851007\n"
        ".word 0xe1510005, 0xe18cc006, 0xe183a002, 0xe1a005a0\n"
        ".word 0xcd9fba3f, 0xe58d0028, 0xe58dc008, 0xda00025f\n"
        ".word 0xe5940000, 0xe3a03001, 0xe58d3010, 0xe0800285\n"
        ".word 0xe58d312c, 0xe1d000b0, 0xe3190010, 0xe58d0018\n"
        ".word 0x13a00000, 0x158d0010, 0xe3190002, 0x0a000006\n"
        ".word 0xe59d006c, 0xe59d2190, 0xe1500002, 0x0a000002\n"
        ".word 0xe3a00000, 0xe58d0010, 0xe58d012c, 0xe59d0018\n"
        ".word 0xebfff69c, 0xe3500000, 0xe320f000, 0x0a00016a\n"
        ".word 0xe59f0090, 0xe59d2018, 0xe1520000, 0xe0421000\n"
        ".word 0x0a00007c, 0xaa00000f, 0xe2400010, 0xe1520000\n"
        ".word 0xe0421000, 0x0a000035, 0xaa000005, 0xe2420b3e\n"
        ".word 0xe2500001, 0x0a000018, 0xe3500001, 0x1a000089\n"
        ".word 0xea000233, 0xe351000e, 0x0a000049, 0xe351000f\n"
        ".word 0x1a000084, 0xea000069, 0xe2410002, 0xe3500005\n"
        ".word 0x379ff100, 0xea00007f, 0x002b0ec4, 0x002b1114\n"
        ".word 0x002b111c, 0x002b1128, 0x002b117c, 0x00464d48\n"
        ".word 0x00000000, 0x0044ea00, 0x437f0000, 0x004def08\n"
        ".word 0x00000667, 0x3f000000, 0x0000f814, 0xe59d012c\n"
        ".word 0xe3500000, 0x0a000004, 0xee3a0a6b, 0xeef00a6e\n"
        ".word 0xeeb40ae0, 0xeef1fa10, 0xcef0ea40, 0xeeb0aa6b\n"
        ".word 0xe3190004, 0x1a000009, 0xe59d0024, 0xe5900000\n"
        ".word 0xe5901024, 0xe59d0024, 0xe12fff31, 0xee000a10\n"
        ".word 0xedd40a07, 0xeeb80ac0, 0xee300a0c, 0xee30ca20\n"
        ".word 0xe59d006c, 0xe2800001, 0xe58d006c, 0xea0001ff\n"
        ".word 0xe5940000, 0xe2855001, 0xe3190020, 0xe0800285\n"
        ".word 0xe1d000b0, 0x1a00000f, 0xe3500000, 0x151f10a8\n"
        ".word 0xe59d2034, 0xe59d6114, 0x15911030, 0x17911100\n"
        ".word 0x05941038, 0xe1811002, 0xe58d100c, 0xe51f10c8\n"
        ".word 0xe5911010, 0xe3510000, 0x10811180, 0x15911004\n"
        ".word 0xe1811006, 0xe58d1008, 0xe51f10e4, 0xe5911010\n"
        ".word 0xe3510000, 0x17d10180, 0x03a00000, 0xe58d007c\n"
        ".word 0xea0001e2, 0xe3a00000, 0xe2851001, 0xe1c404b8\n"
        ".word 0xed1f0a42, 0xe1c414b6, 0xe3a03004, 0xe5c4005c\n"
        ".word 0xe5940000, 0xe2855001, 0xe1d414b8, 0xe0800285\n"
        ".word 0xe1d000b0, 0xe0842081, 0xe3500000, 0xe1a01420\n"
        ".word 0xe5c2105c, 0xe1d414b8, 0xe0841081, 0xe5c1005d\n"
        ".word 0x0a00000c, 0xe1d404b8, 0xe0831285, 0xe2800001\n"
        ".word 0xe1c404b8, 0xe5940000, 0xed941a16, 0xe0800001\n"
        ".word 0xe1d000d6, 0xee000a90, 0xeef80ae0, 0xee300a80\n"
        ".word 0xee310a00, 0xeaffffe5, 0xed840a13, 0xea0001bf\n"
        ".word 0xe2855004, 0xea0001bd, 0xe51f0194, 0xe590301c\n"
        ".word 0xe3530000, 0x0a000013, 0xe5941000, 0xe285c001\n"
        ".word 0xe2855002, 0xe081028c, 0xe59dc010, 0xe0811285\n"
        ".word 0xeef01a6a, 0xeef00a4c, 0xeeb00a4a, 0xe1d000b0\n"
        ".word 0xe1d110b0, 0xe22c2001, 0xed9d1a60, 0xe12fff33\n"
        ".word 0xee000a10, 0xedd40a06, 0xeeb80ac0, 0xee3a0a00\n"
        ".word 0xee30aa80, 0xea0001a5, 0xe1a00002, 0xebfff5ea\n"
        ".word 0xe0855000, 0xe320f000, 0xea0001a0, 0xed1f8a81\n"
        ".word 0xe3a00001, 0xe3a08000, 0xeef08a48, 0xe1a06008\n"
        ".word 0xe58d0070, 0xe5940000, 0xe085b006, 0xe080028b\n"
        ".word 0xe1d070b0, 0xe1a00007, 0xebfff5ee, 0xe3500000\n"
        ".word 0xe320f000, 0x0a000003, 0xe2470b3e, 0xe2500017\n"
        ".word 0x0a000015, 0xea000012, 0xe5941000, 0xe3a00004\n"
        ".word 0xe080028b, 0xe0800001, 0xe3190008, 0xe1d000d6\n"
        ".word 0xee000a10, 0xeeb80ac0, 0x0a000006, 0xe59d1018\n"
        ".word 0xe2410902, 0xe2500d05, 0x1a000002, 0xee200a0b\n"
        ".word 0xeebd0ac0, 0xeeb80ac0, 0xee780a00, 0xed940a06\n"
        ".word 0xee308a20, 0xe2866001, 0xeaffffdd, 0xe5940000\n"
        ".word 0xe2866001, 0xe0857006, 0xe0800287, 0xe1d0b0b0\n"
        ".word 0xe1a0000b, 0xebfff5cb, 0xe3500000, 0xe320f000\n"
        ".word 0x0a00004a, 0xe24b0b3e, 0xe2500018, 0x1afffff2\n"
        ".word 0xe59d0010, 0xe3500000, 0x159d011c, 0x13500000\n"
        ".word 0x0a000166, 0xeeb00a4a, 0xe3580000, 0xe3a06000\n"
        ".word 0xee080a0b, 0xee080acb, 0xeebd0ac0, 0xeef88ac0\n"
        ".word 0xda00015e, 0xeeb00a6f, 0xeef00a4c, 0xe51fb310\n"
        ".word 0xee300a80, 0xeef0ca40, 0xe28d0088, 0xe3a02004\n"
        ".word 0xe7901106, 0xe5940000, 0xe3190008, 0xe0822281\n"
        ".word 0xe0807002, 0xe1d720d6, 0xee002a10, 0xeeb88ac0\n"
        ".word 0x0a000006, 0xe59d3018, 0xe2432902, 0xe2522d05\n"
        ".word 0x1a000002, 0xee280a0b, 0xeebd0ac0, 0xeeb88ac0\n"
        ".word 0xe3a0c01c, 0xe5d72005, 0xe5d73007, 0xe08c1281\n"
        ".word 0xee002a90, 0xe7900001, 0xe59410a4, 0xee003a10\n"
        ".word 0xe591200c, 0xeef89a60, 0xe5d11024, 0xeeb89a40\n"
        ".word 0xe7920100, 0xe1a02001, 0xe1a01000, 0xe59b0000\n"
        ".word 0xebffe507, 0xeef01a49, 0xeeb01a69, 0xeef00a6c\n"
        ".word 0xeeb00a68, 0xe58da004, 0xe58da000, 0xe59d011c\n"
        ".word 0xed9d2a60, 0xe1a0300a, 0xe1a0200a, 0xe1a01007\n"
        ".word 0xebffe4bb, 0xee380a88, 0xedd40a2a, 0xe2866001\n"
        ".word 0xe1560008, 0xee708a80, 0xbaffffca, 0xea000123\n"
        ".word 0xe5941000, 0xe3a00004, 0xe0800287, 0xe0800001\n"
        ".word 0xe3190008, 0xe1d000d6, 0xee000a10, 0xeeb80ac0\n"
        ".word 0x0a000006, 0xe59d1018, 0xe2410902, 0xe2500d05\n"
        ".word 0x1a000002, 0xee200a0b, 0xeebd0ac0, 0xeeb80ac0\n"
        ".word 0xe28d0088, 0xe7807108, 0xe2888001, 0xee780a80\n"
        ".word 0xed940a2a, 0xee708a20, 0xeaffff93, 0xe3a00002\n"
        ".word 0xea000000, 0xe3a00000, 0xe58d0070, 0xea000107\n"
        ".word 0xe5940000, 0xe2855001, 0xe3190020, 0xe0800285\n"
        ".word 0xe1d060b0, 0x1a000009, 0xe1a00006, 0xebfa515d\n"
        ".word 0xe59d1034, 0xe1800001, 0xe58d000c, 0xe1a00006\n"
        ".word 0xebfa5192, 0xe59d1114, 0xe1800001, 0xe58d0008\n"
        ".word 0xe1a00006, 0xebfa5185, 0xe58d007c, 0xe320f000\n"
        ".word 0xea0000f2, 0xe5940000, 0xe2855001, 0xe59d112c\n"
        ".word 0xe0800285, 0xe1d000b0, 0xe3510000, 0xe58d006c\n"
        ".word 0x0a000004, 0xee3a0a6b, 0xeef00a6e, 0xeeb40ae0\n"
        ".word 0xeef1fa10, 0xcef0ea40, 0xeeb0aa6b, 0xe3190004\n"
        ".word 0x1a0000e2, 0xe59d0024, 0xe5900000, 0xe5901024\n"
        ".word 0xe59d0024, 0xe12fff31, 0xee000a90, 0xed941a07\n"
        ".word 0xed9d0a1b, 0xed9dca5f, 0xeeb80ac0, 0xeef80ae0\n"
        ".word 0xee700a81, 0xee00ca20, 0xea0000d4, 0xe59d0070\n"
        ".word 0xe3500002, 0x0a0000d1, 0xe5940000, 0xe3a01004\n"
        ".word 0xe0811285, 0xe0806001, 0xed9f9ab8, 0xe1d610d6\n"
        ".word 0xe3190040, 0xeef08a49, 0xee001a10, 0xeeb88ac0\n"
        ".word 0x0a00000a, 0xe5942014, 0xee001a10, 0xe5921004\n"
        ".word 0xeef80ac0, 0xe1d110d6, 0xee001a10, 0xeeb88ac0\n"
        ".word 0xee380a60, 0xee200a0b, 0xeebd0ac0, 0xeef88ac0\n"
        ".word 0xe3190008, 0x0a000003, 0xe59d2018, 0xe2421902\n"
        ".word 0xe2511d05, 0x0a000006, 0xe51f15b4, 0xe5911020\n"
        ".word 0xe3510000, 0x0a000005, 0xe59d2018, 0xe1510002\n"
        ".word 0x1a000002, 0xee280a0b, 0xeebd0ac0, 0xeeb88ac0\n"
        ".word 0xe59d1010, 0xe3510000, 0x0a0000a5, 0xe3a0301c\n"
        ".word 0xe0833285, 0xe5d61005, 0xe5d62007, 0xe7900003\n"
        ".word 0xe5943014, 0xee001a90, 0xee002a10, 0xe59dc07c\n"
        ".word 0xe593100c, 0xe5d32024, 0xe35c0000, 0xeef8da60\n"
        ".word 0xeeb8da40, 0xe7911100, 0xe51f061c, 0xe5900000\n"
        ".word 0x0a00006c, 0xebffe466, 0xe59d007c, 0xe3500002\n"
        ".word 0x1a000020, 0xeeb00a4f, 0xed9f9a7d, 0xee7a9a28\n"
        ".word 0xeddfca7c, 0xee3cca49, 0xe59d0028, 0xeef01a4d\n"
        ".word 0xeeb01a6d, 0xe1a03000, 0xe58d0000, 0xe58d0004\n"
        ".word 0xe59d0024, 0xed9d2a60, 0xe1a02003, 0xee3c0a00\n"
        ".word 0xe1a01006, 0xee30ea2c, 0xee390a89, 0xeef00a4e\n"
        ".word 0xebffe40f, 0xe59d0028, 0xee390aac, 0xeef01a4d\n"
        ".word 0xe1a03000, 0xeeb01a6d, 0xeef00a4e, 0xe58d0000\n"
        ".word 0xe58d0004, 0xe59d0024, 0xed9d2a60, 0xe1a02003\n"
        ".word 0xe1a01006, 0xebffe402, 0xeeb00a4f, 0xee7aca28\n"
        ".word 0xeddf9a5b, 0xe59d0008, 0xeef01a4d, 0xeeb01a6d\n"
        ".word 0xee7c8a00, 0xe1a03000, 0xe58d0000, 0xe58d0004\n"
        ".word 0xe59d0024, 0xee3c0ae9, 0xed9d2a60, 0xe1a02003\n"
        ".word 0xe1a01006, 0xeef00a68, 0xebffe3f1, 0xe59d0008\n"
        ".word 0xee3c0aa9, 0xeef01a4d, 0xe1a03000, 0xeeb01a6d\n"
        ".word 0xeef00a68, 0xe58d0000, 0xe58d0004, 0xe59d0024\n"
        ".word 0xed9d2a60, 0xe1a02003, 0xe1a01006, 0xebffe3e4\n"
        ".word 0xe59d0008, 0xee780ae9, 0xeef01a4d, 0xe1a03000\n"
        ".word 0xeeb01a6d, 0xeeb00a6c, 0xe58d0000, 0xe58d0004\n"
        ".word 0xe59d0024, 0xed9d2a60, 0xe1a02003, 0xe1a01006\n"
        ".word 0xebffe3d7, 0xe59d0008, 0xee780aa9, 0xeef01a4d\n"
        ".word 0xe1a03000, 0xeeb01a6d, 0xeeb00a6c, 0xe58d0000\n"
        ".word 0xe58d0004, 0xe59d0024, 0xed9d2a60, 0xe1a02003\n"
        ".word 0xe1a01006, 0xebffe3ca, 0xe59d000c, 0xeef01a4d\n"
        ".word 0xeeb01a6d, 0xe1a03000, 0xeef00a68, 0xeeb00a6c\n"
        ".word 0xe58d0000, 0xe58d0004, 0xe59d0024, 0xed9d2a60\n"
        ".word 0xe1a02003, 0xe1a01006, 0xebffe3bd, 0xee3cca09\n"
        ".word 0xe320f000, 0xea000026, 0xe320f000, 0xebffe3f8\n"
        ".word 0xe3190080, 0xe320f000, 0x0a000013, 0xeeb00a4f\n"
        ".word 0xe59d0128, 0xe59d110c, 0xeef01a4d, 0xeeb01a6d\n"
        ".word 0xe1cd00f0, 0xee7c0a00, 0xee3a0a28, 0xe59d2108\n"
        ".word 0xe59d3074, 0xe59d0024, 0xed9d2a60, 0xe1a01006\n"
        ".word 0xebffe3a7, 0xe320f000, 0xe320f000, 0xea000010\n"
        ".word 0x00000000, 0x3f800000, 0x40000000, 0xeeb00a4f\n"
        ".word 0xe59d000c, 0xeef01a4d, 0xeeb01a6d, 0xe1a03000\n"
        ".word 0xe58d0000, 0xee7c0a00, 0xee3a0a28, 0xe58d0004\n"
        ".word 0xe59d0024, 0xed9d2a60, 0xe1a02003, 0xe1a01006\n"
        ".word 0xebffe393, 0xee7a0a08, 0xed940a06, 0xee30aa20\n"
        ".word 0xe1c400dc, 0xe2855001, 0xe0800001, 0xe1550000\n"
        ".word 0xbafffda2, 0xe59d012c, 0xe3500000, 0x0a000004\n"
        ".word 0xee3a0a6b, 0xeef00a6e, 0xeeb40ae0, 0xeef1fa10\n"
        ".word 0xcef0ea40, 0xeeb00a6e, 0xe28ddf4e, 0xecbd8b10\n"
        ".word 0xe28dd01c, 0xe8bd8ff0\n"
    );
}

// DECOMP_FUNC(0x00302798, 3044)
// Capstone ARM: 759 instructions through unconditional pop; 8 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00302798() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd0d4, 0xe5902040\n"
        ".word 0xe58d2018, 0xe5901034, 0xe5922034, 0xe1510002\n"
        ".word 0xda000001, 0xe3520000, 0x1a0002e8, 0xe59d2018\n"
        ".word 0xe590003c, 0xe592204c, 0xe58d2004, 0xe59d2018\n"
        ".word 0xe5922038, 0xe58d2068, 0xe5902000, 0xe58d2008\n"
        ".word 0xe59d2004, 0xe5900004, 0xe3520000, 0x0a0002db\n"
        ".word 0xe59d2018, 0xed9f8adc, 0xed9d0a01, 0xe5d22088\n"
        ".word 0xe3520000, 0xe59d2018, 0xe2822044, 0xecd20a02\n"
        ".word 0x0a00000f, 0xed8d0a07, 0xeef81ac0, 0xee381a41\n"
        ".word 0xeeb80ac0, 0xee780a60, 0xe3a02000, 0xe58d208c\n"
        ".word 0xe3e02000, 0xe58d2088, 0xee211a21, 0xee200a80\n"
        ".word 0xeefd0ac1, 0xeebd0ac0, 0xedcd0a1b, 0xed8d0a15\n"
        ".word 0xea00000c, 0xed8d0a23, 0xeef81ac0, 0xeeb80ac0\n"
        ".word 0xe3a02000, 0xe58d201c, 0xe3a02001, 0xe58d2088\n"
        ".word 0xee600aa1, 0xee210a00, 0xeefd0ae0, 0xeebd0ac0\n"
        ".word 0xedcd0a1b, 0xed8d0a15, 0xe59d2018, 0xe5d22055\n"
        ".word 0xe3520000, 0x0a000001, 0xe3510000, 0x0a000065\n"
        ".word 0xe3a01000, 0xe58d109c, 0xe59d1018, 0xe5911050\n"
        ".word 0xe58d1094, 0xe5901008, 0xeddf9aac, 0xe5b14030\n"
        ".word 0xe5915008, 0xe5901054, 0xe3811021, 0xe5801054\n"
        ".word 0xe59d0018, 0xe5900058, 0xe3c004ff, 0xebfd1143\n"
        ".word 0xe59f628c, 0xe5961100, 0xe58d10a0, 0xe5961104\n"
        ".word 0xe58d1074, 0xe5961108, 0xe58d10a8, 0xe596010c\n"
        ".word 0xe58d007c, 0xe59d0018, 0xe590005c, 0xe3c004ff\n"
        ".word 0xebfd1136, 0xe59d1068, 0xe3510000, 0xe3a01000\n"
        ".word 0xe58d1064, 0xe5961100, 0xe58d1098, 0xe5961104\n"
        ".word 0xe58d1044, 0xe5961108, 0xe58d1048, 0xe596010c\n"
        ".word 0xe58d004c, 0xe59d0018, 0xedd08a21, 0xe5d00054\n"
        ".word 0xe58d00bc, 0xda000281, 0xe59d0054, 0xeddfca85\n"
        ".word 0xe59d1004, 0xeeb0ca69, 0xeeb00a6c, 0xeef0da48\n"
        ".word 0xe59f9210, 0xe59fb210, 0xed9ffa7f, 0xeddffa7f\n"
        ".word 0xee280a80, 0xed9fea7e, 0xeddfea80, 0xe0410000\n"
        ".word 0xe58d00d0, 0xeeb0da40, 0xe59d0008, 0xe5900000\n"
        ".word 0xe3700002, 0xe58d0000, 0x0a000261, 0xe3700001\n"
        ".word 0x0a000025, 0xe59d108c, 0xe1500001, 0x0eb00a4c\n"
        ".word 0x03a00000, 0x1a000079, 0xe3a01000, 0xe0802080\n"
        ".word 0xe6bf3f31, 0xe6bfcf31, 0xe6bf7f31, 0xe0842102\n"
        ".word 0xe6bf6f31, 0xe0851100, 0xed820a00, 0xed820a01\n"
        ".word 0xe1a07c27, 0xed820a02, 0xe1a03823, 0xe5c17000\n"
        ".word 0xe1a0c42c, 0xe5c13001, 0xe2800001, 0xe5c1c002\n"
        ".word 0xe350000d, 0xe5c16003, 0xbaffffea, 0xe59d00bc\n"
        ".word 0xe59d1008, 0xe3500000, 0x13e00000, 0x03e00001\n"
        ".word 0xe5810000, 0xea00023e, 0xe59d1068, 0xe58d1094\n"
        ".word 0xe3a01001, 0xe58d109c, 0xeaffff99, 0xe59d0094\n"
        ".word 0xe3500000, 0x0a000236, 0xe3a00000, 0xebfd23f6\n"
        ".word 0xeef00a4f, 0xe59d0008, 0xee200a20, 0xed800a02\n"
        ".word 0xe59d0018, 0xed908a1c, 0xe3a00000, 0xebfd23ee\n"
        ".word 0xeeb09a6d, 0xe59d0018, 0xed901a1b, 0xee39aa48\n"
        ".word 0xe59d0008, 0xeef00a4a, 0xee400a08, 0xee200a81\n"
        ".word 0xed800a03, 0xe3a00000, 0xebfd23e3, 0xee00aa08\n"
        ".word 0xe59d0018, 0xed900a1b, 0xe59d0008, 0xee2a0a00\n"
        ".word 0xed800a04, 0xe59d0018, 0xed908a1e, 0xe3a00000\n"
        ".word 0xebfd23d9, 0xee790a48, 0xe59d0018, 0xed901a1d\n"
        ".word 0xe59d0008, 0xee400a08, 0xee200a81, 0xed800a05\n"
        ".word 0xe3a00000, 0xebfd23d0, 0xe59d0018, 0xedd00a20\n"
        ".word 0xedd01a1f, 0xe59d0008, 0xee391a60, 0xee001a20\n"
        ".word 0xee210a21, 0xed800a01, 0xe3a00000, 0xebfd23c6\n"
        ".word 0xe59d0018, 0xed901a1a, 0xedd01a18, 0xe59d009c\n"
        ".word 0xee790a41, 0xe3500000, 0xe59d0008, 0xee400a01\n"
        ".word 0xee210aa0, 0xed800a06, 0x0a000011, 0xe3a00000\n"
        ".word 0xebfd238c, 0xe59d1004, 0xe320f000, 0xebff1029\n"
        ".word 0xe59d0008, 0xe5801000, 0xea00000c, 0x3f800000\n"
        ".word 0x00000000, 0x004ea81c, 0x3f000000, 0x40c90fdb\n"
        ".word 0xbf000000, 0x4222f983, 0x00472550, 0x004725d4\n"
        ".word 0x437f0000, 0xe59d0008, 0xed9d0a07, 0xed800a00\n"
        ".word 0xe59d0094, 0xe2400001, 0xe58d0094, 0xea0001e0\n"
        ".word 0xeeb01a4c, 0xee000a90, 0xe59d0008, 0xeeb41ae8\n"
        ".word 0xed900a02, 0xeef1fa10, 0xeef80ae0, 0xda000007\n"
        ".word 0xeeb01a4d, 0xed902a01, 0xeef01a6f, 0xeec22a01\n"
        ".word 0xee221aa1, 0xeef40ac1, 0xeef1fa10, 0xcef00a41\n"
        ".word 0xeeb01a6c, 0xedd01a01, 0xed902a05, 0xe59f0768\n"
        ".word 0xe51f7094, 0xee682aa0, 0xe890100e, 0xe2870c01\n"
        ".word 0xe880100e, 0xe59d0008, 0xee421a81, 0xed971a40\n"
        ".word 0xee610aa0, 0xee328a20, 0xedd00a06, 0xe2870c01\n"
        ".word 0xee211a20, 0xed871a40, 0xed971a41, 0xee211a20\n"
        ".word 0xed871a41, 0xed971a42, 0xee211a20, 0xed871a42\n"
        ".word 0xed971a43, 0xee610a20, 0xedc70a43, 0xeef00a4e\n"
        ".word 0xec90aa04, 0xee200a20, 0xed8d0a08, 0xebfed1ca\n"
        ".word 0xeeb09a40, 0xed9d0a08, 0xebfed1e1, 0xeef00a69\n"
        ".word 0xeeb01a69, 0xed879a40, 0xe2871e12, 0xedc70a41\n"
        ".word 0xed870a42, 0xed871a43, 0xed879a48, 0xedc70a49\n"
        ".word 0xed870a4a, 0xed871a4b, 0xe59d0008, 0xedd70a40\n"
        ".word 0xed900a03, 0xe1a00001, 0xe2871e11, 0xee600a80\n"
        ".word 0xedc70a40, 0xedd70a41, 0xee600a80, 0xedc70a41\n"
        ".word 0xedd70a42, 0xee600a80, 0xedc70a42, 0xedd70a43\n"
        ".word 0xee200a80, 0xed870a43, 0xe890104c, 0xe2870c01\n"
        ".word 0xe881104c, 0xe2873f41, 0xedd70a44, 0xec902a04\n"
        ".word 0xe59d0008, 0xed900a04, 0xe2870e12, 0xee600a80\n"
        ".word 0xedc70a44, 0xedd70a45, 0xee600a80, 0xedc70a45\n"
        ".word 0xedd70a46, 0xee600a80, 0xedc70a46, 0xedd70a47\n"
        ".word 0xee200a80, 0xed870a47, 0xed914a03, 0xec900a04\n"
        ".word 0xe2870c01, 0xecd14a03, 0xe2871c01, 0xec800a04\n"
        ".word 0xe2870f49, 0xed970a40, 0xee200a08, 0xed870a40\n"
        ".word 0xed970a41, 0xee200a08, 0xed870a41, 0xed970a42\n"
        ".word 0xee200a08, 0xed870a42, 0xed970a43, 0xee200a08\n"
        ".word 0xed870a43, 0xed970a40, 0xed977a43, 0xedd70a48\n"
        ".word 0xedd77a4b, 0xec931a02, 0xe2873f49, 0xec936a02\n"
        ".word 0xed870a48, 0xed877a4b, 0xe2872f41, 0xec801a02\n"
        ".word 0xe2870e11, 0xedc70a40, 0xedc77a43, 0xe3a06000\n"
        ".word 0xec826a02, 0xed910a00, 0xedd10a02, 0xe2871e12\n"
        ".word 0xeeb10a40, 0xedc70a40, 0xed870a42, 0xec80aa04\n"
        ".word 0xe2870f41, 0xed970a40, 0xedd70a44, 0xee200a20\n"
        ".word 0xed870a40, 0xed970a41, 0xedd70a45, 0xee200a20\n"
        ".word 0xed870a41, 0xed970a42, 0xedd70a46, 0xee200a20\n"
        ".word 0xed870a42, 0xedd70a47, 0xed970a43, 0xee200a20\n"
        ".word 0xed870a43, 0xe891100c, 0xe597112c, 0xedd71a40\n"
        ".word 0xec900a03, 0xe589100c, 0xe889100c, 0xe5842000\n"
        ".word 0xe5990004, 0xe5840004, 0xe5990008, 0xe5840008\n"
        ".word 0xe51f02e4, 0xe0861086, 0xeeb06a42, 0xe084a101\n"
        ".word 0xe2801c01, 0xe2803e11, 0xec812a04, 0xe2807e12\n"
        ".word 0xe2808e11, 0xe58d3024, 0xe2803e11, 0xe08b0106\n"
        ".word 0xe1a02001, 0xedd06a00, 0xe1a0c001, 0xe1a0e001\n"
        ".word 0xee266a26, 0xed816a00, 0xed916a01, 0xedd06a00\n"
        ".word 0xee266a26, 0xed816a01, 0xed916a02, 0xedd06a00\n"
        ".word 0xee266a26, 0xed816a02, 0xedd06a00, 0xed916a03\n"
        ".word 0xee266a26, 0xed816a03, 0xed926a00, 0xedd76a00\n"
        ".word 0xee366a26, 0xed826a00, 0xed926a01, 0xedd76a01\n"
        ".word 0xee366a26, 0xed826a01, 0xed926a02, 0xedd76a02\n"
        ".word 0xee366a26, 0xed826a02, 0xedd76a03, 0xed926a03\n"
        ".word 0xee366a26, 0xed826a03, 0xe59d0024, 0xece01a01\n"
        ".word 0xec800a03, 0xe59f0454, 0xed936a00, 0xe0800106\n"
        ".word 0xe2866001, 0xedd06a00, 0xe3560006, 0xee266a26\n"
        ".word 0xed836a00, 0xed936a01, 0xedd06a00, 0xee266a26\n"
        ".word 0xed836a01, 0xed936a02, 0xedd06a00, 0xee266a26\n"
        ".word 0xed836a02, 0xedd06a00, 0xed936a03, 0xee266a26\n"
        ".word 0xed836a03, 0xed9c6a00, 0xedd86a00, 0xee366a26\n"
        ".word 0xed8c6a00, 0xed9c6a01, 0xedd86a01, 0xee366a26\n"
        ".word 0xed8c6a01, 0xed9c6a02, 0xedd86a02, 0xee366a26\n"
        ".word 0xed8c6a02, 0xedd86a03, 0xed9c6a03, 0xee366a26\n"
        ".word 0xed8c6a03, 0xec9e6a04, 0xec896a04, 0xed8a6a03\n"
        ".word 0xed996a01, 0xed8a6a04, 0xed996a02, 0xed8a6a05\n"
        ".word 0xbaffffa2, 0xe3a06006, 0xe51f045c, 0xe0861086\n"
        ".word 0xe084a101, 0xe2801c01, 0xed804a43, 0xe2802e11\n"
        ".word 0xecc14a03, 0xe2807e12, 0xed902a40, 0xe58d2024\n"
        ".word 0xe2802e11, 0xe2808e11, 0xe08b0106, 0xe1a0c001\n"
        ".word 0xedd02a00, 0xe1a03001, 0xe1a0e001, 0xee222a22\n"
        ".word 0xed812a00, 0xed912a01, 0xedd02a00, 0xee222a22\n"
        ".word 0xed8c2a01, 0xed9c2a02, 0xedd02a00, 0xee222a22\n"
        ".word 0xed8c2a02, 0xedd02a00, 0xed9c2a03, 0xee222a22\n"
        ".word 0xed8c2a03, 0xed912a00, 0xedd72a00, 0xee322a22\n"
        ".word 0xed812a00, 0xed912a01, 0xedd72a01, 0xee322a22\n"
        ".word 0xed812a01, 0xed912a02, 0xedd72a02, 0xee322a22\n"
        ".word 0xed812a02, 0xedd72a03, 0xed912a03, 0xee322a22\n"
        ".word 0xed812a03, 0xe59d0024, 0xece01a01, 0xec800a03\n"
        ".word 0xe59f02d8, 0xed922a00, 0xe0800106, 0xe2866001\n"
        ".word 0xedd02a00, 0xe356000c, 0xee222a22, 0xed822a00\n"
        ".word 0xed922a01, 0xedd02a00, 0xee222a22, 0xed822a01\n"
        ".word 0xed922a02, 0xedd02a00, 0xee222a22, 0xed822a02\n"
        ".word 0xedd02a00, 0xed922a03, 0xee222a22, 0xed822a03\n"
        ".word 0xed932a00, 0xedd82a00, 0xee322a22, 0xed832a00\n"
        ".word 0xed932a01, 0xedd82a01, 0xee322a22, 0xed832a01\n"
        ".word 0xed932a02, 0xedd82a02, 0xee322a22, 0xed832a02\n"
        ".word 0xedd82a03, 0xed932a03, 0xee322a22, 0xed832a03\n"
        ".word 0xec9e2a04, 0xec892a04, 0xed8a2a03, 0xed992a01\n"
        ".word 0xed8a2a04, 0xed992a02, 0xed8a2a05, 0xbaffffa1\n"
        ".word 0xe59d0000, 0xe59d106c, 0xe1500001, 0xaa000005\n"
        ".word 0xee000a10, 0xee001a90, 0xeeb80ac0, 0xeef80ae0\n"
        ".word 0xee808a20, 0xea00000c, 0xe59d1054, 0xe1500001\n"
        ".word 0xdeb08a6d, 0xda000008, 0xe59d0004, 0xe59d1000\n"
        ".word 0xe0400001, 0xe59d10d0, 0xee000a90, 0xee001a10\n"
        ".word 0xeef80ae0, 0xeeb80ac0, 0xee808a80, 0xe59f01c8\n"
        ".word 0xe51f8634, 0xe890100e, 0xe2880e11, 0xe880100e\n"
        ".word 0xe28d1044, 0xe2880f41, 0xed980a44, 0xee200a08\n"
        ".word 0xed880a44, 0xed980a45, 0xee200a08, 0xed880a45\n"
        ".word 0xed980a46, 0xee200a08, 0xed880a46, 0xed980a47\n"
        ".word 0xee200a08, 0xed880a47, 0xeddd1a26, 0xec910a03\n"
        ".word 0xedc81a40, 0xec800a03, 0xed980a40, 0xedd80a44\n"
        ".word 0xee200a20, 0xed880a40, 0xed980a41, 0xedd80a45\n"
        ".word 0xee200a20, 0xed880a41, 0xed980a42, 0xedd80a46\n"
        ".word 0xee200a20, 0xed880a42, 0xedd80a47, 0xed980a43\n"
        ".word 0xee200a20, 0xed880a43, 0xebfd0ed3, 0xe3a02001\n"
        ".word 0xe6bfcf30, 0xe6bf6f30, 0xe0851102, 0xe6bf7f30\n"
        ".word 0xe1a0cc2c, 0xe1a06826, 0xe5c1c000, 0xe6bf3f30\n"
        ".word 0xe1a07427, 0xe5c16001, 0xe2822001, 0xe5c17002\n"
        ".word 0xe352000d, 0xe5c13003, 0xbafffff0, 0xe2880c01\n"
        ".word 0xeddd0a1d, 0xed9d1a2a, 0xeddd1a1f, 0xed9d0a28\n"
        ".word 0xe2881e11, 0xec800a04, 0xe2888c01, 0xedd10a00\n"
        ".word 0xed980a00, 0xee200a20, 0xed880a00, 0xed980a01\n"
        ".word 0xedd10a01, 0xee200a20, 0xed880a01, 0xed980a02\n"
        ".word 0xedd10a02, 0xee200a20, 0xed880a02, 0xedd10a03\n"
        ".word 0xed980a03, 0xee200a20, 0xed880a03, 0xebfd0eaa\n"
        ".word 0xeeb00a6e, 0xee280a00, 0xeebc0ac0, 0xee101a10\n"
        ".word 0xe1800c01, 0xe6bf1f30, 0xe6bf2f30, 0xe6bf3f30\n"
        ".word 0xe1a01c21, 0xe1a02822, 0xe5c51000, 0xe6bf0f30\n"
        ".word 0xe1a03423, 0xe5c52001, 0xe5c53002, 0xe5c50003\n"
        ".word 0xe59d0000, 0xe59d1088, 0xe0800001, 0xe59d1008\n"
        ".word 0xe5810000, 0xe59d0064, 0xe284409c, 0xe2855034\n"
        ".word 0xe2800001, 0xe58d0064, 0xe59d0008, 0xe280001c\n"
        ".word 0xe58d0008, 0xe1cd06d4, 0xe1500001, 0xbafffd8d\n"
        ".word 0xe28dd0d4, 0xecbd8b10, 0xe8bd8ff0, 0x00472520\n"
        ".word 0x004725a0\n"
    );
}

// DECOMP_FUNC(0x00318e5c, 3088)
// Capstone ARM: 771 instructions through unconditional pop; 4 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_00318e5c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd0c4, 0xe5902040\n"
        ".word 0xe58d2030, 0xe5901034, 0xe5922034, 0xe1510002\n"
        ".word 0xda000001, 0xe3520000, 0x1a0002f4, 0xe59d2030\n"
        ".word 0xe590003c, 0xe592204c, 0xe58d2004, 0xe59d2030\n"
        ".word 0xe5922038, 0xe58d2088, 0xe5902000, 0xe58d200c\n"
        ".word 0xe59d2004, 0xe5900004, 0xe3520000, 0x0a0002e7\n"
        ".word 0xed9d0a01, 0xe59d2030, 0xeef81ac0, 0xe2823044\n"
        ".word 0xeeb80ac0, 0xecd30a02, 0xe5d22055, 0xe3520000\n"
        ".word 0xee600aa1, 0xee210a00, 0xeefd0ae0, 0xeebd0ac0\n"
        ".word 0xee102a90, 0xe58d2084, 0xed8d0a0f, 0x0a000001\n"
        ".word 0xe3510000, 0x0a000065, 0xe3a01000, 0xe58d1094\n"
        ".word 0xe59d1030, 0xe5911050, 0xe58d10a4, 0xe5901008\n"
        ".word 0xeddf8ac7, 0xe5b14030, 0xeef0da68, 0xe5915008\n"
        ".word 0xe5901054, 0xe3811021, 0xe5801054, 0xe59d0030\n"
        ".word 0xe5900058, 0xe3c004ff, 0xebfcb7ab, 0xe59f62f4\n"
        ".word 0xe5961100, 0xe58d1070, 0xe5961104, 0xe58d1044\n"
        ".word 0xe5961108, 0xe58d1048, 0xe596010c, 0xe58d004c\n"
        ".word 0xe59d0030, 0xe590005c, 0xe3c004ff, 0xebfcb79e\n"
        ".word 0xe5961100, 0xed9f8ab0, 0xe58d1060, 0xe5961104\n"
        ".word 0xe58d1050, 0xe5961108, 0xe58d10a8, 0xe596010c\n"
        ".word 0xe3a01000, 0xe58d0058, 0xe59d0030, 0xed900a23\n"
        ".word 0xeef0ea40, 0xed900a26, 0xe5d00054, 0xe58d10a0\n"
        ".word 0xeeb0ea40, 0xe1cd0afc, 0xe58d1038, 0xe59d0088\n"
        ".word 0xe58d1068, 0xe58d1040, 0xe3500000, 0xda00029f\n"
        ".word 0xe59d003c, 0xe59d1004, 0xeef0fa68, 0xeeb0fa48\n"
        ".word 0xe59f9258, 0xe0410000, 0xe58d00b4, 0xe59d000c\n"
        ".word 0xe5900000, 0xe3700002, 0xe58d0000, 0x0a000287\n"
        ".word 0xe3700001, 0x0a000026, 0xe1a01000, 0xe59d0004\n"
        ".word 0xe1500001, 0xdeb00a6f, 0xd3a00000, 0xca000089\n"
        ".word 0xe3a01000, 0xe0802080, 0xe6bf3f31, 0xe6bfcf31\n"
        ".word 0xe6bf7f31, 0xe0842102, 0xe6bf6f31, 0xe0851100\n"
        ".word 0xed820a00, 0xed820a01, 0xe1a07c27, 0xed820a02\n"
        ".word 0xe1a03823, 0xe5c17000, 0xe1a0c42c, 0xe5c13001\n"
        ".word 0xe2800001, 0xe5c1c002, 0xe350000d, 0xe5c16003\n"
        ".word 0xbaffffea, 0xe59d00ac, 0xe59d100c, 0xe3500000\n"
        ".word 0x13e00000, 0x03e00001, 0xe5810000, 0xea000263\n"
        ".word 0xe59d1088, 0xe58d10a4, 0xe3a01001, 0xe58d1094\n"
        ".word 0xeaffff99, 0xe59d00a4, 0xe3500000, 0x0a00025b\n"
        ".word 0xe3a00000, 0xebfcca5f, 0xeddf0a61, 0xe59d000c\n"
        ".word 0xee200a20, 0xed800a03, 0xe59d0030, 0xedd08a1c\n"
        ".word 0xe3a00000, 0xebfcca57, 0xeeb09a4f, 0xe59d0030\n"
        ".word 0xed901a1b, 0xee799a68, 0xe59d000c, 0xeef00a69\n"
        ".word 0xee400a28, 0xee200a81, 0xed800a04, 0xe3a00000\n"
        ".word 0xebfcca4c, 0xee409a28, 0xe59d0030, 0xed900a1b\n"
        ".word 0xe59d000c, 0xee290a80, 0xed800a05, 0xe3a00000\n"
        ".word 0xebfcca44, 0xe59d0030, 0xedd00a1e, 0xedd01a1d\n"
        ".word 0xe3a00000, 0xee391a60, 0xee001a20, 0xee618a21\n"
        ".word 0xebfcca3c, 0xe59d0030, 0xed9d1a01, 0xedd00a20\n"
        ".word 0xed902a1f, 0xeeb81ac1, 0xee791a60, 0xe59d000c\n"
        ".word 0xedc08a06, 0xe59d000c, 0xee401a20, 0xee210a82\n"
        ".word 0xee300a68, 0xeec00a01, 0xedc00a07, 0xe3a00000\n"
        ".word 0xebfcca2c, 0xe59d0030, 0xedd00a25, 0xedd01a24\n"
        ".word 0xe59d000c, 0xee391a60, 0xee001a20, 0xee210a21\n"
        ".word 0xed800a01, 0xe3a00000, 0xebfcca22, 0xe59d0030\n"
        ".word 0xedd00a22, 0xedd01a21, 0xe59d000c, 0xee391a60\n"
        ".word 0xee001a20, 0xee210a21, 0xed800a02, 0xe3a00000\n"
        ".word 0xebfcca18, 0xe59d0030, 0xed901a1a, 0xedd01a18\n"
        ".word 0xe59d0094, 0xee790a41, 0xe3500000, 0xe59d000c\n"
        ".word 0xee400a01, 0xee210aa0, 0xed800a08, 0x059d100c\n"
        ".word 0xe3a00000, 0x05810000, 0x0a000005, 0xebfcc9dc\n"
        ".word 0xe59d1004, 0xe320f000, 0xebfeb679, 0xe59d000c\n"
        ".word 0xe5801000, 0xe59d00a4, 0xe2400001, 0xe58d00a4\n"
        ".word 0xea0001fa, 0x00000000, 0x004ea81c, 0x3f800000\n"
        ".word 0x00472550, 0x40c90fdb, 0xe59d000c, 0xee001a10\n"
        ".word 0xe51f7020, 0xeddf1afc, 0xed902a02, 0xed903a03\n"
        ".word 0xedd02a01, 0xedd00a07, 0xedd08a04, 0xe2800014\n"
        ".word 0xeeb80ac0, 0xecd0aa02, 0xe2871f41, 0xe59f03cc\n"
        ".word 0xeef03a4e, 0xe2872c01, 0xecb01a01, 0xec904a03\n"
        ".word 0xee00ba80, 0xed871a40, 0xeeb01a6e, 0xec814a03\n"
        ".word 0xee633a80, 0xe59d100c, 0xed974a40, 0xe2870c01\n"
        ".word 0xee211a00, 0xedd10a08, 0xee244a20, 0xee633a80\n"
        ".word 0xee012a21, 0xee412a21, 0xed874a40, 0xed921a01\n"
        ".word 0xee211a20, 0xee22ca80, 0xed821a01, 0xee221a00\n"
        ".word 0xed920a02, 0xee200a20, 0xee03cae1, 0xed820a02\n"
        ".word 0xee330a01, 0xed921a03, 0xee610a20, 0xedc20a03\n"
        ".word 0xeddf0ad3, 0xecf0ca01, 0xee20da20, 0xec909a03\n"
        ".word 0xeeb00a4d, 0xebfe781f, 0xeef0ba40, 0xeeb00a4d\n"
        ".word 0xebfe7836, 0xeef00a6d, 0xeeb01a6d, 0xedc7ba40\n"
        ".word 0xe2871c01, 0xe2870e12, 0xedc70a41, 0xed870a42\n"
        ".word 0xed871a43, 0xedc7ba48, 0xedc70a49, 0xed870a4a\n"
        ".word 0xed871a4b, 0xed970a40, 0xe2873e12, 0xe3a06000\n"
        ".word 0xee200a0b, 0xed870a40, 0xed970a41, 0xee200a0b\n"
        ".word 0xed870a41, 0xed970a42, 0xee200a0b, 0xed870a42\n"
        ".word 0xed970a43, 0xee200a0b, 0xed870a43, 0xed87ca41\n"
        ".word 0xec912a04, 0xec900a04, 0xec802a04, 0xe2870f45\n"
        ".word 0xec810a04, 0xe2871c01, 0xed970a40, 0xedd70a42\n"
        ".word 0xeeb10a40, 0xedc70a40, 0xed870a42, 0xedc7ca44\n"
        ".word 0xec809a03, 0xe2870c01, 0xed970a40, 0xedd70a44\n"
        ".word 0xee200a20, 0xed870a40, 0xed970a41, 0xedd70a45\n"
        ".word 0xee200a20, 0xed870a41, 0xed970a42, 0xedd70a46\n"
        ".word 0xee200a20, 0xed870a42, 0xedd70a47, 0xed970a43\n"
        ".word 0xee200a20, 0xed810a03, 0xe8931006, 0xe593300c\n"
        ".word 0xecf01a01, 0xec900a03, 0xe589300c, 0xe8891006\n"
        ".word 0xe5841000, 0xe5990004, 0xe5840004, 0xe5990008\n"
        ".word 0xe5840008, 0xe51f0204, 0xe59d20a0, 0xeeb02a48\n"
        ".word 0xe59d30b0, 0xe0861086, 0xe5802100, 0xedc08a41\n"
        ".word 0xe084a101, 0xe5803108, 0xe2801c01, 0xed802a43\n"
        ".word 0xe2807e12, 0xe280ee11, 0xe59f01e8, 0xee022a10\n"
        ".word 0xe1a02001, 0xe0800106, 0xe1a0300e, 0xedd02a00\n"
        ".word 0xe1a08003, 0xe1a0c001, 0xee222a22, 0xe1a0b001\n"
        ".word 0xed812a00, 0xedd02a00, 0xee282aa2, 0xed812a01\n"
        ".word 0xed912a02, 0xedd02a00, 0xee222a22, 0xed812a02\n"
        ".word 0xedd02a00, 0xed912a03, 0xe59f019c, 0xee222a22\n"
        ".word 0xe0800106, 0xe2866001, 0xe3560006, 0xed812a03\n"
        ".word 0xed922a00, 0xedd72a00, 0xee322a22, 0xed822a00\n"
        ".word 0xed922a01, 0xedd72a01, 0xee322a22, 0xed822a01\n"
        ".word 0xed922a02, 0xedd72a02, 0xee322a22, 0xed822a02\n"
        ".word 0xedd72a03, 0xed922a03, 0xee322a22, 0xed822a03\n"
        ".word 0xecee1a01, 0xec8e0a03, 0xedd02a00, 0xed932a00\n"
        ".word 0xee222a22, 0xed832a00, 0xed932a01, 0xedd02a00\n"
        ".word 0xee222a22, 0xed832a01, 0xed932a02, 0xedd02a00\n"
        ".word 0xee222a22, 0xed832a02, 0xedd02a00, 0xed932a03\n"
        ".word 0xee222a22, 0xed832a03, 0xed9c2a00, 0xedd82a00\n"
        ".word 0xee322a22, 0xed8c2a00, 0xed9c2a01, 0xedd82a01\n"
        ".word 0xee322a22, 0xed8c2a01, 0xed9c2a02, 0xedd82a02\n"
        ".word 0xee322a22, 0xed8c2a02, 0xedd82a03, 0xed9c2a03\n"
        ".word 0xee322a22, 0xed8c2a03, 0xec9b2a04, 0xec892a04\n"
        ".word 0xed8a2a03, 0xe5990004, 0xe58a0010, 0xe5990008\n"
        ".word 0xe58a0014, 0xbaffff9e, 0xe59fb098, 0xe3a06006\n"
        ".word 0xe51f0390, 0xe59d2068, 0xe59d3038, 0xeeb02a48\n"
        ".word 0xe5802100, 0xedc0aa41, 0xe5803108, 0xe0861086\n"
        ".word 0xed802a43, 0xed902a40, 0xe2802e11, 0xe084a101\n"
        ".word 0xe58d2018, 0xe2801c01, 0xe2807e12, 0xe2802e11\n"
        ".word 0xe2808e11, 0xe08b0106, 0xe1a0c001, 0xedd02a00\n"
        ".word 0xe1a03001, 0xe1a0e001, 0xee222a22, 0xed812a00\n"
        ".word 0xed912a01, 0xedd02a00, 0xee222a22, 0xed812a01\n"
        ".word 0xed9c2a02, 0xedd02a00, 0xee222a22, 0xed8c2a02\n"
        ".word 0xedd02a00, 0xed9c2a03, 0xea000004, 0x3f000000\n"
        ".word 0x00472520, 0x4222f983, 0x004725d4, 0x004725a0\n"
        ".word 0xee222a22, 0xed8c2a03, 0xed912a00, 0xedd72a00\n"
        ".word 0xee322a22, 0xed812a00, 0xed912a01, 0xedd72a01\n"
        ".word 0xee322a22, 0xed812a01, 0xed912a02, 0xedd72a02\n"
        ".word 0xee322a22, 0xed812a02, 0xedd72a03, 0xed912a03\n"
        ".word 0xee322a22, 0xed812a03, 0xe59d0018, 0xece01a01\n"
        ".word 0xec800a03, 0xe51f0060, 0xed922a00, 0xe0800106\n"
        ".word 0xe2866001, 0xedd02a00, 0xe356000c, 0xee222a22\n"
        ".word 0xed822a00, 0xed922a01, 0xedd02a00, 0xee222a22\n"
        ".word 0xed822a01, 0xed922a02, 0xedd02a00, 0xee222a22\n"
        ".word 0xed822a02, 0xedd02a00, 0xed922a03, 0xee222a22\n"
        ".word 0xed822a03, 0xed932a00, 0xedd82a00, 0xee322a22\n"
        ".word 0xed832a00, 0xed932a01, 0xedd82a01, 0xee322a22\n"
        ".word 0xed832a01, 0xed932a02, 0xedd82a02, 0xee322a22\n"
        ".word 0xed832a02, 0xedd82a03, 0xed932a03, 0xee322a22\n"
        ".word 0xed832a03, 0xec9e2a04, 0xec892a04, 0xed8a2a03\n"
        ".word 0xe5990004, 0xe58a0010, 0xe5990008, 0xe58a0014\n"
        ".word 0xbaffff96, 0xe59d0084, 0xe59d1000, 0xe1510000\n"
        ".word 0xaa000004, 0xee001a10, 0xee000a90, 0xeeb81ac0\n"
        ".word 0xeef80ae0, 0xea00000a, 0xe59d003c, 0xe1500001\n"
        ".word 0xaeb00a4f, 0xaa000007, 0xe59d0004, 0xe0400001\n"
        ".word 0xe59d10b4, 0xee010a10, 0xee001a10, 0xeeb81ac1\n"
        ".word 0xeef80ac0, 0xee810a20, 0xe51f0170, 0xe51f858c\n"
        ".word 0xeddd0a14, 0xed9d1a2a, 0xe2881e11, 0xecf02a01\n"
        ".word 0xeddd1a16, 0xe288cc01, 0xec903a03, 0xe1a00001\n"
        ".word 0xe28c7004, 0xe1a03000, 0xecc12a04, 0xe1a0100c\n"
        ".word 0xe1a06001, 0xedd02a00, 0xed9f2a97, 0xe3a02001\n"
        ".word 0xee622a80, 0xedc02a00, 0xedd02a01, 0xee622a80\n"
        ".word 0xedc02a01, 0xedd02a02, 0xee622a80, 0xedc02a02\n"
        ".word 0xedd02a03, 0xee622a80, 0xedc02a03, 0xeddd2a18\n"
        ".word 0xedcc2a00, 0xecc70a03, 0xedd10a00, 0xed931a00\n"
        ".word 0xee600a81, 0xedc10a00, 0xedd10a01, 0xed931a01\n"
        ".word 0xee600a81, 0xedc10a01, 0xedd10a02, 0xed931a02\n"
        ".word 0xee600a81, 0xedc10a02, 0xed901a03, 0xedd10a03\n"
        ".word 0xee600a81, 0xedcc0a03, 0xedd62a01, 0xedd60a00\n"
        ".word 0xed961a02, 0xee622a82, 0xee600a82, 0xedd11a03\n"
        ".word 0xee213a02, 0xee611a82, 0xeebc1ae2, 0xeefc0ae0\n"
        ".word 0xee111a10, 0xeebc1ac3, 0xee100a90, 0xeefc0ae1\n"
        ".word 0xe20130ff, 0xe1a00c00, 0xe1800803, 0xee11ca10\n"
        ".word 0xee101a90, 0xe20cc0ff, 0xe20110ff, 0xe180040c\n"
        ".word 0xe1811000, 0xe0850102, 0xe6bfcf31, 0xe6bf6f31\n"
        ".word 0xe6bf7f31, 0xe1a0cc2c, 0xe1a06826, 0xe5c0c000\n"
        ".word 0xe6bf3f31, 0xe1a07427, 0xe5c06001, 0xe2822001\n"
        ".word 0xe5c07002, 0xe352000d, 0xe5c03003, 0xbafffff0\n"
        ".word 0xe28d0044, 0xe2881c01, 0xecd00a03, 0xee200a02\n"
        ".word 0xe59d0000, 0xeddd2a1c, 0xe2882e11, 0xe2806001\n"
        ".word 0xe1a00001, 0xedc82a40, 0xe2881f41, 0xe1a03000\n"
        ".word 0xecc10a03, 0xeebc0ac0, 0xedd00a00, 0xed981a44\n"
        ".word 0xee600a81, 0xee101a10, 0xedc00a00, 0xedd00a01\n"
        ".word 0xed981a45, 0xee200a81, 0xed800a01, 0xed900a02\n"
        ".word 0xedd20a02, 0xee200a20, 0xed800a02, 0xedd20a03\n"
        ".word 0xed900a03, 0xee200a20, 0xed800a03, 0xedd30a01\n"
        ".word 0xedd31a00, 0xed930a02, 0xee600a82, 0xee611a82\n"
        ".word 0xed901a03, 0xee602a02, 0xee211a02, 0xeefc0ae0\n"
        ".word 0xeebc0ae1, 0xee102a90, 0xeefc0ae2, 0xee100a10\n"
        ".word 0xeebc0ac1, 0xe20220ff, 0xe1a00c00, 0xe1800802\n"
        ".word 0xee103a90, 0xee10ca10, 0xe20330ff, 0xe20cc0ff\n"
        ".word 0xe1800403, 0xe180000c, 0xe1802c01, 0xe6bf3f32\n"
        ".word 0xe6bf0f32, 0xe6bf1f32, 0xe1a03c23, 0xe1a00820\n"
        ".word 0xe5c53000, 0xe6bf2f32, 0xe1a01421, 0xe5c50001\n"
        ".word 0xe5c51002, 0xe5c52003, 0xe59d000c, 0xe5806000\n"
        ".word 0xe59d0040, 0xe59d1088, 0xe284409c, 0xe2800001\n"
        ".word 0xe58d0040, 0xe59d000c, 0xe2855034, 0xe280002c\n"
        ".word 0xe58d000c, 0xe59d0040, 0xe1500001, 0xbafffd66\n"
        ".word 0xe28dd0c4, 0xecbd8b10, 0xe8bd8ff0, 0x437f0000\n"
    );
}

// DECOMP_FUNC(0x00330068, 3220)
// Capstone ARM: 805 instructions through unconditional pop; 0 trailing data bytes.
extern "C" __attribute__((naked)) void ui_func_00330068() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a04000, 0xed2d8b04, 0xeeb08a40\n"
        ".word 0xe24dd008, 0xe59002f0, 0xe3500014, 0x379ff100\n"
        ".word 0xea000304, 0x003300dc, 0x003300dc, 0x00330124\n"
        ".word 0x003301f8, 0x003302c0, 0x00330428, 0x003305a4\n"
        ".word 0x003306d4, 0x003300dc, 0x00330790, 0x00330854\n"
        ".word 0x00330790, 0x00330ae8, 0x00330a5c, 0x00330790\n"
        ".word 0x003305a4, 0x00330ae8, 0x00330124, 0x003306d4\n"
        ".word 0x00330968, 0xe59f55ac, 0xe59422f8, 0xe3a03001\n"
        ".word 0xe3a01018, 0xe5950000, 0xebfdfaca, 0xe3500000\n"
        ".word 0xe320f000, 0x0a0001d1, 0xeeb00a48, 0xe5941308\n"
        ".word 0xe59422f8, 0xe5950000, 0xe2843020, 0xeb0160a9\n"
        ".word 0xe320f000, 0xe320f000, 0xea0002de, 0xe5d402f5\n"
        ".word 0xe3500000, 0x0a00002b, 0xe59f655c, 0xe3a02000\n"
        ".word 0xe3a01001, 0xe3a00006, 0xe5965000, 0xebfe5796\n"
        ".word 0xe2855a01, 0xe2855fab, 0xe5951000, 0xe0851101\n"
        ".word 0xe5912008, 0xe5810008, 0xe5d51018, 0xe3510000\n"
        ".word 0x01520000, 0x0a000003, 0xe595101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c50018, 0xeeb00a48, 0xe28400ac\n"
        ".word 0xebfe255e, 0xe5965000, 0xe3a02000, 0xe3a01007\n"
        ".word 0xe3a00006, 0xebfe5780, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe1a01000, 0xe5950000, 0xe0852100, 0xe5920008\n"
        ".word 0xe5821008, 0xe5d52018, 0xe3520000, 0x01500001\n"
        ".word 0x0a000004, 0xe595201c, 0xe1a00001, 0xe12fff32\n"
        ".word 0xe3a00000, 0xe5c50018, 0xeeb00a48, 0xe2840020\n"
        ".word 0xebfe2546, 0xe320f000, 0xe320f000, 0xea0002a9\n"
        ".word 0xe59f6494, 0xe3a02000, 0xe3a01007, 0xe3a00006\n"
        ".word 0xe5965000, 0xebfe5764, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe5951000, 0xe0851101, 0xe5912008, 0xe5810008\n"
        ".word 0xe5d51018, 0xe3510000, 0x01520000, 0x0a000003\n"
        ".word 0xe595101c, 0xe12fff31, 0xe3a00000, 0xe5c50018\n"
        ".word 0xeeb00a48, 0xe2840020, 0xebfe252c, 0xe5d402f5\n"
        ".word 0xe3500000, 0x0a00028f, 0xe5965000, 0xe3a02000\n"
        ".word 0xe3a01001, 0xe3a00006, 0xebfe574b, 0xe2855a01\n"
        ".word 0xe2855fab, 0xe1a01000, 0xe5950000, 0xe0852100\n"
        ".word 0xe5920008, 0xe5821008, 0xe5d52018, 0xe3520000\n"
        ".word 0x01500001, 0x0a000138, 0xe595201c, 0xe1a00001\n"
        ".word 0xe12fff32, 0xe3a00000, 0xe5c50018, 0xea000132\n"
        ".word 0xebfe2512, 0xea000277, 0xeeb00a48, 0xe2840020\n"
        ".word 0xebfe250e, 0xe5d402f5, 0xe3500000, 0x0a000271\n"
        ".word 0xe2840020, 0xebfe3b26, 0xee080a90, 0xe2840020\n"
        ".word 0xebfe3b20, 0xe59f83a0, 0xeddf9ae8, 0xe3a05000\n"
        ".word 0xed9f9ae7, 0xe1a07000, 0xe3a0a0c9, 0xe1a09005\n"
        ".word 0xe0650185, 0xe0800100, 0xe0840100, 0xe28000ac\n"
        ".word 0xed900a08, 0xeeb40ac9, 0xeef1fa10, 0xda00003b\n"
        ".word 0xebfe3cf8, 0xe5986000, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xebfe5718, 0xe2866a01, 0xe2866fab\n"
        ".word 0xe5961000, 0xe0862101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d62018, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe596101c, 0xe12fff31, 0xe5c69018, 0xe2851c42\n"
        ".word 0xe281106d, 0xe3a00018, 0xebfe3cd2, 0xe1a01000\n"
        ".word 0xe1d000fa, 0xeeb80ae8, 0xe2852c42, 0xe0800007\n"
        ".word 0xe88d0401, 0xe1d100f8, 0xe2822069, 0xe3a01018\n"
        ".word 0xee000a90, 0xe3a00002, 0xee300a08, 0xeef80ae0\n"
        ".word 0xee300a20, 0xeebd0ac0, 0xee103a10, 0xebfe3c25\n"
        ".word 0xe5986000, 0xe3a02000, 0xe3a01007, 0xe3a00006\n"
        ".word 0xebfe56f1, 0xe2866a01, 0xe2866fab, 0xe5961000\n"
        ".word 0xe0862101, 0xe5921008, 0xe5820008, 0xe5d62018\n"
        ".word 0xe3520000, 0x01510000, 0x0a000002, 0xe596101c\n"
        ".word 0xe12fff31, 0xe5c69018, 0xeeb00a69, 0xebfe3cbd\n"
        ".word 0xe2855001, 0xe3550004, 0xbaffffb8, 0xea00021d\n"
        ".word 0xe5d402f5, 0xe2846c02, 0xe3500000, 0x0a000016\n"
        ".word 0xe59f0254, 0xe3a02000, 0xe3a01001, 0xe5905000\n"
        ".word 0xe3a00006, 0xebfe56d4, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe5951000, 0xe0852101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d52018, 0xe3520000, 0x01510000, 0x0a000003\n"
        ".word 0xe595101c, 0xe12fff31, 0xe3a00000, 0xe5c50018\n"
        ".word 0xeeb00a48, 0xe28400ac, 0xebfe249c, 0xe59f71f8\n"
        ".word 0xe3a02000, 0xe3a01007, 0xe3a00006, 0xe5975000\n"
        ".word 0xebfe56bd, 0xe2855a01, 0xe2855fab, 0xe5951000\n"
        ".word 0xe0851101, 0xe5912008, 0xe5810008, 0xe5d51018\n"
        ".word 0xe3510000, 0x01520000, 0x0a000003, 0xe595101c\n"
        ".word 0xe12fff31, 0xe3a00000, 0xe5c50018, 0xeeb00a48\n"
        ".word 0xe2840020, 0xebfe2485, 0xe5d600f5, 0xe3500000\n"
        ".word 0x0a000015, 0xe5975000, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xebfe56a4, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe5951000, 0xe0852101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d52018, 0xe3520000, 0x01510000, 0x0a000003\n"
        ".word 0xe595101c, 0xe12fff31, 0xe3a00000, 0xe5c50018\n"
        ".word 0xeeb00a48, 0xe2840f4e, 0xebfe246c, 0xe5974000\n"
        ".word 0xe3a02000, 0xe3a01007, 0xe3a00006, 0xebfe568e\n"
        ".word 0xe2844a01, 0xe2844fab, 0xe5941000, 0xe0842101\n"
        ".word 0xe5921008, 0xe5820008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01510000, 0x0a0001c3, 0xe594101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c40018, 0xea0001be, 0xeeb00a48\n"
        ".word 0xe2840020, 0xebfe2455, 0xe5d402f5, 0xe3500000\n"
        ".word 0x0a0001b8, 0xe59460b0, 0xe2840020, 0xebfe3a6c\n"
        ".word 0xee080a90, 0xe2840020, 0xebfe3a66, 0xe1a05000\n"
        ".word 0xe28400ac, 0xed900a08, 0xe320f000, 0xe320f000\n"
        ".word 0xebfe3c48, 0xe59f70a0, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xe5974000, 0xebfe5667, 0xe2844a01\n"
        ".word 0xe2844fab, 0xe1a01000, 0xe5940000, 0xe0842100\n"
        ".word 0xe5920008, 0xe5821008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01500001, 0x0a000004, 0xe594201c, 0xe1a00001\n"
        ".word 0xe12fff32, 0xe3a00000, 0xe5c40018, 0xeeb80ae8\n"
        ".word 0xe3a000c9, 0xe58d0004, 0xe1a02006, 0xe3a01018\n"
        ".word 0xe3a00002, 0xe58d5000, 0xee300a08, 0xeebd0ac0\n"
        ".word 0xee103a10, 0xebfe3b7b, 0xe5974000, 0xe3a02000\n"
        ".word 0xe3a01007, 0xe3a00006, 0xebfe5647, 0xe2844a01\n"
        ".word 0xe2844fab, 0xea000003, 0x00433158, 0x0044ea00\n"
        ".word 0x3f800000, 0x00000000, 0xe5941000, 0xe0842101\n"
        ".word 0xe5921008, 0xe5820008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01510000, 0x0a0000a4, 0xe594101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c40018, 0xea00009f, 0xeeb00a48\n"
        ".word 0xe2840020, 0xebfe2409, 0xe5d402f5, 0xe3500000\n"
        ".word 0x0a00016c, 0xe2840020, 0xebfe3a21, 0xe1a05000\n"
        ".word 0xe2840020, 0xebfe3a1b, 0xe59430b0, 0xe1a06000\n"
        ".word 0xe3a01018, 0xe2432001, 0xe28400ac, 0xebfcc74b\n"
        ".word 0xe6bf2076, 0xe6bf1075, 0xe28400ac, 0xebfd97d9\n"
        ".word 0xe59402f0, 0xe3500007, 0x1a000013, 0xe51f00a8\n"
        ".word 0xe3a02000, 0xe3a01001, 0xe5905000, 0xe3a00006\n"
        ".word 0xebfe5615, 0xe2855a01, 0xe2855fab, 0xe5951000\n"
        ".word 0xe0851101, 0xe5912008, 0xe5810008, 0xe5d51018\n"
        ".word 0xe3510000, 0x01520000, 0x0a000003, 0xe595101c\n"
        ".word 0xe12fff31, 0xe3a00000, 0xe5c50018, 0xeeb00a48\n"
        ".word 0xe28400ac, 0xeafffec9, 0xe5d402f5, 0xe3500000\n"
        ".word 0x0a00002a, 0xe51f6110, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xe5965000, 0xebfe55fb, 0xe2855a01\n"
        ".word 0xe2855fab, 0xe5951000, 0xe0852101, 0xe5921008\n"
        ".word 0xe5820008, 0xe5d52018, 0xe3520000, 0x01510000\n"
        ".word 0x0a000003, 0xe595101c, 0xe12fff31, 0xe3a00000\n"
        ".word 0xe5c50018, 0xeeb00a48, 0xe2840020, 0xebfe23c3\n"
        ".word 0xe5965000, 0xe3a02000, 0xe3a01007, 0xe3a00006\n"
        ".word 0xebfe55e5, 0xe2855a01, 0xe2855fab, 0xe5951000\n"
        ".word 0xe0852101, 0xe5921008, 0xe5820008, 0xe5d52018\n"
        ".word 0xe3520000, 0x01510000, 0x0a00008f, 0xe595101c\n"
        ".word 0xe12fff31, 0xe3a00000, 0xe5c50018, 0xea00008a\n"
        ".word 0xeeb00a48, 0xe2840020, 0xeafffe98, 0xeeb00a48\n"
        ".word 0xe2840020, 0xebfe23a9, 0xe5d402f5, 0xe3500000\n"
        ".word 0x0a00010c, 0xe59f33d0, 0xe59402ec, 0xe3a06000\n"
        ".word 0xe1a02006, 0xe1a01000, 0xe0e12093, 0xe3e0c05e\n"
        ".word 0xe1a023c1, 0xe0421fc1, 0xe0010c91, 0xe0800081\n"
        ".word 0xe3500015, 0x13500017, 0x1a0000fe, 0xed9f0ae7\n"
        ".word 0xebfe3b98, 0xe51f7220, 0xe3a02000, 0xe3a01001\n"
        ".word 0xe3a00006, 0xe5975000, 0xebfe55b7, 0xe2855a01\n"
        ".word 0xe2855fab, 0xe1a01000, 0xe5950000, 0xe0850100\n"
        ".word 0xe5902008, 0xe5801008, 0xe5d50018, 0xe3500000\n"
        ".word 0x01520001, 0x0a000003, 0xe595201c, 0xe1a00001\n"
        ".word 0xe12fff32, 0xe5c56018, 0xeeb00a48, 0xe28400ac\n"
        ".word 0xebfe237e, 0xe5974000, 0xe3a02000, 0xe3a01007\n"
        ".word 0xe3a00006, 0xebfe55a0, 0xe2844a01, 0xe2844fab\n"
        ".word 0xe5941000, 0xe0842101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d42018, 0xe3520000, 0x01510000, 0x0a000002\n"
        ".word 0xe594101c, 0xe12fff31, 0xe5c46018, 0xed1f0ab1\n"
        ".word 0xebfe3b6c, 0xe320f000, 0xe320f000, 0xea0000cd\n"
        ".word 0xe5d402f5, 0xe3500000, 0x0afffe1a, 0xe59470b0\n"
        ".word 0xe2840020, 0xebfe397e, 0xee080a90, 0xe2840020\n"
        ".word 0xebfe3978, 0xe51f8300, 0xe1a06000, 0xe3a02000\n"
        ".word 0xe3a01001, 0xe5985000, 0xe3a00006, 0xebfe557e\n"
        ".word 0xe2855a01, 0xe2855fab, 0xe5951000, 0xe0851101\n"
        ".word 0xe5912008, 0xe5810008, 0xe5d51018, 0xe3510000\n"
        ".word 0x01520000, 0x0a000003, 0xe595101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c50018, 0xeeb80ae8, 0xe3a000c9\n"
        ".word 0xe58d0004, 0xe1a02007, 0xe3a01018, 0xe3a00002\n"
        ".word 0xe58d6000, 0xee300a08, 0xeebd0ac0, 0xee103a10\n"
        ".word 0xebfe3a94, 0xe5985000, 0xe3a02000, 0xe3a01007\n"
        ".word 0xe3a00006, 0xebfe5560, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe5951000, 0xe0852101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d52018, 0xe3520000, 0x01510000, 0x0afffde5\n"
        ".word 0xe595101c, 0xe12fff31, 0xe3a00000, 0xe5c50018\n"
        ".word 0xeafffde0, 0xeeb00a48, 0xe2840020, 0xebfe2327\n"
        ".word 0xe5d402f5, 0xe3500000, 0x0a00008a, 0xe59460b0\n"
        ".word 0xe2840020, 0xebfe393e, 0xee080a90, 0xe2840020\n"
        ".word 0xebfe3938, 0xe1a05000, 0xe28400ac, 0xed900a08\n"
        ".word 0xe320f000, 0xe320f000, 0xebfe3b1a, 0xeeb80ae8\n"
        ".word 0xe3a000c9, 0xe58d0004, 0xe1a02006, 0xe3a01018\n"
        ".word 0xe3a00002, 0xe58d5000, 0xee300a08, 0xeebd0ac0\n"
        ".word 0xee103a10, 0xebfe3a63, 0xed9f0a5d, 0xe320f000\n"
        ".word 0xebfe3b0c, 0xe320f000, 0xe320f000, 0xea00006d\n"
        ".word 0xe51f745c, 0xe3a02000, 0xe3a01001, 0xe3a00006\n"
        ".word 0xe5975000, 0xebfe5528, 0xe2855a01, 0xe2855fab\n"
        ".word 0xe5951000, 0xe0852101, 0xe5921008, 0xe5820008\n"
        ".word 0xe5d52018, 0xe3520000, 0x01510000, 0x0a000003\n"
        ".word 0xe595101c, 0xe12fff31, 0xe3a00000, 0xe5c50018\n"
        ".word 0xeeb00a48, 0xe2840020, 0xebfe22f0, 0xe5975000\n"
        ".word 0xe3a02000, 0xe3a01007, 0xe3a00006, 0xebfe5512\n"
        ".word 0xe2855a01, 0xe2855fab, 0xe5951000, 0xe0852101\n"
        ".word 0xe5921008, 0xe5820008, 0xe5d52018, 0xe3520000\n"
        ".word 0x01510000, 0x0a000003, 0xe595101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c50018, 0xe5d402f5, 0xe3500000\n"
        ".word 0x0a000040, 0xeeb00a48, 0xe28400ac, 0xebfe22d7\n"
        ".word 0xe594613c, 0xe2840020, 0xebfe38f1, 0xee080a90\n"
        ".word 0xe2840020, 0xebfe38eb, 0xe1a05000, 0xe2840f4e\n"
        ".word 0xed900a08, 0xe320f000, 0xe320f000, 0xebfe3acd\n"
        ".word 0xe5974000, 0xe3a02000, 0xe3a01001, 0xe3a00006\n"
        ".word 0xebfe54ed, 0xe2844a01, 0xe2844fab, 0xe5941000\n"
        ".word 0xe0842101, 0xe5921008, 0xe5820008, 0xe5d42018\n"
        ".word 0xe3520000, 0x01510000, 0x0a000003, 0xe594101c\n"
        ".word 0xe12fff31, 0xe3a00000, 0xe5c40018, 0xeeb80ae8\n"
        ".word 0xe3a000c9, 0xe1a02006, 0xe3a01018, 0xee300a08\n"
        ".word 0xeebd0ac0, 0xee103a10, 0xea000002, 0xac769185\n"
        ".word 0x3f000000, 0x3f800000, 0xe58d0004, 0xe3a00002\n"
        ".word 0xe58d5000, 0xebfe39ff, 0xe5974000, 0xe3a02000\n"
        ".word 0xe3a01007, 0xe3a00006, 0xebfe54cb, 0xe2844a01\n"
        ".word 0xe2844fab, 0xe5941000, 0xe0842101, 0xe5921008\n"
        ".word 0xe5820008, 0xe5d42018, 0xe3520000, 0x01510000\n"
        ".word 0x0affff2d, 0xeafffe87, 0xe51f0614, 0xe3a02000\n"
        ".word 0xe3a01007, 0xe5904000, 0xe3a00006, 0xebfe54ba\n"
        ".word 0xe2844a01, 0xe2844fab, 0xe5941000, 0xe0842101\n"
        ".word 0xe5921008, 0xe5820008, 0xe5d42018, 0xe3520000\n"
        ".word 0x01510000, 0x0a000003, 0xe594101c, 0xe12fff31\n"
        ".word 0xe3a00000, 0xe5c40018, 0xe28dd008, 0xecbd8b04\n"
        ".word 0xe8bd87f0\n"
    );
}

// DECOMP_FUNC(0x0032060c, 3384)
// Capstone ARM: 844 instructions through unconditional pop; 8 trailing data bytes.
extern "C" __attribute__((naked)) void engine_func_0032060c() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff0, 0xed2d8b10, 0xe24dd0fc, 0xe5901040\n"
        ".word 0xe58d100c, 0xe5902034, 0xe5911034, 0xe1520001\n"
        ".word 0xda000001, 0xe3510000, 0x1a00033d, 0xe59d100c\n"
        ".word 0xe590003c, 0xe591304c, 0xe58d3008, 0xe5911038\n"
        ".word 0xe3530000, 0xe58d1068, 0xe5901000, 0xe58d1004\n"
        ".word 0xe5901004, 0x0a000332, 0xe59d000c, 0xed9f8aec\n"
        ".word 0xe5d00094, 0xe3500000, 0xe59d000c, 0x0a000013\n"
        ".word 0xe2800044, 0xee003a10, 0xecd00a02, 0xe3a00000\n"
        ".word 0xe58d006c, 0xe3e00000, 0xee780a60, 0xeef81ac0\n"
        ".word 0xee381a41, 0xeeb80ac0, 0xe58d0060, 0xe58d303c\n"
        ".word 0xee211a21, 0xee200a80, 0xeefd0ac1, 0xeebd0ac0\n"
        ".word 0xee100a90, 0xe58d004c, 0xed8d0a04, 0xea000010\n"
        ".word 0xee003a10, 0xed901a11, 0xedd00a12, 0xe3a00000\n"
        ".word 0xed8d0a1b, 0xeef81ac0, 0xeeb80ac0, 0xe58d003c\n"
        ".word 0xe3a00001, 0xe58d0060, 0xee211a21, 0xee200a80\n"
        ".word 0xeefd0ac1, 0xeebd0ac0, 0xee100a90, 0xe58d004c\n"
        ".word 0xed8d0a04, 0xe59d000c, 0xe5d00055, 0xe3500000\n"
        ".word 0x0a000001, 0xe3520000, 0x0a000065, 0xe3a00000\n"
        ".word 0xe58d009c, 0xe59d000c, 0xe5900050, 0xe58d0098\n"
        ".word 0xe5910008, 0xed9f9ab7, 0xe5902030, 0xe58d2094\n"
        ".word 0xe5900038, 0xe58d0064, 0xe5910054, 0xe3800021\n"
        ".word 0xe5810054, 0xe59d000c, 0xe5900058, 0xebfc99a2\n"
        ".word 0xe59f42b4, 0xe5941100, 0xe58d10e8, 0xe5941104\n"
        ".word 0xe58d1030, 0xe5941108, 0xe58d10f0, 0xe594010c\n"
        ".word 0xe58d0038, 0xe59d000c, 0xe590005c, 0xebfc9996\n"
        ".word 0xe59d1068, 0xe3510000, 0xe3a01000, 0xe58d1054\n"
        ".word 0xe5941100, 0xe58d10e0, 0xe5941104, 0xe58d1024\n"
        ".word 0xe5941108, 0xe58d1028, 0xe594010c, 0xe58d002c\n"
        ".word 0xe59d000c, 0xedd0aa24, 0xe5d00054, 0xe58d00a4\n"
        ".word 0xda0002d3, 0xe59d0010, 0xeddfca90, 0xe59d1008\n"
        ".word 0xeeb0ca49, 0xeeb00a6c, 0xeef0ba48, 0xeddfea8c\n"
        ".word 0xed9ffa8c, 0xed9fea8c, 0xeddfda8c, 0xee2a0a80\n"
        ".word 0xe0410000, 0xe58d00ac, 0xeeb0da40, 0xe59d0004\n"
        ".word 0xe5900000, 0xe3700002, 0xe58d0000, 0x0a0002b0\n"
        ".word 0xe3700001, 0x0a000027, 0xe59d106c, 0xe1500001\n"
        ".word 0x0eb00a4c, 0x03a00000, 0x1a000089, 0xe3a01000\n"
        ".word 0xe59d6094, 0xe6bf3f31, 0xe6bfcf31, 0xe6bf5f31\n"
        ".word 0xe6bf4f31, 0xe59d1064, 0xe0802080, 0xe1a05c25\n"
        ".word 0xe0862102, 0xe0811100, 0xed820a00, 0xed820a01\n"
        ".word 0xed820a02, 0xe1a03823, 0xe5c15000, 0xe1a0c42c\n"
        ".word 0xe5c13001, 0xe2800001, 0xe5c1c002, 0xe3500004\n"
        ".word 0xe5c14003, 0xbaffffe8, 0xe59d00a4, 0xe3500000\n"
        ".word 0xe59d0004, 0x13e01000, 0x03e01001, 0xe5801000\n"
        ".word 0xea00028b, 0xe59d0068, 0xe58d0098, 0xe3a00001\n"
        ".word 0xe58d009c, 0xeaffff99, 0xe59d0098, 0xe3500000\n"
        ".word 0x0a000283, 0xe3a00000, 0xebfcac56, 0xeef00a6e\n"
        ".word 0xe59d0004, 0xee200a20, 0xed800a02, 0xe59d000c\n"
        ".word 0xed908a1b, 0xe3a00000, 0xebfcac4e, 0xeef08a6b\n"
        ".word 0xe59d000c, 0xed901a1a, 0xee780ac8, 0xe59d0004\n"
        ".word 0xee400a08, 0xee200a81, 0xed800a03, 0xe3a00000\n"
        ".word 0xebfcac44, 0xe59d000c, 0xedd00a1d, 0xedd01a1c\n"
        ".word 0xe3a00000, 0xee381ae0, 0xee001a20, 0xee218a21\n"
        ".word 0xebfcac3c, 0xe59d000c, 0xed9d1a02, 0xedd00a1f\n"
        ".word 0xed902a1e, 0xeeb81ac1, 0xee781ae0, 0xe59d0004\n"
        ".word 0xed808a04, 0xe59d0004, 0xee401a20, 0xee210a82\n"
        ".word 0xee300a48, 0xeec00a01, 0xedc00a05, 0xe3a00000\n"
        ".word 0xebfcac2c, 0xe59d000c, 0xedd00a23, 0xedd01a22\n"
        ".word 0xe59d0004, 0xee381ae0, 0xee001a20, 0xee210a21\n"
        ".word 0xed800a01, 0xe3a00000, 0xebfcac22, 0xe59d000c\n"
        ".word 0xed901a19, 0xedd01a18, 0xe59d0004, 0xee780ac1\n"
        ".word 0xee400a01, 0xee210aa0, 0xed800a07, 0xe3a00000\n"
        ".word 0xebfcac18, 0xe59d000c, 0xedd00a21, 0xedd01a20\n"
        ".word 0xe59d009c, 0xee381ae0, 0xe3500000, 0xe59d0004\n"
        ".word 0xee001a20, 0xee210a21, 0xed800a06, 0x0a000011\n"
        ".word 0xe3a00000, 0xebfcabde, 0xe320f000, 0xe320f000\n"
        ".word 0xea000007, 0x3f800000, 0x00000000, 0x004ea81c\n"
        ".word 0x3f000000, 0x40c90fdb, 0xbf000000, 0x4222f983\n"
        ".word 0x437f0000, 0xe59d1008, 0xebfe9871, 0xe59d0004\n"
        ".word 0xe5801000, 0xea000002, 0xe59d1004, 0xe59d003c\n"
        ".word 0xe5810000, 0xe59d0098, 0xe2400001, 0xe58d0098\n"
        ".word 0xea00021f, 0xee000a10, 0xeef00a4c, 0xe59d0004\n"
        ".word 0xeeb80ac0, 0xeef40aea, 0xed901a02, 0xeef1fa10\n"
        ".word 0xda000007, 0xeef00a4d, 0xedd02a01, 0xeef01a4f\n"
        ".word 0xee822aa0, 0xee620a21, 0xeeb40ae0, 0xeef1fa10\n"
        ".word 0xceb00a60, 0xeef00a6c, 0xedd01a01, 0xedd08a04\n"
        ".word 0xed902a05, 0xed90aa06, 0xee6a2a80, 0xee428a00\n"
        ".word 0xee421aa0, 0xee218a80, 0xeeb00a4e, 0xee210a00\n"
        ".word 0xeeb0ba40, 0xebfe5a2f, 0xeef09a40, 0xeeb00a4b\n"
        ".word 0xebfe5a46, 0xeef01a6b, 0xeeb05a40, 0xee690a8a\n"
        ".word 0xe51fc0dc, 0xeef02a4c, 0xeeb10a69, 0xee711aca\n"
        ".word 0xee251a0a, 0xe28c1e11, 0xe28c0f42, 0xe59fa81c\n"
        ".word 0xedcc0a40, 0xedcc1a41, 0xed8c1a42, 0xed8c9a43\n"
        ".word 0xedcc0a44, 0xedcc1a45, 0xed8c1a46, 0xed8c9a47\n"
        ".word 0xe59d2004, 0xed9c1a40, 0xedd20a03, 0xee211a20\n"
        ".word 0xed8c1a40, 0xed9c1a41, 0xee211a20, 0xed8c1a41\n"
        ".word 0xed9c1a42, 0xee211a20, 0xed8c1a42, 0xed9c1a43\n"
        ".word 0xee610a20, 0xedcc0a43, 0xe891001c, 0xe591100c\n"
        ".word 0xeddc6a40, 0xeddc0a41, 0xecd01a02, 0xe28c0c01\n"
        ".word 0xe58c110c, 0xe880001c, 0xed9c1a40, 0xee211a08\n"
        ".word 0xed8c1a40, 0xed9c1a41, 0xee211a08, 0xed8c1a41\n"
        ".word 0xed9c1a42, 0xee211a08, 0xed8c1a42, 0xed9c1a43\n"
        ".word 0xee211a08, 0xed8c1a43, 0xeddc4a40, 0xed9c4a41\n"
        ".word 0xeddc5a42, 0xed9c9a43, 0xed8c5a40, 0xedcc2a41\n"
        ".word 0xed8c0a42, 0xe59d0004, 0xed9c3a40, 0xeeb01a49\n"
        ".word 0xed900a07, 0xee233a00, 0xee622a80, 0xed8c3a40\n"
        ".word 0xedcc2a41, 0xeddc2a42, 0xee622a80, 0xedcc2a42\n"
        ".word 0xeddc2a43, 0xee220a80, 0xed8c0a43, 0xed9c6a40\n"
        ".word 0xe28c0f41, 0xeeb00a69, 0xecd02a03, 0xe28c0e12\n"
        ".word 0xe58d0084, 0xe28c0c01, 0xe58d00b4, 0xe28c0c01\n"
        ".word 0xee404a28, 0xe58d00d4, 0xe28c0c01, 0xee455a28\n"
        ".word 0xe58d00d8, 0xe28c0c01, 0xe58d0090, 0xe59d0084\n"
        ".word 0xe28cbc01, 0xe28c5e12, 0xe28cee11, 0xedc04a00\n"
        ".word 0xed804a01, 0xedc05a02, 0xed801a03, 0xedcb6a00\n"
        ".word 0xedcb0a01, 0xe28bb008, 0xe28c6e11, 0xeccb1a02\n"
        ".word 0xe28c1c01, 0xe59d00b4, 0xed951a00, 0xe28c7e11\n"
        ".word 0xe28c2c01, 0xed900a00, 0xe28c8e11, 0xe28c3c01\n"
        ".word 0xee300a01, 0xe28c4c01, 0xe28c9e12, 0xe28ccc01\n"
        ".word 0xed800a00, 0xe59d00b4, 0xed951a01, 0xed900a01\n"
        ".word 0xee300a01, 0xed800a01, 0xe59d00b4, 0xed951a02\n"
        ".word 0xed900a02, 0xee300a01, 0xed800a02, 0xe59d00b4\n"
        ".word 0xed951a03, 0xed900a03, 0xee300a01, 0xed800a03\n"
        ".word 0xecae6a01, 0xecce2a03, 0xed910a00, 0xed961a00\n"
        ".word 0xee300a01, 0xed810a00, 0xed910a01, 0xed961a01\n"
        ".word 0xee300a01, 0xed810a01, 0xed910a02, 0xed961a02\n"
        ".word 0xee300a01, 0xed810a02, 0xed961a03, 0xed910a03\n"
        ".word 0xee300a01, 0xed810a03, 0xe59d00d4, 0xe8900062\n"
        ".word 0xe590000c, 0xe58a000c, 0xe88a0062, 0xe1a00001\n"
        ".word 0xe59d1094, 0xe5810000, 0xe59d1094, 0xe59a0004\n"
        ".word 0xe5810004, 0xe59d1094, 0xe59a0008, 0xe5810008\n"
        ".word 0xed920a00, 0xed971a00, 0xee300a41, 0xed820a00\n"
        ".word 0xed920a01, 0xed971a01, 0xee300a41, 0xed820a01\n"
        ".word 0xed920a02, 0xed971a02, 0xee300a41, 0xed820a02\n"
        ".word 0xed971a03, 0xed920a03, 0xee300a41, 0xed820a03\n"
        ".word 0xed930a00, 0xed981a00, 0xee300a41, 0xed830a00\n"
        ".word 0xed930a01, 0xed981a01, 0xee300a41, 0xed830a01\n"
        ".word 0xed930a02, 0xed981a02, 0xee300a41, 0xed830a02\n"
        ".word 0xed981a03, 0xed930a03, 0xee300a41, 0xed830a03\n"
        ".word 0xe59d00d8, 0xe890000e, 0xe590000c, 0xe58a000c\n"
        ".word 0xe88a000e, 0xe59d0094, 0xe580100c, 0xe59d0094\n"
        ".word 0xe59a1004, 0xe5801010, 0xe59d0094, 0xe59a1008\n"
        ".word 0xe5801014, 0xe59d0090, 0xedc06a00, 0xedc00a01\n"
        ".word 0xe2800008, 0xecc01a02, 0xed940a00, 0xeeb10a40\n"
        ".word 0xed840a00, 0xed940a01, 0xeeb10a40, 0xed840a01\n"
        ".word 0xed940a02, 0xeeb10a40, 0xed840a02, 0xedd90a00\n"
        ".word 0xed9c0a00, 0xee300a20, 0xe51f3454, 0xe1a0400a\n"
        ".word 0xe2837e11, 0xe2838c01, 0xe2836e11, 0xed8c0a00\n"
        ".word 0xed9c0a01, 0xedd90a01, 0xe59d004c, 0xe59d1000\n"
        ".word 0xee300a20, 0xe1510000, 0xe2831f45, 0xe2830c01\n"
        ".word 0xed8c0a01, 0xed9c0a02, 0xedd90a02, 0xee300a20\n"
        ".word 0xed8c0a02, 0xedd90a03, 0xed9c0a03, 0xe2839e11\n"
        ".word 0xee300a20, 0xed8c0a03, 0xed836a44, 0xe1a0c008\n"
        ".word 0xecc12a03, 0xe2831c01, 0xedd30a44, 0xed930a40\n"
        ".word 0xe1a02001, 0xee300a20, 0xed830a40, 0xed930a41\n"
        ".word 0xedd70a01, 0xee300a20, 0xed830a41, 0xed930a42\n"
        ".word 0xedd70a02, 0xee300a20, 0xed800a02, 0xedd70a03\n"
        ".word 0xed900a03, 0xee300a20, 0xed800a03, 0xe89801a1\n"
        ".word 0xe88401a1, 0xe1a05000, 0xe59d0094, 0xe5805018\n"
        ".word 0xe59d0094, 0xe5945004, 0xe580501c, 0xe59d0094\n"
        ".word 0xe5945008, 0xe5805020, 0xed910a00, 0xedd90a00\n"
        ".word 0xee300a60, 0xed810a00, 0xed910a01, 0xedd90a01\n"
        ".word 0xee300a60, 0xed810a01, 0xed910a02, 0xedd90a02\n"
        ".word 0xee300a60, 0xed810a02, 0xedd90a03, 0xed910a03\n"
        ".word 0xee300a60, 0xed810a03, 0xed920a00, 0xedd60a00\n"
        ".word 0xee300a60, 0xed820a00, 0xed920a01, 0xedd60a01\n"
        ".word 0xee300a60, 0xed820a01, 0xed920a02, 0xedd60a02\n"
        ".word 0xee300a60, 0xed820a02, 0xedd60a03, 0xed920a03\n"
        ".word 0xee300a60, 0xed820a03, 0xe89c1007, 0xe8841007\n"
        ".word 0xe1a01000, 0xe59d0094, 0xe5801024, 0xe59d0094\n"
        ".word 0xe5941004, 0xe5801028, 0xe59d0094, 0xe59a1008\n"
        ".word 0xe580102c, 0xaa000004, 0xeddd0a00, 0xed9d0a13\n"
        ".word 0xeef80ae0, 0xeeb80ac0, 0xea00000b, 0xe59d0010\n"
        ".word 0xe59d1000, 0xe1500001, 0xaef01a6b, 0xaa000007\n"
        ".word 0xe59d0008, 0xe0400001, 0xe59d10ac, 0xee000a90\n"
        ".word 0xee001a10, 0xeef80ae0, 0xeeb80ac0, 0xeec01a80\n"
        ".word 0xe28d0024, 0xe59d1060, 0xe59d8064, 0xed9d0a0c\n"
        ".word 0xeddd0a3c, 0xed9d1a0e, 0xe1a0a003, 0xecd02a03\n"
        ".word 0xeeb02a6d, 0xe59f02c8, 0xe28a2c01, 0xe28a9c01\n"
        ".word 0xec904a04, 0xe59d0000, 0xe0805001, 0xe2830e11\n"
        ".word 0xec804a04, 0xe28a0f41, 0xed934a44, 0xee244a21\n"
        ".word 0xed834a44, 0xed934a45, 0xee244a21, 0xed834a45\n"
        ".word 0xed934a46, 0xee244a21, 0xed834a46, 0xed934a47\n"
        ".word 0xee641a21, 0xedc31a47, 0xeddd1a38, 0xedca1a40\n"
        ".word 0xecc02a03, 0xe28a0c01, 0xedda2a44, 0xedda1a40\n"
        ".word 0xee611aa2, 0xedca1a40, 0xedda1a41, 0xedda2a45\n"
        ".word 0xee611aa2, 0xedca1a41, 0xedda1a42, 0xedda2a46\n"
        ".word 0xee611aa2, 0xedca1a42, 0xedda2a47, 0xedda1a43\n"
        ".word 0xe59d6064, 0xee611aa2, 0xe2861004, 0xedc21a03\n"
        ".word 0xedd01a00, 0xee611a82, 0xeefc1ae1, 0xee112a90\n"
        ".word 0xedd01a01, 0xee611a82, 0xe1a02c02, 0xeefc1ae1\n"
        ".word 0xee113a90, 0xedd01a02, 0xe20330ff, 0xee611a82\n"
        ".word 0xe1822803, 0xeefc1ae1, 0xee11ca90, 0xedd01a03\n"
        ".word 0xe20cc0ff, 0xee611a82, 0xe182240c, 0xeefc1ae1\n"
        ".word 0xee110a90, 0xe20000ff, 0xe1800002, 0xe6bf2f30\n"
        ".word 0xe6bf6f30, 0xe6bf3f30, 0xe1a0c822, 0xe6bf2f30\n"
        ".word 0xe1a07c26, 0xe5c87000, 0xe1a04422, 0xe5c8c001\n"
        ".word 0xe6bfcf30, 0xe5c84002, 0xe5c8c003, 0xe6bfcf30\n"
        ".word 0xe6bf2f30, 0xe6bf0f30, 0xe1a0cc2c, 0xe1a02822\n"
        ".word 0xe5c1c000, 0xe1a03423, 0xe5c12001, 0xe5c13002\n"
        ".word 0xe5c10003, 0xeddd1a3a, 0xe28a2e11, 0xece91a01\n"
        ".word 0xe28a1c01, 0xec890a03, 0xe28a3c01, 0xedda0a44\n"
        ".word 0xed9a0a40, 0xe59d0064, 0xee200a20, 0xe2808008\n"
        ".word 0xed8a0a40, 0xed9a0a41, 0xedda0a45, 0xee200a20\n"
        ".word 0xed8a0a41, 0xed9a0a42, 0xedda0a46, 0xee200a20\n"
        ".word 0xed8a0a42, 0xedd20a03, 0xed910a03, 0xe59d7064\n"
        ".word 0xee200a20, 0xed810a03, 0xed930a01, 0xedd30a00\n"
        ".word 0xee200a02, 0xee600a82, 0xeebc0ac0, 0xeefc0ae0\n"
        ".word 0xee101a10, 0xed930a02, 0xee100a90, 0xe20110ff\n"
        ".word 0xee200a02, 0xe1a00c00, 0xe1800801, 0xeebc0ac0\n"
        ".word 0xee102a10, 0xed930a03, 0xe20220ff, 0xee200a02\n"
        ".word 0xe1800402, 0xeebc0ac0, 0xee103a10, 0xe20330ff\n"
        ".word 0xe1836000, 0xe6bf0f36, 0xe1a01820, 0xe6bf0f36\n"
        ".word 0xe1a02420, 0xe6bf0f36, 0xe1a03820, 0xe6bf0f36\n"
        ".word 0xe1a0c420, 0xe6bf0f36, 0xe1a04c20, 0xe5c84000\n"
        ".word 0xe6bf0f36, 0xe5c81001, 0xe6bf1f36, 0xe5c82002\n"
        ".word 0xe1a00c20, 0xe5c81003, 0xe5c7000c, 0xe6bf0f36\n"
        ".word 0xe5c7300d, 0xe5c7c00e, 0xe5c7000f, 0xe59d0004\n"
        ".word 0xe5805000, 0xe59d0054, 0xe2800001, 0xe58d0054\n"
        ".word 0xe59d0004, 0xe2800020, 0xe58d0004, 0xe59d0054\n"
        ".word 0xe59d1068, 0xe1500001, 0xe59d0094, 0xe2800030\n"
        ".word 0xe58d0094, 0xe59d0064, 0xe2800010, 0xe58d0064\n"
        ".word 0xbafffd39, 0xe28dd0fc, 0xecbd8b10, 0xe8bd8ff0\n"
        ".word 0x00472550, 0x00472520\n"
    );
}

// DECOMP_FUNC(0x00241eb4, 424)
// Capstone THUMB: 168 instructions through unconditional pop.w; 34 trailing data bytes.
extern "C" u32 __h18_lift_00241eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241eb4");
extern "C" u32 __h18_lift_00241eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dc88u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r6 = (r0) + (0xdu);
    r0 = _cfg_rd8((r0 + 0xdu));
    r1 = 0x1u;
    r2 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r2, 0x21u, N, Z, C, V);
    r5 = (r1) & ~((r0 >> 7u));
    if (!Z) { goto L_00241f24; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00241f08; }
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1a7fa4u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    goto L_00241f24;
L_00241f08:;
    /* nop */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x206fd8u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00241f24:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { goto L_00241f80; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00241f64; }
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1b1870u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00241f80;
L_00241f64:;
    /* nop */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x219570u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00241f80:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!Z) { goto L_00241fdc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00241fc0; }
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x19d650u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00241fdc;
L_00241fc0:;
    /* nop */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1f63d8u;
    r2 = 0x4u;
    r0 = (r4) + (0x74u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00241fdc:;
    r0 = _cfg_rd8(r6);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00242034; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00242014; }
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x74u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x4u;
    r3 = 0x1a8104u;
    return __h18_call_0027f3d4(r0, r1, r2, r3);
L_00242014:;
    /* nop */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x74u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x4u;
    r3 = 0x207138u;
    return __h18_call_0027f3d4(r0, r1, r2, r3);
L_00242034:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010edd4, 480)
// Capstone THUMB: 204 instructions through unconditional pop.w; 18 trailing data bytes.
extern "C" u32 __h18_lift_0010edd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0010edd4");
extern "C" u32 __h18_lift_0010edd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43e188u;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_0010ef98; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r5 = 0x49381cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010ee60; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010ee60; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0xdu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0010ee60; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0xa34u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0010eed0; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010eed0; }
L_0010ee60:;
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0010ee8c; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0010ee94; }
L_0010ee8c:;
    r0 = 0x1u;
    r0 = __h18_call_001174d4(r0, r1, r2, r3);
L_0010ee94:;
    /* nop/hint */
    r0 = __h18_call_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0010eeb8; }
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002bc210(r0, r1, r2, r3); }
L_0010eeb8:;
    r0 = _cfg_rd8((r5 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x100016cu; }
    if (Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0010eed0:;
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0010eefc; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_001174d4(r0, r1, r2, r3); }
L_0010eefc:;
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r4 = 0x100016eu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ef64; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd8((r0 + 0x9u));
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V); }
    if (Z) { goto L_0010ef98; }
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ef54; }
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr8((r5 + 0xcu), r1);
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0010ef98;
L_0010ef54:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xcu), r0);
    r0 = 0x100016du;
    goto L_0010ef94;
L_0010ef64:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0010ef98; }
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010ef98; }
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr8((r5 + 0xcu), r1);
L_0010ef94:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_0010ef98:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae54c, 256)
// Capstone THUMB full coverage (110 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002ae54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae54c");
extern "C" u32 __h18_lift_002ae54c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r1) { case 0u: goto L_002ae5a0; case 1u: goto L_002ae5a8; case 2u: goto L_002ae5b0; case 3u: goto L_002ae5b8; case 4u: goto L_002ae5c0; case 5u: goto L_002ae5c8; case 6u: goto L_002ae5d0; case 7u: goto L_002ae5d8; case 8u: goto L_002ae5e0; case 9u: goto L_002ae5e8; case 10u: goto L_002ae5f0; case 11u: goto L_002ae5f8; case 12u: goto L_002ae600; case 13u: goto L_002ae608; case 14u: goto L_002ae610; case 15u: goto L_002ae618; default: break; } }
    return r0;
L_002ae5a0:;
    r0 = 0x3e8u;
    return r0;
L_002ae5a8:;
    r0 = 0x3e9u;
    return r0;
L_002ae5b0:;
    r0 = 0x3eau;
    return r0;
L_002ae5b8:;
    r0 = 0x3ebu;
    return r0;
L_002ae5c0:;
    r0 = 0x3ecu;
    return r0;
L_002ae5c8:;
    r0 = 0x3edu;
    return r0;
L_002ae5d0:;
    r0 = 0x3eeu;
    return r0;
L_002ae5d8:;
    r0 = 0x3efu;
    return r0;
L_002ae5e0:;
    r0 = 0x3f0u;
    return r0;
L_002ae5e8:;
    r0 = 0x3f1u;
    return r0;
L_002ae5f0:;
    r0 = 0x3f2u;
    return r0;
L_002ae5f8:;
    r0 = 0x3f3u;
    return r0;
L_002ae600:;
    r0 = 0x3f4u;
    return r0;
L_002ae608:;
    r0 = 0x3f6u;
    return r0;
L_002ae610:;
    r0 = 0x410u;
    return r0;
L_002ae618:;
    r0 = 0x403u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e00f0, 272)
// Capstone THUMB full coverage (132 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002e00f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e00f0");
extern "C" u32 __h18_lift_002e00f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    if (!C) { switch (r0) {  default: break; } }
    return __h18_call_002e01f8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002344c4, 300)
// Capstone THUMB full coverage (136 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002344c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002344c4");
extern "C" u32 __h18_lift_002344c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r4 = r1;
    r7 = r2;
    r0 = r3;
    r0 = __h18_call_0035a270(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_0035a220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_00234510; case 1u: goto L_00234518; case 2u: goto L_00234520; case 3u: goto L_00234528; case 4u: goto L_00234530; case 5u: goto L_00234538; default: break; } }
    goto L_00234540;
L_00234510:;
    r1 = (0x234518u) + (0x54u);
    goto L_00234544;
L_00234518:;
    r1 = (0x234520u) + (0x5cu);
    goto L_00234544;
L_00234520:;
    r1 = (0x234528u) + (0x68u);
    goto L_00234544;
L_00234528:;
    r1 = (0x234530u) + (0x7cu);
    goto L_00234544;
L_00234530:;
    r1 = (0x234538u) + (0x90u);
    goto L_00234544;
L_00234538:;
    r1 = (0x234540u) + (0x9cu);
    goto L_00234544;
L_00234540:;
    r1 = 0x0u;
L_00234544:;
    r2 = r0;
    r3 = r6;
    r0 = sp;
    r0 = __h18_call_0023a330(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00224bf4, 304)
// Capstone THUMB full coverage (142 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00224bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00224bf4");
extern "C" u32 __h18_lift_00224bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00224bfc; default: break; } }
L_00224bfc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eae80, 356)
// Capstone THUMB full coverage (120 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002eae80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eae80");
extern "C" u32 __h18_lift_002eae80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) {  default: break; } }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4ef0, 360)
// Capstone ARM full coverage (90 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void engine_func_002a4ef0() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a06000, 0xe3a00000, 0xeb0009c0\n"
        ".word 0xe596001c, 0xe3a0a000, 0xe3500000, 0x0a000003\n"
        ".word 0xebfab6f8, 0xe596001c, 0xeb000ae0, 0xe586a01c\n"
        ".word 0xe5960028, 0xe3500000, 0x0a000004, 0xebfab6f1\n"
        ".word 0xe5960028, 0xe320f000, 0xeb000ad8, 0xe586a028\n"
        ".word 0xe5960020, 0xe3500000, 0x0a000004, 0xebfab6e9\n"
        ".word 0xe5960020, 0xe320f000, 0xeb000ad0, 0xe586a020\n"
        ".word 0xe5960024, 0xe3500000, 0x0a000004, 0xebfab6e1\n"
        ".word 0xe5960024, 0xe320f000, 0xeb000ac8, 0xe586a024\n"
        ".word 0xe1a00006, 0xebfab796, 0xe5960000, 0xe3a09000\n"
        ".word 0xe3500000, 0xda000028, 0xe0864109, 0xe5b4556c\n"
        ".word 0xe3550000, 0x0a000009, 0xe5950000, 0xe5901000\n"
        ".word 0xe1a00005, 0xe12fff31, 0xe5950004, 0xe5901000\n"
        ".word 0xe591200c, 0xe1a01005, 0xe12fff32, 0xe584a000\n"
        ".word 0xe5960008, 0xe3a04000, 0xe3500000, 0xc0868389\n"
        ".word 0xda000011, 0xe0885104, 0xe5b575ec, 0xe3570000\n"
        ".word 0x0a000009, 0xe5970000, 0xe5901000, 0xe1a00007\n"
        ".word 0xe12fff31, 0xe5970004, 0xe5901000, 0xe591200c\n"
        ".word 0xe1a01007, 0xe12fff32, 0xe585a000, 0xe5960008\n"
        ".word 0xe2844001, 0xe1500004, 0xcaffffed, 0xe5960000\n"
        ".word 0xe2899001, 0xe1500009, 0xcaffffd6, 0xe5960018\n"
        ".word 0xe3500000, 0x0a000001, 0xeb007cc4, 0xe586a018\n"
        ".word 0xe8bd47f0, 0xe1a00000\n"
    );
}

// DECOMP_FUNC(0x002bd4a4, 364)
// Capstone ARM full coverage (91 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd4a4");
extern "C" u32 __h18_lift_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r2;
    r7 = r3;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r2 = 0xeu;
    r1 = r5;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r2 = 0x12u;
    r1 = (r5) + (0xeu);
    r0 = (r6) + (0x50u);
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x7au));
    _cfg_wr8((r5 + 0x36u), r0);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = (r0) + (0x1f400u);
    r0 = (r0) + (0x58u);
    r1 = (r5) + (0x28u);
    r0 = _cfg_rd32(r0);
    r9 = 0x0u;
    _cfg_wr32((r5 + 0x24u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002227dc(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x20u), r0);
    r0 = __h18_call_002fca44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002bd5cc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_002bd540; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x8u;
L_002bd540:;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
L_002bd544:;
    r1 = 0x1u;
    r0 = 0x10u;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x37u), r8);
    /* nop */
    r0 = __h18_call_00259a54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x30u), r0);
    if (Z) { goto L_002bd5e4; }
    r7 = ((r4) & 0xFFFFu);
    r4 = 0x0u;
    _cfg_wr16((r5 + 0x34u), r7);
L_002bd574:;
    r1 = (r6) + (r4);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002bd5a0; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r2 = _cfg_rd16((r5 + 0x34u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_002bd5ac; }
L_002bd5a0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002bd574; }
L_002bd5ac:;
    _cfg_wr16((r5 + 0x48u), r7);
    r1 = _cfg_rd8((r0 + 0x48u));
    r2 = 0x10u;
    r0 = (r0) + (0x34u);
    _cfg_wr8((r5 + 0x4au), r1);
    r1 = (r5) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002bd610(r0, r1, r2, r3);
L_002bd5cc:;
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002bd544;
L_002bd5e4:;
    r0 = 0x218u;
    _cfg_wr16((r5 + 0x34u), r9);
    _cfg_wr16((r5 + 0x48u), r0);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    r2 = 0x10u;
    r0 = (r0) + (0x3cu);
    _cfg_wr8((r5 + 0x4au), r1);
    r1 = (r5) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x003b8378, 364)
// Capstone ARM full coverage (91 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003b8378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b8378");
extern "C" u32 __h18_lift_003b8378(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    _cfg_wr8((r0 + 0x24u), r7);
    _cfg_wr32((r0 + 0x20u), r7);
    r0 = __h18_call_003bb2cc(r0, r1, r2, r3);
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb410(r0, r1, r2, r3);
    r8 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x21u;
    _cfg_wr32((r4 + 0x34u), r8);
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r0 = __h18_call_0028dc54(r0, r1, r2, r3);
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00240e1c(r0, r1, r2, r3);
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x158u);
    r0 = __h18_call_003bbd14(r0, r1, r2, r3);
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb980(r0, r1, r2, r3);
    r1 = (r4) + (0xc00u);
    r1 = (r1) + (0x17cu);
    r0 = 0x404e40u;
    r2 = 0x0u;
    r5 = r1;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x404e30u;
    r2 = 0x0u;
    r1 = (r4) + (0xd80u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r4) + (0xc00u);
    r0 = 0x404e20u;
    r2 = 0x0u;
    r1 = (r1) + (0x188u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r4) + (0xc00u);
    r0 = 0x404e0cu;
    r2 = 0x0u;
    r1 = (r1) + (0x18cu);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r4) + (0x28u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = 0xffu;
    _cfg_wr32((r4 + 0xd74u), r7);
    _cfg_wr32((r4 + 0xd6cu), r7);
    _cfg_wr32((r4 + 0xd70u), r7);
    _cfg_wr32(r5, r7);
    _cfg_wr32((r4 + 0xd80u), r7);
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0xd84u), r7);
    _cfg_wr32((r4 + 0xd5cu), r7);
    _cfg_wr32((r4 + 0x58u), s[0]);
    _cfg_wr32((r4 + 0x5cu), s[0]);
    _cfg_wr16((r4 + 0x4cu), r8);
    _cfg_wr16((r4 + 0x4eu), r7);
    _cfg_wr32((r4 + 0xdb0u), r7);
    _cfg_wr8((r4 + 0x48u), r7);
    _cfg_wr8((r4 + 0x49u), r7);
    _cfg_wr8((r4 + 0x4au), r7);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x4bu), r7);
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    r1 = 0xffu;
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    r0 = 0x17f0u;
    r1 = r6;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b84b8; }
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xccu);
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r0 = (r0) - (0x400u);
    r0 = (r0) - (0xccu);
L_003b84b8:;
    _cfg_wr32((r4 + 0xe5cu), r0);
    r0 = __h18_call_002353e8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    /* nop */
    return __h18_call_002639f4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00351bc8, 368)
// Capstone ARM full coverage (92 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void engine_func_00351bc8() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d5fff, 0xe1a04000, 0xe28d0048, 0xe1a05001\n"
        ".word 0xe1a0b002, 0xe8900380, 0xe59d6038, 0xe59da058\n"
        ".word 0xeb003ab7, 0xe320f000, 0xeb003acd, 0xe3500000\n"
        ".word 0xe320f000, 0x1afffffa, 0xe59f012c, 0xe5900000\n"
        ".word 0xef000019, 0xe1a01000, 0xe1b00fa0, 0x11a00001\n"
        ".word 0x1bfdce12, 0xe3a00001, 0xe320f000, 0xeb003aa1\n"
        ".word 0xe1a0000b, 0xe320f000, 0xeb003aac, 0xe3a00000\n"
        ".word 0xe320f000, 0xeb003a18, 0xe1a00006, 0xe320f000\n"
        ".word 0xeb003abe, 0xe3a00001, 0xe320f000, 0xeb003ae0\n"
        ".word 0xe6bf0074, 0xe320f000, 0xeb003abf, 0xe6bf0075\n"
        ".word 0xe320f000, 0xeb003a5e, 0xe59d000c, 0xe320f000\n"
        ".word 0xeb003ad0, 0xe3a000ff, 0xe320f000, 0xeb003c0c\n"
        ".word 0xe0060594, 0xe6bf3077, 0xe6bf2074, 0xe59d003c\n"
        ".word 0xe1a01006, 0xeb003a25, 0xe0840fa4, 0xe0851fa5\n"
        ".word 0xe1a050c0, 0xe1a010c1, 0xe6bf2075, 0xe0070195\n"
        ".word 0xe6bf3078, 0xe59d0040, 0xe1a01007, 0xeb0039fd\n"
        ".word 0xe6bf2075, 0xe6bf3079, 0xe59d0044, 0xe1a01007\n"
        ".word 0xeb003a07, 0xe35b0000, 0x03a00004, 0x0a000006\n"
        ".word 0xe35b0001, 0x03a00003, 0x0a000003, 0xe35b0002\n"
        ".word 0x135b0003, 0x03a00002, 0x13a00000, 0xe003009a\n"
        ".word 0xe0020094, 0xe0010096, 0xe1a00183, 0xe1a02182\n"
        ".word 0xe6bf3070, 0xe6bf2072, 0xe59d0054, 0xeb003a21\n"
        ".word 0xe28dd010, 0xe8bd5ff0, 0xea003a73, 0x0044e9e8\n"
    );
}

// DECOMP_FUNC(0x00104ef4, 380)
// Capstone ARM full coverage (95 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00104ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00104ef4");
extern "C" u32 __h18_lift_00104ef4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x100000u;
    r1 = r2;
    r0 = 0x2f00000u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r0 = __h18_call_0010f878(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_0010f888(r0, r1, r2, r3);
    r0 = (r7) - (r0);
    r0 = (r0) - (r4);
    r0 = __h18_call_0010f7a4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0010f8dc(r0, r1, r2, r3);
    r0 = __h18_call_0010f72c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x8000000u;
    r1 = r4;
    r0 = __h18_call_0010f9bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00104f5c; }
    r0 = __h18_call_0010f9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_0010ffac(r0, r1, r2, r3);
L_00104f5c:;
    r0 = 0x4e40f4u;
    r7 = 0x0u;
    _cfg_wr32(r0, r7);
    r1 = (r0) + (0x4u);
    r8 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x465124u;
    _cfg_wr32(r1, r0);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r4 = 0x4e3ff0u;
    r1 = 0x104u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
    _cfg_wr32((r4 + 0x4u), r7);
    _cfg_wr32((r4 + 0x8u), r7);
    _cfg_wr32((r4 + 0xcu), r7);
    _cfg_wr8((r4 + 0x10u), r7);
    _cfg_wr32((r4 + 0x20u), r7);
    _cfg_wr32((r4 + 0x24u), r7);
    _cfg_wr32((r4 + 0x28u), r7);
    _cfg_wr32((r4 + 0x2cu), r7);
    _cfg_wr32((r4 + 0x30u), r7);
    _cfg_wr32((r4 + 0x34u), r7);
    _cfg_wr32((r4 + 0x70u), r7);
    _cfg_wr32((r4 + 0x74u), r7);
    r1 = (r4) + (0x78u);
    r2 = 0x420b78u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r4 + 0x1cu), r2);
    _cfg_wr32((r4 + 0x8cu), r7);
    _cfg_wr32((r4 + 0x90u), r7);
    _cfg_wr32((r4 + 0x94u), r7);
    _cfg_wr32((r4 + 0x98u), r7);
    _cfg_wr32((r4 + 0x9cu), r7);
    _cfg_wr32((r4 + 0xa0u), r7);
    _cfg_wr32((r4 + 0xdcu), r7);
    _cfg_wr32((r4 + 0xe0u), r7);
    r1 = (r4) + (0xe4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r7 = 0x465170u;
    _cfg_wr32((r4 + 0x88u), r2);
    _cfg_wr32((r7 + 0x4u), r4);
    r0 = __h18_call_0010f72c(r0, r1, r2, r3);
    r0 = (r0) - (r5);
    r1 = (r0) - (r6);
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_0010f73c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r7 + 0x4u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x14u), r0);
    r1 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r2 + 0x18u), r1);
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r3 = 0x100u;
    r1 = (r0) + (0x14u);
    r4 = (r0) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_002c3b1c(r0, r1, r2, r3);
    r0 = (r4) + (0x58u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3b00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00151be4, 380)
// Capstone ARM full coverage (95 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00151be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151be4");
extern "C" u32 __h18_lift_00151be4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_00151c24; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r2 = 0x80u;
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r1 = 0x3u; }
    r0 = r5;
    r0 = __h18_call_002a465c(r0, r1, r2, r3);
    r5 = r0;
L_00151c24:;
    r2 = 0x4u;
    r1 = (0x151c30u) + (0x128u);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00151c4c; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_00151c4c:;
    r0 = _cfg_rd32((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_00151c9c; }
L_00151c60:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_logic_f((r0) & (0x60u), N, Z);
    _cfg_wr32((r4 + 0xcu), r5);
    if (Z) { goto L_00151d4c; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00151d40; }
    r1 = 0x20000u;
    r0 = r4;
    r0 = __h18_call_002a7170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00151d4c;
L_00151c9c:;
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
    if (!Z) { goto L_00151d2c; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x40u), r0);
L_00151d2c:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r5);
    _cfg_wr32((r1 + 0x24u), r0);
    goto L_00151c60;
L_00151d40:;
    r1 = 0x30000u;
    r0 = r4;
    r0 = __h18_call_002a7170(r0, r1, r2, r3);
L_00151d4c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002a7144(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0024d9e4, 380)
// Capstone ARM full coverage (95 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0024d9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024d9e4");
extern "C" u32 __h18_lift_0024d9e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r0;
    r1 = 0x5b0u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x46u));
    r1 = _cfg_rd8((r6 + 0x48u));
    _cfg_wr16(r5, r0);
    _cfg_wr16((r5 + 0x2u), r1);
    r1 = _cfg_rd8((r6 + 0x48u));
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r3 = _cfg_rd32((r6 + 0x30u));
    r1 = _cfg_rd16((r6 + 0x2au));
    r2 = _cfg_rd16((r6 + 0x2cu));
    r0 = (r0) - (r3);
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr16((r5 + 0x8u), r1);
    r0 = r6;
    _cfg_wr16((r5 + 0xau), r2);
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r12 = _cfg_rd16((r6 + 0x10u));
    r1 = r0;
    r2 = _cfg_rd16((r6 + 0x44u));
    _cfg_wr16((r5 + 0xcu), r1);
    r0 = 0x0u;
    _cfg_wr16((r5 + 0xeu), r12);
    _cfg_wr16((r5 + 0x10u), r0);
    _cfg_wr16((r5 + 0x12u), r0);
    r3 = (~(0x0u));
    _cfg_wr16((r5 + 0x14u), r2);
    _cfg_wr32((r5 + 0x598u), r3);
    r0 = _cfg_rd32((r6 + 0xeu));
    r2 = 0xeu;
    r1 = r6;
    _cfg_wr32((r5 + 0x16u), r0);
    r0 = _cfg_rd32((r6 + 0x12u));
    _cfg_wr32((r5 + 0x1au), r0);
    r0 = _cfg_rd32((r6 + 0x16u));
    _cfg_wr32((r5 + 0x1eu), r0);
    r0 = _cfg_rd16((r6 + 0x1au));
    _cfg_wr16((r5 + 0x22u), r0);
    r0 = (r5) + (0x24u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r1 = (r6) + (0x34u);
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x19cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x1au));
    r0 = 0x3e7u;
    r4 = 0x0u;
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r5 + 0x1au), r0); }
    r1 = _cfg_rd16s((r5 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r5 + 0x1cu), r0); }
    r1 = _cfg_rd16s((r5 + 0x1eu));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r5 + 0x1eu), r0); }
    r1 = _cfg_rd16s((r5 + 0x20u));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r5 + 0x20u), r0); }
    r1 = _cfg_rd16s((r5 + 0x22u));
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { _cfg_wr16((r5 + 0x22u), r0); }
L_0024db08:;
    r1 = (r4) & (0xffu);
    r0 = r6;
    r0 = __h18_call_00269e34(r0, r1, r2, r3);
    r1 = (r5) + (r4);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    _cfg_wr8((r1 + 0x32u), r0);
    if (N != V) { goto L_0024db08; }
    r0 = (r6) + (0x4cu);
    r1 = (r6) + (0x8cu);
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
    r0 = (r5) + (0x58u);
    r2 = 0x500u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = (r6) + (0x6cu);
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
    r0 = (r5) + (0x78u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = (r5) + (0x98u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bcf58(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00119b48, 384)
// Capstone ARM full coverage (96 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00119b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00119b48");
extern "C" u32 __h18_lift_00119b48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x4e1f68u;
    s[1] = 0x3f360b61u;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    r2 = (r1) + (0xc00u);
    r2 = (r2) + (0x384u);
    r4 = (r1) + (0x400u);
    r5 = (r1) + (0x1000u);
    r1 = (r1) + (0x1000u);
    s[16] = _cfg_rd32(r0);
    r1 = (r1) + (0x1a8u);
    _cfg_wr32((r2 + 0x218u), s[16]);
    s[17] = _cfg_rd32((r0 + 0x4u));
    r4 = (r4) + (0x384u);
    _cfg_wr32((r2 + 0x21cu), s[17]);
    s[18] = _cfg_rd32((r0 + 0x8u));
    r5 = (r5) + (0x16cu);
    _cfg_wr32((r2 + 0x220u), s[18]);
    _cfg_wr32((r2 + 0x230u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    { u32 _b = r1;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    s[21] = _cfg_rd32(_b + 8u);
    }
    s[24] = s[0];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[22] = _cfg_u32((-_cfg_f32(s[0])));
    s[0] = s[24];
    s[23] = 0x0u;
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[22]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[23]));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    s[5] = 0x3f800000u;
    r1 = (r4) + (0x800u);
    r0 = (r4) + (0x800u);
    r1 = (r1) + (0x1e8u);
    r0 = (r0) + (0x17cu);
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[2]));
    s[10] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[21]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[19]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[20]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[8] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[9] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[3]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[17]) * _cfg_f32(s[4])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[0]) * _cfg_f32(s[5])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[3] = _cfg_u32((-_cfg_f32(s[10])));
    _cfg_wr32((r5 + 0x10u), s[8]);
    s[4] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[18]) * _cfg_f32(s[5])));
    _cfg_wr32((r5 + 0x14u), s[7]);
    _cfg_wr32((r5 + 0x18u), s[6]);
    _cfg_wr32((r5 + 0x20u), s[0]);
    _cfg_wr32((r5 + 0x24u), s[2]);
    _cfg_wr32((r5 + 0x28u), s[1]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[17]) * _cfg_f32(s[7])));
    s[0] = _cfg_u32((-_cfg_f32(s[9])));
    _cfg_wr32((r5 + 0xcu), s[0]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[18]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[4])));
    _cfg_wr32((r5 + 0x1cu), s[0]);
    _cfg_wr32((r5 + 0x2cu), s[3]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0012f618(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002a0c54, 384)
// Capstone ARM full coverage (96 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void engine_func_002a0c54() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d40f8, 0xe1a04001, 0xe1a06000, 0xe0810284\n"
        ".word 0xe0805384, 0xe59f0148, 0xe3a01fa1, 0xe0800105\n"
        ".word 0xeb008fad, 0xe59f013c, 0xe3a01fa1, 0xe0800105\n"
        ".word 0xeb008fa9, 0xe59f0130, 0xe3a01fa1, 0xe0800105\n"
        ".word 0xeb008fa5, 0xe59f0124, 0xe3a01fa1, 0xe0800105\n"
        ".word 0xeb008fa1, 0xe59f1118, 0xe0840104, 0xe3a07000\n"
        ".word 0xe0810100, 0xe5807000, 0xe5807004, 0xe5807008\n"
        ".word 0xe580700c, 0xe5807010, 0xe1a00004, 0xeb000e10\n"
        ".word 0xe1a03000, 0xe2800018, 0xe3a05001, 0xe8900005\n"
        ".word 0xe1a01005, 0xe0422000, 0xe085c142, 0xe35c0001\n"
        ".word 0xc085c142, 0xda000006, 0xe5902000, 0xe2811001\n"
        ".word 0xe2800004, 0xe3520000, 0x1582700c, 0xe15c0001\n"
        ".word 0xcafffff8, 0xe5930018, 0xe583001c, 0xe1a00004\n"
        ".word 0xeb000df7, 0xe1a03000, 0xe2800018, 0xe3a01001\n"
        ".word 0xe8900005, 0xe0422000, 0xe085c142, 0xe35c0001\n"
        ".word 0xc085c142, 0xda000006, 0xe5902000, 0xe2811001\n"
        ".word 0xe2800004, 0xe3520000, 0x1582700c, 0xe15c0001\n"
        ".word 0xcafffff8, 0xe5930018, 0xe3a02001, 0xe3a01000\n"
        ".word 0xe583001c, 0xe3a03080, 0xe1a00006, 0xeb00942d\n"
        ".word 0xe59f5040, 0xe1a01006, 0xe7850104, 0xe3a00004\n"
        ".word 0xeb008597, 0xe3500000, 0x17951104, 0x15801000\n"
        ".word 0xe59f1024, 0xe7810104, 0xe1a01004, 0xe8bd40f8\n"
        ".word 0xeafdfa0b, 0x004d9880, 0x004d9d88, 0x004da290\n"
        ".word 0x004da798, 0x004daca0, 0x00464a9c, 0x00464aa4\n"
    );
}

// DECOMP_FUNC(0x0023cb44, 392)
// Capstone ARM full coverage (98 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_0023cb44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023cb44");
extern "C" u32 __h18_lift_0023cb44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r1 = 0x0u;
    r9 = r2;
    r6 = r3;
    r0 = 0x439c88u;
    if (Z) { r1 = 0x3fau; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = _cfg_rd32((r0 + 0x20u));
    r5 = _cfg_rd32((sp + 0x30u));
    if (Z) { goto L_0023cb9c; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x403u; }
    if (Z) { goto L_0023cb9c; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x40cu; }
    if (Z) { goto L_0023cb9c; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x415u; }
    if (Z) { goto L_0023cb9c; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x1ccu; }
L_0023cb9c:;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[16] = 0x0u;
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_0023cbf4; }
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    r0 = (r5) + (0x11u);
    r0 = (r0) + (r1);
    r3 = (r6) + (0x27u);
    r1 = (r2) + (r3);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r9;
    r0 = r8;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    r2 = 0x0u;
    return __h18_call_0028a210(r0, r1, r2, r3);
L_0023cbf4:;
    r4 = _cfg_rd16s((r0 + 0x8u));
    r7 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x416u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023cc8c; }
    r2 = _cfg_rd16s(r1);
    r3 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + ((r2 >> 31u));
    r10 = (r3) + (_cfg_asr32(r2, 1u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r1 + 0x2u));
    r0 = (r0) + ((r0 >> 31u));
    r11 = (r2) + (_cfg_asr32(r0, 1u));
L_0023cc34:;
    r1 = 0x71u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r7) - (r11);
    r0 = (r4) - (r10);
    r2 = (r2) + (r5);
    r3 = (r3) + (r6);
    r1 = (r1) + (r2);
    r0 = (r0) + (r3);
    s[1] = r1;
    s[0] = r0;
    s[2] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r9;
    r0 = r8;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    r2 = 0x0u;
    return __h18_call_0028a210(r0, r1, r2, r3);
L_0023cc8c:;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = _cfg_rd16((r0 + 0x6u));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r12 = (r2) & ~(0x8000u);
    r0 = _cfg_rd16s((r0 + 0xau));
    r2 = (r3) & ~(0x8000u);
    r10 = (r1) + ((r12 >> 1u));
    r11 = (r0) + ((r2 >> 1u));
    goto L_0023cc34;
    return r0;
}

// DECOMP_FUNC(0x0029c7c8, 392)
// Capstone ARM full coverage (98 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void camp_func_0029c7c8() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a05001, 0xe1b07003, 0xe3a08001\n"
        ".word 0xe59d4020, 0xe1a06002, 0x03a08000, 0xe3a00000\n"
        ".word 0x0a00000f, 0xe0852000, 0xe0841000, 0xe5d2204c\n"
        ".word 0xe086c000, 0xe0873000, 0xe5c1204c, 0xe5dcc04c\n"
        ".word 0xe2800001, 0xe3500040, 0xe182200c, 0xe5c1204c\n"
        ".word 0xe5d3304c, 0xe1822003, 0xe5c1204c, 0xbafffff0\n"
        ".word 0xea00000f, 0xe085c000, 0xe0841000, 0xe5dc304c\n"
        ".word 0xe0862000, 0xe2800002, 0xe5c1304c, 0xe5d2904c\n"
        ".word 0xe3500040, 0xe1833009, 0xe5c1304c, 0xe5dc304d\n"
        ".word 0xe5c1304d, 0xe5d2204d, 0xe1822003, 0xe5c1204d\n"
        ".word 0xbaffffef, 0xe1d404b6, 0xeb0072bb, 0xe1d013b8\n"
        ".word 0xe1a00004, 0xebfebd83, 0xe3580000, 0xe3a00000\n"
        ".word 0x0a00000f, 0xe0851000, 0xe0862000, 0xe087c000\n"
        ".word 0xe5d1108c, 0xe5d2308c, 0xe5dc208c, 0xe0811003\n"
        ".word 0xe0811002, 0xe35100ff, 0xe0842000, 0xc3a010ff\n"
        ".word 0xe2800001, 0xe3500c05, 0xe5c2108c, 0xbafffff0\n"
        ".word 0xea00000b, 0xe0851000, 0xe0862000, 0xe5d1108c\n"
        ".word 0xe5d2208c, 0xe0811002, 0xe35100ff, 0xe0842000\n"
        ".word 0xc3a010ff, 0xe2800001, 0xe3500c05, 0xe5c2108c\n"
        ".word 0xbafffff3, 0xe1d514b6, 0xe284008c, 0xe7d12000\n"
        ".word 0xe35200ff, 0x32822001, 0x37c12000, 0xe1d614b6\n"
        ".word 0xe7d12000, 0xe35200ff, 0x32822001, 0x37c12000\n"
        ".word 0xe3580000, 0x0a000004, 0xe1d714b6, 0xe7d12000\n"
        ".word 0xe35200ff, 0x32822001, 0x37c12000, 0xe1a00004\n"
        ".word 0xe8bd47f0, 0xe1a00000\n"
    );
}

// DECOMP_FUNC(0x003a3b30, 392)
// Capstone ARM full coverage (98 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003a3b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a3b30");
extern "C" u32 __h18_lift_003a3b30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x85cu));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3b58; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x85cu), r6);
L_003a3b58:;
    r0 = _cfg_rd32((r4 + 0x378u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3b6c; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x378u), r6);
L_003a3b6c:;
    r0 = _cfg_rd32((r4 + 0x370u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3b80; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x370u), r6);
L_003a3b80:;
    r0 = _cfg_rd32((r4 + 0x374u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3b94; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x374u), r6);
L_003a3b94:;
    /* nop/hint */
    r0 = __h18_call_002a7bd4(r0, r1, r2, r3);
    r5 = (r4) + (0x14000u);
    r5 = (r5) + (0x1d40u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a3bc4; }
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003a3bc4:;
    r5 = (r4) + (0x15c00u);
    r5 = (r5) + (0x144u);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a3bec; }
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_003a3bec:;
    r1 = 0x0u;
    r0 = 0x2bu;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x2bu;
    /* nop/hint */
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x168u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3c18; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x168u), r6);
L_003a3c18:;
    r0 = _cfg_rd32((r4 + 0x16cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3c2c; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x16cu), r6);
L_003a3c2c:;
    r0 = _cfg_rd32((r4 + 0x160u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3c40; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x160u), r6);
L_003a3c40:;
    r0 = _cfg_rd32((r4 + 0x164u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3c54; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x164u), r6);
L_003a3c54:;
    r0 = 0x15d24u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3c78; }
    r0 = 0x0u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
L_003a3c78:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00291be8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002874e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_002a7540(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002df584, 400)
// Capstone THUMB full coverage (127 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002df584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df584");
extern "C" u32 __h18_lift_002df584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = 0x4474f0u;
    s[21] = 0x43110000u;
    s[9] = 0x43250000u;
    s[8] = 0x42200000u;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x42280000u;
    s[3] = 0x43160000u;
    s[4] = 0x432a0000u;
    _cfg_wr32((r0 + 0xccu), s[21]);
    _cfg_wr32((r0 + 0x10cu), s[9]);
    _cfg_wr32((r0 + 0x14cu), s[8]);
    _cfg_wr32((r0 + 0x1ccu), s[0]);
    s[1] = 0x0u;
    _cfg_wr32((r0 + 0xd0u), s[3]);
    _cfg_wr32((r0 + 0x110u), s[4]);
    s[5] = 0x42c80000u;
    _cfg_wr32((r0 + 0x150u), s[1]);
    s[12] = 0x435c0000u;
    _cfg_wr32((r0 + 0x1d0u), s[0]);
    _cfg_wr32((r0 + 0xd4u), s[5]);
    s[13] = 0x43be0000u;
    _cfg_wr32((r0 + 0x114u), s[12]);
    _cfg_wr32((r0 + 0x154u), s[1]);
    _cfg_wr32((r0 + 0x194u), s[13]);
    s[2] = 0x43200000u;
    _cfg_wr32((r0 + 0x1d4u), s[0]);
    _cfg_wr32((r0 + 0xd8u), s[3]);
    _cfg_wr32((r0 + 0x118u), s[2]);
    _cfg_wr32((r0 + 0x158u), s[8]);
    _cfg_wr32((r0 + 0x198u), s[3]);
    s[6] = 0x43480000u;
    _cfg_wr32((r0 + 0x1d8u), s[0]);
    _cfg_wr32((r0 + 0xdcu), s[3]);
    s[7] = 0x42480000u;
    _cfg_wr32((r0 + 0x11cu), s[6]);
    _cfg_wr32((r0 + 0x15cu), s[1]);
    _cfg_wr32((r0 + 0x19cu), s[7]);
    _cfg_wr32((r0 + 0x1dcu), s[0]);
    _cfg_wr32((r0 + 0xe0u), s[6]);
    _cfg_wr32((r0 + 0x120u), s[7]);
    _cfg_wr32((r0 + 0x160u), s[1]);
    _cfg_wr32((r0 + 0x1a0u), s[3]);
    _cfg_wr32((r0 + 0x1e0u), s[0]);
    _cfg_wr32((r0 + 0xe4u), s[2]);
    s[14] = 0x43e10000u;
    _cfg_wr32((r0 + 0x124u), s[4]);
    _cfg_wr32((r0 + 0x164u), s[1]);
    s[15] = 0x42700000u;
    _cfg_wr32((r0 + 0x1a4u), s[14]);
    s[20] = 0x437a0000u;
    _cfg_wr32((r0 + 0x1e4u), s[0]);
    _cfg_wr32((r0 + 0xe8u), s[15]);
    _cfg_wr32((r0 + 0x128u), s[20]);
    _cfg_wr32((r0 + 0x168u), s[1]);
    s[17] = 0x42d20000u;
    _cfg_wr32((r0 + 0x1a8u), s[5]);
    s[18] = 0x42fa0000u;
    _cfg_wr32((r0 + 0x1e8u), s[0]);
    _cfg_wr32((r0 + 0xecu), s[17]);
    s[19] = 0x428c0000u;
    _cfg_wr32((r0 + 0x12cu), s[18]);
    _cfg_wr32((r0 + 0x16cu), s[1]);
    s[16] = 0x43660000u;
    _cfg_wr32((r0 + 0x1acu), s[19]);
    _cfg_wr32((r0 + 0x1ecu), s[0]);
    _cfg_wr32((r0 + 0xf0u), s[16]);
    _cfg_wr32((r0 + 0x130u), s[2]);
    _cfg_wr32((r0 + 0x170u), s[1]);
    _cfg_wr32((r0 + 0x1b0u), s[2]);
    s[10] = 0x43020000u;
    s[11] = 0x43d20000u;
    _cfg_wr32((r0 + 0x1f0u), s[0]);
    r1 = (r0) + (0x18cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a7700, 408)
// Capstone ARM full coverage (102 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void ui_func_001a7700() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a04003, 0xe1a08000, 0xe1a09001\n"
        ".word 0xe1a07002, 0xed2d8b02, 0xe24dd008, 0xe28d0030\n"
        ".word 0xeeb08a40, 0xe8900022, 0xe3a00065, 0xe3a0a06f\n"
        ".word 0xe3510000, 0x0a000010, 0xe1a03002, 0xe58d0004\n"
        ".word 0xe3a0200b, 0xe3a01024, 0xe3a00002, 0xe58d4000\n"
        ".word 0xeb045f80, 0xe3e06000, 0xe2880f4f, 0xed900a08\n"
        ".word 0xeddf0a49, 0xee200a20, 0xee300a20, 0xeb045fe7\n"
        ".word 0xe3550000, 0x1a00000a, 0xea000017, 0xe3550000\n"
        ".word 0xe1a03002, 0xe58d0004, 0xe58d4000, 0x0a00000d\n"
        ".word 0xe3a0200a, 0xe3a01024, 0xe3a00002, 0xeb045f6d\n"
        ".word 0xe3a060ff, 0xe1a03007, 0xe3a020a0, 0xe3a01024\n"
        ".word 0xe3a00002, 0xe88d0410, 0xeb045f28, 0xe320f000\n"
        ".word 0xe320f000, 0xea00000a, 0xe3a02009, 0xe3a01024\n"
        ".word 0xe3a00002, 0xeb045f5f, 0xe3a060ff, 0xe1a03007\n"
        ".word 0xe3a0209c, 0xe3a01024, 0xe3a00002, 0xe88d0410\n"
        ".word 0xeb045f1a, 0xeeb00a48, 0xeb045fc4, 0xe1a00009\n"
        ".word 0xe320f000, 0xeb038424, 0xe1a08000, 0xe3a010a4\n"
        ".word 0xe3a00024, 0xeb045fad, 0xe1a05000, 0xe3a01002\n"
        ".word 0xe1a00008, 0xeb043e3b, 0xe1a01000, 0xe595000c\n"
        ".word 0xe1d520fa, 0xeeb02a48, 0xeddf1a14, 0xe1d000f0\n"
        ".word 0xed9f1a13, 0xe0400001, 0xe0800fa0, 0xe1a010c0\n"
        ".word 0xe1d500f8, 0xe0811007, 0xe28dd008, 0xe0800001\n"
        ".word 0xe0821004, 0xee000a10, 0xee001a90, 0xecbd8b02\n"
        ".word 0xe1a02008, 0xe1a01006, 0xe8bd47f0, 0xeeb80ac0\n"
        ".word 0xeef80ae0, 0xe3a00002, 0xea045bbb, 0x3f000000\n"
        ".word 0x00000000, 0x3f0ccccd\n"
    );
}

// DECOMP_FUNC(0x002bdd20, 408)
// Capstone ARM full coverage (102 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void battle_func_002bdd20() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d41f0, 0xe59f616c, 0xe59f016c, 0xe59f216c\n"
        ".word 0xe596409c, 0xe5901000, 0xe5943004, 0xe0413003\n"
        ".word 0xe3130008, 0x12831018, 0xe584300c, 0x1584100c\n"
        ".word 0x1a00000a, 0xe2833020, 0xe584300c, 0xe5923000\n"
        ".word 0xe1510003, 0x2a000005, 0xe59f5134, 0xe3a0c000\n"
        ".word 0xe2817008, 0xe5815004, 0xe581c000, 0xe5807000\n"
        ".word 0xe5921000, 0xe5903000, 0xe3a07001, 0xe1530001\n"
        ".word 0x2a000003, 0xe59fc10c, 0xe2835008, 0xe8831080\n"
        ".word 0xe5805000, 0xe5903000, 0xe5921000, 0xe1530001\n"
        ".word 0x2a000003, 0xe59fc0f0, 0xe2835008, 0xe8831080\n"
        ".word 0xe5805000, 0xe5921000, 0xe5902000, 0xe1520001\n"
        ".word 0x2a000004, 0xe59f30d4, 0xe59fc0d4, 0xe2825008\n"
        ".word 0xe8821008, 0xe5805000, 0xe5941020, 0xe5940018\n"
        ".word 0xe0611181, 0xe0805101, 0xe5c57000, 0xe5940004\n"
        ".word 0xe5941014, 0xe0800001, 0xe5850004, 0xe594000c\n"
        ".word 0xe5941014, 0xe0400001, 0xe5850008, 0xe5940034\n"
        ".word 0xe3500000, 0x0a000002, 0xe1a01005, 0xe1a00004\n"
        ".word 0xebffb29e, 0xe595000c, 0xe3c00002, 0xe585000c\n"
        ".word 0xe5d4103d, 0xe3510000, 0x13800001, 0x1585000c\n"
        ".word 0xe594000c, 0xe5840014, 0xebf9f446, 0xe5940020\n"
        ".word 0xe2800001, 0xe5840020, 0xe59600a0, 0xe1500004\n"
        ".word 0x1a000006, 0xe5d60012, 0xe3500000, 0x0a000003\n"
        ".word 0xe5d60011, 0xe3500000, 0x05c67011, 0x0bfff1d9\n"
        ".word 0xe8bd41f0, 0xeaf9f43b, 0x004c6290, 0x004652a0\n"
        ".word 0x004652a4, 0x0008025e, 0x000f0111, 0x000f0110\n"
        ".word 0x12345678, 0x000f0010\n"
    );
}

// DECOMP_FUNC(0x003d8eb4, 412)
// Capstone ARM full coverage (103 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003d8eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d8eb4");
extern "C" u32 __h18_lift_003d8eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    _cfg_wr16((r5 + 0x14u), r3);
    r12 = r2;
    r0 = 0x4u;
    r4 = r3;
    _cfg_wr32(sp, r0);
    r3 = 0x20u;
    r2 = 0x10u;
    r1 = 0xebu;
    r0 = r12;
    r0 = __h18_call_00263408(r0, r1, r2, r3);
    r2 = 0x193b28u;
    r1 = 0x192990u;
    r6 = r0;
    _cfg_wr32((r5 + 0xcu), r0);
    r0 = __h18_call_00227394(r0, r1, r2, r3);
    r2 = 0x10u;
    r1 = 0xcu;
    r0 = r6;
    r0 = __h18_call_0022737c(r0, r1, r2, r3);
    r5 = 0x4342c8u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003d8f28; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d8fd4; }
    goto L_003d9018;
L_003d8f28:;
    r0 = _cfg_rd32(r5);
    s[0] = 0x0u;
    r1 = 0x400640u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32(r0, s[0]);
    r0 = r6;
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r1 = 0x400634u;
    r0 = r6;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = 0x400628u;
    r0 = r6;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = 0x40061cu;
    r0 = r6;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r3 = 0x3e8u;
    if (Z) { r4 = (r0) + (0xcu); }
    if (!Z) { r4 = (r0) + (0x18u); }
    r5 = (r3) - (0x7d0u);
    s[0] = _cfg_rd32(r4);
    r2 = r5;
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r3 = 0x3e8u;
    r2 = r5;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x8u));
    r3 = 0x3e8u;
    r2 = r5;
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003d9018;
L_003d8fd4:;
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    r1 = 0x400640u;
    _cfg_wr32((r0 + 0x24u), r4);
    r0 = r6;
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r1 = 0x4005d4u;
    r0 = r6;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r0 = 0x3e8u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd32(r5);
    r3 = 0x0u;
    r1 = r3;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r6;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
L_003d9018:;
    sp = (sp) + (0x8u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    return __h18_call_0025c524(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bc828, 416)
// Capstone ARM full coverage (104 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002bc828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc828");
extern "C" u32 __h18_lift_002bc828(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r2;
    s[4] = 0x3f000000u;
    s[1] = r3;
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
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r9 = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    r0 = s[0];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bc874; }
    r1 = (r0 << 1u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0 >> 31u); }
    if (N != V) { r4 = (r0 << 23u); }
    if (N != V) { goto L_002bc888; }
L_002bc874:;
    r2 = (r0 << 9u);
    r0 = (r0 >> 31u);
    r2 = (r2 >> 16u);
    r1 = (r2) | ((r1 << 16u));
    r4 = (r1) | ((r0 << 23u));
L_002bc888:;
    s[3] = 0x40000000u;
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    r0 = s[0];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r2 = (r0 << 9u); }
    if (Z) { r2 = (r2 >> 9u); }
    if (Z) { goto L_002bc8c8; }
    r1 = (r0 << 1u);
    r2 = (r0 << 9u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0 >> 31u); }
    r2 = (r2 >> 9u);
    if (N != V) { r0 = (r0 << 30u); }
    if (N != V) { goto L_002bc8d4; }
L_002bc8c8:;
    r0 = (r0 >> 31u);
    r1 = (r2) | ((r1 << 23u));
    r0 = (r1) | ((r0 << 30u));
L_002bc8d4:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    r6 = (r0 << 1u);
    r0 = s[0];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bc904; }
    r1 = (r0 << 1u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0 >> 31u); }
    if (N != V) { r5 = (r0 << 23u); }
    if (N != V) { goto L_002bc918; }
L_002bc904:;
    r2 = (r0 << 9u);
    r0 = (r0 >> 31u);
    r2 = (r2 >> 16u);
    r1 = (r2) | ((r1 << 16u));
    r5 = (r1) | ((r0 << 23u));
L_002bc918:;
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    r0 = s[0];
    r1 = (r0) & ~(0x80000000u); _cfg_logic_f(r1, N, Z);
    if (Z) { r2 = (r0 << 9u); }
    if (Z) { r2 = (r2 >> 9u); }
    if (Z) { goto L_002bc954; }
    r1 = (r0 << 1u);
    r2 = (r0 << 9u);
    r1 = (r1 >> 24u);
    r1 = (r1) - (0x40u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (r0 >> 31u); }
    r2 = (r2 >> 9u);
    if (N != V) { r0 = (r0 << 30u); }
    if (N != V) { goto L_002bc960; }
L_002bc954:;
    r0 = (r0 >> 31u);
    r1 = (r2) | ((r1 << 23u));
    r0 = (r1) | ((r0 << 30u));
L_002bc960:;
    r7 = (r0 << 1u);
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r3 = 0x70041u;
    r2 = r0;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    r4 = 0xf0042u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r1 = (r3) | (_cfg_asr32(r3, 17u));
    _cfg_wr32(r0, r6);
    r0 = (r0 + 0x4u);
    r3 = (r4) + (0x2u);
    { u32 _a = r0; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = (r0 + 0x8u);
    r12 = (r8) | ((r9 << 16u));
    _cfg_wr32((r0 + 0x4u), r7);
    r0 = (r0 + 0x4u);
    r6 = (r3) + (0x24u);
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = (r0) + (0x4u);
    r1 = r0;
    r0 = r2;
    return __h18_call_002af624(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00206874, 424)
// Capstone ARM full coverage (106 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00206874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00206874");
extern "C" u32 __h18_lift_00206874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = 0x0u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    _cfg_wr32((r0 + 0x254u), r5);
    _cfg_wr32((r0 + 0x250u), r5);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r2 = 0x401904u;
    r1 = 0x118u;
    r0 = 0x30u;
    r3 = (r2) - (0x30u);
    _cfg_wr32((sp + 0x14u), r2);
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x10u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r3) - (0x30u);
    r2 = r0;
    _cfg_wr32((sp + 0x8u), r0);
    r1 = (r3) - (0x30u);
    r0 = r4;
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r0 = 0x33u;
    _cfg_wr32(sp, r0);
    s[0] = s[16];
    r3 = r4;
    r2 = 0x29u;
    r1 = 0x14u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x20u);
    _cfg_wr16((r0 + 0x3au), r1);
    r2 = 0x29u;
    r1 = 0x14u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x20u);
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x3du;
    s[0] = s[16];
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x2u;
    r2 = (~(0x0u));
    r1 = 0x14u;
    r0 = (r4) + (0x138u);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x138u);
    _cfg_wr16((r0 + 0x3au), r1);
    r1 = 0x1u;
    r0 = (r4) + (0x138u);
    _cfg_wr8((r0 + 0x3cu), r1);
    r2 = 0x78u;
    r1 = 0xc8u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_002b2808(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x138u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x47u;
    s[0] = s[16];
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x14u;
    r0 = (r4) + (0xacu);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf0a8(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0xacu);
    _cfg_wr16((r0 + 0x3au), r1);
    r2 = 0x2bu;
    r1 = 0x14u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = 0x1u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0xbu;
    s[0] = s[16];
    _cfg_wr32(sp, r0);
    r3 = r4;
    r2 = 0x9u;
    r1 = 0x14u;
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r0 = (r4) + (0x1c4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = 0x2u;
    return __h18_call_002bdac0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00293a84, 424)
// Capstone ARM full coverage (106 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00293a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00293a84");
extern "C" u32 __h18_lift_00293a84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dcf0u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x208u);
    r10 = r0;
    r6 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r5) + (0x9000u);
    r8 = r0;
    r1 = _cfg_rd8((r6 + 0x10bu));
    r11 = 0x1u;
    _cfg_logic_f((r1) & (0x3u), N, Z);
    r5 = (((r1 >> 2u)) >= 32u ? 0u : ((r5) >> (((r1 >> 2u)) & 31u)));
    if (!Z) { r5 = (r5) + (0x1u); }
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (C) { goto L_00293b34; }
    r3 = 0x4u;
    r2 = r5;
    r0 = (r4) + (0x940u);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = _cfg_rd8((r6 + 0x10bu));
    r3 = 0x4u;
    r2 = (r5) + (0x1u);
    r1 = (r0) + (0x4u);
    r0 = r10;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    goto L_00293b98;
L_00293b34:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293be4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r3 = 0x4u;
    r0 = _cfg_rd8((r0 + 0x10bu));
    r2 = 0x3u;
    _cfg_wr32(sp, r11);
    r1 = (r0) - (0xcu);
    r0 = (r4) + (0x940u);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r3 = 0x4u;
    r0 = _cfg_rd8((r0 + 0x10bu));
    r2 = r3;
    _cfg_wr32(sp, r11);
    r1 = (r0) - (0x8u);
    r0 = r10;
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_00293b98:;
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = r7;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    r1 = r9;
    r0 = r10;
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    r0 = (r4) + (0x940u);
    /* nop */
    r0 = __h18_call_001c3500(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r10;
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
    return __h18_call_001c3500(r0, r1, r2, r3);
L_00293be4:;
    r3 = 0x4u;
    r2 = 0x3u;
    r1 = 0xcu;
    r0 = (r4) + (0x940u);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = 0x4u;
    r2 = r3;
    r1 = 0x10u;
    r0 = r10;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00293b98;
    return r0;
}

// DECOMP_FUNC(0x003a31a4, 424)
// Capstone ARM full coverage (106 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void ui_func_003a31a4() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d47f0, 0xe1a05000, 0xe24dd010, 0xe59f818c\n"
        ".word 0xe5980000, 0xebfc827a, 0xebfc6f54, 0xe5984000\n"
        ".word 0xe3a01000, 0xe3a00001, 0xebfc8b6a, 0xe2844a01\n"
        ".word 0xe2844f93, 0xe3a09000, 0xe5941000, 0xe2812001\n"
        ".word 0xe0843101, 0xe5931008, 0xe0843102, 0xe5842000\n"
        ".word 0xe5830008, 0xe5d42018, 0xe3520000, 0x01510000\n"
        ".word 0x0a000002, 0xe594101c, 0xe12fff31, 0xe5c49018\n"
        ".word 0xe5950010, 0xe3500001, 0x0a000031, 0xe1a00005\n"
        ".word 0xeb0001f3, 0xe320f000, 0xe320f000, 0xebf89560\n"
        ".word 0xe3500000, 0xe320f000, 0x0a000029, 0xe3a0400d\n"
        ".word 0xebf8e967, 0xe1a06000, 0xe320f000, 0xebf8e96c\n"
        ".word 0xe59f20ec, 0xe28da008, 0xe1a07000, 0xe3a00000\n"
        ".word 0xe8920006, 0xe88a0006, 0xe5d5101d, 0xe3510000\n"
        ".word 0x0a00000c, 0xe59d1008, 0xe3a0002b, 0xebfc7112\n"
        ".word 0xe1d010f8, 0xe1d000fa, 0xe3a02006, 0xe0813006\n"
        ".word 0xe0800007, 0xe88d0011, 0xe3a0102b, 0xe3a00002\n"
        ".word 0xebfc70ab, 0xe3a00001, 0xe5d5101c, 0xe3510000\n"
        ".word 0x0a00000b, 0xe79a1100, 0xe3a0002b, 0xebfc7102\n"
        ".word 0xe1d010f8, 0xe1d000fa, 0xe3a02007, 0xe0813006\n"
        ".word 0xe0800007, 0xe88d0011, 0xe3a0102b, 0xe3a00002\n"
        ".word 0xebfc709b, 0xe5980000, 0xe2804a01, 0xe2844f93\n"
        ".word 0xe5940000, 0xe0841100, 0xe2400001, 0xe5911008\n"
        ".word 0xe5840000, 0xe0840100, 0xe5d42018, 0xe5900008\n"
        ".word 0xe3520000, 0x01510000, 0x0a000002, 0xe594101c\n"
        ".word 0xe12fff31, 0xe5c49018, 0xe5980000, 0xebfc7a0b\n"
        ".word 0xe5980000, 0xe28dd010, 0xe8bd47f0, 0xeafc79dd\n"
        ".word 0x0044ea00, 0x00407630\n"
    );
}

// DECOMP_FUNC(0x003ab0d0, 424)
// Capstone ARM full coverage (106 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_003ab0d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003ab0d0");
extern "C" u32 __h18_lift_003ab0d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1a8u);
    r8 = r0;
    r0 = __h18_call_0022e490(r0, r1, r2, r3);
    r4 = 0x79fu;
    r5 = 0x0u;
    r9 = (r4) + (0x63u);
L_003ab0f8:;
    r5 = (r5) + (0x1u);
    r0 = r4;
    r0 = __h18_call_0025b920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ab154; }
    r0 = r4;
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r0 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab154; }
    r1 = _cfg_rd16((r6 + 0x20u));
    _cfg_wr16(sp, r1);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = sp;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd16((r6 + 0x24u));
    _cfg_wr16((sp + 0xeu), r0);
    r0 = r8;
    r0 = __h18_call_0022e2ec(r0, r1, r2, r3);
L_003ab154:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (!C || Z) { goto L_003ab0f8; }
    r0 = 0xa5aeu;
    r4 = (r7) + (0x500u);
    _cfg_wr16((r0 + r7), r5);
    r0 = _cfg_rd16((r4 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab1f4; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    r2 = (r1) & (0x7fu);
    (void)_cfg_sub_f(r2, 0xbu, N, Z, C, V);
    if (Z) { r1 = 0x1cu; }
    if (Z) { goto L_003ab1dc; }
    if (!Z && (N == V)) { goto L_003ab1b4; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x1au; }
    if (Z) { goto L_003ab1dc; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { r1 = 0x18u; }
    if (Z) { goto L_003ab1dc; }
    goto L_003ab1cc;
L_003ab1b4:;
    (void)_cfg_sub_f(r2, 0xfu, N, Z, C, V);
    if (Z) { r1 = 0x1eu; }
    if (Z) { goto L_003ab1dc; }
    (void)_cfg_sub_f(r2, 0x11u, N, Z, C, V);
    if (Z) { r1 = 0x20u; }
    if (Z) { goto L_003ab1dc; }
L_003ab1cc:;
    r2 = (r1) & ~(0x7fu);
    r2 = (r2) | (0xbu);
    r1 = 0x1cu;
    _cfg_wr8(r0, r2);
L_003ab1dc:;
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r0 = (r1) + (0x1u); }
    if (!Z) { r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    r0 = r8;
    r0 = __h18_call_0022e290(r0, r1, r2, r3);
L_003ab1f4:;
    r5 = 0x1u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r2 = _cfg_rd16s((r4 + 0xa8u));
    r3 = 0x0u;
    r1 = 0xau;
    r0 = (r7) + (0x20u);
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r7) + (0x20u);
    r0 = r0;
    _cfg_wr8((r7 + 0x2du), r5);
    r0 = _cfg_rd32((r7 + 0x590u));
    r4 = (r7) + (0x590u);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = (r7) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r1 = (r1) | (0x1000u);
    _cfg_wr16(r0, r1);
    r0 = r8;
    r0 = __h18_call_0022e244(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x94u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002c583c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002dab44, 428)
// Capstone ARM full coverage (107 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002dab44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dab44");
extern "C" u32 __h18_lift_002dab44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dd68u;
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
    r0 = 0x1u;
    r2 = 0x0u;
    r4 = _cfg_rd32(r1);
    r1 = 0x9431u;
    _cfg_wr8((r1 + r4), r0);
    r0 = (r4) + (0x6400u);
    r0 = (r0) + (0x274u);
    r1 = r5;
    r6 = r0;
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    r1 = (r4) + (0x6400u);
    r2 = (r4) + ((r5 << 3u));
    r12 = _cfg_rd32((r1 + 0x2a8u));
    r1 = (r4) + (0x6400u);
    r1 = (r1) + (0x2acu);
    r0 = (r4) + (0x9000u);
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    r2 = (r2) + (0x9400u);
    _cfg_wr32((r0 + 0x10u), r12);
    r0 = (r4) + (0x9000u);
    r0 = (r0) + (0x14u);
    r2 = (r2) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    r0 = (r4) + (0x1000u);
    { u32 _b = r2;
    r5 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x390u);
    r8 = 0x3fff8000u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x1000u);
    r9 = (r9 << 15u);
    r5 = (r9) | ((r5 >> 17u));
    r7 = (r7) & ~(_cfg_asr32(r8, 13u));
    r5 = (r5 >> 17u);
    r0 = (r0) & ~(_cfg_asr32(r8, 15u));
    r5 = (r7) | ((r5 << 2u));
    _cfg_wr32((r1 + 0x394u), r5);
    r7 = _cfg_rd32(r2);
    r12 = 0x0u;
    r3 = r12;
    r7 = (r7) & (_cfg_asr32(r8, 15u));
    r7 = (r7) | (r0);
    r0 = (r5) | (r12);
    _cfg_wr32((r1 + 0x394u), r0);
    _cfg_wr32((r1 + 0x390u), r7);
    r2 = _cfg_rd32(r2);
    r12 = (r7) & ~(r8);
    r1 = (r1) + (0x390u);
    r2 = (r2 << 2u);
    r2 = (r2 >> 17u);
    r2 = (r8) & ((r2 << 15u));
    r12 = (r12) | (r2);
    r2 = (r0) | (r3);
    r2 = (r2) & ~(0x3u);
    r0 = (r12) & ~(0xc0000000u);
    r2 = (r2) & ~((r8 << 2u));
    r0 = (r0) | (0x40000000u);
    r2 = (r2) | (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r5 = (r4) + (0x6600u);
    r1 = 0x0u;
    r0 = _cfg_rd16s((r5 + 0xbau));
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    r0 = 0x8u;
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = __h18_call_002d963c(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0xbau));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x418u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002dacb8; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x418u));
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
L_002dacb8:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop/hint */
    r0 = __h18_call_0029e01c(r0, r1, r2, r3);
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
    r0 = 0x13u;
    return __h18_call_0029feac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00394724, 428)
// Capstone ARM full coverage (107 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00394724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394724");
extern "C" u32 __h18_lift_00394724(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002897fc(r0, r1, r2, r3);
    r2 = _cfg_rd8(r0);
    r5 = 0x49f91cu;
    r1 = 0x1u;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039477c; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003947c4; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_00394810; }
    r0 = __h18_call_0028753c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394840; }
    r0 = _cfg_rd32((r5 + 0x2fcu));
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) - (0xc8u);
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
    goto L_00394838;
L_0039477c:;
    _cfg_wr8((r5 + 0x2f8u), r1);
    r1 = _cfg_rd8((r0 + 0x1u));
    _cfg_wr32((r5 + 0x2fcu), r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr32((r5 + 0x300u), r1);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_wr32((r5 + 0x304u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r5 + 0x308u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r5 + 0x30cu), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0x310u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r5 + 0x314u), r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r5 + 0x318u), r0);
    goto L_00394878;
L_003947c4:;
    _cfg_wr8((r5 + 0x2f8u), r1);
    r1 = _cfg_rd8((r0 + 0x1u));
    r3 = (r5) + (0x300u);
    r2 = (~(0x0u));
    r1 = (r1) + (0x64u);
    _cfg_wr32((r5 + 0x2fcu), r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r5 + 0x308u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r5 + 0x30cu), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0x310u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r5 + 0x314u), r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r5 + 0x318u), r0);
    goto L_00394854;
L_00394810:;
    _cfg_wr8((r5 + 0x2f8u), r1);
    r1 = _cfg_rd8((r0 + 0x1u));
    r5 = (r5) + (0x2fcu);
    r2 = 0x0u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x4u;
    r0 = _cfg_rd8((r0 + 0x1u));
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
L_00394838:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_00394888;
L_00394840:;
    /* nop */
    r0 = __h18_call_00207f84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00394864; }
L_00394854:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    goto L_00394838;
L_00394864:;
    /* nop */
    r0 = __h18_call_0028756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00394888; }
L_00394878:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    goto L_00394838;
L_00394888:;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x19u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0027de00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00336a64, 432)
// Capstone ARM full coverage (108 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00336a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00336a64");
extern "C" u32 __h18_lift_00336a64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[792];
    _cfg_zero_sp(sp_buf, 792u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 792));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r1 = 0x0u;
    sp = (sp) - (0x294u);
    r0 = r1;
    r3 = 0xa20u;
    r2 = (r5) + (0x1fc0u);
L_00336a80:;
    r4 = (r1) + ((r1 << 4u));
    r6 = _cfg_rd32(r2);
    r7 = (r4) + ((r1 << 6u));
    r1 = (r1) + (0x1u);
    r7 = (r3) + ((r7 << 3u));
    r6 = (r6) + (r7);
    r12 = 0x0u;
    _cfg_wr32(r6, r12);
    r7 = (r1) + ((r1 << 4u));
    _cfg_wr32((r6 + 0x4u), r12);
    r7 = (r7) + ((r1 << 6u));
    r4 = _cfg_rd32(r2);
    r7 = (r3) + ((r7 << 3u));
    r6 = r12;
    r4 = (r4) + (r7);
    r0 = (r0) + (0x2u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (N != V) { goto L_00336a80; }
    r4 = (r5) + (0xc8u);
    r1 = 0x74u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r4, r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0xcu), r6);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r2 = 0x1u;
    r1 = (r5) + (0xc8u);
    r0 = r5;
    r0 = __h18_call_0027de94(r0, r1, r2, r3);
    r0 = 0x435d90u;
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r4 = 0x0u; }
    if (Z || (N != V)) { r7 = (sp) + (0x8u); }
    if (Z || (N != V)) { goto L_00336b70; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r2 = r0;
    r4 = (sp) + (0x8u);
    r1 = (sp) + (0xd4u);
    r0 = r5;
    r0 = __h18_call_0023ed24(r0, r1, r2, r3);
    r3 = 0x4u;
    r2 = 0x1u;
    r1 = (r4) + (0xccu);
    r0 = r5;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_00256078(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00336bd0;
L_00336b70:;
    r0 = (r5) + (0xc8u);
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336bc0; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0xc8u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_00336bc0; }
    r1 = (r7) + (0xccu);
    r0 = r5;
    r0 = __h18_call_0023ed24(r0, r1, r2, r3);
    r3 = (r4) + (0x4u);
    r2 = 0x1u;
    r1 = (r7) + (0xccu);
    r0 = r5;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_00256078(r0, r1, r2, r3);
L_00336bc0:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (!C) { goto L_00336b70; }
L_00336bd0:;
    r0 = _cfg_rd8((r5 + 0x11eu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00336be8; }
    r0 = _cfg_rd32((r5 + 0x120u));
    r1 = (r5) + (0x124u);
    r0 = __h18_call_00254674(r0, r1, r2, r3);
L_00336be8:;
    r0 = 0x4964u;
    r1 = 0xa8u;
    _cfg_wr32((r0 + r5), r6);
    sp = (sp) + (0x294u);
    r0 = (r5) + (0x4800u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = (r0) + (0xbcu);
    return __h18_call_002c4b30(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00317fc4, 436)
// Capstone ARM full coverage (109 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_00317fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00317fc4");
extern "C" u32 __h18_lift_00317fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x2d0474u;
    r2 = 0x4u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x300b50u;
    r2 = 0x4u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x2d0630u;
    r2 = 0x4u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1f64c4u;
    r2 = 0x1cu;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x2e4a94u;
    r2 = 0x4u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x2e4aacu;
    r2 = 0x14u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x2dca30u;
    r2 = 0x4u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = 0x1fu;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x8u;
    r1 = (r1) - (0x4u);
    r3 = 0x1e15bcu;
    r1 = (((r1 >> 3u)) >= 32u ? 0u : ((r1) >> (((r1 >> 3u)) & 31u)));
    return __h18_call_0027f3d4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001af56c, 476)
// Capstone ARM full coverage (119 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_001af56c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_001af56c");
extern "C" u32 __h18_lift_001af56c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r5 = r0;
    r8 = r1;
    r7 = r2;
    r4 = r3;
    r0 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    s[16] = s[0];
    r6 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_002888dc(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x65u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r10 = 0x6fu;
    r11 = 0x6au;
    r3 = r7;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r4);
    if (Z) { goto L_001af684; }
    r2 = 0x10u;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x95u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = r9;
    r0 = __h18_call_00223fc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x13cu);
    if (Z) { goto L_001af644; }
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x6du;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0x97u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x91u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    goto L_001af67c;
L_001af644:;
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x96u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001af67c:;
    r5 = (~(0x0u));
    goto L_001af6e0;
L_001af684:;
    r2 = 0xfu;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r7;
    r2 = 0x90u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_00223fc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001af6dc; }
    r3 = r7;
    r2 = 0x91u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001af6dc:;
    r5 = 0xffu;
L_001af6e0:;
    r0 = r8;
    r0 = __h18_call_0028889c(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0xa4u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    sp = (sp) + (0xcu);
    r0 = (r1) + (r4);
    r1 = (r2) + (r7);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = r6;
    r1 = r5;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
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
    r0 = 0x2u;
    s[3] = 0x0u;
    s[2] = 0x3f0ccccdu;
    return __h18_call_002be77c(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0014c3e0, 480)
// Capstone ARM full coverage (120 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void engine_func_0014c3e0() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4010, 0xe1a04000, 0xe5d001f6, 0xe24dd010\n"
        ".word 0xe3500001, 0x1a000014, 0xe3a00000, 0xe1a01000\n"
        ".word 0xe1cd00f0, 0xe28d0008, 0xeb000dae, 0xe1cd00d8\n"
        ".word 0xe1cd00f0, 0xe59401c0, 0xe59411bc, 0xe1500001\n"
        ".word 0xaa000006, 0xe59411b8, 0xe1cd20d0, 0xe0810180\n"
        ".word 0xe1c020f0, 0xe59401c0, 0xe2800001, 0xe58401c0\n"
        ".word 0xe1a0100d, 0xe1a00004, 0xeb00005c, 0xe28dd010\n"
        ".word 0xe1a00004, 0xe8bd4010, 0xe1a00000, 0xe92d4070\n"
        ".word 0xe1a04000, 0xe2806f71, 0xe1a00006, 0xeb05dd8d\n"
        ".word 0xe59451d4, 0xe2840f75, 0xe1550000, 0x0a000008\n"
        ".word 0xe2451004, 0xe1a00005, 0xe8910022, 0xe2400004\n"
        ".word 0xe5911008, 0xe12fff31, 0xe2840f75, 0xe1550000\n"
        ".word 0x1afffff6, 0xe59451e0, 0xe2840e1e, 0xe1550000\n"
        ".word 0x0a000008, 0xe2451004, 0xe1a00005, 0xe8910022\n"
        ".word 0xe2400004, 0xe591100c, 0xe12fff31, 0xe2840e1e\n"
        ".word 0xe1550000, 0x1afffff6, 0xe59f00dc, 0xeb00129c\n"
        ".word 0xe320f000, 0xe320f000, 0xeb05bb4a, 0xe320f000\n"
        ".word 0xe320f000, 0xeb001238, 0xe320f000, 0xe320f000\n"
        ".word 0xeb05bb2d, 0xe320f000, 0xe320f000, 0xeb001232\n"
        ".word 0xe59451e0, 0xe2840e1e, 0xe1550000, 0x0a000008\n"
        ".word 0xe2451004, 0xe1a00005, 0xe8910022, 0xe2400004\n"
        ".word 0xe5911008, 0xe12fff31, 0xe2840e1e, 0xe1550000\n"
        ".word 0x1afffff6, 0xe320f000, 0xeb05bb68, 0xe320f000\n"
        ".word 0xe320f000, 0xeb001270, 0xe320f000, 0xe320f000\n"
        ".word 0xeb00124e, 0xe320f000, 0xe320f000, 0xeb05bb3f\n"
        ".word 0xe320f000, 0xe320f000, 0xeb00133e, 0xe59451d4\n"
        ".word 0xe2840f75, 0xe1550000, 0x0a000008, 0xe2451004\n"
        ".word 0xe1a00005, 0xe8910022, 0xe2400004, 0xe591100c\n"
        ".word 0xe12fff31, 0xe2840f75, 0xe1550000, 0x1afffff6\n"
        ".word 0xe1a00006, 0xe8bd4070, 0xea05dd19, 0x004ea168\n"
    );
}

// DECOMP_FUNC(0x0021bb08, 508)
// Capstone ARM full coverage (127 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void script_vm_func_0021bb08() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d41f0, 0xe1a04000, 0xe1a07001, 0xe3a06000\n"
        ".word 0xeb00cf32, 0xe3500000, 0xda00001a, 0xe1a00006\n"
        ".word 0xeb00cf1e, 0xe1a05000, 0xe1d002f0, 0xe3700001\n"
        ".word 0x0a000014, 0xe1500004, 0x1a00000d, 0xe1d502f2\n"
        ".word 0xe3500000, 0x0a00000f, 0xeb029414, 0xe3500000\n"
        ".word 0xe320f000, 0x1a00000b, 0xe3a02001, 0xe1d502f2\n"
        ".word 0xe1a01002, 0xeb01b794, 0xe320f000, 0xe320f000\n"
        ".word 0xea000004, 0xe2866001, 0xeb00cf18, 0xe1500006\n"
        ".word 0xe320f000, 0xcaffffe4, 0xe320f000, 0xeb029be0\n"
        ".word 0xe5d00003, 0xe59f5158, 0xe2400006, 0xe3500005\n"
        ".word 0x379ff100, 0xea000014, 0x0021bbc4, 0x0021bbc4\n"
        ".word 0x0021bbe4, 0x0021bbe4, 0x0021bbe4, 0xe3a02001\n"
        ".word 0xe1a01002, 0xe1a00005, 0xeb01b77b, 0xe3a02001\n"
        ".word 0xe3a01000, 0xe3a00f89, 0xea00003f, 0xe3a02001\n"
        ".word 0xe1a01002, 0xe3a00f89, 0xeb01b773, 0xe3a02001\n"
        ".word 0xe3a01000, 0xe1a00005, 0xea000037, 0xe2440019\n"
        ".word 0xe3500005, 0x9a000013, 0xe3540066, 0x0a000011\n"
        ".word 0xe3a02001, 0xe3a01000, 0xe1a00005, 0xeb01b766\n"
        ".word 0xe59f50d0, 0xe244001f, 0xe3500004, 0xe2856e1d\n"
        ".word 0x9a00000f, 0xe3540067, 0xe3a02001, 0x0a000013\n"
        ".word 0xe3a01000, 0xe3a00f89, 0xeb01b75b, 0xe3540015\n"
        ".word 0x0a00001a, 0xea000010, 0xe3a02001, 0xe1a01002\n"
        ".word 0xe1a00005, 0xeb01b754, 0xe320f000, 0xe320f000\n"
        ".word 0xeaffffea, 0xe3a02001, 0xe1a01002, 0xe3a00f89\n"
        ".word 0xeb01b74d, 0xe320f000, 0xe320f000, 0xeaffffee\n"
        ".word 0xe3a01001, 0xe3a00f89, 0xeb01b747, 0xe3a02001\n"
        ".word 0xe3a01000, 0xe1a00005, 0xeb01b743, 0xe3540016\n"
        ".word 0x03a02001, 0x01a01002, 0x0a000006, 0xea000003\n"
        ".word 0xe3a02001, 0xe1a01002, 0xe1a00005, 0xeb01b73a\n"
        ".word 0xe3a02001, 0xe3a01000, 0xe1a00006, 0xeb01b736\n"
        ".word 0xe1a01007, 0xe1a00004, 0xe8bd41f0, 0xe3a02001\n"
        ".word 0xea068380, 0x00000223, 0x00000295\n"
    );
}

// DECOMP_FUNC(0x002390e4, 508)
// Capstone ARM full coverage (127 instructions); raw bytes only, no terminal-return claim.
extern "C" u32 __h18_lift_002390e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390e4");
extern "C" u32 __h18_lift_002390e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r6 = 0x4e62a8u;
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r8 = 0x4656d0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002391b4; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239190; }
    r0 = _cfg_rd8((r4 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239138; }
    r0 = r4;
    r3 = (r4) + (0x21cu);
    r2 = (r4) + (0x1fcu);
    r1 = 0x0u;
    r0 = __h18_call_00239564(r0, r1, r2, r3);
L_00239138:;
    r0 = _cfg_rd8((r4 + 0xbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239158; }
    r0 = r4;
    r3 = (r4) + (0x3ccu);
    r2 = (r4) + (0x3acu);
    r1 = 0x1u;
    r0 = __h18_call_00239564(r0, r1, r2, r3);
L_00239158:;
    r0 = _cfg_rd8(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239190; }
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x14u;
    r2 = 0x96u;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00239098(r0, r1, r2, r3);
L_00239190:;
    r0 = 0x5u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = r3;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002391b4:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x1fcu), r5);
    _cfg_wr32((r4 + 0x200u), r5);
    _cfg_wr32((r4 + 0x204u), r5);
    _cfg_wr32((r4 + 0x208u), r5);
    _cfg_wr32((r4 + 0x20cu), r5);
    _cfg_wr32((r4 + 0x210u), r5);
    _cfg_wr32((r4 + 0x214u), r5);
    _cfg_wr32((r4 + 0x218u), r5);
    _cfg_wr32((r4 + 0x3acu), r5);
    _cfg_wr32((r4 + 0x3b0u), r5);
    _cfg_wr32((r4 + 0x3b4u), r5);
    _cfg_wr32((r4 + 0x3b8u), r5);
    _cfg_wr32((r4 + 0x3bcu), r5);
    _cfg_wr32((r4 + 0x3c0u), r5);
    _cfg_wr32((r4 + 0x3c4u), r5);
    r1 = 0x18cu;
    r0 = (r4) + (0x21cu);
    _cfg_wr32((r4 + 0x3c8u), r5);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x18cu;
    r0 = (r4) + (0x3ccu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x55cu), r5);
    r1 = 0x318u;
    r0 = (r0) + (0x164u);
    _cfg_wr32((r4 + 0x560u), r5);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x4e62b4u;
    r9 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239250; }
    r0 = _cfg_rd32((r4 + 0x3a8u));
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x3u), r5);
L_00239250:;
    r0 = r9;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x4e62b4u;
    r9 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023927c; }
    r0 = _cfg_rd32((r4 + 0x558u));
    r0 = __h18_call_00239b84(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x4u), r5);
L_0023927c:;
    r0 = r9;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x6262u;
    r1 = 0x1fcu;
    r12 = 0x6767u;
    r2 = 0x3acu;
    r3 = (r1) + (0x360u);
    _cfg_wr16((r1 + r4), r0);
    _cfg_wr16((r2 + r4), r0);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr16((r3 + r4), r12);
    if (!Z) { goto L_002392b8; }
    r0 = 0x0u;
    r0 = __h18_call_0024f07c(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x1u), r5);
L_002392b8:;
    _cfg_wr8(r8, r5);
    sp = (sp) + (0xcu);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0015f0b8, 512)
// Capstone ARM full coverage (128 instructions); raw bytes only, no terminal-return claim.
extern "C" __attribute__((naked)) void engine_func_0015f0b8() {
    asm volatile(
        ".arm\n"
        ".word 0xe92d4ff8, 0xe1a04000, 0xe2800070, 0xe1a08000\n"
        ".word 0xeb059276, 0xe5d4006f, 0xe3a09001, 0xe3a07000\n"
        ".word 0xe3500000, 0x0a00002e, 0xe5940000, 0xe20010ff\n"
        ".word 0xe59f01c4, 0xeb000071, 0xe5942030, 0xe3520000\n"
        ".word 0x0a000003, 0xe5d20011, 0xe3500004, 0x01c473b4\n"
        ".word 0x0a000007, 0xe1d403f4, 0xe3500000, 0xda000004\n"
        ".word 0xe5940000, 0xe20010ff, 0xe59f018c, 0xeb0000d1\n"
        ".word 0xe1c493b4, 0xe1c473b6, 0xe5940030, 0xe3a02003\n"
        ".word 0xe3500000, 0x0a00000a, 0xe5d01011, 0xe3510004\n"
        ".word 0x0a000001, 0xe5840030, 0xea000007, 0xe5903014\n"
        ".word 0xe1a01000, 0xe1a00003, 0xee077fba, 0xe5c12011\n"
        ".word 0xeafffff2, 0xe5840030, 0xea000008, 0xe5901014\n"
        ".word 0xe3510000, 0x0a000002, 0xe5d13011, 0xe3530004\n"
        ".word 0x0a000029, 0xe1a00001, 0xe3500000, 0x1afffff6\n"
        ".word 0xe5c4706f, 0xe1d403f4, 0xe5945030, 0xe1a06000\n"
        ".word 0xe3500000, 0x13550000, 0x15955014, 0x12400001\n"
        ".word 0x1afffffa, 0xe3560005, 0xb3a0a002, 0xaa000017\n"
        ".word 0xe3550000, 0x0a000012, 0xe1d403b4, 0xe3500000\n"
        ".word 0x0a00001a, 0xe5940000, 0xe1d433f6, 0xe1a02005\n"
        ".word 0xe20010ff, 0xe59f00c0, 0xeb000044, 0xe1d403b6\n"
        ".word 0xe2800001, 0xe6bf0070, 0xe3500004, 0xe1c403b6\n"
        ".word 0xa1c473b6, 0xe1d403b4, 0xe5955014, 0xe2800001\n"
        ".word 0xe1c403b4, 0xe2866001, 0xe3560005, 0xbaffffe7\n"
        ".word 0xe1a00008, 0xe8bd4ff8, 0xea0591fb, 0xe5913014\n"
        ".word 0xe5803014, 0xee077fba, 0xe5c12011, 0xeaffffd1\n"
        ".word 0xe1c473b6, 0xe5940000, 0xe20010ff, 0xe59f0058\n"
        ".word 0xeb000016, 0xe5c5a011, 0xe1d411be, 0xe284001e\n"
        ".word 0xe1a01e01, 0xe15a0f21, 0x1a000004, 0xe5d4106e\n"
        ".word 0xe3510000, 0x05951008, 0x03510000, 0x15c4906e\n"
        ".word 0xe1d000b0, 0xe1a02005, 0xe1cd00b0, 0xe5940000\n"
        ".word 0xe59d3000, 0xe20010ff, 0xe59f000c, 0xeb00009a\n"
        ".word 0xe320f000, 0xe320f000, 0xeaffffd5, 0x004e6f64\n"
    );
}
