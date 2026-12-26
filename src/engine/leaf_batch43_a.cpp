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

extern "C" u32 __h18_call_00148dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00148dec"); // 0x00148dec
extern "C" u32 __h18_call_001492a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001492a4"); // 0x001492a4
extern "C" u32 __h18_call_00149ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149ae8"); // 0x00149ae8
extern "C" u32 __h18_call_0014ad08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ad08"); // 0x0014ad08
extern "C" u32 __h18_call_00152eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152eb8"); // 0x00152eb8
extern "C" u32 __h18_call_00152f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152f5c"); // 0x00152f5c
extern "C" u32 __h18_call_00236240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236240"); // 0x00236240
extern "C" u32 __h18_call_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14"); // 0x0023de14
extern "C" u32 __h18_call_00292bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292bb8"); // 0x00292bb8
extern "C" u32 __h18_call_00292c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292c04"); // 0x00292c04
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00293c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00293c2c"); // 0x00293c2c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a3494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a3494"); // 0x002a3494
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_003fcba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fcba4"); // 0x003fcba4
extern "C" u32 __h18_call_003fccc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fccc4"); // 0x003fccc4
extern "C" u32 __h18_call_003fd12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fd12c"); // 0x003fd12c


extern "C" u32 __h18_call_001a94fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a94fc"); // 0x001a94fc
extern "C" u32 __h18_call_0022c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c1cc"); // 0x0022c1cc
extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0025bcc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bcc4"); // 0x0025bcc4
extern "C" u32 __h18_call_0025bcf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bcf0"); // 0x0025bcf0
extern "C" u32 __h18_call_0025bd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd1c"); // 0x0025bd1c
extern "C" u32 __h18_call_0025bd48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd48"); // 0x0025bd48
extern "C" u32 __h18_call_0025bd6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd6c"); // 0x0025bd6c
extern "C" u32 __h18_call_0025ccb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025ccb8"); // 0x0025ccb8
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_003fabcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fabcc"); // 0x003fabcc


extern "C" u32 __h18_call_0011cfa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011cfa4"); // 0x0011cfa4
extern "C" u32 __h18_call_00207554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207554"); // 0x00207554
extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002465c0"); // 0x002465c0
extern "C" u32 __h18_call_0024ba9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024ba9c"); // 0x0024ba9c
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b34"); // 0x002b7b34
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_00337d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00337d98"); // 0x00337d98


extern "C" u32 __h18_call_00207554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207554"); // 0x00207554
extern "C" u32 __h18_call_00208ce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Map_Field3DManager"); // 0x00208ce8
extern "C" u32 __h18_call_0022ec04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022ec04"); // 0x0022ec04
extern "C" u32 __h18_call_0022f364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022f364"); // 0x0022f364
extern "C" u32 __h18_call_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230e54"); // 0x00230e54
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_0023347c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023347c"); // 0x0023347c
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024afec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024afec"); // 0x0024afec
extern "C" u32 __h18_call_0024b804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024b804"); // 0x0024b804
extern "C" u32 __h18_call_0024b874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024b874"); // 0x0024b874
extern "C" u32 __h18_call_0024b990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024b990"); // 0x0024b990
extern "C" u32 __h18_call_0024b9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024b9d0"); // 0x0024b9d0
extern "C" u32 __h18_call_0024ba44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024ba44"); // 0x0024ba44
extern "C" u32 __h18_call_0025cc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0025cc14"); // 0x0025cc14
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_0031d624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031d624"); // 0x0031d624
extern "C" u32 __h18_call_0037377c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037377c"); // 0x0037377c
extern "C" u32 __h18_call_003a09bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a09bc"); // 0x003a09bc
extern "C" u32 __h18_call_003e608c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e608c"); // 0x003e608c


extern "C" u32 __h18_call_0013dba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013dba8"); // 0x0013dba8
extern "C" u32 __h18_call_0013e270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013e270"); // 0x0013e270
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001ab900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ab900"); // 0x001ab900
extern "C" u32 __h18_call_001b4374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b4374"); // 0x001b4374
extern "C" u32 __h18_call_0020d660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020d660"); // 0x0020d660
extern "C" u32 __h18_call_0021a0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a0a8"); // 0x0021a0a8
extern "C" u32 __h18_call_0021df5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021df5c"); // 0x0021df5c
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_00231f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f6c"); // 0x00231f6c
extern "C" u32 __h18_call_002327c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327c4"); // 0x002327c4
extern "C" u32 __h18_call_002327d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327d8"); // 0x002327d8
extern "C" u32 __h18_call_002327ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327ec"); // 0x002327ec
extern "C" u32 __h18_call_002335c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002335c0"); // 0x002335c0
extern "C" u32 __h18_call_0024f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f248"); // 0x0024f248
extern "C" u32 __h18_call_0024fa94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024fa94"); // 0x0024fa94
extern "C" u32 __h18_call_0024faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024faa4"); // 0x0024faa4
extern "C" u32 __h18_call_00250b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250b4c"); // 0x00250b4c
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
extern "C" u32 __h18_call_00256ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00256ed8"); // 0x00256ed8
extern "C" u32 __h18_call_00256f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256f18"); // 0x00256f18
extern "C" u32 __h18_call_00256ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256ffc"); // 0x00256ffc
extern "C" u32 __h18_call_002571c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002571c8"); // 0x002571c8
extern "C" u32 __h18_call_00257554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257554"); // 0x00257554
extern "C" u32 __h18_call_0025b968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b968"); // 0x0025b968
extern "C" u32 __h18_call_0025b978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b978"); // 0x0025b978
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_00269768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269768"); // 0x00269768
extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_00273a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a78"); // 0x00273a78
extern "C" u32 __h18_call_00273a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a98"); // 0x00273a98
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_00276ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276ba4"); // 0x00276ba4
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_0027fd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fd08"); // 0x0027fd08
extern "C" u32 __h18_call_0027fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fe84"); // 0x0027fe84
extern "C" u32 __h18_call_0027ff10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ff10"); // 0x0027ff10
extern "C" u32 __h18_call_002805d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002805d4"); // 0x002805d4
extern "C" u32 __h18_call_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028075c"); // 0x0028075c
extern "C" u32 __h18_call_00280bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280bf8"); // 0x00280bf8
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_002891e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002891e0"); // 0x002891e0
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ac0"); // 0x00289ac0
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_00289fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289fdc"); // 0x00289fdc
extern "C" u32 __h18_call_0028a04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a04c"); // 0x0028a04c
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init"); // 0x0028c2a8
extern "C" u32 __h18_call_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028cbd0"); // 0x0028cbd0
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c"); // 0x0028df0c
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetDisplayMode"); // 0x00292f44
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
extern "C" u32 __h18_call_002a3788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3788"); // 0x002a3788
extern "C" u32 __h18_call_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4"); // 0x002a37a4
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b0204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0204"); // 0x002b0204
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b9438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b9438"); // 0x002b9438
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002cb854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cb854"); // 0x002cb854
extern "C" u32 __h18_call_002d85a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d85a4"); // 0x002d85a4
extern "C" u32 __h18_call_002e0328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0328"); // 0x002e0328
extern "C" u32 __h18_call_002e1fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e1fb4"); // 0x002e1fb4
extern "C" u32 __h18_call_002eb72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eb72c"); // 0x002eb72c
extern "C" u32 __h18_call_002f5988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f5988"); // 0x002f5988
extern "C" u32 __h18_call_002f8174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f8174"); // 0x002f8174
extern "C" u32 __h18_call_0031bfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031bfcc"); // 0x0031bfcc
extern "C" u32 __h18_call_0031ecb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031ecb0"); // 0x0031ecb0
extern "C" u32 __h18_call_0033c7f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c7f0"); // 0x0033c7f0
extern "C" u32 __h18_call_0039f858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039f858"); // 0x0039f858
extern "C" u32 __h18_call_0039fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0039fd54"); // 0x0039fd54


extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_0034f0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f0a8"); // 0x0034f0a8
extern "C" u32 __h18_call_00351d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d48"); // 0x00351d48


extern "C" u32 __h18_call_00225e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225e50"); // 0x00225e50
extern "C" u32 __h18_call_00256020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256020"); // 0x00256020
extern "C" u32 __h18_call_0033b6e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b6e0"); // 0x0033b6e0
extern "C" u32 __h18_call_003face0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003face0"); // 0x003face0
extern "C" u32 __h18_call_003fb4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb4ec"); // 0x003fb4ec


extern "C" u32 __h18_call_0023088c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023088c"); // 0x0023088c
extern "C" u32 __h18_call_0026e8a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0026e8a0"); // 0x0026e8a0
extern "C" u32 __h18_call_00295ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00295ea8"); // 0x00295ea8
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_003a6598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a6598"); // 0x003a6598


extern "C" u32 __h18_call_001b42ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001b42ec"); // 0x001b42ec
extern "C" u32 __h18_call_00246ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00246ab0"); // 0x00246ab0
extern "C" u32 __h18_call_00250eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250eb4"); // 0x00250eb4
extern "C" u32 __h18_call_00250ed0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250ed0"); // 0x00250ed0
extern "C" u32 __h18_call_00250ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250ee0"); // 0x00250ee0
extern "C" u32 __h18_call_00250eec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250eec"); // 0x00250eec
extern "C" u32 __h18_call_00250efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250efc"); // 0x00250efc
extern "C" u32 __h18_call_00250f08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250f08"); // 0x00250f08
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_00395774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395774"); // 0x00395774
extern "C" u32 __h18_call_00396090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396090"); // 0x00396090
extern "C" u32 __h18_call_00396490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396490"); // 0x00396490


extern "C" u32 __h18_call_001a1538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a1538"); // 0x001a1538
extern "C" u32 __h18_call_00221c60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00221c60"); // 0x00221c60
extern "C" u32 __h18_call_002253c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002253c8"); // 0x002253c8
extern "C" u32 __h18_call_00237f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f34"); // 0x00237f34
extern "C" u32 __h18_call_00237f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f9c"); // 0x00237f9c
extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238990"); // 0x00238990
extern "C" u32 __h18_call_00238be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238be8"); // 0x00238be8
extern "C" u32 __h18_call_00250fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250fb4"); // 0x00250fb4
extern "C" u32 __h18_call_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250fc4"); // 0x00250fc4
extern "C" u32 __h18_call_00251100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00251100"); // 0x00251100
extern "C" u32 __h18_call_002544fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002544fc"); // 0x002544fc
extern "C" u32 __h18_call_00254514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254514"); // 0x00254514
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282e54"); // 0x00282e54
extern "C" u32 __h18_call_00287ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287ab4"); // 0x00287ab4
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c"); // 0x0028df0c
extern "C" u32 __h18_call_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028df3c"); // 0x0028df3c
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028efe0"); // 0x0028efe0
extern "C" u32 __h18_call_00290374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290374"); // 0x00290374
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00295780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295780"); // 0x00295780
extern "C" u32 __h18_call_00295798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295798"); // 0x00295798
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002959c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlTalkBustUp_func_002959c4"); // 0x002959c4
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_0029b310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029b310"); // 0x0029b310
extern "C" u32 __h18_call_0029bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_Init"); // 0x0029bc38
extern "C" u32 __h18_call_0029be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029be68"); // 0x0029be68
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_002b492c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b492c"); // 0x002b492c
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9100"); // 0x002b9100
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c684c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c684c"); // 0x002c684c
extern "C" u32 __h18_call_002cde7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cde7c"); // 0x002cde7c
extern "C" u32 __h18_call_002d652c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d652c"); // 0x002d652c
extern "C" u32 __h18_call_002e43f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e43f0"); // 0x002e43f0
extern "C" u32 __h18_call_002f25a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f25a4"); // 0x002f25a4
extern "C" u32 __h18_call_00333c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333c6c"); // 0x00333c6c
extern "C" u32 __h18_call_00333d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333d2c"); // 0x00333d2c
extern "C" u32 __h18_call_00333da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333da8"); // 0x00333da8
extern "C" u32 __h18_call_00348ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348ae4"); // 0x00348ae4
extern "C" u32 __h18_call_00348c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00348c74"); // 0x00348c74
extern "C" u32 __h18_call_003490e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003490e0"); // 0x003490e0
extern "C" u32 __h18_call_0035cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035cd04"); // 0x0035cd04
extern "C" u32 __h18_call_0035e9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e9bc"); // 0x0035e9bc
extern "C" u32 __h18_call_0035e9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e9fc"); // 0x0035e9fc



extern "C" u32 __h18_call_0012f4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f4d0"); // 0x0012f4d0
extern "C" u32 __h18_call_0012f4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f4ec"); // 0x0012f4ec
extern "C" u32 __h18_call_00130244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00130244"); // 0x00130244
extern "C" u32 __h18_call_00130d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130d74"); // 0x00130d74
extern "C" u32 __h18_call_0014d4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d4c0"); // 0x0014d4c0
extern "C" u32 __h18_call_001a1538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a1538"); // 0x001a1538
extern "C" u32 __h18_call_00230d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230d24"); // 0x00230d24
extern "C" u32 __h18_call_00230db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230db0"); // 0x00230db0
extern "C" u32 __h18_call_00230f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230f98"); // 0x00230f98
extern "C" u32 __h18_call_00231ec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231ec0"); // 0x00231ec0
extern "C" u32 __h18_call_00231f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f44"); // 0x00231f44
extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_00231f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f6c"); // 0x00231f6c
extern "C" u32 __h18_call_00231f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231f80"); // 0x00231f80
extern "C" u32 __h18_call_002326e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002326e8"); // 0x002326e8
extern "C" u32 __h18_call_002327c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327c4"); // 0x002327c4
extern "C" u32 __h18_call_002327d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327d8"); // 0x002327d8
extern "C" u32 __h18_call_002327ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327ec"); // 0x002327ec
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794"); // 0x00235794
extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_002364e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364e8"); // 0x002364e8
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c1cc"); // 0x0024c1cc
extern "C" u32 __h18_call_002544fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002544fc"); // 0x002544fc
extern "C" u32 __h18_call_00254514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254514"); // 0x00254514
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b920"); // 0x0025b920
extern "C" u32 __h18_call_0025cd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025cd64"); // 0x0025cd64
extern "C" u32 __h18_call_0026c6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c6d0"); // 0x0026c6d0
extern "C" u32 __h18_call_0026c8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c8c0"); // 0x0026c8c0
extern "C" u32 __h18_call_0028686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028686c"); // 0x0028686c
extern "C" u32 __h18_call_002874e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002874e4"); // 0x002874e4
extern "C" u32 __h18_call_00287ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287ab4"); // 0x00287ab4
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00288774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288774"); // 0x00288774
extern "C" u32 __h18_call_002891e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002891e0"); // 0x002891e0
extern "C" u32 __h18_call_002892a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002892a0"); // 0x002892a0
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c"); // 0x0028df0c
extern "C" u32 __h18_call_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028df3c"); // 0x0028df3c
extern "C" u32 __h18_call_0028fde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028fde0"); // 0x0028fde0
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00291c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291c3c"); // 0x00291c3c
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029cedc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029cedc"); // 0x0029cedc
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7fc4"); // 0x002a7fc4
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b3b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b3b6c"); // 0x002b3b6c
extern "C" u32 __h18_call_002b4fe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4fe4"); // 0x002b4fe4
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b85bc"); // 0x002b85bc
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002ed404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ed404"); // 0x002ed404
extern "C" u32 __h18_call_002f61a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f61a4"); // 0x002f61a4
extern "C" u32 __h18_call_00348dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348dd4"); // 0x00348dd4
extern "C" u32 __h18_call_00383884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00383884"); // 0x00383884
extern "C" u32 __h18_call_00399c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00399c58"); // 0x00399c58
extern "C" u32 __h18_call_00399c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00399c6c"); // 0x00399c6c
extern "C" u32 __h18_call_00399cf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00399cf4"); // 0x00399cf4
extern "C" u32 __h18_call_0039b1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039b1b0"); // 0x0039b1b0
extern "C" u32 __h18_call_0039cff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039cff8"); // 0x0039cff8
extern "C" u32 __h18_call_0039d2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039d2ec"); // 0x0039d2ec
extern "C" u32 __h18_call_0039e788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039e788"); // 0x0039e788
extern "C" u32 __h18_call_0039ebe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039ebe8"); // 0x0039ebe8
extern "C" u32 __h18_call_0039f00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039f00c"); // 0x0039f00c
extern "C" u32 __h18_call_003bbbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bbbd8"); // 0x003bbbd8
extern "C" u32 __h18_call_003bbd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bbd1c"); // 0x003bbd1c
extern "C" u32 __h18_call_003e83c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e83c0"); // 0x003e83c0
extern "C" u32 __h18_call_003e8474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8474"); // 0x003e8474
extern "C" u32 __h18_call_003e84b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e84b8"); // 0x003e84b8
extern "C" u32 __h18_call_003e84c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e84c4"); // 0x003e84c4
extern "C" u32 __h18_call_003e84f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e84f0"); // 0x003e84f0
extern "C" u32 __h18_call_003e852c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e852c"); // 0x003e852c
extern "C" u32 __h18_call_003e8554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8554"); // 0x003e8554
extern "C" u32 __h18_call_003e8580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8580"); // 0x003e8580
extern "C" u32 __h18_call_003e8598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8598"); // 0x003e8598
extern "C" u32 __h18_call_003e85c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e85c4"); // 0x003e85c4
extern "C" u32 __h18_call_003e85ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e85ec"); // 0x003e85ec
extern "C" u32 __h18_call_003e8660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8660"); // 0x003e8660
extern "C" u32 __h18_call_003e8688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8688"); // 0x003e8688


// Batch 43 A: fully decoded ARM functions with explicit returns or unconditional terminal branches, preserved byte-for-byte.

// DECOMP_FUNC(0x00207ffc, 228)
extern "C" __attribute__((naked)) void script_vm_func_00207ffc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x4310, 0xe59f\n"
        ".hword 0x6063, 0xe3a0, 0x8b02, 0xed2d\n"
        ".hword 0xd098, 0xe24d, 0x1000, 0xe594\n"
        ".hword 0x8ac0, 0xed9f, 0x00f8, 0xe1d1\n"
        ".hword 0x000a, 0xe350, 0x006a, 0x0a00\n"
        ".hword 0x0006, 0xaa00, 0x0000, 0xe350\n"
        ".hword 0x8abb, 0xeddf, 0x500a, 0xe3a0\n"
        ".hword 0x0008, 0x0a00, 0x0001, 0xe350\n"
        ".hword 0x00b1, 0x1a00, 0x003d, 0xea00\n"
        ".hword 0x000b, 0xe350, 0x0097, 0x0a00\n"
        ".hword 0x0063, 0xe350, 0x0001, 0x03a0\n"
        ".hword 0x00ac, 0x0a00, 0x00aa, 0xea00\n"
        ".hword 0x02c0, 0xe59f, 0x0360, 0xe590\n"
        ".hword 0x0001, 0xe350, 0x001c, 0x0a00\n"
        ".hword 0x0028, 0xe591, 0x0000, 0xe350\n"
        ".hword 0x001d, 0x0a00, 0x102c, 0xe591\n"
        ".hword 0x2d07, 0xe3a0, 0x4f72, 0xeb01\n"
        ".hword 0x1000, 0xe594, 0x0010, 0xe581\n"
        ".hword 0x1001, 0xe3a0, 0x618c, 0xeb02\n"
        ".hword 0x0000, 0xe594, 0x0a48, 0xeeb0\n"
        ".hword 0x1000, 0xe3a0, 0x0010, 0xe590\n"
        ".hword 0x0008, 0xe590, 0x7669, 0xeb02\n"
        ".hword 0x0000, 0xe594, 0x0a48, 0xeeb0\n"
        ".hword 0x1000, 0xe3a0, 0x0010, 0xe590\n"
        ".hword 0x0008, 0xe590, 0xfc8e, 0xeb01\n"
        ".hword 0x0000, 0xe594, 0x10b4, 0xe1d0\n"
        ".hword 0x0013, 0xe351, 0x0033, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x50b8, 0xe1c0\n"
        ".hword 0x0089, 0xea00\n"
    );
};

// DECOMP_FUNC(0x0023a690, 228)
extern "C" u32 __h18_lift_0023a690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a690");
extern "C" u32 __h18_lift_0023a690(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r0;
L_0023a69c:;
    r0 = r4;
    r0 = __h18_call_0034f0a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0023a720; }
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = _cfg_rd32((r4 + 0x5cu));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0023a728; }
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = _cfg_rd32((r4 + 0x5cu));
    r12 = (r0) - (r1);
    r0 = _cfg_rd32((r4 + 0x58u));
    r2 = _cfg_rd32((r4 + 0x5cu));
    r1 = 0x0u;
    r2 = (r0) - (r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    if (!C || Z) { goto L_0023a714; }
L_0023a6e8:;
    r3 = _cfg_rd32((r4 + 0x5cu));
    r3 = (r3) + (r0);
    r3 = (r3) & (0x3u);
    r5 = (r3) + ((r3 << 2u));
    r3 = (r4) + ((r5 << 2u));
    r3 = _cfg_rd8((r3 + 0x18u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!C) { goto L_0023a6e8; }
L_0023a714:;
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_0023a728; }
    r0 = 0x1u;
L_0023a720:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0023a728:;
    /* nop/hint */
    r0 = __h18_call_00351d48(r0, r1, r2, r3);
    r2 = _cfg_rd32(r0);
    r1 = (~(0x0u));
    r0 = r1;
    r5 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0023a69c;
    return r0;
};

// DECOMP_FUNC(0x0029c56c, 228)
extern "C" u32 __h18_lift_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c");
extern "C" u32 __h18_lift_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = __h18_call_002a3494(r0, r1, r2, r3);
    r3 = (r0) + (0x18u);
    r2 = _cfg_rd32((r5 + 0xcu));
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = r0;
L_0029c590:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_0029c590; }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_0029c608; }
    r1 = (r0) + (0x4u);
    r3 = (r3) - (r1);
    lr = _cfg_asr32(r3, 2u);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029c608; }
    lr = (r3 << 29u); _cfg_logic_f(lr, N, Z);
    if (!N) { goto L_0029c5dc; }
    r5 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); r0 = (r0 + 0x4u); }
L_0029c5dc:;
    r3 = _cfg_asr32(r3, 3u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_0029c608; }
L_0029c5e4:;
    r5 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r5 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); r0 = (r0 + 0x4u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0029c5e4; }
L_0029c608:;
    r1 = _cfg_rd32((r12 + 0x1cu));
    _cfg_wr32((r12 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r2 + 0xcu), r0); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0029c640; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_0029c644; }
L_0029c640:;
    r0 = __h18_call_00152f5c(r0, r1, r2, r3);
L_0029c644:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00152eb8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003ad6f8, 228)
extern "C" u32 __h18_lift_003ad6f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ad6f8");
extern "C" u32 __h18_lift_003ad6f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x5a0u);
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ad71c; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_003ad71c:;
    r0 = _cfg_rd32((r5 + 0x598u));
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x198u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ad738; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_003ad738:;
    r0 = _cfg_rd32((r5 + 0x59cu));
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x19cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ad754; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_003ad754:;
    r0 = 0x0u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003ad7a8; }
L_003ad784:;
    r1 = r4;
    r0 = 0x1du;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003ad784; }
    r0 = 0x1du;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x1eu), r6);
L_003ad7a8:;
    r0 = _cfg_rd8((r5 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x1du), r6); }
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ad7d4; }
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002874e4(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x1cu), r6);
L_003ad7d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291be8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003a1594, 232)
extern "C" u32 __h18_lift_003a1594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a1594");
extern "C" u32 __h18_lift_003a1594(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x15000u);
    r4 = (r4) + (0xd20u);
    r7 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00295ea8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = 0x1fu;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r8 = (r7) + (0x10000u);
    r8 = (r8) + (0x5d00u);
    r4 = 0x0u;
    r0 = _cfg_rd16((r8 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a1634; }
L_003a15d0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x9d00u);
    r5 = _cfg_rd16((r0 + 0x1eu));
    r6 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1634; }
    r0 = r5;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1638; }
    r0 = _cfg_rd16((sp + 0x2u));
    r2 = 0x0u;
    r1 = r6;
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    r0 = (((r0 << 10u)) >= 32u ? 0u : ((r0) << (((r0 << 10u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = sp;
    _cfg_wr16(sp, r5);
    r0 = __h18_call_0023088c(r0, r1, r2, r3);
L_003a1624:;
    r0 = _cfg_rd16((r8 + 0x1cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a15d0; }
L_003a1634:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003a1638:;
    r0 = r5;
    r0 = __h18_call_003a6598(r0, r1, r2, r3);
    r0 = (r0) * (r6);
    /* nop/hint */
    r0 = __h18_call_0026e8a0(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x2u));
    r2 = 0x0u;
    r1 = (0x0u) - (r6);
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    r0 = (((r0 << 10u)) >= 32u ? 0u : ((r0) << (((r0 << 10u)) & 31u)));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = sp;
    _cfg_wr16(sp, r5);
    r0 = __h18_call_0023088c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a1624;
    return r0;
};

// DECOMP_FUNC(0x0020718c, 244)
extern "C" u32 __h18_lift_0020718c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020718c");
extern "C" u32 __h18_lift_0020718c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002071b8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020721c; }
    goto L_00207218;
L_002071b8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0020722c; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x5u));
    r1 = _cfg_rd8((r6 + 0x5u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0020721c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00207220; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_0020721c; }
L_00207218:;
    r0 = 0x1u;
L_0020721c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00207220:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00207234; }
L_0020722c:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00207234:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0020721c; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0025cd64(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003e2594, 244)
extern "C" __attribute__((naked)) void engine_func_003e2594() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0x0102, 0xe081\n"
        ".hword 0xd004, 0xe24d, 0xa000, 0xe3e0\n"
        ".hword 0xb000, 0xe3a0, 0x7008, 0xe590\n"
        ".hword 0x0038, 0xe597, 0x1030, 0xe597\n"
        ".hword 0x9007, 0xe080, 0x0010, 0xe59d\n"
        ".hword 0x8007, 0xe081, 0x8332, 0xebfb\n"
        ".hword 0x0000, 0xe58d, 0x0034, 0xe597\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0013, 0xda00, 0x5184, 0xe088\n"
        ".hword 0x2000, 0xe59d, 0x0000, 0xe595\n"
        ".hword 0x6009, 0xe080, 0x0010, 0xe59d\n"
        ".hword 0x1006, 0xe1a0, 0x4800, 0xebfb\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0005, 0x1a00, 0x0000, 0xe59d\n"
        ".hword 0x00d0, 0xe196, 0x0000, 0xe350\n"
        ".hword 0x000a, 0x0a00, 0x002e, 0xe350\n"
        ".hword 0x0008, 0x0a00, 0x0034, 0xe597\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe150\n"
        ".hword 0xffeb, 0xcaff, 0x0004, 0xe59d\n"
        ".hword 0xa000, 0xe580, 0xb004, 0xe5c0\n"
        ".hword 0xd014, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x0004, 0xe595, 0xa070, 0xe6ff\n"
        ".hword 0x0088, 0xe35a, 0xa000, 0xa3e0\n"
        ".hword 0xfff5, 0xaaff, 0x0078, 0xe35a\n"
        ".hword 0x000a, 0xe1a0, 0xb004, 0xa3a0\n"
        ".hword 0xa078, 0xa240, 0xfff0, 0xaaff\n"
        ".hword 0x0070, 0xe35a, 0xb003, 0xa3a0\n"
        ".hword 0xa070, 0xa240, 0xffec, 0xaaff\n"
        ".hword 0x0010, 0xe35a, 0xb002, 0xa3a0\n"
        ".hword 0xa010, 0xa240, 0xb001, 0xb3a0\n"
        ".hword 0xffe7, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0022e7dc, 248)
extern "C" u32 __h18_lift_0022e7dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e7dc");
extern "C" u32 __h18_lift_0022e7dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd32((r4 + 0x860u));
    r5 = (r4) + (0x860u);
    r1 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r1);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x880u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { r7 = (r1) + (0x1u); }
    if (!Z) { r7 = (r1) + (0x2u); }
    r1 = (r0) + ((r0 << 11u));
    r2 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r2);
    r1 = (r4) + ((r1 << 1u));
    r0 = (r4) + ((r0 << 2u));
    r6 = (r1) + (0xc00u);
    r0 = (r0) + (0x880u);
    r6 = (r6) + (0x94u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r6 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0022e89c; }
    r0 = r6;
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r2 = _cfg_rd16(r6);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00230db0(r0, r1, r2, r3);
    r5 = r0;
L_0022e874:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x68u);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r4 = (r4) + (0x870u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0022e89c:;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_0022e8b8; }
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x63u; }
L_0022e8b8:;
    r5 = r0;
    r1 = _cfg_rd16(r6);
    r0 = r4;
    r0 = __h18_call_00230d24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) - (0x1u); }
    goto L_0022e874;
    return r0;
};

// DECOMP_FUNC(0x00298ae4, 248)
extern "C" u32 __h18_lift_00298ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298ae4");
extern "C" u32 __h18_lift_00298ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298b54; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r12 = 0x1u;
    r1 = 0x3u;
    r3 = (((r2 << 21u)) >= 32u ? 0u : ((r3) << (((r2 << 21u)) & 31u)));
    (void)_cfg_sub_f(r12, (r3 >> 30u), N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, (r3 >> 30u), N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r0 + 0x23u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00298bd0; }
    r0 = (((r2 << 23u)) >= 32u ? 0u : ((r0) << (((r2 << 23u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 28u), N, Z, C, V);
    if (!Z) { r1 = 0x8u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { goto L_00298b5c; }
    r2 = 0x1u;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_0026c6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00298b54; }
L_00298b4c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00298b54:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00298b5c:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = (~(0x0u));
    goto L_00298b78;
L_00298b70:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00298b98; }
L_00298b78:;
    r3 = 0x1u;
    r2 = r6;
    r1 = (~(0x0u));
    r0 = r7;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00298bbc;
L_00298b98:;
    r1 = (r5) + (r4);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00298bbc; }
    r3 = 0x1u;
    r2 = r6;
    r0 = r7;
    r0 = __h18_call_0026c8c0(r0, r1, r2, r3);
L_00298bbc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00298b4c; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00298b70; }
L_00298bd0:;
    (void)_cfg_sub_f(r6, 0x8cu, N, Z, C, V);
    if (!Z) { goto L_00298b54; }
    goto L_00298b4c;
    return r0;
};

// DECOMP_FUNC(0x00232c00, 252)
extern "C" u32 __h18_lift_00232c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00232c00");
extern "C" u32 __h18_lift_00232c00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    if (N == V) { goto L_00232c70; }
L_00232c20:;
    r0 = (r4) + ((r5 << 2u));
    r1 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232c48; }
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232c5c; }
    r5 = (r5) + (0x2u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00232c20; }
L_00232c48:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232c64; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00232c94; }
    goto L_00232cdc;
L_00232c5c:;
    r5 = (r5) + (0x1u);
    goto L_00232c48;
L_00232c64:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00232c78; }
L_00232c70:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00232c78:;
    r0 = 0x80u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00395774(r0, r1, r2, r3); }
L_00232c8c:;
    r1 = (r4) + ((r5 << 2u));
    _cfg_wr32((r1 + 0x18u), r0);
L_00232c94:;
    r5 = (r4) + ((r5 << 2u));
    r1 = r6;
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_00396090(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x68u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x18u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00232cdc:;
    r0 = 0x9cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00396490(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00232c8c;
    return r0;
};

// DECOMP_FUNC(0x0035e7b8, 280)
extern "C" u32 __h18_lift_0035e7b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e7b8");
extern "C" u32 __h18_lift_0035e7b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32((r1 + 0x4u));
L_0035e7d0:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, r6, N, Z, C, V); }
    if (!Z) { goto L_0035e7e4; }
    r0 = 0x1u;
L_0035e7e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035e7e4:;
    r2 = _cfg_rd16((r0 + 0x8u));
    r1 = _cfg_rd16((r4 + 0x8u));
    r9 = _cfg_rd16((r0 + 0xau));
    r7 = _cfg_rd16((r4 + 0xau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0035e840; }
    (void)_cfg_sub_f(r9, r7, N, Z, C, V);
    if (C && !Z) { goto L_0035e834; }
L_0035e804:;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x4u), r7);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r2, r1);
    r3 = _cfg_rd32((r5 + 0x8u));
    r1 = r0;
    r2 = 0x1u;
    r0 = r3;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    goto L_0035e7d0;
L_0035e834:;
    r1 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r1);
    goto L_0035e8ac;
L_0035e840:;
    /* nop/hint */
    if (C && !Z) { goto L_0035e8b4; }
    (void)_cfg_sub_f(r9, r1, N, Z, C, V);
    if (!C) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!C) { goto L_0035e7d0; }
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r9, r7, N, Z, C, V);
    _cfg_wr16((r0 + 0xau), r1);
    if (!C || Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!C || Z) { goto L_0035e7d0; }
    r1 = 0x1u;
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_0035e898; }
    r1 = _cfg_rd32(r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_0035e898:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035e7e0; }
    r2 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r2);
    _cfg_wr16((r0 + 0xau), r9);
L_0035e8ac:;
    r4 = _cfg_rd32((r4 + 0x4u));
    goto L_0035e7d0;
L_0035e8b4:;
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    if (C && !Z) { goto L_0035e8ac; }
    (void)_cfg_sub_f(r7, r9, N, Z, C, V);
    if (C) { goto L_0035e804; }
    r2 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r2);
    goto L_0035e7d0;
    return r0;
};

// DECOMP_FUNC(0x003b9a2c, 288)
extern "C" u32 __h18_lift_003b9a2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9a2c");
extern "C" u32 __h18_lift_003b9a2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xd90u);
    r0 = _cfg_rd32((r0 + 0xd90u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9a50; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9a50:;
    r0 = _cfg_rd32((r4 + 0xd88u));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x188u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9a6c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9a6c:;
    r0 = _cfg_rd32((r4 + 0xd8cu));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x18cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9a88; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9a88:;
    r0 = _cfg_rd32((r4 + 0xd84u));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x184u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9aa4; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9aa4:;
    r0 = _cfg_rd32((r4 + 0xd7cu));
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x17cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9ac0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9ac0:;
    r0 = _cfg_rd32((r4 + 0xd80u));
    r5 = (r4) + (0xd80u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9ad8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_003b9ad8:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bbbd8(r0, r1, r2, r3);
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x158u);
    r0 = __h18_call_003bbd1c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00291c3c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
    r0 = 0x3u;
    /* nop */
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002874e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x21u;
    return __h18_call_002aea7c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003d0e18, 304)
extern "C" u32 __h18_lift_003d0e18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003d0e18");
extern "C" u32 __h18_lift_003d0e18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = r1;
    r4 = _cfg_rd32((sp + 0x10u));
    r0 = r2;
    r6 = r3;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d0e54; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r1 = 0x1u;
    r0 = 0x0u;
    r2 = (r2 << 23u);
    r2 = (r2 >> 28u);
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_003d0e7c; case 1u: goto L_003d0e98; case 2u: goto L_003d0eb4; case 3u: goto L_003d0ec8; case 4u: goto L_003d0edc; case 5u: goto L_003d0ef4; case 6u: goto L_003d0efc; case 7u: goto L_003d0f14; case 8u: goto L_003d0f30; default: break; } }
L_003d0e54:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d0e7c:;
    r2 = _cfg_rd32(r5);
    _cfg_logic_f((r2) & (0x10u), N, Z);
    r2 = 0x0u;
    if (!Z) { r1 = r2; }
L_003d0e8c:;
    _cfg_wr32(r6, r1);
L_003d0e90:;
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d0e98:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = 0x0u;
    if (Z) { goto L_003d0f0c; }
L_003d0ea8:;
    _cfg_wr32(r6, r0);
    _cfg_wr32(r4, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d0eb4:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    r1 = 0x1u;
    if (!Z) { goto L_003d0e8c; }
    goto L_003d0eec;
L_003d0ec8:;
    r2 = _cfg_rd32(r5);
    _cfg_logic_f((r2) & (0x10u), N, Z);
    r2 = 0x1u;
    if (Z) { goto L_003d0ea8; }
    goto L_003d0f40;
L_003d0edc:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    r1 = 0x1u;
    if (!Z) { goto L_003d0e8c; }
L_003d0eec:;
    r1 = r0;
    goto L_003d0e8c;
L_003d0ef4:;
    r0 = 0x2u;
    goto L_003d0e90;
L_003d0efc:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = 0x0u;
    if (!Z) { goto L_003d0ea8; }
L_003d0f0c:;
    r0 = r1;
    goto L_003d0ea8;
L_003d0f14:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    r1 = 0x1u;
    if (Z) { r1 = r0; }
    _cfg_wr32(r6, r1);
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003d0f30:;
    r2 = _cfg_rd32(r5);
    _cfg_logic_f((r2) & (0x10u), N, Z);
    r2 = 0x1u;
    if (Z) { goto L_003d0ea8; }
L_003d0f40:;
    r0 = r2;
    goto L_003d0ea8;
    return r0;
};

// DECOMP_FUNC(0x001fff20, 324)
extern "C" u32 __h18_lift_001fff20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fff20");
extern "C" u32 __h18_lift_001fff20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43daa8u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fff40; }
    r1 = _cfg_rd32((r1 + 0xd28u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
L_001fff40:;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002990dc, 328)
extern "C" u32 __h18_lift_002990dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990dc");
extern "C" u32 __h18_lift_002990dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r8 = r1;
    r9 = r0;
    r6 = 0x0u;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002991cc; }
    r7 = (r0) + ((r8 << 3u));
    r5 = (r7) + (0x100u);
    r10 = 0x1u;
    r1 = _cfg_rd16((r5 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00299128; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0029915c; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_002991d0; }
    goto L_002991c8;
L_00299128:;
    r0 = _cfg_rd16((r5 + 0x6eu));
    r6 = 0x1u;
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr8((r4 + 0x6u), r10);
    r1 = _cfg_rd16((r5 + 0x6eu));
    _cfg_wr16((r4 + 0x4u), r1);
    r1 = _cfg_rd32((r7 + 0x170u));
    r0 = (r1) - (r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (!Z && (N == V)) { goto L_002991c4; }
    goto L_0029921c;
L_0029915c:;
    r11 = 0x0u;
    _cfg_wr8((r4 + 0x6u), r11);
    r1 = _cfg_rd16((r5 + 0x6eu));
    r6 = 0x1u;
    _cfg_wr16((r4 + 0x4u), r1);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029919c; }
    r0 = _cfg_rd16((r5 + 0x6eu));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr32(r4, r10); r4 = (r4 + 0x8u); }
    if (N != V) { _cfg_wr32(r4, r11); }
    if (N == V) { _cfg_wr32((r4 + 0x8u), r10); }
    if (N == V) { _cfg_wr32(r4, r11); }
    goto L_002991c8;
L_0029919c:;
    r0 = r9;
    r0 = __h18_call_00348dd4(r0, r1, r2, r3);
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = _cfg_rd32((r7 + 0x170u));
    r0 = (r1) - (r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z || (N != V)) { goto L_0029921c; }
L_002991c4:;
    _cfg_wr32(r4, r0);
L_002991c8:;
    r0 = r6;
L_002991cc:;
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
L_002991d0:;
    r0 = _cfg_rd16((r5 + 0x6eu));
    r6 = 0x1u;
    r0 = __h18_call_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002991f8; }
    r0 = _cfg_rd16((r5 + 0x6eu));
    r0 = __h18_call_0025b920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r10); }
L_002991f8:;
    _cfg_wr8((r4 + 0x6u), r10);
    r0 = _cfg_rd16((r5 + 0x6eu));
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r7 + 0x170u));
    r0 = (r1) - (r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (!Z && (N == V)) { goto L_002991c4; }
L_0029921c:;
    r0 = 0x0u;
    goto L_002991c4;
    return r0;
};

// DECOMP_FUNC(0x00121744, 332)
extern "C" u32 __h18_lift_00121744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121744");
extern "C" u32 __h18_lift_00121744(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = (r0) + (0x100u);
    r5 = r0;
    r2 = _cfg_rd8s((r6 + 0x81u));
    sp = (sp) - (0x100u);
    r4 = r1;
    r0 = (r0) + (0x10cu);
    r0 = __h18_call_00130244(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001217b8; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x180u), r0);
    r0 = (sp) + (0x1fu);
    r7 = (r0) & ~(0x1fu);
    r8 = 0x0u;
    r2 = 0x40u;
    r3 = (sp) + (0x78u);
    r1 = r7;
    r0 = (r5) + (0x10cu);
    _cfg_wr32((sp + 0x78u), r8);
    r0 = __h18_call_002b4fe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r6 + 0x24u)); }
    if (Z) { _cfg_wr32((r5 + 0x170u), r0); }
    if (Z) { goto L_00121828; }
    r0 = _cfg_rd32((sp + 0x78u));
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (Z) { goto L_001217cc; }
    goto L_00121828;
L_001217b8:;
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32((r5 + 0x170u), r0);
    sp = (sp) + (0x100u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001217cc:;
    r1 = r7;
    r0 = (r5) + (0x12cu);
    r0 = __h18_call_00130d74(r0, r1, r2, r3);
    r0 = r5;
    r1 = (r5) + (0x12cu);
    r0 = __h18_call_0012f4d0(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (N) { goto L_00121814; }
L_001217fc:;
    r1 = _cfg_rd8s((r4 + r0));
    (void)_cfg_sub_f(r1, 0x2fu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5cu, N, Z, C, V); }
    if (Z) { goto L_00121820; }
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!N) { goto L_001217fc; }
L_00121814:;
    sp = (sp) + (0x100u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00121820:;
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (N != V) { goto L_00121834; }
L_00121828:;
    sp = (sp) + (0x100u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00121834:;
    r3 = 0x100u;
    r1 = sp;
    r2 = 0x0u;
    r12 = (r3) - (0x1u);
L_00121844:;
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    r6 = r0;
    if (!C || Z) { r6 = r12; }
    (void)_cfg_sub_f(r6, r2, N, Z, C, V);
    if (!C || Z) { goto L_00121870; }
    r6 = _cfg_rd8(r4);
    r2 = (r2) + (0x1u);
    _cfg_wr8(r1, r6);
    r1 = (r1 + 0x1u);
    r6 = _cfg_rd8((r4 + 0x1u));
    r4 = (r4 + 0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00121844; }
L_00121870:;
    _cfg_wr8(r1, r8);
    _cfg_wr8((sp + r0), r8);
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0012f4ec(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00121814;
    return r0;
};

// DECOMP_FUNC(0x0016c98c, 336)
extern "C" __attribute__((naked)) void func_0016c98c() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x06b9, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x06b7, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0508, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2f, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0508, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30c8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5003, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5108, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c02, 0xe286\n"
        ".hword 0x1502, 0xe041, 0x1c02, 0xe281\n"
        ".hword 0x3f42, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0000, 0x0000\n"
        ".hword 0x0405, 0x0202, 0x0909, 0x0803\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0304, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0016cbb4, 336)
extern "C" __attribute__((naked)) void func_0016cbb4() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x062f, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x062d, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7003, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7108, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0508, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2b, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0508, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30b8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5001, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5088, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c02, 0xe286\n"
        ".hword 0x1502, 0xe041, 0x1c02, 0xe281\n"
        ".hword 0x30f8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0308, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00172f8c, 336)
extern "C" __attribute__((naked)) void func_00172f8c() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x06b9, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x06b7, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0408, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2f, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0408, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30c8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5003, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5108, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0080, 0xe286\n"
        ".hword 0x1402, 0xe041, 0x1080, 0xe281\n"
        ".hword 0x3f42, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0000, 0x0000\n"
        ".hword 0x0405, 0x0202, 0x0909, 0x0803\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0304, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x001731b4, 336)
extern "C" __attribute__((naked)) void func_001731b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x062f, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x062d, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7003, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7108, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0408, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2b, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0408, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30b8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5001, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5088, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0080, 0xe286\n"
        ".hword 0x1402, 0xe041, 0x1080, 0xe281\n"
        ".hword 0x30f8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0308, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0017958c, 336)
extern "C" __attribute__((naked)) void func_0017958c() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x06b9, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x06b7, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0488, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2f, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0488, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30c8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5003, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5108, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c01, 0xe286\n"
        ".hword 0x1482, 0xe041, 0x1c01, 0xe281\n"
        ".hword 0x3f42, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0000, 0x0000\n"
        ".hword 0x0405, 0x0202, 0x0909, 0x0803\n"
        ".hword 0x0101, 0x0101, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0202, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0304, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x001797b4, 336)
extern "C" __attribute__((naked)) void func_001797b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x062f, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x062d, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7003, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7108, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0488, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3e2b, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0488, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30b8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5001, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5088, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c01, 0xe286\n"
        ".hword 0x1482, 0xe041, 0x1c01, 0xe281\n"
        ".hword 0x30f8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0405, 0x0202\n"
        ".hword 0x0308, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0103, 0x0403\n"
        ".hword 0x0404, 0x0000, 0x0004, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffb3, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0016c744, 352)
extern "C" __attribute__((naked)) void func_0016c744() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x074b, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x0749, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0508, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3fd7, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0508, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c02, 0xe286\n"
        ".hword 0x1502, 0xe041, 0x1c02, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0909, 0x0909\n"
        ".hword 0x0909, 0x0909, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0405, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0808, 0x0808\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0403\n"
        ".hword 0x0505, 0x0000, 0x0203, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffaf, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00172d44, 352)
extern "C" __attribute__((naked)) void func_00172d44() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x074b, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x0749, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0408, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3fd7, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0408, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0080, 0xe286\n"
        ".hword 0x1402, 0xe041, 0x1080, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0909, 0x0909\n"
        ".hword 0x0909, 0x0909, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0405, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0808, 0x0808\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0403\n"
        ".hword 0x0505, 0x0000, 0x0203, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffaf, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00179344, 352)
extern "C" __attribute__((naked)) void func_00179344() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x074b, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x0749, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0488, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x3fd7, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0488, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c01, 0xe286\n"
        ".hword 0x1482, 0xe041, 0x1c01, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0909, 0x0909\n"
        ".hword 0x0909, 0x0909, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0405, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0808, 0x0808\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x004c, 0x0000, 0x0060, 0x0000\n"
        ".hword 0x0074, 0x0000, 0x0088, 0x0000\n"
        ".hword 0x009c, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x00b0, 0x0000\n"
        ".hword 0x00c8, 0x0000, 0x0203, 0x0403\n"
        ".hword 0x0505, 0x0000, 0x0203, 0x0000\n"
        ".hword 0x5004, 0xe3a0, 0x6010, 0xe3a0\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffaf, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00255198, 384)
extern "C" u32 __h18_lift_00255198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255198");
extern "C" u32 __h18_lift_00255198(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = r1;
    r2 = (~(0x0u));
L_002551ac:;
    r3 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0x1u);
    r3 = (r3) + (0x2f00u);
    r12 = (r5) + ((r1 << 1u));
    r12 = (r12) + (0x2f00u);
    r0 = (r0) + (0x2u);
    _cfg_wr16((r3 + 0x6u), r2);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r12 + 0x6u), r2);
    if (N != V) { goto L_002551ac; }
    r0 = (r5) + (0x4000u);
    r10 = (r5) + (0x2f00u);
    r0 = (r0) + (0x4a0u);
    r1 = (~(0x0u));
    _cfg_wr32(sp, r0);
    _cfg_wr16((r10 + 0x1eu), r1);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r4 = 0x4u; }
    if (!Z) { r0 = 0x32u; }
    if (Z) { goto L_00255240; }
L_00255204:;
    r7 = (r4) + (r0);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    r8 = 0x0u;
    r11 = (r5) + (0x1f00u);
    if (!Z && (N == V)) { r6 = (r5) + (0x1fc0u); }
    if (Z || (N != V)) { goto L_0025530c; }
L_0025521c:;
    r2 = _cfg_rd32(r6);
    r0 = (r4) + ((r4 << 4u));
    r0 = (r0) + ((r4 << 6u));
    r1 = _cfg_rd32((r2 + (r0 << 3u)));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002552cc; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_00255258; }
    goto L_002552cc;
L_00255240:;
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (!Z) { r4 = 0x36u; }
    if (!Z) { r0 = 0x1u; }
    if (Z) { r4 = 0x0u; }
    if (Z) { r0 = 0x4u; }
    goto L_00255204;
L_00255258:;
    r1 = 0x6eu;
    r1 = (r1) + ((r0 << 3u));
    r3 = (r5) + ((r8 << 1u));
    r2 = _cfg_rd16((r2 + r1));
    r3 = (r3) + (0x2f00u);
    r12 = 0x254u;
    _cfg_wr16((r3 + 0x6u), r2);
    r2 = _cfg_rd32(r6);
    r9 = (r12) + ((r0 << 3u));
    r1 = 0x0u;
    _cfg_wr16((r2 + r9), r1);
    r2 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r2 + (r0 << 3u)));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = (r1) + (0x5u); }
    if (!Z) { _cfg_wr16((r2 + r9), r0); }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_002552c8; }
    r1 = 0x3u;
    r0 = (~(0x2u));
    r0 = __h18_call_00256020(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd16((r0 + r9));
    r1 = (r1) + (r2);
    _cfg_wr16((r0 + r9), r1);
L_002552c8:;
    r8 = (r8) + (0x1u);
L_002552cc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0025521c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { _cfg_wr16((r10 + 0x1eu), r0); }
    if (Z || (N != V)) { goto L_0025530c; }
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0033b6e0(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r10 + 0x1eu));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2f00u);
    r0 = _cfg_rd16((r0 + 0x6u));
L_00255304:;
    _cfg_wr16((r11 + 0xc8u), r0);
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
L_0025530c:;
    r0 = (~(0x0u));
    _cfg_wr16((r10 + 0x1eu), r0);
    goto L_00255304;
    return r0;
};

// DECOMP_FUNC(0x00295cc4, 388)
extern "C" u32 __h18_lift_00295cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00295cc4");
extern "C" u32 __h18_lift_00295cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ((r0) & 0xFFFFu);
    r7 = r1;
    r0 = __h18_call_003490e0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002b492c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r8 = _cfg_rd8((r4 + 0x8u)); }
    if (Z) { goto L_00295e20; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0xcu, N, Z, C, V);
    if (!C) { switch (r8) { case 0u: goto L_00295da4; case 1u: goto L_00295d2c; case 2u: goto L_00295d34; case 3u: goto L_00295d3c; case 4u: goto L_00295d44; case 5u: goto L_00295d4c; case 6u: goto L_00295d58; case 7u: goto L_00295d64; case 8u: goto L_00295d70; case 9u: goto L_00295d7c; case 10u: goto L_00295d88; case 11u: goto L_00295d94; default: break; } }
    goto L_00295da0;
L_00295d2c:;
    r0 = (r0) + (0xf0u);
    goto L_00295da4;
L_00295d34:;
    r0 = (r0) + (0x168u);
    goto L_00295da4;
L_00295d3c:;
    r0 = (r0) + (0x258u);
    goto L_00295da4;
L_00295d44:;
    r0 = (r0) + (0x348u);
    goto L_00295da4;
L_00295d4c:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x38u);
    goto L_00295da4;
L_00295d58:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x128u);
    goto L_00295da4;
L_00295d64:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    goto L_00295da4;
L_00295d70:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x308u);
    goto L_00295da4;
L_00295d7c:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x36cu);
    goto L_00295da4;
L_00295d88:;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0xfcu);
    goto L_00295da4;
L_00295d94:;
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x33cu);
    goto L_00295da4;
L_00295da0:;
    r0 = 0x0u;
L_00295da4:;
    r2 = _cfg_rd32(r4);
    r1 = _cfg_rd8((r4 + 0x9u));
    r6 = r0;
    r4 = (r5) - (r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295dc8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00295dec; }
    goto L_00295e24;
L_00295dc8:;
    r0 = _cfg_asr32(r0, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r3 = 0x1u;
    r1 = (r4) + ((r0 >> 29u));
    r0 = (r6) + (_cfg_asr32(r1, 3u));
    r1 = (r1) & ~(0x7u);
    r2 = _cfg_rd8(r0);
    r1 = (r4) - (r1);
    r1 = (r2) | (((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8(r0, r1);
L_00295dec:;
    /* nop/hint */
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r5) - (0x1u);
    r2 = 0x100u;
    (void)_cfg_sub_f(r2, _cfg_asr32(r0, 3u), N, Z, C, V);
    if (!C) { goto L_00295e20; }
    r1 = (r1) + (_cfg_asr32(r0, 3u));
    r0 = (r0) & (0x7u);
    r3 = _cfg_rd8((r1 + 0xf49u));
    r2 = 0x1u;
    r0 = (r3) | (((r0 >= 32u) ? 0u : (r2 << (r0 & 31u))));
    _cfg_wr8((r1 + 0xf49u), r0);
L_00295e20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00295e24:;
    r0 = r5;
    r0 = __h18_call_002b9100(r0, r1, r2, r3);
    r1 = (r6) + ((r4 << 1u));
    r2 = _cfg_rd16(r1);
    r2 = (r2) + (r7);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C) { _cfg_wr16(r1, r0); }
    if (!C) { _cfg_wr16(r1, r2); }
    goto L_00295dec;
    return r0;
};

extern "C" u32 __h18_call_003a74c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a74c0"); // 0x003a74c0
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00233488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233488"); // 0x00233488
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_003a719c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a719c"); // 0x003a719c
extern "C" u32 __h18_call_0022e008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e008"); // 0x0022e008
extern "C" u32 __h18_call_003aad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aad98"); // 0x003aad98
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_0022df7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022df7c"); // 0x0022df7c
extern "C" u32 __h18_call_003aadb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aadb0"); // 0x003aadb0
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_003a8670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a8670"); // 0x003a8670
// DECOMP_FUNC(0x003a774c, 392)
extern "C" u32 __h18_lift_003a774c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a774c");
extern "C" u32 __h18_lift_003a774c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = (r5) + (0x400u);
    r0 = _cfg_rd32((r0 + 0x14u));
    sp = (sp) - (0x610u);
    r6 = (r6) + (0x1a8u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003a7778; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003a778c; }
    goto L_003a7830;
L_003a7778:;
    r0 = r5;
    r0 = __h18_call_003a74c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a7830;
L_003a778c:;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_00233488(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    /* nop/hint */
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r7 = (r5) + (0x500u);
    r0 = _cfg_rd16((r0 + 0x4u));
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (Z) { goto L_003a781c; }
    r0 = _cfg_rd8((r7 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a77f8; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r1 = _cfg_rd8((r7 + 0xa5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    if (Z) { goto L_003a7898; }
L_003a77f8:;
    r8 = sp;
    r0 = ((r4) & 0xFFFFu);
    r1 = r8;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r2 = ((r4) & 0xFFFFu);
    r3 = r8;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_003a781c:;
    r0 = _cfg_rd8((r7 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_003a78c0; }
    r0 = __h18_call_003a719c(r0, r1, r2, r3);
L_003a7830:;
    r0 = r5;
    r0 = __h18_call_0022e008(r0, r1, r2, r3);
    r0 = (r5) + (0x96u);
    /* nop/hint */
    r0 = __h18_call_003aad98(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    /* nop/hint */
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a7888; }
L_003a785c:;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r1 = ((r0) & 0xFFFFu);
    r0 = (r5) + (0x96u);
    r0 = __h18_call_0022df7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a785c; }
L_003a7888:;
    sp = (sp) + (0x610u);
    r0 = (r5) + (0x96u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_003aadb0(r0, r1, r2, r3);
L_003a7898:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r3 = r0;
    r2 = ((r4) & 0xFFFFu);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a781c;
L_003a78c0:;
    /* nop/hint */
    r0 = __h18_call_003a8670(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a7830;
    return r0;
}
;

// DECOMP_FUNC(0x003e6560, 396)
extern "C" u32 __h18_lift_003e6560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6560");
extern "C" u32 __h18_lift_003e6560(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = _cfg_rd8((r0 + 0x8u));
    r7 = _cfg_rd32((sp + 0x18u));
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = r3;
    if (Z) { goto L_003e666c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003e6670; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_003e84b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_003e6670; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = r6;
    r0 = __h18_call_003e8474(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e666c; }
    r1 = r8;
    r0 = __h18_call_003e83c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e666c; }
    r1 = r7;
    r0 = __h18_call_003e8688(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_003e666c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_0014d4c0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!C || Z) { goto L_003e6670; }
    r0 = (r0) + ((r5 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003e6670; }
    r1 = _cfg_rd32(r0);
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r6;
    r0 = __h18_call_003e8580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (r4) + (0xcu);
    if (Z) { goto L_003e6678; }
    r2 = _cfg_rd8(r0);
    r1 = (r0) + (0x20u);
    _cfg_wr8((r4 + 0x11u), r2);
    r2 = _cfg_rd8((r0 + 0x4u));
    _cfg_wr8((r4 + 0x12u), r2);
    r2 = _cfg_rd8((r0 + 0x8u));
    _cfg_wr8((r4 + 0x13u), r2);
    r2 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x8u), r2);
    r2 = _cfg_rd8((r0 + 0x10u));
    _cfg_wr8((r4 + 0x14u), r2);
    r2 = _cfg_rd8((r0 + 0x11u));
    _cfg_wr8((r4 + 0x15u), r2);
    r0 = _cfg_rd8((r0 + 0x12u));
    _cfg_wr8((r4 + 0x16u), r0);
    r0 = r5;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
L_003e6668:;
    r0 = 0x1u;
L_003e666c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003e6670:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003e6678:;
    r0 = r6;
    r0 = __h18_call_003e852c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x11u), r0);
    r0 = r6;
    r0 = __h18_call_003e8660(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x12u), r0);
    r0 = r6;
    r0 = __h18_call_003e85c4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x13u), r0);
    r0 = r6;
    r0 = __h18_call_003e85ec(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), s[0]);
    r0 = r6;
    r0 = __h18_call_003e8554(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x14u), r0);
    r0 = r6;
    r0 = __h18_call_003e84c4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x15u), r0);
    r0 = r6;
    r0 = __h18_call_003e8598(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x16u), r0);
    r0 = r6;
    r0 = __h18_call_003e84f0(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_002a7fc4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003e6668;
    return r0;
};

// DECOMP_FUNC(0x002f2a5c, 420)
extern "C" __attribute__((naked)) void ui_func_002f2a5c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0008, 0xe590, 0xd014, 0xe24d\n"
        ".hword 0x93ac, 0xe59f, 0x60d0, 0xe1c4\n"
        ".hword 0x0001, 0xe350, 0x5000, 0xe3e0\n"
        ".hword 0x009d, 0x0a00, 0x0005, 0xe3a0\n"
        ".hword 0x1968, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xa027, 0xe3a0, 0xb028, 0xe3a0\n"
        ".hword 0x8021, 0xe284, 0x0003, 0x1a00\n"
        ".hword 0x0010, 0xe3a0, 0x1961, 0xebff\n"
        ".hword 0x0000, 0xe350, 0x000c, 0x0a00\n"
        ".hword 0x000c, 0xe594, 0x0027, 0xe350\n"
        ".hword 0x0025, 0x03a0, 0x001d, 0x0a00\n"
        ".hword 0x0028, 0xe350, 0x0004, 0x0a00\n"
        ".hword 0x000d, 0xe250, 0x000c, 0xe584\n"
        ".hword 0x0070, 0x5a00, 0xb00c, 0xe584\n"
        ".hword 0x0084, 0xea00, 0xa00c, 0xe584\n"
        ".hword 0x0082, 0xea00, 0x0006, 0xe3a0\n"
        ".hword 0x1950, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0004, 0x1a00\n"
        ".hword 0x001d, 0xe3a0, 0x194b, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000c, 0x0a00, 0x000c, 0xe594\n"
        ".hword 0x0027, 0xe350, 0xffee, 0x0aff\n"
        ".hword 0x0028, 0xe350, 0x000c, 0x03a0\n"
        ".hword 0x0004, 0x0a00, 0x000d, 0xe280\n"
        ".hword 0x0026, 0xe350, 0x000c, 0xe584\n"
        ".hword 0x0058, 0x9a00, 0xffe8, 0xeaff\n"
        ".hword 0x000c, 0xe584, 0x006b, 0xea00\n"
        ".hword 0x0004, 0xe3a0, 0x1939, 0xebff\n"
        ".hword 0xb2d8, 0xe59f, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x1a00, 0x0011, 0xe3a0\n"
        ".hword 0x1934, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000e, 0x0a00\n"
        ".hword 0x000c, 0xe594, 0x0027, 0xe350\n"
        ".hword 0x0028, 0x1350, 0x005d, 0x0a00\n"
        ".hword 0x309b, 0xe0c1, 0x200c, 0xe3e0\n"
        ".hword 0x3141, 0xe1a0, 0x1fc1, 0xe043\n"
        ".hword 0x0291, 0xe021, 0x0000, 0xe351\n"
        ".hword 0x000c, 0x0280, 0x0001, 0x1240\n"
        ".hword 0x000c, 0xe584, 0x003d, 0x0a00\n"
        ".hword 0x0052, 0xea00, 0x0003, 0xe3a0\n"
        ".hword 0x1920, 0xebff, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0004, 0x1a00\n"
        ".hword 0x001e, 0xe3a0, 0x191b, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000d, 0x0a00, 0x000c, 0xe594\n"
        ".hword 0x0027, 0xe350, 0x0028, 0x1350\n"
        ".hword 0x0044, 0x0a00, 0x309b, 0xe0c1\n"
        ".hword 0x200c, 0xe3e0, 0x3141, 0xe1a0\n"
        ".hword 0x1fc1, 0xe043, 0x0291, 0xe021\n"
        ".hword 0x000c, 0xe351, 0x000c, 0x0240\n"
        ".hword 0x0001, 0x1280, 0x000c, 0xe584\n"
        ".hword 0x0024, 0xea00\n"
    );
};

// DECOMP_FUNC(0x003fb348, 420)
extern "C" u32 __h18_lift_003fb348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fb348");
extern "C" u32 __h18_lift_003fb348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r8 = r1;
    r9 = r0;
    r0 = _cfg_rd32((r1 + 0x14u));
    r4 = r2;
    r5 = r3;
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r1 + 0x14u));
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r5); }
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (!Z) { goto L_003fb454; }
    r1 = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb454; }
    r5 = _cfg_rd32((r0 + 0x4u));
    r7 = r8;
    r10 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb428; }
L_003fb3a4:;
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = r7;
    r0 = __h18_call_003fb4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r6 = r5;
    r5 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r6 + 0xcu), r0);
    r0 = _cfg_rd32((r6 + 0x1cu));
    r4 = (r6) + (0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_003fb400; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb418; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_003fb418;
L_003fb400:;
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0xcu), r1);
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
L_003fb418:;
    _cfg_wr32((r4 + 0x4u), r10);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r7 + 0x8u), r6);
    if (!Z) { goto L_003fb3a4; }
L_003fb428:;
    r0 = _cfg_rd32((r8 + 0x14u));
    _cfg_wr32((r0 + 0x8u), r0);
    r0 = _cfg_rd32((r8 + 0x14u));
    _cfg_wr32((r0 + 0x4u), r10);
    r0 = _cfg_rd32((r8 + 0x14u));
    _cfg_wr32((r0 + 0xcu), r0);
    _cfg_wr32((r8 + 0x18u), r10);
    r0 = _cfg_rd32((r8 + 0x14u));
    _cfg_wr32(r9, r0);
L_003fb44c:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003fb454:;
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_003fb44c; }
    r1 = _cfg_rd32((r2 + 0xcu));
    r0 = r2;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { _cfg_wr32(r4, r1); }
    if (Z) { goto L_003fb490; }
L_003fb47c:;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r4, r0); }
    if (!Z) { goto L_003fb47c; }
    goto L_003fb4cc;
L_003fb490:;
    r1 = r0;
    r0 = _cfg_rd32((r2 + 0x4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_003fb4bc; }
L_003fb4a4:;
    r1 = r0;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_003fb4a4; }
L_003fb4bc:;
    r1 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { _cfg_wr32(r4, r0); }
L_003fb4cc:;
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (sp) + (0x4u);
    r1 = r8;
    r0 = sp;
    r0 = __h18_call_003face0(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r9, r0);
    goto L_003fb454;
    return r0;
};

extern "C" u32 __h18_call_0022bac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022bac0"); // 0x0022bac0
// DECOMP_FUNC(0x0022be58, 424)
extern "C" u32 __h18_lift_0022be58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022be58");
extern "C" u32 __h18_lift_0022be58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r5 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    r3 = (r2) + (r5);
    if (!C || Z) { goto L_0022bebc; }
    r5 = _cfg_sub_f(r1, r5, N, Z, C, V);
    r6 = r0;
    if (Z) { goto L_0022beb4; }
    r4 = (r3) - (r2);
    r2 = r5;
    r1 = r4;
    r0 = __h18_call_0022bac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022beb8; }
L_0022be98:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_add_f(r0, r4, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8(r7); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr8(r0, r1); }
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0022be98; }
L_0022beb4:;
    r0 = 0x1u;
L_0022beb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0022bebc:;
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0022beb4; }
    r12 = (r3) - (r1);
    r4 = (r3) - (r2);
    r3 = (r1) - (r2);
    r1 = _cfg_sub_f(r5, r4, N, Z, C, V);
    r12 = (r5) - (r12);
    if (Z) { goto L_0022bfcc; }
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (C && !Z) { goto L_0022bf5c; }
    r3 = (r3) + (r2);
    (void)_cfg_add_f(r1, 0x80000001u, N, Z, C, V);
    r2 = (r2) + (r4);
    if (!C || Z) { goto L_0022bf0c; }
L_0022bef8:;
    { u32 _a = r2; u32 _wb = (r2 + 0x1u); r4 = _cfg_rd8(_a); r2 = _wb; }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r3, r4);
    r3 = (r3 + 0x1u);
    if (!Z) { goto L_0022bef8; }
    goto L_0022bfcc;
L_0022bf0c:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { goto L_0022bf20; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022bfcc; }
L_0022bf20:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r2 = (r2) - (0x1u);
    r3 = (r3) - (0x1u);
    if (Z) { goto L_0022bf38; }
    { u32 _a = (r2 + 0x1u); u32 _wb = (r2 + 0x1u); r4 = _cfg_rd8(_a); r2 = _wb; }
    _cfg_wr8((r3 + 0x1u), r4);
    r3 = (r3 + 0x1u);
L_0022bf38:;
    r1 = _cfg_asr32(r1, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0022bfcc; }
L_0022bf40:;
    r4 = _cfg_rd8((r2 + 0x1u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r3 + 0x1u), r4);
    { u32 _a = (r2 + 0x2u); u32 _wb = (r2 + 0x2u); r4 = _cfg_rd8(_a); r2 = _wb; }
    _cfg_wr8((r3 + 0x2u), r4);
    r3 = (r3 + 0x2u);
    if (!Z) { goto L_0022bf40; }
    goto L_0022bfcc;
L_0022bf5c:;
    r3 = (r3) + (r1);
    r4 = (r4) + (r1);
    r3 = (r3) + (r2);
    (void)_cfg_add_f(r1, 0x80000001u, N, Z, C, V);
    r2 = (r2) + (r4);
    if (!C || Z) { goto L_0022bf88; }
L_0022bf74:;
    { u32 _a = (r2 - 0x1u); u32 _wb = (r2 - 0x1u); r4 = _cfg_rd8(_a); r2 = _wb; }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r3 - 0x1u), r4);
    r3 = (r3 - 0x1u);
    if (!Z) { goto L_0022bf74; }
    goto L_0022bfcc;
L_0022bf88:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    if (Z || (N != V)) { goto L_0022bf9c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022bfcc; }
L_0022bf9c:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0022bfac; }
    { u32 _a = (r2 - 0x1u); u32 _wb = (r2 - 0x1u); r4 = _cfg_rd8(_a); r2 = _wb; }
    _cfg_wr8((r3 - 0x1u), r4);
    r3 = (r3 - 0x1u);
L_0022bfac:;
    r1 = _cfg_asr32(r1, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0022bfcc; }
L_0022bfb4:;
    r4 = _cfg_rd8((r2 - 0x1u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r3 - 0x1u), r4);
    { u32 _a = (r2 - 0x2u); u32 _wb = (r2 - 0x2u); r4 = _cfg_rd8(_a); r2 = _wb; }
    _cfg_wr8((r3 - 0x2u), r4);
    r3 = (r3 - 0x2u);
    if (!Z) { goto L_0022bfb4; }
L_0022bfcc:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = (r3) + (r12);
    r2 = (r2) + (r3);
    r1 = (r2) - (r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022bff8; }
    r1 = _cfg_asr32(r1, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0022bff8; }
L_0022bff0:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0022bff0; }
L_0022bff8:;
    _cfg_wr32((r0 + 0xcu), r12);
    goto L_0022beb4;
    return r0;
}
;

// DECOMP_FUNC(0x00372ee8, 428)
extern "C" __attribute__((naked)) void func_00372ee8() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x6000, 0xe1a0\n"
        ".hword 0x7001, 0xe1a0, 0x101c, 0xe596\n"
        ".hword 0x0024, 0xe590, 0xd028, 0xe24d\n"
        ".hword 0x4000, 0xe3a0, 0x8188, 0xe591\n"
        ".hword 0x0000, 0xe350, 0x0056, 0x0a00\n"
        ".hword 0x1100, 0xe1a0, 0x0000, 0xe597\n"
        ".hword 0x2004, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0007, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x2000, 0xe1b0, 0x4102, 0x0384\n"
        ".hword 0x1102, 0xe214, 0x0004, 0xe1a0\n"
        ".hword 0x004c, 0x4a00, 0x1024, 0xe596\n"
        ".hword 0x2014, 0xe58d, 0x2018, 0xe58d\n"
        ".hword 0x201c, 0xe59d, 0x000c, 0xe286\n"
        ".hword 0x3010, 0xe28d, 0x2103, 0xe202\n"
        ".hword 0x1002, 0xe181, 0x1103, 0xe3c1\n"
        ".hword 0x0003, 0xe150, 0x7010, 0xe58d\n"
        ".hword 0x101c, 0xe58d, 0x000f, 0x0a00\n"
        ".hword 0x2018, 0xe28d, 0x1a01, 0xedd0\n"
        ".hword 0x1014, 0xe59d, 0x7a10, 0xee00\n"
        ".hword 0x0a02, 0xecd2, 0x1a05, 0xedcd\n"
        ".hword 0x1a02, 0xedd0, 0x1a06, 0xedcd\n"
        ".hword 0x1a03, 0xedd0, 0x1a07, 0xedcd\n"
        ".hword 0x1a00, 0xedd0, 0x1a04, 0xedcd\n"
        ".hword 0x1004, 0xe580, 0x0a00, 0xed80\n"
        ".hword 0x0008, 0xe280, 0x0a02, 0xecc0\n"
        ".hword 0x0014, 0xe28d, 0x3001, 0xe3a0\n"
        ".hword 0x0006, 0xe890, 0xc001, 0xe1a0\n"
        ".hword 0x0001, 0xe152, 0x0001, 0x8042\n"
        ".hword 0x2001, 0xe042, 0x0e80, 0x81a0\n"
        ".hword 0x2142, 0xe083, 0x0fa0, 0x81a0\n"
        ".hword 0x0000, 0x93a0, 0x0001, 0xe280\n"
        ".hword 0x0000, 0xe152, 0x0002, 0xda00\n"
        ".hword 0x0002, 0xe280, 0x0000, 0xe152\n"
        ".hword 0xfffc, 0xcaff, 0x0010, 0xe59d\n"
        ".hword 0x1018, 0xe58d, 0x0000, 0xe350\n"
        ".hword 0x100c, 0x11b0, 0x0002, 0x0a00\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0024, 0xe596\n"
        ".hword 0x5000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0011, 0xda00, 0x0fa4, 0xe1b0\n"
        ".hword 0x000f, 0x1a00, 0x3008, 0xe1a0\n"
        ".hword 0x2007, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x000d, 0xe1a0, 0x0014, 0xeb00\n"
        ".hword 0x0004, 0xe59d, 0x0fa0, 0xe1b0\n"
        ".hword 0x000a, 0x0a00, 0x1000, 0xe59d\n"
        ".hword 0x0007, 0xe1a0, 0x0166, 0xeb00\n"
        ".hword 0x4102, 0xe384, 0x0024, 0xe596\n"
        ".hword 0x5001, 0xe285, 0x0005, 0xe150\n"
        ".hword 0xffed, 0xcaff, 0x0004, 0xe1a0\n"
        ".hword 0xd028, 0xe28d, 0x81f0, 0xe8bd\n"
        ".hword 0x0014, 0xe596, 0x2000, 0xe59d\n"
        ".hword 0x3004, 0xe280, 0x0000, 0xe350\n"
        ".hword 0x3014, 0xe586, 0x2000, 0x1580\n"
        ".hword 0xfff1, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x003311b4, 472)
extern "C" u32 __h18_lift_003311b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003311b4");
extern "C" u32 __h18_lift_003311b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r9 = 0x0u;
    r10 = r9;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = (r0) + (0x9100u);
    r4 = 0x0u;
    r8 = (r8) + (0x7u);
    r11 = (r5) + (0x3800u);
    r6 = (r5) + (0x3000u);
L_003311dc:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = (r4) & (0xffu);
    r0 = __h18_call_00292c04(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033121c; }
    r0 = _cfg_rd8s((r0 + r8));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033121c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r7 = r0;
L_0033121c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033135c; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0033135c; }
    r0 = _cfg_rd16((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033124c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033135c; }
L_0033124c:;
    r0 = _cfg_rd16((r5 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00331268; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033135c; }
L_00331268:;
    r0 = _cfg_rd8((r5 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033128c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0033135c; }
L_0033128c:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003312a4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003312f8; }
    goto L_003312c0;
L_003312a4:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00331348; }
    r0 = _cfg_rd8((r11 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0033135c; }
    goto L_00331374;
L_003312c0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033135c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0033135c; }
L_003312f8:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0033132c; }
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00331348; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00331374; }
    r0 = r7;
    r0 = __h18_call_00292bb8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033135c; }
L_0033132c:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00331374; }
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00331374; }
L_00331348:;
    /* nop/hint */
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00331374; }
L_0033135c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003311dc; }
L_00331368:;
    sp = (sp) + (0x8u);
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
L_00331374:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z) { r10 = (r10) + (0x1u); }
    if (!Z) { goto L_0033135c; }
    r9 = _cfg_rd8(r5);
    goto L_00331368;
    return r0;
};

// DECOMP_FUNC(0x001701b4, 492)
extern "C" __attribute__((naked)) void func_001701b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x440c, 0xe92d, 0x9400, 0xe51b\n"
        ".hword 0x2b01, 0xe24b, 0x3809, 0xe1a0\n"
        ".hword 0x6c23, 0xe1a0, 0x70ff, 0xe209\n"
        ".hword 0x3006, 0xe087, 0x3001, 0xe283\n"
        ".hword 0x80c3, 0xe1a0, 0x3409, 0xe1a0\n"
        ".hword 0xcc23, 0xe1a0, 0x300c, 0xe086\n"
        ".hword 0x9c29, 0xe1a0, 0x3001, 0xe283\n"
        ".hword 0xe0c3, 0xe1a0, 0x3009, 0xe08c\n"
        ".hword 0x3001, 0xe283, 0x40c3, 0xe1a0\n"
        ".hword 0x3004, 0xe592, 0x7086, 0xe087\n"
        ".hword 0x20ff, 0xe203, 0x5002, 0xe089\n"
        ".hword 0x608c, 0xe086, 0x700c, 0xe087\n"
        ".hword 0x840e, 0xe188, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x8804, 0xe188\n"
        ".hword 0x8c05, 0xe188, 0xc089, 0xe08c\n"
        ".hword 0x8000, 0xe58b, 0x7002, 0xe287\n"
        ".hword 0x8147, 0xe1a0, 0xc002, 0xe08c\n"
        ".hword 0xc002, 0xe28c, 0x6009, 0xe086\n"
        ".hword 0x714c, 0xe1a0, 0xc803, 0xe1a0\n"
        ".hword 0xcc2c, 0xe1a0, 0x6002, 0xe286\n"
        ".hword 0x9082, 0xe089, 0x900c, 0xe089\n"
        ".hword 0x6146, 0xe1a0, 0x8406, 0xe188\n"
        ".hword 0x9002, 0xe289, 0x9149, 0xe1a0\n"
        ".hword 0x8807, 0xe188, 0x8c09, 0xe188\n"
        ".hword 0x8400, 0xe5ab, 0x800c, 0xe082\n"
        ".hword 0x208c, 0xe082, 0x3403, 0xe1a0\n"
        ".hword 0x2c23, 0xe082, 0x8001, 0xe288\n"
        ".hword 0xe404, 0xe18e, 0xe805, 0xe18e\n"
        ".hword 0x80c8, 0xe1a0, 0x2002, 0xe282\n"
        ".hword 0x3407, 0xe186, 0x9809, 0xe183\n"
        ".hword 0x2142, 0xe1a0, 0xec08, 0xe18e\n"
        ".hword 0xe400, 0xe5ab, 0x9c02, 0xe189\n"
        ".hword 0x9400, 0xe58b, 0xbb02, 0xe24b\n"
        ".hword 0x840c, 0xe8bd, 0x3403, 0xe1b0\n"
        ".hword 0x0012, 0x2a00, 0x2008, 0xe252\n"
        ".hword 0xf865, 0xbbff, 0x4a23, 0xe1a0\n"
        ".hword 0x4084, 0xe08b, 0x40b0, 0xe1d4\n"
        ".hword 0x7a02, 0xe28b, 0x74a4, 0xe7d7\n"
        ".hword 0x500f, 0xe204, 0x4224, 0xe1a0\n"
        ".hword 0x601f, 0xe204, 0x6007, 0xe086\n"
        ".hword 0x42a4, 0xe1a0, 0x3513, 0xe1b0\n"
        ".hword 0x6000, 0x2266, 0x2005, 0xe052\n"
        ".hword 0xf857, 0xbbff, 0x503f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x0034, 0xea00\n"
        ".hword 0x3003, 0xe093, 0x0013, 0x2a00\n"
        ".hword 0x2009, 0xe252, 0xf850, 0xbbff\n"
        ".hword 0x4a23, 0xe1a0, 0x4084, 0xe08b\n"
        ".hword 0x40b0, 0xe1d4, 0x500f, 0xe204\n"
        ".hword 0x4224, 0xe1a0, 0x601f, 0xe204\n"
        ".hword 0x42a4, 0xe1a0, 0x803f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x7d82, 0xe28b\n"
        ".hword 0x7006, 0xe087, 0x7304, 0xe7d7\n"
        ".hword 0x3513, 0xe1b0, 0x6000, 0x2266\n"
        ".hword 0x2005, 0xe052, 0xf840, 0xbbff\n"
        ".hword 0x5007, 0xe088, 0x001e, 0xea00\n"
        ".hword 0x2009, 0xe252, 0xf83c, 0xbbff\n"
        ".hword 0x4fa3, 0xe1a0, 0x3083, 0xe1a0\n"
        ".hword 0x5d23, 0xe1a0, 0x3303, 0xe1a0\n"
        ".hword 0x2007, 0xe252, 0xf836, 0xbbff\n"
        ".hword 0x6a43, 0xe1a0, 0x3603, 0xe1a0\n"
        ".hword 0x200c, 0xe252, 0xf832, 0xbbff\n"
        ".hword 0x0011, 0xea00\n"
    );
};

// DECOMP_FUNC(0x001767b4, 492)
extern "C" __attribute__((naked)) void func_001767b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x440c, 0xe92d, 0x9100, 0xe51b\n"
        ".hword 0x2c01, 0xe24b, 0x3809, 0xe1a0\n"
        ".hword 0x6c23, 0xe1a0, 0x70ff, 0xe209\n"
        ".hword 0x3006, 0xe087, 0x3001, 0xe283\n"
        ".hword 0x80c3, 0xe1a0, 0x3409, 0xe1a0\n"
        ".hword 0xcc23, 0xe1a0, 0x300c, 0xe086\n"
        ".hword 0x9c29, 0xe1a0, 0x3001, 0xe283\n"
        ".hword 0xe0c3, 0xe1a0, 0x3009, 0xe08c\n"
        ".hword 0x3001, 0xe283, 0x40c3, 0xe1a0\n"
        ".hword 0x3004, 0xe592, 0x7086, 0xe087\n"
        ".hword 0x20ff, 0xe203, 0x5002, 0xe089\n"
        ".hword 0x608c, 0xe086, 0x700c, 0xe087\n"
        ".hword 0x840e, 0xe188, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x8804, 0xe188\n"
        ".hword 0x8c05, 0xe188, 0xc089, 0xe08c\n"
        ".hword 0x8000, 0xe58b, 0x7002, 0xe287\n"
        ".hword 0x8147, 0xe1a0, 0xc002, 0xe08c\n"
        ".hword 0xc002, 0xe28c, 0x6009, 0xe086\n"
        ".hword 0x714c, 0xe1a0, 0xc803, 0xe1a0\n"
        ".hword 0xcc2c, 0xe1a0, 0x6002, 0xe286\n"
        ".hword 0x9082, 0xe089, 0x900c, 0xe089\n"
        ".hword 0x6146, 0xe1a0, 0x8406, 0xe188\n"
        ".hword 0x9002, 0xe289, 0x9149, 0xe1a0\n"
        ".hword 0x8807, 0xe188, 0x8c09, 0xe188\n"
        ".hword 0x8100, 0xe5ab, 0x800c, 0xe082\n"
        ".hword 0x208c, 0xe082, 0x3403, 0xe1a0\n"
        ".hword 0x2c23, 0xe082, 0x8001, 0xe288\n"
        ".hword 0xe404, 0xe18e, 0xe805, 0xe18e\n"
        ".hword 0x80c8, 0xe1a0, 0x2002, 0xe282\n"
        ".hword 0x3407, 0xe186, 0x9809, 0xe183\n"
        ".hword 0x2142, 0xe1a0, 0xec08, 0xe18e\n"
        ".hword 0xe100, 0xe5ab, 0x9c02, 0xe189\n"
        ".hword 0x9100, 0xe58b, 0xbc02, 0xe24b\n"
        ".hword 0x840c, 0xe8bd, 0x3403, 0xe1b0\n"
        ".hword 0x0012, 0x2a00, 0x2008, 0xe252\n"
        ".hword 0xf865, 0xbbff, 0x4a23, 0xe1a0\n"
        ".hword 0x4084, 0xe08b, 0x40b0, 0xe1d4\n"
        ".hword 0x7a02, 0xe28b, 0x74a4, 0xe7d7\n"
        ".hword 0x500f, 0xe204, 0x4224, 0xe1a0\n"
        ".hword 0x601f, 0xe204, 0x6007, 0xe086\n"
        ".hword 0x42a4, 0xe1a0, 0x3513, 0xe1b0\n"
        ".hword 0x6000, 0x2266, 0x2005, 0xe052\n"
        ".hword 0xf857, 0xbbff, 0x503f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x0034, 0xea00\n"
        ".hword 0x3003, 0xe093, 0x0013, 0x2a00\n"
        ".hword 0x2009, 0xe252, 0xf850, 0xbbff\n"
        ".hword 0x4a23, 0xe1a0, 0x4084, 0xe08b\n"
        ".hword 0x40b0, 0xe1d4, 0x500f, 0xe204\n"
        ".hword 0x4224, 0xe1a0, 0x601f, 0xe204\n"
        ".hword 0x42a4, 0xe1a0, 0x803f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x7d82, 0xe28b\n"
        ".hword 0x7006, 0xe087, 0x7304, 0xe7d7\n"
        ".hword 0x3513, 0xe1b0, 0x6000, 0x2266\n"
        ".hword 0x2005, 0xe052, 0xf840, 0xbbff\n"
        ".hword 0x5007, 0xe088, 0x001e, 0xea00\n"
        ".hword 0x2009, 0xe252, 0xf83c, 0xbbff\n"
        ".hword 0x4fa3, 0xe1a0, 0x3083, 0xe1a0\n"
        ".hword 0x5d23, 0xe1a0, 0x3303, 0xe1a0\n"
        ".hword 0x2007, 0xe252, 0xf836, 0xbbff\n"
        ".hword 0x6a43, 0xe1a0, 0x3603, 0xe1a0\n"
        ".hword 0x200c, 0xe252, 0xf832, 0xbbff\n"
        ".hword 0x0011, 0xea00\n"
    );
};

// DECOMP_FUNC(0x0017cdb4, 492)
extern "C" __attribute__((naked)) void func_0017cdb4() {
    asm volatile(
        ".arm\n"
        ".hword 0x440c, 0xe92d, 0x9200, 0xe51b\n"
        ".hword 0x2c02, 0xe24b, 0x3809, 0xe1a0\n"
        ".hword 0x6c23, 0xe1a0, 0x70ff, 0xe209\n"
        ".hword 0x3006, 0xe087, 0x3001, 0xe283\n"
        ".hword 0x80c3, 0xe1a0, 0x3409, 0xe1a0\n"
        ".hword 0xcc23, 0xe1a0, 0x300c, 0xe086\n"
        ".hword 0x9c29, 0xe1a0, 0x3001, 0xe283\n"
        ".hword 0xe0c3, 0xe1a0, 0x3009, 0xe08c\n"
        ".hword 0x3001, 0xe283, 0x40c3, 0xe1a0\n"
        ".hword 0x3004, 0xe592, 0x7086, 0xe087\n"
        ".hword 0x20ff, 0xe203, 0x5002, 0xe089\n"
        ".hword 0x608c, 0xe086, 0x700c, 0xe087\n"
        ".hword 0x840e, 0xe188, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x8804, 0xe188\n"
        ".hword 0x8c05, 0xe188, 0xc089, 0xe08c\n"
        ".hword 0x8000, 0xe58b, 0x7002, 0xe287\n"
        ".hword 0x8147, 0xe1a0, 0xc002, 0xe08c\n"
        ".hword 0xc002, 0xe28c, 0x6009, 0xe086\n"
        ".hword 0x714c, 0xe1a0, 0xc803, 0xe1a0\n"
        ".hword 0xcc2c, 0xe1a0, 0x6002, 0xe286\n"
        ".hword 0x9082, 0xe089, 0x900c, 0xe089\n"
        ".hword 0x6146, 0xe1a0, 0x8406, 0xe188\n"
        ".hword 0x9002, 0xe289, 0x9149, 0xe1a0\n"
        ".hword 0x8807, 0xe188, 0x8c09, 0xe188\n"
        ".hword 0x8200, 0xe5ab, 0x800c, 0xe082\n"
        ".hword 0x208c, 0xe082, 0x3403, 0xe1a0\n"
        ".hword 0x2c23, 0xe082, 0x8001, 0xe288\n"
        ".hword 0xe404, 0xe18e, 0xe805, 0xe18e\n"
        ".hword 0x80c8, 0xe1a0, 0x2002, 0xe282\n"
        ".hword 0x3407, 0xe186, 0x9809, 0xe183\n"
        ".hword 0x2142, 0xe1a0, 0xec08, 0xe18e\n"
        ".hword 0xe200, 0xe5ab, 0x9c02, 0xe189\n"
        ".hword 0x9200, 0xe58b, 0xbb01, 0xe24b\n"
        ".hword 0x840c, 0xe8bd, 0x3403, 0xe1b0\n"
        ".hword 0x0012, 0x2a00, 0x2008, 0xe252\n"
        ".hword 0xf865, 0xbbff, 0x4a23, 0xe1a0\n"
        ".hword 0x4084, 0xe08b, 0x40b0, 0xe1d4\n"
        ".hword 0x7a02, 0xe28b, 0x74a4, 0xe7d7\n"
        ".hword 0x500f, 0xe204, 0x4224, 0xe1a0\n"
        ".hword 0x601f, 0xe204, 0x6007, 0xe086\n"
        ".hword 0x42a4, 0xe1a0, 0x3513, 0xe1b0\n"
        ".hword 0x6000, 0x2266, 0x2005, 0xe052\n"
        ".hword 0xf857, 0xbbff, 0x503f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x0034, 0xea00\n"
        ".hword 0x3003, 0xe093, 0x0013, 0x2a00\n"
        ".hword 0x2009, 0xe252, 0xf850, 0xbbff\n"
        ".hword 0x4a23, 0xe1a0, 0x4084, 0xe08b\n"
        ".hword 0x40b0, 0xe1d4, 0x500f, 0xe204\n"
        ".hword 0x4224, 0xe1a0, 0x601f, 0xe204\n"
        ".hword 0x42a4, 0xe1a0, 0x803f, 0xe204\n"
        ".hword 0x4324, 0xe1a0, 0x7d82, 0xe28b\n"
        ".hword 0x7006, 0xe087, 0x7304, 0xe7d7\n"
        ".hword 0x3513, 0xe1b0, 0x6000, 0x2266\n"
        ".hword 0x2005, 0xe052, 0xf840, 0xbbff\n"
        ".hword 0x5007, 0xe088, 0x001e, 0xea00\n"
        ".hword 0x2009, 0xe252, 0xf83c, 0xbbff\n"
        ".hword 0x4fa3, 0xe1a0, 0x3083, 0xe1a0\n"
        ".hword 0x5d23, 0xe1a0, 0x3303, 0xe1a0\n"
        ".hword 0x2007, 0xe252, 0xf836, 0xbbff\n"
        ".hword 0x6a43, 0xe1a0, 0x3603, 0xe1a0\n"
        ".hword 0x200c, 0xe252, 0xf832, 0xbbff\n"
        ".hword 0x0011, 0xea00\n"
    );
};

// DECOMP_FUNC(0x003a1f20, 508)
extern "C" u32 __h18_lift_003a1f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a1f20");
extern "C" u32 __h18_lift_003a1f20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r2 = _cfg_rd32((r0 + 0x860u));
    r0 = _cfg_rd32((r0 + 0x37cu));
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_003a1f64; case 1u: goto L_003a1f6c; case 2u: goto L_003a1f6c; case 3u: goto L_003a1f74; case 4u: goto L_003a1f74; case 5u: goto L_003a1f74; case 6u: goto L_003a1f7c; case 7u: goto L_003a1f84; case 8u: goto L_003a1f8c; default: break; } }
    goto L_003a1f90;
L_003a1f64:;
    r1 = 0x0u;
    goto L_003a1f90;
L_003a1f6c:;
    r1 = 0x1u;
    goto L_003a1f90;
L_003a1f74:;
    r1 = 0x2u;
    goto L_003a1f90;
L_003a1f7c:;
    r1 = 0xbu;
    goto L_003a1f90;
L_003a1f84:;
    r1 = 0x3u;
    goto L_003a1f90;
L_003a1f8c:;
    r1 = 0x4u;
L_003a1f90:;
    r3 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = r3;
    r0 = (r6) + (0x380u);
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r11 = _cfg_rd32((r6 + 0x37cu));
    r0 = 0x1u;
    r3 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = r3;
    r1 = 0x64u;
    r0 = (r6) + (0x380u);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x860u));
    r0 = r6;
    r0 = __h18_call_003a09bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_003a2114; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_003a2114; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_003a2114; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003a2114; }
L_003a200c:;
    r0 = _cfg_rd32((r6 + 0x860u));
    r1 = (r0) + ((r0 << 11u));
    r2 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r2);
    r1 = (r6) + ((r1 << 1u));
    r0 = (r6) + ((r0 << 2u));
    r8 = (r1) + (0xc00u);
    r10 = (r0) + (0x880u);
    r8 = (r8) + (0x94u);
    r0 = r10;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r9 = r0;
    r0 = r10;
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a2090; }
L_003a2050:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a206c; }
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a2084; }
L_003a206c:;
    r0 = (r9) + (r4);
    r2 = 0x0u;
    r3 = (r8) + ((r0 << 2u));
    r1 = (r4) + (0x1u);
    r0 = r6;
    r0 = __h18_call_0022f364(r0, r1, r2, r3);
L_003a2084:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_003a2050; }
L_003a2090:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r10 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003a20c8; }
    r0 = r10;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = (r8) + ((r0 << 2u));
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r3 = r4;
    r2 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0022f364(r0, r1, r2, r3);
L_003a20c8:;
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r3 = _cfg_rd32((r6 + 0x85cu));
    r4 = (r6) + (0x800u);
    r1 = r0;
    r4 = (r4) + (0x5cu);
    r2 = r5;
    r0 = r3;
    r0 = __h18_call_0023347c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    sp = (sp) + (0xcu);
    r1 = r11;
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
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003a2114:;
    r5 = 0x1u;
    goto L_003a200c;
    return r0;
};

// DECOMP_FUNC(0x0025c888, 544)
extern "C" u32 __h18_lift_0025c888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c888");
extern "C" u32 __h18_lift_0025c888(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0025c88c:;
    r6 = r1;
    r7 = r0;
    r0 = _cfg_rd32((r1 + 0x98u));
    r5 = r2;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0025c8e8; }
    r4 = _cfg_rd32((r7 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c8e8; }
L_0025c8b0:;
    r0 = _cfg_rd32((r4 + 0x98u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0025c8dc; }
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd32((r6 + 0x90u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0025c8dc; }
    r2 = r5;
    r1 = r4;
    r0 = r7;
    r0 = __h18_lift_0025c888(r0, r1, r2, r3);
L_0025c8dc:;
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c8b0; }
L_0025c8e8:;
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z) { goto L_0025ca38; }
    r0 = _cfg_rd32((r6 + 0x98u));
    r8 = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0025c93c; }
    r4 = _cfg_rd32((r6 + 0x90u));
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c920; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r8);
    _cfg_wr32((r4 + 0x24u), r8);
    _cfg_wr32((r4 + 0x28u), r8);
L_0025c920:;
    r0 = _cfg_rd32((r5 + 0x90u));
    r12 = _cfg_rd32((r6 + 0x90u));
    r3 = _cfg_rd16((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r12;
    r0 = __h18_call_0025cc14(r0, r1, r2, r3);
L_0025c93c:;
    r0 = _cfg_rd32((r6 + 0x98u));
    r2 = 0x0u;
    r0 = (r0) | (0x2u);
    _cfg_wr32((r6 + 0x98u), r0);
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r6 + 0x94u), r0);
    r1 = _cfg_rd32((r7 + 0x8cu));
    r4 = r1; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0025c978; }
L_0025c960:;
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { goto L_0025c97c; }
    r1 = _cfg_rd32((r1 + 0xacu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c960; }
L_0025c978:;
    r2 = r8;
L_0025c97c:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    r1 = 0x0u;
    if (Z) { goto L_0025c9a0; }
L_0025c988:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_0025c9a4; }
    r0 = _cfg_rd32((r0 + 0xacu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c988; }
L_0025c9a0:;
    r1 = r8;
L_0025c9a4:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_0025ca38; }
    r1 = _cfg_rd32((r5 + 0x90u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ca38; }
L_0025c9b8:;
    r0 = _cfg_rd32((r4 + 0x98u));
    r0 = (r0) & (0x3u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_0025ca2c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ca38; }
    r0 = _cfg_rd32((r4 + 0x98u));
    r2 = r4;
    r1 = r2;
    r0 = (r0) & ~(0x2u);
    _cfg_wr32((r4 + 0x98u), r0);
    r0 = r7;
    _cfg_wr32((r4 + 0x94u), r8);
    r0 = __h18_lift_0025c888(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x8cu));
    r0 = _cfg_rd32((r5 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ca98; }
L_0025ca08:;
    r2 = _cfg_rd32((r1 + 0x98u));
    r2 = (r2) & (0x3u);
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r1 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_0025ca3c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025ca4c; }
    goto L_0025ca98;
L_0025ca2c:;
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c9b8; }
L_0025ca38:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0025ca3c:;
    r1 = _cfg_rd32((r1 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025ca08; }
    goto L_0025ca98;
L_0025ca4c:;
    r2 = r4;
    r0 = r7;
    r0 = __h18_lift_0025c888(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x8cu));
    r0 = _cfg_rd32((r5 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025ca98; }
L_0025ca68:;
    r2 = _cfg_rd32((r1 + 0x98u));
    r2 = (r2) & (0x3u);
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r1 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_0025ca8c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025ca4c; }
    goto L_0025ca98;
L_0025ca8c:;
    r1 = _cfg_rd32((r1 + 0xacu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025ca68; }
L_0025ca98:;
    r2 = r4;
    r1 = r5;
    r0 = r7;
    goto L_0025c88c;
    return r0;
};

// DECOMP_FUNC(0x0016dea0, 572)
extern "C" __attribute__((naked)) void func_0016dea0() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0163, 0xeb00\n"
        ".hword 0xc050, 0xe24f, 0xc006, 0xe7dc\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x0001, 0xe31c, 0x00da, 0x1b00\n"
        ".hword 0xb008, 0xe28b, 0x0002, 0xe31c\n"
        ".hword 0x00d7, 0x1b00, 0xba02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x0004, 0xe31c\n"
        ".hword 0x00d3, 0x1b00, 0xb008, 0xe28b\n"
        ".hword 0x0008, 0xe31c, 0x00d0, 0x1b00\n"
        ".hword 0xba02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0xa024, 0xe590\n"
        ".hword 0xb0ab, 0xe08a, 0x0010, 0xe31c\n"
        ".hword 0x00c9, 0x1b00, 0xac02, 0xe28a\n"
        ".hword 0xbc02, 0xe28b, 0x0020, 0xe31c\n"
        ".hword 0x00c5, 0x1b00, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0xc000, 0xe5c5\n"
        ".hword 0xc001, 0xe5c5, 0xc008, 0xe5c5\n"
        ".hword 0xc009, 0xe5c5, 0x60ac, 0xe28f\n"
        ".hword 0xc10c, 0xe796, 0x600c, 0xe086\n"
        ".hword 0x3713, 0xe1a0, 0x2007, 0xe052\n"
        ".hword 0x800a, 0xe1a0, 0xc00e, 0xe1a0\n"
        ".hword 0x0138, 0xbb00, 0xa008, 0xe1a0\n"
        ".hword 0xe00c, 0xe1a0, 0xf006, 0xe1a0\n"
        ".hword 0xcea3, 0xe1a0, 0x3183, 0xe1a0\n"
        ".hword 0x2003, 0xe252, 0x0131, 0xbb00\n"
        ".hword 0xa024, 0xe590, 0xb0ab, 0xe08a\n"
        ".hword 0x0002, 0xe35c, 0x0006, 0x1a00\n"
        ".hword 0xc009, 0xe3a0, 0x0284, 0xeb00\n"
        ".hword 0xac02, 0xe28a, 0xbc02, 0xe28b\n"
        ".hword 0x0281, 0xeb00, 0xac02, 0xe24a\n"
        ".hword 0xbc02, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0010, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x008a, 0x1a00, 0x5034, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xac02, 0xe28a, 0xbc02, 0xe28b\n"
        ".hword 0x4004, 0xe49d, 0x0020, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0081, 0x1a00\n"
        ".hword 0x5010, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0x08a0, 0x0000, 0x08ec, 0x0000\n"
        ".hword 0x09b4, 0x0000, 0x0e30, 0x0000\n"
        ".hword 0x0e54, 0x0000, 0x0ff8, 0x0000\n"
        ".hword 0x1250, 0x0000, 0x15a4, 0x0000\n"
        ".hword 0x17dc, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x1b1c, 0x0000, 0x1b38, 0x0000\n"
        ".hword 0x1b80, 0x0000, 0x1de4, 0x0000\n"
        ".hword 0x1e08, 0x0000, 0x1ea8, 0x0000\n"
        ".hword 0x1fac, 0x0000, 0x20b4, 0x0000\n"
        ".hword 0x219c, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x0102, 0xe313, 0x0030, 0x0a00\n"
        ".hword 0x3003, 0xe083, 0x2001, 0xe242\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0x3713, 0xe1a0\n"
        ".hword 0x2007, 0xe052, 0x700e, 0xe1a0\n"
        ".hword 0x800a, 0xe1a0, 0x00e9, 0xbb00\n"
        ".hword 0xe007, 0xe1a0, 0xa008, 0xe1a0\n"
        ".hword 0xc000, 0xe5c5, 0xc001, 0xe5c5\n"
        ".hword 0xc008, 0xe5c5, 0xc009, 0xe5c5\n"
        ".hword 0x004e, 0xea00\n"
    );
};

// DECOMP_FUNC(0x001744a0, 572)
extern "C" __attribute__((naked)) void func_001744a0() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0163, 0xeb00\n"
        ".hword 0xc050, 0xe24f, 0xc006, 0xe7dc\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x0001, 0xe31c, 0x00da, 0x1b00\n"
        ".hword 0xb008, 0xe28b, 0x0002, 0xe31c\n"
        ".hword 0x00d7, 0x1b00, 0xbb02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x0004, 0xe31c\n"
        ".hword 0x00d3, 0x1b00, 0xb008, 0xe28b\n"
        ".hword 0x0008, 0xe31c, 0x00d0, 0x1b00\n"
        ".hword 0xbb02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0xa024, 0xe590\n"
        ".hword 0xb0ab, 0xe08a, 0x0010, 0xe31c\n"
        ".hword 0x00c9, 0x1b00, 0xa080, 0xe28a\n"
        ".hword 0xb080, 0xe28b, 0x0020, 0xe31c\n"
        ".hword 0x00c5, 0x1b00, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0xc000, 0xe5c5\n"
        ".hword 0xc001, 0xe5c5, 0xc008, 0xe5c5\n"
        ".hword 0xc009, 0xe5c5, 0x60ac, 0xe28f\n"
        ".hword 0xc10c, 0xe796, 0x600c, 0xe086\n"
        ".hword 0x3713, 0xe1a0, 0x2007, 0xe052\n"
        ".hword 0x800a, 0xe1a0, 0xc00e, 0xe1a0\n"
        ".hword 0x0138, 0xbb00, 0xa008, 0xe1a0\n"
        ".hword 0xe00c, 0xe1a0, 0xf006, 0xe1a0\n"
        ".hword 0xcea3, 0xe1a0, 0x3183, 0xe1a0\n"
        ".hword 0x2003, 0xe252, 0x0131, 0xbb00\n"
        ".hword 0xa024, 0xe590, 0xb0ab, 0xe08a\n"
        ".hword 0x0002, 0xe35c, 0x0006, 0x1a00\n"
        ".hword 0xc009, 0xe3a0, 0x0284, 0xeb00\n"
        ".hword 0xa080, 0xe28a, 0xb080, 0xe28b\n"
        ".hword 0x0281, 0xeb00, 0xa080, 0xe24a\n"
        ".hword 0xb080, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0010, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x008a, 0x1a00, 0x5034, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xa080, 0xe28a, 0xb080, 0xe28b\n"
        ".hword 0x4004, 0xe49d, 0x0020, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0081, 0x1a00\n"
        ".hword 0x5010, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0x08a0, 0x0000, 0x08ec, 0x0000\n"
        ".hword 0x09b4, 0x0000, 0x0e30, 0x0000\n"
        ".hword 0x0e54, 0x0000, 0x0ff8, 0x0000\n"
        ".hword 0x1250, 0x0000, 0x15a4, 0x0000\n"
        ".hword 0x17dc, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x1b1c, 0x0000, 0x1b38, 0x0000\n"
        ".hword 0x1b80, 0x0000, 0x1de4, 0x0000\n"
        ".hword 0x1e08, 0x0000, 0x1ea8, 0x0000\n"
        ".hword 0x1fac, 0x0000, 0x20b4, 0x0000\n"
        ".hword 0x219c, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x0102, 0xe313, 0x0030, 0x0a00\n"
        ".hword 0x3003, 0xe083, 0x2001, 0xe242\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0x3713, 0xe1a0\n"
        ".hword 0x2007, 0xe052, 0x700e, 0xe1a0\n"
        ".hword 0x800a, 0xe1a0, 0x00e9, 0xbb00\n"
        ".hword 0xe007, 0xe1a0, 0xa008, 0xe1a0\n"
        ".hword 0xc000, 0xe5c5, 0xc001, 0xe5c5\n"
        ".hword 0xc008, 0xe5c5, 0xc009, 0xe5c5\n"
        ".hword 0x004e, 0xea00\n"
    );
};

// DECOMP_FUNC(0x0017aaa0, 572)
extern "C" __attribute__((naked)) void func_0017aaa0() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0163, 0xeb00\n"
        ".hword 0xc050, 0xe24f, 0xc006, 0xe7dc\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x0001, 0xe31c, 0x00da, 0x1b00\n"
        ".hword 0xb008, 0xe28b, 0x0002, 0xe31c\n"
        ".hword 0x00d7, 0x1b00, 0xba01, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x0004, 0xe31c\n"
        ".hword 0x00d3, 0x1b00, 0xb008, 0xe28b\n"
        ".hword 0x0008, 0xe31c, 0x00d0, 0x1b00\n"
        ".hword 0xba01, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0xa024, 0xe590\n"
        ".hword 0xb0ab, 0xe08a, 0x0010, 0xe31c\n"
        ".hword 0x00c9, 0x1b00, 0xac01, 0xe28a\n"
        ".hword 0xbc01, 0xe28b, 0x0020, 0xe31c\n"
        ".hword 0x00c5, 0x1b00, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0xc000, 0xe5c5\n"
        ".hword 0xc001, 0xe5c5, 0xc008, 0xe5c5\n"
        ".hword 0xc009, 0xe5c5, 0x60ac, 0xe28f\n"
        ".hword 0xc10c, 0xe796, 0x600c, 0xe086\n"
        ".hword 0x3713, 0xe1a0, 0x2007, 0xe052\n"
        ".hword 0x800a, 0xe1a0, 0xc00e, 0xe1a0\n"
        ".hword 0x0138, 0xbb00, 0xa008, 0xe1a0\n"
        ".hword 0xe00c, 0xe1a0, 0xf006, 0xe1a0\n"
        ".hword 0xcea3, 0xe1a0, 0x3183, 0xe1a0\n"
        ".hword 0x2003, 0xe252, 0x0131, 0xbb00\n"
        ".hword 0xa024, 0xe590, 0xb0ab, 0xe08a\n"
        ".hword 0x0002, 0xe35c, 0x0006, 0x1a00\n"
        ".hword 0xc009, 0xe3a0, 0x0284, 0xeb00\n"
        ".hword 0xac01, 0xe28a, 0xbc01, 0xe28b\n"
        ".hword 0x0281, 0xeb00, 0xac01, 0xe24a\n"
        ".hword 0xbc01, 0xe24b, 0x4000, 0xe59d\n"
        ".hword 0x0010, 0xe314, 0xe00c, 0xe28f\n"
        ".hword 0x008a, 0x1a00, 0x5034, 0xe28f\n"
        ".hword 0x610c, 0xe795, 0xf005, 0xe086\n"
        ".hword 0xac01, 0xe28a, 0xbc01, 0xe28b\n"
        ".hword 0x4004, 0xe49d, 0x0020, 0xe314\n"
        ".hword 0xe00c, 0xe28f, 0x0081, 0x1a00\n"
        ".hword 0x5010, 0xe28f, 0x610c, 0xe795\n"
        ".hword 0xf005, 0xe086, 0xb00a, 0xe04b\n"
        ".hword 0xb08b, 0xe1a0, 0x9010, 0xe8bd\n"
        ".hword 0x08a0, 0x0000, 0x08ec, 0x0000\n"
        ".hword 0x09b4, 0x0000, 0x0e30, 0x0000\n"
        ".hword 0x0e54, 0x0000, 0x0ff8, 0x0000\n"
        ".hword 0x1250, 0x0000, 0x15a4, 0x0000\n"
        ".hword 0x17dc, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x1b1c, 0x0000, 0x1b38, 0x0000\n"
        ".hword 0x1b80, 0x0000, 0x1de4, 0x0000\n"
        ".hword 0x1e08, 0x0000, 0x1ea8, 0x0000\n"
        ".hword 0x1fac, 0x0000, 0x20b4, 0x0000\n"
        ".hword 0x219c, 0x0000, 0x04a0, 0x0000\n"
        ".hword 0x0102, 0xe313, 0x0030, 0x0a00\n"
        ".hword 0x3003, 0xe083, 0x2001, 0xe242\n"
        ".hword 0xc008, 0xe555, 0x6001, 0xe555\n"
        ".hword 0x0006, 0xe15c, 0xc006, 0xc1a0\n"
        ".hword 0x0009, 0xe35c, 0xc003, 0x03a0\n"
        ".hword 0x6e23, 0xe1a0, 0x000c, 0xe156\n"
        ".hword 0x6001, 0xa286, 0x0009, 0xe356\n"
        ".hword 0xc006, 0xb1a0, 0x7004, 0xb3a0\n"
        ".hword 0x7001, 0xa3a0, 0x3713, 0xe1a0\n"
        ".hword 0x2007, 0xe052, 0x700e, 0xe1a0\n"
        ".hword 0x800a, 0xe1a0, 0x00e9, 0xbb00\n"
        ".hword 0xe007, 0xe1a0, 0xa008, 0xe1a0\n"
        ".hword 0xc000, 0xe5c5, 0xc001, 0xe5c5\n"
        ".hword 0xc008, 0xe5c5, 0xc009, 0xe5c5\n"
        ".hword 0x004e, 0xea00\n"
    );
};

// DECOMP_FUNC(0x003711b8, 644)
extern "C" u32 __h18_lift_003711b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003711b8");
extern "C" u32 __h18_lift_003711b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r7 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r4 = 0x0u;
    r9 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_0037140c; }
L_003711e0:;
    r0 = _cfg_rd32((r5 + 0x8u));
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371210; }
    r0 = (r0) + ((r4 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
L_00371210:;
    _cfg_wr32((sp + 0x8u), r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003712f4; case 1u: goto L_0037123c; case 2u: goto L_0037124c; case 3u: goto L_0037125c; case 4u: goto L_0037126c; case 5u: goto L_0037127c; default: break; } }
    goto L_003712f4;
L_0037123c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00371288; }
    goto L_00371290;
L_0037124c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00371288; }
    goto L_00371290;
L_0037125c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00371288; }
    goto L_00371290;
L_0037126c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00371288; }
    goto L_00371290;
L_0037127c:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371290; }
L_00371288:;
    r6 = (r1) + (r0);
    goto L_00371294;
L_00371290:;
    r6 = r10;
L_00371294:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r8 = sp;
    { u32 _a = (r0 + 0xc0u); u32 _wb = (r0 + 0xc0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_003712fc; }
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003712fc; }
    r1 = _cfg_rd32(sp);
    r0 = (r0) - (r1);
    r0 = (r0) - (0x1cu);
    r0 = _cfg_asr32(r0, 4u);
    goto L_00371300;
L_003712f4:;
    r0 = r10;
    goto L_00371300;
L_003712fc:;
    r0 = (~(0x0u));
L_00371300:;
    r3 = _cfg_rd32((r7 + 0x164u));
    r1 = _cfg_rd32((r5 + 0x24u));
    r8 = (sp) + (0x8u);
    r6 = _cfg_rd32((r3 + (r0 << 2u)));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = __h18_call_003e608c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r6 + 0x8u)); }
    if (Z) { goto L_00371344; }
    r0 = _cfg_rd32((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r6 + 0x10u)); }
    if (Z || (N != V)) { r2 = 0x0u; }
    if (!Z && (N == V)) { r2 = _cfg_rd32(r0); }
L_00371344:;
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_0037377c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00371414; }
L_00371360:;
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = _cfg_rd32((r5 + 0x44u));
    r0 = (r0) + (r1);
    _cfg_wr32((r2 + (r4 << 2u)), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = __h18_call_003e608c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r6 + 0x8u)); }
    if (Z) { goto L_003713a0; }
    r0 = _cfg_rd32((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((r6 + 0x10u)); }
    if (Z || (N != V)) { r2 = 0x0u; }
    if (!Z && (N == V)) { r2 = _cfg_rd32(r0); }
L_003713a0:;
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_0037377c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r1 + (r4 << 2u)), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = __h18_call_003e608c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00371400; }
    r2 = _cfg_rd32((r6 + 0x8u));
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_0037377c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00371428; }
L_003713f0:;
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = _cfg_rd32((r5 + 0x54u));
    r1 = (r1) + (r0);
    _cfg_wr32((r2 + (r4 << 2u)), r1);
L_00371400:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (N != V) { goto L_003711e0; }
L_0037140c:;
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
L_00371414:;
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    goto L_00371360;
L_00371428:;
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    goto L_003713f0;
    return r0;
};

// DECOMP_FUNC(0x003726b4, 644)
extern "C" __attribute__((naked)) void func_003726b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0000, 0xe3a0, 0x8000, 0xe1a0\n"
        ".hword 0x3028, 0xe595, 0x0000, 0xe353\n"
        ".hword 0x0091, 0x0a00, 0x0008, 0xe595\n"
        ".hword 0xa000, 0xe3a0, 0x302c, 0xe5b0\n"
        ".hword 0x0000, 0xe353, 0x000a, 0x01a0\n"
        ".hword 0x0003, 0x1080, 0x0000, 0xe350\n"
        ".hword 0x7000, 0x03a0, 0x0003, 0x0a00\n"
        ".hword 0x3028, 0xe5b0, 0x0000, 0xe353\n"
        ".hword 0x7000, 0x1083, 0x700a, 0x01a0\n"
        ".hword 0x0000, 0xe591, 0x20ff, 0xe3c2\n"
        ".hword 0x4001, 0xe1a0, 0x6001, 0xe382\n"
        ".hword 0x3008, 0xe590, 0x2004, 0xe3a0\n"
        ".hword 0x1068, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x0000, 0xe350\n"
        ".hword 0x0017, 0x0a00, 0x2005, 0xe1a0\n"
        ".hword 0x3004, 0xe1a0, 0x1007, 0xe1a0\n"
        ".hword 0x13fd, 0xebfb, 0x4000, 0xe1a0\n"
        ".hword 0x1076, 0xe6af, 0x1082, 0xebfb\n"
        ".hword 0x0102, 0xe210, 0xf000, 0xe320\n"
        ".hword 0x0002, 0x4a00, 0x0000, 0xe354\n"
        ".hword 0x000d, 0x1a00, 0x000b, 0xea00\n"
        ".hword 0x0000, 0xe354, 0x0008, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x1000, 0xe590\n"
        ".hword 0x0004, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe594, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1004, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x400a, 0xe1a0\n"
        ".hword 0x8102, 0xe388, 0x0102, 0xe208\n"
        ".hword 0x0000, 0xe350, 0x0008, 0xb1a0\n"
        ".hword 0x005b, 0xba00, 0x4268, 0xe585\n"
        ".hword 0x0008, 0xe594, 0x4000, 0xe3a0\n"
        ".hword 0x7010, 0xe590, 0x0000, 0xe357\n"
        ".hword 0x904c, 0xc285, 0x004f, 0xda00\n"
        ".hword 0x0268, 0xe595, 0x0008, 0xe590\n"
        ".hword 0x2014, 0xe5b0, 0x0000, 0xe352\n"
        ".hword 0x0002, 0x1080, 0x000a, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x6000, 0x03a0\n"
        ".hword 0x0004, 0x0a00, 0x0204, 0xe080\n"
        ".hword 0x1028, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x6000, 0x1081, 0x600a, 0x01a0\n"
        ".hword 0x0005, 0xe1a0, 0x1010, 0xe596\n"
        ".hword 0x0009, 0xe351, 0x0004, 0x0a00\n"
        ".hword 0x000a, 0xe351, 0x001c, 0x0a00\n"
        ".hword 0x000b, 0xe351, 0x0000, 0x13a0\n"
        ".hword 0x001e, 0x0a00, 0x1268, 0xe595\n"
        ".hword 0x1034, 0xe591, 0x0104, 0xe781\n"
        ".hword 0x1010, 0xe596, 0x0009, 0xe351\n"
        ".hword 0x1014, 0x0596, 0x0000, 0x0351\n"
        ".hword 0x001b, 0x0a00, 0x1268, 0xe595\n"
        ".hword 0x2008, 0xe596, 0x1044, 0xe591\n"
        ".hword 0x0002, 0xe080, 0x0104, 0xe781\n"
        ".hword 0x0268, 0xe595, 0x0024, 0xe590\n"
        ".hword 0x1104, 0xe080, 0x0000, 0xe3a0\n"
        ".hword 0xa000, 0xe581, 0x1010, 0xe596\n"
        ".hword 0x0009, 0xe351, 0x0012, 0x0a00\n"
        ".hword 0x000a, 0xe351, 0x0014, 0x0a00\n"
        ".hword 0x000b, 0xe351, 0x0019, 0x1a00\n"
        ".hword 0x0024, 0xea00, 0x0258, 0xe595\n"
        ".hword 0x1000, 0xe590, 0x1010, 0xe591\n"
        ".hword 0xff31, 0xe12f, 0xffe0, 0xeaff\n"
        ".hword 0x0260, 0xe595, 0x1000, 0xe590\n"
        ".hword 0x1010, 0xe591, 0xff31, 0xe12f\n"
        ".hword 0xffdb, 0xeaff, 0x0268, 0xe595\n"
        ".hword 0x0044, 0xe590, 0x9104, 0xe780\n"
        ".hword 0xffe4, 0xeaff, 0x1014, 0xe596\n"
        ".hword 0x0000, 0xe351, 0x0e27, 0x0285\n"
        ".hword 0x0006, 0xea00, 0x126c, 0xe595\n"
        ".hword 0x00bc, 0xe5b1, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x1080, 0x0012, 0x0a00\n"
        ".hword 0x1008, 0xe596, 0x0001, 0xe080\n"
        ".hword 0x1268, 0xe595, 0x1054, 0xe591\n"
        ".hword 0x0104, 0xe781, 0x4001, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xffaf, 0xbaff\n"
        ".hword 0x0028, 0xe5b5, 0x1240, 0xe595\n"
        ".hword 0x000c, 0xe590, 0x1000, 0xe580\n"
        ".hword 0x0008, 0xe1a0, 0x87f0, 0xe8bd\n"
        ".hword 0x026c, 0xe595, 0x10c0, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0xffec, 0x1aff, 0x000a, 0xe1a0\n"
        ".hword 0xffea, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x003513dc, 700)
extern "C" __attribute__((naked)) void engine_func_003513dc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff8, 0xe92d, 0xa000, 0xe1a0\n"
        ".hword 0xc9af, 0xebfd, 0x000c, 0xe59a\n"
        ".hword 0x0007, 0xe350, 0x002d, 0x0a00\n"
        ".hword 0x000c, 0xe59a, 0x0006, 0xe350\n"
        ".hword 0x002a, 0x0a00, 0x000c, 0xe59a\n"
        ".hword 0x0000, 0xe350, 0x000a, 0x1a00\n"
        ".hword 0x0011, 0xe5da, 0x0000, 0xe350\n"
        ".hword 0x000a, 0x01a0, 0xfd09, 0x0bff\n"
        ".hword 0x0011, 0xe5da, 0x0001, 0xe350\n"
        ".hword 0x000a, 0x01a0, 0xfda5, 0x0bff\n"
        ".hword 0x000c, 0xe59a, 0x0007, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x000c, 0xe59a\n"
        ".hword 0x0008, 0xe350, 0x0005, 0x1a00\n"
        ".hword 0x0002, 0xea00, 0x000a, 0xe1a0\n"
        ".hword 0x4ff8, 0xe8bd, 0xc973, 0xeafd\n"
        ".hword 0x1002, 0xe3a0, 0x100c, 0xe58a\n"
        ".hword 0x000c, 0xe59a, 0x0002, 0xe350\n"
        ".hword 0x0009, 0x1a00, 0x1000, 0xe3a0\n"
        ".hword 0x7001, 0xe3a0, 0x154c, 0xe5ca\n"
        ".hword 0x1130, 0xe58a, 0x1134, 0xe58a\n"
        ".hword 0x1140, 0xe58a, 0x1144, 0xe58a\n"
        ".hword 0x1150, 0xe58a, 0x1154, 0xe58a\n"
        ".hword 0x700c, 0xe58a, 0x000c, 0xe59a\n"
        ".hword 0x0001, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x000c, 0xe59a, 0x0005, 0xe350\n"
        ".hword 0x0005, 0x0a00, 0x0036, 0xea00\n"
        ".hword 0x0020, 0xe28a, 0x9ea9, 0xebf7\n"
        ".hword 0x000a, 0xe1a0, 0x4ff8, 0xe8bd\n"
        ".hword 0xc958, 0xeafd, 0x0154, 0xe59a\n"
        ".hword 0x1150, 0xe59a, 0x0001, 0xe190\n"
        ".hword 0x002d, 0x1a00, 0x0134, 0xe59a\n"
        ".hword 0x1130, 0xe59a, 0x500a, 0xe1a0\n"
        ".hword 0x0001, 0xe190, 0x9000, 0x13a0\n"
        ".hword 0x0027, 0x0a00, 0x4109, 0xe085\n"
        ".hword 0x046c, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0020, 0xba00, 0x0474, 0xe594\n"
        ".hword 0x147c, 0xe594, 0x8b01, 0xe284\n"
        ".hword 0x807c, 0xe288, 0x6001, 0xe040\n"
        ".hword 0x0000, 0xe356, 0x7389, 0xc085\n"
        ".hword 0x0018, 0xda00, 0x1e13, 0xe285\n"
        ".hword 0x047c, 0xe594, 0x0006, 0xe891\n"
        ".hword 0x3fc0, 0xe1a0, 0x3e23, 0xe080\n"
        ".hword 0x300f, 0xe3c3, 0x0003, 0xe040\n"
        ".hword 0x0180, 0xe087, 0x3030, 0xe590\n"
        ".hword 0x0034, 0xe590, 0x1001, 0xe053\n"
        ".hword 0x0002, 0xe0d0, 0x000b, 0x5a00\n"
        ".hword 0x046c, 0xe594, 0x0100, 0xe085\n"
        ".hword 0x02ec, 0xe590, 0x1000, 0xe590\n"
        ".hword 0x101c, 0xe591, 0xff31, 0xe12f\n"
        ".hword 0x047c, 0xe594, 0x6001, 0xe246\n"
        ".hword 0x0001, 0xe280, 0x0000, 0xe588\n"
        ".hword 0x0000, 0xe356, 0xffe6, 0xcaff\n"
        ".hword 0x9001, 0xe289, 0x0002, 0xe359\n"
        ".hword 0xffd7, 0xbaff, 0x0018, 0xe59a\n"
        ".hword 0x400a, 0xe1a0, 0x100d, 0xe1a0\n"
        ".hword 0x0000, 0xe590, 0xa3d1, 0xebfb\n"
        ".hword 0x0000, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x002e, 0x0a00, 0x0484, 0xe594\n"
        ".hword 0x5000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x000b, 0xda00, 0x0548, 0xe594\n"
        ".hword 0x0005, 0xe150, 0x0004, 0x0a00\n"
        ".hword 0x0105, 0xe084, 0x1528, 0xe590\n"
        ".hword 0x0018, 0xe594, 0x0000, 0xe590\n"
        ".hword 0xa3a7, 0xebfb, 0x0484, 0xe594\n"
        ".hword 0x5001, 0xe285, 0x0005, 0xe150\n"
        ".hword 0xfff3, 0xcaff, 0x02e8, 0xe594\n"
        ".hword 0x5000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x000d, 0xda00, 0x046c, 0xe594\n"
        ".hword 0x0005, 0xe150, 0x0470, 0x1594\n"
        ".hword 0x0005, 0x1150, 0x0004, 0x0a00\n"
        ".hword 0x0105, 0xe084, 0x144c, 0xe590\n"
        ".hword 0x0018, 0xe594, 0x0000, 0xe590\n"
        ".hword 0xa395, 0xebfb, 0x02e8, 0xe594\n"
        ".hword 0x5001, 0xe285, 0x0005, 0xe150\n"
        ".hword 0xfff1, 0xcaff, 0x01c4, 0xe594\n"
        ".hword 0x5000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0008, 0xda00, 0x0105, 0xe084\n"
        ".hword 0x12c8, 0xe590, 0x0018, 0xe594\n"
        ".hword 0x0000, 0xe590, 0xa388, 0xebfb\n"
        ".hword 0x01c4, 0xe594, 0x5001, 0xe285\n"
        ".hword 0x0005, 0xe150, 0xfff6, 0xcaff\n"
        ".hword 0x000c, 0xe59a, 0x0004, 0xe350\n"
        ".hword 0x000a, 0x11a0, 0xfa75, 0x1bff\n"
        ".hword 0x000a, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xfaca, 0xebff, 0x000a, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0xfbd4, 0xebff\n"
        ".hword 0x000a, 0xe1a0, 0x4ff8, 0xe8bd\n"
        ".hword 0xc8e2, 0xeafd\n"
    );
};

// DECOMP_FUNC(0x003723f0, 708)
extern "C" __attribute__((naked)) void battle_func_003723f0() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x7000, 0xe1a0, 0x8000, 0xe3a0\n"
        ".hword 0x4008, 0xe590, 0x0000, 0xe591\n"
        ".hword 0x2004, 0xe3a0, 0x10c8, 0xe3a0\n"
        ".hword 0x3008, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x6000, 0xe1b0\n"
        ".hword 0x9000, 0xe3a0, 0x6000, 0x03a0\n"
        ".hword 0x001b, 0x0a00, 0x0a08, 0xec94\n"
        ".hword 0x0020, 0xe284, 0xa020, 0xe286\n"
        ".hword 0x0a08, 0xec86, 0x000f, 0xe890\n"
        ".hword 0x000f, 0xe88a, 0x0030, 0xe284\n"
        ".hword 0x1054, 0xe284, 0x0a08, 0xec90\n"
        ".hword 0x0030, 0xe286, 0x0a08, 0xec80\n"
        ".hword 0x0050, 0xe594, 0x0050, 0xe586\n"
        ".hword 0x0054, 0xe286, 0x3712, 0xebfd\n"
        ".hword 0x0084, 0xe286, 0x1084, 0xe284\n"
        ".hword 0x370f, 0xebfd, 0x00b4, 0xe594\n"
        ".hword 0x00b4, 0xe586, 0x00b8, 0xe594\n"
        ".hword 0x00b8, 0xe586, 0x00bc, 0xe594\n"
        ".hword 0x00bc, 0xe586, 0x00c0, 0xe594\n"
        ".hword 0x00c0, 0xe586, 0x00c4, 0xe594\n"
        ".hword 0x00c4, 0xe586, 0x90bc, 0xe586\n"
        ".hword 0x90c0, 0xe586, 0x10b4, 0xe594\n"
        ".hword 0x0000, 0xe3a0, 0x10ff, 0xe211\n"
        ".hword 0x0004, 0x0a00, 0x0001, 0xe351\n"
        ".hword 0x0012, 0x0a00, 0x0002, 0xe351\n"
        ".hword 0x002f, 0x1a00, 0x001f, 0xea00\n"
        ".hword 0x0000, 0xe595, 0x2004, 0xe3a0\n"
        ".hword 0x1018, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0026, 0x0a00\n"
        ".hword 0x20bc, 0xe594, 0x10bc, 0xe284\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x1009, 0x01a0, 0x0a06, 0xec91\n"
        ".hword 0x0a06, 0xec80, 0x001e, 0xea00\n"
        ".hword 0x0000, 0xe595, 0x2004, 0xe3a0\n"
        ".hword 0x1020, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0016, 0x0a00\n"
        ".hword 0x20bc, 0xe594, 0x10bc, 0xe284\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x1009, 0x01a0, 0x0a08, 0xec91\n"
        ".hword 0x0a08, 0xec80, 0x000e, 0xea00\n"
        ".hword 0x0000, 0xe595, 0x2004, 0xe3a0\n"
        ".hword 0x1014, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x20bc, 0xe594, 0x10bc, 0xe284\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x1009, 0x01a0, 0x0a05, 0xec91\n"
        ".hword 0x0a05, 0xec80, 0x0000, 0xe350\n"
        ".hword 0x10bc, 0xe286, 0x0001, 0x1040\n"
        ".hword 0x9000, 0x0581, 0x0000, 0x1581\n"
        ".hword 0x00b8, 0xe594, 0x10ff, 0xe210\n"
        ".hword 0x0000, 0xe3a0, 0x0004, 0x0a00\n"
        ".hword 0x0001, 0xe351, 0x0015, 0x0a00\n"
        ".hword 0x0002, 0xe351, 0x0023, 0x1a00\n"
        ".hword 0x0031, 0xea00, 0x0000, 0xe595\n"
        ".hword 0x2004, 0xe3a0, 0x1014, 0xe3a0\n"
        ".hword 0x3008, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x0000, 0xe350\n"
        ".hword 0x001a, 0x0a00, 0x10c0, 0xe5b4\n"
        ".hword 0x0000, 0xe351, 0x1004, 0x1081\n"
        ".hword 0x1009, 0x01a0, 0x100c, 0xe891\n"
        ".hword 0x400c, 0xe591, 0x1010, 0xe591\n"
        ".hword 0x1010, 0xe580, 0x400c, 0xe580\n"
        ".hword 0x100c, 0xe880, 0x000f, 0xea00\n"
        ".hword 0x0000, 0xe595, 0x2004, 0xe3a0\n"
        ".hword 0x101c, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0007, 0x0a00\n"
        ".hword 0x10c0, 0xe5b4, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x0a00, 0x1004, 0xe081\n"
        ".hword 0x0000, 0xea00, 0x1009, 0xe1a0\n"
        ".hword 0x0a07, 0xec91, 0x0a07, 0xec80\n"
        ".hword 0x0000, 0xe350, 0x10c0, 0xe286\n"
        ".hword 0x0001, 0x1040, 0x9000, 0x0581\n"
        ".hword 0x0000, 0x1581, 0x626c, 0xe587\n"
        ".hword 0x0008, 0xe597, 0xae27, 0xe287\n"
        ".hword 0x1030, 0xe280, 0x127e, 0xe891\n"
        ".hword 0x127e, 0xe88a, 0x0050, 0xe590\n"
        ".hword 0x0290, 0xe587, 0x0008, 0xe1a0\n"
        ".hword 0x87f0, 0xe8bd, 0x0000, 0xe595\n"
        ".hword 0x2004, 0xe3a0, 0x101c, 0xe3a0\n"
        ".hword 0x3008, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x0000, 0xe350\n"
        ".hword 0xffe8, 0x0aff, 0x10c0, 0xe5b4\n"
        ".hword 0x0000, 0xe351, 0xffe2, 0x0aff\n"
        ".hword 0xffdf, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x003a2b7c, 744)
extern "C" u32 __h18_lift_003a2b7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a2b7c");
extern "C" u32 __h18_lift_003a2b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x860u);
    sp = (sp) - (0xcu);
    r2 = _cfg_rd32((r0 + 0x860u));
    r0 = _cfg_rd32((r0 + 0x37cu));
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_003a2bc4; case 1u: goto L_003a2bcc; case 2u: goto L_003a2bcc; case 3u: goto L_003a2bd4; case 4u: goto L_003a2bd4; case 5u: goto L_003a2bd4; case 6u: goto L_003a2bdc; case 7u: goto L_003a2be4; case 8u: goto L_003a2bec; default: break; } }
    goto L_003a2bf0;
L_003a2bc4:;
    r1 = 0x0u;
    goto L_003a2bf0;
L_003a2bcc:;
    r1 = 0x1u;
    goto L_003a2bf0;
L_003a2bd4:;
    r1 = 0x2u;
    goto L_003a2bf0;
L_003a2bdc:;
    r1 = 0xbu;
    goto L_003a2bf0;
L_003a2be4:;
    r1 = 0x3u;
    goto L_003a2bf0;
L_003a2bec:;
    r1 = 0x4u;
L_003a2bf0:;
    r3 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = r3;
    r0 = (r6) + (0x380u);
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r11 = _cfg_rd32((r6 + 0x37cu));
    r0 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((r6 + 0x860u));
    r3 = 0x0u;
    r2 = r3;
    r1 = (r0) + (0x5au);
    r0 = (r6) + (0x380u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = r6;
    r0 = __h18_call_003a09bc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((sp + 0x8u), r0);
    r0 = _cfg_rd16((sp + 0xau));
    r0 = (r0 >> 10u);
    r0 = (r0 << 10u);
    _cfg_wr16((sp + 0xau), r0);
    r1 = _cfg_rd32(r4);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003a2c80; case 1u: goto L_003a2c94; case 2u: goto L_003a2ca8; case 3u: goto L_003a2cbc; case 4u: goto L_003a2cd0; case 5u: goto L_003a2ce4; case 6u: goto L_003a2cf8; default: break; } }
    goto L_003a2d04;
L_003a2c80:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    /* nop/hint */
    goto L_003a2d04;
L_003a2c94:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    /* nop/hint */
    goto L_003a2d04;
L_003a2ca8:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x4u));
    /* nop/hint */
    goto L_003a2d04;
L_003a2cbc:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x6u));
    /* nop/hint */
    goto L_003a2d04;
L_003a2cd0:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x8u));
    /* nop/hint */
    goto L_003a2d04;
L_003a2ce4:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0xau));
    /* nop/hint */
    goto L_003a2d04;
L_003a2cf8:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0xcu));
L_003a2d04:;
    r2 = 0x0u;
    r3 = (sp) + (0x8u);
    _cfg_wr16((sp + 0x8u), r0);
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_0022ec04(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_003a2e5c; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_003a2e5c; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V); }
    if (Z) { goto L_003a2e5c; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003a2e5c; }
L_003a2d54:;
    r0 = _cfg_rd32((r6 + 0x860u));
    r1 = (r0) + ((r0 << 11u));
    r2 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 5u)) - (r2);
    r1 = (r6) + ((r1 << 1u));
    r0 = (r6) + ((r0 << 2u));
    r8 = (r1) + (0xc00u);
    r10 = (r0) + (0x880u);
    r8 = (r8) + (0x94u);
    r0 = r10;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r9 = r0;
    r0 = r10;
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a2dd8; }
L_003a2d98:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a2db4; }
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a2dcc; }
L_003a2db4:;
    r0 = (r9) + (r4);
    r2 = 0x0u;
    r3 = (r8) + ((r0 << 2u));
    r1 = (r4) + (0x2u);
    r0 = r6;
    r0 = __h18_call_0022ec04(r0, r1, r2, r3);
L_003a2dcc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_003a2d98; }
L_003a2dd8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r10 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003a2e10; }
    r0 = r10;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = (r8) + ((r0 << 2u));
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r0) + (0x2u);
    r3 = r4;
    r2 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0022ec04(r0, r1, r2, r3);
L_003a2e10:;
    r0 = r10;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r3 = _cfg_rd32((r6 + 0x85cu));
    r4 = (r6) + (0x800u);
    r1 = r0;
    r4 = (r4) + (0x5cu);
    r2 = r5;
    r0 = r3;
    r0 = __h18_call_0023347c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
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
L_003a2e5c:;
    r5 = 0x1u;
    goto L_003a2d54;
    return r0;
};

// DECOMP_FUNC(0x00370eb4, 772)
extern "C" u32 __h18_lift_00370eb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00370eb4");
extern "C" u32 __h18_lift_00370eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r7 = _cfg_rd32((r6 + 0x8u));
    r8 = _cfg_rd32((r7 + 0xb4u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371190; }
    r0 = _cfg_rd32((sp + 0x8u));
    r9 = 0x0u;
    r2 = 0x4u;
    r1 = (r8 << 2u);
    r3 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r3 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00370f24; }
    r0 = (r10) - (0x4u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_wr32((r0 + 0x4u), r9); r0 = (r0 + 0x4u); }
    r1 = _cfg_asr32(r8, 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00370f24; }
L_00370f14:;
    _cfg_wr32((r0 + 0x4u), r9);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r9);
    r0 = (r0 + 0x8u);
    if (!Z) { goto L_00370f14; }
L_00370f24:;
    r0 = _cfg_rd32((sp + 0x8u));
    r12 = (r8) + ((r8 << 4u));
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r12 << 3u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r11 = r0;
    if (Z) { goto L_00370f5c; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { goto L_0037119c; }
    goto L_00370f88;
L_00370f5c:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370f7c; }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = r11;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370f7c:;
    r0 = _cfg_rd32(sp);
    r0 = (r0) | (0x80000000u);
    _cfg_wr32(sp, r0);
L_00370f88:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00371194; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003710a4; }
L_00370f9c:;
    r1 = _cfg_rd32((r7 + 0xb8u));
    r0 = (r7) + (0xb8u);
    r2 = 0x84u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    r0 = (r4) + ((r4 << 4u));
    if (Z) { r1 = r9; }
    r5 = (r11) + ((r0 << 3u));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r5) + (0x20u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r9); }
    if (!Z) { _cfg_wr32(r1, r0); }
    _cfg_wr32((r5 + 0x10u), r9);
    _cfg_wr32((r5 + 0x14u), r9);
    r1 = _cfg_rd32((r7 + 0xb8u));
    r0 = (r7) + (0xb8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r5) + (0xcu);
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r9); }
    if (!Z) { _cfg_wr32(r1, r0); }
    r1 = _cfg_rd32((r7 + 0xb8u));
    r0 = (r7) + (0xb8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + 0x70u); u32 _wb = (r0 + 0x70u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r5) + (0x70u);
    if (!Z) { r0 = (r0) - (r1); }
    if (Z) { _cfg_wr32(r1, r9); }
    if (!Z) { _cfg_wr32(r1, r0); }
    r0 = (r10) + ((r4 << 2u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r5) - (r0); }
    if (Z) { _cfg_wr32(r0, r9); }
    r4 = (r4) + (0x1u);
    if (!Z) { _cfg_wr32(r0, r1); }
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00370f9c; }
L_003710a4:;
    r0 = (r10) + ((r8 << 2u));
    _cfg_wr32((r6 + 0x174u), r0);
    _cfg_wr32((r6 + 0x170u), r10);
    r0 = _cfg_rd8((r7 + 0xd4u));
    r1 = r8;
    r2 = 0x4u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r6 + 0x1f5u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r0 = _cfg_rd32(sp);
    if (Z) { r0 = (r0) | (0x80000000u); }
    if (Z) { _cfg_wr32(sp, r0); }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00371194; }
    r1 = _cfg_rd32((r6 + 0x1fcu));
    r5 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r6 + 0x200u), r1);
    r0 = _cfg_rd32((r6 + 0x1f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037111c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037111c:;
    r0 = _cfg_rd32((r6 + 0x204u));
    _cfg_wr32((r6 + 0x1fcu), r4);
    _cfg_wr32((r6 + 0x1f8u), r5);
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r8);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((r6 + 0x204u), r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    _cfg_wr32((r6 + 0x200u), r4);
    if (Z || (N != V)) { goto L_00371190; }
L_00371148:;
    r0 = _cfg_rd32((r6 + 0x170u));
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r2 = (r6) + (0x1f8u);
    r0 = _cfg_rd8((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r2 + 0x8u));
    if (!Z) { r3 = 0x1u; }
    if (Z) { r3 = 0x0u; }
    r12 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), r12);
    if (!Z) { _cfg_wr8(r0, r3); }
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (N != V) { goto L_00371148; }
L_00371190:;
    r0 = _cfg_rd32(sp);
L_00371194:;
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
L_0037119c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = r10;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_00370f7c;
    return r0;
};

// DECOMP_FUNC(0x00141080, 776)
extern "C" u32 __h18_lift_00141080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141080");
extern "C" u32 __h18_lift_00141080(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r9 = r1;
    r0 = _cfg_rd32((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r7 + 0x4cu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00141284; }
    r1 = _cfg_rd8((r7 + 0x45u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141284; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    if (!Z) { r0 = _cfg_rd8((r7 + 0x45u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00141284; }
    r0 = _cfg_rd32((r7 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141284; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    if (!C || Z) { goto L_00141284; }
L_001410f4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { goto L_001411d4; }
    r1 = (r10) + ((r6 << 6u));
    r1 = _cfg_rd8s(r1);
    r1 = (r1) - (0x3u);
    (void)_cfg_sub_f(r1, 0x2du, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001411cc; case 1u: goto L_001411d4; case 2u: goto L_001411cc; case 3u: goto L_001411cc; case 4u: goto L_001411d4; case 5u: goto L_001411d4; case 6u: goto L_001411d4; case 7u: goto L_001411d4; case 8u: goto L_001411cc; case 9u: goto L_001411d4; case 10u: goto L_001411d4; case 11u: goto L_001411d4; case 12u: goto L_001411d4; case 13u: goto L_001411d4; case 14u: goto L_001411d4; case 15u: goto L_001411d4; case 16u: goto L_001411cc; case 17u: goto L_001411d4; case 18u: goto L_001411cc; case 19u: goto L_001411d4; case 20u: goto L_001411cc; case 21u: goto L_001411cc; case 22u: goto L_001411cc; case 23u: goto L_001411cc; case 24u: goto L_001411cc; case 25u: goto L_001411cc; case 26u: goto L_001411d4; case 27u: goto L_001411d4; case 28u: goto L_001411d4; case 29u: goto L_001411d4; case 30u: goto L_001411cc; case 31u: goto L_001411cc; case 32u: goto L_001411cc; case 33u: goto L_001411cc; case 34u: goto L_001411cc; case 35u: goto L_001411cc; case 36u: goto L_001411cc; case 37u: goto L_001411cc; case 38u: goto L_001411cc; case 39u: goto L_001411cc; case 40u: goto L_001411d4; case 41u: goto L_001411d4; case 42u: goto L_001411cc; case 43u: goto L_001411cc; case 44u: goto L_001411cc; default: break; } }
    goto L_001411d4;
L_001411cc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141274; }
L_001411d4:;
    r0 = _cfg_rd32((r7 + 0x4cu));
    r1 = 0xcu;
    r8 = (r1) + ((r6 << 4u));
    r1 = _cfg_rd8((r0 + r8));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141274; }
    r1 = 0xdu;
    r11 = (r1) + ((r6 << 4u));
    r1 = _cfg_rd8((r0 + r11));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141274; }
    r1 = (r10) + ((r6 << 6u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd8s(r1);
    (void)_cfg_sub_f(r1, 0x15u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x17u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x1au, N, Z, C, V); }
    r1 = 0x4u;
    if (Z) { goto L_0014128c; }
    r4 = (r1) + ((r6 << 4u));
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141240; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = 0x0u;
    _cfg_wr32((r1 + r4), r0);
L_00141240:;
    r0 = _cfg_rd32((r7 + 0x4cu));
    r0 = _cfg_rd32((r0 + (r6 << 4u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141260; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = 0x0u;
    _cfg_wr32((r1 + (r6 << 4u)), r0);
L_00141260:;
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = 0x0u;
    _cfg_wr8((r1 + r8), r0);
    r1 = _cfg_rd32((r7 + 0x4cu));
    _cfg_wr8((r1 + r11), r0);
L_00141274:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C) { goto L_001410f4; }
L_00141284:;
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
L_0014128c:;
    r1 = (r1) + ((r6 << 4u));
    _cfg_wr32((sp + 0x8u), r1);
    r0 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141240; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141308; }
    r4 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001412e0; }
L_001412bc:;
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_001412bc; }
L_001412e0:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r0);
L_00141308:;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!Z) { goto L_00141330; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
L_00141330:;
    r0 = _cfg_rd32(sp);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141350; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_00141350:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4cu));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00141240; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r2 = _cfg_rd32((r7 + 0x4cu));
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = 0x0u;
    _cfg_wr32((r2 + r1), r0);
    goto L_00141240;
    return r0;
};

// DECOMP_FUNC(0x0013c104, 820)
extern "C" u32 __h18_lift_0013c104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c104");
extern "C" u32 __h18_lift_0013c104(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r2;
    r8 = r0;
    r0 = _cfg_rd32((r2 + 0x10u));
    r2 = _cfg_rd32((r1 + 0x34u));
    r6 = r1;
    r12 = _cfg_rd32((r7 + 0x14u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r2; }
    r3 = _cfg_rd32((r6 + 0x3cu));
    r2 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x4u;
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z && (N == V)) { r12 = r3; }
    _cfg_wr32((r8 + 0x4u), r1);
    r3 = _cfg_rd32((r8 + 0x8u));
    r0 = (r0) + ((r0 << 1u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (C) { r1 = r3; }
    _cfg_wr32((r8 + 0x8u), r1);
    r1 = _cfg_rd32(r8);
    r3 = (r0 << 3u);
    r1 = (r1) + (0x3u);
    r1 = (r1) & ~(0x3u);
    r1 = (r1) + (0x90u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!C) { r1 = r2; }
    _cfg_wr32((r8 + 0x8u), r1);
    r2 = 0x4u;
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!C) { r1 = r2; }
    _cfg_wr32((r8 + 0x4u), r2);
    _cfg_wr32((r8 + 0x8u), r1);
    r2 = _cfg_rd32(r8);
    _cfg_wr32((r8 + 0x4u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = (r2) + (0x3u);
    r2 = (r2) & ~(0x3u);
    r2 = (r2) + (r3);
    if (C) { r0 = r1; }
    _cfg_wr32(r8, r2);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = ((r12 << 3u)) - (r12);
    r1 = _cfg_rd32((r8 + 0x4u));
    r3 = (r0 << 2u);
    r0 = 0x4u;
    _cfg_wr32((r8 + 0x4u), r0);
    r2 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (C) { r0 = r2; }
    _cfg_wr32((r8 + 0x8u), r0);
    r2 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r8 + 0x4u), r1);
    r2 = (r2) + (0x3u);
    r2 = (r2) & ~(0x3u);
    r2 = (r2) + (r3);
    if (!C) { r0 = r1; }
    _cfg_wr32(r8, r2);
    _cfg_wr32((r8 + 0x8u), r0);
    r0 = _cfg_rd32((r6 + 0x38u));
    r1 = (r6) + (0x38u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (r1); }
    r0 = _cfg_rd32((r6 + 0x34u));
    if (Z) { r4 = r9; }
    r5 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0013c264; }
L_0013c228:;
    r0 = r4;
    r4 = (r4) + (0x4u);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013c25c; }
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_001492a4(r0, r1, r2, r3);
L_0013c25c:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0013c228; }
L_0013c264:;
    r0 = _cfg_rd32((r6 + 0x40u));
    r1 = (r6) + (0x40u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (r1); }
    r0 = _cfg_rd32((r6 + 0x3cu));
    if (Z) { r4 = r9; }
    r5 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0013c2c4; }
L_0013c288:;
    r0 = r4;
    r4 = (r4) + (0x4u);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013c2bc; }
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_00148dec(r0, r1, r2, r3);
L_0013c2bc:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0013c288; }
L_0013c2c4:;
    r0 = _cfg_rd8(r7);
    r2 = _cfg_rd8((r7 + 0x1u));
    r3 = (r10) & ~(0xffu);
    r12 = (r0) & (0xffu);
    { u32 _a = (r7 + 0x4u); u32 _wb = (r7 + 0x4u); r1 = _cfg_rd32(_a); r7 = _wb; }
    r3 = (r3) | (r12);
    r7 = (r7) + (0x4u);
    r12 = (r2 << 8u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) & ~(0xff00u);
    r12 = (r12) & (0xff00u);
    r3 = (r3) | (r12);
    r4 = (r0 << 2u);
    r0 = _cfg_rd32((r8 + 0x4u));
    r12 = 0x20u;
    _cfg_wr32((r8 + 0x4u), r12);
    r5 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (!C) { r5 = r12; }
    _cfg_wr32((r8 + 0x8u), r5);
    lr = _cfg_rd32(r8);
    _cfg_wr32((r8 + 0x4u), r0);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    lr = (lr) + (0x1fu);
    lr = (lr) & ~(0x1fu);
    r12 = r5;
    lr = (lr) + (r4);
    if (C) { r0 = r12; }
    _cfg_wr32(r8, lr);
    _cfg_wr32((r8 + 0x8u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r8;
    if (Z) { goto L_0013c418; }
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (r4) + (r12);
    r4 = (r12) - (0x1u);
    r12 = (lr) - (0x1u);
    r12 = (r12) & ~(r4);
    r12 = (r12) + (0x14u);
    _cfg_wr32(r0, r12);
    lr = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (lr);
    r12 = (r12) - (0x1u);
    r12 = (r12) & ~(r4);
    r1 = (r12) + ((r1 << 2u));
L_0013c378:;
    _cfg_wr32(r0, r1);
    r0 = (r3 << 16u);
    r0 = _cfg_asr32(r0, 24u); _cfg_logic_f(r0, N, Z);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd32((r6 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0013c3fc; }
    r3 = _cfg_rd32((r8 + 0x4u));
    r12 = _cfg_rd32(r8);
    r2 = (r1) * (r2);
    r12 = (r12) + (r3);
    r3 = (r3) - (0x1u);
    r12 = (r12) - (0x1u);
    r3 = (r12) & ~(r3);
    r3 = (r3) + (0x2cu);
    r12 = (r1 << 2u);
    _cfg_wr32(r8, r3);
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = r8;
    r3 = (r3) + (r1);
    r1 = (r1) - (0x1u);
    r3 = (r3) - (0x1u);
    r1 = (r3) & ~(r1);
    r1 = (r1) + (r12);
    r3 = (r2 << 2u);
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (r2);
    r2 = (r2) - (0x1u);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r2);
    r1 = (r1) + (r3);
    _cfg_wr32(r8, r1);
L_0013c3fc:;
    { u32 _a = (r6 + 0x30u); u32 _wb = (r6 + 0x30u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r0) + (r6); }
    r1 = r9;
    r0 = r8;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00149ae8(r0, r1, r2, r3);
L_0013c418:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32(r0);
    r12 = (r12) + (r1);
    r1 = (r1) - (0x1u);
    r12 = (r12) - (0x1u);
    r1 = (r12) & ~(r1);
    r1 = (r1) + (0x14u);
    goto L_0013c378;
    return r0;
};

// DECOMP_FUNC(0x003fb58c, 820)
extern "C" u32 __h18_lift_003fb58c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003fb58c");
extern "C" u32 __h18_lift_003fb58c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = r1;
    r7 = r0;
    r6 = _cfg_rd32((sp + 0x18u));
    r8 = r2;
    r5 = r3;
    r0 = r1;
    r0 = __h18_call_003fabcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_add_f(r0, 0x10u, N, Z, C, V);
    if (Z) { goto L_003fb5e8; }
    r3 = _cfg_rd32(r6);
    r1 = (r6) + (0x4u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r3 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32(r0, r3);
    r3 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r0 + 0x4u), r3);
    r3 = _cfg_rd32((r6 + 0x10u));
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r3 + 0x8u), r0);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r6 + 0x10u), r0);
L_003fb5e8:;
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r1);
    if (Z) { goto L_003fb614; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fb614; }
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_003fb644; }
L_003fb614:;
    _cfg_wr32((r5 + 0x8u), r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_003fb634; }
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0xcu), r2);
    goto L_003fb658;
L_003fb634:;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0x8u), r2); }
    goto L_003fb658;
L_003fb644:;
    _cfg_wr32((r5 + 0xcu), r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0xcu), r2); }
L_003fb658:;
    r0 = r2;
    lr = 0x0u;
    r3 = 0x1u;
    _cfg_wr32((r2 + 0x4u), r5);
    goto L_003fb86c;
L_003fb66c:;
    r12 = _cfg_rd32((r1 + 0x4u));
    r5 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_003fb788; }
    r12 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb694; }
    r5 = _cfg_rd8(r12);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb768; }
L_003fb694:;
    r12 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_003fb6f8; }
    r0 = r1;
    r1 = _cfg_rd32((r12 + 0x8u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x4u), r0); }
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r12 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    r6 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x4u), r12); }
    if (Z) { goto L_003fb6f0; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r5 = r0;
    r6 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x8u), r12); }
    if (!Z) { _cfg_wr32((r1 + 0xcu), r12); }
L_003fb6f0:;
    _cfg_wr32((r12 + 0x8u), r5);
    _cfg_wr32((r0 + 0x4u), r12);
L_003fb6f8:;
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r1, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8(r1, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd32((r5 + 0x8u));
    r12 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r5 + 0x8u), r12);
    r12 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0x4u), r5); }
    r12 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = _cfg_rd32((r4 + 0x14u));
    r6 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x4u), r1); }
    if (Z) { goto L_003fb75c; }
    r12 = _cfg_rd32((r5 + 0x4u));
    r6 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0xcu), r1); }
    if (!Z) { _cfg_wr32((r12 + 0x8u), r1); }
L_003fb75c:;
    _cfg_wr32((r1 + 0xcu), r5);
    _cfg_wr32((r5 + 0x4u), r1);
    goto L_003fb86c;
L_003fb768:;
    _cfg_wr8(r1, r3);
    _cfg_wr8(r12, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8(r1, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_003fb86c;
L_003fb788:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb79c; }
    r12 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb8a0; }
L_003fb79c:;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_003fb800; }
    r0 = r1;
    r1 = _cfg_rd32((r12 + 0xcu));
    r5 = r0;
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x4u), r0); }
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r12 + 0x4u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    r6 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x4u), r12); }
    if (Z) { goto L_003fb7f8; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r5 = r0;
    r6 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0xcu), r12); }
    if (!Z) { _cfg_wr32((r1 + 0x8u), r12); }
L_003fb7f8:;
    _cfg_wr32((r12 + 0xcu), r5);
    _cfg_wr32((r0 + 0x4u), r12);
L_003fb800:;
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r1, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8(r1, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32((r1 + 0xcu));
    r5 = _cfg_rd32((r12 + 0x8u));
    _cfg_wr32((r1 + 0xcu), r5);
    r5 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x4u), r1); }
    r5 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r12 + 0x4u), r5);
    r5 = _cfg_rd32((r4 + 0x14u));
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x4u), r12); }
    if (Z) { goto L_003fb864; }
    r5 = _cfg_rd32((r1 + 0x4u));
    r6 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x8u), r12); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r12); }
L_003fb864:;
    _cfg_wr32((r12 + 0x8u), r1);
    _cfg_wr32((r1 + 0x4u), r12);
L_003fb86c:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_003fb88c; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb66c; }
L_003fb88c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r0, r3);
    _cfg_wr32(r7, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003fb8a0:;
    _cfg_wr8(r1, r3);
    _cfg_wr8(r5, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8(r1, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_003fb86c;
    return r0;
};

// DECOMP_FUNC(0x003d1600, 872)
extern "C" u32 __h18_lift_003d1600(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003d1600");
extern "C" u32 __h18_lift_003d1600(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r5 = r1;
    r3 = 0x0u;
    r9 = r0;
    r8 = 0x0u;
    r6 = (~(0x0u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = (sp) + (0x44u);
    s[16] = _cfg_rd32((sp + 0x40u));
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r1 + 0x20u));
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0xcu), r0); }
    r1 = _cfg_rd32(r5);
    r0 = 0x7u;
    _cfg_wr32(sp, r0);
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32(sp, r0); }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((sp + 0x8u), r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r3;
    if (!Z) { goto L_003d171c; }
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    if (Z) { goto L_003d16c8; }
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd32(r9); }
    r0 = r7;
    if (N == V) { goto L_003d171c; }
L_003d168c:;
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xfe0u);
    r2 = _cfg_rd8s((r1 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d16b8; }
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0xfe0u);
    r6 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r6) - (0x1u); }
    goto L_003d171c;
L_003d16b8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003d168c; }
    goto L_003d171c;
L_003d16c8:;
    r1 = _cfg_rd32(r9);
    r10 = 0x1u;
    r2 = (r1) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
L_003d16dc:;
    r12 = (((r0) & 0xFFu) >= 32u ? 0u : ((r10) << ((r0) & 31u)));
    r4 = _cfg_asr32(r12, 31u);
    r12 = (r12) & (r1);
    r4 = (r4) & (r2);
    r12 = (r12) | (r4); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_003d1710; }
    (void)_cfg_sub_f(r7, r3, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r3) + (0x1u); }
    if (!Z && (N == V)) { r3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3))); }
    if (!Z && (N == V)) { goto L_003d1710; }
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r0) - (0x1u); }
    goto L_003d171c;
L_003d1710:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (N != V) { goto L_003d16dc; }
L_003d171c:;
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x0u;
    r4 = r10;
    r0 = (r0) + (0x5u);
    _cfg_wr32((sp + 0x10u), r10);
    _cfg_wr32((sp + 0x4u), r0);
L_003d1734:;
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d17b0; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_003d17f4; }
    r0 = _cfg_rd32(r9);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r11 = _cfg_add_f(r0, (r1 << 3u), N, Z, C, V);
    if (Z) { goto L_003d17b0; }
    r0 = _cfg_rd32(r11);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003d17b0; }
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { goto L_003d17b0; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((sp + 0x4u));
    r8 = 0x5u;
    r2 = r11;
    r0 = r0 + (r1 * r10);
    r1 = r5;
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r1 = (r10) + (0x1u);
    r0 = (r0) | (0x1000000u);
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    _cfg_wr32(r11, r0);
L_003d17b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d1734; }
L_003d17bc:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_003d17d8; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_00337d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x5u; }
L_003d17d8:;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0xcu));
    if (Z) { goto L_003d189c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d1854; }
    goto L_003d18a4;
L_003d17f4:;
    (void)_cfg_sub_f(r10, r7, N, Z, C, V);
    if (N != V) { r0 = (r10) + (0x1u); }
    if (N != V) { r10 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    if (N != V) { goto L_003d17b0; }
    r0 = _cfg_rd32(r9);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r4 = _cfg_add_f(r0, (r1 << 3u), N, Z, C, V);
    if (Z) { goto L_003d17d8; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003d17d8; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((sp + 0x4u));
    r8 = 0x5u;
    r2 = r4;
    r0 = r0 + (r1 * r7);
    r1 = r5;
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x10u), r4);
    /* nop/hint */
    goto L_003d17bc;
L_003d1854:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd16s((r0 + 0xd4u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d1910; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d18dc; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (!Z) { goto L_003d1910; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x10u));
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    r0 = _cfg_rd16s((r0 + 0xd4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003d1910; }
    goto L_003d18dc;
L_003d189c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d1910; }
L_003d18a4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x0u;
    r3 = r1;
    r2 = (r0) + (r8);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = r5;
    r0 = r2 + (r0 * r7);
    r2 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_0024ba9c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x2000000u);
    _cfg_wr32(r5, r0);
L_003d18dc:;
    r1 = 0x14u;
    r0 = 0xfu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0x24u));
    r3 = _cfg_rd32((sp + 0x8u));
    r1 = r5;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r9;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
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
L_003d1910:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d18dc; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d1930; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (!Z) { r8 = (r8) + (0x28u); }
    if (Z) { r8 = (r8) + (0x14u); }
L_003d1930:;
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x0u;
    r3 = r6;
    r1 = (r0) + (r8);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r2);
    r0 = r1 + (r0 * r7);
    r1 = r5;
    r0 = __h18_call_0024ba9c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) | (0x2000000u);
    _cfg_wr32(r5, r0);
    goto L_003d18dc;
    return r0;
};

// DECOMP_FUNC(0x003fba74, 876)
extern "C" __attribute__((naked)) void func_003fba74() {
    asm volatile(
        ".arm\n"
        ".hword 0x000f, 0xe92d, 0x4ff0, 0xe92d\n"
        ".hword 0xd014, 0xe24d, 0x4001, 0xe1a0\n"
        ".hword 0xa002, 0xe1a0, 0x2048, 0xe28d\n"
        ".hword 0x0018, 0xe591, 0x0340, 0xe892\n"
        ".hword 0xb003, 0xe1a0, 0x0000, 0xe350\n"
        ".hword 0x0010, 0x0591, 0x0010, 0x1591\n"
        ".hword 0x2001, 0x01a0, 0x1004, 0x1594\n"
        ".hword 0x7054, 0xe59d, 0x1000, 0x03a0\n"
        ".hword 0x2004, 0x11a0, 0x1000, 0x1081\n"
        ".hword 0x0001, 0xe15b, 0x0000, 0x0156\n"
        ".hword 0x0002, 0x015a, 0x5006, 0xe047\n"
        ".hword 0x0027, 0x1a00, 0x1018, 0xe594\n"
        ".hword 0x0005, 0xe151, 0x0009, 0x1a00\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe584\n"
        ".hword 0x0014, 0xe584, 0x0010, 0xe584\n"
        ".hword 0x0038, 0xe59d, 0x1002, 0xe1a0\n"
        ".hword 0xc0bb, 0xebf8, 0xd014, 0xe28d\n"
        ".hword 0x0ff0, 0xe8bd, 0xf014, 0xe49d\n"
        ".hword 0x0010, 0xe594, 0x200c, 0xe594\n"
        ".hword 0x0005, 0xe080, 0x0000, 0xe152\n"
        ".hword 0x0010, 0xe584, 0x0002, 0x9040\n"
        ".hword 0x0010, 0x9584, 0x0005, 0xe051\n"
        ".hword 0x0018, 0xe584, 0x1038, 0xe59d\n"
        ".hword 0x0010, 0xe594, 0x0007, 0x0a00\n"
        ".hword 0x2004, 0xe594, 0x0008, 0xe581\n"
        ".hword 0x2000, 0xe082, 0x2004, 0xe581\n"
        ".hword 0x4000, 0xe581, 0xd014, 0xe28d\n"
        ".hword 0x0ff0, 0xe8bd, 0xf014, 0xe49d\n"
        ".hword 0x2000, 0xe3a0, 0x0008, 0xe581\n"
        ".hword 0x2004, 0xe581, 0x4000, 0xe581\n"
        ".hword 0xd014, 0xe28d, 0x0ff0, 0xe8bd\n"
        ".hword 0xf014, 0xe49d, 0x1004, 0xe1a0\n"
        ".hword 0x000d, 0xe1a0, 0xc09a, 0xebf8\n"
        ".hword 0x3004, 0xe28d, 0x1000, 0xe59d\n"
        ".hword 0x0005, 0xe893, 0x0000, 0xe159\n"
        ".hword 0x0010, 0xe594, 0x0002, 0x0157\n"
        ".hword 0x0001, 0x0158, 0x0010, 0x1a00\n"
        ".hword 0x100c, 0xe284, 0x0000, 0xe046\n"
        ".hword 0x0006, 0xe891, 0x0002, 0xe080\n"
        ".hword 0x0001, 0xe150, 0x0014, 0xe584\n"
        ".hword 0x0001, 0x8040, 0x0014, 0x8584\n"
        ".hword 0x0018, 0xe594, 0x1004, 0xe1a0\n"
        ".hword 0x0005, 0xe040, 0x0018, 0xe584\n"
        ".hword 0x0038, 0xe59d, 0xc084, 0xebf8\n"
        ".hword 0xd014, 0xe28d, 0x0ff0, 0xe8bd\n"
        ".hword 0xf014, 0xe49d, 0x0000, 0xe58d\n"
        ".hword 0x1004, 0xe1a0, 0x0004, 0xe28d\n"
        ".hword 0xc07d, 0xebf8, 0x0000, 0xe59d\n"
        ".hword 0x100c, 0xe59d, 0x0000, 0xe046\n"
        ".hword 0x1007, 0xe041, 0x0001, 0xe150\n"
        ".hword 0x300b, 0xc1a0, 0x0037, 0xca00\n"
        ".hword 0x0004, 0xe59a, 0x3001, 0xe24b\n"
        ".hword 0x1004, 0xe598, 0x0000, 0xe153\n"
        ".hword 0x000c, 0x359a, 0xc001, 0xe249\n"
        ".hword 0xe001, 0xe246, 0x3000, 0x3083\n"
        ".hword 0x0008, 0xe1a0, 0x0001, 0xe15c\n"
        ".hword 0x100c, 0x3590, 0xc001, 0x308c\n"
        ".hword 0x1000, 0xe5d3, 0x1000, 0xe5cc\n"
        ".hword 0x2018, 0xe594, 0x1004, 0xe1a0\n"
        ".hword 0x0000, 0xe352, 0x2010, 0xe594\n"
        ".hword 0x6004, 0x1591, 0x6000, 0x03a0\n"
        ".hword 0x6002, 0x1086, 0x0006, 0xe153\n"
        ".hword 0x0002, 0x015e, 0x0004, 0x015a\n"
        ".hword 0x000e, 0x1a00, 0x100c, 0xe594\n"
        ".hword 0x0005, 0xe082, 0x0010, 0xe584\n"
        ".hword 0x0001, 0xe150, 0x0001, 0x2040\n"
        ".hword 0x0010, 0x2584, 0x0018, 0xe594\n"
        ".hword 0x0005, 0xe040, 0x0018, 0xe584\n"
        ".hword 0x0038, 0xe59d, 0x7008, 0xe580\n"
        ".hword 0x80f0, 0xe1c0, 0xd014, 0xe28d\n"
        ".hword 0x0ff0, 0xe8bd, 0xf014, 0xe49d\n"
        ".hword 0x1004, 0xe59a, 0x0001, 0xe153\n"
        ".hword 0x3001, 0x1243, 0x0002, 0x1a00\n"
        ".hword 0x200c, 0xe59a, 0x1002, 0xe081\n"
        ".hword 0x3001, 0xe241, 0x1004, 0xe590\n"
        ".hword 0xe001, 0xe24e, 0x0001, 0xe15c\n"
        ".hword 0xc001, 0x124c, 0xffd7, 0x1aff\n"
        ".hword 0x200c, 0xe590, 0x1002, 0xe081\n"
        ".hword 0xc001, 0xe241, 0xffd3, 0xeaff\n"
        ".hword 0x0018, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x0a00, 0x0014, 0xe594\n"
        ".hword 0x0000, 0xe350, 0xc00c, 0x1594\n"
        ".hword 0x000c, 0x1150, 0x0005, 0x1a00\n"
        ".hword 0x000c, 0xe594, 0x2004, 0xe594\n"
        ".hword 0x0009, 0xea00, 0x0014, 0xe594\n"
        ".hword 0x2000, 0xe3a0, 0x0006, 0xea00\n"
        ".hword 0x1010, 0xe594, 0x2004, 0xe594\n"
        ".hword 0x0001, 0xe150, 0x2000, 0x8082\n"
        ".hword 0x0001, 0x8a00, 0x2000, 0xe082\n"
        ".hword 0x000c, 0xe080, 0x0002, 0xe159\n"
        ".hword 0x0000, 0x0157, 0x0004, 0x0158\n"
        ".hword 0x0010, 0x1a00, 0x0014, 0xe594\n"
        ".hword 0x0005, 0xe150, 0x0005, 0x2040\n"
        ".hword 0x0002, 0x2a00, 0x100c, 0xe594\n"
        ".hword 0x1005, 0xe041, 0x0001, 0xe080\n"
        ".hword 0x0014, 0xe584, 0x0018, 0xe594\n"
        ".hword 0x0005, 0xe040, 0x0018, 0xe584\n"
        ".hword 0x0038, 0xe59d, 0x6008, 0xe580\n"
        ".hword 0xa0f0, 0xe1c0, 0xd014, 0xe28d\n"
        ".hword 0x0ff0, 0xe8bd, 0xf014, 0xe49d\n"
        ".hword 0x1004, 0xe59a, 0x200c, 0xe59a\n"
        ".hword 0x0003, 0xe1a0, 0x3001, 0xe283\n"
        ".hword 0x2001, 0xe082, 0x0003, 0xe152\n"
        ".hword 0x3001, 0x01a0, 0x1000, 0xe1a0\n"
        ".hword 0x200c, 0xe598, 0xc004, 0xe598\n"
        ".hword 0x0009, 0xe1a0, 0x9001, 0xe289\n"
        ".hword 0x0000, 0xe5d0, 0x200c, 0xe082\n"
        ".hword 0x0009, 0xe152, 0x900c, 0x01a0\n"
        ".hword 0x7001, 0xe287, 0x0000, 0xe5c1\n"
        ".hword 0xffc2, 0xeaff\n"
    );
};

extern "C" u32 __h18_call_0011d9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d9fc"); // 0x0011d9fc
extern "C" u32 __h18_call_0011fee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011fee0"); // 0x0011fee0
extern "C" u32 __h18_call_0012d0e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d0e8"); // 0x0012d0e8
extern "C" u32 __h18_call_0012ce1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012ce1c"); // 0x0012ce1c
extern "C" u32 __h18_call_0011f504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011f504"); // 0x0011f504
extern "C" u32 __h18_call_00120054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120054"); // 0x00120054
extern "C" u32 __h18_call_00120008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120008"); // 0x00120008
// DECOMP_FUNC(0x001112bc, 884)
extern "C" u32 __h18_lift_001112bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001112bc");
extern "C" u32 __h18_lift_001112bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r8 = r0;
    sp = (sp) - (0x8cu);
    r2 = 0x4u;
    r0 = _cfg_rd32(r0);
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { goto L_00111304; }
    _cfg_wr32(r0, r10);
    _cfg_wr32((r0 + 0x4u), r10);
    _cfg_wr32((r0 + 0x8u), r10);
    _cfg_wr32((r0 + 0xcu), r10);
    _cfg_wr32((r0 + 0x10u), r10);
L_00111304:;
    r9 = 0x1u;
    r6 = (sp) + (0x34u);
    r1 = 0x40u;
    _cfg_wr8((sp + 0x30u), r9);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    r6 = (sp) + (0x40u);
    r2 = 0x4u;
    r3 = 0x8u;
    _cfg_wr32((sp + 0x3cu), r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = r0;
    _cfg_wr32((sp + 0x4cu), r3);
    _cfg_wr32((sp + 0x54u), r2);
    _cfg_wr32((sp + 0x50u), r3);
    _cfg_wr32((sp + 0x58u), r2);
    _cfg_wr32((sp + 0x60u), r1);
    _cfg_wr32((sp + 0x5cu), r2);
    _cfg_wr32((sp + 0x64u), r1);
    _cfg_wr32((sp + 0x68u), r1);
    _cfg_wr32((sp + 0x6cu), r1);
    r1 = _cfg_rd32(r4);
    r0 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x34u), r1);
    r1 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x3cu), r1);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x40u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x44u), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((sp + 0x48u), r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((sp + 0x4cu), r1);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((sp + 0x50u), r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((sp + 0x54u), r1);
    r1 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((sp + 0x58u), r1);
    r1 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((sp + 0x5cu), r1);
    r1 = _cfg_rd32((r4 + 0x28u));
    _cfg_wr32((sp + 0x60u), r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((sp + 0x6cu), r1);
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((sp + 0x38u), r1);
    r1 = r8;
    r0 = __h18_call_0011d9fc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r1 = r8;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_0011fee0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r0);
    r1 = r8;
    r0 = (sp) + (0x74u);
    r0 = __h18_call_0012d0e8(r0, r1, r2, r3);
    r7 = r0;
    r1 = r8;
    r0 = (sp) + (0x78u);
    r0 = __h18_call_0012ce1c(r0, r1, r2, r3);
    r1 = (sp) + (0x20u);
    r2 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x18u), r10);
    _cfg_wr8((sp + 0x1cu), r9);
    _cfg_wr32((sp + 0x20u), r10);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r11 = r0;
    r6 = (sp) + (0x18u);
    _cfg_wr8((sp + 0x24u), r9);
    _cfg_wr32((sp + 0x28u), r10);
    _cfg_wr8((sp + 0x2cu), r9);
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr8((sp + 0xcu), r9);
    if (Z) { goto L_00111444; }
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x20u), r7);
    _cfg_wr8((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x8u), r2);
L_00111444:;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111480; }
    r7 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111480; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00111480:;
    r0 = sp;
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    _cfg_wr32(sp, r11);
    _cfg_wr8((sp + 0x4u), r9);
    if (Z) { goto L_001114b0; }
    r2 = _cfg_rd32((sp + 0x18u));
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((sp + 0x1cu));
    _cfg_wr8((sp + 0x1cu), r0);
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x18u), r11);
L_001114b0:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001114f0; }
    r0 = _cfg_rd8((sp + 0x4u));
    r7 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001114f0; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001114f0:;
    r0 = r6;
    r1 = r8;
    r0 = __h18_call_0011f504(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111540; }
    r0 = _cfg_rd8((sp + 0x2cu));
    r6 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111540; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00111540:;
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111580; }
    r0 = _cfg_rd8((sp + 0x24u));
    r6 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111580; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00111580:;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001115c0; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r6 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001115c0; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001115c0:;
    r1 = _cfg_rd32((r4 + 0x38u));
    r0 = 0x80u;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = sp;
    _cfg_wr8(sp, r9);
    if (Z) { goto L_00111618; }
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = r8;
    r0 = __h18_call_00120054(r0, r1, r2, r3);
L_001115f0:;
    r2 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x10u), r0);
    r1 = r8;
    r0 = r2;
    r0 = __h18_call_00120008(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x10u), r0);
    _cfg_wr32(r5, r8);
    sp = (sp) + (0x8cu);
    r0 = r5;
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
L_00111618:;
    r1 = r8;
    _cfg_wr8(sp, r10);
    r0 = __h18_call_00120054(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001115f0;
    return r0;
}
;

// DECOMP_FUNC(0x00398dc4, 932)
extern "C" __attribute__((naked)) void ui_func_00398dc4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0b01, 0xe280, 0x0fe5, 0xe280\n"
        ".hword 0x8b04, 0xed2d, 0xd00c, 0xe24d\n"
        ".hword 0x0a08, 0xed90, 0x8a40, 0xeeb0\n"
        ".hword 0x9a49, 0xebfc, 0x9344, 0xe59f\n"
        ".hword 0x0acf, 0xed9f, 0x0000, 0xe599\n"
        ".hword 0x859c, 0xebfc, 0x0ac0, 0xeebd\n"
        ".hword 0x0000, 0xe599, 0x7a10, 0xee10\n"
        ".hword 0xab67, 0xebfc, 0x9841, 0xebfc\n"
        ".hword 0x4000, 0xe599, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe3a0, 0xb457, 0xebfc\n"
        ".hword 0x4a01, 0xe284, 0x4f93, 0xe284\n"
        ".hword 0xa000, 0xe3a0, 0x1000, 0xe594\n"
        ".hword 0x2101, 0xe084, 0x1001, 0xe281\n"
        ".hword 0x2008, 0xe592, 0x3101, 0xe084\n"
        ".hword 0x1000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x1018, 0xe5d4, 0x0000, 0xe351\n"
        ".hword 0x0000, 0x0152, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0xa018, 0xe5c4, 0x0000, 0xe599\n"
        ".hword 0x1000, 0xe3a0, 0xa3b3, 0xebfc\n"
        ".hword 0x600b, 0xe3a0, 0x3007, 0xe1a0\n"
        ".hword 0x2000, 0xe3a0, 0x102e, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x6004, 0xe58d\n"
        ".hword 0xa000, 0xe58d, 0x9974, 0xebfc\n"
        ".hword 0x4000, 0xe599, 0x2000, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0xb440, 0xebfc, 0x4a01, 0xe284\n"
        ".hword 0x4fab, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x1101, 0xe084, 0x2008, 0xe591\n"
        ".hword 0x0008, 0xe581, 0x1018, 0xe5d4\n"
        ".hword 0x0000, 0xe351, 0x0000, 0x0152\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0xa018, 0xe5c4\n"
        ".hword 0x3007, 0xe1a0, 0x2001, 0xe3a0\n"
        ".hword 0x102e, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x6004, 0xe58d, 0xa000, 0xe58d\n"
        ".hword 0x995b, 0xebfc, 0x2002, 0xe3a0\n"
        ".hword 0x3007, 0xe1a0, 0x102e, 0xe3a0\n"
        ".hword 0x0002, 0xe1a0, 0x6004, 0xe58d\n"
        ".hword 0xa000, 0xe58d, 0x9954, 0xebfc\n"
        ".hword 0x4000, 0xe599, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0xb420, 0xebfc, 0x4a01, 0xe284\n"
        ".hword 0x4fab, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x1101, 0xe084, 0x2008, 0xe591\n"
        ".hword 0x0008, 0xe581, 0x1018, 0xe5d4\n"
        ".hword 0x0000, 0xe351, 0x0000, 0x0152\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0xa018, 0xe5c4\n"
        ".hword 0xa008, 0xe5cd, 0x8a76, 0xeddf\n"
        ".hword 0x9a76, 0xed9f, 0xa009, 0xe5cd\n"
        ".hword 0x4000, 0xe3a0, 0xb010, 0xe3a0\n"
        ".hword 0xa00a, 0xe5cd, 0x1008, 0xe284\n"
        ".hword 0x002e, 0xe3a0, 0x99d4, 0xebfc\n"
        ".hword 0x6000, 0xe1a0, 0x0001, 0xe5d5\n"
        ".hword 0x0004, 0xe350, 0x000d, 0x0a00\n"
        ".hword 0x0084, 0xe085, 0x10b0, 0xe5d0\n"
        ".hword 0x0000, 0xe351, 0x00b1, 0x05d0\n"
        ".hword 0x0000, 0x0350, 0x00fa, 0xe1d6\n"
        ".hword 0x0801, 0xe88d, 0x00f8, 0xe1d6\n"
        ".hword 0x3007, 0xe080, 0x0065, 0x0a00\n"
        ".hword 0x2010, 0xe3a0, 0x102e, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x9926, 0xebfc\n"
        ".hword 0x02d2, 0xe1d5, 0x8000, 0xe3e0\n"
        ".hword 0x0004, 0xe150, 0x001e, 0x1a00\n"
        ".hword 0x0001, 0xe5d5, 0x0004, 0xe350\n"
        ".hword 0x001b, 0x0a00, 0x00fa, 0xe1d6\n"
        ".hword 0x8154, 0xe59f, 0x2004, 0xe3a0\n"
        ".hword 0x0801, 0xe88d, 0x00f8, 0xe1d6\n"
        ".hword 0x102e, 0xe3a0, 0x3007, 0xe080\n"
        ".hword 0x0002, 0xe3a0, 0x9916, 0xebfc\n"
        ".hword 0x2138, 0xe59f, 0x000c, 0xe595\n"
        ".hword 0x100a, 0xe1a0, 0x3000, 0xe1a0\n"
        ".hword 0x1092, 0xe0e3, 0x1243, 0xe1a0\n"
        ".hword 0x1fc3, 0xe041, 0x1201, 0xe041\n"
        ".hword 0x0081, 0xe080, 0x000f, 0xe350\n"
        ".hword 0x0007, 0xaa00, 0x00fa, 0xe1d6\n"
        ".hword 0x2006, 0xe3a0, 0x102e, 0xe3a0\n"
        ".hword 0x0801, 0xe88d, 0x00f8, 0xe1d6\n"
        ".hword 0x3007, 0xe080, 0x0002, 0xe3a0\n"
        ".hword 0x9903, 0xebfc, 0x1007, 0xe3a0\n"
        ".hword 0x002e, 0xe3a0, 0x999c, 0xebfc\n"
        ".hword 0x2084, 0xe085, 0x2a48, 0xeeb0\n"
        ".hword 0x10b0, 0xe5d2, 0x1a68, 0xeef0\n"
        ".hword 0x1a49, 0xeeb0, 0x1008, 0xe5cd\n"
        ".hword 0x10b1, 0xe5d2, 0x1009, 0xe5cd\n"
        ".hword 0x10f8, 0xe1d6, 0x20f8, 0xe1d0\n"
        ".hword 0x30fa, 0xe1d6, 0x00fa, 0xe1d0\n"
        ".hword 0x1002, 0xe081, 0x2000, 0xe083\n"
        ".hword 0x0007, 0xe081, 0x2a90, 0xee00\n"
        ".hword 0x0a10, 0xee00, 0x2008, 0xe28d\n"
        ".hword 0x1008, 0xe1a0, 0x0004, 0xe3a0\n"
        ".hword 0x0ae0, 0xeef8, 0x0ac0, 0xeeb8\n"
        ".hword 0x95b0, 0xebfc, 0x4001, 0xe284\n"
        ".hword 0x0008, 0xe354, 0xffaa, 0xbaff\n"
        ".hword 0x0a1f, 0xed9f, 0x9990, 0xebfc\n"
        ".hword 0x0000, 0xe599, 0x4a01, 0xe280\n"
        ".hword 0x4f93, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0xa018, 0xe5c4, 0x0000, 0xe599\n"
        ".hword 0xa292, 0xebfc, 0x0000, 0xe599\n"
        ".hword 0xf000, 0xe320, 0xa265, 0xebfc\n"
        ".hword 0xd00c, 0xe28d, 0x8b04, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd, 0x3d71, 0x3e8a\n"
        ".hword 0xea00, 0x0044, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x3f6b, 0x27ff, 0x72e0\n"
        ".hword 0x8889, 0x8888, 0x0000, 0x3f80\n"
        ".hword 0x2005, 0xe3a0, 0x102e, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x98c0, 0xebfc\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xff96, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0013f020, 960)
extern "C" u32 __h18_lift_0013f020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013f020");
extern "C" u32 __h18_lift_0013f020(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r4 = r2;
    r8 = 0x274u;
    r9 = 0x0u;
    r3 = r9;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r2 + 0x1cu));
    r1 = _cfg_rd32((r2 + 0x280u));
    r10 = 0x3u;
    r5 = (r0) & (0xffu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r2) + (0x280u);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r3; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    if (Z) { r6 = 0x0u; }
    lr = 0x0u;
    r1 = 0x16cu;
L_0013f078:;
    r7 = (r8) + ((lr << 2u));
    r7 = (r7) + (r2);
    r0 = (lr) + ((lr << 1u));
    r11 = _cfg_rd32(r7);
    r0 = (r0) + ((lr << 3u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (r11); }
    if (Z) { r7 = r3; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r1) + ((r0 << 3u));
    r12 = (r2) + (r0);
    if (!Z) { r7 = 0x1u; }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0013f0c8; }
    (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V);
    if (Z) { goto L_0013f0ec; }
    (void)_cfg_sub_f(lr, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0013f1ac; }
    goto L_0013f16c;
L_0013f0c8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013f158; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f0e0; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0013f1ac; }
L_0013f0e0:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f1ac; }
    goto L_0013f158;
L_0013f0ec:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013f158; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_0013f114; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0013f13c; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (Z) { goto L_0013f160; }
    goto L_0013f1ac;
L_0013f114:;
    r11 = _cfg_rd32((r2 + 0x27cu));
    r7 = (r2) + (0x27cu);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (r11); }
    if (Z) { r7 = r3; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x1u; }
    r7 = (r7) | (r6); _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_0013f1ac; }
    goto L_0013f158;
L_0013f13c:;
    r11 = _cfg_rd32((r2 + 0x27cu));
    r7 = (r2) + (0x27cu);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (r11); }
    if (Z) { r7 = r3; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f1ac; }
L_0013f158:;
    r0 = 0x1u;
    goto L_0013f1ac;
L_0013f160:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f1ac; }
    goto L_0013f158;
L_0013f16c:;
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (Z) { goto L_0013f18c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0013f198; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_0013f1a4; }
    goto L_0013f1ac;
L_0013f18c:;
    r7 = (r7) | (r6); _cfg_logic_f(r7, N, Z);
    if (!Z) { goto L_0013f158; }
    goto L_0013f1ac;
L_0013f198:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f1ac; }
    goto L_0013f158;
L_0013f1a4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013f158; }
L_0013f1ac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r12 + 0x25u), r0);
    if (Z) { goto L_0013f1c0; }
    r0 = 0x1u;
    r9 = (r9) | ((((lr & 0xFFu) >= 32u) ? 0u : (r0 << (lr & 31u))));
L_0013f1c0:;
    lr = (lr) + (0x1u);
    (void)_cfg_sub_f(lr, r10, N, Z, C, V);
    if (N != V) { goto L_0013f078; }
    r1 = (r2) + (0x2a8u);
    r2 = _cfg_rd32((r4 + 0x2a8u));
    r0 = _cfg_rd32(sp);
    r5 = 0x0u;
    r2 = (r2) ^ (r9);
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32((sp + 0x4u));
    r7 = _cfg_rd32((r4 + 0x2acu));
    r9 = 0x3u;
    r6 = (r0) | (r1);
    r0 = _cfg_rd32((sp + 0x18u));
    r10 = 0x20u;
    r11 = r3;
    _cfg_wr32(sp, r0);
L_0013f204:;
    r0 = (r8) + ((r5 << 2u));
    r0 = (r0) + (r4);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { goto L_0013f340; }
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r11; }
    if (!Z) { r0 = (r0) + (r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f340; }
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32(sp);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0014ad08(r0, r1, r2, r3);
    r6 = (r6) | (r0);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    lr = r6;
    r3 = (r0) + (0x10u);
    r2 = _cfg_rd32((r0 + 0x24u));
    r12 = (r2) & ~(0x70000000u);
    _cfg_wr32((r0 + 0x24u), r12);
    if (!Z) { goto L_0013f2c0; }
    r2 = _cfg_rd32((r4 + 0x170u));
    r2 = (r2) & (0xffu);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_0013f2c0; case 1u: goto L_0013f2a8; case 2u: goto L_0013f2c0; case 3u: goto L_0013f2a0; case 4u: goto L_0013f2b0; case 5u: goto L_0013f2b8; default: break; } }
    goto L_0013f2c0;
L_0013f2a0:;
    r2 = (r12) | (0x30000000u);
    goto L_0013f2bc;
L_0013f2a8:;
    r2 = (r12) | (0x10000000u);
    goto L_0013f2bc;
L_0013f2b0:;
    r2 = (r12) | (0x20000000u);
    goto L_0013f2bc;
L_0013f2b8:;
    r2 = (r12) | (0x40000000u);
L_0013f2bc:;
    _cfg_wr32((r3 + 0x14u), r2);
L_0013f2c0:;
    r1 = (lr) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0013f340; }
    r2 = _cfg_rd32((r4 + 0x170u));
    r2 = (r2) & (0xffu);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0013f304; }
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = (r0) + (0x8u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r11; }
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_0013f3b8; }
L_0013f2f8:;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (!Z) { r6 = (r6) | (0x20u); }
L_0013f304:;
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r11; }
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_0013f3cc; }
L_0013f320:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f33c; }
    r2 = (0x0u) - (r5);
    r1 = (r5 << 3u);
    r2 = (r10) + ((r2 << 3u));
    r1 = (((r1) & 0xFFu) >= 32u ? 0u : ((r0) << ((r1) & 31u)));
    r0 = (r1) | ((((r2 & 0xFFu) >= 32u) ? 0u : (r0 >> (r2 & 31u))));
L_0013f33c:;
    r7 = (r7) ^ (r0);
L_0013f340:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r9, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013f204; }
    _cfg_wr32((r4 + 0x2b0u), r7);
    r1 = _cfg_rd32((r4 + 0x280u));
    r0 = (r4) + (0x280u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r11; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013f390; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x280u);
    if (!Z) { r11 = (r1) + (r0); }
    r1 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32(sp);
    r0 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0014ad08(r0, r1, r2, r3);
    r6 = (r6) | (r0);
L_0013f390:;
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0013f3ac; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x18u));
    r0 = (r0) | (0x100u);
    _cfg_wr32((r1 + 0x18u), r0);
L_0013f3ac:;
    sp = (sp) + (0x1cu);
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
L_0013f3b8:;
    { u32 _a = (r2 + 0x1cu); u32 _wb = (r2 + 0x1cu); r3 = _cfg_rd32(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r11; }
    goto L_0013f2f8;
L_0013f3cc:;
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r11; }
    goto L_0013f320;
    return r0;
};

// DECOMP_FUNC(0x002ea100, 960)
extern "C" u32 __h18_lift_002ea100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ea100");
extern "C" u32 __h18_lift_002ea100(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r4 = 0x447e88u;
    s[3] = 0x3eaaaaabu;
    s[2] = 0x3e2aaaabu;
    r5 = 0x0u;
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[4] = _cfg_rd32((r0 + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0x20u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[1]);
    s[4] = _cfg_rd32((r0 + 0x30u));
    s[2] = _cfg_rd32((r0 + 0x24u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x24u), s[2]);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (Z) { goto L_002ea45c; }
    if (!Z && (N == V)) { goto L_002ea19c; }
    r7 = 0x4474f4u;
    r6 = 0x49f91cu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ea1b4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ea300; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    s[16] = 0x40a00000u;
    if (Z) { goto L_002ea34c; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { goto L_002ea49c; }
    goto L_002ea42c;
L_002ea19c:;
    (void)_cfg_sub_f(r1, 0x5au, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5bu, N, Z, C, V); }
    if (Z) { goto L_002ea44c; }
    (void)_cfg_sub_f(r1, 0x5cu, N, Z, C, V);
    if (Z) { goto L_002ea478; }
    goto L_002ea49c;
L_002ea1b4:;
    s[3] = 0x40400000u;
    _cfg_wr32((r0 + 0x54u), r5);
    _cfg_wr32((r0 + 0x58u), s[3]);
    r1 = (r6) + (0x84u);
    _cfg_wr8((r0 + 0x6cu), r5);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x42700000u;
    r0 = s[0];
    s[17] = 0x43340000u;
    s[16] = 0x3c8efa35u;
    s[18] = 0x42c80000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_002ea260; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r6 + 0x84u));
    { u32 _a = (r6 + 0x88u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r8 = (r0) + (0x28u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r6) + (0x84u);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    _cfg_wr32((r0 + 0x30u), s[2]);
    r0 = (r0) + (0x28u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x50u), s[0]);
    goto L_002ea2cc;
L_002ea260:;
    r0 = (r6) + (0x84u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r6) + (0x84u);
    _cfg_wr32((r0 + 0x50u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    _cfg_wr32((r0 + 0x30u), s[1]);
L_002ea2cc:;
    r0 = 0xau;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = 0xdbu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002ea44c;
L_002ea300:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002ea49c; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x1du;
    s[0] = 0x40000000u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002ea49c;
L_002ea34c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ea390; }
    r0 = _cfg_rd32(r4);
    r1 = 0xau;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002ea49c;
L_002ea390:;
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002ea3b4; }
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ea49c; }
L_002ea3b4:;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x94u), r5);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x54u), r5);
    _cfg_wr32((r0 + 0x58u), s[16]);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x0u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x5au;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002ea49c;
L_002ea42c:;
    r1 = 0x8u;
    _cfg_wr8((r6 + 0x22au), r5);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[16]);
    r0 = 0x1u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
L_002ea44c:;
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002ea49c;
L_002ea45c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xfu, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z && (N == V)) { r0 = 0x10u; }
    if (Z || (N != V)) { goto L_002ea49c; }
    goto L_002ea498;
L_002ea478:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (Z || (N != V)) { goto L_002ea49c; }
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = 0x1u;
L_002ea498:;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
L_002ea49c:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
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
    return __h18_call_002805d4(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001b0698, 1020)
extern "C" u32 __h18_lift_001b0698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001b0698");
extern "C" u32 __h18_lift_001b0698(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r1;
    r7 = r3;
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r6 = (r0) + (0x1cu);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    r0 = (r0) + ((r7 << 1u));
    r9 = (r7) - (0x1u);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_001b06d8; }
    (void)_cfg_sub_f(r8, 0xdu, N, Z, C, V);
    if (Z) { goto L_001b07d0; }
    goto L_001b077c;
L_001b06d8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r11 = 0x0u; }
    if (!Z) { r4 = r11; }
    if (Z) { goto L_001b0734; }
L_001b06e8:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001b0770; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r10 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001b0770; }
    goto L_001b0758;
L_001b0734:;
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b0758:;
    r1 = 0x2u;
    r0 = r10;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001b0788; }
L_001b0770:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001b06e8; }
L_001b077c:;
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b08ec; }
    goto L_001b0874;
L_001b0788:;
    (void)_cfg_sub_f(r11, r9, N, Z, C, V);
    if (!Z) { r11 = (r11) + (0x1u); }
    if (!Z) { goto L_001b0770; }
    r2 = _cfg_rd16((r10 + 0x46u));
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    r1 = (r1) + (0x9000u);
    r0 = _cfg_rd16s(r6);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    goto L_001b077c;
L_001b07d0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r11 = 0x0u; }
    if (!Z) { r4 = r11; }
    if (Z) { goto L_001b082c; }
L_001b07e0:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001b0868; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r10 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001b0868; }
    goto L_001b0850;
L_001b082c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b0850:;
    r1 = 0x2u;
    r0 = r10;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001b08a4; }
L_001b0868:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001b07e0; }
L_001b0874:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    r0 = (r0) + ((r7 << 1u));
    r4 = (r0) + (0xf00u);
    if (Z) { goto L_001b0948; }
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (Z) { goto L_001b099c; }
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (Z) { goto L_001b09f0; }
    (void)_cfg_sub_f(r8, 0x5u, N, Z, C, V);
    if (Z) { goto L_001b0a40; }
    goto L_001b0a68;
L_001b08a4:;
    (void)_cfg_sub_f(r11, r9, N, Z, C, V);
    if (!Z) { r11 = (r11) + (0x1u); }
    if (!Z) { goto L_001b0868; }
    r2 = _cfg_rd16((r10 + 0x46u));
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    r1 = (r1) + (0x9000u);
    r0 = _cfg_rd16s((r6 + 0x2u));
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    goto L_001b0874;
L_001b08ec:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b0924; }
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r4 = (r0) + (0x500u);
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd16((r4 + 0xbeu));
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xbeu));
    r1 = _cfg_rd16((r6 + 0xau));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001b0a18; }
    goto L_001b0a68;
L_001b0924:;
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b0948:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b0978; }
    r2 = _cfg_rd16((r4 + 0x20u));
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001b0a18; }
    goto L_001b0a68;
L_001b0978:;
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b099c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b09cc; }
    r2 = _cfg_rd16((r4 + 0x90u));
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0xcu));
    r1 = _cfg_rd16((r4 + 0x90u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001b0a18; }
    goto L_001b0a68;
L_001b09cc:;
    r0 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b09f0:;
    r3 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b0a20; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (r7) - (0x1u);
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0x15u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_001b0a68; }
L_001b0a18:;
    r5 = 0x1u;
    goto L_001b0a68;
L_001b0a20:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r6 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b0a68; }
    goto L_001b0a18;
L_001b0a40:;
    r3 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b0a74; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (r7) - (0x1u);
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xeu));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (Z) { goto L_001b0a18; }
L_001b0a68:;
    sp = (sp) + (0x14u);
    r0 = r5;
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
L_001b0a74:;
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (~(0x0u));
    r1 = r8;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b0a68; }
    goto L_001b0a18;
    return r0;
};

// DECOMP_FUNC(0x002e8ba0, 1020)
extern "C" u32 __h18_lift_002e8ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e8ba0");
extern "C" u32 __h18_lift_002e8ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r4 = 0x447e88u;
    s[1] = 0x3eaaaaabu;
    s[2] = 0x3e2aaaabu;
    r7 = 0x4474f4u;
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[3] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (Z) { goto L_002e8ecc; }
    if (N == V) { goto L_002e8c4c; }
    r6 = 0x49f91cu;
    s[16] = 0x40a00000u;
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002e8d9c; }
    if (N == V) { goto L_002e8c38; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e8c70; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002e8f38; }
    goto L_002e8d50;
L_002e8c38:;
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_002e8e58; }
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (!Z) { goto L_002e8f38; }
    goto L_002e8e7c;
L_002e8c4c:;
    (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V);
    if (Z) { goto L_002e8f0c; }
    (void)_cfg_sub_f(r1, 0x5au, N, Z, C, V);
    if (Z) { goto L_002e8f5c; }
    (void)_cfg_sub_f(r1, 0x5bu, N, Z, C, V);
    if (Z) { goto L_002e8f6c; }
    (void)_cfg_sub_f(r1, 0x5cu, N, Z, C, V);
    if (!Z) { goto L_002e8f38; }
    goto L_002e8f80;
L_002e8c70:;
    s[0] = 0x40400000u;
    _cfg_wr32((r0 + 0x54u), r5);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r1 = (r6) + (0x84u);
    _cfg_wr8((r0 + 0x6cu), r5);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x28u);
    s[16] = 0x3c8efa35u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = _cfg_rd32((r6 + 0xa0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[17] = 0x42200000u;
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[0] = _cfg_rd32((r6 + 0xa0u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    _cfg_wr32((r0 + 0x30u), s[1]);
    r1 = _cfg_rd32((r6 + 0x90u));
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = 0xbu;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = (~(0x1u));
    _cfg_wr32((r1 + 0xacu), r0);
    r0 = 0xdbu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x90u));
    s[17] = _cfg_rd32((r6 + 0x84u));
    s[19] = _cfg_rd32((r6 + 0x88u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[18] = _cfg_rd32((r6 + 0x8cu));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[20] = 0x42a00000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r6 + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = s[18];
    s[1] = s[19];
    s[3] = _cfg_rd32((r6 + 0xa0u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = s[17];
    r0 = __h18_call_001b4374(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002e8f5c;
L_002e8d50:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002e8f38; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x1du;
    s[0] = 0x40000000u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002e8f38;
L_002e8d9c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x1u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002e8de0; }
    r0 = _cfg_rd32(r4);
    r1 = 0xau;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002e8f38;
L_002e8de0:;
    r0 = 0x5u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002e8e04; }
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002e8f38; }
L_002e8e04:;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x94u), r5);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x54u), r5);
    _cfg_wr32((r0 + 0x58u), s[16]);
    r1 = _cfg_rd32((r6 + 0x80u));
    r0 = 0x0u;
    r0 = __h18_call_0024f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0021df5c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x5au;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002e8f38;
L_002e8e58:;
    r1 = 0x8u;
    _cfg_wr8((r6 + 0x22au), r5);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[16]);
    r0 = 0x1u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002e8f5c;
L_002e8e7c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z) { goto L_002e8f38; }
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002e8f5c;
L_002e8ecc:;
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002e8f38; }
    r0 = __h18_call_0021df5c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x94u), r5);
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002e8f5c;
L_002e8f0c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z) { goto L_002e8f38; }
    r0 = __h18_call_0020d660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r0 = 0xau;
L_002e8f34:;
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
L_002e8f38:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002805d4(r0, r1, r2, r3);
L_002e8f5c:;
    r0 = (r0) + (0x4u);
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_002e8f38;
L_002e8f6c:;
    /* nop/hint */
    r0 = __h18_call_0020d660(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    goto L_002e8f5c;
L_002e8f80:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { goto L_002e8f38; }
    goto L_002e8f34;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003d5d1c, 1028)
extern "C" u32 __h18_lift_003d5d1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003d5d1c");
extern "C" u32 __h18_lift_003d5d1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r1;
    r1 = r2;
    r2 = r3;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    sp = (sp) - (0x3cu);
    r5 = (sp) + (0x80u);
    { u32 _b = r5;
    r3 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    s[24] = 0x0u;
    s[0] = _cfg_rd32((r6 + 0x8u));
    _cfg_vcmp_f(s[0], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003d5d64; }
    sp = (sp) + (0x3cu);
    r0 = (r0) + (0x58u);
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
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002c20a8(r0, r1, r2, r3);
L_003d5d64:;
    r12 = _cfg_rd32(r1);
    { u32 _a = (r1 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r7 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x4u), r12);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r5 = 0x0u;
    s[25] = 0x3f800000u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r7 = (r4) + (0x1cu);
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
    _cfg_wr8((r4 + 0x1u), r5);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[5] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[4] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[2] = _cfg_rd32((r4 + 0x18u));
    r7 = 0x476634u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    _cfg_vcmp_f(s[1], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003d60a0; }
    s[6] = s[5];
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[5] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[0] = _cfg_rd32((r6 + 0x8u));
    s[26] = 0x3f360b61u;
    r5 = (r4) + (0x38u);
    _cfg_vcmp_f(s[4], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003d5e94; }
    _cfg_vcmp_f(s[3], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003d5e94; }
    _cfg_vcmp_f(s[1], s[24], N, Z, C, V);
    s[0] = 0xbf800000u;
    _cfg_wr32(r5, s[25]);
    _cfg_wr32((r5 + 0x4u), s[24]);
    _cfg_wr32((r5 + 0x8u), s[24]);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r5 + 0xcu), s[1]);
    _cfg_wr32((r5 + 0x10u), s[24]);
    _cfg_wr32((r5 + 0x14u), s[24]);
    _cfg_wr32((r5 + 0x20u), s[24]);
    _cfg_wr32((r5 + 0x28u), s[24]);
    if (C && !Z) { goto L_003d5e74; }
    _cfg_wr32((r5 + 0x18u), s[25]);
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x1cu), s[1]);
    _cfg_wr32((r5 + 0x24u), s[0]);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r5 + 0x2cu), r0);
    goto L_003d5f88;
L_003d5e74:;
    _cfg_wr32((r5 + 0x18u), s[0]);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r5 + 0x1cu), r0);
    _cfg_wr32((r5 + 0x24u), s[25]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x2cu), s[0]);
    goto L_003d5f88;
L_003d5e94:;
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    r1 = (sp) + (0x34u);
    r0 = (sp) + (0x30u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[7] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    s[6] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[5] = _cfg_u32(_cfg_f32(s[25]) / _cfg_f32(s[6]));
    s[20] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[18] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[19] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[25]) / _cfg_f32(s[7]));
    s[23] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[24]));
    s[16] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[17] = _cfg_u32(-(_cfg_f32(s[4]) * _cfg_f32(s[2])));
    s[22] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[16]));
    s[21] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[17]));
    s[23] = _cfg_u32(_cfg_f32(s[23]) - (_cfg_f32(s[20]) * _cfg_f32(s[16])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) - (_cfg_f32(s[18]) * _cfg_f32(s[17])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) - (_cfg_f32(s[19]) * _cfg_f32(s[24])));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    r0 = (sp) + (0x30u);
    s[7] = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[11] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[18]));
    r0 = (r4) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[23]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[22]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[9]) * _cfg_f32(s[20])));
    _cfg_wr32(r5, s[2]);
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    _cfg_wr32((r5 + 0x4u), s[6]);
    _cfg_wr32((r5 + 0x8u), s[4]);
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[9]) * _cfg_f32(s[8])));
    s[2] = _cfg_u32((-_cfg_f32(s[11])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) - (_cfg_f32(s[10]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) - (_cfg_f32(s[10]) * _cfg_f32(s[5])));
    _cfg_wr32((r5 + 0xcu), s[1]);
    _cfg_wr32((r5 + 0x10u), s[3]);
    _cfg_wr32((r5 + 0x14u), s[8]);
    _cfg_wr32((r5 + 0x18u), s[5]);
    _cfg_wr32((r5 + 0x1cu), s[0]);
    _cfg_wr32((r5 + 0x20u), s[18]);
    _cfg_wr32((r5 + 0x24u), s[20]);
    _cfg_wr32((r5 + 0x28u), s[19]);
    _cfg_wr32((r5 + 0x2cu), s[2]);
L_003d5f88:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003d5fe4; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d5fe4; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[25]);
    _cfg_wr32((r0 + 0x4u), s[24]);
    _cfg_wr32((r0 + 0x8u), s[24]);
    _cfg_wr32((r0 + 0xcu), s[24]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[24]);
    _cfg_wr32((r0 + 0x1cu), s[24]);
    _cfg_wr32((r0 + 0x20u), s[24]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    _cfg_wr32((r0 + 0x2cu), s[24]);
    r0 = 0x476634u;
    r0 = r0;
L_003d5fe4:;
    r1 = 0x4efd6cu;
    r0 = sp;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x1u;
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[26]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[26]));
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r2 = (r4) + (0x1cu);
    r1 = sp;
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r1 = (r4) + (0x38u);
    r0 = (r4) + (0x128u);
    r0 = __h18_call_002b7b34(r0, r1, r2, r3);
    r0 = (r4) + (0x38u);
    lr = (r4) + (0x198u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r4) + (0x58u);
    r5 = (r4) + (0x1b8u);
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
    r2 = (r4) + (0x1d0u);
    r0 = (r4) + (0x198u);
    _cfg_wr32((r4 + 0x1c8u), s[24]);
    _cfg_wr32((r4 + 0x1ccu), s[24]);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d607c; }
L_003d6070:;
    r1 = (r4) + (0x38u);
    r0 = r4;
    r0 = __h18_call_0011cfa4(r0, r1, r2, r3);
L_003d607c:;
    sp = (sp) + (0x3cu);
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
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_003d60a0:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d607c; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003d6108; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d6108; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[25]);
    _cfg_wr32((r0 + 0x4u), s[24]);
    _cfg_wr32((r0 + 0x8u), s[24]);
    _cfg_wr32((r0 + 0xcu), s[24]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[24]);
    _cfg_wr32((r0 + 0x1cu), s[24]);
    _cfg_wr32((r0 + 0x20u), s[24]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    }
    _cfg_wr32((r0 + 0x2cu), s[24]);
    r0 = 0x476634u;
    r0 = r0;
L_003d6108:;
    r1 = 0x4efd6cu;
    r0 = sp;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d6070;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00250b4c, 1036)
extern "C" u32 __h18_lift_00250b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250b4c");
extern "C" u32 __h18_lift_00250b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r10 = 0x447580u;
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    sp = (sp) - (0x84u);
    r7 = r2;
    r4 = r0;
    r5 = r1;
    r11 = r3;
    r9 = (r10) - (0x30u);
    if (Z) { goto L_00250b94; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r4) - (0x19u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C || Z) { goto L_00250c28; }
    (void)_cfg_sub_f(r4, 0x66u, N, Z, C, V);
    if (!Z) { goto L_00250c3c; }
    goto L_00250c28;
L_00250b94:;
    (void)_cfg_sub_f(r4, 0x3e8u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r10) + ((r0 << 2u)); }
    if (!Z && (N == V)) { r1 = _cfg_rd32((r0 - 0xfa0u)); }
    if (Z) { r1 = (0x250ba8u) + (0x2e4u); }
    if (Z) { r0 = r3; }
    if (Z) { return __h18_call_00250ee0(r0, r1, r2, r3); }
    if (!Z && (N == V)) { goto L_00250bc8; }
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r9 + (r1 << 2u))); }
    if (Z) { goto L_00250bc8; }
    (void)_cfg_sub_f(r4, 0x65u, N, Z, C, V);
    if (Z) { goto L_00250bd0; }
    goto L_00250d08;
L_00250bc8:;
    r0 = r3;
    return __h18_call_00250ee0(r0, r1, r2, r3);
L_00250bd0:;
    /* nop/hint */
    r0 = __h18_call_00246ab0(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = sp;
    r1 = (0x250bf0u) + (0x2a4u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_001b42ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r3 = (sp) + (0x40u);
    r2 = sp;
    r1 = (0x250c1cu) + (0x27cu);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250c28:;
    r0 = 0x144u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00250cc4; }
L_00250c3c:;
    r0 = (r4) - (0x1fu);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C || Z) { goto L_00250c50; }
    (void)_cfg_sub_f(r4, 0x67u, N, Z, C, V);
    if (!Z) { goto L_00250c64; }
L_00250c50:;
    r0 = 0x15au;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00250cc4; }
L_00250c64:;
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_00250cac; }
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (Z) { r6 = 0x2u; }
    if (Z) { goto L_00250cb8; }
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N == V) { goto L_00250cb8; }
    r1 = (r8) + (r4);
    r1 = _cfg_rd8((r1 + 0xe14u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00250cb8; }
L_00250ca4:;
    r6 = r0;
    goto L_00250cb8;
L_00250cac:;
    r1 = _cfg_rd8((r8 + 0xe3du));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00250ca4; }
L_00250cb8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00250d00; }
    goto L_00250cd8;
L_00250cc4:;
    r1 = (0x250cccu) + (0x1c0u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250cd8:;
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00250d00; }
    r1 = _cfg_rd32((r9 + (r0 << 2u)));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250d00:;
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_00250d9c; }
L_00250d08:;
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (Z) { goto L_00250ddc; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_00250df8; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_00250e20; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_00250e00; }
    (void)_cfg_sub_f(r4, 0x13u, N, Z, C, V);
    if (Z) { goto L_00250e50; }
    (void)_cfg_sub_f(r4, 0x1bu, N, Z, C, V);
    if (Z) { goto L_00250e6c; }
    (void)_cfg_sub_f(r4, 0x1cu, N, Z, C, V);
    if (Z) { return __h18_call_00250eb4(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (Z) { return __h18_call_00250ed0(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x21u, N, Z, C, V);
    if (Z) { return __h18_call_00250eec(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x22u, N, Z, C, V);
    if (Z) { return __h18_call_00250efc(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0xcbu, N, Z, C, V);
    if (Z) { goto L_00250d70; }
    (void)_cfg_sub_f(r4, 0x65u, N, Z, C, V);
    if (Z) { return __h18_call_00250f08(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x66u, N, Z, C, V);
    if (N != V) { return __h18_call_00250f08(r0, r1, r2, r3); }
L_00250d70:;
    r0 = r4;
    r0 = __h18_call_00246ab0(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = sp;
    r1 = (0x250d90u) + (0x104u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250d9c:;
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd8s((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00250dc8; }
    r1 = _cfg_rd32((r10 + (r0 << 2u)));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250dc8:;
    r1 = (0x250dd0u) + (0xd4u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250ddc:;
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    if (!Z) { return __h18_call_00250f08(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250df8:;
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (Z) { goto L_00250e0c; }
L_00250e00:;
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (Z) { goto L_00250e3c; }
    return __h18_call_00250f08(r0, r1, r2, r3);
L_00250e0c:;
    r1 = _cfg_rd32((r9 + 0x8u));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250e20:;
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z) { return __h18_call_00250f08(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250e3c:;
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250e50:;
    (void)_cfg_sub_f(r5, 0xeu, N, Z, C, V);
    if (!Z) { return __h18_call_00250f08(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
L_00250e6c:;
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!Z) { return __h18_call_00250f08(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r9 + 0x18u));
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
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
};

// DECOMP_FUNC(0x003fd12c, 1088)
extern "C" u32 __h18_lift_003fd12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fd12c");
extern "C" u32 __h18_lift_003fd12c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0x4u);
    r4 = r0;
    r0 = (r1) - (r4);
    r8 = 0x10u;
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 4u), N, Z, C, V);
    r5 = r2;
    if (N == V) { goto L_003fd4a8; }
L_003fd14c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fd194; }
    r2 = (r1) - (r4);
    r0 = r1;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 4u)) >= 32u ? 31u : (_cfg_asr32(r2, 4u)));
    r7 = r4;
    r2 = (r2) + ((r2 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    r2 = _cfg_rd32((r4 + 0x8u));
    r3 = (r4) + ((r3 << 4u));
    r12 = _cfg_rd32((r3 + 0x8u));
    r3 = _cfg_rd32((r1 - 0x8u));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!C || Z) { goto L_003fd4c0; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!C || Z) { goto L_003fd4b0; }
L_003fd18c:;
    r2 = r12;
    goto L_003fd4d4;
L_003fd194:;
    r9 = (r1) - (r4);
    r5 = 0x2u;
    (void)_cfg_sub_f(r5, _cfg_asr32(r9, 4u), N, Z, C, V);
    lr = r4;
    r6 = r1;
    if (!Z && (N == V)) { goto L_003fd298; }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r9, 4u)) >= 32u ? 31u : (_cfg_asr32(r9, 4u)));
    r0 = (r2) - (0x2u);
    r0 = (r0) + ((r0 >> 31u));
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
L_003fd1bc:;
    r0 = r7;
    r1 = (r4) + ((r7 << 4u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r8 = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r1 + 0xcu));
    r1 = (r5) + ((r0 << 1u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { goto L_003fd210; }
L_003fd1dc:;
    r3 = (r4) + ((r1 << 4u));
    r12 = _cfg_rd32((r3 + 0x8u));
    r3 = _cfg_rd32((r3 - 0x8u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { r1 = (r1) - (0x1u); }
    r3 = (r4) + ((r1 << 4u));
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r3 = (r4) + ((r0 << 4u));
    r0 = r1;
    r1 = (r5) + ((r0 << 1u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_003fd1dc; }
L_003fd210:;
    /* nop */
    if (!Z) { goto L_003fd230; }
    r12 = (r4) + ((r1 << 4u));
    r12 = (r12) - (0x10u);
    r3 = (r4) + ((r0 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
L_003fd230:;
    r1 = r4;
    r12 = r7;
L_003fd238:;
    r3 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r3 = (r3) + ((r3 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u)));
    if (Z || (N != V)) { goto L_003fd27c; }
    r10 = (r1) + ((r3 << 4u));
    r11 = _cfg_rd32((r10 + 0x8u));
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (C) { goto L_003fd27c; }
    { u32 _b = r10;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (r1) + ((r0 << 4u));
    s[5] = _cfg_rd32((r10 + 0xcu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((r0 + 0x8u), r11);
    _cfg_wr32((r0 + 0xcu), s[5]);
    r0 = r3;
    goto L_003fd238;
L_003fd27c:;
    r0 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { r7 = (r12) - (0x1u); }
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), s[2]);
    if (!Z) { goto L_003fd1bc; }
L_003fd298:;
    r2 = r6;
    (void)_cfg_sub_f(r6, r2, N, Z, C, V);
    if (C) { goto L_003fd3a4; }
L_003fd2a4:;
    r7 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((lr + 0x8u));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (C) { goto L_003fd398; }
    r12 = _cfg_rd32((lr + 0xcu));
    r4 = (r2) + (0x8u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = _cfg_asr32(r3, (_cfg_asr32(r9, 4u)) >= 32u ? 31u : (_cfg_asr32(r9, 4u)));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r8 = r0;
    r1 = 0x2u;
    if (Z || (N != V)) { goto L_003fd31c; }
L_003fd2e8:;
    r12 = (lr) + ((r1 << 4u));
    r4 = _cfg_rd32((r12 + 0x8u));
    r12 = _cfg_rd32((r12 - 0x8u));
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!C) { r1 = (r1) - (0x1u); }
    r12 = (lr) + ((r1 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r12 = (lr) + ((r0 << 4u));
    r0 = r1;
    r1 = (r5) + ((r0 << 1u));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (N != V) { goto L_003fd2e8; }
L_003fd31c:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_003fd33c; }
    r12 = (lr) + ((r1 << 4u));
    r12 = (r12) - (0x10u);
    r3 = (lr) + ((r0 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
L_003fd33c:;
    r1 = lr;
L_003fd340:;
    r3 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    r3 = (r3) + ((r3 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u)));
    if (Z || (N != V)) { goto L_003fd388; }
    r12 = (r1) + ((r3 << 4u));
    r4 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (C) { goto L_003fd388; }
    s[3] = _cfg_rd32(r12);
    s[4] = _cfg_rd32((r12 + 0x4u));
    s[5] = _cfg_rd32((r12 + 0xcu));
    r0 = (r1) + ((r0 << 4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((r0 + 0x8u), r4);
    _cfg_wr32((r0 + 0xcu), s[5]);
    r0 = r3;
    goto L_003fd340;
L_003fd388:;
    r0 = (lr) + ((r0 << 4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x8u), r7);
    _cfg_wr32((r0 + 0xcu), s[2]);
L_003fd398:;
    r2 = (r2) + (0x10u);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C) { goto L_003fd2a4; }
L_003fd3a4:;
    r8 = 0x1u;
    (void)_cfg_sub_f(r8, _cfg_asr32(r9, 4u), N, Z, C, V);
    if (N == V) { goto L_003fd4a8; }
L_003fd3b0:;
    (void)_cfg_sub_f(lr, r6, N, Z, C, V);
    r1 = lr;
    if (Z) { goto L_003fd498; }
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r6) - (0x10u);
    r3 = _cfg_rd32((r6 - 0x8u));
    s[4] = _cfg_rd32((r6 - 0x4u));
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r0) - (r1);
    r2 = 0x0u;
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    r12 = r2;
    r0 = 0x2u;
    if (Z || (N != V)) { goto L_003fd424; }
L_003fd3f0:;
    r4 = (r1) + ((r0 << 4u));
    r9 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32((r4 - 0x8u));
    (void)_cfg_sub_f(r9, r4, N, Z, C, V);
    if (!C) { r0 = (r0) - (0x1u); }
    r4 = (r1) + ((r0 << 4u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r4 = (r1) + ((r2 << 4u));
    r2 = r0;
    r0 = (r5) + ((r2 << 1u));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N != V) { goto L_003fd3f0; }
L_003fd424:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_003fd444; }
    r4 = (r1) + ((r0 << 4u));
    r4 = (r4) - (0x10u);
    r7 = (r1) + ((r2 << 4u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) - (0x1u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_003fd444:;
    r0 = (r2) - (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_003fd488; }
    r7 = (r1) + ((r0 << 4u));
    r4 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (C) { goto L_003fd488; }
    { u32 _b = r7;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r2 = (r1) + ((r2 << 4u));
    r7 = _cfg_rd32((r7 + 0xcu));
    r11 = (r2) + (0x8u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r2 = r0;
    goto L_003fd444;
L_003fd488:;
    r0 = (lr) + ((r2 << 4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    _cfg_wr32((r0 + 0x8u), r3);
    _cfg_wr32((r0 + 0xcu), s[4]);
L_003fd498:;
    r6 = (r6) - (0x10u);
    r0 = (r6) - (lr);
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 4u), N, Z, C, V);
    if (N != V) { goto L_003fd3b0; }
L_003fd4a8:;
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
L_003fd4b0:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C) { goto L_003fd4d4; }
L_003fd4b8:;
    r2 = r3;
    goto L_003fd4d4;
L_003fd4c0:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C) { goto L_003fd4d4; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { goto L_003fd4b8; }
    goto L_003fd18c;
L_003fd4d4:;
    r3 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C) { goto L_003fd4f0; }
L_003fd4e0:;
    r7 = (r7) + (0x10u);
    r3 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C) { goto L_003fd4e0; }
L_003fd4f0:;
    r0 = (r0) - (0x10u);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C) { goto L_003fd4f0; }
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C) { goto L_003fd534; }
    r2 = r5;
    r0 = r7;
    r0 = __h18_lift_003fd12c(r0, r1, r2, r3);
    r0 = (r5) + ((r5 >> 31u));
    r1 = r7;
    r5 = _cfg_asr32(r5, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r0 = (r7) - (r4);
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 4u), N, Z, C, V);
    if (N != V) { goto L_003fd14c; }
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
L_003fd534:;
    r12 = (r7) + (0x8u);
    s[3] = r3;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r6 = (r0) + (0x8u);
    s[4] = _cfg_rd32((r0 + 0xcu));
    { u32 _b = r12;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = _cfg_rd32(r7);
    s[0] = _cfg_rd32((r7 + 0x4u));
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r7 = (r7) + (0x10u);
    _cfg_wr32(r0, lr);
    _cfg_wr32((r0 + 0x4u), s[0]);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    goto L_003fd4d4;
    return r0;
};

extern "C" u32 cursor_pair_query_254ca8(u32, u32, u32) __asm__("ui_func_00254ca8");
namespace {
inline bool axis_less(u32 a, u32 b) { return static_cast<s32>(a) < static_cast<s32>(b); }
inline u32 axis_word(volatile u32* words, u32 offset) { return words[offset / 4]; }
inline void axis_store(volatile u32* words, u32 offset, u32 value) { words[offset / 4] = value; }

inline u32 axis_forward(volatile u32* w) {
    const u32 count = axis_word(w, 0x1c);
    if (!axis_less(1, count)) return 0;
    const u32 start = axis_word(w, 0x14);
    const u32 width = axis_word(w, 0x10);
    const u32 index = axis_word(w, 0x20);
    u32 threshold = width - start;
    if (!axis_less(0, threshold)) threshold = 1;
    const u32 next = index + 1u;
    if (axis_less(next, threshold)) {
        if (axis_less(next, count)) { axis_store(w, 0x20, next); return 1; }
        if (axis_word(w, 0) & 1u) return 0;
        axis_store(w, 0x20, 0); axis_store(w, 0x24, 0); return 1;
    }
    const u32 offset = axis_word(w, 0x24);
    if (axis_less(width + offset, count)) { axis_store(w, 0x24, offset + 1u); return 1; }
    if (axis_less(offset + index, count - 1u)) { axis_store(w, 0x20, next); return 1; }
    if (axis_word(w, 0) & 1u) return 0;
    axis_store(w, 0x20, 0); axis_store(w, 0x24, 0); return 1;
}

inline u32 axis_reverse(volatile u32* w) {
    const u32 count = axis_word(w, 0x1c);
    if (!axis_less(1, count)) return 0;
    u32 width = axis_word(w, 0x10);
    u32 start = axis_word(w, 0x14);
    const u32 index = axis_word(w, 0x20);
    if (axis_less(count, width)) width = count;
    if (axis_less(start, 0)) start = 0;
    const u32 previous = index - 1u;
    if (axis_less(previous, start)) {
        const u32 offset = axis_word(w, 0x24);
        const u32 decremented = offset - 1u;
        // SUBS/BMI tests the result's N flag, including signed overflow.
        if ((decremented & 0x80000000u) == 0) {
            axis_store(w, 0x24, decremented); return 2;
        }
        if (axis_less(0, offset + index)) { axis_store(w, 0x20, previous); return 2; }
    } else if (axis_less(0, index)) {
        axis_store(w, 0x20, previous); return 2;
    }
    if (axis_word(w, 0) & 1u) return 0;
    axis_store(w, 0x20, width - 1u);
    axis_store(w, 0x24, count - width);
    return 2;
}
}

// DECOMP_FUNC(0x001ff3c4, 1104)
extern "C" __attribute__((minsize)) u32 camp_func_001ff3c4(void* object) {
    auto bytes = static_cast<volatile u8*>(object);
    auto words = static_cast<volatile u32*>(object);
    u32 flags = axis_word(words, 0);
    if (flags & 2u) axis_store(words, 0, flags | 1u);

    // All ten calls are eager; reload ID bytes at each original call boundary.
    const u32 a0 = cursor_pair_query_254ca8(bytes[4], bytes[8], 0);
    const u32 b0 = cursor_pair_query_254ca8(bytes[5], bytes[9], 0);
    const u32 a2 = cursor_pair_query_254ca8(bytes[4], bytes[8], 2);
    const u32 b2 = cursor_pair_query_254ca8(bytes[5], bytes[9], 2);
    const u32 a1 = cursor_pair_query_254ca8(bytes[4], bytes[8], 1);
    const u32 b1 = cursor_pair_query_254ca8(bytes[5], bytes[9], 1);
    const u32 c2 = cursor_pair_query_254ca8(bytes[6], bytes[10], 2);
    const u32 d2 = cursor_pair_query_254ca8(bytes[7], bytes[11], 2);
    const u32 c1 = cursor_pair_query_254ca8(bytes[6], bytes[10], 1);
    const u32 d1 = cursor_pair_query_254ca8(bytes[7], bytes[11], 1);

    if (a0) {
        flags = axis_word(words, 0);
        if ((flags & 4u) || axis_word(words, 0x24) + axis_word(words, 0x20) - axis_word(words, 0x1c) != 0xffffffffu)
            axis_store(words, 0, flags & ~1u);
        return axis_forward(words);
    }
    if (b0) {
        flags = axis_word(words, 0);
        if ((flags & 4u) || axis_word(words, 0x24) + axis_word(words, 0x20) != 0)
            axis_store(words, 0, flags & ~1u);
        return axis_reverse(words);
    }
    if (c2) {
        if (!c1) return 0;
        const u32 width = axis_word(words, 0x10);
        const u32 count = axis_word(words, 0x1c);
        const u32 offset = axis_word(words, 0x24);
        if (!axis_less(offset + width, count)) {
            const u32 limited = axis_less(count, width) ? count : width;
            axis_store(words, 0x20, limited - 1u);
            axis_store(words, 0x24, count - limited);
            return 0;
        }
        u32 next = axis_word(words, 0x18) + offset;
        axis_store(words, 0x24, next);
        if (axis_less(count, next + width)) axis_store(words, 0x24, count - width);
        return 3;
    }
    if (d2) {
        if (!d1) return 0;
        const u32 offset = axis_word(words, 0x24);
        if (!axis_less(0, offset)) {
            axis_store(words, 0x24, 0);
            axis_store(words, 0x20, 0);
            return 0;
        }
        const u32 next = offset - axis_word(words, 0x18);
        axis_store(words, 0x24, next);
        if (!axis_less(0, next)) axis_store(words, 0x24, 0);
        return 4;
    }
    if (a2) return a1 ? axis_forward(words) : 0;
    if (b2) return b1 ? axis_reverse(words) : 0;
    return 0;
}

// DECOMP_FUNC(0x00364370, 1116)
extern "C" __attribute__((naked)) void func_00364370() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0xd010, 0xe24d\n"
        ".hword 0x4000, 0xe1a0, 0x7001, 0xe1a0\n"
        ".hword 0x5000, 0xe3a0, 0x3141, 0xeb00\n"
        ".hword 0x5000, 0xe185, 0x0102, 0xe215\n"
        ".hword 0x00e3, 0x4a00, 0x0220, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x00e0, 0x0a00\n"
        ".hword 0x1100, 0xe1a0, 0x0000, 0xe597\n"
        ".hword 0x2004, 0xe3a0, 0x3008, 0xe590\n"
        ".hword 0x0007, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x1000, 0xe1b0, 0x5102, 0x0385\n"
        ".hword 0x2102, 0xe215, 0x0005, 0xe1a0\n"
        ".hword 0x00d6, 0x4a00, 0x3220, 0xe594\n"
        ".hword 0x1004, 0xe58d, 0x1008, 0xe58d\n"
        ".hword 0x100c, 0xe59d, 0x0f8a, 0xe284\n"
        ".hword 0x200d, 0xe1a0, 0x1103, 0xe201\n"
        ".hword 0x1003, 0xe181, 0x1103, 0xe3c1\n"
        ".hword 0x0002, 0xe150, 0xa000, 0xe3a0\n"
        ".hword 0x7000, 0xe58d, 0x100c, 0xe58d\n"
        ".hword 0x000d, 0x0a00, 0x2004, 0xe28d\n"
        ".hword 0x2a01, 0xed90, 0x7a90, 0xee01\n"
        ".hword 0x0a02, 0xec92, 0x1a10, 0xee01\n"
        ".hword 0x2a01, 0xed8d, 0x2a02, 0xed90\n"
        ".hword 0x2a02, 0xed8d, 0x2a03, 0xed90\n"
        ".hword 0x2a03, 0xed8d, 0x2a00, 0xed90\n"
        ".hword 0x2a00, 0xed8d, 0x1a01, 0xece0\n"
        ".hword 0x0a03, 0xec80, 0x0004, 0xe59d\n"
        ".hword 0x0008, 0xe58d, 0x0000, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x0004, 0x0a00\n"
        ".hword 0x0000, 0xe59d, 0x1004, 0xe59d\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0f8b, 0xe284\n"
        ".hword 0x6220, 0xe594, 0x0003, 0xe890\n"
        ".hword 0x1000, 0xe041, 0x0141, 0xe156\n"
        ".hword 0x0004, 0xaa00, 0x0000, 0xe356\n"
        ".hword 0x6000, 0xb3a0, 0x0106, 0xe080\n"
        ".hword 0x0230, 0xe584, 0x000f, 0xea00\n"
        ".hword 0x0234, 0xe594, 0x0103, 0xe3c0\n"
        ".hword 0x0006, 0xe150, 0x0008, 0xaa00\n"
        ".hword 0x0228, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x0234, 0xe594\n"
        ".hword 0x0103, 0xe200, 0x0101, 0xe350\n"
        ".hword 0x0052, 0x0a00, 0x0234, 0xe594\n"
        ".hword 0x6103, 0xe3c0, 0x022c, 0xe594\n"
        ".hword 0x0106, 0xe080, 0x0230, 0xe584\n"
        ".hword 0x222c, 0xe594, 0x1000, 0xe1a0\n"
        ".hword 0x0000, 0xe3a0, 0x1002, 0xe041\n"
        ".hword 0x0141, 0xe150, 0x0007, 0xaa00\n"
        ".hword 0x122c, 0xe594, 0xa100, 0xe781\n"
        ".hword 0x1230, 0xe594, 0x222c, 0xe594\n"
        ".hword 0x0001, 0xe280, 0x1002, 0xe041\n"
        ".hword 0x0141, 0xe150, 0xfff7, 0xbaff\n"
        ".hword 0x0220, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0081, 0x0a00, 0x1100, 0xe1a0\n"
        ".hword 0x0000, 0xe597, 0x2004, 0xe3a0\n"
        ".hword 0x3008, 0xe590, 0x0007, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x2000, 0xe1b0\n"
        ".hword 0x5102, 0x0385, 0x1102, 0xe215\n"
        ".hword 0x0005, 0xe1a0, 0x0077, 0x4a00\n"
        ".hword 0x1220, 0xe594, 0x2004, 0xe58d\n"
        ".hword 0x2008, 0xe58d, 0x200c, 0xe59d\n"
        ".hword 0x0f8f, 0xe284, 0x300d, 0xe1a0\n"
        ".hword 0x2103, 0xe202, 0x1002, 0xe181\n"
        ".hword 0x1103, 0xe3c1, 0x0003, 0xe150\n"
        ".hword 0x7000, 0xe58d, 0x100c, 0xe58d\n"
        ".hword 0x000d, 0x0a00, 0x8004, 0xe28d\n"
        ".hword 0x6004, 0xe590, 0x1008, 0xe898\n"
        ".hword 0x2001, 0xe1a0, 0x6004, 0xe58d\n"
        ".hword 0x6008, 0xe590, 0x1007, 0xe1a0\n"
        ".hword 0x6008, 0xe58d, 0x600c, 0xe590\n"
        ".hword 0x600c, 0xe58d, 0x6000, 0xe590\n"
        ".hword 0x6000, 0xe58d, 0x200c, 0xe580\n"
        ".hword 0x100a, 0xe880, 0x0004, 0xe59d\n"
        ".hword 0x0008, 0xe58d, 0x0000, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x0004, 0x0a00\n"
        ".hword 0x0000, 0xe59d, 0x1004, 0xe59d\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0d09, 0xe284\n"
        ".hword 0x6220, 0xe594, 0x0003, 0xe890\n"
        ".hword 0x1000, 0xe041, 0x0141, 0xe156\n"
        ".hword 0x002b, 0xaa00, 0x0000, 0xe356\n"
        ".hword 0x6000, 0xb3a0, 0x0106, 0xe080\n"
        ".hword 0x0244, 0xe584, 0x0036, 0xea00\n"
        ".hword 0x0228, 0xe594, 0x1106, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0x3008, 0xe592\n"
        ".hword 0x2020, 0xe3a0, 0xff33, 0xe12f\n"
        ".hword 0x8000, 0xe1a0, 0x0f8b, 0xe284\n"
        ".hword 0x9000, 0xe3a0, 0x0005, 0xe890\n"
        ".hword 0x0002, 0xe150, 0x1008, 0x11a0\n"
        ".hword 0x000a, 0x0a00, 0x0000, 0xe351\n"
        ".hword 0x3000, 0x1590, 0x0004, 0xe280\n"
        ".hword 0x3000, 0x1581, 0x0002, 0xe150\n"
        ".hword 0x1004, 0xe281, 0xfff8, 0x1aff\n"
        ".hword 0x0230, 0xe594, 0x122c, 0xe594\n"
        ".hword 0x0001, 0xe040, 0x9140, 0xe1a0\n"
        ".hword 0x122c, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x0003, 0x0a00, 0x0228, 0xe594\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0109, 0xe088\n"
        ".hword 0x0230, 0xe584, 0x822c, 0xe584\n"
        ".hword 0x0234, 0xe594, 0x1103, 0xe200\n"
        ".hword 0x0006, 0xe181, 0x0234, 0xe584\n"
        ".hword 0xff87, 0xeaff, 0x0248, 0xe594\n"
        ".hword 0x0103, 0xe3c0, 0x0006, 0xe150\n"
        ".hword 0x0008, 0xaa00, 0x023c, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x0248, 0xe594, 0x0103, 0xe200\n"
        ".hword 0x0101, 0xe350, 0x0015, 0x0a00\n"
        ".hword 0x0248, 0xe594, 0x6103, 0xe3c0\n"
        ".hword 0x0240, 0xe594, 0x0106, 0xe080\n"
        ".hword 0x0244, 0xe584, 0x2240, 0xe594\n"
        ".hword 0x1000, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0x1002, 0xe041, 0x0141, 0xe150\n"
        ".hword 0x0007, 0xaa00, 0x1240, 0xe594\n"
        ".hword 0xa100, 0xe781, 0x1244, 0xe594\n"
        ".hword 0x2240, 0xe594, 0x0001, 0xe280\n"
        ".hword 0x1002, 0xe041, 0x0141, 0xe150\n"
        ".hword 0xfff7, 0xbaff, 0x0005, 0xe1a0\n"
        ".hword 0xd010, 0xe28d, 0x87f0, 0xe8bd\n"
        ".hword 0x023c, 0xe594, 0x1106, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0x3008, 0xe592\n"
        ".hword 0x2020, 0xe3a0, 0xff33, 0xe12f\n"
        ".hword 0x7000, 0xe1a0, 0x0d09, 0xe284\n"
        ".hword 0x8000, 0xe3a0, 0x0005, 0xe890\n"
        ".hword 0x0002, 0xe150, 0x1007, 0x11a0\n"
        ".hword 0x000a, 0x0a00, 0x0000, 0xe351\n"
        ".hword 0xc000, 0x1590, 0x0004, 0xe280\n"
        ".hword 0xc000, 0x1581, 0x0002, 0xe150\n"
        ".hword 0x1004, 0xe281, 0xfff8, 0x1aff\n"
        ".hword 0x0244, 0xe594, 0x1240, 0xe594\n"
        ".hword 0x0001, 0xe040, 0x8140, 0xe1a0\n"
        ".hword 0x1240, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x0003, 0x0a00, 0x023c, 0xe594\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0108, 0xe087\n"
        ".hword 0x0244, 0xe584, 0x7240, 0xe584\n"
        ".hword 0x0248, 0xe594, 0x1103, 0xe200\n"
        ".hword 0x0006, 0xe181, 0x0248, 0xe584\n"
        ".hword 0xffc4, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x002a5ca4, 1124)
extern "C" __attribute__((naked)) void engine_func_002a5ca4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0xd04c, 0xe24d, 0x8001, 0xe1a0\n"
        ".hword 0x7003, 0xe1a0, 0x0000, 0xe591\n"
        ".hword 0xa070, 0xe59d, 0x0aba, 0xeddf\n"
        ".hword 0x0ab8, 0xed9f, 0x0054, 0xe584\n"
        ".hword 0x0a10, 0xedc4, 0x0a11, 0xed84\n"
        ".hword 0x1014, 0xe590, 0x9002, 0xe1a0\n"
        ".hword 0x5000, 0xe3a0, 0x1048, 0xe584\n"
        ".hword 0x0a0f, 0xed84, 0x0a0e, 0xed84\n"
        ".hword 0x0010, 0xe5d0, 0x0000, 0xe350\n"
        ".hword 0x12b8, 0x059f, 0x0002, 0x0a00\n"
        ".hword 0x0001, 0xe350, 0x12b0, 0x059f\n"
        ".hword 0x0000, 0x1a00, 0x104c, 0xe584\n"
        ".hword 0x0001, 0xe3a0, 0x0058, 0xe5c4\n"
        ".hword 0x0004, 0xe594, 0x1109, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0x3008, 0xe592\n"
        ".hword 0x2004, 0xe3a0, 0xff33, 0xe12f\n"
        ".hword 0x1000, 0xe1b0, 0x5102, 0x0385\n"
        ".hword 0x0102, 0xe215, 0xb107, 0xe1a0\n"
        ".hword 0x0057, 0x4a00, 0x3004, 0xe594\n"
        ".hword 0x101c, 0xe58d, 0x1020, 0xe58d\n"
        ".hword 0x1024, 0xe59d, 0x0010, 0xe284\n"
        ".hword 0x2018, 0xe28d, 0x1103, 0xe201\n"
        ".hword 0x1009, 0xe181, 0x1103, 0xe3c1\n"
        ".hword 0x0002, 0xe150, 0x3018, 0xe58d\n"
        ".hword 0x1024, 0xe58d, 0x000c, 0x0a00\n"
        ".hword 0x1004, 0xe590, 0x0a07, 0xeddd\n"
        ".hword 0x1a08, 0xed9d, 0x1a09, 0xeddd\n"
        ".hword 0x101c, 0xe58d, 0x1008, 0xe590\n"
        ".hword 0x3a10, 0xee00, 0x1020, 0xe58d\n"
        ".hword 0x100c, 0xe590, 0x1024, 0xe58d\n"
        ".hword 0x1000, 0xe590, 0x1018, 0xe58d\n"
        ".hword 0x0a04, 0xec80, 0x001c, 0xe59d\n"
        ".hword 0x0020, 0xe58d, 0x0018, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x001c, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x0004, 0x0a00\n"
        ".hword 0x0018, 0xe59d, 0x101c, 0xe59d\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0004, 0xe594\n"
        ".hword 0x2004, 0xe3a0, 0x1000, 0xe590\n"
        ".hword 0x3008, 0xe591, 0x100b, 0xe1a0\n"
        ".hword 0xff33, 0xe12f, 0x1000, 0xe1b0\n"
        ".hword 0x5102, 0x0385, 0x0102, 0xe215\n"
        ".hword 0x0027, 0x4a00, 0xc004, 0xe594\n"
        ".hword 0x103c, 0xe58d, 0x1040, 0xe58d\n"
        ".hword 0x1044, 0xe59d, 0x0020, 0xe284\n"
        ".hword 0x2038, 0xe28d, 0x1103, 0xe201\n"
        ".hword 0x1007, 0xe181, 0x1103, 0xe3c1\n"
        ".hword 0x0002, 0xe150, 0xc038, 0xe58d\n"
        ".hword 0x1044, 0xe58d, 0x000e, 0x0a00\n"
        ".hword 0x203c, 0xe28d, 0x2a01, 0xed90\n"
        ".hword 0x1a90, 0xee00, 0x1a02, 0xec92\n"
        ".hword 0xca10, 0xee00, 0x2a0f, 0xed8d\n"
        ".hword 0x2a02, 0xed90, 0x2a10, 0xed8d\n"
        ".hword 0x2a03, 0xed90, 0x2a11, 0xed8d\n"
        ".hword 0x2a00, 0xed90, 0x2a0e, 0xed8d\n"
        ".hword 0x0a03, 0xedc0, 0x0a01, 0xeca0\n"
        ".hword 0x1a02, 0xec80, 0x003c, 0xe59d\n"
        ".hword 0x0040, 0xe58d, 0x0038, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x003c, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x0004, 0x0a00\n"
        ".hword 0x0038, 0xe59d, 0x103c, 0xe59d\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0102, 0xe215\n"
        ".hword 0x6005, 0xe1a0, 0x006b, 0x4a00\n"
        ".hword 0x0004, 0xe594, 0x2004, 0xe3a0\n"
        ".hword 0x1000, 0xe590, 0x3008, 0xe591\n"
        ".hword 0x100b, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x1000, 0xe1b0, 0x0031, 0x0a00\n"
        ".hword 0x3004, 0xe594, 0x100c, 0xe58d\n"
        ".hword 0x1010, 0xe58d, 0x1014, 0xe59d\n"
        ".hword 0x0064, 0xe284, 0x2008, 0xe28d\n"
        ".hword 0x1103, 0xe201, 0x1007, 0xe181\n"
        ".hword 0x1103, 0xe3c1, 0x0002, 0xe150\n"
        ".hword 0x3008, 0xe58d, 0x1014, 0xe58d\n"
        ".hword 0x000d, 0x0a00, 0x700c, 0xe28d\n"
        ".hword 0x5004, 0xe590, 0x1004, 0xe897\n"
        ".hword 0x500c, 0xe58d, 0x5008, 0xe590\n"
        ".hword 0x5010, 0xe58d, 0x500c, 0xe590\n"
        ".hword 0x5014, 0xe58d, 0x5000, 0xe590\n"
        ".hword 0x5008, 0xe58d, 0x3000, 0xe580\n"
        ".hword 0x100c, 0xe580, 0x0004, 0xe280\n"
        ".hword 0x1004, 0xe880, 0x000c, 0xe59d\n"
        ".hword 0x0010, 0xe58d, 0x0008, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x000c, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x0004, 0x0a00\n"
        ".hword 0x0008, 0xe59d, 0x100c, 0xe59d\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0000, 0xe598\n"
        ".hword 0x5018, 0xe590, 0x06d8, 0xe1c4\n"
        ".hword 0x1000, 0xe041, 0x0141, 0xe155\n"
        ".hword 0x000e, 0xaa00, 0x0000, 0xe355\n"
        ".hword 0x5000, 0xb3a0, 0x0105, 0xe080\n"
        ".hword 0x006c, 0xe584, 0x0019, 0xea00\n"
        ".hword 0x0102, 0xe385, 0x2102, 0xe210\n"
        ".hword 0x6000, 0xe1a0, 0xffc9, 0x5aff\n"
        ".hword 0xd04c, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x3f80\n"
        ".hword 0x555c, 0x0015, 0x1404, 0x0015\n"
        ".hword 0x0070, 0xe594, 0x0103, 0xe3c0\n"
        ".hword 0x0005, 0xe150, 0x0008, 0xaa00\n"
        ".hword 0x0064, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x0070, 0xe594\n"
        ".hword 0x0103, 0xe200, 0x0101, 0xe350\n"
        ".hword 0x001f, 0x0a00, 0x0070, 0xe594\n"
        ".hword 0x5103, 0xe3c0, 0x0068, 0xe594\n"
        ".hword 0x0105, 0xe080, 0x006c, 0xe584\n"
        ".hword 0x0000, 0xe35a, 0x0015, 0x0a00\n"
        ".hword 0x0000, 0xe598, 0x0018, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0011, 0x0a00\n"
        ".hword 0x0021, 0xe894, 0x102c, 0xe590\n"
        ".hword 0x0004, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x2000, 0xe595, 0x1000, 0xe1a0\n"
        ".hword 0x0005, 0xe1a0, 0x3008, 0xe592\n"
        ".hword 0x2004, 0xe3a0, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x6102, 0x0386\n"
        ".hword 0x005c, 0xe584, 0x1102, 0xe216\n"
        ".hword 0x0006, 0xe1a0, 0xffd3, 0x4aff\n"
        ".hword 0x0004, 0xe1a0, 0xb6e2, 0xebfa\n"
        ".hword 0xd04c, 0xe28d, 0x0006, 0xe1a0\n"
        ".hword 0x8ff0, 0xe8bd, 0x3064, 0xe594\n"
        ".hword 0x1105, 0xe1a0, 0x2020, 0xe3a0\n"
        ".hword 0x0000, 0xe593, 0xc008, 0xe590\n"
        ".hword 0x0003, 0xe1a0, 0xff3c, 0xe12f\n"
        ".hword 0x7000, 0xe1a0, 0x0068, 0xe284\n"
        ".hword 0x9000, 0xe3a0, 0x0005, 0xe890\n"
        ".hword 0x0002, 0xe150, 0x1007, 0x11a0\n"
        ".hword 0x000a, 0x0a00, 0x0000, 0xe351\n"
        ".hword 0x3000, 0x1590, 0x0004, 0xe280\n"
        ".hword 0x3000, 0x1581, 0x0002, 0xe150\n"
        ".hword 0x1004, 0xe281, 0xfff8, 0x1aff\n"
        ".hword 0x006c, 0xe594, 0x1068, 0xe594\n"
        ".hword 0x0001, 0xe040, 0x9140, 0xe1a0\n"
        ".hword 0x1068, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x0003, 0x0a00, 0x0064, 0xe594\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0109, 0xe087\n"
        ".hword 0x006c, 0xe584, 0x7068, 0xe584\n"
        ".hword 0x0070, 0xe594, 0x1103, 0xe200\n"
        ".hword 0x0005, 0xe181, 0x0070, 0xe584\n"
        ".hword 0xffb9, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x003998e4, 1128)
extern "C" u32 __h18_lift_003998e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003998e4");
extern "C" u32 __h18_lift_003998e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xcu);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    r7 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_002327ec(r0, r1, r2, r3);
    s[16] = _cfg_rd32(r0);
    s[18] = _cfg_rd32((r0 + 0x4u));
    s[17] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002327c4(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r9 = r0;
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x73u, N, Z, C, V);
    if (Z) { goto L_00399950; }
    (void)_cfg_sub_f(r0, 0x77u, N, Z, C, V);
    if (Z) { goto L_00399960; }
    goto L_0039996c;
L_00399950:;
    s[0] = 0x447a0000u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[16] = _cfg_u32((-_cfg_f32(s[0])));
    goto L_0039996c;
L_00399960:;
    s[0] = 0x44834000u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[16] = _cfg_u32((-_cfg_f32(s[0])));
L_0039996c:;
    r2 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_003999f4; }
    r11 = 0x44cdc8u;
    (void)_cfg_sub_f(r0, 0xb6u, N, Z, C, V);
    if (Z) { goto L_003999ac; }
    (void)_cfg_sub_f(r0, 0xb7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xb8u, N, Z, C, V); }
    if (Z) { goto L_003999ac; }
    r0 = r5;
    r0 = __h18_call_002891e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003999d8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003999f4; }
L_003999ac:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002326e8(r0, r1, r2, r3);
    r0 = 0xbu;
    _cfg_wr32((r11 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r10 = 0x1u;
    r5 = (r4) + (0x12000u);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00399a00; }
    goto L_00399b18;
L_003999d8:;
    r0 = 0xf1u;
    _cfg_wr32((r11 + 0x10u), r0);
    r0 = r4;
    r0 = __h18_call_00231f80(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r11 + 0x10u), r0);
L_003999f4:;
    sp = (sp) + (0xcu);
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
    return r0;
L_00399a00:;
    r6 = (r4) + (0x5a00u);
    r8 = (r4) + (0x5a00u);
    r0 = _cfg_rd8((r6 + 0x8du));
    r8 = (r8) + (0x8du);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00399a68; }
    r0 = (r5) + (0x1d8u);
    s[5] = s[17];
    s[4] = s[18];
    s[3] = s[16];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr8(r8, r10); }
    if (!Z && (N == V)) { goto L_00399a68; }
    r0 = _cfg_rd8((r6 + 0x8du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x8cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00399a68; }
    r0 = _cfg_rd8((r6 + 0x8eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x8fu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00399b18; }
L_00399a68:;
    r2 = (r4) + ((r9 << 3u));
    s[0] = 0x3cc49ba6u;
    r3 = _cfg_rd32((r2 + 0xb88u));
    r9 = (r4) + (0x5a00u);
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    r9 = (r9) + (0x8fu);
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[1];
    r1 = s[0];
    r0 = (r0) + (r3);
    _cfg_wr32((r4 + 0xb80u), r0);
    r0 = _cfg_rd32((r2 + 0xb8cu));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0xb84u), r0);
    r0 = _cfg_rd8((r6 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399acc; }
    r0 = r4;
    r0 = __h18_call_0039f00c(r0, r1, r2, r3);
    r0 = 0x5a8eu;
    _cfg_wr8(r8, r10);
    _cfg_wr8((r0 + r4), r10);
    goto L_00399ad8;
L_00399acc:;
    r0 = _cfg_rd8((r6 + 0x8eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399ae4; }
L_00399ad8:;
    r0 = r4;
    r0 = __h18_call_0039ebe8(r0, r1, r2, r3);
    _cfg_wr8(r9, r10);
L_00399ae4:;
    r0 = _cfg_rd8((r6 + 0x8du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399b04; }
    r0 = r4;
    r0 = __h18_call_0039e788(r0, r1, r2, r3);
    r7 = 0x1u;
    _cfg_wr8(r9, r10);
    goto L_00399b10;
L_00399b04:;
    r0 = _cfg_rd8((r6 + 0x8fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00399b18; }
L_00399b10:;
    r0 = r4;
    r0 = __h18_call_0039cff8(r0, r1, r2, r3);
L_00399b18:;
    r0 = r4;
    r0 = __h18_call_0039d2ec(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0039b1b0(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    /* nop */
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    /* nop */
    if (!Z) { return __h18_call_00399cf4(r0, r1, r2, r3); }
    r0 = _cfg_rd8s((r4 + 0x60u));
    r1 = _cfg_rd32((r5 + 0x1ccu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { return __h18_call_00399cf4(r0, r1, r2, r3); }
    r0 = _cfg_rd32(sp);
    r6 = 0xbu;
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    { u32 _b = r0;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { r7 = 0x1u; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { return __h18_call_00399c58(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { return __h18_call_00399c58(r0, r1, r2, r3); }
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[19])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[20])));
    r2 = 0x49f91cu;
    r0 = s[0];
    r1 = s[1];
    r0 = (r0) + (0xa0u);
    r1 = (r1) + (0x78u);
    s[0] = r0;
    s[1] = r1;
    _cfg_wr32((r5 + 0x1c4u), r0);
    _cfg_wr32((r5 + 0x1c8u), r1);
    _cfg_wr32((r5 + 0x1d8u), s[16]);
    _cfg_wr32((r5 + 0x1dcu), s[18]);
    _cfg_wr32((r5 + 0x1e0u), s[17]);
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, 0x73u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x77u, N, Z, C, V); }
    r0 = _cfg_rd32(sp);
    if (Z) { goto L_00399c18; }
    r0 = __h18_call_00231f44(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x1d0u), s[0]);
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00231ec0(r0, r1, r2, r3);
L_00399c10:;
    _cfg_wr32((r5 + 0x1d4u), s[0]);
    return __h18_call_00399c6c(r0, r1, r2, r3);
L_00399c18:;
    /* nop */
    r0 = __h18_call_00231f44(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x1d0u), s[0]);
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00231ec0(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    /* nop */
    goto L_00399c10;
    return r0;
};

// DECOMP_FUNC(0x003fccc4, 1128)
extern "C" u32 __h18_lift_003fccc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fccc4");
extern "C" u32 __h18_lift_003fccc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0x4u);
    r4 = r0;
    r0 = (r1) - (r4);
    r8 = 0x10u;
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 4u), N, Z, C, V);
    r5 = r2;
    if (N == V) { goto L_003fd070; }
L_003fcce4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fcd2c; }
    r2 = (r1) - (r4);
    r3 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 4u)) >= 32u ? 31u : (_cfg_asr32(r2, 4u)));
    r0 = r1;
    r2 = (r2) + ((r2 >> 31u));
    r7 = r4;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    r2 = (r4) + ((r2 << 4u));
    r12 = _cfg_rd32((r2 + 0x4u));
    r2 = _cfg_rd32((r1 - 0xcu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C || Z) { goto L_003fd088; }
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (!C || Z) { goto L_003fd078; }
L_003fcd24:;
    r2 = r12;
    goto L_003fd098;
L_003fcd2c:;
    r9 = (r1) - (r4);
    r5 = 0x2u;
    (void)_cfg_sub_f(r5, _cfg_asr32(r9, 4u), N, Z, C, V);
    lr = r4;
    r6 = r1;
    if (!Z && (N == V)) { goto L_003fce40; }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r9, 4u)) >= 32u ? 31u : (_cfg_asr32(r9, 4u)));
    r0 = (r2) - (0x2u);
    r0 = (r0) + ((r0 >> 31u));
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
L_003fcd54:;
    r0 = r7;
    r1 = (r4) + ((r7 << 4u));
    s[0] = _cfg_rd32(r1);
    r8 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    r1 = (r1) + (0x4u);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = (r5) + ((r0 << 1u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { goto L_003fcdac; }
L_003fcd78:;
    r3 = (r4) + ((r1 << 4u));
    r12 = _cfg_rd32((r3 + 0x4u));
    r3 = _cfg_rd32((r3 - 0xcu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { r1 = (r1) - (0x1u); }
    r3 = (r4) + ((r1 << 4u));
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r3 = (r4) + ((r0 << 4u));
    r0 = r1;
    r1 = (r5) + ((r0 << 1u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_003fcd78; }
L_003fcdac:;
    /* nop */
    if (!Z) { goto L_003fcdcc; }
    r12 = (r4) + ((r1 << 4u));
    r12 = (r12) - (0x10u);
    r3 = (r4) + ((r0 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
L_003fcdcc:;
    r1 = r4;
    r12 = r7;
L_003fcdd4:;
    r3 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r3 = (r3) + ((r3 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u)));
    if (Z || (N != V)) { goto L_003fce20; }
    r10 = (r1) + ((r3 << 4u));
    r11 = _cfg_rd32((r10 + 0x4u));
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (C) { goto L_003fce20; }
    s[3] = _cfg_rd32(r10);
    r10 = (r10) + (0x8u);
    r0 = (r1) + ((r0 << 4u));
    { u32 _b = r10;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), r11);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r0 = r3;
    goto L_003fcdd4;
L_003fce20:;
    r0 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), r8);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    if (!Z) { r7 = (r12) - (0x1u); }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (!Z) { goto L_003fcd54; }
L_003fce40:;
    r2 = r6;
    (void)_cfg_sub_f(r6, r2, N, Z, C, V);
    if (C) { goto L_003fcf5c; }
L_003fce4c:;
    r7 = _cfg_rd32((r2 + 0x4u));
    r0 = _cfg_rd32((lr + 0x4u));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (C) { goto L_003fcf50; }
    r4 = (r2) + (0x8u);
    r1 = (lr) + (0x8u);
    r3 = _cfg_rd32(lr);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_rd32(r2);
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r4 = (r2) + (0x4u);
    _cfg_wr32(r2, r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = 0x0u;
    r3 = _cfg_asr32(r3, (_cfg_asr32(r9, 4u)) >= 32u ? 31u : (_cfg_asr32(r9, 4u)));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r8 = r0;
    r1 = 0x2u;
    if (Z || (N != V)) { goto L_003fcecc; }
L_003fce98:;
    r12 = (lr) + ((r1 << 4u));
    r4 = _cfg_rd32((r12 + 0x4u));
    r12 = _cfg_rd32((r12 - 0xcu));
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!C) { r1 = (r1) - (0x1u); }
    r12 = (lr) + ((r1 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r12 = (lr) + ((r0 << 4u));
    r0 = r1;
    r1 = (r5) + ((r0 << 1u));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (N != V) { goto L_003fce98; }
L_003fcecc:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_003fceec; }
    r12 = (lr) + ((r1 << 4u));
    r12 = (r12) - (0x10u);
    r3 = (lr) + ((r0 << 4u));
    { u32 _b = r12;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
L_003fceec:;
    r1 = lr;
L_003fcef0:;
    r3 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    r3 = (r3) + ((r3 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u)));
    if (Z || (N != V)) { goto L_003fcf3c; }
    r12 = (r1) + ((r3 << 4u));
    r4 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (C) { goto L_003fcf3c; }
    s[3] = _cfg_rd32(r12);
    r12 = (r12) + (0x8u);
    r0 = (r1) + ((r0 << 4u));
    { u32 _b = r12;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), r4);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r0 = r3;
    goto L_003fcef0;
L_003fcf3c:;
    r0 = (lr) + ((r0 << 4u));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), r7);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
L_003fcf50:;
    r2 = (r2) + (0x10u);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C) { goto L_003fce4c; }
L_003fcf5c:;
    r7 = 0x1u;
    (void)_cfg_sub_f(r7, _cfg_asr32(r9, 4u), N, Z, C, V);
    if (N == V) { goto L_003fd070; }
L_003fcf68:;
    (void)_cfg_sub_f(lr, r6, N, Z, C, V);
    r1 = lr;
    if (Z) { goto L_003fd060; }
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    r9 = (r6) - (0x8u);
    r0 = (r6) - (0x10u);
    r12 = _cfg_rd32((r6 - 0xcu));
    s[2] = _cfg_rd32((r6 - 0x10u));
    { u32 _b = r9;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r8);
    }
    r0 = (r0) - (r1);
    r2 = 0x0u;
    r8 = _cfg_asr32(r8, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    r4 = r2;
    r0 = 0x2u;
    if (Z || (N != V)) { goto L_003fcfe0; }
L_003fcfac:;
    r3 = (r1) + ((r0 << 4u));
    r9 = _cfg_rd32((r3 + 0x4u));
    r3 = _cfg_rd32((r3 - 0xcu));
    (void)_cfg_sub_f(r9, r3, N, Z, C, V);
    if (!C) { r0 = (r0) - (0x1u); }
    r3 = (r1) + ((r0 << 4u));
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r3 = (r1) + ((r2 << 4u));
    r2 = r0;
    r0 = (r5) + ((r2 << 1u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N != V) { goto L_003fcfac; }
L_003fcfe0:;
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z) { goto L_003fd000; }
    r3 = (r1) + ((r0 << 4u));
    r3 = (r3) - (0x10u);
    r8 = (r1) + ((r2 << 4u));
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    }
    r2 = (r0) - (0x1u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
L_003fd000:;
    r0 = (r2) - (0x1u);
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_003fd04c; }
    r3 = (r1) + ((r0 << 4u));
    r8 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r8, r12, N, Z, C, V);
    if (C) { goto L_003fd04c; }
    r9 = _cfg_rd32(r3);
    r10 = _cfg_rd32((r3 + 0x8u));
    r3 = _cfg_rd32((r3 + 0xcu));
    r2 = (r1) + ((r2 << 4u));
    _cfg_wr32(r2, r9);
    _cfg_wr32((r2 + 0xcu), r3);
    r2 = (r2) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r10);
    }
    r2 = r0;
    goto L_003fd000;
L_003fd04c:;
    r0 = (lr) + ((r2 << 4u));
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), r12);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_003fd060:;
    r6 = (r6) - (0x10u);
    r0 = (r6) - (lr);
    (void)_cfg_sub_f(r7, _cfg_asr32(r0, 4u), N, Z, C, V);
    if (N != V) { goto L_003fcf68; }
L_003fd070:;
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
L_003fd078:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C) { goto L_003fd098; }
L_003fd080:;
    r2 = r3;
    goto L_003fd098;
L_003fd088:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C) { goto L_003fd080; }
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (C) { goto L_003fcd24; }
L_003fd098:;
    r3 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C) { goto L_003fd0b4; }
L_003fd0a4:;
    r7 = (r7) + (0x10u);
    r3 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C) { goto L_003fd0a4; }
L_003fd0b4:;
    r0 = (r0) - (0x10u);
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C) { goto L_003fd0b4; }
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C) { goto L_003fd0f8; }
    r2 = r5;
    r0 = r7;
    r0 = __h18_lift_003fccc4(r0, r1, r2, r3);
    r0 = (r5) + ((r5 >> 31u));
    r1 = r7;
    r5 = _cfg_asr32(r5, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r0 = (r7) - (r4);
    (void)_cfg_sub_f(r8, _cfg_asr32(r0, 4u), N, Z, C, V);
    if (N != V) { goto L_003fcce4; }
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
L_003fd0f8:;
    r6 = (r7) + (0x4u);
    s[4] = r3;
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r6 = (r0) + (0x4u);
    s[3] = _cfg_rd32(r0);
    s[5] = _cfg_rd32((r0 + 0x8u));
    s[6] = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd32(r7);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    _cfg_wr32(_b + 12u, s[6]);
    }
    r7 = (r7) + (0x10u);
    _cfg_wr32(r0, r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    goto L_003fd098;
    return r0;
};

// DECOMP_FUNC(0x00123c24, 1144)
extern "C" u32 __h18_lift_00123c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00123c24");
extern "C" u32 __h18_lift_00123c24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x4cu);
    r5 = r0;
    r0 = (r1) - (r5);
    r10 = 0x10u;
    (void)_cfg_sub_f(r10, _cfg_asr32(r0, 2u), N, Z, C, V);
    r9 = r1;
    r7 = r2;
    if (N == V) { goto L_00123fac; }
L_00123c48:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123ca8; }
    r0 = (r9) - (r5);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    r4 = r9;
    r0 = (r0) + ((r0 >> 31u));
    r6 = r5;
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r8 = (r5) + ((r0 << 2u));
    r0 = (sp) + (0x44u);
    r2 = _cfg_rd32(r8);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r9 - 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123fe0; }
    r1 = _cfg_rd32(r8);
    r0 = (sp) + (0x44u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123fb4; }
L_00123ca0:;
    r8 = _cfg_rd32(r8);
    goto L_00124018;
L_00123ca8:;
    r0 = (r9) - (r5);
    r1 = 0x2u;
    _cfg_wr32((sp + 0x48u), r9);
    (void)_cfg_sub_f(r1, _cfg_asr32(r0, 2u), N, Z, C, V);
    r10 = r5;
    _cfg_wr32((sp + 0x30u), r9);
    _cfg_wr32((sp + 0x20u), r0);
    if (!Z && (N == V)) { goto L_00123da8; }
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = (r0) - (0x2u);
    r9 = r10;
    r0 = (r0) + ((r0 >> 31u));
    r11 = _cfg_asr32(r11, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
L_00123ce0:;
    r6 = r11;
    r7 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r8 = 0x2u;
    r4 = (r8) + ((r11 << 1u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    r5 = r9;
    _cfg_wr32((sp + 0x3cu), r0);
    if (N == V) { goto L_00123d38; }
L_00123d04:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = _cfg_rd32((r0 - 0x4u));
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) - (0x1u); }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    r4 = (r8) + ((r6 << 1u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00123d04; }
L_00123d38:;
    /* nop */
    if (!Z) { goto L_00123d50; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 - 0x4u));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = (r4) - (0x1u);
L_00123d50:;
    r7 = _cfg_rd32((sp + 0x3cu));
    r8 = r11;
L_00123d58:;
    r0 = (r6) - (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r4 = _cfg_asr32(r4, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_00123d98; }
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = r7;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123d98; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    goto L_00123d58;
L_00123d98:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r11) - (0x1u); }
    _cfg_wr32((r5 + (r6 << 2u)), r7);
    if (!Z) { goto L_00123ce0; }
L_00123da8:;
    r0 = _cfg_rd32((sp + 0x30u));
    r9 = _cfg_rd32((sp + 0x48u));
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!C) { r11 = 0x2u; }
    if (C) { goto L_00123eac; }
L_00123dbc:;
    r2 = _cfg_rd32(r10);
    r1 = _cfg_rd32(r9);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123e9c; }
    r1 = _cfg_rd32(r10);
    r0 = _cfg_rd32(r9);
    r6 = 0x0u;
    _cfg_wr32(r9, r1);
    r1 = _cfg_rd32((sp + 0x20u));
    r5 = r10;
    r8 = r6;
    r4 = 0x2u;
    r7 = _cfg_asr32(r7, (_cfg_asr32(r1, 2u)) >= 32u ? 31u : (_cfg_asr32(r1, 2u)));
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    _cfg_wr32((sp + 0x2cu), r0);
    if (Z || (N != V)) { goto L_00123e3c; }
L_00123e08:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = _cfg_rd32((r0 - 0x4u));
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) - (0x1u); }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    r4 = (r11) + ((r6 << 1u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00123e08; }
L_00123e3c:;
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00123e54; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 - 0x4u));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = (r4) - (0x1u);
L_00123e54:;
    r7 = _cfg_rd32((sp + 0x2cu));
L_00123e58:;
    r0 = (r6) - (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r4 = _cfg_asr32(r4, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_00123e98; }
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = r7;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123e98; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    goto L_00123e58;
L_00123e98:;
    _cfg_wr32((r5 + (r6 << 2u)), r7);
L_00123e9c:;
    r0 = _cfg_rd32((sp + 0x30u));
    r9 = (r9) + (0x4u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!C) { goto L_00123dbc; }
L_00123eac:;
    r1 = _cfg_rd32((sp + 0x20u));
    r11 = r10;
    r10 = _cfg_rd32((sp + 0x48u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N != V) { r9 = 0x2u; }
    if (N == V) { goto L_00123fac; }
L_00123ec8:;
    (void)_cfg_sub_f(r11, r10, N, Z, C, V);
    r5 = r11;
    if (Z) { goto L_00123f98; }
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r10 - 0x4u));
    r0 = (r10) - (0x4u);
    _cfg_wr32((r10 - 0x4u), r2);
    r2 = (r0) - (r5);
    r6 = 0x0u;
    r7 = _cfg_asr32(r7, (_cfg_asr32(r2, 2u)) >= 32u ? 31u : (_cfg_asr32(r2, 2u)));
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    r8 = r6;
    r4 = 0x2u;
    _cfg_wr32((sp + 0x24u), r1);
    if (Z || (N != V)) { goto L_00123f38; }
L_00123f04:;
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = _cfg_rd32((r0 - 0x4u));
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r4) - (0x1u); }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    r4 = (r9) + ((r6 << 1u));
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00123f04; }
L_00123f38:;
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00123f50; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 - 0x4u));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = (r4) - (0x1u);
L_00123f50:;
    r7 = _cfg_rd32((sp + 0x24u));
L_00123f54:;
    r0 = (r6) - (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r4 = _cfg_asr32(r4, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_00123f94; }
    r1 = _cfg_rd32((r5 + (r4 << 2u)));
    r2 = r7;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123f94; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    _cfg_wr32((r5 + (r6 << 2u)), r0);
    r6 = r4;
    goto L_00123f54;
L_00123f94:;
    _cfg_wr32((r5 + (r6 << 2u)), r7);
L_00123f98:;
    r10 = (r10) - (0x4u);
    r1 = (r10) - (r11);
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N != V) { goto L_00123ec8; }
L_00123fac:;
    sp = (sp) + (0x5cu);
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
L_00123fb4:;
    r2 = _cfg_rd32((r9 - 0x4u));
    r1 = _cfg_rd32(r5);
    r0 = (sp) + (0x44u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00123fd8; }
L_00123fd0:;
    r8 = _cfg_rd32((r9 - 0x4u));
    goto L_00124018;
L_00123fd8:;
    r8 = _cfg_rd32(r5);
    goto L_00124018;
L_00123fe0:;
    r1 = _cfg_rd32(r5);
    r0 = (sp) + (0x44u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00123fd8; }
    r2 = _cfg_rd32((r9 - 0x4u));
    r1 = _cfg_rd32(r8);
    r0 = (sp) + (0x44u);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00123fd0; }
    goto L_00123ca0;
L_00124018:;
    r1 = _cfg_rd32(r6);
    r2 = r8;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x4u); }
    if (!Z) { goto L_00124018; }
L_00124034:;
    r2 = _cfg_rd32((r4 - 0x4u));
    r4 = (r4 - 0x4u);
    r1 = r8;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002b3b6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00124034; }
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!C) { goto L_00124088; }
    r0 = (r7) + ((r7 >> 31u));
    r1 = r9;
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r2 = r7;
    r0 = r6;
    r0 = __h18_lift_00123c24(r0, r1, r2, r3);
    r0 = (r6) - (r5);
    r9 = r6;
    (void)_cfg_sub_f(r10, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_00123c48; }
    sp = (sp) + (0x5cu);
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
L_00124088:;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32(r6);
    _cfg_wr32(r6, r1);
    r6 = (r6 + 0x4u);
    _cfg_wr32(r4, r0);
    goto L_00124018;
    return r0;
};

// DECOMP_FUNC(0x001d2f1c, 1168)
extern "C" u32 __h18_lift_001d2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d2f1c");
extern "C" u32 __h18_lift_001d2f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x49f91cu;
    r6 = 0x447600u;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r4 + 0x364u));
    r5 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d2fa4; }
    r0 = _cfg_rd8((r4 + 0x22u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_001d2fb0; }
L_001d2f54:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r5) + ((r1 << 7u));
    { u32 _a = (r1 + 0x34u); u32 _wb = (r1 + 0x34u); r2 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2f98; }
    r2 = _cfg_rd8((r1 + 0x17cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2f98; }
    r1 = _cfg_rd32((r1 + 0x178u));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_001d2f98; }
    r2 = (r2) | (0x2u);
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r9);
L_001d2f98:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d2f54; }
L_001d2fa4:;
    sp = (sp) + (0x10u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_001d2fb0:;
    r8 = 0x4474f4u;
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001d2fd8; }
    r0 = 0x447e58u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xe3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3038; }
L_001d2fd8:;
    r0 = 0x0u;
L_001d2fdc:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r5) + ((r1 << 7u));
    { u32 _a = (r1 + 0x34u); u32 _wb = (r1 + 0x34u); r2 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3020; }
    r2 = _cfg_rd8((r1 + 0x17cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3020; }
    r1 = _cfg_rd32((r1 + 0x178u));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_001d3020; }
    r2 = (r2) | (0x2u);
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r9);
L_001d3020:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d2fdc; }
    sp = (sp) + (0x10u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_001d3038:;
    r0 = 0x49f91cu;
    s[22] = 0x0u;
    r0 = _cfg_rd8((r0 + 0x348u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r4 + 0x20u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001d30d0; }
    r0 = __h18_call_0031d624(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r7 = (r5) + (0x14u);
    s[16] = 0x3c8efa35u;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x28u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r0 + 0x7cu));
    _cfg_wr32((r5 + 0x20u), r1);
    s[0] = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r5 + 0x24u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x28u), s[0]);
    _cfg_wr32((r5 + 0x2cu), s[22]);
    s[0] = _cfg_rd32((r5 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x30u), s[0]);
    r0 = _cfg_rd32((r4 + 0x1c0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x1c0u), r0); }
    r0 = __h18_call_00208ce8(r0, r1, r2, r3);
L_001d30d0:;
    r0 = _cfg_rd32(r8);
    s[23] = 0x3f800000u;
    r7 = _cfg_rd32(r6);
    r1 = (r0) + (0x4cu);
    s[2] = _cfg_rd32((r0 + 0x58u));
    s[0] = _cfg_rd32((r0 + 0x60u));
    s[3] = _cfg_rd32((r0 + 0x54u));
    s[1] = _cfg_rd32((r0 + 0x5cu));
    r0 = (r0) + (0x4cu);
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[16] = 0x42200000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[23]) / _cfg_f32(s[4]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    s[24] = s[0];
    r0 = _cfg_rd32(r4);
    s[0] = 0x42700000u;
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (Z) { goto L_001d3160; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { goto L_001d3170; }
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_001d3180; }
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (Z) { goto L_001d3190; }
    goto L_001d31a0;
L_001d3160:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001d31a0; }
    goto L_001d319c;
L_001d3170:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d31a0; }
    goto L_001d319c;
L_001d3180:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d31a0; }
    goto L_001d319c;
L_001d3190:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d31a0; }
L_001d319c:;
    s[16] = s[0];
L_001d31a0:;
    r6 = 0x0u;
    r10 = 0x1u;
    s[20] = _cfg_u32((-_cfg_f32(s[16])));
L_001d31ac:;
    r0 = (r6) + ((r6 << 1u));
    r4 = (r7) + ((r0 << 7u));
    { u32 _a = (r4 + 0x34u); u32 _wb = (r4 + 0x34u); r0 = _cfg_rd8(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3264; }
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    s[3] = _cfg_rd32((r4 + 0x20u));
    s[1] = s[0];
    r1 = (r1) + (0x4cu);
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[2] = _cfg_rd32((r4 + 0x28u));
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[23]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[21] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[3]));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + (_cfg_f32(s[18]) * _cfg_f32(s[0])));
    s[0] = s[24];
    s[21] = _cfg_u32(_cfg_f32(s[21]) + (_cfg_f32(s[19]) * _cfg_f32(s[2])));
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    _cfg_wr32((r4 + 0x80u), s[0]);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001d3254; }
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr8((r4 + 0x7eu), r10); }
    if (!C) { goto L_001d3258; }
L_001d3254:;
    _cfg_wr8((r4 + 0x7eu), r9);
L_001d3258:;
    _cfg_vcmp_f(s[21], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr8((r4 + 0x7eu), r9); }
L_001d3264:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d31ac; }
    r4 = 0x0u;
L_001d3274:;
    r0 = (r4) + ((r4 << 1u));
    r6 = (r5) + ((r0 << 7u));
    { u32 _a = (r6 + 0x34u); u32 _wb = (r6 + 0x34u); r0 = _cfg_rd8(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3344; }
    r0 = _cfg_rd8((r6 + 0x17cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3344; }
    r0 = _cfg_rd8((r6 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V); }
    if (Z) { goto L_001d3384; }
    r0 = (r6) + (0x20u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r6 + 0x178u));
    s[16] = _cfg_rd32((r6 + 0x2cu));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_001d32dc; }
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r10);
L_001d32dc:;
    r0 = _cfg_rd32((r6 + 0x178u));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[22];
    r0 = _cfg_rd32((r6 + 0x178u));
    s[1] = s[16];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    { u32 _a = (r6 + 0x30u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001d3344; }
    _cfg_wr32((r6 + 0x34u), r0);
    r0 = _cfg_rd32((r6 + 0x178u));
    s[0] = s[22];
    r1 = _cfg_rd32((r6 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x38u));
    r0 = _cfg_rd32((r6 + 0x178u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_001d3344:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d3274; }
    sp = (sp) + (0x10u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_001d3384:;
    r0 = _cfg_rd32((r6 + 0x178u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_001d3344; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r9);
    goto L_001d3344;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00218b54, 1172)
extern "C" u32 __h18_lift_00218b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00218b54");
extern "C" u32 __h18_lift_00218b54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r9 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r9 + 0x180u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218fa0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_00218fa0; }
    r11 = 0x44ea00u;
    s[0] = 0x3e947ae1u;
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r6) + (0x2000u);
    r0 = (r0) + (0xf0u);
    r4 = s[0];
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r0) + (r4);
    r8 = 0x0u;
L_00218bb0:;
    r4 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_00218bfc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00218bfc:;
    r0 = ((r8 << 3u)) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r4 = (r6) + ((r0 << 2u));
    r0 = 0x1685u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218c28; }
    s[0] = r7;
    r0 = (r4) + (0x1600u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218c28:;
    r5 = _cfg_rd32(r11);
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
    if (Z) { goto L_00218c74; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00218c74:;
    r0 = _cfg_rd8((r4 + 0xa5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218c90; }
    s[0] = r7;
    r0 = (r4) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218c90:;
    r5 = _cfg_rd32(r11);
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
    if (Z) { goto L_00218cdc; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00218cdc:;
    r0 = 0x110du;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218d00; }
    s[0] = r7;
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x88u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218d00:;
    r5 = _cfg_rd32(r11);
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
    if (Z) { goto L_00218d4c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00218d4c:;
    r0 = _cfg_rd8((r4 + 0x61du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218d6c; }
    s[0] = r7;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218d6c:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0xau, N, Z, C, V);
    if (N != V) { goto L_00218bb0; }
    r4 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (Z) { goto L_00218dcc; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00218dcc:;
    r0 = _cfg_rd32((r9 + 0x180u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x14u; }
    if (Z) { goto L_00218fa4; }
    r0 = (r6) + (0x2100u);
    r4 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x92u));
    r8 = _cfg_rd16s((r0 + 0x8eu));
    r10 = _cfg_rd16s((r0 + 0x8cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = (r8) + (r1); }
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = (r10) + (r1); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00218e48; }
L_00218e0c:;
    r0 = (r10) - (r4);
    r0 = (r0) + (0x13u);
    s[0] = _cfg_rd32((r9 + 0x188u));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r6) + ((r0 << 2u));
    r0 = (r5) + (0x20u);
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = r7;
    r0 = (r5) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r8, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00218e0c; }
L_00218e48:;
    r4 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00218e94; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00218e94:;
    r4 = _cfg_rd32(r11);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_00218ee0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00218ee0:;
    r4 = 0x32u;
L_00218ee4:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0xa5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218f34; }
    r0 = (r4) - (0x32u);
    r1 = (r6) + ((r0 << 2u));
    r1 = (r1) + (0x2000u);
    r0 = (r5) + (0x20u);
    s[0] = _cfg_rd32((r1 + 0x1bcu));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = r7;
    r0 = (r5) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = r7;
    r0 = (r5) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218f34:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3bu, N, Z, C, V);
    if (Z || (N != V)) { goto L_00218ee4; }
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    goto L_00218f60;
L_00218f60:;
    r4 = _cfg_rd32(r11);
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
    if (Z) { goto L_00218fa0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00218fa0:;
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
L_00218fa4:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r5 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0xa5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00218fd8; }
    r0 = (r5) + (0x20u);
    s[0] = _cfg_rd32((r9 + 0x188u));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = r7;
    r0 = (r5) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00218fd8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x1du, N, Z, C, V);
    if (Z || (N != V)) { goto L_00218fa4; }
    goto L_00218e48;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0025f09c, 1180)
extern "C" __attribute__((naked)) void ui_func_0025f09c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0xd054, 0xe24d\n"
        ".hword 0x5a03, 0xe280, 0xb000, 0xe1a0\n"
        ".hword 0x0001, 0xe3a0, 0x0030, 0xe58d\n"
        ".hword 0x0048, 0xe595, 0x0010, 0xe350\n"
        ".hword 0x0011, 0x1350, 0x0002, 0x0a00\n"
        ".hword 0x0029, 0xe350, 0x002d, 0x1350\n"
        ".hword 0x0001, 0x1a00, 0x0000, 0xe3a0\n"
        ".hword 0x0030, 0xe58d, 0x0020, 0xe28b\n"
        ".hword 0x7fa6, 0xeb01, 0x4000, 0xe1a0\n"
        ".hword 0x0a01, 0xe28b, 0x0fae, 0xe280\n"
        ".hword 0x002c, 0xe58d, 0x7fa1, 0xeb01\n"
        ".hword 0x6000, 0xe084, 0x0020, 0xe28b\n"
        ".hword 0x7f9b, 0xeb01, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe59d, 0x7f98, 0xeb01\n"
        ".hword 0x4000, 0xe084, 0x7029, 0xe3a0\n"
        ".hword 0x3006, 0xe1a0, 0x20db, 0xe3a0\n"
        ".hword 0x1015, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x0090, 0xe88d, 0x80cc, 0xeb01\n"
        ".hword 0x3006, 0xe1a0, 0x20dc, 0xe3a0\n"
        ".hword 0x1015, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x0090, 0xe88d, 0x80c6, 0xeb01\n"
        ".hword 0x005c, 0xe595, 0x1180, 0xe080\n"
        ".hword 0x0200, 0xe081, 0x0100, 0xe08b\n"
        ".hword 0x0a03, 0xe280, 0x0088, 0xe280\n"
        ".hword 0xfe91, 0xeb00, 0x000c, 0xe58d\n"
        ".hword 0x005c, 0xe595, 0x1180, 0xe080\n"
        ".hword 0x0200, 0xe081, 0x0100, 0xe08b\n"
        ".hword 0x0a03, 0xe280, 0x0088, 0xe280\n"
        ".hword 0xfe9d, 0xeb00, 0xa000, 0xe250\n"
        ".hword 0x8000, 0xe3a0, 0x00ab, 0xda00\n"
        ".hword 0x1008, 0xe26a, 0x0007, 0xe26a\n"
        ".hword 0x1fa1, 0xe081, 0x0fa0, 0xe080\n"
        ".hword 0x01f0, 0xe1cd, 0x0030, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0002, 0x0a00\n"
        ".hword 0x000c, 0xe59d, 0x0000, 0xe158\n"
        ".hword 0x009d, 0x0a00, 0x0188, 0xe068\n"
        ".hword 0x0100, 0xe080, 0x4100, 0xe08b\n"
        ".hword 0x0f4e, 0xe284, 0x7f6b, 0xeb01\n"
        ".hword 0x5000, 0xe1a0, 0x002c, 0xe59d\n"
        ".hword 0x7f68, 0xeb01, 0x0005, 0xe080\n"
        ".hword 0x0028, 0xe58d, 0x0f4e, 0xe284\n"
        ".hword 0x7f61, 0xeb01, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe59d, 0x7f5e, 0xeb01\n"
        ".hword 0x0004, 0xe080, 0x0001, 0xe31a\n"
        ".hword 0x0034, 0xe58d, 0x0025, 0x0a00\n"
        ".hword 0x0010, 0xe59d, 0x00c0, 0xe088\n"
        ".hword 0x10ff, 0xe280, 0x0015, 0xe3a0\n"
        ".hword 0x812d, 0xeb01, 0x0038, 0xe58d\n"
        ".hword 0x0000, 0xe3a0, 0x0048, 0xe58d\n"
        ".hword 0x001c, 0xe58d, 0x25f6, 0xeb01\n"
        ".hword 0x9c91, 0xe280, 0x0b0e, 0xe28b\n"
        ".hword 0x4000, 0xe3a0, 0x9007, 0xe289\n"
        ".hword 0x6a03, 0xe28b, 0x003c, 0xe58d\n"
        ".hword 0x105c, 0xe596, 0x00ff, 0xe204\n"
        ".hword 0x0000, 0xe351, 0x1001, 0x03a0\n"
        ".hword 0x1000, 0x13a0, 0xce69, 0xeb00\n"
        ".hword 0x5000, 0xe1a0, 0x005c, 0xe596\n"
        ".hword 0x7000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x0a00, 0x00d9, 0xe190\n"
        ".hword 0x0000, 0xe350, 0x0001, 0xba00\n"
        ".hword 0x25d8, 0xeb01, 0x7000, 0xe1a0\n"
        ".hword 0x0000, 0xe355, 0x0058, 0x0a00\n"
        ".hword 0x0001, 0xe5d5, 0x0001, 0xe350\n"
        ".hword 0x0009, 0x0a00, 0x0054, 0xea00\n"
        ".hword 0x0014, 0xe59d, 0x00c0, 0xe088\n"
        ".hword 0x1c01, 0xe280, 0x1006, 0xe281\n"
        ".hword 0x0015, 0xe3a0, 0x8106, 0xeb01\n"
        ".hword 0x0038, 0xe58d, 0xf000, 0xe320\n"
        ".hword 0xffd6, 0xeaff, 0x05bc, 0xe1d5\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x8635, 0xeb01, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0044, 0x0a00\n"
        ".hword 0x05be, 0xe1d5, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0xcfb7, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x003d, 0x0a00, 0x005b, 0xe5d5\n"
        ".hword 0x0000, 0xe350, 0x0005, 0x0a00\n"
        ".hword 0xd263, 0xeb00, 0x0901, 0xe280\n"
        ".hword 0x0e4a, 0xe280, 0x0000, 0xe590\n"
        ".hword 0x0701, 0xe310, 0x0034, 0x1a00\n"
        ".hword 0x0000, 0xe5d5, 0x0005, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x0016, 0x1a00, 0x0007, 0xea00\n"
        ".hword 0x105c, 0xe596, 0x0000, 0xe351\n"
        ".hword 0x0026, 0x0a00, 0x003c, 0xe59d\n"
        ".hword 0x10d1, 0xe5d0, 0x0000, 0xe351\n"
        ".hword 0x0027, 0x1a00, 0x0065, 0xea00\n"
        ".hword 0xf000, 0xe320, 0xd24e, 0xeb00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xd230, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x001e, 0x0a00\n"
        ".hword 0xd247, 0xeb00, 0x0901, 0xe280\n"
        ".hword 0x0e4a, 0xe280, 0x0000, 0xe590\n"
        ".hword 0x0701, 0xe310, 0x0018, 0x1a00\n"
        ".hword 0x0000, 0xe5d5, 0x0003, 0xe350\n"
        ".hword 0x0009, 0x1a00, 0x005c, 0xe596\n"
        ".hword 0x0000, 0xe350, 0x000d, 0x0a00\n"
        ".hword 0x0000, 0xe357, 0x004f, 0x0a00\n"
        ".hword 0x0007, 0xe1a0, 0xce00, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000b, 0x0a00, 0x1000, 0xe5d5\n"
        ".hword 0x0006, 0xe351, 0x0008, 0x1351\n"
        ".hword 0x0046, 0x0a00, 0x105c, 0xe596\n"
        ".hword 0x0000, 0xe351, 0x0043, 0x1a00\n"
        ".hword 0xf000, 0xe320, 0x7a8b, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x003e, 0x0a00, 0x4001, 0xe284\n"
        ".hword 0x0009, 0xe354, 0xff91, 0xbaff\n"
        ".hword 0x0000, 0xe3a0, 0x0000, 0xe58d\n"
        ".hword 0x0038, 0xe59d, 0x2038, 0xe59d\n"
        ".hword 0x3034, 0xe59d, 0x1048, 0xe59d\n"
        ".hword 0x00fa, 0xe1d0, 0x20f8, 0xe1d2\n"
        ".hword 0x3000, 0xe083, 0x0028, 0xe59d\n"
        ".hword 0x2000, 0xe082, 0x000b, 0xe1a0\n"
        ".hword 0xe342, 0xebfe, 0x8001, 0xe288\n"
        ".hword 0x000a, 0xe158, 0xff58, 0xbaff\n"
        ".hword 0x0030, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0026, 0x0a00, 0x000c, 0xe59d\n"
        ".hword 0x0180, 0xe060, 0x0100, 0xe080\n"
        ".hword 0x4100, 0xe08b, 0x0f4e, 0xe284\n"
        ".hword 0x7ec6, 0xeb01, 0x5000, 0xe1a0\n"
        ".hword 0x002c, 0xe59d, 0x7ec3, 0xeb01\n"
        ".hword 0x6000, 0xe085, 0x0f4e, 0xe284\n"
        ".hword 0x7ebd, 0xeb01, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe59d, 0x7eba, 0xeb01\n"
        ".hword 0x0001, 0xe31a, 0x5000, 0xe084\n"
        ".hword 0x001e, 0x0a00, 0x0007, 0xe26a\n"
        ".hword 0x1fa0, 0xe080, 0x000c, 0xe59d\n"
        ".hword 0x00c1, 0xe080, 0x1c01, 0xe280\n"
        ".hword 0x1082, 0xe281, 0x0015, 0xe3a0\n"
        ".hword 0x8087, 0xeb01, 0x4000, 0xe1a0\n"
        ".hword 0x100c, 0xe59d, 0x000b, 0xe1a0\n"
        ".hword 0x473c, 0xeb03, 0x1001, 0xe3a0\n"
        ".hword 0x1000, 0xe58d, 0x20fa, 0xe1d4\n"
        ".hword 0x10f8, 0xe1d4, 0x3005, 0xe082\n"
        ".hword 0x2006, 0xe081, 0x1000, 0xe1a0\n"
        ".hword 0x000b, 0xe1a0, 0xe315, 0xebfe\n"
        ".hword 0xd054, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x101c, 0xe59d, 0x0008, 0xe151\n"
        ".hword 0x0001, 0x1281, 0x001c, 0x158d\n"
        ".hword 0xffbb, 0x1aff, 0x0000, 0xe5d5\n"
        ".hword 0x0048, 0xe58d, 0xffbb, 0xeaff\n"
        ".hword 0x0008, 0xe26a, 0x1fa0, 0xe080\n"
        ".hword 0x000c, 0xe59d, 0x00c1, 0xe080\n"
        ".hword 0x1c01, 0xe280, 0x1089, 0xe281\n"
        ".hword 0x0015, 0xe3a0, 0x8068, 0xeb01\n"
        ".hword 0x4000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xffde, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x001443d4, 1248)
extern "C" u32 __h18_lift_001443d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001443d4");
extern "C" u32 __h18_lift_001443d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0x5cu);
    r4 = r0;
    r0 = 0x10u;
    r11 = r2;
    r2 = (r1) - (r4);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 4u), N, Z, C, V);
    if (N == V) { goto L_001447ec; }
L_001443f4:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00144458; }
    r2 = (r1) - (r4);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 4u)) >= 32u ? 31u : (_cfg_asr32(r2, 4u)));
    r8 = _cfg_rd32((r1 - 0x10u));
    r2 = (r2) + ((r2 >> 31u));
    r6 = r4;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    r0 = r1;
    r12 = (r4) + ((r2 << 4u));
    r3 = _cfg_rd32(r12);
    r2 = _cfg_rd32((r12 + 0x4u));
    r7 = _cfg_sub_f(r5, r3, N, Z, C, V);
    { u32 _sa = (lr), _sb = (r2), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r7 = static_cast<u32>(_sw); N = (r7 >> 31) != 0; Z = (r7 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r7)) >> 31) != 0); }
    r7 = _cfg_rd32((r1 - 0xcu));
    if (C) { goto L_001447f4; }
    r3 = _cfg_sub_f(r3, r8, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { goto L_00144810; }
    r2 = _cfg_sub_f(r5, r8, N, Z, C, V);
    { u32 _sa = (lr), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { goto L_0014480c; }
L_00144450:;
    r12 = r6;
    goto L_00144810;
L_00144458:;
    r0 = (r1) - (r4);
    r10 = 0x2u;
    _cfg_wr32((sp + 0xcu), r1);
    (void)_cfg_sub_f(r10, _cfg_asr32(r0, 4u), N, Z, C, V);
    r11 = r4;
    _cfg_wr32((sp + 0x40u), r1);
    _cfg_wr32((sp + 0x20u), r0);
    if (!Z && (N == V)) { goto L_00144570; }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    r0 = (r1) - (0x2u);
    r0 = (r0) + ((r0 >> 31u));
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
L_00144488:;
    r3 = r1;
    r0 = (r4) + ((r7 << 4u));
    { u32 _a = r0; r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r7;
    r2 = (r10) + ((r0 << 1u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_001444ec; }
L_001444ac:;
    r5 = (r4) + ((r2 << 4u));
    r12 = (r5) - (0x10u);
    lr = _cfg_rd32(r5);
    { u32 _b = r12;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r5 = _cfg_rd32((r5 + 0x4u));
    lr = _cfg_sub_f(lr, r6, N, Z, C, V);
    { u32 _sa = (r5), _sb = (r12), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (!C) { r2 = (r2) - (0x1u); }
    r12 = (r4) + ((r2 << 4u));
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r12 = (r4) + ((r0 << 4u));
    r0 = r2;
    r2 = (r10) + ((r0 << 1u));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { goto L_001444ac; }
L_001444ec:;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0014450c; }
    r12 = (r4) + ((r2 << 4u));
    r12 = (r12) - (0x10u);
    r3 = (r4) + ((r0 << 4u));
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r0 = (r2) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_0014450c:;
    r3 = r4;
    lr = r7;
L_00144514:;
    r2 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, lr, N, Z, C, V);
    r2 = (r2) + ((r2 >> 31u));
    r12 = _cfg_asr32(r12, (_cfg_asr32(r2, 1u)) >= 32u ? 31u : (_cfg_asr32(r2, 1u)));
    if (Z || (N != V)) { goto L_00144554; }
    r2 = (r3) + ((r12 << 4u));
    r6 = _cfg_rd32(r2);
    r5 = _cfg_rd32((r2 + 0x4u));
    r6 = _cfg_sub_f(r6, r8, N, Z, C, V);
    { u32 _sa = (r5), _sb = (r9), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r5 = static_cast<u32>(_sw); N = (r5 >> 31) != 0; Z = (r5 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r5)) >> 31) != 0); }
    if (C) { goto L_00144554; }
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r0 = (r3) + ((r0 << 4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r0 = r12;
    goto L_00144514;
L_00144554:;
    r0 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    { u32 _a = r0; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = (r0) + (0x8u);
    if (!Z) { r7 = (lr) - (0x1u); }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { goto L_00144488; }
L_00144570:;
    r0 = _cfg_rd32((sp + 0xcu));
    r12 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!C) { r8 = r10; }
    if (C) { goto L_001446ac; }
L_00144584:;
    { u32 _a = r12; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _a = r11; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    { u32 _sa = (r7), _sb = (r1), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (C) { goto L_0014469c; }
    r2 = (r11) + (0x8u);
    r4 = (r12) + (0x8u);
    r0 = r1;
    r3 = _cfg_rd32(r11);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r12) + (0x4u);
    _cfg_wr32(r12, r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x0u;
    r1 = _cfg_rd32((sp + 0x20u));
    r9 = r0;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 4u)) >= 32u ? 31u : (_cfg_asr32(r1, 4u)));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    r1 = 0x2u;
    if (Z || (N != V)) { goto L_0014461c; }
L_001445d8:;
    r4 = (r11) + ((r1 << 4u));
    r3 = (r4) - (0x10u);
    lr = _cfg_rd32(r4);
    r5 = _cfg_rd32(r3);
    r4 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_rd32((r3 + 0x4u));
    lr = _cfg_sub_f(lr, r5, N, Z, C, V);
    { u32 _sa = (r4), _sb = (r3), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r3 = static_cast<u32>(_sw); N = (r3 >> 31) != 0; Z = (r3 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r3)) >> 31) != 0); }
    if (!C) { r1 = (r1) - (0x1u); }
    r3 = (r11) + ((r1 << 4u));
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r3 = (r11) + ((r0 << 4u));
    r0 = r1;
    r1 = (r8) + ((r0 << 1u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_001445d8; }
L_0014461c:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0014463c; }
    r2 = (r11) + ((r1 << 4u));
    r2 = (r2) - (0x10u);
    r3 = (r11) + ((r0 << 4u));
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) - (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_0014463c:;
    r2 = r11;
L_00144640:;
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    r1 = (r1) + ((r1 >> 31u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u)));
    if (Z || (N != V)) { goto L_0014468c; }
    r1 = (r2) + ((r3 << 4u));
    lr = _cfg_rd32(r1);
    r4 = _cfg_rd32((r1 + 0x4u));
    lr = _cfg_sub_f(lr, r6, N, Z, C, V);
    { u32 _sa = (r4), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); lr = static_cast<u32>(_sw); N = (lr >> 31) != 0; Z = (lr == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ lr)) >> 31) != 0); }
    if (C) { goto L_0014468c; }
    s[3] = r4;
    s[2] = _cfg_rd32(r1);
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[5] = _cfg_rd32((r1 + 0xcu));
    r0 = (r2) + ((r0 << 4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r0 = r3;
    goto L_00144640;
L_0014468c:;
    r0 = (r11) + ((r0 << 4u));
    { u32 _a = r0; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_0014469c:;
    r12 = (r12) + (0x10u);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!C) { goto L_00144584; }
L_001446ac:;
    r1 = _cfg_rd32((sp + 0x20u));
    r8 = _cfg_rd32((sp + 0x40u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 4u), N, Z, C, V);
    if (N == V) { goto L_001447ec; }
L_001446c0:;
    (void)_cfg_sub_f(r11, r8, N, Z, C, V);
    if (Z) { goto L_001447d8; }
    r1 = (r8) - (0x10u);
    r3 = _cfg_rd32(r11);
    { u32 _a = r1; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r2 = (r11) + (0x4u);
    r4 = (r8) - (0x8u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    lr = _cfg_rd32(_b + 8u);
    }
    r0 = r11;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r8) - (0xcu);
    _cfg_wr32((r8 - 0x10u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    _cfg_wr32(_b + 8u, lr);
    }
    r2 = (r1) - (r0);
    r1 = 0x0u;
    r3 = _cfg_asr32(r3, (_cfg_asr32(r2, 4u)) >= 32u ? 31u : (_cfg_asr32(r2, 4u)));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r9 = r1;
    r2 = 0x2u;
    if (Z || (N != V)) { goto L_00144750; }
L_00144710:;
    r4 = (r0) + ((r2 << 4u));
    r12 = (r4) - (0x10u);
    lr = _cfg_rd32(r4);
    { u32 _b = r12;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((r4 + 0x4u));
    lr = _cfg_sub_f(lr, r5, N, Z, C, V);
    { u32 _sa = (r4), _sb = (r12), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (!C) { r2 = (r2) - (0x1u); }
    r12 = (r0) + ((r2 << 4u));
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r12 = (r0) + ((r1 << 4u));
    r1 = r2;
    r2 = (r10) + ((r1 << 1u));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { goto L_00144710; }
L_00144750:;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_00144770; }
    r3 = (r0) + ((r2 << 4u));
    r3 = (r3) - (0x10u);
    r12 = (r0) + ((r1 << 4u));
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r1 = (r2) - (0x1u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_00144770:;
    r3 = r11;
L_00144774:;
    r0 = (r1) - (0x1u);
    (void)_cfg_sub_f(r1, r9, N, Z, C, V);
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (Z || (N != V)) { goto L_001447c8; }
    r2 = (r3) + ((r0 << 4u));
    { u32 _b = r2;
    r12 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r12 = _cfg_sub_f(r12, r6, N, Z, C, V);
    { u32 _sa = (lr), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (C) { goto L_001447c8; }
    r4 = lr;
    r12 = _cfg_rd32(r2);
    lr = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r1 = (r3) + ((r1 << 4u));
    _cfg_wr32(r1, r12);
    _cfg_wr32((r1 + 0xcu), r2);
    r1 = (r1) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, lr);
    }
    r1 = r0;
    goto L_00144774;
L_001447c8:;
    r0 = (r11) + ((r1 << 4u));
    { u32 _a = r0; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_001447d8:;
    r8 = (r8) - (0x10u);
    r1 = (r8) - (r11);
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r1, 4u), N, Z, C, V);
    if (N != V) { goto L_001446c0; }
L_001447ec:;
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
L_001447f4:;
    r5 = _cfg_sub_f(r5, r8, N, Z, C, V);
    { u32 _sa = (lr), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); lr = static_cast<u32>(_sw); N = (lr >> 31) != 0; Z = (lr == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ lr)) >> 31) != 0); }
    if (!C) { goto L_00144450; }
    r3 = _cfg_sub_f(r3, r8, N, Z, C, V);
    { u32 _sa = (r2), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (C) { goto L_00144810; }
L_0014480c:;
    r12 = (r1) - (0x10u);
L_00144810:;
    r7 = _cfg_rd32((r12 + 0x4u));
    r10 = _cfg_rd32(r12);
L_00144818:;
    { u32 _a = r6; r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r3 = r7;
    r12 = r10;
    r2 = _cfg_sub_f(r8, r10, N, Z, C, V);
    { u32 _sa = (r9), _sb = (r7), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { r6 = (r6) + (0x10u); }
    if (!C) { goto L_00144818; }
L_00144834:;
    r0 = (r0) - (0x10u);
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_sub_f(r12, r5, N, Z, C, V);
    { u32 _sa = (r3), _sb = (lr), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (!C) { goto L_00144834; }
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C) { goto L_00144880; }
    r0 = (r11) + ((r11 >> 31u));
    r11 = _cfg_asr32(r11, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r2 = r11;
    r0 = r6;
    r0 = __h18_lift_001443d4(r0, r1, r2, r3);
    r2 = (r6) - (r4);
    r0 = 0x10u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 4u), N, Z, C, V);
    r1 = r6;
    if (N != V) { goto L_001443f4; }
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
L_00144880:;
    r3 = (r0) + (0x4u);
    r2 = (r6) + (0x8u);
    lr = r5;
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = r6;
    r2 = (r2) + (0x4u);
    _cfg_wr32(r6, lr);
    r6 = (r6 + 0x10u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r0) + (0x8u);
    { u32 _a = r0; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_00144818;
    return r0;
};

// DECOMP_FUNC(0x00288b10, 1280)
extern "C" u32 __h18_lift_00288b10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_00288b10");
extern "C" u32 __h18_lift_00288b10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r5 = r1;
    r8 = r0;
    r6 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = (sp) + (0x64u);
    r10 = _cfg_rd32((sp + 0x60u));
    r11 = _cfg_rd32((sp + 0x6cu));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    { u32 _a = (sp + 0x50u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    (void)_cfg_sub_f(r8, r5, N, Z, C, V);
    r1 = r8;
    r0 = _cfg_rd32((r9 + 0xcu));
    if (!Z && (N == V)) { r1 = r5; }
    s[0] = r5;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    s[1] = r1;
    r1 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r4 = s[1];
    if (N != V) { goto L_00288b98; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
L_00288b98:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288fac; }
    s[1] = r5;
    r7 = (r8) + (r6);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z && (N == V)) { r7 = r5; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { r7 = 0x0u; }
    s[2] = r7;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = _cfg_rd32((sp + 0x28u));
    r2 = (r1) - (0xbu);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r1 = (r1) - (0xau);
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[1] = 0x3dcccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r5 = s[0];
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00288dd4; }
    r3 = (r5) - (r4);
    r6 = r3; _cfg_logic_f(r6, N, Z);
    if (Z) { r6 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (C && !Z) { goto L_00288c44; }
    s[2] = r3;
    s[0] = r1;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = s[0];
    r2 = s[1];
    r6 = (r6) - (r1);
    r4 = (r4) + (r2);
    goto L_00288c54;
L_00288c44:;
    r1 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r5; }
    if (!Z && (N == V)) { r6 = 0x0u; }
L_00288c54:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00288cc0; }
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00288c9c; }
    _cfg_wr32(sp, s[16]);
    r1 = (r4) - (0x1u);
    _cfg_wr32((sp + 0x8u), r0);
    r5 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00288cc0;
L_00288c9c:;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x8u), r0);
    r5 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_00288cc0:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288fdc; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288d20; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r5 = _cfg_rd32(r0);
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
    if (Z) { goto L_00288d20; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00288d20:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00288d64; }
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = (r6) + (0x1u);
    r1 = _cfg_rd16s((r1 + 0x2u));
    _cfg_wr32(sp, s[16]);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), s[17]);
    r0 = (r10) + (r4);
    r3 = (r0) - (0x1u);
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_rd32((sp + 0x58u));
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00288d90;
L_00288d64:;
    r0 = _cfg_rd32((r9 + 0xcu));
    r3 = (r10) + (r4);
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), s[17]);
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_rd32((sp + 0x58u));
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_00288d90:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00288fdc; }
    goto L_00288f98;
L_00288dd4:;
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    r4 = (r4) - (r5);
    if (C && !Z) { goto L_00288e08; }
    s[2] = r4;
    s[0] = r1;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    r4 = (r4) - (r1);
    goto L_00288e14;
L_00288e08:;
    r1 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x0u; }
L_00288e14:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00288e80; }
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00288e5c; }
    _cfg_wr32(sp, s[16]);
    r1 = (r5) - (0x1u);
    _cfg_wr32((sp + 0x8u), r0);
    r6 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00288e80;
L_00288e5c:;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x8u), r0);
    r6 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_00288e80:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288fdc; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00288ee0; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00288ee0; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_00288ee0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00288f2c; }
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = (r4) + (0x1u);
    r1 = _cfg_rd16s((r1 + 0x2u));
    _cfg_wr32(sp, s[16]);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), s[17]);
    r0 = (r10) + (r5);
    r3 = (r0) - (0x1u);
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_rd32((sp + 0x5cu));
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00288f58;
L_00288f2c:;
    r0 = _cfg_rd32((r9 + 0xcu));
    r3 = (r10) + (r5);
    r0 = _cfg_rd16s((r0 + 0x2u));
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), s[17]);
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = _cfg_rd32((sp + 0x5cu));
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_00288f58:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00288fdc; }
L_00288f98:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    goto L_00288fdc;
L_00288fac:;
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, s[16]);
    if (Z) { goto L_00288ff0; }
    _cfg_wr32((sp + 0x8u), r0);
    r5 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
L_00288fd8:;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_00288fdc:;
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
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002bef14(r0, r1, r2, r3);
L_00288ff0:;
    _cfg_wr32((sp + 0x8u), r0);
    r4 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0xcu), s[17]);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r10;
    r0 = 0x2u;
    goto L_00288fd8;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003fdb04, 1300)
extern "C" __attribute__((naked)) void battle_func_003fdb04() {
    asm volatile(
        ".arm\n"
        ".hword 0x000f, 0xe92d, 0x4ff0, 0xe92d\n"
        ".hword 0xb001, 0xe1a0, 0x8b04, 0xed2d\n"
        ".hword 0xd02c, 0xe24d, 0x0068, 0xe59d\n"
        ".hword 0x0000, 0xe151, 0x9aec, 0x1d9f\n"
        ".hword 0x8aec, 0x1ddf, 0x0113, 0x0a00\n"
        ".hword 0x5000, 0xe59b, 0x43a8, 0xe59f\n"
        ".hword 0x0000, 0xe355, 0x001a, 0x0a00\n"
        ".hword 0x0000, 0xe595, 0x1008, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe150, 0x0011, 0x1a00\n"
        ".hword 0x7005, 0xe1b0, 0x0002, 0x0a00\n"
        ".hword 0x0220, 0xe597, 0x1000, 0xe3a0\n"
        ".hword 0x1018, 0xe5c0, 0x0080, 0xe59d\n"
        ".hword 0x1000, 0xe590, 0x2000, 0xe591\n"
        ".hword 0x1005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x00f9, 0x0a00\n"
        ".hword 0x0000, 0xe357, 0x0085, 0x0a00\n"
        ".hword 0x0230, 0xe5d7, 0x0000, 0xe350\n"
        ".hword 0x0005, 0x0a00, 0x0009, 0xea00\n"
        ".hword 0x0000, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xffe8, 0x1aff, 0x7000, 0xe3a0\n"
        ".hword 0xffed, 0xeaff, 0x406c, 0xe28d\n"
        ".hword 0x1220, 0xe597, 0x0005, 0xe894\n"
        ".hword 0x3078, 0xe59d, 0x9ff7, 0xebf8\n"
        ".hword 0x0220, 0xe597, 0x1001, 0xe3a0\n"
        ".hword 0x0008, 0xe590, 0x0028, 0xe590\n"
        ".hword 0x0000, 0xe1d1, 0x0078, 0xe59d\n"
        ".hword 0x2001, 0x03a0, 0x2000, 0x13a0\n"
        ".hword 0x1f52, 0xe280, 0x0005, 0xe1a0\n"
        ".hword 0x0908, 0xebfb, 0x4e17, 0xe287\n"
        ".hword 0x007c, 0xe59d, 0x0050, 0xe894\n"
        ".hword 0x11f4, 0xe5d5, 0x00ff, 0xe200\n"
        ".hword 0x0006, 0xe154, 0x0001, 0xe180\n"
        ".hword 0x0007, 0x1a00, 0x1008, 0xe597\n"
        ".hword 0x20b8, 0xe281, 0x30b8, 0xe591\n"
        ".hword 0x10b4, 0xe591, 0x0000, 0xe353\n"
        ".hword 0x4002, 0x1083, 0x4000, 0x03a0\n"
        ".hword 0x6101, 0xe084, 0x5078, 0xe59d\n"
        ".hword 0x10ff, 0xe3c9, 0x8074, 0xe59d\n"
        ".hword 0x8a02, 0xed97, 0x9000, 0xe181\n"
        ".hword 0x0a26, 0xed97, 0x0a2a, 0xedd7\n"
        ".hword 0x1a2e, 0xed97, 0x200d, 0xe1a0\n"
        ".hword 0x1f52, 0xe285, 0x0002, 0xe1a0\n"
        ".hword 0x0a03, 0xec8d, 0xbe9c, 0xebfa\n"
        ".hword 0x1004, 0xe28d, 0x0f77, 0xe285\n"
        ".hword 0x0a02, 0xec91, 0x1f73, 0xe285\n"
        ".hword 0x1a00, 0xed9d, 0x1a75, 0xedd5\n"
        ".hword 0x3a72, 0xedd5, 0x2a79, 0xed95\n"
        ".hword 0x5a76, 0xed95, 0x1a81, 0xee43\n"
        ".hword 0x2a02, 0xecd1, 0x2a01, 0xee05\n"
        ".hword 0x4a02, 0xec90, 0x2a80, 0xee62\n"
        ".hword 0x0a00, 0xee24, 0x2a20, 0xee43\n"
        ".hword 0x0aa0, 0xee04, 0x0aa1, 0xee72\n"
        ".hword 0x1a02, 0xee30, 0x0a60, 0xeef1\n"
        ".hword 0x0a81, 0xee80, 0x0a10, 0xee10\n"
        ".hword 0x05fe, 0xe350, 0x0a49, 0xceb0\n"
        ".hword 0x0002, 0xca00, 0x0ae8, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0a68, 0x3eb0\n"
        ".hword 0x7010, 0xe58d, 0x8a05, 0xed8d\n"
        ".hword 0x501c, 0xe58d, 0x8018, 0xe58d\n"
        ".hword 0x0a08, 0xed8d, 0x0006, 0xe154\n"
        ".hword 0x9024, 0xe58d, 0x9000, 0x13a0\n"
        ".hword 0x009c, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x8010, 0xe28d, 0x0000, 0xe350\n"
        ".hword 0x1004, 0x1080, 0x1009, 0x01a0\n"
        ".hword 0x0010, 0xe59d, 0x5001, 0xe1a0\n"
        ".hword 0x9f81, 0xebf8, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0014, 0x0a00\n"
        ".hword 0x1010, 0xe59d, 0x001c, 0xe595\n"
        ".hword 0x1164, 0xe591, 0x0100, 0xe791\n"
        ".hword 0x002c, 0xe590, 0x0020, 0xe590\n"
        ".hword 0x70ff, 0xe210, 0x0a08, 0x1d9d\n"
        ".hword 0x000f, 0x0a00, 0x3010, 0xe59d\n"
        ".hword 0x2000, 0xe3a0, 0x0002, 0xe1a0\n"
        ".hword 0x300c, 0xe58d, 0x3004, 0xe28d\n"
        ".hword 0x2000, 0xe58d, 0x0021, 0xe883\n"
        ".hword 0x100d, 0xe1a0, 0x3024, 0xe5dd\n"
        ".hword 0x0018, 0xe59d, 0x2007, 0xe1a0\n"
        ".hword 0x9eaa, 0xebf8, 0x4004, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xffdc, 0x1aff\n"
        ".hword 0x0078, 0xea00, 0x201c, 0xe59d\n"
        ".hword 0x1005, 0xe1a0, 0x0008, 0xe1a0\n"
        ".hword 0x9e6d, 0xebf8, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xffe8, 0xeaff\n"
        ".hword 0x0078, 0xe59d, 0x2000, 0xe3a0\n"
        ".hword 0x1f52, 0xe280, 0x0005, 0xe1a0\n"
        ".hword 0x0896, 0xebfb, 0x0005, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x0009, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x1008, 0xe591\n"
        ".hword 0xff31, 0xe12f, 0x110c, 0xe59f\n"
        ".hword 0x0001, 0xe150, 0x0003, 0x1a00\n"
        ".hword 0x007c, 0xe59d, 0x0800, 0xe1a0\n"
        ".hword 0x0c20, 0xe1a0, 0x0001, 0xea00\n"
        ".hword 0x007c, 0xe59d, 0x00ff, 0xe200\n"
        ".hword 0x4e17, 0xe285, 0x11f4, 0xe5d5\n"
        ".hword 0x0090, 0xe894, 0x0001, 0xe180\n"
        ".hword 0x0007, 0xe154, 0x0007, 0x1a00\n"
        ".hword 0x1008, 0xe595, 0x20b8, 0xe281\n"
        ".hword 0x30b8, 0xe591, 0x10b4, 0xe591\n"
        ".hword 0x0000, 0xe353, 0x4002, 0x1083\n"
        ".hword 0x4000, 0x03a0, 0x7101, 0xe084\n"
        ".hword 0x6078, 0xe59d, 0x10ff, 0xe3ca\n"
        ".hword 0x9074, 0xe59d, 0x8008, 0xe595\n"
        ".hword 0xa000, 0xe181, 0x0a26, 0xed95\n"
        ".hword 0x0a2a, 0xedd5, 0x1a2e, 0xed95\n"
        ".hword 0x200d, 0xe1a0, 0x1f52, 0xe286\n"
        ".hword 0x0002, 0xe1a0, 0x0a03, 0xec8d\n"
        ".hword 0xbe1d, 0xebfa, 0x1f73, 0xe286\n"
        ".hword 0x1a01, 0xed9d, 0x0f77, 0xe286\n"
        ".hword 0x2a02, 0xecd1, 0x0a02, 0xeddd\n"
        ".hword 0x0a00, 0xed9d, 0x1a75, 0xedd6\n"
        ".hword 0x2a81, 0xee62, 0x4a02, 0xec90\n"
        ".hword 0x3a72, 0xedd6, 0x2a79, 0xed96\n"
        ".hword 0x5a76, 0xed96, 0x1a01, 0xee24\n"
        ".hword 0x1a80, 0xee43, 0x2a00, 0xee05\n"
        ".hword 0x2a20, 0xee43, 0x1aa0, 0xee04\n"
        ".hword 0x0aa1, 0xee72, 0x0a02, 0xee31\n"
        ".hword 0x0a60, 0xeef1, 0x8a80, 0xee80\n"
        ".hword 0x0a10, 0xee18, 0x05fe, 0xe350\n"
        ".hword 0x8a49, 0xceb0, 0x0002, 0xca00\n"
        ".hword 0x8ae8, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x8a68, 0x3eb0, 0x0007, 0xe154\n"
        ".hword 0x0003, 0xea00, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0x0000, 0x2288, 0x0047\n"
        ".hword 0x21e0, 0x0047, 0x6014, 0xe58d\n"
        ".hword 0x8010, 0xe58d, 0x001d, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x1004, 0x1080, 0x1000, 0x03a0\n"
        ".hword 0x6001, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x9f03, 0xebf8, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0010, 0x0a00\n"
        ".hword 0x001c, 0xe596, 0x1164, 0xe595\n"
        ".hword 0x0100, 0xe791, 0x002c, 0xe590\n"
        ".hword 0x0020, 0xe590, 0x80ff, 0xe210\n"
        ".hword 0x0a48, 0x1eb0, 0x0020, 0x0a00\n"
        ".hword 0x0000, 0xe3a0, 0x2000, 0xe1a0\n"
        ".hword 0x500c, 0xe58d, 0x0045, 0xe88d\n"
        ".hword 0x100d, 0xe1a0, 0x30ff, 0xe20a\n"
        ".hword 0x0009, 0xe1a0, 0x2008, 0xe1a0\n"
        ".hword 0x9e30, 0xebf8, 0x4004, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xffe1, 0x1aff\n"
        ".hword 0x0068, 0xe59d, 0xb004, 0xe28b\n"
        ".hword 0x0000, 0xe15b, 0xfeeb, 0x1aff\n"
        ".hword 0x0060, 0xe59d, 0x106c, 0xe59d\n"
        ".hword 0x1000, 0xe580, 0x1070, 0xe59d\n"
        ".hword 0x1004, 0xe580, 0x1074, 0xe59d\n"
        ".hword 0x1008, 0xe580, 0x1078, 0xe59d\n"
        ".hword 0x100c, 0xe580, 0x107c, 0xe59d\n"
        ".hword 0x1010, 0xe580, 0x1080, 0xe59d\n"
        ".hword 0x1014, 0xe580, 0xd02c, 0xe28d\n"
        ".hword 0x8b04, 0xecbd, 0x0ff0, 0xe8bd\n"
        ".hword 0xf014, 0xe49d, 0x0010, 0xe59d\n"
        ".hword 0x1018, 0xe596, 0x3014, 0xe59d\n"
        ".hword 0x20c8, 0xe5b0, 0x0000, 0xe352\n"
        ".hword 0x0002, 0x1080, 0x0000, 0x03a0\n"
        ".hword 0x2003, 0xe1a0, 0x1101, 0xe7b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0000, 0x03a0, 0x101c, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0000, 0x03a0, 0x0004, 0xe280\n"
        ".hword 0x108c, 0xe285, 0x9e99, 0xebf8\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xffc8, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00294ad8, 1336)
extern "C" u32 __h18_lift_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_00294ad8");
extern "C" u32 __h18_lift_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[352];
    _cfg_zero_sp(sp_buf, 352u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 320));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    s[12] = s[0];
    r4 = r0;
    r5 = r1;
    r6 = r2;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    _cfg_wr32(sp + 16u, s[4]); _cfg_wr32(sp + 20u, s[5]);
    _cfg_wr32(sp + 24u, s[6]); _cfg_wr32(sp + 28u, s[7]);
    _cfg_wr32(sp + 32u, s[8]); _cfg_wr32(sp + 36u, s[9]);
    s[0] = r4;
    s[11] = r3;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[31] = s[1];
    s[1] = r5;
    sp = (sp) - (0xc0u);
    r0 = (sp) + (0x148u);
    s[18] = s[2];
    s[2] = r6;
    s[17] = s[3];
    s[21] = 0x3b808081u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = (sp) + (0x150u);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    { u32 _b = r0;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    s[25] = _cfg_rd32(_b + 12u);
    s[26] = _cfg_rd32(_b + 16u);
    s[27] = _cfg_rd32(_b + 20u);
    }
    r0 = 0x0u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[11])));
    s[19] = s[4];
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0xb0u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[10])));
    s[16] = 0x3f800000u;
    _cfg_wr32((sp + 0x10u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0xb8u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0xa0u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x9cu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0xa8u), s[0]);
    s[0] = 0x3c8efa35u;
    s[20] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    s[0] = s[20];
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = s[20];
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x84u), s[0]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[22])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[23])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[24])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[25])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[26])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[27])));
    s[20] = 0x3f4ccccdu;
    s[28] = 0x3f19999au;
    s[29] = 0x3e99999au;
    s[30] = 0x3ecccccdu;
    s[23] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[24] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[25] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[26] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[27] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[21]));
    s[21] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[21]));
    s[22] = 0x3f000000u;
    r2 = 0x0u;
    r1 = (0x294bf8u) + (0x274u);
    r0 = 0x1u;
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = __h18_call_0025bd48(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) | (r5);
    r4 = (r0) | (r6); _cfg_logic_f(r4, N, Z);
    _cfg_wr32((sp + 0x4u), r1);
    if (Z) { goto L_00294f04; }
    s[31] = s[16];
    s[2] = 0x3f6147aeu;
    s[1] = 0x3f6e147bu;
    r0 = (sp) + (0x4u);
    s[3] = s[31];
    s[0] = s[31];
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[3] = s[31];
    s[0] = s[31];
    s[2] = 0x3f63d70au;
    s[1] = 0x3f6e147bu;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[31];
    s[0] = s[31];
    s[2] = 0x3f3ae148u;
    s[1] = 0x3f5eb852u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = 0x3da3d70au;
    s[1] = 0xbcf5c28fu;
    r0 = (r0) + (0x10cu);
    s[2] = 0xbd23d70au;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
L_00294c7c:;
    r2 = 0x0u;
    r1 = (0x294c88u) + (0x214u);
    r0 = 0x1u;
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0025bd48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x18u), r0);
    if (Z) { goto L_00294f6c; }
    s[21] = s[16];
    s[1] = 0x3e0f5c29u;
    s[0] = 0x3e3851ecu;
    r0 = (sp) + (0x18u);
    s[2] = s[1];
    s[3] = s[21];
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[23] = 0x3f4f5c29u;
    s[3] = s[21];
    s[0] = s[21];
    s[1] = s[23];
    s[2] = 0x3f2b851fu;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[21];
    s[1] = s[23];
    s[0] = s[21];
    s[2] = 0x3f1eb852u;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
L_00294cf4:;
    r2 = 0x0u;
    r1 = (0x294d00u) + (0x1c0u);
    r0 = 0x1u;
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0025bd48(r0, r1, r2, r3);
    s[3] = s[16];
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x1cu), r0);
    if (Z) { goto L_00294fc0; }
    r0 = (sp) + (0x1cu);
    s[2] = 0x3e8f5c29u;
    s[1] = 0x3e851eb8u;
    s[0] = 0x3ec28f5cu;
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = 0x3ef5c28fu;
    s[1] = 0x3ed1eb85u;
    s[0] = 0x3f028f5cu;
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
L_00294d64:;
    s[0] = _cfg_rd32((sp + 0x114u));
    r1 = 0x3c23d70au;
    s[20] = s[18];
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    s[0] = _cfg_rd32((sp + 0x118u));
    s[18] = s[17];
    r2 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[0] = _cfg_rd32((sp + 0x11cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[1] = 0x3c23d70au; }
    r1 = (0x294db0u) + (0xecu);
    r0 = 0x1u;
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[4]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[20];
    r1 = 0x0u;
    r0 = __h18_call_0025ccb8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x120u));
    r2 = 0x0u;
    r1 = (0x294df0u) + (0xd0u);
    s[17] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    r0 = 0x1u;
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { s[2] = s[19]; }
    if (Z) { s[1] = s[17]; }
    if (Z) { s[0] = s[20]; }
    r1 = 0x0u;
    if (!Z) { s[2] = 0xc4bb8000u; }
    if (!Z) { s[1] = 0x44bb8000u; }
    if (!Z) { s[0] = 0x0u; }
    r0 = __h18_call_0025ccb8(r0, r1, r2, r3);
    s[0] = s[16];
    s[5] = 0x3f000000u;
    s[4] = 0x49742400u;
    s[3] = 0xc7c35000u;
    r0 = 0x0u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = __h18_call_001a94fc(r0, r1, r2, r3);
    sp = (sp) + (0xc0u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00294f04:;
    s[3] = s[16];
    s[2] = _cfg_rd32((sp + 0xb8u));
    s[1] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_rd32((sp + 0xb0u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = _cfg_rd32((sp + 0xa8u));
    s[1] = _cfg_rd32((sp + 0x9cu));
    s[0] = _cfg_rd32((sp + 0xa0u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((sp + 0x84u));
    r0 = (r0) + (0x10cu);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[31]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    goto L_00294c7c;
L_00294f6c:;
    s[3] = s[16];
    s[2] = s[25];
    s[1] = s[24];
    s[0] = s[23];
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[21];
    s[1] = s[27];
    s[0] = s[26];
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[20];
    s[1] = s[20];
    s[0] = s[20];
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294cf4;
L_00294fc0:;
    s[2] = s[28];
    s[1] = s[28];
    s[0] = s[20];
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025bd1c(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[29];
    s[1] = s[29];
    s[0] = s[30];
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025bcf0(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[22];
    s[1] = s[22];
    s[0] = s[22];
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_0025bcc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00294d64;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003e1b04, 1348)
extern "C" __attribute__((naked)) void func_003e1b04() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff7, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x9002, 0xe1a0, 0x8b04, 0xed2d\n"
        ".hword 0xd060, 0xe24d, 0x1008, 0xe590\n"
        ".hword 0x0008, 0xe591, 0x2014, 0xe5b0\n"
        ".hword 0x0000, 0xe352, 0x0002, 0x1080\n"
        ".hword 0x0000, 0x03a0, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x0a00, 0x0209, 0xe080\n"
        ".hword 0x2028, 0xe5b0, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x03a0, 0x0002, 0x1080\n"
        ".hword 0x1010, 0xe591, 0x000c, 0xe590\n"
        ".hword 0x0100, 0xe081, 0x1014, 0xe594\n"
        ".hword 0x6000, 0xe590, 0x0018, 0xe594\n"
        ".hword 0x0000, 0xe356, 0x0001, 0xe040\n"
        ".hword 0x1004, 0x15d6, 0x0000, 0x1351\n"
        ".hword 0x0071, 0x0a00, 0x1040, 0xe5d4\n"
        ".hword 0xb39c, 0xe59f, 0xa39c, 0xe59f\n"
        ".hword 0x8ae3, 0xeddf, 0x8ae3, 0xed9f\n"
        ".hword 0x0000, 0xe351, 0x0096, 0x0a00\n"
        ".hword 0x8000, 0xe3a0, 0x0140, 0xe158\n"
        ".hword 0x7008, 0xe1a0, 0x5008, 0xe1a0\n"
        ".hword 0x0106, 0xaa00, 0x0014, 0xe594\n"
        ".hword 0x0105, 0xe790, 0x0000, 0xe350\n"
        ".hword 0x0010, 0x0a00, 0x1024, 0xe594\n"
        ".hword 0x1105, 0xe081, 0x9a00, 0xed91\n"
        ".hword 0x0ac9, 0xeeb0, 0x1a10, 0xee10\n"
        ".hword 0x000b, 0xe151, 0x0009, 0xda00\n"
        ".hword 0x1000, 0xe590, 0x201c, 0xe591\n"
        ".hword 0x1009, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x8a89, 0xee78, 0x0014, 0xe594\n"
        ".hword 0x7001, 0xe287, 0x8105, 0xe790\n"
        ".hword 0x01d4, 0xe1c4, 0x5001, 0xe285\n"
        ".hword 0x0000, 0xe041, 0x0140, 0xe155\n"
        ".hword 0xffe5, 0xbaff, 0x0000, 0xe357\n"
        ".hword 0x00ea, 0x0a00, 0x0001, 0xe357\n"
        ".hword 0x0058, 0x0a00, 0x0ac8, 0xee38\n"
        ".hword 0x0ac0, 0xeeb0, 0x0a10, 0xee10\n"
        ".hword 0x000b, 0xe150, 0x0005, 0xda00\n"
        ".hword 0x0ae8, 0xeeb0, 0x0a10, 0xee10\n"
        ".hword 0x000b, 0xe150, 0x0001, 0xda00\n"
        ".hword 0x0a28, 0xee88, 0x8a40, 0xeeb0\n"
        ".hword 0x7074, 0xe59d, 0x0101, 0xe3a0\n"
        ".hword 0x1004, 0xe597, 0x0001, 0xe1d0\n"
        ".hword 0x0101, 0xe381, 0x0004, 0xe587\n"
        ".hword 0x0000, 0xe3a0, 0x000c, 0xe58d\n"
        ".hword 0xa008, 0xe58d, 0x1018, 0xe594\n"
        ".hword 0x2014, 0xe594, 0xa000, 0xe1a0\n"
        ".hword 0x8001, 0x03a0, 0x1002, 0xe041\n"
        ".hword 0x8000, 0x13a0, 0x0000, 0xe3e0\n"
        ".hword 0x5141, 0xe090, 0x0027, 0x4a00\n"
        ".hword 0x0014, 0xe594, 0x0105, 0xe790\n"
        ".hword 0x0000, 0xe350, 0x0021, 0x0a00\n"
        ".hword 0x0024, 0xe594, 0x0105, 0xe080\n"
        ".hword 0x0a00, 0xed90, 0x0a08, 0xee20\n"
        ".hword 0x0a01, 0xed8d, 0x0ac0, 0xeeb0\n"
        ".hword 0x0a10, 0xee10, 0x000b, 0xe150\n"
        ".hword 0x0018, 0xda00, 0x000c, 0xe59d\n"
        ".hword 0x0000, 0xe358, 0x2009, 0xe1a0\n"
        ".hword 0x0101, 0x1380, 0x0101, 0x03c0\n"
        ".hword 0x000c, 0xe58d, 0x0014, 0xe594\n"
        ".hword 0x0105, 0xe790, 0x1000, 0xe590\n"
        ".hword 0x3018, 0xe591, 0x1008, 0xe28d\n"
        ".hword 0xff33, 0xe12f, 0x3000, 0xe1b0\n"
        ".hword 0x000a, 0x0a00, 0x0004, 0xe28d\n"
        ".hword 0x0000, 0xe58d, 0x0000, 0xe596\n"
        ".hword 0xa001, 0xe3a0, 0x2050, 0xe28d\n"
        ".hword 0x1007, 0xe1a0, 0xc008, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff3c, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x5001, 0xe255, 0xffd7, 0x5aff\n"
        ".hword 0x0000, 0xe358, 0x001e, 0x1a00\n"
        ".hword 0x001a, 0xea00, 0x1000, 0xe3e0\n"
        ".hword 0x5140, 0xe091, 0x009d, 0x4a00\n"
        ".hword 0x0014, 0xe594, 0x0105, 0xe790\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x2009, 0xe1a0\n"
        ".hword 0x3018, 0xe591, 0x1074, 0xe59d\n"
        ".hword 0xff33, 0xe12f, 0x0000, 0xe350\n"
        ".hword 0x0008, 0x1a00, 0x5001, 0xe255\n"
        ".hword 0xfff2, 0x5aff, 0x008f, 0xea00\n"
        ".hword 0x0000, 0xe598, 0x1074, 0xe59d\n"
        ".hword 0x2009, 0xe1a0, 0x3018, 0xe590\n"
        ".hword 0x0008, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0xd060, 0xe28d, 0x8b04, 0xecbd\n"
        ".hword 0xd00c, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x0004, 0xe597, 0x0101, 0xe3c0\n"
        ".hword 0x0004, 0xe587, 0x0000, 0xe35a\n"
        ".hword 0x0080, 0x0a00, 0x0000, 0xe358\n"
        ".hword 0x0096, 0x1a00, 0x0005, 0xe5d6\n"
        ".hword 0x0000, 0xe350, 0x0093, 0x0a00\n"
        ".hword 0x0000, 0xe596, 0x2050, 0xe28d\n"
        ".hword 0x1007, 0xe1a0, 0x300c, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x008c, 0xea00, 0x5000, 0xe3a0\n"
        ".hword 0x0140, 0xe155, 0x0071, 0xaa00\n"
        ".hword 0x0014, 0xe594, 0x0105, 0xe790\n"
        ".hword 0x0000, 0xe350, 0x0067, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x201c, 0xe591\n"
        ".hword 0x1009, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0061, 0x0a00\n"
        ".hword 0x0041, 0xe5d4, 0x0000, 0xe350\n"
        ".hword 0x0042, 0x15d4, 0x0000, 0x1350\n"
        ".hword 0x002b, 0x0a00, 0x1024, 0xe284\n"
        ".hword 0x0000, 0xe3a0, 0x000a, 0xe891\n"
        ".hword 0x1001, 0xe043, 0x0141, 0xe150\n"
        ".hword 0x0007, 0xaa00, 0x2024, 0xe594\n"
        ".hword 0x3002, 0xe043, 0xc100, 0xe082\n"
        ".hword 0x0001, 0xe280, 0x0a00, 0xed9c\n"
        ".hword 0x0143, 0xe150, 0x8a28, 0xee70\n"
        ".hword 0xfff9, 0xbaff, 0x0ac8, 0xee38\n"
        ".hword 0x0ac0, 0xeeb0, 0x0a10, 0xee10\n"
        ".hword 0x000b, 0xe150, 0x0005, 0xda00\n"
        ".hword 0x0ae8, 0xeeb0, 0x0a10, 0xee10\n"
        ".hword 0x000b, 0xe150, 0x0001, 0xda00\n"
        ".hword 0x0a28, 0xee88, 0x8a40, 0xeeb0\n"
        ".hword 0x0000, 0xe3a0, 0x0141, 0xe150\n"
        ".hword 0x000d, 0xaa00, 0x3024, 0xe594\n"
        ".hword 0x1000, 0xe1a0, 0x2034, 0xe594\n"
        ".hword 0x3101, 0xe083, 0x0001, 0xe280\n"
        ".hword 0x0a00, 0xed93, 0x1101, 0xe082\n"
        ".hword 0x0a08, 0xee20, 0x0a00, 0xed81\n"
        ".hword 0x1028, 0xe594, 0x2024, 0xe594\n"
        ".hword 0x1002, 0xe041, 0x0141, 0xe150\n"
        ".hword 0xfff1, 0xbaff, 0x0000, 0xe3a0\n"
        ".hword 0x0041, 0xe5c4, 0x7074, 0xe59d\n"
        ".hword 0x1101, 0xe3a0, 0x0004, 0xe597\n"
        ".hword 0x1000, 0xe1d1, 0x0101, 0xe380\n"
        ".hword 0x0004, 0xe587, 0x0000, 0xe3a0\n"
        ".hword 0x000c, 0xe58d, 0x8001, 0x03a0\n"
        ".hword 0x8000, 0x13a0, 0x0000, 0xe3e0\n"
        ".hword 0x0003, 0xea00, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x3f80, 0x126f, 0x3a83\n"
        ".hword 0x1bb8, 0x0042, 0xa008, 0xe58d\n"
        ".hword 0x1018, 0xe594, 0x2014, 0xe594\n"
        ".hword 0x1002, 0xe041, 0x5141, 0xe080\n"
        ".hword 0x0000, 0xe355, 0xa004, 0xa28d\n"
        ".hword 0x0034, 0xba00, 0x0034, 0xe594\n"
        ".hword 0x0105, 0xe080, 0x0a00, 0xed90\n"
        ".hword 0x0a01, 0xed8d, 0x0ac0, 0xeeb0\n"
        ".hword 0x0a10, 0xee10, 0x000b, 0xe150\n"
        ".hword 0x002a, 0xda00, 0x000c, 0xe59d\n"
        ".hword 0x0000, 0xe358, 0x0101, 0x1380\n"
        ".hword 0x0101, 0x03c0, 0x000c, 0xe58d\n"
        ".hword 0x0014, 0xe594, 0x0105, 0xe790\n"
        ".hword 0x0000, 0xe350, 0x000f, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x2009, 0xe1a0\n"
        ".hword 0x3018, 0xe591, 0x1008, 0xe28d\n"
        ".hword 0xff33, 0xe12f, 0x3000, 0xe1b0\n"
        ".hword 0x0011, 0x1a00, 0x0007, 0xea00\n"
        ".hword 0x0018, 0xe594, 0x1014, 0xe594\n"
        ".hword 0x5001, 0xe285, 0x0001, 0xe040\n"
        ".hword 0x0140, 0xe155, 0xff8d, 0xbaff\n"
        ".hword 0x0000, 0xe3a0, 0xff73, 0xeaff\n"
        ".hword 0x1008, 0xe594, 0x0006, 0xe1a0\n"
        ".hword 0x1054, 0xe591, 0x2109, 0xe791\n"
        ".hword 0x1000, 0xe596, 0x3018, 0xe591\n"
        ".hword 0x1008, 0xe28d, 0xff33, 0xe12f\n"
        ".hword 0x3008, 0xe28d, 0xa000, 0xe58d\n"
        ".hword 0x0000, 0xe596, 0x2050, 0xe28d\n"
        ".hword 0x1007, 0xe1a0, 0xc008, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff3c, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x5001, 0xe255, 0xffca, 0x5aff\n"
        ".hword 0x0000, 0xe358, 0x0001, 0x0a00\n"
        ".hword 0x0007, 0xe1a0, 0xff5b, 0xeaff\n"
        ".hword 0x0004, 0xe597, 0x0101, 0xe3c0\n"
        ".hword 0x0004, 0xe587, 0x0005, 0xe5d6\n"
        ".hword 0x0000, 0xe350, 0xff63, 0x1aff\n"
        ".hword 0xfff6, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x003e7e50, 1392)
extern "C" u32 __h18_lift_003e7e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7e50");
extern "C" u32 __h18_lift_003e7e50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0xc8u));
    r2 = r1;
    r1 = r0;
    r0 = r3;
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
    sp = (sp) - (0xcu);
    r4 = (r1) + (0x1cu);
    r10 = r2;
    r11 = r1;
    r8 = r0;
    r2 = _cfg_rd32((r11 + 0xc0u));
    r0 = 0x0u;
    r9 = r0;
    _cfg_wr32((sp + 0x4u), r2);
    r3 = _cfg_rd32((r4 + 0x4u));
    r1 = r0;
    r6 = 0x1u;
    r2 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r2);
    r5 = _cfg_rd8(r3);
    (void)_cfg_sub_f(r5, 0xa2u, N, Z, C, V);
    if (Z) { goto L_003e7ec8; }
L_003e7eac:;
    (void)_cfg_sub_f(r5, 0xa3u, N, Z, C, V);
    if (Z) { goto L_003e7ee8; }
    (void)_cfg_sub_f(r5, 0xa4u, N, Z, C, V);
    if (Z) { goto L_003e7f00; }
    (void)_cfg_sub_f(r5, 0xa5u, N, Z, C, V);
    if (Z) { goto L_003e7f18; }
    goto L_003e7f2c;
L_003e7ec8:;
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    r5 = _cfg_rd8(r2);
    r2 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    if (Z) { r6 = 0x0u; }
    goto L_003e7eac;
L_003e7ee8:;
    r2 = _cfg_rd32((r4 + 0x4u));
    r9 = 0x2u;
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    r5 = _cfg_rd8(r2);
    goto L_003e7f2c;
L_003e7f00:;
    r2 = _cfg_rd32((r4 + 0x4u));
    r9 = 0x4u;
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    r5 = _cfg_rd8(r2);
    goto L_003e7f2c;
L_003e7f18:;
    r2 = _cfg_rd32((r4 + 0x4u));
    r9 = 0x5u;
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    r5 = _cfg_rd8(r2);
L_003e7f2c:;
    (void)_cfg_sub_f(r5, 0xa0u, N, Z, C, V);
    if (Z) { goto L_003e7f40; }
    (void)_cfg_sub_f(r5, 0xa1u, N, Z, C, V);
    if (Z) { goto L_003e7f58; }
    goto L_003e7f70;
L_003e7f40:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r5 = _cfg_rd8(r0);
    r0 = 0x4u;
    goto L_003e7f6c;
L_003e7f58:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r5 = _cfg_rd8(r0);
    r0 = 0x5u;
L_003e7f6c:;
    r1 = 0x1u;
L_003e7f70:;
    _cfg_logic_f((r5) & (0x80u), N, Z);
    if (Z) { goto L_003e7fb8; }
    r2 = (r5) & (0xf0u);
    r10 = 0x0u;
    r2 = _cfg_asr32(r2, 4u);
    r2 = (r2) - (0x8u);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r7 = r10;
    if (!C) { switch (r2) { case 0u: goto L_003e8064; case 1u: goto L_003e8258; case 2u: goto L_003e8328; case 3u: goto L_003e81f4; case 4u: goto L_003e81f4; case 5u: goto L_003e81f4; case 6u: goto L_003e8284; case 7u: goto L_003e82b4; default: break; } }
    goto L_003e8328;
L_003e7fb8:;
    r2 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    r9 = _cfg_rd8(r2);
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x6cu));
    r7 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r1) + (r5);
    if (Z) { goto L_003e8328; }
    r1 = _cfg_rd8((r4 + 0x2cu));
    { s32 _sv = static_cast<s32>(r0); r2 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e8044; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8044; }
    r0 = _cfg_rd8s((r4 + 0xau));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = (~(0x0u)); }
    if (!Z && (N == V)) { r1 = r7; }
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32(r8);
    r3 = r9;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0xcu));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_003e8044:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8328; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    _cfg_wr32((r4 + 0x28u), r7);
    if (Z) { _cfg_wr8((r4 + 0x2eu), r0); }
    goto L_003e8328;
L_003e8064:;
    (void)_cfg_sub_f(r5, 0x88u, N, Z, C, V);
    if (Z) { goto L_003e8110; }
    if (N == V) { goto L_003e8084; }
    (void)_cfg_sub_f(r5, 0x80u, N, Z, C, V);
    if (Z) { goto L_003e8098; }
    (void)_cfg_sub_f(r5, 0x81u, N, Z, C, V);
    if (!Z) { goto L_003e8328; }
    goto L_003e80c4;
L_003e8084:;
    (void)_cfg_sub_f(r5, 0x89u, N, Z, C, V);
    if (Z) { goto L_003e8174; }
    (void)_cfg_sub_f(r5, 0x8au, N, Z, C, V);
    if (!Z) { goto L_003e8328; }
    goto L_003e81b4;
L_003e8098:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x28u), r0); }
    goto L_003e8328;
L_003e80c4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r3 = r0;
    if (Z) { goto L_003e8328; }
L_003e80f0:;
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r8);
    r2 = r5;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_003e8328;
L_003e8110:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r3 = _cfg_rd8(r0);
    r0 = (r0 + 0x2u);
    _cfg_wr32((r4 + 0x4u), r0);
    r1 = _cfg_rd8(r1);
    r2 = (r1 << 8u);
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd8(r0);
    r0 = (r0) | (r2);
    r2 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r2);
    r1 = _cfg_rd8(r1);
    r0 = (r1) | ((r0 << 8u));
    if (Z) { goto L_003e8328; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r8);
    r2 = r5;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_003e8328;
L_003e8174:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    r1 = _cfg_rd8(r1);
    r2 = (r1 << 8u);
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd8(r0);
    r0 = (r0) | (r2);
    r2 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r2);
    r1 = _cfg_rd8(r1);
    r3 = (r1) | ((r0 << 8u));
    if (!Z) { goto L_003e80f0; }
    goto L_003e8328;
L_003e81b4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r0 = _cfg_rd8(r0);
    r2 = (r0 << 8u);
    r0 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    r1 = _cfg_rd8(r1);
    r1 = (r1) | (r2);
    r2 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r2);
    r0 = _cfg_rd8(r0);
    r3 = (r0) | ((r1 << 8u));
    if (!Z) { goto L_003e80f0; }
    goto L_003e8328;
L_003e81f4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r10 = (r0) & (0xffu);
    if (Z) { goto L_003e823c; }
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    r7 = r0;
L_003e823c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8328; }
    (void)_cfg_sub_f(r5, 0xc3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0xc4u, N, Z, C, V); }
    if (!Z) { r3 = r10; }
    if (Z) { r3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r10))); }
    goto L_003e80f0;
L_003e8258:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8328; }
L_003e8260:;
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r8);
    r3 = r10;
    r2 = r5;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_003e8328;
L_003e8284:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8328; }
    goto L_003e80f0;
L_003e82b4:;
    (void)_cfg_sub_f(r5, 0xf0u, N, Z, C, V);
    if (Z) { goto L_003e82f4; }
    (void)_cfg_sub_f(r5, 0xfeu, N, Z, C, V);
    if (Z) { goto L_003e82d0; }
    (void)_cfg_sub_f(r5, 0xffu, N, Z, C, V);
    if (!Z) { goto L_003e8320; }
    goto L_003e82e4;
L_003e82d0:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_003e8328;
L_003e82e4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_003e832c; }
    goto L_003e8328;
L_003e82f4:;
    r3 = _cfg_rd32((r4 + 0x4u));
    r2 = (r3) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r2);
    r9 = _cfg_rd8(r3);
    r3 = (r9) & (0xf0u);
    (void)_cfg_sub_f(r3, 0x80u, N, Z, C, V);
    if (Z) { goto L_003e8364; }
    (void)_cfg_sub_f(r3, 0x90u, N, Z, C, V);
    if (Z) { goto L_003e8364; }
    (void)_cfg_sub_f(r3, 0xe0u, N, Z, C, V);
    if (Z) { goto L_003e8334; }
L_003e8320:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e8260; }
L_003e8328:;
    r0 = 0x0u;
L_003e832c:;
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
L_003e8334:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    r10 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e839c; }
    goto L_003e8328;
L_003e8364:;
    r3 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r10 = _cfg_rd8(r2);
    if (Z) { r0 = 0x2u; }
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = r11;
    r1 = (r4) + (0x4u);
    r0 = r8;
    r0 = __h18_call_00225e50(r0, r1, r2, r3);
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e8328; }
L_003e839c:;
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r8);
    r2 = (r9) + (0xf000u);
    r3 = r10;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_003e8260;
    return r0;
};

// DECOMP_FUNC(0x003e4904, 1452)
extern "C" u32 __h18_lift_003e4904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4904");
extern "C" u32 __h18_lift_003e4904(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = r0;
    r7 = r3;
    r4 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x28u);
    s[16] = s[0];
    r0 = _cfg_rd32((sp + 0x58u));
    r6 = _cfg_rd32(r2);
    r10 = 0x380000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r8 + 0x5bu));
    r9 = 0x0u;
    if (Z) { goto L_003e4bcc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { { u32 _b = r7; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); } }
    if (!Z) { { u32 _b = sp; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r1); _cfg_wr32(_b + 8u, r2); } }
    if (!Z) { goto L_003e4a00; }
    _cfg_logic_f((r6) & (0x10000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32(r7); }
    if (!Z) { goto L_003e4984; }
    s[0] = s[16];
    _cfg_logic_f((r6) & (0x40u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { goto L_003e4984; }
    r1 = _cfg_rd32((r2 + 0xcu));
    r0 = (r2) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4984:;
    _cfg_logic_f((r6) & (0x20000u), N, Z);
    _cfg_wr32(sp, s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x4u)); }
    if (!Z) { goto L_003e49c0; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { goto L_003e49c0; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e49c0:;
    _cfg_logic_f((r6) & (0x40000u), N, Z);
    _cfg_wr32((sp + 0x4u), s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x8u)); }
    if (!Z) { goto L_003e49fc; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { goto L_003e49fc; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e49fc:;
    _cfg_wr32((sp + 0x8u), s[0]);
L_003e4a00:;
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4a20; }
    r0 = (r7) + (0xcu);
    r3 = (sp) + (0xcu);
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
    goto L_003e4ad4;
L_003e4a20:;
    _cfg_logic_f((r6) & (0x80000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0xcu)); }
    if (!Z) { goto L_003e4a58; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x18u)); }
    if (!Z) { goto L_003e4a58; }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r4) + (0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4a58:;
    _cfg_logic_f((r6) & (0x100000u), N, Z);
    _cfg_wr32((sp + 0xcu), s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x10u)); }
    if (!Z) { goto L_003e4a94; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { goto L_003e4a94; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r4) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4a94:;
    _cfg_logic_f((r6) & (0x200000u), N, Z);
    _cfg_wr32((sp + 0x10u), s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x14u)); }
    if (!Z) { goto L_003e4ad0; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x20u)); }
    if (!Z) { goto L_003e4ad0; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r4) + (0x20u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4ad0:;
    _cfg_wr32((sp + 0x14u), s[0]);
L_003e4ad4:;
    r0 = _cfg_rd8((r8 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4af4; }
    r7 = (r7) + (0x18u);
    r3 = (sp) + (0x18u);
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
    goto L_003e4ba4;
L_003e4af4:;
    _cfg_logic_f((r6) & (0x800000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x18u)); }
    if (!Z) { goto L_003e4b2c; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x28u)); }
    if (!Z) { goto L_003e4b2c; }
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = (r4) + (0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4b2c:;
    _cfg_logic_f((r6) & (0x1000000u), N, Z);
    _cfg_wr32((sp + 0x18u), s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x1cu)); }
    if (!Z) { goto L_003e4b68; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { goto L_003e4b68; }
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4b68:;
    _cfg_logic_f((r6) & (0x2000000u), N, Z);
    _cfg_wr32((sp + 0x1cu), s[0]);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x20u)); }
    if (!Z) { goto L_003e4ba0; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x30u)); }
    if (!Z) { goto L_003e4ba0; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r4 = (r4 + 0x30u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r0) + (r4); }
    r0 = r9;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4ba0:;
    _cfg_wr32((sp + 0x20u), s[0]);
L_003e4ba4:;
    { u32 _b = sp;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = (r5) + (0x30u);
    r0 = r5;
    r1 = (sp) + (0xcu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (sp) + (0x18u);
    r0 = __h18_call_002364e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x3cu));
    /* nop */
    goto L_003e4e0c;
L_003e4bcc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e4c78; }
    _cfg_logic_f((r6) & (0x10000u), N, Z);
    if (!Z) { goto L_003e4c08; }
    s[0] = s[16];
    _cfg_logic_f((r6) & (0x40u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { goto L_003e4c04; }
    r1 = _cfg_rd32((r2 + 0xcu));
    r0 = (r2) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4c04:;
    _cfg_wr32((r5 + 0x30u), s[0]);
L_003e4c08:;
    _cfg_logic_f((r6) & (0x20000u), N, Z);
    if (!Z) { goto L_003e4c40; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { goto L_003e4c3c; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4c3c:;
    _cfg_wr32((r5 + 0x34u), s[0]);
L_003e4c40:;
    _cfg_logic_f((r6) & (0x40000u), N, Z);
    if (!Z) { goto L_003e4c78; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { goto L_003e4c74; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4c74:;
    _cfg_wr32((r5 + 0x38u), s[0]);
L_003e4c78:;
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e4d50; }
    r0 = (r10) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4d50; }
    _cfg_logic_f((r6) & (0x80000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0xcu)); }
    if (!Z) { goto L_003e4cc4; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x18u)); }
    if (!Z) { goto L_003e4cc4; }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r4) + (0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4cc4:;
    s[18] = s[0];
    _cfg_logic_f((r6) & (0x100000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x10u)); }
    if (!Z) { goto L_003e4d00; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { goto L_003e4d00; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r4) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4d00:;
    s[17] = s[0];
    _cfg_logic_f((r6) & (0x200000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r7 + 0x14u)); }
    if (!Z) { goto L_003e4d3c; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x20u)); }
    if (!Z) { goto L_003e4d3c; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r4) + (0x20u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4d3c:;
    s[2] = s[0];
    s[1] = s[17];
    s[0] = s[18];
    r0 = r5;
    r0 = __h18_call_0024c1cc(r0, r1, r2, r3);
L_003e4d50:;
    r0 = _cfg_rd8((r8 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e4e00; }
    _cfg_logic_f((r6) & (0x800000u), N, Z);
    if (!Z) { goto L_003e4d94; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x28u)); }
    if (!Z) { goto L_003e4d90; }
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = (r4) + (0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4d90:;
    _cfg_wr32((r5 + 0xcu), s[0]);
L_003e4d94:;
    _cfg_logic_f((r6) & (0x1000000u), N, Z);
    if (!Z) { goto L_003e4dcc; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { goto L_003e4dc8; }
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4dc8:;
    _cfg_wr32((r5 + 0x1cu), s[0]);
L_003e4dcc:;
    _cfg_logic_f((r6) & (0x2000000u), N, Z);
    if (!Z) { goto L_003e4e00; }
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x30u)); }
    if (!Z) { goto L_003e4dfc; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r4 = (r4 + 0x30u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r0) + (r4); }
    r0 = r9;
    r0 = __h18_call_00235794(r0, r1, r2, r3);
L_003e4dfc:;
    _cfg_wr32((r5 + 0x2cu), s[0]);
L_003e4e00:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r5 + 0x3cu), r0);
L_003e4e0c:;
    r0 = (r0) & ~(0x40000000u);
    _cfg_wr32((r5 + 0x3cu), r0);
    r1 = _cfg_rd8((r8 + 0x5bu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) | (0x8u); }
    if (Z) { r0 = (r0) & ~(0x8u); }
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x3cu));
    if (!Z) { r0 = (r0) | (0x10u); }
    if (Z) { r0 = (r0) & ~(0x10u); }
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = _cfg_rd8((r8 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x3cu));
    if (!Z) { r0 = (r0) | (0x4u); }
    if (Z) { r0 = (r0) & ~(0x4u); }
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = (r10) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4e6c; }
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) & ~(0x80u);
    _cfg_wr32((r5 + 0x3cu), r0);
L_003e4e6c:;
    r0 = 0x3800000u;
    r0 = (r0) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4e84; }
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) & ~(0x100u);
    _cfg_wr32((r5 + 0x3cu), r0);
L_003e4e84:;
    r0 = 0x70000u;
    r0 = (r0) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4e9c; }
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) & ~(0x200u);
    _cfg_wr32((r5 + 0x3cu), r0);
L_003e4e9c:;
    sp = (sp) + (0x28u);
    r0 = r5;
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
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00236420(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003b7d78, 1536)
extern "C" u32 __h18_lift_003b7d78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b7d78");
extern "C" u32 __h18_lift_003b7d78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = r0;
    r4 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
L_003b7d8c:;
    r1 = r4;
    r0 = 0x28u;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003b7d8c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_00294568(r0, r1, r2, r3);
    r4 = 0x0u;
L_003b7dbc:;
    r0 = (r6) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003b7de0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x46u));
    r1 = 0x1u;
    r0 = __h18_call_00294568(r0, r1, r2, r3);
L_003b7de0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003b7dbc; }
    r0 = 0x14u;
    r0 = __h18_call_0033c7f0(r0, r1, r2, r3);
    r0 = 0x25u;
    /* nop/hint */
    r0 = __h18_call_0033c7f0(r0, r1, r2, r3);
    r1 = (r5) + (0x3400u);
    r1 = (r1) + (0x164u);
    r9 = 0x0u;
    r4 = (r5) + (0x3400u);
    r0 = 0x3568u;
    r4 = (r4) + (0x16cu);
    r6 = (r5) + (0x3000u);
    r6 = (r6) + (0x570u);
    _cfg_wr32(r1, r9);
    _cfg_wr32(r4, r9);
    _cfg_wr32(r6, r9);
    _cfg_wr32((r0 + r5), r9);
    r0 = 0x405e94u;
    r2 = r9;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x405e7cu;
    r2 = 0x0u;
    r1 = r4;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x405e68u;
    r2 = 0x0u;
    r1 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = (r5) + (0x3400u);
    r1 = 0x64u;
    r0 = (r0) + (0x1b4u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r5) + (0x3400u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((r0 + 0x218u), r9);
    _cfg_wr32((r0 + 0x21cu), r9);
    _cfg_wr32((r0 + 0x220u), r9);
    _cfg_wr32((r0 + 0x224u), r9);
    _cfg_wr32((r0 + 0x228u), r9);
    _cfg_wr32((r0 + 0x22cu), r9);
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = (r5) + (0x3600u);
    r3 = (r5) + (0xcf00u);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x230u), r9);
    _cfg_wr32((r0 + 0x234u), r9);
    _cfg_wr32((r0 + 0x238u), r9);
    _cfg_wr32((r0 + 0x23cu), r9);
    _cfg_wr32((r0 + 0x240u), r9);
    _cfg_wr32((r0 + 0x244u), r9);
    r0 = 0x3650u;
    _cfg_wr32((r1 + 0x48u), r9);
    _cfg_wr16((r1 + 0x4cu), r9);
    r1 = (~(0x0u));
    _cfg_wr32((r0 + r5), r9);
    r0 = r2;
    _cfg_wr16((r3 + 0x96u), r1);
L_003b7ed0:;
    r12 = (r5) + ((r2 << 1u));
    r2 = (r2) + (0x1u);
    r12 = (r12) + (0xcf00u);
    r4 = (r5) + ((r2 << 1u));
    r4 = (r4) + (0xcf00u);
    r0 = (r0) + (0x2u);
    _cfg_wr16((r12 + 0x96u), r1);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr16((r4 + 0x96u), r1);
    if (N != V) { goto L_003b7ed0; }
    r2 = 0xcf78u;
    r0 = 0xd640u;
    _cfg_wr16((r3 + 0xcau), r9);
    _cfg_wr32((r2 + r5), r9);
    r1 = (r0) | (_cfg_asr32(r0, 15u));
    _cfg_wr8((r0 + r5), r9);
    r12 = (r0) + (0x2u);
    _cfg_wr8((r1 + r5), r9);
    r0 = r5;
    _cfg_wr8((r12 + r5), r9);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r6 = 0x405b3cu;
    r12 = 0x32cu;
    r4 = 0x1cu;
    r3 = (r6) - (0x1cu);
    r2 = 0x6cu;
    r1 = (r6) - (0x88u);
    r0 = 0xa8u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r12);
    }
    r2 = 0x48u;
    r3 = (r6) - (0x130u);
    r1 = (r6) - (0x178u);
    r0 = r5;
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r7 = 0x1u;
    r3 = r5;
    s[0] = s[16];
    r2 = 0x0u;
    r1 = 0x28u;
    r0 = (r5) + (0x20u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = 0x0u;
L_003b7f94:;
    s[0] = s[16];
    r0 = ((r4 << 3u)) - (r4);
    r3 = r5;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x0u;
    r6 = (r5) + ((r0 << 2u));
    r0 = (r6) + (0xacu);
    r1 = 0x28u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0xacu);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003b7f94; }
    s[0] = s[16];
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x28u;
    r0 = (r5) + (0x3f4u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r5) + (0x3f4u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x28u;
    r0 = (r5) + (0x480u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r5) + (0x480u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x10cu);
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x28u;
    r4 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x198u);
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x28u;
    r4 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r6 = 0x65u;
    r0 = (r0) + (0x224u);
    r3 = r5;
    r2 = 0x3e8u;
    r1 = 0x28u;
    r4 = r0;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002eb72c(r0, r1, r2, r3);
    s[0] = s[16];
    r3 = r5;
    r2 = 0x3e8u;
    r1 = 0x28u;
    r0 = (r5) + (0x6b0u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x33cu);
    r3 = r5;
    r2 = 0x3e8u;
    r1 = 0x28u;
    r4 = r0;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = 0x0u;
L_003b8118:;
    s[0] = s[16];
    r0 = ((r4 << 3u)) - (r4);
    r3 = r5;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x0u;
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x400u);
    r6 = (r6) + (0x3c8u);
    r1 = 0x28u;
    r0 = r6;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_003b8118; }
    r4 = 0x0u;
    r7 = 0xc9u;
L_003b8168:;
    r1 = (r5) + ((r4 << 3u));
    r6 = (r1) + (0xd000u);
    r2 = (r5) + ((r4 << 1u));
    r2 = (r2) + (0xd400u);
    r3 = 0x0u;
    r6 = (r6) + (0x2d8u);
    r12 = r3;
    _cfg_wr16((r2 + 0x68u), r9);
    r0 = (r5) + (r4);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r0) + (0xd400u);
    r1 = (r1) + (0xfeu);
    r0 = (r0) + (0xd500u);
    _cfg_wr16((r2 + 0x9au), r9);
    r0 = (r0) + (0x17u);
    _cfg_wr8(r1, r9);
    _cfg_wr8(r0, r9);
    r0 = ((r4 << 3u)) - (r4);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r3 = r5;
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x1c00u);
    r6 = (r6) + (0x3d8u);
    r2 = 0x1au;
    r1 = 0x28u;
    r0 = r6;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r6;
    _cfg_wr16((r0 + 0x3au), r1);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x19u, N, Z, C, V);
    if (N != V) { goto L_003b8168; }
    r11 = 0x80cu;
    r8 = 0x0u;
    r10 = 0x97u;
L_003b8200:;
    r4 = 0x0u;
    r7 = ((r8 << 3u)) - (r8);
L_003b8208:;
    r0 = (r7) + (r4);
    r0 = (r0) + (0x1eu);
    s[0] = s[16];
    r0 = ((r0 << 3u)) - (r0);
    r3 = r5;
    r0 = (r0) + ((r0 << 2u));
    r2 = r11;
    r6 = (r5) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0xdu;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0x1u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (N != V) { goto L_003b8208; }
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003b8200; }
    r8 = 0x6au;
    s[17] = 0x0u;
    r4 = 0x0u;
    r10 = 0xf1u;
    r11 = (r8) + (0xafu);
L_003b8270:;
    r0 = ((r4 << 3u)) - (r4);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r3 = r5;
    r6 = (r5) + ((r0 << 2u));
    r7 = (r6) + (0x2c00u);
    r7 = (r7) + (0x184u);
    r2 = 0x3eu;
    r1 = 0x28u;
    r0 = r7;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = r7;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r6 = (r6) + (0x3000u);
    s[0] = s[17];
    r6 = (r6) + (0x158u);
    r3 = r5;
    r2 = r11;
    r1 = 0x28u;
    r0 = r6;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x9u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r6;
    _cfg_wr16((r0 + 0x3au), r1);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003b8270; }
    goto L_003b8324;
L_003b8324:;
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r0 + 0x148u), r9);
    _cfg_wr32((r0 + 0x14cu), r9);
    _cfg_wr32((r0 + 0x150u), r9);
    _cfg_wr32((r0 + 0x154u), r9);
    _cfg_wr32((r0 + 0x158u), r9);
    _cfg_wr32((r0 + 0x15cu), r9);
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00292f44(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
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
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0028d974(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0036da94, 1548)
extern "C" u32 __h18_lift_0036da94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036da94");
extern "C" u32 __h18_lift_0036da94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r6 = _cfg_rd32(_a); r0 = _wb; }
    r4 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (Z) { goto L_0036db68; }
    r7 = (r4) - (r6);
    r1 = r4;
    r2 = _cfg_asr32(r7, 4u);
    r0 = r6;
    r0 = __h18_call_003fccc4(r0, r1, r2, r3);
    r0 = 0x10u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r7, 4u), N, Z, C, V);
    if (N == V) { goto L_0036db5c; }
    r1 = (r6) + (0x100u);
    r0 = r6;
    r0 = __h18_call_00236240(r0, r1, r2, r3);
    r12 = (r6) + (0x100u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_0036db68; }
L_0036daec:;
    r2 = _cfg_rd32((r12 + 0x4u));
    r8 = _cfg_rd32(r12);
    r0 = r12;
    s[3] = _cfg_rd32((r12 + 0x8u));
    s[2] = _cfg_rd32((r12 + 0xcu));
    r1 = r12;
    goto L_0036db2c;
L_0036db08:;
    r7 = r0;
    r6 = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r1 + 0xcu));
    r9 = (r7) + (0x4u);
    _cfg_wr32(r7, s[0]);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = r1;
    _cfg_wr32((r7 + 0xcu), s[1]);
L_0036db2c:;
    r1 = (r1) - (0x10u);
    r3 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_0036db08; }
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32(r0, r8);
    _cfg_wr32((r0 + 0x8u), s[3]);
    r12 = (r12) + (0x10u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), s[2]);
    if (!Z) { goto L_0036daec; }
    goto L_0036db68;
L_0036db5c:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_00236240(r0, r1, r2, r3);
L_0036db68:;
    r4 = (r5) + (0xcu);
    r0 = 0x0u;
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r7 = r0;
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (Z) { goto L_0036dcdc; }
L_0036db80:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0036dcd0; }
    r9 = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd32((r5 + 0x1cu));
    r7 = (r7) + (0x1u);
    r6 = (r5) + (0x18u);
    r1 = _cfg_rd32((r9 + 0x20u));
    r0 = _cfg_rd32((r9 + 0x8u));
    { u32 _a = (r1 + 0x84u); u32 _wb = (r1 + 0x84u); r2 = _cfg_rd32(_a); r1 = _wb; }
    s[16] = _cfg_rd32((r0 + 0x2c0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r10 = (r2) + (r1); }
    r2 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((r5 + 0x24u));
    if (Z) { r10 = 0x0u; }
    r2 = (r2) - (r3);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 4u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036dca8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r0 << 1u); }
    if (Z) { r11 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (N == V) { goto L_0036dca8; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036dccc; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0036dccc; }
    r0 = _cfg_rd32(r6);
    r1 = (r11 << 4u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r6) + (0x4u);
    _cfg_wr32(sp, r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { goto L_0036dc70; }
L_0036dc38:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036dc4c; }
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
    }
    _cfg_wr32((r0 + 0xcu), s[3]);
L_0036dc4c:;
    r1 = (r1) + (0x10u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x10u);
    if (!Z) { goto L_0036dc38; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) - (r1);
    r0 = _cfg_asr32(r0, 4u);
    _cfg_wr32((sp + 0x4u), r0);
L_0036dc70:;
    r1 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036dc8c; }
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036dc8c:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (r0) + ((r1 << 4u));
    { u32 _a = (r6 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r6 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r11);
    _cfg_wr32((r6 + 0xcu), r0);
L_0036dca8:;
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036dcc0; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), r9);
L_0036dcc0:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = (r0) + (0x10u);
    _cfg_wr32((r6 + 0x8u), r0);
L_0036dccc:;
    r0 = _cfg_rd32((r4 + 0x4u));
L_0036dcd0:;
    _cfg_wr32(r4, r7);
    r4 = (r4 + 0x10u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!Z) { goto L_0036db80; }
L_0036dcdc:;
    r4 = (r5) + (0x1cu);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_0036dd94; }
    r7 = (r6) - (r4);
    r1 = r6;
    r2 = _cfg_asr32(r7, 4u);
    r0 = r4;
    r0 = __h18_call_003fccc4(r0, r1, r2, r3);
    r0 = 0x10u;
    (void)_cfg_sub_f(r0, _cfg_asr32(r7, 4u), N, Z, C, V);
    if (N == V) { goto L_0036dd88; }
    r1 = (r4) + (0x100u);
    r0 = r4;
    r0 = __h18_call_00236240(r0, r1, r2, r3);
    r12 = (r4) + (0x100u);
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (Z) { goto L_0036dd94; }
L_0036dd24:;
    r2 = (r12) + (0x4u);
    r7 = _cfg_rd32(r12);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r0 = r12;
    r1 = r12;
    goto L_0036dd60;
L_0036dd3c:;
    r4 = r0;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), r3);
    r4 = (r4 + 0x4u);
    r4 = (r4) + (0x4u);
    r0 = r1;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
L_0036dd60:;
    r1 = (r1) - (0x10u);
    r3 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_0036dd3c; }
    _cfg_wr32(r0, r7);
    r0 = (r0 + 0x4u);
    r12 = (r12) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (!Z) { goto L_0036dd24; }
    goto L_0036dd94;
L_0036dd88:;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00236240(r0, r1, r2, r3);
L_0036dd94:;
    r2 = _cfg_rd32((r5 + 0x20u));
    r12 = _cfg_rd32((r5 + 0x1cu));
    r3 = (~(0x0u));
    r1 = 0x0u;
    r2 = (r2) - (r12);
    r0 = r1;
    r9 = (r3) + (_cfg_asr32(r2, 4u));
    r2 = (r9) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = r1;
    if (C && !Z) { r11 = 0x10u; }
    if (C && !Z) { r8 = r2; }
    if (!C || Z) { goto L_0036dec8; }
L_0036ddc8:;
    r2 = _cfg_rd32((r5 + 0x1cu));
    r6 = (r2) + ((r4 << 4u));
    r3 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_0036dde4; }
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (!Z) { goto L_0036deac; }
L_0036dde4:;
    r0 = (r4) - (r1);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0036dea8; }
    r7 = (r2) + ((r1 << 4u));
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (Z) { goto L_0036dea8; }
    r10 = (r6) - (r7);
    r1 = r6;
    r2 = _cfg_asr32(r10, 4u);
    r0 = r7;
    r0 = __h18_call_003fd12c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, _cfg_asr32(r10, 4u), N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0036de9c; }
    r1 = (r7) + (0x100u);
    r0 = r7;
    r0 = __h18_call_003fcba4(r0, r1, r2, r3);
    r3 = (r7) + (0x100u);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (Z) { goto L_0036dea8; }
L_0036de34:;
    r10 = _cfg_rd32(r3);
    r2 = _cfg_rd32((r3 + 0x8u));
    r0 = r3;
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[2] = _cfg_rd32((r3 + 0xcu));
    r1 = r3;
    goto L_0036de6c;
L_0036de50:;
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r7 = r0;
    s[0] = _cfg_rd32((r1 + 0xcu));
    r0 = r1;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((r7 + 0x8u), r12);
    _cfg_wr32((r7 + 0xcu), s[0]);
L_0036de6c:;
    r1 = (r1) - (0x10u);
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (C && !Z) { goto L_0036de50; }
    _cfg_wr32(r0, r10);
    _cfg_wr32((r0 + 0x4u), s[1]);
    r3 = (r3) + (0x10u);
    _cfg_wr32((r0 + 0x8u), r2);
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), s[2]);
    if (!Z) { goto L_0036de34; }
    goto L_0036dea8;
L_0036de9c:;
    r1 = r6;
    r0 = r7;
    r0 = __h18_call_003fcba4(r0, r1, r2, r3);
L_0036dea8:;
    r1 = r4;
L_0036deac:;
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r4;
    r4 = (r4) + (0x1u);
    r0 = (r2) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    r0 = _cfg_rd32((r0 + 0x4u));
    if (!C) { goto L_0036ddc8; }
L_0036dec8:;
    r4 = _cfg_rd32((r5 + 0x20u));
    r12 = _cfg_rd32((r5 + 0x1cu));
    r3 = 0x1u;
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (Z) { goto L_0036df64; }
L_0036dedc:;
    r0 = (r5) + (0x8u);
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = (r1) - (r0);
    r2 = _cfg_asr32(r1, 4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = _cfg_rd32(r12); }
    if (Z || (N != V)) { goto L_0036df30; }
L_0036df00:;
    r1 = (r2) + ((r2 >> 31u));
    r1 = _cfg_asr32(r1, 1u);
    r8 = (r0) + ((r1 << 4u));
    r7 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    if (C && !Z) { r2 = r1; }
    if (C) { goto L_0036dffc; }
    r1 = (r2) - (r1);
    r0 = (r8) + (0x10u);
    r2 = (r1) - (0x1u);
L_0036df28:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036df00; }
L_0036df30:;
    r1 = r0;
L_0036df34:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0036df58; }
L_0036df3c:;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = (r1) + (0x10u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x2d4u), r3);
    r3 = (r3) + (0x1u);
    if (!Z) { goto L_0036df3c; }
L_0036df58:;
    r12 = (r12) + (0x10u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_0036dedc; }
L_0036df64:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r12 = 0x0u; }
    if (!C || Z) { goto L_0036df84; }
    r2 = (r0) - (r1);
    r2 = (r2 << 27u);
    r12 = (r2 >> 31u);
L_0036df84:;
    r3 = (r0) - (r1);
    r2 = 0x1u;
    r0 = (r12) + (0x1u);
    r12 = (r2) + (_cfg_asr32(r3, 4u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r2) + (_cfg_asr32(r3, 4u)); }
    if (Z || (N != V)) { goto L_0036dfac; }
L_0036dfa0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036dfa0; }
L_0036dfac:;
    _cfg_wr32((r5 + 0x10u), r1);
    { u32 _a = (r5 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (r0); }
    r12 = (r1) - (r0);
    if (C && !Z) { r3 = (r3 << 27u); }
    if (C && !Z) { r3 = (r3 >> 31u); }
    if (!C || Z) { r3 = 0x0u; }
    r1 = (r3) + (0x1u);
    r3 = (r2) + (_cfg_asr32(r12, 4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) + (_cfg_asr32(r12, 4u)); }
    if (Z || (N != V)) { goto L_0036dfec; }
L_0036dfe0:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036dfe0; }
L_0036dfec:;
    _cfg_wr32((r5 + 0x20u), r0);
    sp = (sp) + (0xcu);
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
L_0036dffc:;
    /* nop/hint */
    if (C && !Z) { goto L_0036df28; }
    r6 = (r8) - (r0);
    r1 = r0;
    r6 = _cfg_asr32(r6, 4u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = _cfg_rd32(r12); }
    if (Z || (N != V)) { goto L_0036e048; }
L_0036e01c:;
    r7 = (r6) + ((r6 >> 31u));
    r7 = _cfg_asr32(r7, 1u);
    r9 = (r1) + ((r7 << 4u));
    r11 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r11, r10, N, Z, C, V);
    if (!C) { r6 = (r6) - (r7); }
    if (!C) { r6 = (r6) - (0x1u); }
    if (!C) { r1 = (r9) + (0x10u); }
    if (C) { r6 = r7; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036e01c; }
L_0036e048:;
    r0 = (r0) + ((r2 << 4u));
    r2 = (r8) + (0x10u);
    r0 = (r0) - (r2);
    r7 = r1;
    r0 = _cfg_asr32(r0, 4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = _cfg_rd32(r12); }
    if (Z || (N != V)) { goto L_0036e094; }
L_0036e068:;
    r1 = (r0) + ((r0 >> 31u));
    r1 = _cfg_asr32(r1, 1u);
    r6 = (r2) + ((r1 << 4u));
    r9 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r9, r8, N, Z, C, V);
    if (!C || Z) { r0 = (r0) - (r1); }
    if (C && !Z) { r0 = r1; }
    if (!C || Z) { r2 = (r6) + (0x10u); }
    if (!C || Z) { r0 = (r0) - (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036e068; }
L_0036e094:;
    r0 = r2;
    r1 = r7;
    goto L_0036df34;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003fe018, 1548)
extern "C" __attribute__((naked)) void battle_func_003fe018() {
    asm volatile(
        ".arm\n"
        ".hword 0x000f, 0xe92d, 0x4ff0, 0xe92d\n"
        ".hword 0xb001, 0xe1a0, 0x8b02, 0xed2d\n"
        ".hword 0xdf75, 0xe24d, 0x0208, 0xe59d\n"
        ".hword 0x0000, 0xe151, 0x0154, 0x0a00\n"
        ".hword 0x5000, 0xe59b, 0x4574, 0xe59f\n"
        ".hword 0x6f83, 0xe28d, 0x0000, 0xe355\n"
        ".hword 0x0015, 0x0a00, 0x0000, 0xe595\n"
        ".hword 0x1008, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe150\n"
        ".hword 0x000c, 0x1a00, 0x7005, 0xe1b0\n"
        ".hword 0x0002, 0x0a00, 0x0220, 0xe595\n"
        ".hword 0x1000, 0xe3a0, 0x1018, 0xe5c0\n"
        ".hword 0x01f6, 0xe5d5, 0x0000, 0xe350\n"
        ".hword 0x013d, 0x0a00, 0x1038, 0xe595\n"
        ".hword 0x0001, 0xe3a0, 0x0001, 0xe1d0\n"
        ".hword 0x0005, 0x0a00, 0x0138, 0xea00\n"
        ".hword 0x0000, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xffed, 0x1aff, 0x7000, 0xe3a0\n"
        ".hword 0xfff2, 0xeaff, 0x0000, 0xe357\n"
        ".hword 0x00a9, 0x0a00, 0x0230, 0xe5d7\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x1a00\n"
        ".hword 0x4f83, 0xe28d, 0x1220, 0xe597\n"
        ".hword 0x0005, 0xe894, 0x3218, 0xe59d\n"
        ".hword 0x9eb3, 0xebf8, 0x0220, 0xe597\n"
        ".hword 0x0008, 0xe590, 0x1028, 0xe590\n"
        ".hword 0x0001, 0xe3a0, 0x0001, 0xe1d0\n"
        ".hword 0x1218, 0xe59d, 0x0001, 0x03a0\n"
        ".hword 0x0000, 0x13a0, 0x0000, 0xe350\n"
        ".hword 0x4f52, 0xe281, 0x000a, 0x0a00\n"
        ".hword 0x8060, 0xe28d, 0x108c, 0xe285\n"
        ".hword 0x0008, 0xe1a0, 0x213c, 0xebfa\n"
        ".hword 0x2008, 0xe1a0, 0x1004, 0xe1a0\n"
        ".hword 0x0f6f, 0xe285, 0x9bd5, 0xebfa\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x001a, 0xea00, 0x00f8, 0xe595\n"
        ".hword 0x0c02, 0xe200, 0x04a0, 0xe1b0\n"
        ".hword 0x0005, 0x0a00, 0x1004, 0xe1a0\n"
        ".hword 0x0f6f, 0xe285, 0x07da, 0xebfb\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0010, 0xea00, 0x8018, 0xe28d\n"
        ".hword 0x108c, 0xe285, 0x0008, 0xe1a0\n"
        ".hword 0xa8e1, 0xebfa, 0x9090, 0xe28d\n"
        ".hword 0x1008, 0xe1a0, 0x0009, 0xe1a0\n"
        ".hword 0xe66f, 0xebfa, 0x1008, 0xe1a0\n"
        ".hword 0x80d0, 0xe28d, 0x2009, 0xe1a0\n"
        ".hword 0x0008, 0xe1a0, 0x9bbb, 0xebfa\n"
        ".hword 0x2008, 0xe1a0, 0x1004, 0xe1a0\n"
        ".hword 0x0f6f, 0xe285, 0x9bb7, 0xebfa\n"
        ".hword 0x0e17, 0xe287, 0x1010, 0xe5d6\n"
        ".hword 0x0050, 0xe890, 0x21f4, 0xe5d5\n"
        ".hword 0x0006, 0xe154, 0x0002, 0xe181\n"
        ".hword 0x0007, 0x1a00, 0x1008, 0xe597\n"
        ".hword 0x20b8, 0xe281, 0x30b8, 0xe591\n"
        ".hword 0x10b4, 0xe591, 0x0000, 0xe353\n"
        ".hword 0x4002, 0x1083, 0x4000, 0x03a0\n"
        ".hword 0x6101, 0xe084, 0x1150, 0xe59d\n"
        ".hword 0x5218, 0xe59d, 0x8a85, 0xeddd\n"
        ".hword 0x10ff, 0xe3c1, 0x8a02, 0xed97\n"
        ".hword 0x0001, 0xe180, 0x0a26, 0xed97\n"
        ".hword 0x0a2a, 0xedd7, 0x1a2e, 0xed97\n"
        ".hword 0x3e13, 0xe28d, 0x0150, 0xe58d\n"
        ".hword 0x2003, 0xe1a0, 0x1f52, 0xe285\n"
        ".hword 0x0003, 0xe1a0, 0x0a03, 0xec83\n"
        ".hword 0xbd30, 0xebfa, 0x1e13, 0xe28d\n"
        ".hword 0x1a73, 0xedd5, 0x2a77, 0xedd5\n"
        ".hword 0x4a74, 0xed95, 0x2a75, 0xed95\n"
        ".hword 0x5a72, 0xed95, 0x3a78, 0xedd5\n"
        ".hword 0x3a79, 0xed95, 0x4a76, 0xedd5\n"
        ".hword 0x0a03, 0xec91, 0x2a00, 0xee05\n"
        ".hword 0x1aa0, 0xee61, 0x2aa0, 0xee62\n"
        ".hword 0x3a80, 0xee04, 0x1a01, 0xee44\n"
        ".hword 0x2a81, 0xee43, 0x0a82, 0xee71\n"
        ".hword 0x0a83, 0xee32, 0x1a60, 0xeeb1\n"
        ".hword 0x0a00, 0xeec1, 0x0a90, 0xee10\n"
        ".hword 0x05fe, 0xe350, 0x0ad2, 0xcddf\n"
        ".hword 0x0003, 0xca00, 0x0ad1, 0xed9f\n"
        ".hword 0x0ac0, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x0a40, 0x3ef0, 0x0150, 0xe59d\n"
        ".hword 0x1004, 0xe28d, 0x7000, 0xe58d\n"
        ".hword 0x0006, 0xe154, 0x8a02, 0xec81\n"
        ".hword 0x500c, 0xe58d, 0x0a04, 0xedcd\n"
        ".hword 0x0014, 0xe58d, 0x00b4, 0x0a00\n"
        ".hword 0x800d, 0xe1a0, 0x9050, 0xe28d\n"
        ".hword 0xa000, 0xe3a0, 0x0000, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x1004, 0x1080\n"
        ".hword 0x100a, 0x01a0, 0x0000, 0xe59d\n"
        ".hword 0x5001, 0xe1a0, 0x9e13, 0xebf8\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0014, 0x0a00, 0x1000, 0xe59d\n"
        ".hword 0x001c, 0xe595, 0x1164, 0xe591\n"
        ".hword 0x0100, 0xe791, 0x002c, 0xe590\n"
        ".hword 0x0020, 0xe590, 0x70ff, 0xe210\n"
        ".hword 0x0a04, 0x1d9d, 0x000f, 0x0a00\n"
        ".hword 0x3000, 0xe59d, 0x2000, 0xe3a0\n"
        ".hword 0x0002, 0xe1a0, 0x305c, 0xe58d\n"
        ".hword 0x3054, 0xe28d, 0x2050, 0xe58d\n"
        ".hword 0x0021, 0xe883, 0x1009, 0xe1a0\n"
        ".hword 0x3014, 0xe5dd, 0x0008, 0xe59d\n"
        ".hword 0x2007, 0xe1a0, 0x9d3c, 0xebf8\n"
        ".hword 0x4004, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xffdd, 0x1aff, 0x008e, 0xea00\n"
        ".hword 0x200c, 0xe59d, 0x1005, 0xe1a0\n"
        ".hword 0x0008, 0xe1a0, 0x9cff, 0xebf8\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xffe8, 0xeaff, 0x00f8, 0xe595\n"
        ".hword 0x1218, 0xe59d, 0x0c02, 0xe200\n"
        ".hword 0x4f52, 0xe281, 0x04a0, 0xe1b0\n"
        ".hword 0x0005, 0x0a00, 0x1004, 0xe1a0\n"
        ".hword 0x0f6f, 0xe285, 0x074c, 0xebfb\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0010, 0xea00, 0x7e16, 0xe28d\n"
        ".hword 0x108c, 0xe285, 0x0007, 0xe1a0\n"
        ".hword 0xa853, 0xebfa, 0x8c01, 0xe28d\n"
        ".hword 0x1007, 0xe1a0, 0x0008, 0xe1a0\n"
        ".hword 0xe5e1, 0xebfa, 0x1007, 0xe1a0\n"
        ".hword 0x7e19, 0xe28d, 0x2008, 0xe1a0\n"
        ".hword 0x0007, 0xe1a0, 0x9b2d, 0xebfa\n"
        ".hword 0x2007, 0xe1a0, 0x1004, 0xe1a0\n"
        ".hword 0x0f6f, 0xe285, 0x9b29, 0xebfa\n"
        ".hword 0x0005, 0xe1b0, 0x0006, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x1008, 0xe591\n"
        ".hword 0xff31, 0xe12f, 0x11d8, 0xe59f\n"
        ".hword 0x0001, 0xe150, 0x0011, 0x05d6\n"
        ".hword 0x0000, 0x0a00, 0x0010, 0xe5d6\n"
        ".hword 0x2e17, 0xe285, 0x11f4, 0xe5d5\n"
        ".hword 0x0090, 0xe892, 0x0001, 0xe180\n"
        ".hword 0x0007, 0xe154, 0x0007, 0x1a00\n"
        ".hword 0x1008, 0xe595, 0x20b8, 0xe281\n"
        ".hword 0x30b8, 0xe591, 0x10b4, 0xe591\n"
        ".hword 0x0000, 0xe353, 0x4002, 0x1083\n"
        ".hword 0x4000, 0x03a0, 0x7101, 0xe084\n"
        ".hword 0x10cc, 0xe59d, 0x8008, 0xe595\n"
        ".hword 0x6218, 0xe59d, 0x10ff, 0xe3c1\n"
        ".hword 0x0001, 0xe180, 0x0a26, 0xed95\n"
        ".hword 0x0a2a, 0xedd5, 0x1a2e, 0xed95\n"
        ".hword 0x30c0, 0xe28d, 0x00cc, 0xe58d\n"
        ".hword 0x9214, 0xe59d, 0x2003, 0xe1a0\n"
        ".hword 0x1f52, 0xe286, 0x0003, 0xe1a0\n"
        ".hword 0x0a03, 0xec83, 0xbc99, 0xebfa\n"
        ".hword 0x0a31, 0xed9d, 0x2a73, 0xed96\n"
        ".hword 0x5a77, 0xed96, 0x1a32, 0xed9d\n"
        ".hword 0x2a00, 0xee22, 0x0a00, 0xee25\n"
        ".hword 0x0a30, 0xeddd, 0x3a74, 0xedd6\n"
        ".hword 0x1a75, 0xedd6, 0x4a72, 0xedd6\n"
        ".hword 0x3a78, 0xed96, 0x2a79, 0xedd6\n"
        ".hword 0x1aa0, 0xee44, 0x4a76, 0xed96\n"
        ".hword 0x2a81, 0xee03, 0x0a01, 0xee03\n"
        ".hword 0x2a20, 0xee44, 0x0a21, 0xee72\n"
        ".hword 0x0a22, 0xee30, 0x0a60, 0xeef1\n"
        ".hword 0x8a80, 0xee80, 0x0a10, 0xee18\n"
        ".hword 0x05fe, 0xe350, 0x8a3a, 0xcd9f\n"
        ".hword 0x0003, 0xca00, 0x0a39, 0xed9f\n"
        ".hword 0x8ac0, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x8a40, 0x3eb0, 0xa0cc, 0xe59d\n"
        ".hword 0x0007, 0xe154, 0x61c4, 0xe58d\n"
        ".hword 0x815c, 0xe58d, 0x0020, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x1004, 0x1080, 0x1000, 0x03a0\n"
        ".hword 0x6001, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x9d82, 0xebf8, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0013, 0x0a00\n"
        ".hword 0x001c, 0xe596, 0x1164, 0xe595\n"
        ".hword 0x0100, 0xe791, 0x002c, 0xe590\n"
        ".hword 0x0020, 0xe590, 0x80ff, 0xe210\n"
        ".hword 0x0a48, 0x1eb0, 0x0021, 0x0a00\n"
        ".hword 0x1000, 0xe3a0, 0x0001, 0xe1a0\n"
        ".hword 0x2f51, 0xe28d, 0x1140, 0xe58d\n"
        ".hword 0x514c, 0xe58d, 0x0041, 0xe882\n"
        ".hword 0xcd05, 0xe28d, 0x30ff, 0xe20a\n"
        ".hword 0x0009, 0xe1a0, 0x2008, 0xe1a0\n"
        ".hword 0x100c, 0xe1a0, 0x9cac, 0xebf8\n"
        ".hword 0x4004, 0xe284, 0x0007, 0xe154\n"
        ".hword 0xffde, 0x1aff, 0x0208, 0xe59d\n"
        ".hword 0xb004, 0xe28b, 0x0000, 0xe15b\n"
        ".hword 0xfeaa, 0x1aff, 0x6f83, 0xe28d\n"
        ".hword 0x0200, 0xe59d, 0x100e, 0xe896\n"
        ".hword 0x6f87, 0xe28d, 0x0030, 0xe896\n"
        ".hword 0x100e, 0xe880, 0x41f0, 0xe1c0\n"
        ".hword 0xdf75, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0x0ff0, 0xe8bd, 0xf014, 0xe49d\n"
        ".hword 0x2288, 0x0047, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0x0000, 0x21e0, 0x0047\n"
        ".hword 0x115c, 0xe59d, 0x0018, 0xe596\n"
        ".hword 0x31c4, 0xe59d, 0x20c8, 0xe5b1\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x1000, 0x03a0, 0x0100, 0xe081\n"
        ".hword 0x2003, 0xe1a0, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0000, 0x03a0, 0x101c, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0000, 0x03a0, 0x0004, 0xe280\n"
        ".hword 0x108c, 0xe285, 0x9d16, 0xebf8\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xffc6, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x0023833c, 1620)
extern "C" u32 __h18_lift_0023833c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023833c");
extern "C" u32 __h18_lift_0023833c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r8 = r1;
    r7 = 0x0u;
L_00238350:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (Z) { goto L_00238650; }
    if (N == V) { goto L_00238388; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002383b8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002386d8; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00238708; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { goto L_002383ac; }
    goto L_002384d8;
L_00238388:;
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_002384e8; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_00238868; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z) { goto L_00238890; }
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_002383b0; }
L_002383ac:;
    r0 = 0x8u;
L_002383b0:;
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
L_002383b8:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd16((r0 + 0xau));
    _cfg_wr32(r6, r1);
    r0 = _cfg_rd8((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_002383f0; }
L_002383d0:;
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_0035cd04(r0, r1, r2, r3);
L_002383dc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = (r7) + (0x1u); }
    if (Z) { goto L_00238350; }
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
L_002383f0:;
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r6, r0);
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238420; }
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_0035cd04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x2du; }
    if (!Z) { goto L_002383dc; }
    goto L_002383d0;
L_00238420:;
    r11 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r11, r2, N, Z, C, V);
    if (C) { goto L_00238438; }
    sp = (sp) + (0xcu);
    r0 = 0x7u;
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
L_00238438:;
    (void)_cfg_sub_f(r2, r11, N, Z, C, V);
    r4 = r2;
    if (C && !Z) { goto L_002384bc; }
L_00238444:;
    r2 = r4;
    r10 = r8;
    r1 = r2;
    r0 = r8;
    r0 = __h18_call_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002384d0; }
    r0 = r4;
    r0 = __h18_call_00238be8(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_002384ac; }
L_00238478:;
    r0 = (r9) + ((r5 << 1u));
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002384ac; }
    r2 = r1;
    r0 = r10;
    r0 = __h18_call_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002384d0; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00238478; }
L_002384ac:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, r11, N, Z, C, V);
    if (!C || Z) { goto L_00238444; }
L_002384bc:;
    r1 = _cfg_rd32(r6);
    r0 = 0x0u;
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32(r6, r2);
    goto L_002383dc;
L_002384d0:;
    r0 = 0x2u;
    goto L_002383dc;
L_002384d8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002383b0; }
    goto L_002385a8;
L_002384e8:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd8((r0 + 0x8u));
    if (Z) { goto L_00238598; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00238350; }
    r1 = (sp) + (0x4u);
    r0 = sp;
    r9 = 0x0u;
    _cfg_wr32(sp, sp);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = sp;
    r0 = _cfg_rd32((r6 + 0x14u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = r6;
    r0 = __h18_lift_0023833c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002385b4; }
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023858c; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023857c; }
L_0023855c:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0023855c; }
L_0023857c:;
    r0 = 0x0u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r5);
L_0023858c:;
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
    sp += 36u;
    return r0;
L_00238598:;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_002385a8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00238350; }
L_002385a8:;
    sp = (sp) + (0xcu);
    r0 = 0x6u;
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
L_002385b4:;
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_0035e9fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    if (Z) { goto L_00238608; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238350; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00238818; }
L_002385e4:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002385e4; }
    goto L_00238818;
L_00238608:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002386cc; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023863c; }
L_0023861c:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0023861c; }
L_0023863c:;
    r0 = 0x0u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r5);
    goto L_002386cc;
L_00238650:;
    r4 = 0x2du;
    r2 = r4;
    r1 = r2;
    r0 = r8;
    r0 = __h18_call_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002386cc; }
    r0 = r4;
    r0 = __h18_call_00238be8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002386b8; }
L_00238684:;
    r0 = (r5) + ((r4 << 1u));
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002386b8; }
    r2 = r1;
    r0 = r8;
    r0 = __h18_call_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002386cc; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00238684; }
L_002386b8:;
    r0 = _cfg_rd32(r6);
    r7 = (r7) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    goto L_00238350;
L_002386cc:;
    sp = (sp) + (0xcu);
    r0 = 0x2u;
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
L_002386d8:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = r8;
    _cfg_wr32(r6, r0);
    r0 = r6;
    r0 = __h18_lift_0023833c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002383b0; }
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    goto L_00238350;
L_00238708:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r9 = 0x0u;
    _cfg_wr32(sp, sp);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = sp;
    r0 = _cfg_rd32((r6 + 0x14u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    r0 = r6;
    r0 = __h18_lift_0023833c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002387a4; }
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238798; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00238788; }
L_00238768:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238768; }
L_00238788:;
    r0 = 0x0u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r5);
L_00238798:;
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
L_002387a4:;
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
    r0 = sp;
    r0 = __h18_call_00237f9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238828; }
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_0035e9bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238828; }
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00238350; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00238818; }
L_002387f8:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002387f8; }
L_00238818:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_00238350;
L_00238828:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002386cc; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023863c; }
L_00238844:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238844; }
    goto L_0023863c;
L_00238868:;
    r1 = _cfg_rd8((r0 + 0xau));
    r0 = r8;
    r0 = __h18_call_00237f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002386cc; }
    r0 = _cfg_rd32(r6);
    r7 = (r7) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_00238948;
L_00238890:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r9 = 0x0u;
    _cfg_wr32(sp, sp);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd32((r6 + 0x14u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r0 + 0xau));
    r0 = sp;
    r0 = __h18_call_00237f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238950; }
    r0 = sp;
    r0 = __h18_call_00237f9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238950; }
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_0035e9bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00238950; }
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023893c; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00238930; }
L_00238910:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00238910; }
L_00238930:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
L_0023893c:;
    r7 = (r7) + (0x1u);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x4u));
L_00238948:;
    _cfg_wr32(r6, r0);
    goto L_00238350;
L_00238950:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002386cc; }
    r4 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0023863c; }
L_0023896c:;
    r1 = r4;
    r4 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0023896c; }
    goto L_0023863c;
    return r0;
};

// DECOMP_FUNC(0x003face0, 1640)
extern "C" u32 __h18_lift_003face0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003face0");
extern "C" u32 __h18_lift_003face0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r5 = _cfg_rd32(r2);
    r0 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { _cfg_wr32(r7, r0); }
    if (Z) { goto L_003fb124; }
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fad20; }
L_003fad0c:;
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fad0c; }
    goto L_003fad50;
L_003fad20:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r3 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    if (!Z) { goto L_003fad44; }
L_003fad30:;
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_003fad30; }
L_003fad44:;
    r1 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r5 = r0; }
L_003fad50:;
    r1 = _cfg_rd32(r2);
    r3 = 0x0u;
    r6 = r1;
    r2 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fade4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r2; }
    if (Z) { goto L_003fad9c; }
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fad98; }
L_003fad88:;
    r6 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fad88; }
L_003fad98:;
    r0 = _cfg_rd32((r6 + 0xcu));
L_003fad9c:;
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (Z) { goto L_003faea8; }
    _cfg_wr32((r2 + 0x4u), r6);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r2);
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (Z) { goto L_003fae50; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r6 + 0x4u)); }
    if (!Z) { _cfg_wr32((r0 + 0x4u), r2); }
    r2 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r6 + 0xcu), r2);
    r2 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r2 + 0x4u), r6);
    goto L_003fae58;
L_003fade4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fad9c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003fae14; }
    _cfg_wr32((r1 + 0xcu), r0);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r1 + 0x4u), r3);
    goto L_003faf68;
L_003fae14:;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_003fae38; }
    _cfg_wr32((r0 + 0x8u), r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x8u), r0); }
    goto L_003faf68;
L_003fae38:;
    _cfg_wr32((r0 + 0xcu), r3);
    r1 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r12, r6, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0xcu), r0); }
    goto L_003faf68;
L_003fae50:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x4u), r6); }
L_003fae58:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x4u), r6); }
    if (Z) { goto L_003fae80; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x8u), r6); }
    if (!Z) { _cfg_wr32((r2 + 0xcu), r6); }
L_003fae80:;
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r6; }
    _cfg_wr32((r6 + 0x4u), r2);
    r12 = _cfg_rd8(r1);
    r2 = _cfg_rd8(r6);
    _cfg_wr8(r6, r12);
    r6 = r1;
    _cfg_wr8(r1, r2);
    goto L_003faf68;
L_003faea8:;
    r2 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x4u), r0); }
    if (Z) { goto L_003faed8; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x8u), r0); }
    if (!Z) { _cfg_wr32((r2 + 0xcu), r0); }
L_003faed8:;
    lr = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((lr + 0x8u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_003faf20; }
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { _cfg_wr32((lr + 0x8u), r2); }
    if (Z) { goto L_003faf20; }
    r12 = _cfg_rd32((r0 + 0x8u));
    r2 = r0;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003faf1c; }
L_003faf0c:;
    r2 = r12;
    r12 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003faf0c; }
L_003faf1c:;
    _cfg_wr32((lr + 0x8u), r2);
L_003faf20:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003faf68; }
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { _cfg_wr32((r2 + 0xcu), r1); }
    if (Z) { goto L_003faf68; }
    r12 = _cfg_rd32((r0 + 0xcu));
    r1 = r0;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003faf64; }
L_003faf54:;
    r1 = r12;
    r12 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003faf54; }
L_003faf64:;
    _cfg_wr32((r2 + 0xcu), r1);
L_003faf68:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8(r6); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r2 = 0x1u; }
    if (Z) { goto L_003fb100; }
    goto L_003fb0e0;
L_003faf84:;
    r12 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003fb198; }
    r1 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb0b8; }
    r12 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb048; }
L_003fafac:;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { lr = _cfg_rd8(r12); }
    if (!Z) { (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003fb0c4; }
L_003fafc0:;
    lr = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { lr = _cfg_rd8(lr); }
    if (!Z) { (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003fb128; }
L_003fafd4:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd8(r3);
    _cfg_wr8(r1, r3);
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r3, r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r1, r2); }
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r1 + 0xcu));
    r12 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r1 + 0xcu), r12);
    r12 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0x4u), r1); }
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r3 + 0x4u), r12);
    r12 = _cfg_rd32((r4 + 0x14u));
    lr = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x4u), r3); }
    if (Z) { goto L_003fb040; }
    r12 = _cfg_rd32((r1 + 0x4u));
    lr = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x8u), r3); }
    if (!Z) { _cfg_wr32((r12 + 0xcu), r3); }
L_003fb040:;
    _cfg_wr32((r3 + 0x8u), r1);
    goto L_003fb244;
L_003fb048:;
    _cfg_wr8(r1, r2);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r1, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r1 + 0xcu));
    lr = _cfg_rd32((r12 + 0x8u));
    _cfg_wr32((r1 + 0xcu), lr);
    lr = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((lr + 0x4u), r1); }
    lr = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r12 + 0x4u), lr);
    lr = _cfg_rd32((r4 + 0x14u));
    r8 = _cfg_rd32((lr + 0x4u));
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((lr + 0x4u), r12); }
    if (Z) { goto L_003fb0a0; }
    lr = _cfg_rd32((r1 + 0x4u));
    r8 = _cfg_rd32((lr + 0x8u));
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((lr + 0x8u), r12); }
    if (!Z) { _cfg_wr32((lr + 0xcu), r12); }
L_003fb0a0:;
    _cfg_wr32((r12 + 0x8u), r1);
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fafac; }
L_003fb0b8:;
    _cfg_wr8(r0, r3);
    r0 = r12;
    goto L_003fb0e0;
L_003fb0c4:;
    lr = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { lr = _cfg_rd8(lr); }
    if (!Z) { (void)_cfg_sub_f(lr, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_003fafc0; }
L_003fb0d8:;
    _cfg_wr8(r1, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
L_003fb0e0:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_003fb0fc; }
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003faf84; }
L_003fb0fc:;
    _cfg_wr8(r0, r2);
L_003fb100:;
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r6 + 0xcu), r0);
    r0 = (r6) + (0x14u);
    r0 = __h18_call_0022c1cc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32(r7, r5);
L_003fb124:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003fb128:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r12, r2); }
    _cfg_wr8(r1, r3);
    r3 = _cfg_rd32((r1 + 0x8u));
    r12 = _cfg_rd32((r3 + 0xcu));
    _cfg_wr32((r1 + 0x8u), r12);
    r12 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0x4u), r1); }
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r3 + 0x4u), r12);
    r12 = _cfg_rd32((r4 + 0x14u));
    lr = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x4u), r3); }
    if (Z) { goto L_003fb17c; }
    r12 = _cfg_rd32((r1 + 0x4u));
    lr = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0xcu), r3); }
    if (!Z) { _cfg_wr32((r12 + 0x8u), r3); }
L_003fb17c:;
    _cfg_wr32((r3 + 0xcu), r1);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fafd4; }
    goto L_003fb0fc;
L_003fb198:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb0b8; }
    r12 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb24c; }
L_003fb1ac:;
    lr = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8(lr); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003fb2c0; }
L_003fb1c0:;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8(r12); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003fb2d8; }
L_003fb1d4:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd8(r3);
    _cfg_wr8(r1, r3);
    r3 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r3, r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(r1, r2); }
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r12 = _cfg_rd32((r3 + 0xcu));
    _cfg_wr32((r1 + 0x8u), r12);
    r12 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0x4u), r1); }
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r3 + 0x4u), r12);
    r12 = _cfg_rd32((r4 + 0x14u));
    lr = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x4u), r3); }
    if (Z) { goto L_003fb240; }
    r12 = _cfg_rd32((r1 + 0x4u));
    lr = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0xcu), r3); }
    if (!Z) { _cfg_wr32((r12 + 0x8u), r3); }
L_003fb240:;
    _cfg_wr32((r3 + 0xcu), r1);
L_003fb244:;
    _cfg_wr32((r1 + 0x4u), r3);
    goto L_003fb0fc;
L_003fb24c:;
    _cfg_wr8(r1, r2);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8(r1, r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r1 + 0x8u));
    lr = _cfg_rd32((r12 + 0xcu));
    _cfg_wr32((r1 + 0x8u), lr);
    lr = _cfg_rd32((r12 + 0xcu));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((lr + 0x4u), r1); }
    lr = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r12 + 0x4u), lr);
    lr = _cfg_rd32((r4 + 0x14u));
    r8 = _cfg_rd32((lr + 0x4u));
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((lr + 0x4u), r12); }
    if (Z) { goto L_003fb2a4; }
    lr = _cfg_rd32((r1 + 0x4u));
    r8 = _cfg_rd32((lr + 0xcu));
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((lr + 0xcu), r12); }
    if (!Z) { _cfg_wr32((lr + 0x8u), r12); }
L_003fb2a4:;
    _cfg_wr32((r12 + 0xcu), r1);
    _cfg_wr32((r1 + 0x4u), r12);
    r12 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003fb0b8; }
    goto L_003fb1ac;
L_003fb2c0:;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8(r12); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_003fb1c0; }
    goto L_003fb0d8;
L_003fb2d8:;
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8(lr, r2); }
    _cfg_wr8(r1, r3);
    r3 = _cfg_rd32((r1 + 0xcu));
    r12 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r1 + 0xcu), r12);
    r12 = _cfg_rd32((r3 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r12 + 0x4u), r1); }
    r12 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r3 + 0x4u), r12);
    r12 = _cfg_rd32((r4 + 0x14u));
    lr = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x4u), r3); }
    if (Z) { goto L_003fb32c; }
    r12 = _cfg_rd32((r1 + 0x4u));
    lr = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (Z) { _cfg_wr32((r12 + 0x8u), r3); }
    if (!Z) { _cfg_wr32((r12 + 0xcu), r3); }
L_003fb32c:;
    _cfg_wr32((r3 + 0x8u), r1);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003fb1d4; }
    goto L_003fb0fc;
    return r0;
};

// DECOMP_FUNC(0x0012b7c4, 1668)
extern "C" __attribute__((naked)) void engine_func_0012b7c4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0x0000, 0xe351\n"
        ".hword 0x4002, 0xe1a0, 0x6000, 0xe1a0\n"
        ".hword 0x8b02, 0xed2d, 0xd024, 0xe24d\n"
        ".hword 0x9060, 0xe59d, 0x0003, 0x0a00\n"
        ".hword 0x0000, 0xe591, 0x2454, 0xe59f\n"
        ".hword 0x0000, 0xe1d2, 0x1000, 0x13a0\n"
        ".hword 0x0038, 0xe59d, 0x8001, 0xe1a0\n"
        ".hword 0x2004, 0xe3a0, 0x1e27, 0xe3a0\n"
        ".hword 0x0000, 0xe590, 0x3008, 0xe590\n"
        ".hword 0x0038, 0xe59d, 0xff33, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x013a, 0x0a00\n"
        ".hword 0x1038, 0xe59d, 0x3004, 0xe1a0\n"
        ".hword 0x2008, 0xe1a0, 0x271a, 0xeb06\n"
        ".hword 0x1414, 0xe59f, 0xa000, 0xe3a0\n"
        ".hword 0x7410, 0xe59f, 0x1000, 0xe580\n"
        ".hword 0xa148, 0xe580, 0xa14c, 0xe580\n"
        ".hword 0xa150, 0xe580, 0xa154, 0xe580\n"
        ".hword 0xa158, 0xe580, 0xa15c, 0xe580\n"
        ".hword 0xa160, 0xe580, 0xa164, 0xe580\n"
        ".hword 0xa168, 0xe580, 0x216c, 0xe590\n"
        ".hword 0x8af9, 0xeddf, 0x8af9, 0xed9f\n"
        ".hword 0x2103, 0xe202, 0x2103, 0xe3c2\n"
        ".hword 0x216c, 0xe580, 0xa170, 0xe580\n"
        ".hword 0xa174, 0xe580, 0xa178, 0xe5a0\n"
        ".hword 0xa004, 0xe580, 0xa008, 0xe580\n"
        ".hword 0x100c, 0xe590, 0x1103, 0xe201\n"
        ".hword 0x1103, 0xe3c1, 0x100c, 0xe580\n"
        ".hword 0x1010, 0xe594, 0x0f5e, 0xe240\n"
        ".hword 0x5f63, 0xe280, 0x1188, 0xe580\n"
        ".hword 0x1000, 0xe597, 0x0001, 0xe311\n"
        ".hword 0x0013, 0x1a00, 0x0000, 0xe287\n"
        ".hword 0x5204, 0xfa06, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000e, 0x0a00\n"
        ".hword 0x0384, 0xe59f, 0x1010, 0xe280\n"
        ".hword 0x8a00, 0xedc0, 0x8a01, 0xed80\n"
        ".hword 0x8a02, 0xed80, 0x8a03, 0xed80\n"
        ".hword 0x8a02, 0xec81, 0x1024, 0xe280\n"
        ".hword 0x8a06, 0xed80, 0x8a07, 0xed80\n"
        ".hword 0x8a08, 0xed80, 0x8a02, 0xec81\n"
        ".hword 0x8a0b, 0xed80, 0x0000, 0xe287\n"
        ".hword 0x0000, 0xe1a0, 0x1348, 0xe59f\n"
        ".hword 0x0005, 0xe1a0, 0x51e7, 0xeb06\n"
        ".hword 0x0000, 0xe597, 0x5030, 0xe285\n"
        ".hword 0x0001, 0xe310, 0x0013, 0x1a00\n"
        ".hword 0x0320, 0xe59f, 0x51e9, 0xfa06\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000e, 0x0a00, 0x0318, 0xe59f\n"
        ".hword 0x1010, 0xe280, 0x8a00, 0xedc0\n"
        ".hword 0x8a01, 0xed80, 0x8a02, 0xed80\n"
        ".hword 0x8a03, 0xed80, 0x8a02, 0xec81\n"
        ".hword 0x1024, 0xe280, 0x8a06, 0xed80\n"
        ".hword 0x8a07, 0xed80, 0x8a08, 0xed80\n"
        ".hword 0x8a02, 0xec81, 0x8a0b, 0xed80\n"
        ".hword 0x02d8, 0xe59f, 0x0000, 0xe1a0\n"
        ".hword 0x12dc, 0xe59f, 0x0005, 0xe1a0\n"
        ".hword 0x51cc, 0xeb06, 0xa030, 0xe5a5\n"
        ".hword 0x1001, 0xe3a0, 0x1004, 0xe5c5\n"
        ".hword 0x5f7b, 0xe245, 0x2f86, 0xe285\n"
        ".hword 0xa1f4, 0xe5c5, 0x11f5, 0xe5c5\n"
        ".hword 0x11f6, 0xe5c5, 0x0014, 0xe594\n"
        ".hword 0x32c0, 0xe59f, 0x0aae, 0xed9f\n"
        ".hword 0x0000, 0xe350, 0x0018, 0xe594\n"
        ".hword 0x1000, 0x03a0, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x13a0, 0x0001, 0xe180\n"
        ".hword 0x01f7, 0xe5c5, 0xa1f8, 0xe585\n"
        ".hword 0xa1fc, 0xe585, 0xa200, 0xe585\n"
        ".hword 0x1204, 0xe595, 0x1103, 0xe201\n"
        ".hword 0x1103, 0xe3c1, 0x1204, 0xe585\n"
        ".hword 0xa208, 0xe585, 0xa20c, 0xe585\n"
        ".hword 0xa210, 0xe585, 0x1214, 0xe595\n"
        ".hword 0x1103, 0xe201, 0x1103, 0xe3c1\n"
        ".hword 0x1214, 0xe585, 0x0410, 0xe882\n"
        ".hword 0x00d4, 0xe5d8, 0x124c, 0xe59f\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x13a0\n"
        ".hword 0x01f6, 0xe5c5, 0x0005, 0xe1a0\n"
        ".hword 0x1228, 0xe485, 0x101c, 0xe594\n"
        ".hword 0x2e22, 0xe280, 0x0402, 0xe882\n"
        ".hword 0xa000, 0xe585, 0xa004, 0xe585\n"
        ".hword 0xa008, 0xe585, 0x100c, 0xe595\n"
        ".hword 0x2220, 0xe59f, 0x1103, 0xe201\n"
        ".hword 0x1103, 0xe3c1, 0x100c, 0xe585\n"
        ".hword 0xa238, 0xe580, 0xa23c, 0xe580\n"
        ".hword 0xa240, 0xe580, 0xa244, 0xe580\n"
        ".hword 0x1248, 0xe590, 0x5f9a, 0xe280\n"
        ".hword 0x1103, 0xe201, 0x1103, 0xe3c1\n"
        ".hword 0x1248, 0xe580, 0x224c, 0xe580\n"
        ".hword 0x3250, 0xe580, 0x8a96, 0xed80\n"
        ".hword 0x8a95, 0xed80, 0x11d8, 0xe59f\n"
        ".hword 0x8a97, 0xedc0, 0x8a98, 0xed80\n"
        ".hword 0x0a99, 0xed80, 0x0402, 0xe885\n"
        ".hword 0x5000, 0xe1a0, 0x0000, 0xe590\n"
        ".hword 0x1038, 0xe59d, 0x2024, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0102, 0xe210, 0x0009, 0x5a00\n"
        ".hword 0x0000, 0xe595, 0x1000, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe595, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1005, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x0089, 0xea00\n"
        ".hword 0xb0e0, 0xe598, 0x4000, 0xe3a0\n"
        ".hword 0x0000, 0xe35b, 0x0050, 0xda00\n"
        ".hword 0x10e4, 0xe598, 0x00e4, 0xe288\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x000a, 0x01a0, 0x1104, 0xe7b0\n"
        ".hword 0x0000, 0xe351, 0x7000, 0x1081\n"
        ".hword 0x10c8, 0xe598, 0x700a, 0x01a0\n"
        ".hword 0x00c8, 0xe288, 0x0000, 0xe351\n"
        ".hword 0x1000, 0x1081, 0x100a, 0x01a0\n"
        ".hword 0x0104, 0xe081, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x000a, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x2000, 0xe590\n"
        ".hword 0x1221, 0xe3a0, 0x1002, 0xe1d1\n"
        ".hword 0x0000, 0x13a0, 0x2030, 0xe597\n"
        ".hword 0x1030, 0xe287, 0x3009, 0xe1a0\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x100a, 0x01a0, 0x2038, 0xe59d\n"
        ".hword 0x1000, 0xe591, 0x479f, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0045, 0x0a00, 0x1244, 0xe595\n"
        ".hword 0x2240, 0xe595, 0x3238, 0xe595\n"
        ".hword 0x1002, 0xe041, 0x1141, 0xe1a0\n"
        ".hword 0x0003, 0xe151, 0x0004, 0xda00\n"
        ".hword 0x1224, 0xe595, 0x0101, 0xe782\n"
        ".hword 0x1238, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x2238, 0xe585, 0x1001, 0xe3a0\n"
        ".hword 0x2014, 0xe28d, 0x1008, 0xe5cd\n"
        ".hword 0x1009, 0xe5cd, 0x0402, 0xe882\n"
        ".hword 0x2008, 0xe28d, 0x0004, 0xe58d\n"
        ".hword 0xa010, 0xe58d, 0x3038, 0xe59d\n"
        ".hword 0x1007, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0xa01c, 0xe58d, 0xa00c, 0xe58d\n"
        ".hword 0x9000, 0xe58d, 0x4212, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0027, 0x0a00, 0x2230, 0xe595\n"
        ".hword 0x322c, 0xe595, 0x1224, 0xe595\n"
        ".hword 0x2003, 0xe042, 0x2142, 0xe1a0\n"
        ".hword 0x0001, 0xe152, 0x0003, 0xda00\n"
        ".hword 0x0101, 0xe783, 0x0224, 0xe595\n"
        ".hword 0x1001, 0xe280, 0x1224, 0xe585\n"
        ".hword 0x4001, 0xe284, 0x000b, 0xe154\n"
        ".hword 0xffae, 0xbaff, 0x0000, 0xe356\n"
        ".hword 0x0081, 0x0a00, 0x4005, 0xe1a0\n"
        ".hword 0x1005, 0xe1a0, 0x000a, 0xea00\n"
        ".hword 0x0112, 0x4000, 0x1434, 0x0042\n"
        ".hword 0x6634, 0x0047, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0x0000, 0xfd6c, 0x004e\n"
        ".hword 0x0de4, 0x0042, 0x1404, 0x0015\n"
        ".hword 0x1ca0, 0x0042, 0xffff, 0x4b7f\n"
        ".hword 0x1cd4, 0x0042, 0x000c, 0xe596\n"
        ".hword 0x0000, 0xe350, 0x0026, 0x0a00\n"
        ".hword 0x0001, 0xe150, 0x006e, 0x0a00\n"
        ".hword 0x0e5e, 0xeb06, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x006a, 0x1a00\n"
        ".hword 0x001f, 0xea00, 0x0220, 0xe595\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0014, 0x9a00, 0x022c, 0xe595\n"
        ".hword 0x7104, 0xe080, 0x6000, 0xe597\n"
        ".hword 0x0000, 0xe356, 0x000b, 0x0a00\n"
        ".hword 0x0000, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1006, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0xa000, 0xe587\n"
        ".hword 0x022c, 0xe595, 0xa104, 0xe780\n"
        ".hword 0x0220, 0xe595, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe150, 0xffea, 0x8aff\n"
        ".hword 0x0000, 0xe355, 0xff6b, 0x1aff\n"
        ".hword 0x0000, 0xe3a0, 0xd024, 0xe28d\n"
        ".hword 0x8b02, 0xecbd, 0xd010, 0xe28d\n"
        ".hword 0x8ff0, 0xe8bd, 0x000c, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x0046, 0x1a00\n"
        ".hword 0x101c, 0xe286, 0x3018, 0xe596\n"
        ".hword 0x0006, 0xe891, 0x0001, 0xe3a0\n"
        ".hword 0x3003, 0xe041, 0x1103, 0xe3c2\n"
        ".hword 0x0143, 0xe151, 0x0035, 0xca00\n"
        ".hword 0x0000, 0xe351, 0x7081, 0x11a0\n"
        ".hword 0x7001, 0x03a0, 0x1103, 0xe3c2\n"
        ".hword 0x0007, 0xe151, 0x002f, 0xaa00\n"
        ".hword 0x0014, 0xe596, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x0103, 0xe202\n"
        ".hword 0x0101, 0xe350, 0xb001, 0xe3a0\n"
        ".hword 0x0001, 0x0a00, 0x000a, 0xe1a0\n"
        ".hword 0x002c, 0xea00, 0x0014, 0xe596\n"
        ".hword 0x1107, 0xe1a0, 0x2000, 0xe590\n"
        ".hword 0x3008, 0xe592, 0x2020, 0xe3a0\n"
        ".hword 0xff33, 0xe12f, 0x8000, 0xe1a0\n"
        ".hword 0x0018, 0xe286, 0x9000, 0xe3a0\n"
        ".hword 0x0005, 0xe890, 0x0002, 0xe150\n"
        ".hword 0x1008, 0x11a0, 0x000a, 0x0a00\n"
        ".hword 0x0000, 0xe351, 0xc000, 0x1590\n"
        ".hword 0x0004, 0xe280, 0xc000, 0x1581\n"
        ".hword 0x0002, 0xe150, 0x1004, 0xe281\n"
        ".hword 0xfff8, 0x1aff, 0x001c, 0xe596\n"
        ".hword 0x1018, 0xe596, 0x0001, 0xe040\n"
        ".hword 0x9140, 0xe1a0, 0x1018, 0xe596\n"
        ".hword 0x0000, 0xe351, 0x0003, 0x0a00\n"
        ".hword 0x0014, 0xe596, 0x2000, 0xe590\n"
        ".hword 0x200c, 0xe592, 0xff32, 0xe12f\n"
        ".hword 0x0109, 0xe088, 0x001c, 0xe586\n"
        ".hword 0x8018, 0xe586, 0x0020, 0xe596\n"
        ".hword 0x0103, 0xe200, 0x0007, 0xe180\n"
        ".hword 0x0020, 0xe586, 0x000b, 0xe1a0\n"
        ".hword 0x101c, 0xe596, 0x0000, 0xe351\n"
        ".hword 0x4000, 0x1581, 0x101c, 0xe596\n"
        ".hword 0x1004, 0xe281, 0x101c, 0xe586\n"
        ".hword 0x0000, 0xe350, 0x0010, 0x1596\n"
        ".hword 0x000c, 0x1584, 0x0005, 0xe1a0\n"
        ".hword 0xffaf, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x00201998, 1720)
extern "C" u32 __h18_lift_00201998(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00201998");
extern "C" u32 __h18_lift_00201998(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8cu);
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201a88; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00201a00; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32(r0, r1);
    r0 = 0x1u;
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
L_00201a00:;
    r0 = 0x0u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201a88; }
    r0 = __h18_call_0028686c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x80u), r0);
    r0 = 0x0u;
    r10 = r0;
    r7 = r0;
    _cfg_wr32((sp + 0x84u), r0);
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00383884(r0, r1, r2, r3);
    r0 = ((r0) & 0xFFFFu);
    /* nop */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x3u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r11 = r0;
    if (N == V) { goto L_00201aa8; }
    r4 = (r9) + ((r11 << 3u));
    r8 = (r4) + (0x100u);
    r0 = _cfg_rd16((r8 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201aa8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00201ac0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00201b1c; }
    goto L_00201bf0;
L_00201a88:;
    r0 = (~(0x0u));
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_0028df0c(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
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
L_00201aa8:;
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201bf0;
L_00201ac0:;
    r0 = _cfg_rd16((r8 + 0x6eu));
    r1 = 0x80u;
    _cfg_wr32((sp + 0x84u), r0);
    r4 = _cfg_rd32((r4 + 0x170u));
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x84u));
    r1 = 0x1u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = r4;
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201bf0;
L_00201b1c:;
    r10 = 0x1u;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd16((r8 + 0x6eu));
    /* nop */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x170u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_00201b78:;
    r0 = (r5) + (r4);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00201be4; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r8 + 0x6eu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00201be4; }
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x2u;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    if (!Z) { r7 = 0x1u; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0xau;
    /* nop */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x2u; }
    goto L_00201bf0;
L_00201be4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00201b78; }
L_00201bf0:;
    r0 = 0x0u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00201ec4; }
    if (N == V) { goto L_00201c2c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201c48; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00201ca4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00201dc8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00201ff0; }
    goto L_00201e38;
L_00201c2c:;
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_00201ef4; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00201f18; }
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!Z) { goto L_00201ff0; }
    goto L_00201fc0;
L_00201c48:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x65u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00201ff0; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    goto L_00201fec;
L_00201ca4:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r0 = (r0) | (r7); _cfg_logic_f(r0, N, Z);
    /* nop */
    if (Z) { r0 = __h18_call_001a1538(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r9 + 0x6u));
    r4 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201cfc; }
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x68u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
L_00201cf0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201d6c; }
    goto L_00201db0;
L_00201cfc:;
    /* nop */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201e0c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00201d4c; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_00201d90; }
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x6eu;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201db0;
L_00201d4c:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x67u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
L_00201d6c:;
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201dc8;
L_00201d90:;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x6du;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
L_00201db0:;
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_00201dc8:;
    /* nop */
    r0 = __h18_call_002f61a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201ff0; }
    r1 = 0x3u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = (r9) + ((r11 << 3u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x84u)); }
    if (Z) { r0 = __h18_call_002ed404(r0, r1, r2, r3); }
    /* nop */
    /* nop */
    goto L_00201ff0;
L_00201e0c:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x66u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201cf0;
L_00201e38:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0xbu;
    r1 = 0x64u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00201ff0; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201eac; }
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x2u;
L_00201ea0:;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = __h18_call_0029cedc(r0, r1, r2, r3);
    goto L_00201ff0;
L_00201eac:;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    goto L_00201ea0;
L_00201ec4:;
    /* nop */
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201ff0; }
    r0 = __h18_call_0029cedc(r0, r1, r2, r3);
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x2u;
    goto L_00201fec;
L_00201ef4:;
    r1 = 0xbu;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00201ff0;
L_00201f18:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_00201f4c; }
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x6au;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    goto L_00201f70;
L_00201f4c:;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r3 = 0x5u;
    r1 = 0x69u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
L_00201f70:;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00201ff0; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x3u;
    goto L_00201fec;
L_00201fc0:;
    r0 = 0x2u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00201ffc; }
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x10000u);
L_00201fe0:;
    _cfg_wr32(r0, r1);
    r1 = 0x64u;
    r0 = 0x0u;
L_00201fec:;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_00201ff0:;
    sp = (sp) + (0x8cu);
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
L_00201ffc:;
    r0 = _cfg_rd8((r9 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0020203c; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00383884(r0, r1, r2, r3);
    r0 = ((r0) & 0xFFFFu);
    r1 = 0x0u;
    r0 = __h18_call_00287ab4(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    _cfg_wr16((r0 + 0x62u), r5);
    _cfg_wr16((r0 + 0x60u), r5);
L_0020203c:;
    /* nop */
    r0 = __h18_call_002892a0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x10000u);
    goto L_00201fe0;
    return r0;
};

// DECOMP_FUNC(0x002b3cb0, 1792)
extern "C" u32 __h18_lift_002b3cb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b3cb0");
extern "C" u32 __h18_lift_002b3cb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x1u;
    r6 = r1;
    r10 = 0x0u;
    r9 = r0;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    r11 = r2;
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr8((sp + 0xcu), r12);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r7 = r12;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3e20; }
    r2 = (sp) + (0x8u);
    r0 = 0x0u;
    r3 = sp;
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32(sp, r1);
    _cfg_wr8((sp + 0x4u), r0);
    if (Z) { goto L_002b3d1c; }
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r10);
    _cfg_wr8((sp + 0x4u), r12);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr8((sp + 0xcu), r0);
L_002b3d1c:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3d5c; }
    r0 = _cfg_rd8((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3d5c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
L_002b3d58:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b3d5c:;
    r0 = _cfg_rd32(r8);
    r2 = 0x4u;
    r1 = 0x234u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_002b41f8; }
    r1 = r8;
    r4 = r9;
    r2 = r11;
    r3 = r9;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x421434u;
    r9 = 0x476634u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x148u), r10);
    _cfg_wr32((r0 + 0x14cu), r10);
    _cfg_wr32((r0 + 0x150u), r10);
    _cfg_wr32((r0 + 0x154u), r10);
    _cfg_wr32((r0 + 0x158u), r10);
    _cfg_wr32((r0 + 0x15cu), r10);
    _cfg_wr32((r0 + 0x160u), r10);
    _cfg_wr32((r0 + 0x164u), r10);
    _cfg_wr32((r0 + 0x168u), r10);
    r2 = _cfg_rd32((r0 + 0x16cu));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x16cu), r2);
    _cfg_wr32((r0 + 0x170u), r10);
    _cfg_wr32((r0 + 0x174u), r10);
    _cfg_wr32((r0 + 0x178u), r10);
    r0 = (r0 + 0x178u);
    _cfg_wr32((r0 + 0x4u), r10);
    _cfg_wr32((r0 + 0x8u), r10);
    r1 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) - (0x178u);
    s[16] = 0x3f800000u;
    _cfg_wr32((r0 + 0x188u), r1);
    r1 = _cfg_rd32(r9);
    s[17] = 0x0u;
    r5 = (r0) + (0x18cu);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_002b409c; }
    goto L_002b4050;
L_002b3e20:;
    r1 = _cfg_rd32((r2 + 0xe0u));
    r0 = (r2) + (0xe0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    _cfg_wr32((sp + 0x4u), r1);
    r5 = _cfg_rd32((r1 + 0x18u));
    r0 = r3;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x20u), r10); }
    if (Z) { goto L_002b3e64; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 6u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r0);
L_002b3e64:;
    r0 = (r7) & (0xc0000000u);
    r0 = (r0) | (r5);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32((sp + 0x20u));
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x1cu); }
    r0 = _cfg_rd32((sp + 0x4u));
    if (Z) { r5 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x18u));
    r7 = (r5) + ((r0 << 4u));
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (Z) { goto L_002b3ee4; }
L_002b3eac:;
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    r4 = (r0) + (0x40u);
    if (Z) { goto L_002b3ed8; }
    r2 = 0x801u;
    _cfg_wr32((r0 + 0x3cu), r2);
    r0 = __h18_call_0013e270(r0, r1, r2, r3);
L_002b3ed8:;
    r5 = (r5) + (0x10u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!Z) { goto L_002b3eac; }
L_002b3ee4:;
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x10u), r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r5 = (sp) + (0x8u);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(sp, r8);
    r3 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x1cu), r0);
    r2 = _cfg_rd8s(r9);
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = r10;
    r0 = __h18_call_0013dba8(r0, r1, r2, r3);
    r1 = sp;
    r7 = 0x1u;
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r7);
    if (Z) { goto L_002b3f54; }
    r3 = (sp) + (0x4u);
    r1 = r0;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((sp + 0xcu));
    _cfg_wr8((sp + 0xcu), r0);
    _cfg_wr8((sp + 0x4u), r2);
L_002b3f54:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3f94; }
    r0 = _cfg_rd8((sp + 0x4u));
    r5 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3f94; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b3f94:;
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = _cfg_rd32((sp + 0x14u));
    r5 = r7;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r2 = (r0) - (r1); }
    r3 = (r0) - (r1);
    if (C && !Z) { r2 = (r2 << 25u); }
    if (C && !Z) { r2 = (r2 >> 31u); }
    if (!C || Z) { r2 = 0x0u; }
    r0 = (r2) + (0x1u);
    r2 = (r7) + (_cfg_asr32(r3, 6u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_002b3fd4; }
L_002b3fc8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b3fc8; }
L_002b3fd4:;
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x18u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b3ff8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b3ff8:;
    r0 = r4;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    r1 = r0;
    if (C && !Z) { r2 = (r1) - (r0); }
    r1 = (r0) - (r1);
    if (C && !Z) { r2 = (r2 << 25u); }
    r1 = (r5) + (_cfg_asr32(r1, 6u));
    if (C && !Z) { r2 = (r2 >> 31u); }
    if (!C || Z) { r2 = 0x0u; }
    r0 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r7 = 0x0u;
    if (Z || (N != V)) { goto L_002b4038; }
L_002b402c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b402c; }
L_002b4038:;
    r0 = r8; _cfg_logic_f(r0, N, Z);
    if (!Z) { r1 = r4; _cfg_logic_f(r1, N, Z); }
    if (!Z) { r2 = _cfg_rd32(r0); }
    if (!Z) { r2 = _cfg_rd32((r2 + 0xcu)); }
    if (Z) { goto L_002b3d5c; }
    goto L_002b3d58;
L_002b4050:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b409c; }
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
L_002b409c:;
    r1 = 0x4efd6cu;
    r0 = r5;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r5 = (r5) + (0x30u);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002b4104; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b4104; }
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
L_002b4104:;
    r1 = 0x4efd6cu;
    r0 = r5;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), r10);
    r5 = (r5 + 0x30u);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x4u), r0);
    r5 = (r5) - (0x1ecu);
    r2 = (r5) + (0x218u);
    _cfg_wr8((r5 + 0x1f4u), r10);
    _cfg_wr8((r5 + 0x1f5u), r0);
    _cfg_wr8((r5 + 0x1f6u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x2u; }
    r0 = (r0) | (r1);
    _cfg_wr8((r5 + 0x1f7u), r0);
    _cfg_wr32((r5 + 0x1f8u), r10);
    _cfg_wr32((r5 + 0x1fcu), r10);
    _cfg_wr32((r5 + 0x200u), r10);
    r1 = _cfg_rd32((r5 + 0x204u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x204u), r1);
    _cfg_wr32((r5 + 0x208u), r10);
    _cfg_wr32((r5 + 0x20cu), r10);
    _cfg_wr32((r5 + 0x210u), r10);
    r1 = _cfg_rd32((r5 + 0x214u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x214u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd8((r11 + 0xd4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r5 + 0x1f6u), r0);
    r0 = 0x420e4cu;
    goto L_002b41c0;
L_002b41c0:;
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x220u), r1);
    r1 = _cfg_rd8((sp + 0xcu));
    _cfg_wr8((r5 + 0x224u), r1);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr32((r5 + 0x22cu), r0);
    _cfg_wr32((r5 + 0x228u), r10);
    _cfg_wr8((r5 + 0x230u), r7);
    _cfg_wr8((r5 + 0x231u), r10);
    if (Z) { r0 = _cfg_rd32((r5 + 0x220u)); }
    if (Z) { _cfg_wr32((r0 + 0xcu), r5); }
L_002b41f8:;
    r0 = _cfg_rd32(r5);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4360; }
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = r5;
    r4 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4240; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002b4360; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002b4360; }
L_002b4240:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b4360; }
    r2 = _cfg_rd32((r6 + 0x18u));
    { u32 _a = (r6 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r11 = 0x1u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b433c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0 << 1u); }
    if (Z) { r7 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_002b433c; }
    r0 = _cfg_rd32((r6 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b429c; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_002b42a4; }
L_002b429c:;
    r11 = r10;
    goto L_002b4354;
L_002b42a4:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = (r7 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r6) + (0x18u);
    r9 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_002b4304; }
L_002b42d8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002b42d8; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r1 = _cfg_rd32((r6 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_002b4304:;
    r1 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4320; }
    r0 = _cfg_rd32((r6 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b4320:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r6 + 0x1cu), r0);
    _cfg_wr32((r6 + 0x18u), r8);
    r0 = _cfg_rd32((r6 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r7);
    _cfg_wr32((r6 + 0x20u), r0);
L_002b433c:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r6 + 0x1cu), r0);
L_002b4354:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x10u)); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r0); }
L_002b4360:;
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b43a0; }
    r0 = _cfg_rd8((sp + 0xcu));
    r4 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b43a0; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002b43a0:;
    sp = (sp) + (0x24u);
    r0 = r5;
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
};

// DECOMP_FUNC(0x00301428, 1880)
extern "C" u32 __h18_lift_00301428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00301428");
extern "C" u32 __h18_lift_00301428(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0x24u);
    r6 = _cfg_rd32((r0 + 0x20u));
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _a = (r9 + 0x18u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r6 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301764; }
    r2 = (r6) + (0x10u);
    r0 = _cfg_rd32((r6 + 0x20u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r7 = _cfg_rd32((r6 + 0x1cu));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x1cu), r1);
    r0 = _cfg_rd8((r6 + 0x9cu));
    s[16] = 0x0u;
    _cfg_wr32((sp + 0x18u), r0);
    r0 = 0x4ea91cu;
    s[21] = _cfg_rd32((r6 + 0xe8u));
    s[23] = _cfg_rd32((r6 + 0xf4u));
    s[22] = _cfg_rd32((r6 + 0xe4u));
    s[17] = _cfg_rd32((r6 + 0xd8u));
    _cfg_wr32((r0 + 0xcu), r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003014bc; }
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r11 = 0x0u; }
    if (Z || (N != V)) { goto L_00301590; }
L_003014bc:;
    r0 = _cfg_rd32((r9 + 0x10u));
    s[18] = 0x3f8ccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030151c; }
    r0 = _cfg_rd8((r6 + 0xbdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030151c; }
    s[0] = s[16];
    s[1] = _cfg_rd32((r6 + 0x28u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { r11 = _cfg_rd32((r9 + 0x4u)); }
    if (Z || (N != V)) { goto L_00301590; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r6 + 0x28u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    goto L_00301590;
L_0030151c:;
    s[0] = s[16];
    s[1] = _cfg_rd32((r6 + 0x28u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00301560; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r6 + 0x28u));
    s[1] = _cfg_rd32((r6 + 0x24u));
    s[2] = _cfg_rd32((r9 + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r9 + 0x14u), s[2]);
    s[0] = s[2];
    goto L_00301574;
L_00301560:;
    s[0] = _cfg_rd32((r6 + 0x24u));
    s[1] = _cfg_rd32((r9 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_00301574:;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r11 = s[1];
    s[1] = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_00301590:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_00301764; }
    s[24] = s[16];
    s[27] = 0x3f000000u;
    s[28] = 0x40000000u;
    s[29] = 0x40c90fdbu;
    s[25] = 0x3f800000u;
L_003015b0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((sp + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003015e0; }
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x1u)); }
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_0024b9d0(r0, r1, r2, r3);
L_003015e0:;
    r8 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_add_f(r8, 0x2u, N, Z, C, V);
    if (Z) { goto L_00301750; }
    (void)_cfg_add_f(r8, 0x1u, N, Z, C, V);
    if (Z) { goto L_00301790; }
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[0] = r8;
    r1 = (sp) + (0x8u);
    r2 = 0x4ea81cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r0 = (r2) + (0x110u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    lr = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    _cfg_wr32(_b + 12u, lr);
    }
    r1 = (r2) + (0x110u);
    r0 = (r2) + (0x100u);
    s[0] = _cfg_rd32((r5 + 0xcu));
    r3 = (r2) + (0x100u);
    r12 = r3;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[22]) * _cfg_f32(s[1])));
    _cfg_vcmp_f(s[24], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_rd32((r5 + 0x4u));
    if (!Z && (N == V)) { s[0] = s[24]; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[21]));
    _cfg_wr32((r5 + 0x4u), s[1]);
    s[2] = _cfg_rd32(r5);
    s[3] = _cfg_rd32((r5 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x100u), s[2]);
    _cfg_wr32((r2 + 0x104u), s[1]);
    _cfg_wr32((r2 + 0x108u), s[0]);
    _cfg_wr32((r2 + 0x10cu), s[16]);
    s[1] = _cfg_rd32((r2 + 0x100u));
    s[0] = _cfg_rd32((r2 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[3] = _cfg_rd32((r3 + 0xcu));
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32((r3 + 0x4u));
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003016f0; }
    s[0] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    _cfg_wr32((r5 + 0x10u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[17]));
    s[1] = s[17];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x4u), s[1]);
L_003016f0:;
    r3 = (sp) + (0x8u);
    r2 = r8;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    r1 = r4;
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = __h18_call_0024afec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    _cfg_wr32((r4 + 0x10u), r0);
L_00301750:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    r5 = (r5) + (0x20u);
    r4 = (r4) + (0x28u);
    if (!C) { goto L_003015b0; }
L_00301764:;
    sp = (sp) + (0x24u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    sp += 56u;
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
L_00301790:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301750; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0xd4u));
    s[3] = _cfg_rd32((r6 + 0xd0u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[18] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[27]));
    s[26] = s[28];
    s[19] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[25]));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[27]));
    r1 = 0x4ea81cu;
    r0 = (r1) + (0x100u);
    _cfg_wr32((r1 + 0x100u), s[20]);
    _cfg_wr32((r1 + 0x104u), s[19]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    _cfg_wr32((r1 + 0x10cu), s[16]);
    s[2] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[3] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00301844; }
    s[1] = s[3];
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[4] = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r0, s[3]);
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[4] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[4]);
L_00301844:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003018c0; }
    r2 = (r1) + (0x140u);
    s[5] = _cfg_rd32((r1 + 0x100u));
    s[14] = _cfg_rd32((r1 + 0x14cu));
    r3 = (r1) + (0x104u);
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    }
    r0 = (r1) + (0x100u);
    s[12] = _cfg_rd32((r1 + 0x15cu));
    s[6] = _cfg_rd32((r1 + 0x150u));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[14]));
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32((r1 + 0x154u));
    s[10] = _cfg_rd32((r1 + 0x158u));
    s[13] = _cfg_rd32((r1 + 0x16cu));
    s[7] = _cfg_rd32((r1 + 0x160u));
    s[9] = _cfg_rd32((r1 + 0x164u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[11] = _cfg_rd32((r1 + 0x168u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_003018c0:;
    r8 = r1;
    r1 = (r1) + (0x100u);
    r0 = 0x0u;
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    s[16] = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    _cfg_wr32(_b + 8u, s[20]);
    }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0xe0u));
    s[3] = _cfg_rd32((r6 + 0xdcu));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0xcu), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0xf0u));
    s[3] = _cfg_rd32((r6 + 0xecu));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(-(_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r5 + 0x10u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0xccu));
    s[2] = _cfg_rd32((r6 + 0xc8u));
    r0 = (r8) + (0x100u);
    s[3] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x10cu), s[16]);
    s[26] = s[24];
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    _cfg_wr32(_b + 8u, s[20]);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r6 + 0xdcu));
    _cfg_vcmp_f(s[1], s[24], N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00301978; }
    s[1] = _cfg_rd32((r8 + 0x100u));
    s[3] = _cfg_rd32((r8 + 0x104u));
    s[2] = _cfg_rd32((r8 + 0x108u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((r8 + 0x100u), s[1]);
    _cfg_wr32((r8 + 0x104u), s[3]);
    _cfg_wr32((r8 + 0x108u), s[2]);
L_00301978:;
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003019e4; }
    s[2] = s[0];
    s[1] = s[0];
    _cfg_wr32((r8 + 0x110u), s[0]);
    r1 = (r8) + (0x110u);
    _cfg_wr32((r8 + 0x114u), s[2]);
    _cfg_wr32((r8 + 0x118u), s[1]);
    _cfg_wr32((r8 + 0x11cu), s[26]);
    s[0] = _cfg_rd32((r8 + 0x100u));
    s[1] = _cfg_rd32((r8 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x104u));
    s[1] = _cfg_rd32((r8 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x108u));
    s[1] = _cfg_rd32((r8 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r8 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x10cu), s[0]);
    goto L_00301a98;
L_003019e4:;
    s[2] = s[0];
    s[1] = s[0];
    _cfg_wr32((r8 + 0x110u), s[0]);
    r1 = (r8) + (0x110u);
    r0 = (r8) + (0x100u);
    _cfg_wr32((r8 + 0x114u), s[2]);
    _cfg_wr32((r8 + 0x118u), s[1]);
    _cfg_wr32((r8 + 0x11cu), s[26]);
    s[0] = _cfg_rd32((r8 + 0x100u));
    s[1] = _cfg_rd32((r8 + 0x110u));
    r2 = (r8) + (0x110u);
    r12 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r3 = (r8) + (0x100u);
    _cfg_wr32((r8 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x104u));
    s[1] = _cfg_rd32((r8 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r8 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32(r3);
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r3, s[0]);
    s[0] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r12 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r12 + 0xcu));
    s[0] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0xcu), s[0]);
L_00301a98:;
    r0 = (r8) + (0x100u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r8 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0x6cu));
    r0 = _cfg_rd32((sp + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = (r5) + (0x18u); }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x14u), s[2]);
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[24]); _cfg_wr32(_b + 4u, s[25]); } }
    if (Z) { goto L_00301b34; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0x98u));
    r0 = _cfg_rd32((sp + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[25]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x1cu), s[2]);
    if (!Z) { _cfg_wr32((r5 + 0x18u), s[24]); }
    if (!Z) { goto L_00301b34; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = s[29];
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x18u), s[0]);
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    /* nop/hint */
    if (Z) { goto L_00301b34; }
    s[0] = _cfg_rd32((r5 + 0x1cu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x1cu), s[0]);
L_00301b34:;
    r2 = 0x0u;
    r3 = r4;
    r1 = r6;
    r0 = r3;
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    r11 = (r11) - (0x1u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    goto L_00301750;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00231f80, 1896)
extern "C" u32 __h18_lift_00231f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231f80");
extern "C" u32 __h18_lift_00231f80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x94u);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1u;
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r8 = 0x44cdc8u;
    s[1] = 0x3b800000u;
    r0 = _cfg_rd32((r8 + 0x10u));
    r0 = (0x100u) - (r0);
    s[0] = r0;
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    _cfg_wr32((sp + 0x90u), r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327c4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327ec(r0, r1, r2, r3);
    s[19] = 0x0u;
    s[16] = _cfg_rd32(r0);
    s[18] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x8cu), s[19]);
    _cfg_wr32((sp + 0x88u), s[19]);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (Z) { goto L_00232028; }
    r1 = (sp) + (0x88u);
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
L_00232028:;
    s[20] = 0x3f800000u;
    s[0] = s[20];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r8 + 0x10u));
    r2 = 0x8u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x1cu;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((sp + 0x88u));
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r9 = 0x529u;
    r6 = (r4) + (0x12000u);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    r6 = (r6) + (0x268u);
    if (!Z) { goto L_002320c8; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002322d4; }
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327c4(r0, r1, r2, r3);
    r1 = r0;
    r3 = (sp) + (0x8u);
    r2 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00250b4c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
L_002320c8:;
    r0 = 0x12268u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232178; }
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_002335c0(r0, r1, r2, r3);
    s[0] = r0;
    r1 = 0xfb4u;
    r0 = 0x1cu;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    s[3] = _cfg_rd32((sp + 0x88u));
    s[0] = r1;
    s[1] = r2;
    s[2] = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r0 + 0xcu));
    s[4] = s[20];
    r2 = r6;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r1 = _cfg_rd16s(r0);
    r1 = (r1) + ((r1 >> 31u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[3] = s[19];
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[2] = 0x3f000000u;
    r0 = s[1];
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    s[1] = r0;
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[16]) * _cfg_f32(s[2])));
    s[2] = s[17];
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = s[5];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_00232178:;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = 0x44ea00u;
    r2 = r0;
    r1 = 0x6u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r11 = 0x1u;
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = r3;
    r1 = 0xfa0u;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r3 = 0x0u;
    r2 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = (r11) + (0xfa0u);
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r3 = 0x0u;
    r1 = 0xfa2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = r3;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    r3 = 0x0u;
    r1 = 0xfa3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = r3;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x6u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    r5 = 0xfa5u;
    r6 = (r5) + (0x3u);
L_00232224:;
    r0 = _cfg_rd32((r8 + 0x10u));
    r3 = 0x0u;
    r2 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = r5;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232224; }
    r5 = 0xfa9u;
    r6 = (r5) + (0x3u);
L_00232254:;
    r0 = _cfg_rd32((r8 + 0x10u));
    r3 = 0x0u;
    r2 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = r5;
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232254; }
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    if (Z) { goto L_00232348; }
L_0023228c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (!Z) { goto L_002326bc; }
    goto L_00232360;
L_002322d4:;
    r0 = r9;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00232324; }
    r0 = r11;
    r0 = __h18_call_002891e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00232324; }
    s[1] = s[18];
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r0 = __h18_call_002e0328(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002320c8;
L_00232324:;
    r1 = (0x23232cu) + (0x2d8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002320c8;
L_00232348:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0023228c; }
    goto L_002326bc;
L_00232360:;
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002323b0; }
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002891e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002326bc; }
    r0 = (r4) + (0x12000u);
    r5 = 0x0u;
    r10 = (r7) + (0xd00u);
    _cfg_wr32((sp + 0x90u), r0);
L_0023239c:;
    r6 = (r4) + (r5);
    r0 = _cfg_rd8s((r6 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232468; }
    goto L_002324b0;
L_002323b0:;
    r0 = r9;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002326bc; }
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = __h18_call_002327d8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002891e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002326bc; }
    r0 = _cfg_rd8s((r4 + 0x58u));
    r5 = 0xfb7u;
    r1 = (r4) + (0x2u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232404; }
    r0 = (r0) - (0x1u);
    r5 = (r5) + (0x5u);
    _cfg_wr8((r1 + 0x56u), r0);
L_00232404:;
    r6 = (r4) + (0x730u);
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((sp + 0x88u));
    r0 = r6;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = s[0];
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((sp + 0x8cu));
    _cfg_wr32(sp, r11);
    r3 = _cfg_rd32((r8 + 0x10u));
    r1 = r4;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = s[0];
    r0 = __h18_call_0039fd54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002326bc;
L_00232468:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023247c; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { goto L_00232498; }
    goto L_002324b0;
L_0023247c:;
    r1 = _cfg_rd8((r10 + 0x5au));
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (Z) { goto L_002326e0; }
    r1 = _cfg_rd8s((r4 + 0x59u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002324b0; }
    goto L_002326e0;
L_00232498:;
    r1 = _cfg_rd8((r10 + 0x5au));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_002326d8; }
    r1 = _cfg_rd8s((r4 + 0x57u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002326d8; }
L_002324b0:;
    r7 = (r5) + (0xf00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = (r7) + (0xb5u);
    if (Z || (N != V)) { goto L_002324cc; }
    r0 = (r0) - (0x1u);
    r7 = (r7) + (0x5u);
    _cfg_wr8((r6 + 0x56u), r0);
L_002324cc:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r9 = (r0) + (0x400u);
    r9 = (r9) + (0x218u);
    r0 = r9;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((sp + 0x88u));
    r0 = r9;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r8 = s[0];
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = r0;
    s[0] = r1;
    s[1] = _cfg_rd32((sp + 0x8cu));
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = s[0];
    if (!Z) { goto L_00232560; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023254c; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x5au)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00232558; }
    goto L_00232614;
L_0023254c:;
    r0 = _cfg_rd8((r4 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232594; }
L_00232558:;
    r0 = 0x122e8u;
    _cfg_wr8((r0 + r6), r11);
L_00232560:;
    r0 = 0x122e8u;
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232694; }
    r0 = 0x44cdc8u;
    _cfg_wr32(sp, r11);
    r1 = r8;
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = r7;
    r0 = __h18_call_0039fd54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002326b0;
L_00232594:;
    r0 = _cfg_rd32((sp + 0x90u));
    r3 = _cfg_rd32((r0 + 0x264u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232684; }
L_002325a8:;
    r1 = (r4) + ((r0 << 2u));
    r1 = (r1) + (0x10000u);
    r1 = (r1) + (0x2100u);
    r12 = _cfg_rd16((r1 + 0xe4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002325f4; }
    r12 = _cfg_rd16s((r1 + 0xe6u));
    r1 = _cfg_rd8s((r4 + 0x60u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_002325f4; }
    r1 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_00232684; }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x10000u);
    r0 = (r0) + (0x2100u);
    r0 = _cfg_rd16((r0 + 0xe2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232684; }
    goto L_00232558;
L_002325f4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002325a8; }
    goto L_00232684;
L_00232614:;
    r0 = _cfg_rd32((sp + 0x90u));
    r1 = _cfg_rd32((r0 + 0x264u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232684; }
L_00232628:;
    r3 = (r4) + ((r0 << 2u));
    r3 = (r3) + (0x10000u);
    r3 = (r3) + (0x2100u);
    r12 = _cfg_rd16((r3 + 0xe4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232678; }
    r12 = _cfg_rd16s((r3 + 0xe6u));
    r3 = _cfg_rd8s((r4 + 0x60u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00232678; }
    r3 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00232684; }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x10000u);
    r0 = (r0) + (0x2100u);
    r0 = _cfg_rd16((r0 + 0xeau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00232684; }
    goto L_00232558;
L_00232678:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00232628; }
L_00232684:;
    r1 = 0x122e8u;
    r0 = 0x0u;
    _cfg_wr8((r1 + r6), r0);
    goto L_00232560;
L_00232694:;
    r0 = 0x80u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = 0x44cdc8u;
    r1 = r8;
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = r7;
    r0 = __h18_call_0039f858(r0, r1, r2, r3);
L_002326b0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0023239c; }
L_002326bc:;
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    sp = (sp) + (0x94u);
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
L_002326d8:;
    r5 = 0x4u;
    goto L_0023239c;
L_002326e0:;
    r5 = 0x2u;
    goto L_0023239c;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003e138c, 1900)
extern "C" __attribute__((naked)) void func_003e138c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff7, 0xe92d, 0x6001, 0xe1a0\n"
        ".hword 0x8b04, 0xed2d, 0xd068, 0xe24d\n"
        ".hword 0x0008, 0xe591, 0x1001, 0xe3a0\n"
        ".hword 0x0028, 0xe58d, 0x0028, 0xe590\n"
        ".hword 0x0000, 0xe1d1, 0x0001, 0x03a0\n"
        ".hword 0x0000, 0x13a0, 0x0058, 0xe58d\n"
        ".hword 0x0000, 0xe596, 0x100c, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x8000, 0xe1a0, 0x0000, 0xe596\n"
        ".hword 0x1014, 0xe590, 0x0006, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0xb000, 0xe1a0\n"
        ".hword 0x0000, 0xe596, 0x5000, 0xe3a0\n"
        ".hword 0x101c, 0xe590, 0x0006, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe280\n"
        ".hword 0x9aed, 0xed9f, 0x0600, 0xe890\n"
        ".hword 0x0028, 0xe59d, 0x8aeb, 0xeddf\n"
        ".hword 0x8aeb, 0xed9f, 0x1024, 0xe590\n"
        ".hword 0x20ff, 0xe201, 0x0001, 0xe352\n"
        ".hword 0x0059, 0x0a00, 0x0000, 0xe352\n"
        ".hword 0x00f6, 0x0a00, 0x0009, 0xe15a\n"
        ".hword 0x00f0, 0x0a00, 0x0010, 0xe596\n"
        ".hword 0x0008, 0xe280, 0x0090, 0xe890\n"
        ".hword 0x0007, 0xe154, 0x0008, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x2005, 0xe1a0\n"
        ".hword 0x1006, 0xe1a0, 0x3000, 0xe590\n"
        ".hword 0x3000, 0xe593, 0xff33, 0xe12f\n"
        ".hword 0x4004, 0xe284, 0x0007, 0xe154\n"
        ".hword 0xfff6, 0x1aff, 0x2004, 0xe598\n"
        ".hword 0x0305, 0xe082, 0x003c, 0xe590\n"
        ".hword 0x0001, 0xe310, 0x018b, 0x0a00\n"
        ".hword 0x1028, 0xe59d, 0x001c, 0xe5b1\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x1080\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x1205, 0xe080, 0x0028, 0xe5b1\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x1080\n"
        ".hword 0x100c, 0xe590, 0x0001, 0xe371\n"
        ".hword 0x015f, 0x0a00, 0x0004, 0xe59b\n"
        ".hword 0x2301, 0xe082, 0x7301, 0xe080\n"
        ".hword 0x0004, 0xe59b, 0x1004, 0xe598\n"
        ".hword 0xc080, 0xe59d, 0x4305, 0xe080\n"
        ".hword 0x3305, 0xe081, 0x2004, 0xe58d\n"
        ".hword 0x202c, 0xe28d, 0x1004, 0xe1a0\n"
        ".hword 0x000c, 0xe1a0, 0x7000, 0xe58d\n"
        ".hword 0x091e, 0xeb00, 0x102c, 0xe28d\n"
        ".hword 0x0a0d, 0xeddd, 0x02cc, 0xe59f\n"
        ".hword 0x1a02, 0xec91, 0x0a01, 0xee21\n"
        ".hword 0x0aa1, 0xee01, 0x0aa0, 0xee00\n"
        ".hword 0x1a10, 0xee10, 0x0000, 0xe151\n"
        ".hword 0x000e, 0xaa00, 0x1ac9, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x1ac9, 0xeef4\n"
        ".hword 0x0a68, 0x3eb0, 0x0a48, 0x2eb0\n"
        ".hword 0xfa10, 0xeef1, 0x0a0b, 0xed8d\n"
        ".hword 0x0ac9, 0xeef4, 0x0a68, 0x3eb0\n"
        ".hword 0x0a48, 0x2eb0, 0xfa10, 0xeef1\n"
        ".hword 0x0a0c, 0xed8d, 0x0a68, 0x3eb0\n"
        ".hword 0x0a48, 0x2eb0, 0x0a0d, 0xed8d\n"
        ".hword 0x302c, 0xe28d, 0x0007, 0xe893\n"
        ".hword 0x3030, 0xe284, 0x0007, 0xe883\n"
        ".hword 0x2030, 0xe284, 0x1004, 0xe1a0\n"
        ".hword 0x0009, 0xe1a0, 0x6f7e, 0xebf9\n"
        ".hword 0x003c, 0xe594, 0x0e7e, 0xe3c0\n"
        ".hword 0x1008, 0xe200, 0x003c, 0xe584\n"
        ".hword 0x11a1, 0xe1b0, 0x0149, 0x1a00\n"
        ".hword 0x0137, 0xea00, 0x0009, 0xe15a\n"
        ".hword 0x0098, 0x0a00, 0x0010, 0xe596\n"
        ".hword 0x0008, 0xe280, 0x0090, 0xe890\n"
        ".hword 0x0007, 0xe154, 0x0008, 0x0a00\n"
        ".hword 0x0000, 0xe594, 0x2005, 0xe1a0\n"
        ".hword 0x1006, 0xe1a0, 0x3000, 0xe590\n"
        ".hword 0x3000, 0xe593, 0xff33, 0xe12f\n"
        ".hword 0x4004, 0xe284, 0x0007, 0xe154\n"
        ".hword 0xfff6, 0x1aff, 0x2004, 0xe598\n"
        ".hword 0x0305, 0xe082, 0x003c, 0xe590\n"
        ".hword 0x0001, 0xe310, 0x006e, 0x0a00\n"
        ".hword 0x1028, 0xe59d, 0x001c, 0xe5b1\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x1080\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x0a00\n"
        ".hword 0x1205, 0xe080, 0x0028, 0xe5b1\n"
        ".hword 0x0000, 0xe350, 0x4001, 0x1080\n"
        ".hword 0x0000, 0x1a00, 0x4000, 0xe3a0\n"
        ".hword 0x100c, 0xe594, 0x0001, 0xe371\n"
        ".hword 0x0015, 0x0a00, 0x0004, 0xe59b\n"
        ".hword 0x3301, 0xe082, 0x0301, 0xe080\n"
        ".hword 0x0000, 0xe58d, 0x2004, 0xe594\n"
        ".hword 0x0004, 0xe59b, 0x1004, 0xe598\n"
        ".hword 0xc080, 0xe59d, 0x2020, 0xe202\n"
        ".hword 0x4305, 0xe080, 0x7305, 0xe081\n"
        ".hword 0x22a2, 0xe1b0, 0x3004, 0xe58d\n"
        ".hword 0x3007, 0xe1a0, 0x201c, 0xe28d\n"
        ".hword 0x1004, 0xe1a0, 0x000c, 0xe1a0\n"
        ".hword 0x0012, 0x0a00, 0x0a04, 0xeb00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0010, 0xea00, 0x0058, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x136e, 0xebf9, 0x0000, 0xe58d\n"
        ".hword 0xf000, 0xe320, 0x136b, 0xebf9\n"
        ".hword 0x3000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xffe3, 0xeaff, 0x000c, 0xe596\n"
        ".hword 0x10bc, 0xe280, 0x304c, 0xe280\n"
        ".hword 0x1000, 0xe58d, 0xffde, 0xeaff\n"
        ".hword 0xf000, 0xe320, 0x0911, 0xeb00\n"
        ".hword 0x0a07, 0xeddd, 0x0a08, 0xed9d\n"
        ".hword 0x1a09, 0xed9d, 0x1aa0, 0xee60\n"
        ".hword 0x00f8, 0xe59f, 0x1a00, 0xee40\n"
        ".hword 0x1a01, 0xee41, 0x1a90, 0xee11\n"
        ".hword 0x0000, 0xe151, 0x000e, 0xaa00\n"
        ".hword 0x0ac9, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x0ac9, 0xeeb4, 0x0a68, 0x3ef0\n"
        ".hword 0x0a48, 0x2ef0, 0xfa10, 0xeef1\n"
        ".hword 0x1ac9, 0xeeb4, 0x0a07, 0xedcd\n"
        ".hword 0x0a68, 0x3eb0, 0x0a48, 0x2eb0\n"
        ".hword 0xfa10, 0xeef1, 0x0a08, 0xed8d\n"
        ".hword 0x0a68, 0x3eb0, 0x0a48, 0x2eb0\n"
        ".hword 0x0a09, 0xed8d, 0x0020, 0xe28d\n"
        ".hword 0x0006, 0xe890, 0x0034, 0xe284\n"
        ".hword 0x0a0c, 0xedc4, 0x0006, 0xe880\n"
        ".hword 0x2030, 0xe287, 0x1004, 0xe1a0\n"
        ".hword 0x0009, 0xe1a0, 0x6f0a, 0xebf9\n"
        ".hword 0x003c, 0xe594, 0x0e7e, 0xe3c0\n"
        ".hword 0x1008, 0xe200, 0x003c, 0xe584\n"
        ".hword 0x11a1, 0xe1b0, 0x0010, 0x1a00\n"
        ".hword 0x1c06, 0xe3c0, 0x103c, 0xe584\n"
        ".hword 0x0a0d, 0xedd4, 0x0a0c, 0xed94\n"
        ".hword 0x0030, 0xe284, 0x0a60, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0a02, 0x0dd0\n"
        ".hword 0x0a60, 0x0eb4, 0xfa10, 0x0ef1\n"
        ".hword 0x0005, 0x1a00, 0x1b01, 0xe381\n"
        ".hword 0x103c, 0xe584, 0x0000, 0xe590\n"
        ".hword 0x05fe, 0xe350, 0x0c02, 0x0381\n"
        ".hword 0x003c, 0x0584, 0x0014, 0xe596\n"
        ".hword 0x0008, 0xe280, 0x0090, 0xe890\n"
        ".hword 0x0007, 0xe154, 0x000d, 0x0a00\n"
        ".hword 0x2005, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x0003, 0xea00, 0x0000, 0x0000\n"
        ".hword 0x37be, 0xb586, 0x37be, 0x3586\n"
        ".hword 0x37be, 0x3586, 0x0000, 0xe594\n"
        ".hword 0x3000, 0xe590, 0x3000, 0xe593\n"
        ".hword 0xff33, 0xe12f, 0x4004, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xfff1, 0x1aff\n"
        ".hword 0x9030, 0xe289, 0x0009, 0xe15a\n"
        ".hword 0x5001, 0xe285, 0xff66, 0x1aff\n"
        ".hword 0xd068, 0xe28d, 0x8b04, 0xecbd\n"
        ".hword 0xd00c, 0xe28d, 0x8ff0, 0xe8bd\n"
        ".hword 0x0009, 0xe15a, 0xfff9, 0x0aff\n"
        ".hword 0x0010, 0xe596, 0x0008, 0xe280\n"
        ".hword 0x0090, 0xe890, 0x0007, 0xe154\n"
        ".hword 0x0008, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x2005, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x3000, 0xe590, 0x3000, 0xe593\n"
        ".hword 0xff33, 0xe12f, 0x4004, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xfff6, 0x1aff\n"
        ".hword 0x2004, 0xe598, 0x0305, 0xe082\n"
        ".hword 0x003c, 0xe590, 0x0001, 0xe310\n"
        ".hword 0x0062, 0x0a00, 0x1028, 0xe59d\n"
        ".hword 0x001c, 0xe5b1, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x1080, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x1205, 0xe080\n"
        ".hword 0x0028, 0xe5b1, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x1080, 0x100c, 0xe590\n"
        ".hword 0x0001, 0xe371, 0x0036, 0x0a00\n"
        ".hword 0x0004, 0xe59b, 0x3301, 0xe082\n"
        ".hword 0x4301, 0xe080, 0x0004, 0xe59b\n"
        ".hword 0x2004, 0xe1a0, 0x1004, 0xe598\n"
        ".hword 0xc080, 0xe59d, 0x4305, 0xe080\n"
        ".hword 0x7305, 0xe081, 0x20f0, 0xe1cd\n"
        ".hword 0x3007, 0xe1a0, 0x2008, 0xe28d\n"
        ".hword 0x1004, 0xe1a0, 0x000c, 0xe1a0\n"
        ".hword 0x088c, 0xeb00, 0x1008, 0xe28d\n"
        ".hword 0x0a04, 0xed9d, 0x0114, 0xe51f\n"
        ".hword 0x0a02, 0xecd1, 0x1aa0, 0xee60\n"
        ".hword 0x1a01, 0xee41, 0x1a00, 0xee40\n"
        ".hword 0x1a90, 0xee11, 0x0000, 0xe151\n"
        ".hword 0x000e, 0xaa00, 0x0ac9, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x1ac9, 0xeeb4\n"
        ".hword 0x0a68, 0x3ef0, 0x0a48, 0x2ef0\n"
        ".hword 0xfa10, 0xeef1, 0x0a02, 0xedcd\n"
        ".hword 0x0ac9, 0xeeb4, 0x0a68, 0x3ef0\n"
        ".hword 0x0a48, 0x2ef0, 0xfa10, 0xeef1\n"
        ".hword 0x0a03, 0xedcd, 0x0a68, 0x3eb0\n"
        ".hword 0x0a48, 0x2eb0, 0x0a04, 0xed8d\n"
        ".hword 0x2a10, 0xee10, 0x00d8, 0xe1cd\n"
        ".hword 0x3030, 0xe284, 0x0007, 0xe883\n"
        ".hword 0x2030, 0xe287, 0x1004, 0xe1a0\n"
        ".hword 0x0009, 0xe1a0, 0x6e86, 0xebf9\n"
        ".hword 0x003c, 0xe594, 0x0e7e, 0xe3c0\n"
        ".hword 0x1008, 0xe200, 0x003c, 0xe584\n"
        ".hword 0x11a1, 0xe1b0, 0x001f, 0x1a00\n"
        ".hword 0x000d, 0xea00, 0x0058, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x12b0, 0xebf9, 0x4000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x12ad, 0xebf9\n"
        ".hword 0x3000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xffc1, 0xeaff, 0x000c, 0xe596\n"
        ".hword 0x40bc, 0xe280, 0x304c, 0xe280\n"
        ".hword 0xffbd, 0xeaff, 0x1c06, 0xe3c0\n"
        ".hword 0x103c, 0xe584, 0x0a0d, 0xedd4\n"
        ".hword 0x0a0c, 0xed94, 0x0030, 0xe284\n"
        ".hword 0x0a60, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x0a02, 0x0dd0, 0x0a60, 0x0eb4\n"
        ".hword 0xfa10, 0x0ef1, 0x0005, 0x1a00\n"
        ".hword 0x1b01, 0xe381, 0x103c, 0xe584\n"
        ".hword 0x0000, 0xe590, 0x05fe, 0xe350\n"
        ".hword 0x0c02, 0x0381, 0x003c, 0x0584\n"
        ".hword 0x0014, 0xe596, 0x0008, 0xe280\n"
        ".hword 0x0090, 0xe890, 0x0007, 0xe154\n"
        ".hword 0x0008, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x2005, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x3000, 0xe590, 0x3000, 0xe593\n"
        ".hword 0xff33, 0xe12f, 0x4004, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xfff6, 0x1aff\n"
        ".hword 0x9030, 0xe289, 0x0009, 0xe15a\n"
        ".hword 0x5001, 0xe285, 0xff77, 0x1aff\n"
        ".hword 0xff70, 0xeaff, 0x0058, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x127e, 0xebf9, 0x7000, 0xe1a0\n"
        ".hword 0xf000, 0xe320, 0x127b, 0xebf9\n"
        ".hword 0x2000, 0xe1a0, 0xf000, 0xe320\n"
        ".hword 0xfe98, 0xeaff, 0x000c, 0xe596\n"
        ".hword 0x70bc, 0xe280, 0x204c, 0xe280\n"
        ".hword 0xfe94, 0xeaff, 0x1c06, 0xe3c0\n"
        ".hword 0x103c, 0xe584, 0x0a0d, 0xedd4\n"
        ".hword 0x0a0c, 0xed94, 0x0030, 0xe284\n"
        ".hword 0x0a60, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x0a02, 0x0dd0, 0x0a60, 0x0eb4\n"
        ".hword 0xfa10, 0x0ef1, 0x0005, 0x1a00\n"
        ".hword 0x1b01, 0xe381, 0x103c, 0xe584\n"
        ".hword 0x0000, 0xe590, 0x05fe, 0xe350\n"
        ".hword 0x0c02, 0x0381, 0x003c, 0x0584\n"
        ".hword 0x0014, 0xe596, 0x0008, 0xe280\n"
        ".hword 0x0090, 0xe890, 0x0007, 0xe154\n"
        ".hword 0x0008, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x2005, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x3000, 0xe590, 0x3000, 0xe593\n"
        ".hword 0xff33, 0xe12f, 0x4004, 0xe284\n"
        ".hword 0x0007, 0xe154, 0xfff6, 0x1aff\n"
        ".hword 0x9030, 0xe289, 0x0009, 0xe15a\n"
        ".hword 0x5001, 0xe285, 0xfe4e, 0x1aff\n"
        ".hword 0xff3e, 0xeaff\n"
    );
};

// DECOMP_FUNC(0x002cafd0, 1932)
using draw_u8 = u8;
using draw_s16 = s16;
using draw_s32 = s32;
using draw_u32 = u32;
using draw_f32 = f32;

static constexpr draw_u32 kDrawWorkGlobal = 0x0044E2D0u;
static constexpr draw_u32 kDrawRenderRootGlobal = 0x0044EA00u;
static constexpr draw_u32 kDrawUnselectedColor = 0xE09800FFu;
static constexpr draw_u32 kDrawSelectedColor = 0x72E027FFu;
static constexpr char kDrawTextFormat[] = "%s";

template <typename Result, typename... Args>
static __attribute__((always_inline)) inline Result draw_call(draw_u32 address, Args... args) {
    using Function = Result (*)(Args...);
    return reinterpret_cast<Function>(address)(args...);
}

static __attribute__((always_inline)) inline draw_u32 draw_word(const void* base, draw_u32 offset) {
    return *reinterpret_cast<const draw_u32*>(reinterpret_cast<const draw_u8*>(base) + offset);
}

static __attribute__((always_inline)) inline draw_s16 draw_half(const void* base, draw_u32 offset) {
    return *reinterpret_cast<const draw_s16*>(reinterpret_cast<const draw_u8*>(base) + offset);
}

static __attribute__((always_inline)) inline void draw_panel(
    draw_u32 node, draw_s32 x, draw_s32 y, draw_u32 aux, bool with_aux = true) {
    if (with_aux) {
        draw_call<void>(0x002BF558u, 2u, 0x2Fu, node, static_cast<draw_u32>(x),
                        static_cast<draw_u32>(y), aux);
    } else {
        draw_call<void>(0x002BF460u, 2u, 0x2Fu, node, static_cast<draw_u32>(x),
                        static_cast<draw_u32>(y), aux);
    }
}

// Outlined so the repeated cache update has one body in the cave-tail probe.
// Its calls and writes retain the original order at each former inline site.
static __attribute__((noinline)) void title_config_draw_cached_render_update(
    draw_u32 first, draw_u32 second) {
    draw_u32* root = reinterpret_cast<draw_u32*>(kDrawRenderRootGlobal);
    draw_u8* cache = reinterpret_cast<draw_u8*>(*root) + 0x1000u + 0x2ACu;
    const draw_u32 value = draw_call<draw_u32>(0x002C5FA4u, 6u, first, second);
    const draw_u32 index = *reinterpret_cast<draw_u32*>(cache);
    draw_u32* slot = reinterpret_cast<draw_u32*>(cache + index * 4u + 8u);
    const draw_u32 previous = *slot;
    *slot = value;
    if (cache[0x18] != 0 || previous != value) {
        const draw_u32 callback = *reinterpret_cast<draw_u32*>(cache + 0x1Cu);
        // The original indirect BLX receives the just-returned value in r0.
        draw_call<void>(callback, value);
        cache[0x18] = 0;
    }
}

static __attribute__((always_inline)) inline bool draw_active_touch(draw_s32 result) {
    return result == 1 || result == 2 || result == 6;
}

// The callback argument is ignored by the original; the normal return is r0=0.
extern "C" __attribute__((noinline)) u32 ui_func_002cafd0(void* unused_callback_arg) {
    (void)unused_callback_arg;
    draw_u32* global = reinterpret_cast<draw_u32*>(kDrawWorkGlobal);
    draw_u8* work = reinterpret_cast<draw_u8*>(*global);

    const draw_s32 sprite_x = static_cast<draw_s32>(draw_call<draw_u32>(0x002BEF7Cu, work + 0x5Cu));
    const draw_s32 sprite_y = static_cast<draw_s32>(draw_call<draw_u32>(0x002BEF70u, work + 0x5Cu));
    const bool title_config_active = draw_word(work, 8) == 1;

    draw_panel(0x0Cu, sprite_x, sprite_y, 0x0Bu, true);

    const draw_s32 initial_scroll = draw_call<draw_s32>(0x0029F260u, work + 0xE8u);
    const draw_s32 selected_row = draw_call<draw_s32>(0x0029F248u, work + 0xE8u);
    const draw_s32 selected_absolute = selected_row + initial_scroll;
    draw_s32 row = 0;
    draw_s32 row_count = draw_call<draw_s32>(0x0029D8E4u, work + 0xE8u);

    while (row_count > 0 && row < row_count) {
        bool selected = false;
        draw_u32 text_color = kDrawUnselectedColor;
        if (title_config_active) {
            const draw_s32 scroll_now = draw_call<draw_s32>(0x0029F260u, work + 0xE8u);
            if (scroll_now + row == selected_absolute) {
                selected = true;
                text_color = kDrawSelectedColor;
            }
        }

        draw_u8* row_node = reinterpret_cast<draw_u8*>(
            draw_call<draw_u32>(0x002BF6D0u, 0x2Fu, static_cast<draw_u32>(row + 0x1F)));
        const draw_s32 row_node_x = draw_half(row_node, 8);
        const draw_s32 row_node_y = draw_half(row_node, 0xA);
        const draw_s32 row_x = sprite_x + row_node_x;
        const draw_s32 row_y = sprite_y + row_node_y;

        title_config_draw_cached_render_update(1u, 0u);

        if (selected) {
            draw_panel(0x0Du, row_x, row_y, 0x0Bu, false);
            title_config_draw_cached_render_update(7u, 0u);
            draw_panel(1u, row_x, row_y, 0x10u, true);
            title_config_draw_cached_render_update(1u, 0u);
            draw_panel(2u, row_x, row_y, 0x15u, true);
            title_config_draw_cached_render_update(7u, 0u);
        } else {
            draw_panel(0x0Cu, row_x, row_y, 0x0Bu, false);
            title_config_draw_cached_render_update(7u, 0u);
            draw_panel(1u, row_x, row_y, 0x10u, true);
        }

        draw_u8* heading_node = reinterpret_cast<draw_u8*>(
            draw_call<draw_u32>(0x002BF6D0u, 0x2Fu, 0x1Au));
        const draw_s32 absolute_index = draw_call<draw_s32>(0x0029F260u, work + 0xE8u) + row;
        // Keep CMP/BHS semantics: this is an unsigned absolute-index guard.
        if (static_cast<draw_u32>(absolute_index) < 3u) {
            const draw_u32 table = draw_call<draw_u32>(0x002C0EC4u, 0x3Au, 1u);
            const draw_u32 payload = draw_call<draw_u32>(0x002C0E9Cu, table);
            const draw_u32 descriptor = payload + static_cast<draw_u32>(absolute_index) * 0x96u;
            char formatted[0x5Cu];
            draw_call<void>(0x002BE7FDu, formatted, kDrawTextFormat, descriptor);

            const draw_s32 text_x = sprite_y + row_node_y + draw_half(heading_node, 0xA);
            const draw_s32 text_y = sprite_x + row_node_x + draw_half(heading_node, 8);
            draw_call<void>(0x002BE77Cu, 2u, text_color, formatted,
                            static_cast<draw_f32>(text_y), static_cast<draw_f32>(text_x),
                            0.0f, 0.0f, 1.0f);
        }

        if (!selected) {
            draw_call<void>(0x002BF460u, 2u, 0x2Fu, 0x1Bu,
                            static_cast<draw_u32>(row_x), static_cast<draw_u32>(row_y), 0x1Fu);
        }

        if (selected) {
            draw_panel(0x1Cu, row_x, row_y, 0x1Fu, false);
            const draw_s32 row_touch = draw_call<draw_s32>(0x0029D8FCu,
                static_cast<draw_u32>(static_cast<draw_s32>(draw_half(work, 0x1C))));
            if (draw_active_touch(row_touch)) {
                title_config_draw_cached_render_update(1u, 0u);
                draw_panel(0x1Du, row_x, row_y, 0x1Fu, false);
                title_config_draw_cached_render_update(7u, 0u);
            }
        }

        const draw_s32 option_index = draw_call<draw_s32>(0x0029F260u, work + 0xE8u) + row;
        draw_u32* value_words = reinterpret_cast<draw_u32*>(work + 0x28u);
        const draw_s32 option_value = static_cast<draw_s32>(value_words[option_index]);
        draw_panel(3u, row_x, row_y, 0x1Fu, true);
        draw_u8* value_node = reinterpret_cast<draw_u8*>(draw_call<draw_u32>(
            0x002BF6D0u, 0x2Fu, static_cast<draw_u32>(option_value + 0x5B)));

        if (selected) {
            const draw_s32 decrement_touch = draw_call<draw_s32>(0x0029D8FCu,
                static_cast<draw_u32>(static_cast<draw_s32>(draw_half(work, 0x1E))));
            if (draw_active_touch(decrement_touch)) {
                draw_panel(5u, row_x, row_y, 0x15u, true);
            } else {
                draw_panel(4u, row_x, row_y, 0x1Fu, true);
            }
            const draw_s32 increment_touch = draw_call<draw_s32>(0x0029D8FCu,
                static_cast<draw_u32>(static_cast<draw_s32>(draw_half(work, 0x20))));
            if (draw_active_touch(increment_touch)) {
                draw_panel(7u, row_x, row_y, 0x15u, true);
            } else {
                draw_panel(6u, row_x, row_y, 0x1Fu, true);
            }
            const draw_s32 special_touch = draw_call<draw_s32>(0x0029D8FCu,
                static_cast<draw_u32>(static_cast<draw_s32>(draw_half(work, 0x22))));
            const draw_s32 node_y = draw_half(value_node, 0xA);
            const draw_s32 node_x = draw_half(value_node, 8);
            if (draw_active_touch(special_touch)) {
                draw_call<void>(0x002BF460u, 2u, 0x2Fu, 0x32u,
                                static_cast<draw_u32>(row_x + node_x),
                                static_cast<draw_u32>(row_y + node_y), 0x29u);
            } else {
                draw_call<void>(0x002BF460u, 2u, 0x2Fu, 0x31u,
                                static_cast<draw_u32>(row_x + node_x),
                                static_cast<draw_u32>(row_y + node_y), 0x29u);
            }
        } else {
            draw_panel(4u, row_x, row_y, 0x1Fu, true);
            draw_panel(6u, row_x, row_y, 0x1Fu, true);
            draw_call<void>(0x002BF460u, 2u, 0x2Fu, 0x31u,
                            static_cast<draw_u32>(row_x + draw_half(value_node, 8)),
                            static_cast<draw_u32>(row_y + draw_half(value_node, 0xA)), 0x29u);
        }

        ++row;
        row_count = draw_call<draw_s32>(0x0029D8E4u, work + 0xE8u);
    }
    return 0;
}

// DECOMP_FUNC(0x002dda20, 1956)
extern "C" u32 __h18_lift_002dda20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dda20");
extern "C" u32 __h18_lift_002dda20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    sp = (sp) - (0x24u);
    r10 = _cfg_rd32((r0 + 0x4u));
    r8 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r11 = r10;
    _cfg_wr32((sp + 0x20u), r0);
    { u32 _a = (r9 + 0x18u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r8 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ddd08; }
    r1 = _cfg_rd32((r8 + 0x20u));
    s[22] = 0x0u;
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = _cfg_rd8((r8 + 0x9cu));
    s[16] = s[22];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x18u), r0);
    s[17] = _cfg_rd32((r8 + 0xdcu));
    s[18] = _cfg_rd32((r8 + 0xd8u));
    if (Z) { goto L_002dda9c; }
    r0 = _cfg_rd32((r9 + 0x10u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002dda9c; }
    r0 = 0x0u;
    r11 = r0;
    _cfg_wr32(sp, r0);
    goto L_002ddb70;
L_002dda9c:;
    r0 = _cfg_rd32((r9 + 0x10u));
    s[19] = 0x3f8ccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ddafc; }
    r0 = _cfg_rd8((r8 + 0xbdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ddafc; }
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002ddb70; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r8 + 0x28u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    goto L_002ddb70;
L_002ddafc:;
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002ddb40; }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = (r8) + (0x24u);
    s[1] = _cfg_rd32((r9 + 0x14u));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r9 + 0x14u), s[1]);
    s[0] = s[1];
    goto L_002ddb54;
L_002ddb40:;
    s[0] = _cfg_rd32((r8 + 0x24u));
    s[1] = _cfg_rd32((r9 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_002ddb54:;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r11 = s[1];
    s[1] = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_002ddb70:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_002ddd08; }
    s[24] = 0x40000000u;
    s[27] = 0x40c90fdbu;
    s[26] = 0x3f800000u;
    s[23] = 0x3f000000u;
L_002ddb8c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((sp + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_002ddbbc; }
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x1u)); }
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_0024b9d0(r0, r1, r2, r3);
L_002ddbbc:;
    r6 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_add_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_002ddcf4; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ddd14; }
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[0] = r6;
    r1 = (sp) + (0x8u);
    r2 = 0x4ea81cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r0 = (r2) + (0x110u);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = (r2) + (0x110u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r3 = (r2) + (0x100u);
    r12 = r3;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r2) + (0x100u);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[18]) * _cfg_f32(s[4])));
    _cfg_vcmp_f(s[22], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = r6;
    s[2] = _cfg_rd32((r5 + 0x4u));
    if (!Z && (N == V)) { s[1] = s[22]; }
    s[5] = _cfg_rd32(r5);
    s[4] = _cfg_rd32((r5 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[17]) * _cfg_f32(s[3])));
    _cfg_wr32((r2 + 0x100u), s[0]);
    _cfg_wr32((r2 + 0x104u), s[2]);
    _cfg_wr32((r2 + 0x108u), s[1]);
    _cfg_wr32((r2 + 0x10cu), s[16]);
    s[0] = _cfg_rd32((r2 + 0x100u));
    s[1] = _cfg_rd32((r2 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x104u));
    s[1] = _cfg_rd32((r2 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r12;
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
    r2 = r6;
    r3 = (sp) + (0x8u);
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = __h18_call_0024afec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = (r0) + (r6);
    _cfg_wr32((r4 + 0x10u), r1);
L_002ddcf4:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    r5 = (r5) + (0x1cu);
    r4 = (r4) + (0x28u);
    if (!C) { goto L_002ddb8c; }
L_002ddd08:;
    sp = (sp) + (0x24u);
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
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002ddd14:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ddcf4; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[23]));
    r0 = 0x0u;
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[23]));
    r0 = 0x0u;
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[23]));
    r1 = 0x4ea91cu;
    r0 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    s[2] = _cfg_rd32(r1);
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002ddda8; }
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r0, s[4]);
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[1]);
L_002ddda8:;
    r6 = 0x4ea81cu;
    r0 = 0x0u;
    r1 = (r6) + (0x100u);
    s[19] = _cfg_rd32((r6 + 0x108u));
    { u32 _b = r1;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r5 + 0x8u), s[19]);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[20]);
    _cfg_wr32(_b + 4u, s[21]);
    }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xd4u));
    s[3] = _cfg_rd32((r8 + 0xd0u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[26]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0xcu), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xccu));
    s[2] = _cfg_rd32((r8 + 0xc8u));
    _cfg_wr32((r6 + 0x108u), s[19]);
    s[3] = _cfg_u32(_cfg_f32(s[26]) - _cfg_f32(s[1]));
    r0 = (r6) + (0x100u);
    _cfg_wr32((r6 + 0x10cu), s[16]);
    s[25] = s[22];
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[20]);
    _cfg_wr32(_b + 4u, s[21]);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r8 + 0xd0u));
    _cfg_vcmp_f(s[1], s[25], N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002dde70; }
    r1 = (r6) + (0x100u);
    s[1] = _cfg_rd32(r1);
    s[3] = _cfg_rd32((r1 + 0x4u));
    goto L_002dde54;
L_002dde54:;
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), s[3]);
    _cfg_wr32((r1 + 0x8u), s[2]);
L_002dde70:;
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002ddee8; }
    r0 = 0x4ea81cu;
    s[3] = s[0];
    s[2] = s[25];
    s[1] = s[0];
    _cfg_wr32((r0 + 0x110u), s[0]);
    r2 = (r0) + (0x118u);
    _cfg_wr32((r0 + 0x114u), s[3]);
    r1 = (r0) + (0x110u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = (r0) + (0x100u);
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    goto L_002ddfa4;
L_002ddee8:;
    r3 = 0x4ea81cu;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[25];
    _cfg_wr32((r3 + 0x110u), s[0]);
    r0 = (r3) + (0x100u);
    _cfg_wr32((r3 + 0x114u), s[3]);
    _cfg_wr32((r3 + 0x118u), s[2]);
    _cfg_wr32((r3 + 0x11cu), s[1]);
    s[0] = _cfg_rd32((r3 + 0x100u));
    s[1] = _cfg_rd32((r3 + 0x110u));
    r6 = (r3) + (0x110u);
    r2 = (r3) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r12 = (r3) + (0x110u);
    r3 = (r3) + (0x100u);
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r6 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32(r3);
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r3, s[0]);
    s[0] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r12 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r12 + 0xcu));
    s[0] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0xcu), s[0]);
L_002ddfa4:;
    r6 = 0x4ea81cu;
    r1 = (r6) + (0x100u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x6cu));
    r1 = _cfg_rd32((sp + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[26]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = (r5) + (0x14u); }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x10u), s[2]);
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[25]); _cfg_wr32(_b + 4u, s[26]); } }
    if (Z) { goto L_002de044; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x98u));
    r1 = _cfg_rd32((sp + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[26]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x18u), s[2]);
    if (!Z) { _cfg_wr32((r5 + 0x14u), s[25]); }
    if (!Z) { goto L_002de044; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = s[27];
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x14u), s[0]);
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    /* nop/hint */
    if (Z) { goto L_002de044; }
    s[0] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x18u), s[0]);
L_002de044:;
    r2 = _cfg_rd32(sp);
    r1 = 0x0u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    if (Z) { goto L_002de14c; }
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x1cu));
    /* nop/hint */
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    s[0] = r1;
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x110u);
    r0 = r6;
    r3 = (r0) + (0x104u);
    r2 = (r0) + (0x100u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r6 = r2;
    r1 = (r0) + (0x110u);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[23])));
    _cfg_vcmp_f(s[1], s[25], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[6] = _cfg_rd32((r5 + 0x4u));
    if (!C) { s[1] = s[25]; }
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[2] = _cfg_rd32(r5);
    s[5] = _cfg_rd32((r5 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[2]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[4]) * _cfg_f32(s[23])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0xcu));
    r1 = (r0) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xcu), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x10u), s[3]);
L_002de14c:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r3 = (sp) + (0x8u);
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    r1 = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    if (Z) { goto L_002de1bc; }
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_0024b804(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) + (r0);
    _cfg_wr32((r4 + 0x10u), r1);
L_002de1bc:;
    r11 = (r11) - (0x1u);
    goto L_002ddcf4;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001e4c7c, 1996)
extern "C" u32 __h18_lift_001e4c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e4c7c");
extern "C" u32 __h18_lift_001e4c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r8 = 0x432fc8u;
    r7 = 0x43e0d0u;
    sp = (sp) - (0x100u);
    r0 = _cfg_rd32(r8);
    r4 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (!Z) { goto L_001e543c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = 0x1u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001e5248; }
    if (N == V) { goto L_001e4cd8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e4cec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e4d0c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001e543c; }
    goto L_001e5090;
L_001e4cd8:;
    (void)_cfg_sub_f(r0, 0x58u, N, Z, C, V);
    if (Z) { goto L_001e5400; }
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!Z) { goto L_001e543c; }
    goto L_001e5414;
L_001e4cec:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr8((r4 + 0x22u), r6);
    r0 = (r0) + (0x1u);
L_001e4d04:;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_001e543c;
L_001e4d0c:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4d44; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_001e4d40; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x5u; }
    if (N == V) { r0 = (r0) - (0x1u); }
L_001e4d40:;
    _cfg_wr32((r4 + 0x10u), r0);
L_001e4d44:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (Z) { goto L_001e4d78; }
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_001e4d74; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x5u; }
    if (N == V) { r0 = (r0) + (0x1u); }
L_001e4d74:;
    _cfg_wr32((r4 + 0x10u), r0);
L_001e4d78:;
    r5 = 0x3e7u;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r6 = 0x2u;
    if (!C) { switch (r0) { case 0u: goto L_001e4da4; case 1u: goto L_001e4e98; case 2u: goto L_001e4f90; case 3u: goto L_001e4fa8; case 4u: goto L_001e4ffc; case 5u: goto L_001e503c; default: break; } }
    goto L_001e5078;
L_001e4da4:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4ddc; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4dd8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) - (0x1u); }
L_001e4dd8:;
    _cfg_wr32((r4 + 0x14u), r0);
L_001e4ddc:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4e14; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4e10; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) + (0x1u); }
L_001e4e10:;
    _cfg_wr32((r4 + 0x14u), r0);
L_001e4e14:;
    r0 = 0x8u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4e4c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r0) - (0xau);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4e48; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) - (0xau); }
L_001e4e48:;
    _cfg_wr32((r4 + 0x14u), r0);
L_001e4e4c:;
    r0 = 0x7u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4e80; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r0) + (0xau);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_001e4e7c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r5 = r1; }
L_001e4e7c:;
    _cfg_wr32((r4 + 0x14u), r5);
L_001e4e80:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e5078; }
    goto L_001e4f88;
L_001e4e98:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4ed0; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4ecc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) - (0x1u); }
L_001e4ecc:;
    _cfg_wr32((r4 + 0x18u), r0);
L_001e4ed0:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4f08; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4f04; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) + (0x1u); }
L_001e4f04:;
    _cfg_wr32((r4 + 0x18u), r0);
L_001e4f08:;
    r0 = 0x8u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4f40; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r0) - (0xau);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_001e4f3c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r5; }
    if (N == V) { r0 = (r0) - (0xau); }
L_001e4f3c:;
    _cfg_wr32((r4 + 0x18u), r0);
L_001e4f40:;
    r0 = 0x7u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e4f74; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r0) + (0xau);
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_001e4f70; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r5 = r1; }
L_001e4f70:;
    _cfg_wr32((r4 + 0x18u), r5);
L_001e4f74:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e5078; }
L_001e4f88:;
    _cfg_wr32((r4 + 0x8u), r6);
    goto L_001e5078;
L_001e4f90:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x58u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    goto L_001e5078;
L_001e4fa8:;
    r0 = 0x2u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e5078; }
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e4fe4; }
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e5078; }
L_001e4fe4:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_wr8((r4 + 0x20u), r0);
    goto L_001e5078;
L_001e4ffc:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e5024; }
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e5078; }
L_001e5024:;
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_wr8((r4 + 0x23u), r0);
    goto L_001e5078;
L_001e503c:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e5064; }
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e5078; }
L_001e5064:;
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_wr8((r4 + 0x24u), r0);
L_001e5078:;
    r0 = 0x2u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x63u; }
    if (Z) { goto L_001e543c; }
    goto L_001e4d04;
L_001e5090:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e50b8; }
    r0 = __h18_call_0025b978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e50b8; }
    r0 = 0x1u;
    r0 = __h18_call_0025b968(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x21u), r6);
L_001e50b8:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = (0x1e50c4u) + (0x304u);
    r0 = sp;
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = (0x1e50d8u) + (0x308u);
    r0 = (sp) + (0x80u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r7 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e513c; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r7);
    r2 = 0x0u;
    r0 = __h18_call_0028a04c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r7);
    r2 = 0x0u;
    r0 = __h18_call_00289fdc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e523c; }
    goto L_001e5168;
L_001e513c:;
    r0 = sp;
    r0 = __h18_call_002cb854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e523c; }
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
L_001e5168:;
    /* nop/hint */
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x21u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e51ac; }
    r0 = 0x0u;
    r0 = __h18_call_0025b968(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x21u), r5);
L_001e51ac:;
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e51d0; }
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    r1 = 0xffu;
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_001e51d0:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e523c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r4) + (0x8u);
    r0 = (r0) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r4 + 0x1cu), r5);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_00289ac0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r0);
    /* nop/hint */
    goto L_001e543c;
L_001e523c:;
    _cfg_wr32((r4 + 0x8u), r6);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x4u), r5);
    goto L_001e543c;
L_001e5248:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e527c; }
    r0 = __h18_call_001ab900(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001e543c; }
    goto L_001e5384;
L_001e527c:;
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e52a0; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e52a0; }
    r2 = 0x1u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_001e52a0:;
    /* nop/hint */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f5988(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e1fb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031bfcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031ecb0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e5310; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r5);
L_001e5310:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e5324; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r5);
L_001e5324:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e5338; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r5);
L_001e5338:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = __h18_call_0028df0c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x522u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e543c;
L_001e5384:;
    r0 = 0x2u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001e543c; }
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e52a0; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0ba8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001e543c;
L_001e5400:;
    /* nop/hint */
    r0 = __h18_call_002d85a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x8u), r6); }
    goto L_001e543c;
L_001e5414:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
L_001e543c:;
    sp = (sp) + (0x100u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00369a7c, 2016)
extern "C" __attribute__((naked)) void battle_func_00369a7c() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x6000, 0xe1a0\n"
        ".hword 0x5001, 0xe1a0, 0x4003, 0xe1a0\n"
        ".hword 0x3001, 0xe3a0, 0x8b04, 0xed2d\n"
        ".hword 0xdf52, 0xe24d, 0x000c, 0xe590\n"
        ".hword 0x8af5, 0xeddf, 0x1004, 0xe590\n"
        ".hword 0x1001, 0xe1d3, 0x0046, 0x0a00\n"
        ".hword 0x0008, 0xe280, 0x1040, 0xe28d\n"
        ".hword 0x0a00, 0xed90, 0x1a01, 0xed90\n"
        ".hword 0x0a02, 0xedd0, 0x0a28, 0xee20\n"
        ".hword 0x8a28, 0xee21, 0x8aa8, 0xee60\n"
        ".hword 0x002c, 0xe28d, 0x0eb2, 0xebfd\n"
        ".hword 0x0a48, 0xeeb0, 0x1034, 0xe28d\n"
        ".hword 0x0030, 0xe28d, 0x0eae, 0xebfd\n"
        ".hword 0x0a68, 0xeeb0, 0x103c, 0xe28d\n"
        ".hword 0x0038, 0xe28d, 0x0eaa, 0xebfd\n"
        ".hword 0x1030, 0xe28d, 0x1a0b, 0xed9d\n"
        ".hword 0x2a03, 0xec91, 0x103c, 0xe28d\n"
        ".hword 0x4a41, 0xeef1, 0x0a02, 0xec91\n"
        ".hword 0x4a02, 0xee21, 0x6a22, 0xee61\n"
        ".hword 0x1004, 0xe284, 0x3a83, 0xee60\n"
        ".hword 0x6a80, 0xee20, 0x5a82, 0xee20\n"
        ".hword 0x5aa2, 0xee60, 0x1a03, 0xee64\n"
        ".hword 0x0a83, 0xee66, 0x1a00, 0xee24\n"
        ".hword 0x4a80, 0xee26, 0x1a80, 0xee42\n"
        ".hword 0x0a40, 0xee42, 0x1ac3, 0xee02\n"
        ".hword 0x4a03, 0xee02, 0x1a00, 0xedc5\n"
        ".hword 0x3a01, 0xedc5, 0x0a02, 0xedc5\n"
        ".hword 0x0a00, 0xed94, 0x2a02, 0xec91\n"
        ".hword 0x0a21, 0xee20, 0x0a23, 0xee02\n"
        ".hword 0x0ae0, 0xee12, 0x0a03, 0xed85\n"
        ".hword 0x1a04, 0xed85, 0x6a05, 0xed85\n"
        ".hword 0x4a06, 0xed85, 0x0a00, 0xed94\n"
        ".hword 0x1a01, 0xedd4, 0x0a02, 0xedd4\n"
        ".hword 0x0a01, 0xee20, 0x0a86, 0xee01\n"
        ".hword 0x0ac4, 0xee10, 0x0a07, 0xed85\n"
        ".hword 0x5a08, 0xed85, 0x4a09, 0xedc5\n"
        ".hword 0x5a0a, 0xedc5, 0x0a00, 0xed94\n"
        ".hword 0x1a01, 0xed94, 0x0a02, 0xedd4\n"
        ".hword 0x0a05, 0xee20, 0x0a24, 0xee01\n"
        ".hword 0x0ae5, 0xee10, 0x0a0b, 0xed85\n"
        ".hword 0xdf52, 0xe28d, 0x8b04, 0xecbd\n"
        ".hword 0x87f0, 0xe8bd, 0x1002, 0xe1a0\n"
        ".hword 0x0038, 0xe28d, 0xfb7d, 0xebfc\n"
        ".hword 0x0aa8, 0xeddf, 0x8aa8, 0xed9f\n"
        ".hword 0x0a24, 0xedcd, 0x8a25, 0xed8d\n"
        ".hword 0x0a26, 0xedcd, 0x0aa5, 0xed9f\n"
        ".hword 0x0a0b, 0xedcd, 0x0a0c, 0xedcd\n"
        ".hword 0x0a0d, 0xed8d, 0x000c, 0xe596\n"
        ".hword 0x7000, 0xe3a0, 0x8007, 0xe1a0\n"
        ".hword 0x0a02, 0xed90, 0x0278, 0xe59f\n"
        ".hword 0x0a28, 0xee20, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x2a60, 0xeeb0\n"
        ".hword 0x0ac0, 0xeeb0, 0xe001, 0x33a0\n"
        ".hword 0xe000, 0x23a0, 0x1a97, 0xeddf\n"
        ".hword 0x1a42, 0xeeb0, 0x1a10, 0xee10\n"
        ".hword 0x0000, 0xe151, 0x0003, 0xba00\n"
        ".hword 0x0a61, 0xee30, 0x1a10, 0xee10\n"
        ".hword 0x0000, 0xe151, 0xfffb, 0xaaff\n"
        ".hword 0x1a90, 0xee10, 0x0000, 0xe151\n"
        ".hword 0x0003, 0xba00, 0x0ae1, 0xee70\n"
        ".hword 0x1a90, 0xee10, 0x0000, 0xe151\n"
        ".hword 0xfffb, 0xaaff, 0x1a10, 0xee11\n"
        ".hword 0x0000, 0xe151, 0x0003, 0xba00\n"
        ".hword 0x1a61, 0xee31, 0x1a10, 0xee11\n"
        ".hword 0x0000, 0xe151, 0xfffb, 0xaaff\n"
        ".hword 0x2ac0, 0xeefc, 0x0000, 0xe35e\n"
        ".hword 0xa000, 0xe3a0, 0x1a90, 0xee12\n"
        ".hword 0x2ae0, 0xeefc, 0x3071, 0xe6ff\n"
        ".hword 0xc0ff, 0xe203, 0x1a90, 0xee12\n"
        ".hword 0x2ac1, 0xeefc, 0x2071, 0xe6ff\n"
        ".hword 0x1a90, 0xee12, 0x3a90, 0xee02\n"
        ".hword 0x1071, 0xe6ff, 0x30ff, 0xe201\n"
        ".hword 0x3a62, 0xeeb8, 0x2a90, 0xee02\n"
        ".hword 0x20ff, 0xe202, 0x3a62, 0xeef8\n"
        ".hword 0x1a90, 0xee02, 0x11b8, 0xe59f\n"
        ".hword 0x0a43, 0xee30, 0xc20c, 0xe081\n"
        ".hword 0x2202, 0xe081, 0x2a62, 0xeef8\n"
        ".hword 0x5a03, 0xeddc, 0x5a01, 0xed92\n"
        ".hword 0x0ae3, 0xee70, 0x3a00, 0xeddc\n"
        ".hword 0xc004, 0xe28c, 0x3203, 0xe081\n"
        ".hword 0x4a02, 0xec9c, 0x3a00, 0xed93\n"
        ".hword 0x7a02, 0xedd3, 0x1a62, 0xee31\n"
        ".hword 0x2a00, 0xedd2, 0x2008, 0xe282\n"
        ".hword 0x3a24, 0xee40, 0x6a02, 0xecd2\n"
        ".hword 0x4a25, 0xee00, 0x6a01, 0xed93\n"
        ".hword 0x9a03, 0xed93, 0x2aa6, 0xee40\n"
        ".hword 0x5a87, 0xee00, 0x3a27, 0xee01\n"
        ".hword 0x6a09, 0xee01, 0x2084, 0xe28d\n"
        ".hword 0x3a63, 0x1ef1, 0x0000, 0xe357\n"
        ".hword 0x2a62, 0x1ef1, 0x0000, 0xe358\n"
        ".hword 0x3a43, 0x1eb1, 0x1a86, 0xee23\n"
        ".hword 0x0a06, 0xee24, 0x6a05, 0xee26\n"
        ".hword 0x6a62, 0xeef1, 0x0a03, 0xee64\n"
        ".hword 0x5a83, 0xee63, 0x7a05, 0xee23\n"
        ".hword 0x4a05, 0xee24, 0x3a85, 0xee63\n"
        ".hword 0x6a18, 0xed8d, 0x3a60, 0xeeb0\n"
        ".hword 0x4a65, 0xeef0, 0x7a1c, 0xed8d\n"
        ".hword 0x3a22, 0xee11, 0x1aa2, 0xee10\n"
        ".hword 0x4a22, 0xee40, 0x0aa2, 0xee05\n"
        ".hword 0x3a19, 0xed8d, 0x1a1e, 0xed8d\n"
        ".hword 0x4a1a, 0xedcd, 0x0a1d, 0xed8d\n"
        ".hword 0x6a20, 0xedcd, 0x3a02, 0xecc2\n"
        ".hword 0xa06c, 0xe58d, 0xa07c, 0xe58d\n"
        ".hword 0xa08c, 0xe58d, 0x200c, 0xe596\n"
        ".hword 0x300a, 0xe1a0, 0xe000, 0xe3a0\n"
        ".hword 0x0a03, 0xed92, 0x0a28, 0xee60\n"
        ".hword 0x0a42, 0xeeb0, 0x0ac2, 0xeef4\n"
        ".hword 0xfa10, 0xeef1, 0x0ae0, 0xeef0\n"
        ".hword 0x1a42, 0xeeb0, 0xc001, 0x33a0\n"
        ".hword 0xc000, 0x23a0, 0x2a90, 0xee10\n"
        ".hword 0x0000, 0xe152, 0x0003, 0xba00\n"
        ".hword 0x0ae1, 0xee70, 0x2a90, 0xee10\n"
        ".hword 0x0000, 0xe152, 0xfffb, 0xaaff\n"
        ".hword 0x2a10, 0xee11, 0x0000, 0xe152\n"
        ".hword 0x0003, 0xba00, 0x1a61, 0xee31\n"
        ".hword 0x2a10, 0xee11, 0x0000, 0xe152\n"
        ".hword 0xfffb, 0xaaff, 0x2ac0, 0xeefc\n"
        ".hword 0x2a90, 0xee12, 0x2ae0, 0xeefc\n"
        ".hword 0x8072, 0xe6ff, 0x90ff, 0xe208\n"
        ".hword 0x2a90, 0xee12, 0x2ac1, 0xeefc\n"
        ".hword 0x7072, 0xe6ff, 0x2a90, 0xee12\n"
        ".hword 0x8a90, 0xee02, 0x2072, 0xe6ff\n"
        ".hword 0x80ff, 0xe202, 0x3a62, 0xeeb8\n"
        ".hword 0x7a90, 0xee02, 0x70ff, 0xe207\n"
        ".hword 0x3a62, 0xeef8, 0x2a90, 0xee02\n"
        ".hword 0x0a43, 0xee30, 0x2a62, 0xeef8\n"
        ".hword 0x0ae3, 0xee70, 0x1a62, 0xee31\n"
        ".hword 0x0006, 0xea00, 0xf983, 0x4222\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0xbf80, 0x0000, 0x4780\n"
        ".hword 0x0000, 0x4780, 0x7fc0, 0x0040\n"
        ".hword 0x2209, 0xe081, 0x7207, 0xe081\n"
        ".hword 0x8208, 0xe081, 0x3a01, 0xecb2\n"
        ".hword 0x3a00, 0xedd8, 0x9a03, 0xed98\n"
        ".hword 0x8004, 0xe288, 0x2a01, 0xecf7\n"
        ".hword 0x0000, 0xe353, 0x4a03, 0xec92\n"
        ".hword 0x20c0, 0xe28d, 0x3000, 0xe3a0\n"
        ".hword 0x5a03, 0xecd7, 0x3a24, 0xee00\n"
        ".hword 0x4a05, 0xee00, 0x7a02, 0xec98\n"
        ".hword 0x2a86, 0xee40, 0x5aa6, 0xee40\n"
        ".hword 0x7a09, 0xee01, 0x3a27, 0xee41\n"
        ".hword 0x3a43, 0x1eb1, 0x0000, 0xe35c\n"
        ".hword 0xc003, 0xe1a0, 0x2a62, 0x1ef1\n"
        ".hword 0x0000, 0xe35e, 0x1a07, 0xee24\n"
        ".hword 0x3a63, 0x1ef1, 0x0a07, 0xee23\n"
        ".hword 0x6a25, 0xee63, 0x5a25, 0xee27\n"
        ".hword 0x6a62, 0xeeb1, 0x0a23, 0xee63\n"
        ".hword 0x4a23, 0xee64, 0x3aa5, 0xee63\n"
        ".hword 0x4a25, 0xee24, 0x5a28, 0xed8d\n"
        ".hword 0x3a60, 0xeeb0, 0x3a2c, 0xedcd\n"
        ".hword 0x4a32, 0xed8d, 0x3a22, 0xee01\n"
        ".hword 0x1aa2, 0xee00, 0x0a64, 0xeef0\n"
        ".hword 0x0a22, 0xee50, 0x0aa2, 0xee14\n"
        ".hword 0x0a29, 0xedcd, 0x0a2e, 0xed8d\n"
        ".hword 0x3a2a, 0xed8d, 0x1a2d, 0xed8d\n"
        ".hword 0x0a42, 0xeef0, 0x6a02, 0xec82\n"
        ".hword 0xa0ac, 0xe58d, 0xa0bc, 0xe58d\n"
        ".hword 0xa0cc, 0xe58d, 0x200c, 0xe596\n"
        ".hword 0x0a04, 0xed92, 0x0a28, 0xee20\n"
        ".hword 0x0ac2, 0xeeb4, 0xfa10, 0xeef1\n"
        ".hword 0x1ac0, 0xeeb0, 0xe001, 0x33a0\n"
        ".hword 0xe000, 0x23a0, 0x2a10, 0xee11\n"
        ".hword 0x0000, 0xe152, 0x0003, 0xba00\n"
        ".hword 0x1a61, 0xee31, 0x2a10, 0xee11\n"
        ".hword 0x0000, 0xe152, 0xfffb, 0xaaff\n"
        ".hword 0x0ae0, 0xeebc, 0x0000, 0xe353\n"
        ".hword 0x0a10, 0xee10, 0x0ac2, 0xeebc\n"
        ".hword 0x0070, 0xe6ff, 0x2a10, 0xee10\n"
        ".hword 0x0ac1, 0xeebc, 0x2072, 0xe6ff\n"
        ".hword 0x6a10, 0xee10, 0x0a10, 0xee00\n"
        ".hword 0x00ff, 0xe200, 0x6076, 0xe6ff\n"
        ".hword 0x0200, 0xe081, 0x1a40, 0xeef8\n"
        ".hword 0x2a10, 0xee00, 0x20ff, 0xe202\n"
        ".hword 0x4a02, 0xed90, 0x2202, 0xe081\n"
        ".hword 0x4a01, 0xedd0, 0x5a03, 0xed90\n"
        ".hword 0x2a40, 0xeef8, 0x6a10, 0xee00\n"
        ".hword 0x60ff, 0xe206, 0x1206, 0xe081\n"
        ".hword 0x3a01, 0xedd1, 0x3a40, 0xeeb8\n"
        ".hword 0x0ae1, 0xee30, 0x1a00, 0xedd2\n"
        ".hword 0x0a62, 0xee72, 0x2a01, 0xed92\n"
        ".hword 0x2008, 0xe282, 0x2a00, 0xedd0\n"
        ".hword 0x00e4, 0xe28d, 0x5a02, 0xecd2\n"
        ".hword 0x1a43, 0xee31, 0x3a00, 0xed91\n"
        ".hword 0x1008, 0xe281, 0x2a04, 0xee40\n"
        ".hword 0x6a02, 0xecd1, 0x1aa5, 0xee40\n"
        ".hword 0x4a05, 0xee40, 0x2a86, 0xee00\n"
        ".hword 0x3a26, 0xee01, 0x3a07, 0xee41\n"
        ".hword 0x2a62, 0x1ef1, 0x0000, 0xe35c\n"
        ".hword 0x1a61, 0x1ef1, 0x0000, 0xe35e\n"
        ".hword 0x3a43, 0x1eb1, 0x1aa3, 0xee22\n"
        ".hword 0x0aa3, 0xee64, 0x3a82, 0xee63\n"
        ".hword 0x6a61, 0xeeb1, 0x5a83, 0xee24\n"
        ".hword 0x4a83, 0xee22, 0x3a02, 0xee23\n"
        ".hword 0x2a82, 0xee62, 0x2a82, 0xee24\n"
        ".hword 0x3a34, 0xedcd, 0x5a45, 0xeef0\n"
        ".hword 0x0a44, 0xeeb0, 0x3a38, 0xed8d\n"
        ".hword 0x2a3d, 0xedcd, 0x2a3e, 0xed8d\n"
        ".hword 0x5a21, 0xee51, 0x0aa1, 0xee00\n"
        ".hword 0x1a21, 0xee15, 0x0a21, 0xee44\n"
        ".hword 0x5a35, 0xedcd, 0x0a36, 0xed8d\n"
        ".hword 0x6a3c, 0xed8d, 0x0a02, 0xecc0\n"
        ".hword 0xa0dc, 0xe58d, 0xa0ec, 0xe58d\n"
        ".hword 0xa0fc, 0xe58d, 0x2060, 0xe28d\n"
        ".hword 0x10a0, 0xe28d, 0x0c01, 0xe28d\n"
        ".hword 0xebe5, 0xebfc, 0x1c01, 0xe28d\n"
        ".hword 0x20d0, 0xe28d, 0x0001, 0xe1a0\n"
        ".hword 0xebe1, 0xebfc, 0x2090, 0xe28d\n"
        ".hword 0x1c01, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0x0d75, 0xebfd, 0x2090, 0xe28d\n"
        ".hword 0x1038, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0xfa51, 0xebfc, 0x202c, 0xe28d\n"
        ".hword 0x1c01, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0x0d6d, 0xebfd, 0x202c, 0xe28d\n"
        ".hword 0x1038, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0xfa49, 0xebfc, 0x0a00, 0xedd4\n"
        ".hword 0x0a0b, 0xed9d, 0x1014, 0xe285\n"
        ".hword 0x0a20, 0xee30, 0x0a0b, 0xed8d\n"
        ".hword 0x1a01, 0xed94, 0x0a0c, 0xeddd\n"
        ".hword 0x1a81, 0xee30, 0x1a0c, 0xed8d\n"
        ".hword 0x1a02, 0xedd4, 0x0a0d, 0xeddd\n"
        ".hword 0x0aa1, 0xee70, 0x0a0d, 0xedcd\n"
        ".hword 0x5a26, 0xeddd, 0x4a01, 0xecf4\n"
        ".hword 0x3a02, 0xecd4, 0x2ac0, 0xee34\n"
        ".hword 0x1ac1, 0xee33, 0x0a60, 0xee34\n"
        ".hword 0x0a02, 0xee62, 0x0a01, 0xee41\n"
        ".hword 0x0a00, 0xee40, 0x2ae0, 0xeef1\n"
        ".hword 0x1a22, 0xeec8, 0x0a21, 0xee20\n"
        ".hword 0x3a21, 0xee21, 0x1a25, 0xed9d\n"
        ".hword 0x0a21, 0xee62, 0x2a24, 0xed9d\n"
        ".hword 0x5a00, 0xee21, 0x1a03, 0xee62\n"
        ".hword 0x2aa0, 0xee65, 0x6aa0, 0xee64\n"
        ".hword 0x5ac3, 0xee05, 0x1a60, 0xee41\n"
        ".hword 0x2a40, 0xee42, 0x6a83, 0xee43\n"
        ".hword 0x1a05, 0xee25, 0x6a00, 0xee44\n"
        ".hword 0x1aa2, 0xee02, 0x1aa1, 0xee01\n"
        ".hword 0x2ac1, 0xeeb1, 0x1a02, 0xee88\n"
        ".hword 0x2a81, 0xee21, 0x1a01, 0xee65\n"
        ".hword 0x1a81, 0xee22, 0x2a02, 0xee63\n"
        ".hword 0x5a21, 0xee20, 0x5a81, 0xee60\n"
        ".hword 0x6aa1, 0xee24, 0x1a00, 0xedc5\n"
        ".hword 0x1a01, 0xed85, 0x2a02, 0xed85\n"
        ".hword 0x2a41, 0xee40, 0x5ac2, 0xee00\n"
        ".hword 0x5a61, 0xee43, 0x6a81, 0xee03\n"
        ".hword 0x1a66, 0xeeb1, 0x2a04, 0xedc5\n"
        ".hword 0x1aa2, 0xee64, 0x3a09, 0xed85\n"
        ".hword 0x0a0a, 0xed85, 0x6a02, 0xee04\n"
        ".hword 0x5a02, 0xec81, 0x101c, 0xe285\n"
        ".hword 0x1a85, 0xee43, 0x0a46, 0xeeb1\n"
        ".hword 0x0a03, 0xed85, 0x1a0b, 0xed85\n"
        ".hword 0x1a25, 0xee44, 0x0a61, 0xeeb1\n"
        ".hword 0x0a02, 0xec81, 0xdf52, 0xe28d\n"
        ".hword 0x8b04, 0xecbd, 0x87f0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x00306b2c, 2068)
extern "C" u32 __h18_lift_00306b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00306b2c");
extern "C" u32 __h18_lift_00306b2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x9cu);
    r1 = _cfg_rd32((r0 + 0x40u));
    _cfg_wr32((sp + 0x2cu), r1);
    r2 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd32((r1 + 0x34u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00306b58; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00306ec0; }
L_00306b58:;
    r1 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32((r1 + 0x80u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32((r1 + 0x38u));
    _cfg_wr32((sp + 0x3cu), r1);
    r1 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00306ec0; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd8((r1 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00306b94; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00306c90; }
L_00306b94:;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x88u), r1);
    r1 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32((r1 + 0x84u));
    _cfg_wr32((sp + 0x84u), r1);
L_00306ba8:;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd8((r0 + 0x88u));
    _cfg_wr32((sp + 0x90u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0xf4u));
    _cfg_wr32((sp + 0x4cu), s[0]);
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32(r0);
    r11 = _cfg_rd32(r1);
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r4 = _cfg_rd32(_a); r0 = _wb; }
    r5 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x7cu));
    r0 = _cfg_rd32((r0 + 0x58u));
    r1 = (r0) | (0x5u);
    r0 = _cfg_rd32((sp + 0x7cu));
    _cfg_wr32((r0 + 0x58u), r1);
    r0 = _cfg_rd32((sp + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32((r0 + 0x8cu));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd32((sp + 0x7cu));
    r9 = (r1) + (0x1u);
    r0 = _cfg_rd16s((r0 + 0xau));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0xa4u));
    s[29] = _cfg_rd32((r0 + 0x98u));
    s[30] = _cfg_rd32((r0 + 0xe4u));
    _cfg_wr32((sp + 0x94u), s[0]);
    s[0] = r9;
    s[19] = _cfg_u32(static_cast<float>(s[0]));
    if (!C || Z) { goto L_00306ec0; }
    r0 = _cfg_rd32((sp + 0x28u));
    r7 = 0x4ea81cu;
    r8 = 0x472550u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 2u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + ((r0 << 1u));
    _cfg_wr32((sp + 0x24u), r0);
L_00306c5c:;
    r0 = _cfg_rd32(r11);
    (void)_cfg_add_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00306e94; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00306ca4; }
    r1 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00306f60; }
    r0 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_00306edc; }
    goto L_00306ecc;
L_00306c90:;
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((sp + 0x84u), r1);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x88u), r1);
    goto L_00306ba8;
L_00306ca4:;
    r1 = _cfg_rd32((sp + 0x1cu));
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00306e94; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[17] = 0x3f800000u;
    s[1] = _cfg_rd32((r0 + 0xc0u));
    s[3] = _cfg_rd32((r0 + 0xbcu));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[2] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_rd32((r0 + 0xc8u));
    s[4] = _cfg_rd32((r0 + 0xc4u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    r0 = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r11 + 0xcu), s[1]);
    _cfg_wr32((r11 + 0x8u), s[16]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0xd0u));
    s[3] = _cfg_rd32((r0 + 0xccu));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((sp + 0x10u));
    s[2] = _cfg_rd32((r0 + 0xd8u));
    s[4] = _cfg_rd32((r0 + 0xd4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    r0 = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x14u), s[2]);
    _cfg_wr32((r11 + 0x10u), s[16]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0xe0u));
    s[3] = _cfg_rd32((r0 + 0xe8u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r11 + 0x28u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = 0x40c90fdbu;
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x1cu), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0xf0u));
    s[3] = _cfg_rd32((r0 + 0xecu));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r11 + 0x18u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0xb4u));
    s[3] = _cfg_rd32((r0 + 0xb0u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r11 + 0x20u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0xacu));
    s[3] = _cfg_rd32((r0 + 0xa8u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r11 + 0x24u), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0x9cu));
    s[3] = _cfg_rd32((r0 + 0x98u));
    r0 = _cfg_rd32((sp + 0x88u));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((r11 + 0x2cu), s[0]);
    if (Z) { _cfg_wr32(r11, r0); }
    if (Z) { goto L_00306e88; }
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x10u));
    /* nop/hint */
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    s[0] = r1;
    s[2] = _cfg_rd32((r11 + 0x10u));
    s[4] = _cfg_rd32((r11 + 0x14u));
    s[1] = _cfg_rd32((r11 + 0x8u));
    s[3] = _cfg_rd32((r11 + 0xcu));
    _cfg_wr32(r11, r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r11 + 0x10u), s[2]);
    _cfg_wr32((r11 + 0x8u), s[1]);
L_00306e88:;
    r0 = _cfg_rd32((sp + 0x84u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((sp + 0x84u), r0);
L_00306e94:;
    r0 = _cfg_rd32((sp + 0x24u));
    r4 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((sp + 0x28u));
    r5 = (r5) + ((r0 << 3u));
L_00306ea4:;
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd32((sp + 0x3cu));
    r11 = (r11) + (0x30u);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x40u), r0);
    if (!C) { goto L_00306c5c; }
L_00306ec0:;
    sp = (sp) + (0x9cu);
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
L_00306ecc:;
    r1 = _cfg_rd32((sp + 0x1cu));
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (~(0x1u));
L_00306edc:;
    _cfg_wr32(r11, r0);
    r0 = 0x472560u;
    s[0] = 0x3b808081u;
    r1 = _cfg_rd32((sp + 0x7cu));
    r3 = _cfg_rd8(r0);
    r2 = _cfg_rd32((r1 + 0x4u));
    s[1] = r3;
    r1 = _cfg_rd32((sp + 0x40u));
    r1 = ((r1) & 0xFFFFu);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r2) + ((r1 << 4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    r2 = _cfg_rd8((r0 + 0x1u));
    s[1] = r2;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x4u), s[1]);
    r2 = _cfg_rd8((r0 + 0x2u));
    s[1] = r2;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[1]);
    r0 = _cfg_rd8((r0 + 0x3u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    goto L_00306e94;
L_00306f60:;
    s[1] = r0;
    s[5] = _cfg_rd32((sp + 0x4cu));
    s[0] = _cfg_rd32((r11 + 0x18u));
    r1 = (r11) + (0x8u);
    s[2] = 0x3f000000u;
    s[6] = _cfg_rd32((r11 + 0x20u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    { u32 _b = r1;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    s[9] = _cfg_rd32(_b + 8u);
    s[10] = _cfg_rd32(_b + 12u);
    }
    r6 = 0x0u;
    s[4] = 0x3e800000u;
    s[16] = 0x0u;
    s[27] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[8]));
    s[17] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    s[3] = _cfg_rd32((r11 + 0x1cu));
    s[11] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[5] = s[0];
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[11]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[10]));
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x10u), s[2]);
    _cfg_wr32((r11 + 0x8u), s[27]);
    s[23] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[19]));
    s[24] = s[16];
    s[28] = _cfg_rd32((r11 + 0x28u));
    s[26] = _cfg_rd32((r11 + 0x2cu));
    s[18] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r11 + 0x24u));
    if (C && !Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    s[25] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[19]));
    if (!C || Z) { goto L_0030731c; }
L_00306fe4:;
    s[0] = r6;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[30]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[22] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    s[0] = 0x4222f983u;
    s[31] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[21] = _cfg_u32(_cfg_f32(s[27]) + _cfg_f32(s[22]));
    s[0] = s[31];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[20] = s[0];
    s[0] = s[31];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[5] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[22]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[7] = s[23];
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r1 = (r7) + (0x104u);
    s[4] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[21]));
    s[1] = 0x0u;
    s[3] = s[16];
    r0 = (r7) + (0x100u);
    _cfg_wr32((r7 + 0x100u), s[5]);
    _cfg_wr32((r7 + 0x104u), s[7]);
    _cfg_wr32((r7 + 0x108u), s[6]);
    _cfg_wr32((r7 + 0x10cu), s[24]);
    s[0] = _cfg_rd32((r7 + 0x100u));
    r10 = r0;
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[6]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[7])));
    _cfg_vcmp_f(s[5], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00307094; }
    s[7] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[5]));
    s[8] = _cfg_rd32((r10 + 0x4u));
    _cfg_wr32(r10, s[7]);
    s[0] = _cfg_u32(_cfg_f32(s[8]) / _cfg_f32(s[5]));
    _cfg_wr32((r10 + 0x4u), s[0]);
    s[8] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[5]));
    _cfg_wr32((r0 + 0x8u), s[8]);
L_00307094:;
    s[0] = r6;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    goto L_003070c8;
L_003070c8:;
    s[5] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[19]));
    s[0] = s[23];
    r0 = (r7) + (0x110u);
    r1 = (r7) + (0x110u);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[25]));
    r2 = r10;
    r3 = r2;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0]));
    s[0] = s[26];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[29]) * _cfg_f32(s[5])));
    s[5] = _cfg_rd32((r7 + 0x100u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    _cfg_wr32((r7 + 0x100u), s[5]);
    s[5] = _cfg_rd32((r7 + 0x104u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    _cfg_wr32((r7 + 0x104u), s[5]);
    s[5] = _cfg_rd32((r7 + 0x108u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    _cfg_wr32((r7 + 0x108u), s[5]);
    s[5] = _cfg_rd32((r7 + 0x10cu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    _cfg_wr32((r7 + 0x10cu), s[5]);
    s[8] = _cfg_rd32((r10 + 0xcu));
    { u32 _b = r10;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    _cfg_wr32(_b + 8u, s[7]);
    _cfg_wr32(_b + 12u, s[8]);
    }
    r0 = (r7) + (0x100u);
    _cfg_wr32(r10, s[4]);
    _cfg_wr32((r10 + 0x4u), s[3]);
    _cfg_wr32((r10 + 0x8u), s[2]);
    _cfg_wr32((r10 + 0xcu), s[1]);
    _cfg_wr32((r7 + 0x120u), s[4]);
    _cfg_wr32((r7 + 0x124u), s[3]);
    _cfg_wr32((r7 + 0x128u), s[2]);
    _cfg_wr32((r7 + 0x12cu), s[1]);
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[2] = _cfg_rd32((r7 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[2] = _cfg_rd32((r7 + 0x114u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x108u));
    s[2] = _cfg_rd32((r7 + 0x118u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r7 + 0x11cu));
    s[1] = _cfg_rd32((r7 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[4] = _cfg_rd32((r10 + 0xcu));
    r0 = (r7) + (0x100u);
    { u32 _b = r10;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    _cfg_wr32((r4 + 0xcu), s[1]);
    s[1] = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r4 + 0x10u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r4 + 0x14u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[2] = _cfg_rd32((r7 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[2] = _cfg_rd32((r7 + 0x114u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x108u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0xcu));
    r1 = (r7) + (0x120u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r12 = r2;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[4] = _cfg_rd32((r2 + 0xcu));
    r0 = (r7) + (0x100u);
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r3 = (r7) + (0x110u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    _cfg_wr32(r4, s[1]);
    s[1] = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r4 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r4 + 0x8u), s[1]);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r1 = (r7) + (0x110u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r2 = (r7) + (0x100u);
    _cfg_wr32((r10 + 0xcu), s[4]);
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[2] = _cfg_rd32((r7 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0xcu), s[1]);
    r0 = r10;
    { u32 _b = r12;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    _cfg_wr32((r4 + 0x18u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), s[1]);
    s[1] = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r4 + 0x20u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0x8u), s[1]);
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r2 + 0xcu), s[1]);
    s[4] = _cfg_rd32((r10 + 0xcu));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    _cfg_wr32((r4 + 0x24u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x4u));
    _cfg_wr32((r4 + 0x28u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r4 + 0x2cu), s[1]);
    _cfg_wr32((r5 + 0x4u), s[0]);
    _cfg_wr32((r5 + 0xcu), s[0]);
    _cfg_wr32((r5 + 0x14u), s[0]);
    _cfg_wr32((r5 + 0x1cu), s[0]);
    r4 = (r4) + (0x30u);
    r5 = (r5) + (0x20u);
    if (!C) { goto L_00306fe4; }
L_0030731c:;
    s[1] = _cfg_rd32((r11 + 0x2cu));
    s[0] = _cfg_rd32((sp + 0x94u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r11 + 0x2cu), s[0]);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r0 = (r0) + (r1);
    _cfg_wr32(r11, r0);
    goto L_00306ea4;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0024afec, 2072)
extern "C" u32 __h18_lift_0024afec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024afec");
extern "C" u32 __h18_lift_0024afec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x40u);
    r2 = _cfg_rd32((r0 + 0x20u));
    r2 = (r2) + (0xc0u);
    { u32 _b = r2;
    r5 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r5) * (r12);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024b464; }
    r3 = _cfg_rd32((r0 + 0x18u));
    r8 = 0xcccccccdu;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = (r1) - (r3);
    r6 = _cfg_rd32((r1 + 0x10u));
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r8 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = (~(0x0u));
    r0 = (r0 >> 5u);
    r0 = r4 + (r0 * r2);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 3u));
    if (Z) { goto L_0024b470; }
    s[0] = r2;
    r3 = (r6) - (0x1u);
    _cfg_wr32((r0 + 0x10u), r3);
    r3 = _cfg_rd32((r1 + 0x14u));
    s[12] = 0x3f800000u;
    r8 = (0x0u) - (r12);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r3 = (r3 >> 24u);
    s[1] = r3;
    s[16] = 0x0u;
    r4 = (r2) + ((r2 << 2u));
    r9 = (r8) + ((r8 << 2u));
    r8 = (r2) - (r12);
    r4 = (r0) + ((r4 << 3u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (r4) - (0x28u);
    s[2] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[0]));
    s[0] = s[16];
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r3 = (r2) + ((r9 << 3u));
    if (!C || Z) { goto L_0024b0e8; }
L_0024b09c:;
    { u32 _b = r3;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    s[8] = _cfg_rd32(_b + 16u);
    s[9] = _cfg_rd32(_b + 20u);
    s[10] = _cfg_rd32(_b + 24u);
    s[11] = _cfg_rd32(_b + 28u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r9 = (r3) + (0x20u);
    lr = (r2) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r8, r4, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    _cfg_wr32(_b + 16u, s[8]);
    _cfg_wr32(_b + 20u, s[9]);
    _cfg_wr32(_b + 24u, s[10]);
    _cfg_wr32(_b + 28u, s[11]);
    }
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    { u32 _b = r9;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r10 = _cfg_rd32((r3 + 0x14u));
    r3 = (r3) - (0x28u);
    r9 = s[3];
    r10 = (r10) & ~(0xff000000u);
    r9 = (r10) | ((r9 << 24u));
    _cfg_wr32((r2 + 0x14u), r9);
    r2 = (r2) - (0x28u);
    if (C && !Z) { goto L_0024b09c; }
L_0024b0e8:;
    r2 = (r1) + (0x18u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r4 = _cfg_rd32((r1 + 0x14u));
    { u32 _b = r2;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r2 = (r0) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
    _cfg_wr32((r0 + 0x14u), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r2 = _cfg_rd32((r1 + 0x20u));
    r1 = _cfg_rd32((r1 + 0x24u));
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x10u), r7);
    if (Z) { goto L_0024b464; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!C) { goto L_0024b464; }
    r7 = 0x4ea81cu;
    s[0] = 0x3b808081u;
    s[30] = 0x437f0000u;
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0024b4cc; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!C) { goto L_0024b4cc; }
    r1 = (r12) + ((r12 << 2u));
    r2 = (r0) + ((r1 << 4u));
    r3 = _cfg_rd32((r2 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0024b464; }
    { u32 _a = r2; u32 _wb = (r2 + 0x4u); r4 = _cfg_rd32(_a); r2 = _wb; }
    r9 = (sp) + (0x4u);
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    r2 = (r12) + (0x1u);
    _cfg_wr32(sp, r4);
    r1 = (r0) + ((r1 << 3u));
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r8);
    }
    s[1] = r2;
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    r9 = (sp) + (0x10u);
    r4 = (r1) - (0x28u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r8);
    }
    r9 = (sp) + (0x20u);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r8);
    }
    r9 = (sp) + (0x30u);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    s[20] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[1]));
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = (r0) + (0x18u);
    r0 = _cfg_rd32((r0 + 0x14u));
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r3 = (r1) + (0x18u);
    r2 = (r0 << 8u);
    { u32 _b = r3;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    }
    r3 = (r2 >> 24u);
    r2 = (r0 >> 24u);
    r5 = (r0 << 16u);
    s[28] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[22]));
    s[29] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[23]));
    s[2] = r2;
    r0 = (r0) & (0xffu);
    s[3] = r3;
    s[1] = r0;
    r5 = (r5 >> 24u);
    s[4] = r5;
    s[6] = _cfg_u32(static_cast<float>(s[2]));
    r2 = (r7) + (0x104u);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    r0 = (r7) + (0x114u);
    s[2] = _cfg_u32(static_cast<float>(s[4]));
    r5 = (r7) + (0x100u);
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x100u), s[4]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r7 + 0x110u), s[4]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = _cfg_rd32((r1 + 0x14u));
    r2 = (r0 << 8u);
    r3 = (r0 << 16u);
    r1 = (r0 >> 24u);
    r0 = (r0) & (0xffu);
    s[1] = r0;
    r3 = (r3 >> 24u);
    s[2] = r1;
    s[4] = r3;
    r2 = (r2 >> 24u);
    s[3] = r2;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r0 = (r7) + (0x110u);
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[21] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[19] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x10cu), s[21]);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[0] = _cfg_rd32((r7 + 0x110u));
    r1 = (r12) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    if (C && !Z) { r8 = r1; }
    _cfg_wr32((r7 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x114u));
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x118u));
    s[1] = _cfg_rd32((r7 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x118u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x10cu));
    s[0] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[20]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[20]));
    r0 = (r7) + (0x108u);
    _cfg_wr32((r7 + 0x100u), s[0]);
    _cfg_wr32((r7 + 0x104u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = r5;
    s[2] = _cfg_rd32((r7 + 0x110u));
    r5 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[2]);
    s[2] = _cfg_rd32((r7 + 0x114u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x104u), s[2]);
    s[2] = _cfg_rd32((r7 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x10cu), s[0]);
    s[24] = _cfg_rd32((r0 + 0xcu));
    { u32 _b = r0;
    s[25] = _cfg_rd32(_b + 0u);
    s[26] = _cfg_rd32(_b + 4u);
    s[27] = _cfg_rd32(_b + 8u);
    }
    if (!C || Z) { goto L_0024b464; }
L_0024b32c:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[20]));
    r0 = sp;
    s[0] = s[16];
    r0 = __h18_call_00207554(r0, r1, r2, r3);
    s[1] = s[23];
    s[0] = s[22];
    r0 = (r7) + (0x100u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[29]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[28]) * _cfg_f32(s[16])));
    r0 = _cfg_rd32((r7 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r4) + (0x18u);
    r0 = (r7) + (0x100u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = (r7) + (0x100u);
    _cfg_wr32((r7 + 0x10cu), s[21]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    r0 = (r7) + (0x110u);
    _cfg_wr32((r7 + 0x11cu), s[24]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    _cfg_wr32(_b + 8u, s[27]);
    }
    r0 = (r7) + (0x100u);
    s[0] = _cfg_rd32((r7 + 0x100u));
    s[1] = _cfg_rd32((r7 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x100u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[0] = _cfg_rd32((r7 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x108u));
    s[1] = _cfg_rd32((r7 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_rd32((r7 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[17] = _cfg_rd32(r2);
    s[18] = _cfg_rd32((r2 + 0x4u));
    s[19] = _cfg_rd32((r2 + 0x8u));
    s[2] = s[17];
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[30]));
    s[1] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[30]));
    s[21] = _cfg_rd32((r2 + 0xcu));
    s[4] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[30]));
    s[0] = s[19];
    s[5] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[30]));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = s[3];
    r1 = (r1) & (0xffu);
    r2 = s[1];
    r0 = (r0 << 24u);
    r2 = (r2) & (0xffu);
    r3 = s[0];
    goto L_0024b43c;
L_0024b43c:;
    r0 = (r0) | ((r1 << 16u));
    r3 = (r3) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r3);
    _cfg_wr32((r4 + 0x14u), r0);
    r5 = (r5) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r6);
    (void)_cfg_sub_f(r8, r5, N, Z, C, V);
    r4 = (r4) - (0x28u);
    if (C && !Z) { goto L_0024b32c; }
L_0024b464:;
    sp = (sp) + (0x40u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_0024b470:;
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r8 = (r1) + (0x14u);
    { u32 _a = (r1 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r8);
    _cfg_wr32(_b + 16u, r9);
    _cfg_wr32(_b + 20u, r10);
    }
    r3 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) - (0x18u);
    if (!Z) { _cfg_wr32((r0 + 0x28u), r7); r0 = (r0 + 0x28u); }
    r1 = (r2 >> 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024b464; }
L_0024b4b0:;
    _cfg_wr32((r0 + 0x28u), r7);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x50u), r7);
    r0 = (r0 + 0x50u);
    if (!Z) { goto L_0024b4b0; }
    sp = (sp) + (0x40u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_0024b4cc:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (N != V) { goto L_0024b464; }
    r1 = (r12) + ((r12 << 2u));
    r3 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r3 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0024b464; }
    r1 = (r12) + (0x1u);
    s[1] = r1;
    r1 = (r4 << 8u);
    r8 = (r4 << 16u);
    r5 = (r1 >> 24u);
    r1 = (r4 >> 24u);
    s[2] = r1;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r8 = (r8 >> 24u);
    s[3] = r5;
    r4 = (r4) & (0xffu);
    s[4] = r8;
    s[8] = _cfg_rd32((r3 + 0x1cu));
    s[10] = _cfg_rd32((r3 + 0x18u));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[17] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[8]));
    s[13] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[10]));
    s[7] = _cfg_u32(_cfg_f32(s[12]) / _cfg_f32(s[1]));
    s[1] = r4;
    s[6] = _cfg_u32(static_cast<float>(s[3]));
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    r9 = (r7) + (0x100u);
    r2 = (r3) - (0x28u);
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x100u), s[2]);
    _cfg_wr32((r7 + 0x104u), s[4]);
    _cfg_wr32((r7 + 0x108u), s[1]);
    _cfg_wr32((r7 + 0x10cu), s[3]);
    _cfg_wr32((r7 + 0x110u), s[2]);
    _cfg_wr32((r7 + 0x114u), s[4]);
    _cfg_wr32((r7 + 0x118u), s[1]);
    _cfg_wr32((r7 + 0x11cu), s[3]);
    r1 = _cfg_rd32((r3 + 0x14u));
    r8 = (r1 << 16u);
    r5 = (r1 << 8u);
    r4 = (r1 >> 24u);
    r8 = (r8 >> 24u);
    r1 = (r1) & (0xffu);
    s[4] = r8;
    s[3] = r1;
    r5 = (r5 >> 24u);
    s[1] = r4;
    s[2] = r5;
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    s[5] = _cfg_rd32((r7 + 0x100u));
    s[0] = _cfg_rd32((r7 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    _cfg_wr32((r7 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x114u));
    s[5] = _cfg_rd32((r7 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    _cfg_wr32((r7 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x118u));
    s[5] = _cfg_rd32((r7 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    _cfg_wr32((r7 + 0x118u), s[0]);
    s[5] = _cfg_rd32((r7 + 0x10cu));
    s[0] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[7]));
    _cfg_wr32((r7 + 0x11cu), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[7]));
    _cfg_wr32((r7 + 0x100u), s[0]);
    _cfg_wr32((r7 + 0x104u), s[0]);
    _cfg_wr32((r7 + 0x108u), s[0]);
    _cfg_wr32((r7 + 0x10cu), s[5]);
    s[6] = _cfg_rd32((r7 + 0x110u));
    r1 = (r7) + (0x108u);
    r4 = 0x0u;
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    _cfg_wr32((r7 + 0x100u), s[6]);
    s[6] = _cfg_rd32((r7 + 0x114u));
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    _cfg_wr32((r7 + 0x104u), s[6]);
    s[6] = _cfg_rd32((r7 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    _cfg_wr32((r7 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((r7 + 0x10cu), s[0]);
    s[11] = _cfg_rd32((r7 + 0x100u));
    s[0] = _cfg_rd32((r7 + 0x104u));
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r1 = (r12) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (C && !Z) { r5 = r1; }
    if (!C || Z) { goto L_0024b464; }
L_0024b674:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[7]));
    { u32 _b = r3;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r1 = (r7) + (0x100u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r7) + (0x110u);
    { u32 _b = r0;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    s[9] = _cfg_u32(_cfg_f32(s[12]) - _cfg_f32(s[16]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r7) + (0x100u);
    r12 = (r7) + (0x110u);
    s[14] = _cfg_rd32((r7 + 0x100u));
    s[15] = _cfg_rd32((r7 + 0x110u));
    r8 = (r7) + (0x100u);
    s[14] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[9]));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    _cfg_wr32((r7 + 0x100u), s[14]);
    s[14] = _cfg_rd32((r7 + 0x104u));
    s[15] = _cfg_rd32((r7 + 0x114u));
    s[14] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[9]));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    _cfg_wr32((r7 + 0x104u), s[14]);
    s[14] = _cfg_rd32((r7 + 0x108u));
    s[15] = _cfg_rd32((r7 + 0x118u));
    s[14] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[9]));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    _cfg_wr32((r1 + 0x8u), s[14]);
    s[14] = _cfg_rd32((r1 + 0xcu));
    s[15] = _cfg_rd32((r7 + 0x11cu));
    s[9] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[9]));
    s[14] = s[8];
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[17]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[15]) * _cfg_f32(s[16])));
    _cfg_wr32((r1 + 0xcu), s[9]);
    s[9] = s[10];
    r1 = (r7) + (0x100u);
    s[15] = _cfg_rd32((r7 + 0x108u));
    s[20] = _cfg_rd32((r7 + 0x10cu));
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[13]) * _cfg_f32(s[16])));
    _cfg_wr32((r2 + 0x8u), s[15]);
    _cfg_wr32((r2 + 0xcu), s[20]);
    _cfg_wr32((r2 + 0x18u), s[9]);
    _cfg_wr32((r2 + 0x1cu), s[14]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r1 = (r7) + (0x100u);
    _cfg_wr32(r12, s[11]);
    _cfg_wr32((r12 + 0x4u), s[0]);
    _cfg_wr32((r12 + 0x8u), s[5]);
    _cfg_wr32((r12 + 0xcu), s[6]);
    s[1] = _cfg_rd32((r7 + 0x100u));
    s[2] = _cfg_rd32(r12);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x104u));
    s[2] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r7 + 0x108u));
    s[2] = _cfg_rd32((r12 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r7 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r12 + 0xcu));
    s[1] = _cfg_rd32((r7 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0xcu), s[1]);
    s[1] = _cfg_rd32(r8);
    s[2] = _cfg_rd32((r8 + 0x4u));
    r8 = (r8) + (0x8u);
    s[9] = s[1];
    s[9] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[30]));
    s[14] = s[2];
    { u32 _b = r8;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[14] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[30]));
    s[15] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[30]));
    s[19] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[30]));
    s[18] = static_cast<u32>(_cfg_f32(s[9]));
    s[9] = static_cast<u32>(_cfg_f32(s[14]));
    s[14] = static_cast<u32>(_cfg_f32(s[15]));
    r1 = s[18];
    r8 = s[9];
    s[9] = static_cast<u32>(_cfg_f32(s[19]));
    r1 = (r1 << 24u);
    r12 = s[14];
    r9 = (r8) & (0xffu);
    r8 = (r12) & (0xffu);
    r1 = (r1) | ((r9 << 16u));
    r1 = (r1) | ((r8 << 8u));
    r12 = s[9];
    r12 = (r12) & (0xffu);
    r1 = (r1) | (r12);
    _cfg_wr32((r2 + 0x14u), r1);
    _cfg_wr32((r2 + 0x10u), r6);
    r2 = (r2) - (0x28u);
    if (C && !Z) { goto L_0024b674; }
    sp = (sp) + (0x40u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00301b80, 2132)
extern "C" u32 __h18_lift_00301b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00301b80");
extern "C" u32 __h18_lift_00301b80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    sp = (sp) - (0x24u);
    r8 = _cfg_rd32((r0 + 0x20u));
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x18u), r0);
    { u32 _a = (r9 + 0x18u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r8 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301e8c; }
    r2 = (r8) + (0x10u);
    r0 = _cfg_rd32((r8 + 0x20u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r7 = _cfg_rd32((r8 + 0x1cu));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x20u), r1);
    r0 = _cfg_rd8((r8 + 0x9cu));
    s[22] = 0x0u;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = 0x4ea91cu;
    s[16] = s[22];
    s[18] = _cfg_rd32((r8 + 0xe4u));
    s[19] = _cfg_rd32((r8 + 0xe0u));
    _cfg_wr32((r0 + 0xcu), r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301c1c; }
    r0 = _cfg_rd32((r9 + 0x10u));
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00301c1c; }
    r0 = 0x0u;
    r11 = r0;
    _cfg_wr32(sp, r0);
    goto L_00301cf4;
L_00301c1c:;
    r0 = _cfg_rd32((r9 + 0x10u));
    s[17] = 0x3f8ccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00301c80; }
    r0 = _cfg_rd8((r8 + 0xbdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301c80; }
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { r11 = _cfg_rd32((r9 + 0x4u)); }
    if (Z || (N != V)) { goto L_00301cf4; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r8 + 0x28u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    goto L_00301cf4;
L_00301c80:;
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00301cc4; }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r8 + 0x28u));
    s[1] = _cfg_rd32((r8 + 0x24u));
    s[2] = _cfg_rd32((r9 + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r9 + 0x14u), s[2]);
    s[0] = s[2];
    goto L_00301cd8;
L_00301cc4:;
    s[0] = _cfg_rd32((r8 + 0x24u));
    s[1] = _cfg_rd32((r9 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_00301cd8:;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r11 = s[1];
    s[1] = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_00301cf4:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_00301e8c; }
    s[26] = 0x40000000u;
    s[27] = 0x40c90fdbu;
    s[24] = 0x3f800000u;
    s[25] = 0x3f000000u;
L_00301d10:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_00301d40; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x1u)); }
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r9;
    r0 = __h18_call_0024b9d0(r0, r1, r2, r3);
L_00301d40:;
    r6 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_add_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_00301e78; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_00301eb8; }
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[0] = r6;
    r1 = (sp) + (0x8u);
    r2 = 0x4ea81cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r0 = (r2) + (0x110u);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = (r2) + (0x100u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r2) + (0x110u);
    r12 = r3;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r2) + (0x100u);
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[19]) * _cfg_f32(s[4])));
    _cfg_vcmp_f(s[22], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = r6;
    s[2] = _cfg_rd32((r5 + 0x4u));
    if (!Z && (N == V)) { s[0] = s[22]; }
    s[5] = _cfg_rd32(r5);
    s[4] = _cfg_rd32((r5 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[18]) * _cfg_f32(s[3])));
    _cfg_wr32((r2 + 0x108u), s[0]);
    _cfg_wr32((r2 + 0x10cu), s[16]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[0] = _cfg_rd32((r2 + 0x100u));
    s[1] = _cfg_rd32((r2 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x104u));
    s[1] = _cfg_rd32((r2 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x108u));
    s[1] = _cfg_rd32((r2 + 0x118u));
    r2 = r6;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    r1 = r8;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[3] = _cfg_rd32((r3 + 0xcu));
    r3 = (sp) + (0x8u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r4;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = __h18_call_0024afec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    _cfg_wr32((r4 + 0x10u), r0);
L_00301e78:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    r5 = (r5) + (0x1cu);
    r4 = (r4) + (0x28u);
    if (!C) { goto L_00301d10; }
L_00301e8c:;
    sp = (sp) + (0x24u);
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
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00301eb8:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00301e78; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xd4u));
    s[3] = _cfg_rd32((r8 + 0xd0u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[17] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[25]));
    s[20] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[17]));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[25]));
    r0 = 0x4ea81cu;
    r2 = (r0) + (0x100u);
    _cfg_wr32((r0 + 0x100u), s[21]);
    _cfg_wr32((r0 + 0x104u), s[20]);
    r1 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    _cfg_wr32((r0 + 0x108u), s[0]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00301f64; }
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r1, s[4]);
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x4u), s[2]);
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x8u), s[3]);
L_00301f64:;
    r1 = _cfg_rd32((sp + 0x18u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_00301fdc; }
    r1 = (r0) + (0x140u);
    s[5] = _cfg_rd32(r2);
    s[14] = _cfg_rd32((r0 + 0x14cu));
    r3 = (r2) + (0x4u);
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    }
    s[12] = _cfg_rd32((r0 + 0x15cu));
    s[6] = _cfg_rd32((r0 + 0x150u));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[14]));
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32((r0 + 0x154u));
    s[10] = _cfg_rd32((r0 + 0x158u));
    s[13] = _cfg_rd32((r0 + 0x16cu));
    s[7] = _cfg_rd32((r0 + 0x160u));
    s[9] = _cfg_rd32((r0 + 0x164u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[11] = _cfg_rd32((r0 + 0x168u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_00301fdc:;
    r6 = r0;
    r0 = (r0) + (0x100u);
    s[21] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((r0 + 0x4u));
    s[20] = _cfg_rd32((r0 + 0x8u));
    s[16] = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32(r5, s[21]);
    _cfg_wr32((r5 + 0x4u), s[17]);
    _cfg_wr32((r5 + 0x8u), s[20]);
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xdcu));
    s[3] = _cfg_rd32((r8 + 0xd8u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0xcu), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xccu));
    s[2] = _cfg_rd32((r8 + 0xc8u));
    _cfg_wr32((r6 + 0x100u), s[21]);
    s[3] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[23] = s[22];
    _cfg_wr32((r6 + 0x104u), s[17]);
    _cfg_wr32((r6 + 0x108u), s[20]);
    _cfg_wr32((r6 + 0x10cu), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r8 + 0xd8u));
    _cfg_vcmp_f(s[1], s[23], N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00302088; }
    s[1] = _cfg_rd32((r6 + 0x100u));
    s[3] = _cfg_rd32((r6 + 0x104u));
    s[2] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((r6 + 0x100u), s[1]);
    _cfg_wr32((r6 + 0x104u), s[3]);
    _cfg_wr32((r6 + 0x108u), s[2]);
L_00302088:;
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003020fc; }
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[23];
    _cfg_wr32((r6 + 0x110u), s[0]);
    r2 = (r6) + (0x110u);
    _cfg_wr32((r6 + 0x114u), s[3]);
    _cfg_wr32((r6 + 0x118u), s[2]);
    _cfg_wr32((r6 + 0x11cu), s[1]);
    s[0] = _cfg_rd32((r6 + 0x100u));
    s[1] = _cfg_rd32((r6 + 0x110u));
    r1 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x104u));
    s[1] = _cfg_rd32((r6 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_rd32((r6 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x10cu), s[0]);
    goto L_003021b8;
L_003020fc:;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[23];
    _cfg_wr32((r6 + 0x110u), s[0]);
    r0 = (r6) + (0x110u);
    _cfg_wr32((r6 + 0x114u), s[3]);
    _cfg_wr32((r6 + 0x118u), s[2]);
    r1 = r0;
    _cfg_wr32((r6 + 0x11cu), s[1]);
    s[0] = _cfg_rd32((r6 + 0x100u));
    s[1] = _cfg_rd32(r1);
    r0 = (r6) + (0x100u);
    r2 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r12 = r1;
    r3 = (r6) + (0x100u);
    _cfg_wr32((r6 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32(r3);
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r3, s[0]);
    s[0] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r12 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r12 + 0xcu));
    s[0] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0xcu), s[0]);
L_003021b8:;
    r1 = (r6) + (0x100u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x6cu));
    r1 = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = (r5) + (0x14u); }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x10u), s[2]);
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[23]); _cfg_wr32(_b + 4u, s[24]); } }
    if (Z) { goto L_00302254; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x98u));
    r1 = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x18u), s[2]);
    if (!Z) { _cfg_wr32((r5 + 0x14u), s[23]); }
    if (!Z) { goto L_00302254; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = s[27];
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x14u), s[0]);
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    /* nop/hint */
    if (Z) { goto L_00302254; }
    s[0] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x18u), s[0]);
L_00302254:;
    r2 = _cfg_rd32(sp);
    r1 = 0x0u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    if (Z) { goto L_0030235c; }
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x20u));
    /* nop/hint */
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    s[0] = r1;
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x110u);
    r0 = r6;
    r3 = (r0) + (0x104u);
    r2 = (r0) + (0x100u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r6 = r2;
    r1 = (r0) + (0x110u);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[25])));
    _cfg_vcmp_f(s[1], s[23], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[6] = _cfg_rd32((r5 + 0x4u));
    if (!C) { s[1] = s[23]; }
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[2] = _cfg_rd32(r5);
    s[5] = _cfg_rd32((r5 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[2]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[4]) * _cfg_f32(s[25])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0xcu));
    r1 = (r0) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xcu), s[0]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x10u), s[3]);
L_0030235c:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r3 = (sp) + (0x8u);
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    r0 = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    if (Z) { goto L_003023cc; }
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_0024b804(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x10u), r0);
L_003023cc:;
    r11 = (r11) - (0x1u);
    goto L_00301e78;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0030c044, 2168)
extern "C" u32 __h18_lift_0030c044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030c044");
extern "C" u32 __h18_lift_0030c044(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x24u);
    r8 = _cfg_rd32((r0 + 0x20u));
    r10 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x18u), r0);
    { u32 _a = (r9 + 0x18u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r8 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030c348; }
    r1 = (r8) + (0x10u);
    s[22] = 0x0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    s[16] = s[22];
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x4u), r12);
    r0 = _cfg_rd8((r8 + 0x9cu));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = 0x4ea91cu;
    s[18] = _cfg_rd32((r8 + 0xe4u));
    s[19] = _cfg_rd32((r8 + 0xe0u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r7);
    }
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030c0d0; }
    r0 = _cfg_rd32((r9 + 0x10u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030c0d0; }
    r0 = 0x0u;
    r11 = r0;
    _cfg_wr32(sp, r0);
    goto L_0030c1a8;
L_0030c0d0:;
    r0 = _cfg_rd32((r9 + 0x10u));
    s[17] = 0x3f8ccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030c134; }
    r0 = _cfg_rd8((r8 + 0xbdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030c134; }
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { r11 = _cfg_rd32((r9 + 0x4u)); }
    if (Z || (N != V)) { goto L_0030c1a8; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r8 + 0x28u));
    s[1] = _cfg_rd32((r9 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    goto L_0030c1a8;
L_0030c134:;
    s[0] = _cfg_rd32((r8 + 0x28u));
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0030c178; }
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[3] = _cfg_rd32((r8 + 0x28u));
    s[1] = _cfg_rd32((r8 + 0x24u));
    s[2] = _cfg_rd32((r9 + 0x14u));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r9 + 0x14u), s[2]);
    s[0] = s[2];
    goto L_0030c18c;
L_0030c178:;
    s[0] = _cfg_rd32((r8 + 0x24u));
    s[1] = _cfg_rd32((r9 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_0030c18c:;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r11 = s[1];
    s[1] = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x14u), s[0]);
L_0030c1a8:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (!C || Z) { goto L_0030c348; }
    s[27] = 0x40000000u;
    s[28] = 0x3c8efa35u;
    s[29] = 0x3fc90fdbu;
    s[26] = 0x4222f983u;
    s[30] = 0x40c90fdbu;
    s[24] = 0x3f800000u;
    s[25] = 0x3f000000u;
L_0030c1d0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0030c200; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x1u)); }
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r9;
    r0 = __h18_call_0024b9d0(r0, r1, r2, r3);
L_0030c200:;
    r6 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_add_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_0030c334; }
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0030c380; }
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    s[0] = r6;
    r1 = (sp) + (0x8u);
    r2 = 0x4ea81cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r0 = (r2) + (0x110u);
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = (r2) + (0x100u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r2) + (0x110u);
    r12 = r3;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = (r2) + (0x100u);
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[19]) * _cfg_f32(s[4])));
    _cfg_vcmp_f(s[22], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = r6;
    s[2] = _cfg_rd32((r5 + 0x4u));
    if (!Z && (N == V)) { s[0] = s[22]; }
    s[5] = _cfg_rd32(r5);
    s[4] = _cfg_rd32((r5 + 0x8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[18]) * _cfg_f32(s[3])));
    _cfg_wr32((r2 + 0x108u), s[0]);
    _cfg_wr32((r2 + 0x10cu), s[16]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[0] = _cfg_rd32((r2 + 0x100u));
    s[1] = _cfg_rd32((r2 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r2 + 0x104u));
    s[1] = _cfg_rd32((r2 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x104u), s[0]);
    s[1] = _cfg_rd32((r2 + 0x108u));
    s[0] = _cfg_rd32((r2 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r12;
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
    r2 = r6;
    r3 = (sp) + (0x8u);
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_rd32((r5 + 0x18u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1cu), s[1]);
    s[0] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = __h18_call_0024afec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    _cfg_wr32((r4 + 0x10u), r0);
L_0030c334:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    r5 = (r5) + (0x1cu);
    r4 = (r4) + (0x28u);
    if (!C) { goto L_0030c1d0; }
L_0030c348:;
    sp = (sp) + (0x24u);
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
L_0030c380:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030c334; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[25]));
    s[2] = s[27];
    s[1] = _cfg_rd32((r8 + 0xe8u));
    s[20] = s[29];
    r0 = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = s[28];
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[25]));
    s[20] = _cfg_u32((-_cfg_f32(s[20])) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xd4u));
    s[3] = _cfg_rd32((r8 + 0xd0u));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = s[26];
    s[23] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = s[23];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[20] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[24]));
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = s[23];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r6 = 0x4ea81cu;
    r2 = (r6) + (0x100u);
    _cfg_wr32((r6 + 0x100u), s[21]);
    _cfg_wr32((r6 + 0x104u), s[20]);
    _cfg_wr32((r6 + 0x108u), s[0]);
    _cfg_wr32((r6 + 0x10cu), s[16]);
    s[2] = _cfg_rd32((r6 + 0x100u));
    s[0] = _cfg_rd32((r6 + 0x104u));
    s[3] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[22], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0030c450; }
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x8u), s[4]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
L_0030c450:;
    r1 = _cfg_rd32((sp + 0x18u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_0030c4cc; }
    r2 = (r6) + (0x140u);
    s[5] = _cfg_rd32((r6 + 0x100u));
    s[14] = _cfg_rd32((r6 + 0x14cu));
    r0 = (r6) + (0x104u);
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    }
    r3 = (r6) + (0x100u);
    s[12] = _cfg_rd32((r6 + 0x15cu));
    s[6] = _cfg_rd32((r6 + 0x150u));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[14]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32((r6 + 0x154u));
    s[10] = _cfg_rd32((r6 + 0x158u));
    s[13] = _cfg_rd32((r6 + 0x16cu));
    s[7] = _cfg_rd32((r6 + 0x160u));
    s[9] = _cfg_rd32((r6 + 0x164u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[11] = _cfg_rd32((r6 + 0x168u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
L_0030c4cc:;
    r0 = 0x0u;
    s[21] = _cfg_rd32((r6 + 0x100u));
    s[17] = _cfg_rd32((r6 + 0x104u));
    s[20] = _cfg_rd32((r6 + 0x108u));
    s[16] = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32(r5, s[21]);
    _cfg_wr32((r5 + 0x4u), s[17]);
    _cfg_wr32((r5 + 0x8u), s[20]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xdcu));
    s[3] = _cfg_rd32((r8 + 0xd8u));
    r0 = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0xcu), s[0]);
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0xccu));
    s[2] = _cfg_rd32((r8 + 0xc8u));
    _cfg_wr32((r6 + 0x100u), s[21]);
    s[3] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    s[23] = s[22];
    _cfg_wr32((r6 + 0x104u), s[17]);
    _cfg_wr32((r6 + 0x108u), s[20]);
    _cfg_wr32((r6 + 0x10cu), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32((r8 + 0xd8u));
    _cfg_vcmp_f(s[1], s[23], N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0030c564; }
    r0 = (r6) + (0x100u);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
L_0030c564:;
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0030c5d8; }
    s[3] = s[0];
    s[2] = s[23];
    s[1] = s[0];
    r2 = (r6) + (0x110u);
    r1 = r2;
    _cfg_wr32((r6 + 0x110u), s[0]);
    _cfg_wr32((r6 + 0x114u), s[3]);
    r2 = (r6) + (0x118u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    s[0] = _cfg_rd32((r6 + 0x100u));
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x10cu), s[0]);
    goto L_0030c694;
L_0030c5d8:;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[23];
    _cfg_wr32((r6 + 0x110u), s[0]);
    r0 = (r6) + (0x110u);
    _cfg_wr32((r6 + 0x114u), s[3]);
    _cfg_wr32((r6 + 0x118u), s[2]);
    r1 = r0;
    _cfg_wr32((r6 + 0x11cu), s[1]);
    s[0] = _cfg_rd32((r6 + 0x100u));
    s[1] = _cfg_rd32(r1);
    r0 = (r6) + (0x100u);
    r2 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r12 = r1;
    r3 = (r6) + (0x100u);
    _cfg_wr32((r6 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[0] = _cfg_rd32(r3);
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r3, s[0]);
    s[0] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_rd32((r12 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r12 + 0xcu));
    s[0] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0xcu), s[0]);
L_0030c694:;
    r1 = (r6) + (0x100u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x6cu));
    r1 = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = (r5) + (0x14u); }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x10u), s[2]);
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[23]); _cfg_wr32(_b + 4u, s[24]); } }
    if (Z) { goto L_0030c730; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x98u));
    r1 = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((r5 + 0x18u), s[2]);
    if (!Z) { _cfg_wr32((r5 + 0x14u), s[23]); }
    if (!Z) { goto L_0030c730; }
    r0 = 0x0u;
    r0 = __h18_call_0024ba44(r0, r1, r2, r3);
    s[1] = s[30];
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x14u), s[0]);
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    /* nop/hint */
    if (Z) { goto L_0030c730; }
    s[0] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x18u), s[0]);
L_0030c730:;
    r2 = _cfg_rd32(sp);
    r1 = 0x0u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    if (Z) { goto L_0030c844; }
    r0 = 0x0u;
    r0 = __h18_call_0024b990(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x20u));
    /* nop/hint */
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    s[0] = r1;
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    r1 = (r6) + (0x110u);
    r0 = r6;
    r3 = (r0) + (0x104u);
    r2 = (r0) + (0x100u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r6 = r2;
    r1 = (r0) + (0x110u);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[25])));
    _cfg_vcmp_f(s[1], s[23], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[6] = _cfg_rd32((r5 + 0x4u));
    if (!C) { s[1] = s[23]; }
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[2] = _cfg_rd32(r5);
    s[5] = _cfg_rd32((r5 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[2]);
    _cfg_wr32((r0 + 0x10cu), s[16]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[4]) * _cfg_f32(s[25])));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0xcu));
    r1 = (r0) + (0x104u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xcu), s[0]);
    r3 = _cfg_rd32((r0 + 0x100u));
    r0 = _cfg_rd32((r0 + 0x10cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r6 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32(r4, r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r4 + 0x10u), s[3]);
L_0030c844:;
    r2 = _cfg_rd32((r4 + 0x10u));
    r3 = (sp) + (0x8u);
    r1 = r8;
    r0 = r4;
    r0 = __h18_call_0024b874(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    r0 = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    if (Z) { goto L_0030c8b4; }
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_0024b804(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x10u), r0);
L_0030c8b4:;
    r11 = (r11) - (0x1u);
    goto L_0030c334;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x002c7cc4, 2184)
extern "C" u32 __h18_lift_002c7cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7cc4");
extern "C" u32 __h18_lift_002c7cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[440];
    _cfg_zero_sp(sp_buf, 440u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 440));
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
    r10 = r0;
    r8 = 0x4ea81cu;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x134u);
    r0 = _cfg_rd32((r0 + 0x4u));
    s[20] = 0x3b808081u;
    r1 = (r0 << 8u);
    r12 = (r0 << 16u);
    r2 = (r0 >> 24u);
    r3 = (r1 >> 24u);
    s[2] = r2;
    r1 = (r12 >> 24u);
    s[3] = r3;
    r0 = (r0) & (0xffu);
    s[0] = r1;
    s[1] = r0;
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    r1 = (r8) + (0x104u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(static_cast<float>(s[1]));
    s[25] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[20]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[23] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    _cfg_wr32((r8 + 0x100u), s[25]);
    _cfg_wr32((r8 + 0x10cu), s[23]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (sp) + (0x38u);
    r5 = _cfg_rd32((r10 + 0x4cu));
    r0 = r5;
    r4 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    r0 = (sp) + (0x90u);
    r0 = __h18_call_0028cbd0(r0, r1, r2, r3);
    s[18] = 0x0u;
    s[19] = 0x3f800000u;
    _cfg_wr32((sp + 0x9cu), s[18]);
    _cfg_wr32((sp + 0xacu), s[18]);
    _cfg_wr32((sp + 0xbcu), s[18]);
    _cfg_wr32((sp + 0xc0u), s[18]);
    _cfg_wr32((sp + 0xc4u), s[18]);
    r2 = (sp) + (0xc8u);
    r1 = (sp) + (0x90u);
    r0 = r1;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r1 = (sp) + (0x38u);
    r3 = (sp) + (0x108u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (sp) + (0x90u);
    r2 = (sp) + (0xfcu);
    r0 = r1;
    s[5] = _cfg_u32((-_cfg_f32(s[0])));
    s[4] = _cfg_u32((-_cfg_f32(s[1])));
    s[3] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((sp + 0xfcu), s[5]);
    _cfg_wr32((sp + 0x100u), s[4]);
    _cfg_wr32((sp + 0x104u), s[3]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002a37a4(r0, r1, r2, r3);
    r2 = (sp) + (0x90u);
    r1 = (sp) + (0x108u);
    r0 = r2;
    r0 = __h18_call_002a3788(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r1 = (sp) + (0x90u);
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002b9438(r0, r1, r2, r3);
    r0 = _cfg_rd16((r10 + 0xcu));
    r6 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_002c8254; }
    r0 = _cfg_rd32((r5 + 0xcu));
    s[21] = 0x437f0000u;
    s[22] = 0x4222f983u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002c8260; }
    r1 = (sp) + (0x118u);
    r0 = r5;
    r0 = __h18_call_0024faa4(r0, r1, r2, r3);
    r1 = (sp) + (0x38u);
    r0 = r5;
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    r7 = (sp) + (0x118u);
    r0 = (r8) + (0x100u);
    { u32 _b = r7;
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
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x38u));
    r0 = (r8) + (0x148u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r8 + 0x170u), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    if (!Z && (N == V)) { r7 = 0x472550u; }
    r5 = 0x0u;
    _cfg_wr32((r8 + 0x174u), r1);
    r1 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32((r8 + 0x178u), r1);
    r1 = _cfg_rd32((sp + 0x44u));
    _cfg_wr32((r8 + 0x17cu), r1);
    s[26] = _cfg_rd32((r8 + 0x140u));
    s[29] = _cfg_rd32((r8 + 0x144u));
    s[30] = _cfg_rd32((r8 + 0x150u));
    { u32 _b = r0;
    s[27] = _cfg_rd32(_b + 0u);
    s[28] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r8 + 0x154u));
    _cfg_wr32((sp + 0xe4u), r0);
    r0 = _cfg_rd32((r8 + 0x15cu));
    s[31] = _cfg_rd32((r8 + 0x158u));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((r8 + 0x160u));
    _cfg_wr32((sp + 0x130u), r0);
    r0 = _cfg_rd32((r8 + 0x164u));
    _cfg_wr32((sp + 0x50u), r0);
    r0 = _cfg_rd32((r8 + 0x168u));
    _cfg_wr32((sp + 0xe8u), r0);
    r0 = _cfg_rd32((r8 + 0x16cu));
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((r8 + 0x170u));
    _cfg_wr32((sp + 0xf0u), r0);
    r0 = _cfg_rd32((r8 + 0x174u));
    _cfg_wr32((sp + 0x60u), r0);
    r0 = _cfg_rd32((r8 + 0x178u));
    _cfg_wr32((sp + 0xf8u), r0);
    r9 = _cfg_rd32((r8 + 0x17cu));
    if (Z || (N != V)) { goto L_002c8254; }
L_002c7ec0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002c8244; }
    r3 = 0x4ea81cu;
    r0 = (sp) + (0x4cu);
    s[2] = _cfg_rd32((sp + 0xe4u));
    s[5] = _cfg_rd32((sp + 0xe8u));
    s[6] = _cfg_rd32((sp + 0x58u));
    s[7] = _cfg_rd32((sp + 0xf0u));
    s[8] = _cfg_rd32((sp + 0x60u));
    s[9] = _cfg_rd32((sp + 0xf8u));
    r8 = (r3) + (0x170u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (r3) + (0x148u);
    _cfg_wr32((r3 + 0x140u), s[26]);
    _cfg_wr32((r3 + 0x144u), s[29]);
    _cfg_wr32((r3 + 0x150u), s[30]);
    _cfg_wr32((r3 + 0x154u), s[2]);
    _cfg_wr32((r3 + 0x158u), s[31]);
    _cfg_wr32((r3 + 0x15cu), s[3]);
    s[1] = 0x3b808081u;
    s[0] = 0x437f0000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[27]);
    _cfg_wr32(_b + 4u, s[28]);
    }
    r0 = (r3) + (0x164u);
    s[2] = _cfg_rd32((sp + 0x130u));
    _cfg_wr32((r3 + 0x160u), s[2]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    _cfg_wr32(_b + 16u, s[8]);
    _cfg_wr32(_b + 20u, s[9]);
    }
    r0 = (r3) + (0x100u);
    r2 = r0;
    r1 = (r2) + (0x4u);
    _cfg_wr32((r3 + 0x17cu), r9);
    r12 = r0;
    { u32 _b = r4;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    s[11] = _cfg_rd32((r3 + 0x140u));
    s[4] = _cfg_rd32(r2);
    s[9] = _cfg_rd32((r3 + 0x150u));
    s[12] = _cfg_rd32((r3 + 0x154u));
    s[15] = _cfg_rd32((r3 + 0x158u));
    s[20] = _cfg_rd32((r3 + 0x15cu));
    s[10] = _cfg_rd32((r3 + 0x160u));
    s[18] = _cfg_rd32((r3 + 0x168u));
    s[19] = _cfg_rd32((r3 + 0x148u));
    s[13] = _cfg_rd32((r3 + 0x164u));
    s[14] = _cfg_rd32((r3 + 0x144u));
    s[21] = _cfg_rd32((r3 + 0x16cu));
    s[22] = _cfg_rd32((r3 + 0x14cu));
    { u32 _b = r8;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    s[8] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[11])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[19])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[14])));
    s[9] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[11] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[12]));
    s[12] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[15]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[22])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[3]) * _cfg_f32(s[13])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[3]) * _cfg_f32(s[18])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[21])));
    s[3] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[8]));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    r2 = (r3) + (0x110u);
    _cfg_wr32((r0 + 0xcu), s[2]);
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r0 = (r3) + (0x110u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r1 = _cfg_rd32((r4 + 0x14u));
    r8 = (r1 << 8u);
    r8 = (r8 >> 24u);
    s[2] = r8;
    r8 = (r1 << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r8 = (r8 >> 24u);
    s[2] = r8;
    r8 = (r1 >> 24u);
    r1 = (r1) & (0xffu);
    { u32 _b = r7;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = r8;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = r1;
    r1 = (r2) + (0x4u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32((sp + 0x1cu), s[2]);
    _cfg_wr32(r12, s[5]);
    _cfg_wr32((r12 + 0x4u), s[4]);
    _cfg_wr32((r12 + 0x8u), s[3]);
    _cfg_wr32((r12 + 0xcu), s[1]);
    _cfg_wr32(r2, s[25]);
    _cfg_wr32((r2 + 0xcu), s[23]);
    r2 = r12;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r3) + (0x100u);
    s[2] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r3 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x104u));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x108u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r3 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_wr32((r1 + 0xcu), s[1]);
    s[1] = _cfg_rd32((r12 + 0x8u));
    s[4] = _cfg_rd32((r12 + 0xcu));
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    goto L_002c80d4;
L_002c80d4:;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r2 = (r1) & (0xffu);
    r0 = (r0 << 24u);
    r0 = (r0) | ((r2 << 16u));
    r3 = s[1];
    r1 = s[0];
    r3 = (r3) & (0xffu);
    r1 = (r1) & (0xffu);
    r0 = (r0) | ((r3 << 8u));
    r0 = (r0) | (r1);
    r0 = _cfg_rev32(r0);
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (Z) { goto L_002c8244; }
    r0 = _cfg_rd32((r10 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = (sp) + (0x78u);
    r0 = __h18_call_00256f18(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x88u));
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = (sp) + (0x7cu);
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = 0x3d000000u;
    s[6] = _cfg_rd32((sp + 0x78u));
    s[3] = _cfg_rd32((sp + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[22] = 0x4222f983u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[24] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[21] = s[0];
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[22] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[21]));
    s[21] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[21]));
    s[24] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[0]));
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[22])));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[20]));
    r0 = _cfg_rd32((sp + 0xd4u));
    s[4] = 0x0u;
    s[3] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[1]));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[24]));
    r0 = _cfg_rd32((sp + 0xd4u));
    s[4] = 0x0u;
    s[3] = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[1] = _cfg_u32((-_cfg_f32(s[20])));
    s[0] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[22]));
    r0 = _cfg_rd32((sp + 0xd4u));
    s[4] = 0x3f800000u;
    s[3] = 0x3f800000u;
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[24]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[24]));
    r0 = _cfg_rd32((sp + 0xd4u));
    s[4] = 0x3f800000u;
    s[3] = 0x0u;
    s[2] = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
L_002c8244:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_002c7ec0; }
L_002c8254:;
    sp = (sp) + (0x134u);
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
L_002c8260:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_002c8254; }
    s[26] = s[20]; s[27] = s[21];
    s[29] = s[18];
    s[30] = s[19];
    s[31] = s[22];
L_002c827c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002c8530; }
    r2 = _cfg_rd32((r4 + 0x14u));
    r9 = (r8) + (0x100u);
    r3 = (r8) + (0x110u);
    r1 = (r8) + (0x110u);
    r12 = (r2 << 8u);
    r0 = (r8) + (0x100u);
    r12 = (r12 >> 24u);
    s[0] = r12;
    r12 = (r2 << 16u);
    r7 = (r7) & ~(0xffu);
    r12 = (r12 >> 24u);
    s[1] = r12;
    r12 = (r2 >> 24u);
    s[2] = r12;
    r2 = (r2) & (0xffu);
    s[3] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (r9) + (0x4u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[26]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[26]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[26]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[26]));
    _cfg_wr32(r9, s[2]);
    _cfg_wr32((r9 + 0xcu), s[3]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = (r3) + (0x4u);
    _cfg_wr32(r3, s[25]);
    _cfg_wr32((r3 + 0xcu), s[23]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r2 = r9;
    s[0] = _cfg_rd32(r0);
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_rd32((r9 + 0xcu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[27]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[27]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[27]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r1 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r0 = (r0 << 24u);
    r3 = (r1) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r2 = s[0];
    r1 = s[1];
    r2 = (r2) & (0xffu);
    r1 = (r1) & (0xffu);
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r1);
    r1 = _cfg_rev32(r0);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r0 = _cfg_rev32(r0);
    r2 = (r2 >> 16u);
    r3 = (r3 >> 8u);
    r1 = (r7) | ((r1 >> 24u));
    r2 = (r2 << 8u);
    r2 = (r2) & (0xff00u);
    r1 = (r1) & ~(0xff00u);
    r3 = (r3 << 16u);
    r1 = (r1) | (r2);
    r3 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    r1 = (r1) | (r3);
    r1 = (r1) & ~(0xff000000u);
    r7 = (r1) | ((r0 << 24u));
    r1 = _cfg_rev32(r7);
    r1 = (r1) & ~(0xffu);
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0xd4u), r0);
    if (Z) { goto L_002c8530; }
    r0 = _cfg_rd32((r10 + 0x48u));
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = (sp) + (0x78u);
    r0 = __h18_call_00256f18(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x88u));
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = (sp) + (0x7cu);
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = 0x3d000000u;
    s[6] = _cfg_rd32((sp + 0x78u));
    s[3] = _cfg_rd32((sp + 0x84u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[22] = s[31];
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[28] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    { u32 _b = r4;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[24] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[21] = s[0];
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[22] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[21]));
    s[21] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[21]));
    s[24] = _cfg_u32(_cfg_f32(s[24]) * _cfg_f32(s[0]));
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[22])));
    s[2] = _cfg_u32(_cfg_f32(s[24]) - _cfg_f32(s[20]));
    s[4] = s[29];
    s[3] = s[30];
    r0 = _cfg_rd32((sp + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = s[28];
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[1]));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[24]));
    s[4] = s[29];
    s[3] = s[29];
    r0 = _cfg_rd32((sp + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = s[28];
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[22]));
    s[4] = s[30];
    s[3] = s[30];
    s[2] = s[28];
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[24]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0]));
    goto L_002c84f8;
L_002c84f8:;
    r0 = _cfg_rd32((sp + 0xd4u));
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[24]));
    s[4] = s[30];
    s[3] = s[29];
    r0 = _cfg_rd32((sp + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[2]));
    s[2] = s[28];
    r0 = __h18_call_002b0204(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
L_002c8530:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0x28u);
    if (N != V) { goto L_002c827c; }
    sp = (sp) + (0x134u);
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
};

// DECOMP_FUNC(0x00213b24, 2188)
extern "C" u32 __h18_lift_00213b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00213b24");
extern "C" u32 __h18_lift_00213b24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_00213b98; }
    r0 = 0x1eu;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r10 = r0;
    r0 = r6;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00213c74; case 1u: goto L_00213d70; case 2u: goto L_00213e8c; case 3u: goto L_00213fe8; case 4u: goto L_00214168; case 5u: goto L_002141cc; case 6u: goto L_0021437c; case 7u: goto L_00214268; default: break; } }
    goto L_0021437c;
L_00213b98:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_00251100(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00213c60; }
    r0 = _cfg_rd8((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00213be4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_00213c38; }
    goto L_00214160;
L_00213be4:;
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002143a4; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_00287ab4(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    _cfg_wr16((r0 + 0x62u), r7);
    _cfg_wr16((r0 + 0x60u), r7);
    goto L_002143a4;
L_00213c38:;
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
L_00213c58:;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    goto L_002143a4;
L_00213c60:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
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
L_00213c74:;
    /* nop/hint */
    r0 = __h18_call_002e43f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002143a4; }
    r0 = 0x0u;
    r0 = __h18_call_00221c60(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002d652c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002253c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00213cd0; }
    r0 = __h18_call_002f25a4(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00213cdc;
L_00213cd0:;
    r1 = (~(0x0u));
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_00213cdc:;
    r0 = 0x0u;
    r0 = __h18_call_00295780(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029bc38(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x30u), r7);
    _cfg_wr32((sp + 0x34u), r7);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr32((sp + 0xcu), r7);
    _cfg_wr32((sp + 0x10u), r7);
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr32((sp + 0x18u), r7);
    r1 = r6;
    r0 = sp;
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0x20u), r7);
    _cfg_wr32((sp + 0x24u), r7);
    _cfg_wr32((sp + 0x28u), r7);
    _cfg_wr32((sp + 0x2cu), r7);
    r0 = __h18_call_00333da8(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002cde7c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_00213d70:;
    /* nop/hint */
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002143a4; }
    r0 = __h18_call_0029b310(r0, r1, r2, r3);
    r0 = (~(0x0u));
    /* nop/hint */
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028df0c(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00221c60(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002d652c(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r4 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00213e28; }
    r0 = __h18_call_002253c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002959c4(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00213e20; }
    r0 = __h18_call_002f25a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00213e20; }
    r0 = ((r4) & 0xFFFFu);
    r1 = 0x0u;
    r0 = __h18_call_00295798(r0, r1, r2, r3);
L_00213e20:;
    r0 = 0x1u;
    r0 = __h18_call_00295780(r0, r1, r2, r3);
L_00213e28:;
    /* nop/hint */
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00214384; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00214384; }
    r0 = __h18_call_00290374(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_00333c6c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_00214384; }
    r1 = 0x7u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x3u;
    goto L_00213c58;
L_00213e8c:;
    r0 = 0x2u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r5 + 0x6u));
    r4 = 0x9u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00213ec8; }
    r5 = (r5) + ((r6 << 3u));
    r0 = (r5) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00213f18; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00213f68; }
    goto L_00213fa0;
L_00213ec8:;
    r4 = 0x8u;
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    /* nop/hint */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = (r5) + ((r6 << 3u));
    r3 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x170u));
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00213fa0;
L_00213f18:;
    r1 = _cfg_rd32((r5 + 0x170u));
    r0 = _cfg_rd16((r0 + 0x6eu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0x8u; }
    r1 = 0x1u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x170u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00213fa0;
L_00213f68:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r4 = 0xau;
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x170u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
L_00213fa0:;
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = 0x6u;
    r2 = 0x0u;
    r1 = r4;
    r0 = r10;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_00213fe8:;
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a1538(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r3 = 0xbu;
    r2 = r0;
    r1 = r3;
    r0 = r10;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002143a4; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00214078; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_00214078:;
    r0 = 0x2u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r4 = (r0) + (0x1u);
    r1 = r4;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_002140a8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002140c0; }
    goto L_002143a4;
L_002140a8:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_002140c0:;
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N == V) { goto L_002140f4; }
    r0 = (r5) + ((r4 << 3u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002140f4; }
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_002140f4:;
    r4 = 0x0u;
L_002140f8:;
    r1 = (r5) + ((r4 << 3u));
    r0 = (r1) + (0x100u);
    r2 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00214118; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00214130; }
    goto L_00214144;
L_00214118:;
    r1 = _cfg_rd32((r1 + 0x170u));
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_00250fc4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00214144;
L_00214130:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029be68(r0, r1, r2, r3);
L_00214144:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002140f8; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x5u;
L_00214160:;
    r0 = 0x0u;
    goto L_00213c58;
L_00214168:;
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x6u;
    r1 = 0xcu;
    r0 = r10;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002143a4; }
    r0 = 0x2u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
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
L_002141cc:;
    r4 = 0x3au;
    r0 = 0x2u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x3bu; }
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x6u;
    r1 = r4;
    r0 = r10;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002143a4; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002140a8;
L_00214268:;
    r0 = 0x3u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r4 = r0;
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    r0 = __h18_call_002c684c(r0, r1, r2, r3);
    r9 = r0;
    r1 = r0;
    r2 = 0x1u;
    r0 = r6;
    r0 = __h18_call_00333d2c(r0, r1, r2, r3);
    r8 = (r9) + ((r5 << 1u));
    r2 = 0x1u;
    r0 = _cfg_rd16(r8);
    r1 = 0x0u;
    r0 = __h18_call_0028efe0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x6u;
    r1 = 0x10u;
    r0 = r10;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_002544fc(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00214330; }
    r0 = _cfg_rd16(r8);
    r0 = __h18_call_00348c74(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    r1 = 0x0u;
    r0 = 0x1u;
    if (N == V) { goto L_00214344; }
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x3u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
L_00214330:;
    r0 = r9;
    r0 = __h18_call_00250fb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002143a4;
L_00214344:;
    /* nop/hint */
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_00254514(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_00250fb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00214384;
L_0021437c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002143a4; }
L_00214384:;
    r0 = r6;
    r0 = __h18_call_00348ae4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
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
L_002143a4:;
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
    return r0;
};

// DECOMP_FUNC(0x001f72ac, 2264)
extern "C" u32 __h18_lift_001f72ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f72ac");
extern "C" u32 __h18_lift_001f72ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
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
    r5 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x1b4u);
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r11 = _cfg_rd32(_a); r0 = _wb; }
    r10 = _cfg_rd32((r0 + 0x90u));
    r9 = _cfg_rd32((r0 + 0x9cu));
    (void)_cfg_sub_f(r11, r10, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001f7310; }
    r0 = _cfg_rd8((r5 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7b78; }
    r0 = 0x0u;
    r11 = r0;
    _cfg_wr32((r5 + 0x2cu), r0);
L_001f7310:;
    s[0] = _cfg_rd32((r5 + 0x20u));
    r2 = (r5) + (0x10u);
    r1 = r5;
    r0 = r9;
    r0 = __h18_call_0021a0a8(r0, r1, r2, r3);
    r3 = r10;
    r2 = r11;
    r1 = (r5) + (0x54u);
    r0 = (r5) + (0x30u);
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    s[0] = 0x3b808081u;
    lr = r0;
    r0 = 0x4ea81cu;
    r3 = (r1 << 8u);
    r2 = (r1 >> 24u);
    r12 = (r1 << 16u);
    r3 = (r3 >> 24u);
    s[1] = r2;
    s[2] = r3;
    r12 = (r12 >> 24u);
    r1 = (r1) & (0xffu);
    s[3] = r12;
    s[4] = r1;
    s[6] = _cfg_u32(static_cast<float>(s[1]));
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    r2 = (lr << 8u);
    r1 = (lr << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r2 >> 24u);
    r2 = (lr >> 24u);
    r1 = (r1 >> 24u);
    r12 = (lr) & (0xffu);
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x110u), s[4]);
    _cfg_wr32((r0 + 0x114u), s[3]);
    s[3] = r2;
    s[4] = r12;
    _cfg_wr32((r0 + 0x118u), s[2]);
    _cfg_wr32((r0 + 0x11cu), s[1]);
    s[1] = r3;
    s[2] = r1;
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[3] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x100u), s[2]);
    _cfg_wr32((r0 + 0x104u), s[1]);
    _cfg_wr32((r0 + 0x108u), s[3]);
    _cfg_wr32((r0 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[1] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[1] = _cfg_rd32((r0 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[1] = _cfg_rd32((r0 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x11cu));
    s[0] = _cfg_rd32((r0 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x10cu), s[0]);
    r0 = (r0) + (0x100u);
    s[0] = 0x437f0000u;
    s[4] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[4]));
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[5]));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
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
    r2 = _cfg_rev32(r0);
    r1 = (r1 >> 16u);
    r3 = (r2 >> 24u);
    r1 = (r1 << 8u);
    r2 = (r1) & (0xff00u);
    r1 = (r4) & ~(0xffu);
    r1 = (r1) | (r3);
    r3 = _cfg_rev32(r0);
    r0 = _cfg_rev32(r0);
    r3 = (r3 >> 8u);
    r12 = (r0 << 24u);
    r0 = (r1) & ~(0xff00u);
    r0 = (r0) | (r2);
    r3 = (r3 << 16u);
    r3 = (r3) & (0xff0000u);
    r0 = (r0) & ~(0xff0000u);
    r0 = (r0) | (r3);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | (r12);
    _cfg_wr32((r9 + 0x50u), r0);
    r2 = r10;
    r1 = r11;
    r0 = (r5) + (0x64u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0xc0u));
    r2 = r10;
    r1 = r11;
    s[17] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = (r5) + (0x90u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    s[21] = s[0];
    r0 = _cfg_rd32((r5 + 0xd0u));
    s[19] = 0x41800000u;
    s[20] = 0x3d800000u;
    s[22] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7654; }
    r1 = r11;
    r0 = __h18_call_002571c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r1 = (sp) + (0x90u);
    r0 = __h18_call_00256ffc(r0, r1, r2, r3);
    r1 = (sp) + (0xc0u);
    r12 = 0x0u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (sp) + (0xa8u);
    r4 = r12;
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    s[7] = static_cast<u32>(_cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[6] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    r6 = r12;
    r7 = r12;
    s[9] = _cfg_rd32((sp + 0x98u));
    s[8] = _cfg_rd32((sp + 0x9cu));
    s[10] = _cfg_rd32((sp + 0xa0u));
    r10 = _cfg_rd32((sp + 0xa4u));
    s[16] = _cfg_rd32((sp + 0x90u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[18] = _cfg_rd32((sp + 0x94u));
    _cfg_wr32((sp + 0x160u), s[7]);
    _cfg_wr32((sp + 0x154u), s[6]);
    s[19] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[20]));
    _cfg_wr32((r9 + 0x4u), r10);
    s[21] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[21]));
    s[2] = static_cast<u32>(_cfg_f32(s[2]));
    s[3] = static_cast<u32>(_cfg_f32(s[4]));
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    s[20] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[20]));
    r1 = s[2];
    r0 = s[3];
    r2 = s[1];
    r12 = (r12) | (r1);
    r3 = s[0];
    r1 = s[2];
    r4 = (r4) | (r0);
    r8 = (r6) | (r0);
    r7 = (r7) | (r1);
    r0 = (r3 << 16u);
    r1 = (r3 << 16u);
    r3 = ((r12) & 0xFFFFu);
    r6 = (r2 << 16u);
    r12 = ((r8) & 0xFFFFu);
    r3 = (r3) | (r6);
    r0 = (r0) | (r12);
    _cfg_wr32((sp + 0x100u), r3);
    _cfg_wr32((sp + 0x158u), r0);
    r3 = ((r7) & 0xFFFFu);
    r4 = ((r4) & 0xFFFFu);
    r0 = (r3) | (r1);
    r2 = (r4) | ((r2 << 16u));
    _cfg_wr32((sp + 0x150u), r0);
    r0 = r10;
    _cfg_wr32((sp + 0x180u), r2);
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f7810;
L_001f7654:;
    r0 = _cfg_rd32((r5 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7768; }
    r2 = (sp) + (0x18cu);
    r1 = r11;
    r0 = __h18_call_00256f18(r0, r1, r2, r3);
    s[1] = _cfg_rd32((sp + 0x194u));
    s[0] = _cfg_rd32((sp + 0x198u));
    r2 = 0x0u;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = (sp) + (0x18cu);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r3 = (r2) | (r2);
    r1 = (r2) | (r2);
    r0 = r2;
    r4 = r2;
    r6 = (r2 << 16u);
    r12 = (r2 << 16u);
    r3 = ((r3) & 0xFFFFu);
    r2 = ((r1) & 0xFFFFu);
    r1 = (r3) | (r6);
    r10 = _cfg_rd32((sp + 0x19cu));
    _cfg_wr32((sp + 0x100u), r1);
    _cfg_wr32((sp + 0x160u), s[1]);
    _cfg_wr32((sp + 0x154u), s[0]);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[5])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[4])));
    s[16] = s[22];
    _cfg_wr32((r9 + 0x4u), r10);
    s[18] = s[16];
    r6 = s[0];
    r3 = s[1];
    s[0] = r6;
    s[1] = r3;
    r7 = (r0) | (r6);
    r6 = (r6) | (r4);
    r1 = (r3 << 16u);
    r2 = (r2) | ((r3 << 16u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x150u), r2);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r0 = s[1];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_asr32(r0, 5u);
    r8 = s[0];
    s[0] = r0;
    r0 = ((r6) & 0xFFFFu);
    r0 = (r0) | (r1);
    r4 = _cfg_asr32(r8, 5u);
    s[1] = r4;
    r4 = ((r7) & 0xFFFFu);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x158u), r0);
    r12 = (r12) | (r4);
    r0 = r10;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x180u), r12);
    s[19] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001f7810;
L_001f7768:;
    r1 = (sp) + (0x164u);
    r0 = r9;
    r0 = __h18_call_002f8174(r0, r1, r2, r3);
    r3 = (sp) + (0x164u);
    r12 = 0x0u;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r12) | (r12);
    s[2] = 0x3d000000u;
    r7 = ((r0) & 0xFFFFu);
    r1 = (r1 << 4u);
    r3 = (r2 << 4u);
    s[0] = r1;
    s[1] = r3;
    r8 = (r12) | (r1);
    r4 = (r12 << 16u);
    r0 = ((r8) & 0xFFFFu);
    r1 = (r1) | (r12);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r2 = (r12) | (r12);
    r6 = (r12 << 16u);
    r0 = (r0) | (r4);
    r1 = ((r1) & 0xFFFFu);
    r12 = (r3 << 16u);
    _cfg_wr32((sp + 0x180u), r0);
    r0 = (r1) | (r12);
    r2 = ((r2) & 0xFFFFu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[16] = s[22];
    _cfg_wr32((sp + 0x158u), r0);
    r0 = (r2) | ((r3 << 16u));
    r6 = (r6) | (r7);
    _cfg_wr32((sp + 0x150u), r0);
    _cfg_wr32((sp + 0x100u), r6);
    r0 = _cfg_rd32((sp + 0x164u));
    s[18] = s[16];
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[20] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    _cfg_wr32((sp + 0x160u), r0);
    s[0] = _cfg_rd32((sp + 0x168u));
    _cfg_wr32((sp + 0x154u), s[0]);
L_001f7810:;
    r0 = _cfg_rd32((r9 + 0x8u));
    r4 = (sp) + (0x48u);
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[19]));
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r8 = _cfg_rd32(_a); r0 = _wb; }
    r10 = _cfg_rd32((r0 + 0xcu));
    r0 = (sp) + (0xdcu);
    _cfg_wr32((sp + 0xc8u), s[1]);
    _cfg_wr32((sp + 0xccu), s[22]);
    _cfg_wr32((sp + 0xd0u), s[0]);
    _cfg_wr32((sp + 0xd4u), s[2]);
    _cfg_wr32((sp + 0xd8u), s[22]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[20]));
    _cfg_wr32((sp + 0xe4u), s[22]);
    r0 = 0x476638u;
    s[18] = 0x3f800000u;
    _cfg_wr32((sp + 0xe8u), s[0]);
    _cfg_wr32((sp + 0xecu), s[2]);
    _cfg_wr32((sp + 0xf0u), s[22]);
    _cfg_wr32((sp + 0xf4u), s[0]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_001f78d4; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f78d4; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[18]);
    _cfg_wr32((r0 + 0x4u), s[22]);
    _cfg_wr32((r0 + 0x8u), s[22]);
    _cfg_wr32((r0 + 0xcu), s[22]);
    _cfg_wr32((r0 + 0x10u), s[22]);
    _cfg_wr32((r0 + 0x14u), s[18]);
    _cfg_wr32((r0 + 0x18u), s[22]);
    _cfg_wr32((r0 + 0x1cu), s[22]);
    _cfg_wr32((r0 + 0x20u), s[22]);
    _cfg_wr32((r0 + 0x24u), s[22]);
    _cfg_wr32((r0 + 0x28u), s[18]);
    _cfg_wr32((r0 + 0x2cu), s[22]);
    _cfg_wr32((r0 + 0x30u), s[22]);
    _cfg_wr32((r0 + 0x34u), s[22]);
    _cfg_wr32((r0 + 0x38u), s[22]);
    _cfg_wr32((r0 + 0x3cu), s[18]);
    r0 = 0x476638u;
    r0 = r0;
L_001f78d4:;
    r1 = 0x4efd9cu;
    r0 = r4;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x1a0u), s[17]);
    _cfg_wr32((sp + 0x1a4u), s[17]);
    r2 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x1a8u), s[17]);
    r1 = (sp) + (0x1a0u);
    r0 = r2;
    r0 = __h18_call_00256ed8(r0, r1, r2, r3);
    s[0] = 0x4222f983u;
    s[16] = s[22];
    s[17] = 0xbf800000u;
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    r1 = (sp) + (0x170u);
    r0 = (sp) + (0x15cu);
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[4] = _cfg_rd32((sp + 0x170u));
    s[5] = _cfg_rd32((sp + 0x15cu));
    r3 = (sp) + (0x28u);
    s[1] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[4]));
    s[0] = s[4];
    r2 = (sp) + (0x48u);
    r1 = (sp) + (0x8u);
    r0 = r2;
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    s[6] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x14u), s[16]);
    s[8] = s[3];
    s[6] = s[1];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[7] = s[2];
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[5]) * _cfg_f32(s[17])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[5]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[17])));
    _cfg_wr32((sp + 0x18u), s[1]);
    _cfg_wr32((sp + 0x1cu), s[4]);
    _cfg_wr32((sp + 0x20u), s[8]);
    _cfg_wr32((sp + 0x24u), s[16]);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[16]);
    _cfg_wr32((sp + 0x38u), s[16]);
    _cfg_wr32((sp + 0x3cu), s[16]);
    _cfg_wr32((sp + 0x40u), s[16]);
    _cfg_wr32((sp + 0x44u), s[18]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    r0 = (sp) + (0x48u);
    r6 = (sp) + (0x108u);
    r7 = (sp) + (0xc8u);
    r11 = 0x4u;
    r4 = 0x0u;
    _cfg_wr32((sp + 0x104u), r0);
L_001f79d0:;
    r1 = _cfg_rd32((sp + 0x104u));
    r2 = r7;
    r0 = r6;
    r0 = __h18_call_00257554(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r11, N, Z, C, V);
    r6 = (r6) + (0x10u);
    r7 = (r7) + (0xcu);
    if (!C) { goto L_001f79d0; }
    r0 = _cfg_rd32((sp + 0x160u));
    r1 = _cfg_rd32((sp + 0x154u));
    r3 = _cfg_rd32((sp + 0x108u));
    r0 = (r0 << 4u);
    r2 = (r1 << 4u);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x100u));
    r1 = _cfg_rd32((sp + 0x100u));
    _cfg_wr32(r8, r3);
    s[1] = r2;
    r3 = _cfg_rd32((sp + 0x180u));
    r4 = _cfg_rd32((sp + 0x150u));
    r2 = _cfg_rd32((sp + 0x180u));
    r12 = _cfg_rd32((sp + 0x150u));
    r6 = _cfg_rd32((sp + 0x10cu));
    r7 = (r4 >> 16u);
    s[9] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r8 + 0x4u), r6);
    r4 = _cfg_rd32((sp + 0x158u));
    r0 = ((r0) & 0xFFFFu);
    r11 = _cfg_rd32((sp + 0x110u));
    s[3] = r0;
    s[10] = _cfg_u32(static_cast<float>(s[1]));
    _cfg_wr32((r8 + 0x8u), r11);
    r0 = _cfg_rd32((sp + 0x118u));
    r3 = (r3 >> 16u);
    s[6] = r3;
    r2 = ((r2) & 0xFFFFu);
    r12 = ((r12) & 0xFFFFu);
    r6 = ((r4) & 0xFFFFu);
    s[5] = r2;
    s[7] = r12;
    _cfg_wr32((r8 + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x11cu));
    r1 = (r1 >> 16u);
    s[2] = r6;
    r4 = (r4 >> 16u);
    s[4] = r1;
    s[8] = r7;
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[9]));
    s[9] = r4;
    s[11] = _cfg_u32(static_cast<float>(s[6]));
    _cfg_wr32((r8 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x120u));
    s[13] = _cfg_u32(static_cast<float>(s[3]));
    s[6] = _cfg_u32(static_cast<float>(s[7]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[12] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(static_cast<float>(s[8]));
    _cfg_wr32((r8 + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x128u));
    s[4] = _cfg_u32(static_cast<float>(s[9]));
    _cfg_wr32((r8 + 0x18u), r0);
    s[1] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[10]));
    s[10] = _cfg_u32(static_cast<float>(s[5]));
    r0 = _cfg_rd32((sp + 0x12cu));
    s[5] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x130u));
    s[7] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[1]));
    s[9] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x138u));
    s[8] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x13cu));
    goto L_001f7b28;
L_001f7b28:;
    _cfg_wr32((r8 + 0x28u), r0);
    r0 = _cfg_rd32((sp + 0x140u));
    _cfg_wr32((r8 + 0x2cu), r0);
    _cfg_wr32((r10 + 0x18u), s[5]);
    _cfg_wr32((r10 + 0x1cu), s[7]);
    _cfg_wr32((r10 + 0x8u), s[6]);
    _cfg_wr32((r10 + 0xcu), s[2]);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r10 = (r10) + (0x10u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, s[8]);
    _cfg_wr32(_b + 4u, s[9]);
    }
    r0 = _cfg_rd8((r5 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r9);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r9, r0);
    r0 = _cfg_rd32((r5 + 0x58u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r9;
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_001f7b78:;
    sp = (sp) + (0x1b4u);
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
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// End of Batch 43 A.
