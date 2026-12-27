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

extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_00113318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113318"); // 0x00113318

extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_003e2270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2270"); // 0x003e2270
extern "C" u32 __h18_call_0023d368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d368"); // 0x0023d368
extern "C" u32 __h18_call_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022651c"); // 0x0022651c
extern "C" u32 __h18_call_00145774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00145774"); // 0x00145774
extern "C" u32 __h18_call_00144ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144ea0"); // 0x00144ea0
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002b780c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b780c"); // 0x002b780c
extern "C" u32 __h18_call_002a409c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a409c"); // 0x002a409c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_0012d23c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d23c"); // 0x0012d23c
extern "C" u32 __h18_call_0012d53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d53c"); // 0x0012d53c
extern "C" u32 __h18_call_002c03ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c03ec"); // 0x002c03ec
extern "C" u32 __h18_call_002aa8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002aa8b0"); // 0x002aa8b0
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002a34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a34a4"); // 0x002a34a4
extern "C" u32 __h18_call_0024f060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f060"); // 0x0024f060
extern "C" u32 __h18_call_0012d120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d120"); // 0x0012d120
extern "C" u32 __h18_call_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b756c"); // 0x002b756c
extern "C" u32 __h18_call_002857f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002857f4"); // 0x002857f4
extern "C" u32 __h18_call_00368638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368638"); // 0x00368638
extern "C" u32 __h18_call_003e2d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2d24"); // 0x003e2d24
extern "C" u32 __h18_call_003e2490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2490"); // 0x003e2490
extern "C" u32 __h18_call_0036ff14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ff14"); // 0x0036ff14


extern "C" u32 __h18_call_0014ece0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_ReloadEffectParts"); // 0x0014ece0
extern "C" u32 __h18_call_0023347c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023347c"); // 0x0023347c
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_0023b650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b650"); // 0x0023b650
extern "C" u32 __h18_call_0023b73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023b73c"); // 0x0023b73c
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_002525d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002525d4"); // 0x002525d4
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdb0"); // 0x002abdb0
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b3cb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b3cb0"); // 0x002b3cb0
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c2430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2430"); // 0x002c2430
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_00390be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00390be8"); // 0x00390be8


extern "C" u32 __h18_call_00269ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269ee0"); // 0x00269ee0
extern "C" u32 __h18_call_0026cc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cc2c"); // 0x0026cc2c
extern "C" u32 __h18_call_002939a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002939a4"); // 0x002939a4
extern "C" u32 __h18_call_00293a30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a30"); // 0x00293a30
extern "C" u32 __h18_call_00296020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296020"); // 0x00296020
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002e3684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e3684"); // 0x002e3684


extern "C" u32 __h18_call_0026ea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026ea7c"); // 0x0026ea7c
extern "C" u32 __h18_call_0026eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eb14"); // 0x0026eb14
extern "C" u32 __h18_call_0026eccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eccc"); // 0x0026eccc
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78


extern "C" u32 __h18_call_00210758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00210758"); // 0x00210758
extern "C" u32 __h18_call_002333ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002333ac"); // 0x002333ac
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_00296de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_00296de0"); // 0x00296de0
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b217c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b217c"); // 0x002b217c
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c4bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c4bf0"); // 0x002c4bf0
extern "C" u32 __h18_call_002d6560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d6560"); // 0x002d6560
extern "C" u32 __h18_call_002e2040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e2040"); // 0x002e2040
extern "C" u32 __h18_call_00309b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00309b64"); // 0x00309b64


extern "C" u32 __h18_call_001dbb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dbb54"); // 0x001dbb54
extern "C" u32 __h18_call_001eb70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001eb70c"); // 0x001eb70c
extern "C" u32 __h18_call_001eb788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb788"); // 0x001eb788
extern "C" u32 __h18_call_00259a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a54"); // 0x00259a54
extern "C" u32 __h18_call_00259a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259a70"); // 0x00259a70
extern "C" u32 __h18_call_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f25c"); // 0x0026f25c
extern "C" u32 __h18_call_0028674c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028674c"); // 0x0028674c
extern "C" u32 __h18_call_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834"); // 0x00286834
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002d669c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d669c"); // 0x002d669c
extern "C" u32 __h18_call_002e1584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e1584"); // 0x002e1584
extern "C" u32 __h18_call_002ec05c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ec05c"); // 0x002ec05c
extern "C" u32 __h18_call_002ec0a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ec0a4"); // 0x002ec0a4
extern "C" u32 __h18_call_002ec1b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ec1b8"); // 0x002ec1b8
extern "C" u32 __h18_call_002ec288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ec288"); // 0x002ec288
extern "C" u32 __h18_call_00309e90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00309e90"); // 0x00309e90


extern "C" u32 __h18_call_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3438"); // 0x002a3438
extern "C" u32 __h18_call_002a826c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a826c"); // 0x002a826c
extern "C" u32 __h18_call_002a83d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a83d0"); // 0x002a83d0
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_0035771c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035771c"); // 0x0035771c
extern "C" u32 __h18_call_00360304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360304"); // 0x00360304
extern "C" u32 __h18_call_00360314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360314"); // 0x00360314


extern "C" u32 __h18_call_00138bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138bb8"); // 0x00138bb8
extern "C" u32 __h18_call_0013c030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013c030"); // 0x0013c030
extern "C" u32 __h18_call_00246c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246c68"); // 0x00246c68
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
extern "C" u32 __h18_call_00259544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00259544"); // 0x00259544
extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_0027db24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db24"); // 0x0027db24
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_002abb50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abb50"); // 0x002abb50
extern "C" u32 __h18_call_002abb68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002abb68"); // 0x002abb68
extern "C" u32 __h18_call_002abbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abbb8"); // 0x002abbb8
extern "C" u32 __h18_call_002abc9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abc9c"); // 0x002abc9c
extern "C" u32 __h18_call_002abde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abde8"); // 0x002abde8
extern "C" u32 __h18_call_002abdf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdf4"); // 0x002abdf4
extern "C" u32 __h18_call_002abe74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abe74"); // 0x002abe74
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8"); // 0x002b77b8
extern "C" u32 __h18_call_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c028c"); // 0x002c028c
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5094"); // 0x002c5094
extern "C" u32 __h18_call_002c50d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c50d0"); // 0x002c50d0
extern "C" u32 __h18_call_002c52f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c52f0"); // 0x002c52f0


extern "C" u32 __h18_call_001f6ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f6ac4"); // 0x001f6ac4
extern "C" u32 __h18_call_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240e04"); // 0x00240e04
extern "C" u32 __h18_call_0025741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025741c"); // 0x0025741c
extern "C" u32 __h18_call_00262430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262430"); // 0x00262430
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1784"); // 0x002c1784
extern "C" u32 __h18_call_002c17ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c17ac"); // 0x002c17ac
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_003434d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003434d0"); // 0x003434d0
extern "C" u32 __h18_call_00343a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343a48"); // 0x00343a48
extern "C" u32 __h18_call_003473fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003473fc"); // 0x003473fc
extern "C" u32 __h18_call_003474b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003474b0"); // 0x003474b0
extern "C" u32 __h18_call_0038389c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0038389c"); // 0x0038389c


extern "C" u32 __h18_call_00227ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00227ca8"); // 0x00227ca8
extern "C" u32 __h18_call_00229ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00229ca4"); // 0x00229ca4
extern "C" u32 __h18_call_0022a76c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a76c"); // 0x0022a76c
extern "C" u32 __h18_call_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ad74"); // 0x0022ad74
extern "C" u32 __h18_call_0022d944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022d944"); // 0x0022d944
extern "C" u32 __h18_call_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230e54"); // 0x00230e54
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023af8c"); // 0x0023af8c
extern "C" u32 __h18_call_0023e4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e4e4"); // 0x0023e4e4
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024c828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024c828"); // 0x0024c828
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_00310590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00310590"); // 0x00310590
extern "C" u32 __h18_call_0039fe3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fe3c"); // 0x0039fe3c
extern "C" u32 __h18_call_003aa014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003aa014"); // 0x003aa014


extern "C" u32 __h18_call_00147288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147288"); // 0x00147288
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00153be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00153be8"); // 0x00153be8
extern "C" u32 __h18_call_0015630c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015630c"); // 0x0015630c
extern "C" u32 __h18_call_0015632c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015632c"); // 0x0015632c
extern "C" u32 __h18_call_0015712c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015712c"); // 0x0015712c
extern "C" u32 __h18_call_00157460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00157460"); // 0x00157460
extern "C" u32 __h18_call_00158db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158db8"); // 0x00158db8
extern "C" u32 __h18_call_0015a2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a2ec"); // 0x0015a2ec
extern "C" u32 __h18_call_0015a3a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3a4"); // 0x0015a3a4
extern "C" u32 __h18_call_001e2704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e2704"); // 0x001e2704
extern "C" u32 __h18_call_00211708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211708"); // 0x00211708
extern "C" u32 __h18_call_0025bd6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd6c"); // 0x0025bd6c
extern "C" u32 __h18_call_0025ccb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025ccb8"); // 0x0025ccb8
extern "C" u32 __h18_call_00262448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262448"); // 0x00262448
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_00287b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b64"); // 0x00287b64
extern "C" u32 __h18_call_00287c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287c44"); // 0x00287c44
extern "C" u32 __h18_call_00287ce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287ce0"); // 0x00287ce0
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a368"); // 0x0029a368
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd46c"); // 0x002bd46c
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4"); // 0x002c55e4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002dad3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dad3c"); // 0x002dad3c
extern "C" u32 __h18_call_002df7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002df7b0"); // 0x002df7b0
extern "C" u32 __h18_call_002eb724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eb724"); // 0x002eb724
extern "C" u32 __h18_call_002f465c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f465c"); // 0x002f465c
extern "C" u32 __h18_call_003c1cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c1cdc"); // 0x003c1cdc
extern "C" u32 __h18_call_003c2078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2078"); // 0x003c2078



extern "C" u32 __h18_call_00119cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00119cc8"); // 0x00119cc8
extern "C" u32 __h18_call_0011a0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a0d8"); // 0x0011a0d8
extern "C" u32 __h18_call_0011f7d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011f7d8"); // 0x0011f7d8
extern "C" u32 __h18_call_001204a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001204a4"); // 0x001204a4
extern "C" u32 __h18_call_00121ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121ad8"); // 0x00121ad8
extern "C" u32 __h18_call_00126694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126694"); // 0x00126694
extern "C" u32 __h18_call_0012f588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f588"); // 0x0012f588
extern "C" u32 __h18_call_0012f708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f708"); // 0x0012f708
extern "C" u32 __h18_call_0012f768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f768"); // 0x0012f768
extern "C" u32 __h18_call_0013fdec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013fdec"); // 0x0013fdec
extern "C" u32 __h18_call_00144c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00144c80"); // 0x00144c80
extern "C" u32 __h18_call_0014cd44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0014cd44"); // 0x0014cd44
extern "C" u32 __h18_call_0014dbf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dbf0"); // 0x0014dbf0
extern "C" u32 __h18_call_001533a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001533a0"); // 0x001533a0
extern "C" u32 __h18_call_00153408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153408"); // 0x00153408
extern "C" u32 __h18_call_00153698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153698"); // 0x00153698
extern "C" u32 __h18_call_001536f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001536f0"); // 0x001536f0
extern "C" u32 __h18_call_00153750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153750"); // 0x00153750
extern "C" u32 __h18_call_00153830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153830"); // 0x00153830
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a7898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a7898"); // 0x001a7898
extern "C" u32 __h18_call_001ad328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad328"); // 0x001ad328
extern "C" u32 __h18_call_0022af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022af78"); // 0x0022af78
extern "C" u32 __h18_call_0022d5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022d5c8"); // 0x0022d5c8
extern "C" u32 __h18_call_0022e008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e008"); // 0x0022e008
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002333ac"); // 0x002333ac
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002334d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002334d8"); // 0x002334d8
extern "C" u32 __h18_call_00233598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00233598"); // 0x00233598
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002338ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338ac"); // 0x002338ac
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_0024c48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c48c"); // 0x0024c48c
extern "C" u32 __h18_call_0024ddd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ddd8"); // 0x0024ddd8
extern "C" u32 __h18_call_00250f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00250f58"); // 0x00250f58
extern "C" u32 __h18_call_00256ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00256ed8"); // 0x00256ed8
extern "C" u32 __h18_call_0026c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026c7e8"); // 0x0026c7e8
extern "C" u32 __h18_call_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetFlag1E63"); // 0x0026c8a8
extern "C" u32 __h18_call_0026e97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e97c"); // 0x0026e97c
extern "C" u32 __h18_call_0027f3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0027f3d4"); // 0x0027f3d4
extern "C" u32 __h18_call_00282f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282f24"); // 0x00282f24
extern "C" u32 __h18_call_00282f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282f3c"); // 0x00282f3c
extern "C" u32 __h18_call_002830e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002830e0"); // 0x002830e0
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834"); // 0x00286834
extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_00288774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288774"); // 0x00288774
extern "C" u32 __h18_call_0028889c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028889c"); // 0x0028889c
extern "C" u32 __h18_call_002888dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002888dc"); // 0x002888dc
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028df70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028df70"); // 0x0028df70
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00293d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetActiveMode"); // 0x00293d50
extern "C" u32 __h18_call_00293e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_GetStatusMode"); // 0x00293e30
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e248"); // 0x0029e248
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029ee60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee60"); // 0x0029ee60
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a3788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3788"); // 0x002a3788
extern "C" u32 __h18_call_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4"); // 0x002a37a4
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a89cc"); // 0x002a89cc
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8a58"); // 0x002a8a58
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002b8794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8794"); // 0x002b8794
extern "C" u32 __h18_call_002b89a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b89a0"); // 0x002b89a0
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd3fc"); // 0x002bd3fc
extern "C" u32 __h18_call_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd688"); // 0x002bd688
extern "C" u32 __h18_call_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdbcc"); // 0x002bdbcc
extern "C" u32 __h18_call_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdc08"); // 0x002bdc08
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4"); // 0x002c55e4
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_0033e394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033e394"); // 0x0033e394
extern "C" u32 __h18_call_003ad900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003ad900"); // 0x003ad900
extern "C" u32 __h18_call_003c2d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2d9c"); // 0x003c2d9c
extern "C" u32 __h18_call_003c2e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c2e94"); // 0x003c2e94
extern "C" u32 __h18_call_003e108c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e108c"); // 0x003e108c


// Batch 42 B: Capstone-validated ARM encodings preserved as exact raw words; semantics are not reconstructed.

// DECOMP_FUNC(0x002247c8, 504)
//
// Recovered contract (ARM 0x002247C8..0x002249B7 plus the two literal words at
// 0x002249B8/0x002249BC: the render-register global 0x0044EA00 and +0.0f):
//   * `object = ui_func_002c0ac8(handle)` resolves the incoming handle through
//     the UI object table.  The byte at `object + 0x10` gates the whole body:
//     zero returns 0 immediately with no further calls and no writes.  The
//     original does not null-check the lookup result (a miss faults on the
//     `ldrb`), so neither does this reconstruction.
//   * Three render command stacks are pushed and then popped in reverse order.
//     Each stack lives at `*0x0044EA00 + offset` and has the layout
//     `{u32 count; u32 pad; u32 slots[...]; u8 dirty at +0x18;
//     u32 flush_cb at +0x1C}`:
//       1. `+0x126C` receives `engine_func_00286834(6, 0.0f)`; the incoming VFP
//          s0 is forced to +0.0f by the `vldr s0, =0.0f` at 0x002247E4.
//       2. `+0x124C` receives `ui_func_002c5f7c(1, 0)` (= 0x1F10).
//       3. `+0x12AC` receives `battle_func_002c5fa4(6, 1, 0)` (= 0x16160000).
//     A push captures `slots[count]`, increments `count`, writes the new value
//     to `slots[count + 1]`, and calls `flush_cb(value)` when the dirty byte is
//     set or the captured slot already equals the new value; the dirty byte is
//     cleared afterwards.  The flat index is unchecked, exactly like the ARM.
//   * `engine_func_00281adc(*(u32*)(object + 0x0C))` runs between the pushes and
//     the pops; `object + 0x0C` is therefore read after the third push.
//   * The pops visit `+0x12AC`, `+0x124C`, `+0x126C`.  A pop captures
//     `slots[count]`, decrements `count`, reads `slots[count - 1]` and applies
//     the same callback rule with the new top.
//   * 0x0044EA00 is re-read before every push and every pop, so a helper or a
//     flush callback that switches the render base is observed.
//   * Every path returns 0.  The callback results are dead in the original
//     (r0 is overwritten by `mov r0, #0`), so they are discarded here.
// Only `r0` (the handle) and `s0` (forced to 0.0f) are live on entry; r1-r3 are
// dead.  There are no stack arguments and the epilogue is
// `pop {r4, r5, r6, r7, r8, pc}`.
namespace func_002247c8 {

// 0x0044EA00 holds the render-register base pointer.
constexpr u32 kRenderGlobalSlot = 0x0044EA00;

// Render command stacks touched by this routine.
constexpr u32 kFirstStackOffset = 0x126C;   // engine_func_00286834 value
constexpr u32 kSecondStackOffset = 0x124C;  // ui_func_002c5f7c value
constexpr u32 kThirdStackOffset = 0x12AC;   // battle_func_002c5fa4 value

// `mov r0, #6` before 0x00286834 and before 0x002C5FA4.
constexpr u32 kEngineCommand = 6;

// `mov r0, #1` / `mov r1, #0` before 0x002C5F7C.
constexpr u32 kViewportCommand = 1;
constexpr u32 kViewportEnabled = 0;

// `mov r1, #1` / `mov r2, #0` before 0x002C5FA4.
constexpr u32 kBattleFlag = 1;
constexpr u32 kBattleMode = 0;

// The literal at 0x002249BC is loaded into s0 before 0x00286834 runs.
constexpr f32 kZeroScale = 0.0f;

// `ldrb r0, [object, #0x10]` gate.
constexpr u32 kEnabledOffset = 0x10;
// `ldr r0, [object, #0x0C]` forwarded to 0x00281ADC.
constexpr u32 kStatePointerOffset = 0x0C;

// Layout used by the original for a looked-up object; only the fields touched
// by this routine are named.
struct UiObject {
    u8 pad_000[0x0C];
    void* state_0c;  // +0x0C, forwarded to engine_func_00281adc
    u8 enabled_10;   // +0x10, gate
};
static_assert(offsetof(UiObject, state_0c) == kStatePointerOffset);
static_assert(offsetof(UiObject, enabled_10) == kEnabledOffset);

// Render command stack node.  The four visible slots live at +0x08..+0x17, but
// the original addresses them as a flat, unbounded word array
// (`node + 8 + count*4`) with no bounds check; `slot_view()` below keeps that
// unbounded view so the out-of-range ordering of the ARM code is preserved
// (at count 3 the push's slot store overlaps the dirty byte).
struct RenderStackNode {
    u32 count;       // +0x00
    u32 pad_004;     // +0x04
    u32 slots[4];    // +0x08..+0x17 (visible part only)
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

inline RenderStackNode* render_stack(void* base, u32 offset) {
    return reinterpret_cast<RenderStackNode*>(static_cast<u8*>(base) + offset);
}

inline void* render_base() {
    return *reinterpret_cast<void* const*>(kRenderGlobalSlot);
}

// Flat slot view: an unbounded word pointer starting at node + 0x08.
inline u32* slot_view(RenderStackNode* node) {
    return reinterpret_cast<u32*>(reinterpret_cast<u8*>(node) + 0x08);
}

// Push: capture the current top, grow the stack, publish the new value, then
// flush when the node is dirty or the captured slot already holds it.  The
// slot store precedes the dirty read in the ARM code, so a count that makes
// the slot overlap +0x18 is observed in that order.
inline void render_push(RenderStackNode* node, u32 value) {
    u32* const slots = slot_view(node);
    const u32 count = node->count;
    const u32 previous = slots[count];
    node->count = count + 1;
    slots[count + 1] = value;
    // The ARM code publishes the slot before re-reading +0x18.  At a count that
    // makes the slot overlap the dirty byte (count 3) the low byte of the new
    // value is what the flush test sees; the barrier keeps that order, which
    // the out-of-range index would otherwise let the optimizer discard as UB.
    asm volatile("" ::: "memory");
    if (node->dirty != 0 || previous != value) {
        reinterpret_cast<FlushCallback>(node->flush_cb)(value);
        node->dirty = 0;
    }
}

// Pop: capture the current top, shrink the stack, then apply the same flush
// rule to the new top.  The decremented index is used unchecked.
inline void render_pop(RenderStackNode* node) {
    u32* const slots = slot_view(node);
    const u32 count = node->count;
    const u32 previous = slots[count];
    node->count = count - 1;
    const u32 new_top = slots[count - 1];
    if (node->dirty != 0 || previous != new_top) {
        reinterpret_cast<FlushCallback>(node->flush_cb)(new_top);
        node->dirty = 0;
    }
}

}  // namespace func_002247c8

// 0x002C0AC8: resolves a handle through the UI object table.  Returns the
// object or null; the original performs no null check on the result.
extern "C" void* ui_func_002c0ac8(u32 handle);

// 0x00286834: packs a command word from the core argument and the incoming VFP
// s0: `((kind != 1) | kind << 4) | ((u32)(0.5f + s0 * 255.0f) & 0xFF) << 8`.
// This routine forces s0 to +0.0f, so kind 6 yields 0x61.
extern "C" u32 engine_func_00286834(u32 kind, f32 scale);

// 0x002C5F7C: packs a render command word from (kind, enabled).
extern "C" u32 ui_func_002c5f7c(u32 kind, u32 enabled);

// 0x002C5FA4: packs a battle command word from three core arguments.
extern "C" u32 battle_func_002c5fa4(u32 kind, u32 flag, u32 mode);

// 0x00281ADC: consumes the object's state pointer; no live result here.
extern "C" void engine_func_00281adc(void* state);

extern "C" u32 ui_func_002247c8(u32 handle) {
    using namespace func_002247c8;

    UiObject* const object = static_cast<UiObject*>(ui_func_002c0ac8(handle));
    if (object->enabled_10 == 0) {
        return 0;
    }

    // The base is captured before each helper call; the original re-reads
    // 0x0044EA00 for every push and every pop.
    void* const first_base = render_base();
    const u32 first_value = engine_func_00286834(kEngineCommand, kZeroScale);
    render_push(render_stack(first_base, kFirstStackOffset), first_value);

    void* const second_base = render_base();
    const u32 second_value =
        ui_func_002c5f7c(kViewportCommand, kViewportEnabled);
    render_push(render_stack(second_base, kSecondStackOffset), second_value);

    void* const third_base = render_base();
    const u32 third_value =
        battle_func_002c5fa4(kEngineCommand, kBattleFlag, kBattleMode);
    render_push(render_stack(third_base, kThirdStackOffset), third_value);

    engine_func_00281adc(object->state_0c);

    render_pop(render_stack(render_base(), kThirdStackOffset));
    render_pop(render_stack(render_base(), kSecondStackOffset));
    render_pop(render_stack(render_base(), kFirstStackOffset));

    return 0;
}

// DECOMP_FUNC(0x0022f9c8, 504)
//
// Recovered contract (ARM 0x0022f9c8..0x0022fbb8 plus the literal word
// 0x00015D24 at 0x0022fbbc):
//   * `object` is the only live incoming pointer (r0); r1-r3 are dead.  The
//     frame is `push {r4, r5, r6, lr}` plus a 0x90-byte scratch buffer, so the
//     epilogue restores SP and pops r4/r5/r6/pc.
//   * The selection index at `object + 0x860` is read twice: once before
//     0x002337A0 and once again afterwards (the first helper can change it).
//     The first value selects both the 0x74-byte entry handed to the helpers
//     and the 0x1002-byte page holding the id; the second value selects only
//     the entry handed to 0x003C2F7C.
//   * `count = shop_func_002337a0(object + 0x880 + index*0x74)` indexes a
//     halfword table: `id = *(u16*)(object + 0xC94 + index*0x1002 + count*4)`.
//     This load happens before 0x003C2F7C runs, and neither index nor count is
//     bounds-checked.
//   * `visible = shop_func_003c2f7c(object + 0x880 + second_index*0x74)` is a
//     zero/non-zero predicate.  When it is zero the code lazily loads
//     `object + 0x15D54` (only on that path) and compares it to `id`.
//       - equal: if `object->active_1e` is zero, item types 4/5/6 are pushed
//         into UI slots 0/1/2 via 0x002998D8 (the type is re-read before each
//         test), then `active_1e = 1`.  Otherwise 0x0029A25C is asked (its
//         result is what the ARM tests) and only on a non-zero result does
//         0x00299974(1) run and `pending_1f = 1`.
//       - not equal (or not visible): 0x00299974(0), clear `active_1e` and
//         `pending_1f`, publish the id at `object + 0x15D54`.
//   * The whole block above is skipped only when `object + 0x15D24` is zero;
//     that path returns the loaded zero.  Otherwise `object + 0x15D28` is
//     compared with `id`; equality returns the stored word (== id) untouched.
//   * Different stored value: publish `id`, then copy 0x8C bytes from
//     0x002B66EC() into the scratch buffer and patch the halfword selected by
//     the item type read from 0x002AE64C:
//       type 2 -> +0x00, 3 -> +0x02, 4 -> +0x06, 5 -> +0x08, 6 -> +0x0A,
//       7 -> +0x0C, 8 -> +0x04.  Types outside 2..8 and id 0 patch nothing.
//     Finally 0x0029960C and 0x0029A368 consume the buffer; the latter's
//     result is the function's return value on this path.
//   * 0x002B66EC reads a global and takes no arguments; the original leaves a
//     stale r0 in the register, which the callee never reads.  0x0029A25C
//     likewise ignores its incoming r0, but the original does leave the
//     `active_1e` byte there and that value is passed here for fidelity.
namespace func_0022f9c8 {

// `ldr r0, [object, #0x860]` (read at 0x0022F9D4 and again at 0x0022FA00).
constexpr u32 kIndexOffset = 0x860;

// Entry array addressed by both lookups: base + index * 0x74.
constexpr u32 kEntryBase = 0x880;
constexpr u32 kEntryStride = 0x74;

// Per-selection page holding the halfword id table.
constexpr u32 kSlotBase = 0xC94;
constexpr u32 kSlotStride = 0x1002;
constexpr u32 kIdStride = 4;

// `str r4, [r6]` / `ldr r0, [r6]` with r6 = object + 0x15D54.
constexpr u32 kVisibleIdOffset = 0x15D54;
// The literal 0x00015D24 loaded at 0x0022FA80; zero short-circuits everything.
constexpr u32 kEnabledOffset = 0x15D24;
// `str r4, [r5]` with r5 = object + 0x15D28.
constexpr u32 kAppliedIdOffset = 0x15D28;

// `ldrb r0, [r5, #0x1e]` / `strb`.
constexpr u32 kActiveOffset = 0x1E;
// `strb r6, [r5, #0x1f]`.
constexpr u32 kPendingOffset = 0x1F;

// `mov r2, #0x8c` before 0x002BCF58.
constexpr u32 kScratchSize = 0x8C;

// Only the bytes touched by this routine are named.
struct ShopObject {
    u8 pad_000[0x1E];
    u8 active_1e;    // +0x1E
    u8 pending_1f;   // +0x1F
    u8 pad_020[0x840];
    u32 index_860;   // +0x860
};
static_assert(offsetof(ShopObject, active_1e) == kActiveOffset);
static_assert(offsetof(ShopObject, pending_1f) == kPendingOffset);
static_assert(offsetof(ShopObject, index_860) == kIndexOffset);

// The 0x90-byte frame is addressed as a byte blob: 0x002BCF58 fills 0x8C
// bytes and the type switch stores halfwords at seven fixed offsets.
inline u8* object_bytes(ShopObject* object) {
    return reinterpret_cast<u8*>(object);
}

inline u32 load_u32(const u8* address) {
    return *reinterpret_cast<const u32*>(address);
}

inline void store_u32(u8* address, u32 value) {
    *reinterpret_cast<u32*>(address) = value;
}

inline u32 load_u16(const u8* address) {
    return *reinterpret_cast<const u16*>(address);
}

inline void store_u16(u8* address, u32 value) {
    *reinterpret_cast<u16*>(address) = static_cast<u16>(value);
}

// `add r0, r4, r0, lsl #2` / `ldrh`: halfword table indexed by the count.
inline u8* slot_address(u8* base, u32 index, u32 count) {
    return base + kSlotBase + index * kSlotStride + count * kIdStride;
}

inline u8* entry_address(u8* base, u32 index) {
    return base + kEntryBase + index * kEntryStride;
}

}  // namespace func_0022f9c8

// 0x002337A0: element count of the per-selection entry; no range check.
extern "C" u32 shop_func_002337a0(const void* entry);

// 0x003C2F7C: zero/non-zero visibility predicate for the per-selection entry.
extern "C" u32 shop_func_003c2f7c(const void* entry);

// 0x002AE64C: item type derived from the resolved record (byte at +0x08).
extern "C" u32 shop_func_002ae64c(u32 id);

// 0x002998D8: assigns the id to UI slot r0 (0, 1 or 2).
extern "C" void ui_func_002998d8(u32 slot, u32 id);

// 0x00299974: toggles the UI pose/mode selected by r0 (0 or 1).
extern "C" void ui_func_00299974(u32 mode);

// 0x0029A25C: state query; the original leaves the active byte in r0, which
// this callee ignores.
extern "C" u32 ui_func_0029a25c(u32 active_state);

// 0x002B66EC: returns a global render/state block pointer; no arguments.
extern "C" u32 script_vm_func_002b66ec();

// 0x002BCF58: copies `size` bytes from src to dst and returns dst.
extern "C" u32 ui_func_002bcf58(void* dst, const void* src, u32 size);

// 0x0029960C is defined in this translation unit as a naked body with an empty
// parameter list, so the readable prototype is delivered through a typed
// function pointer (the original passes the buffer in r0).
extern "C" void engine_func_0029960c();

using BufferConsumer = void (*)(void* buffer);

inline void consume_buffer(void* buffer) {
    reinterpret_cast<BufferConsumer>(engine_func_0029960c)(buffer);
}

// 0x0029A368: consumes the prepared buffer and returns its result.
extern "C" u32 engine_func_0029a368(void* buffer);

extern "C" u32 shop_func_0022f9c8(func_0022f9c8::ShopObject* object) {
    using namespace func_0022f9c8;

    u8* const base = object_bytes(object);

    // First index read: selects the entry for 0x002337A0 and the id page.
    const u32 index = load_u32(base + kIndexOffset);
    const u32 count = shop_func_002337a0(entry_address(base, index));
    const u32 id = load_u16(slot_address(base, index, count));

    // Second index read: only the entry handed to 0x003C2F7C.
    const u32 second_index = load_u32(base + kIndexOffset);
    const u32 visible = shop_func_003c2f7c(entry_address(base, second_index));

    // `&&` keeps the object + 0x15D54 read on the visibility-zero path only.
    if (visible == 0 && load_u32(base + kVisibleIdOffset) == id) {
        if (object->active_1e == 0) {
            if (id != 0) {
                if (shop_func_002ae64c(id) == 4) {
                    ui_func_002998d8(0, id);
                }
                if (shop_func_002ae64c(id) == 5) {
                    ui_func_002998d8(1, id);
                }
                if (shop_func_002ae64c(id) == 6) {
                    ui_func_002998d8(2, id);
                }
            }
            object->active_1e = 1;
        } else if (ui_func_0029a25c(object->active_1e) != 0) {
            ui_func_00299974(1);
            object->pending_1f = 1;
        }
    } else {
        ui_func_00299974(0);
        object->active_1e = 0;
        object->pending_1f = 0;
        store_u32(base + kVisibleIdOffset, id);
    }

    // `ldr r0, [r0, r5]` with r0 = 0x00015D24: zero returns the loaded word.
    const u32 enabled = load_u32(base + kEnabledOffset);
    if (enabled == 0) {
        return enabled;
    }

    const u32 previous = load_u32(base + kAppliedIdOffset);
    if (previous == id) {
        return previous;
    }
    store_u32(base + kAppliedIdOffset, id);

    alignas(4) u8 buffer[kScratchSize];
    ui_func_002bcf58(buffer,
                     reinterpret_cast<const void*>(script_vm_func_002b66ec()),
                     kScratchSize);

    if (id != 0) {
        // `sub r0, r0, #2; cmp r0, #7; ldrlo pc, [pc, r0, lsl #2]`.
        const u32 type = shop_func_002ae64c(id);
        if (type - 2 < 7) {
            switch (type) {
                case 2: store_u16(buffer + 0x00, id); break;
                case 3: store_u16(buffer + 0x02, id); break;
                case 4: store_u16(buffer + 0x06, id); break;
                case 5: store_u16(buffer + 0x08, id); break;
                case 6: store_u16(buffer + 0x0A, id); break;
                case 7: store_u16(buffer + 0x0C, id); break;
                case 8: store_u16(buffer + 0x04, id); break;
            }
        }
    }

    consume_buffer(buffer);
    return engine_func_0029a368(buffer);
}

// DECOMP_FUNC(0x0026d1b8, 504)
//
// Recovered contract (ARM 0x0026D1B8..0x0026D3A7 plus the literal word
// 0x0043DCF0 at 0x0026D3AC):
//   * Gate: `camp_func_0029e2cc()` reads globals only.  A non-zero result is
//     returned immediately; the object slot is not read and no other call is
//     made on that path.
//   * `object = *(u8**)0x0043DCF0` is loaded exactly once, before the four
//     probe calls, and every later byte/halfword access goes through that saved
//     pointer (the probes may replace the global; the original still uses r5).
//   * Four probes run in order, all with no live incoming argument:
//     `Status_GetSelectedActorPtr()` (result discarded), `camp_func_002b8ccc()`
//     (event id byte), `camp_func_002830e0()` (signed comparison value) and
//     `camp_func_00282f3c()` (second signed comparison value).
//   * Six event-id groups update a sticky `flagged` boolean.  Group 1 sets it
//     when `value6 == 0 || object[0x42] == 0`; group 2 when
//     `value6 == 0 || object[0x42] != 0`; group 3 when
//     `value6 != 0 || value8 < 0 || object[0x42] == 0`; group 4 when
//     `value6 != 0 || value8 < 0 || object[0x42] != 0`; group 5 when
//     `value6 != 0 || value8 >= 0 || object[0x42] == 0`.  The `object[0x42]`
//     byte is only read when the preceding register tests do not decide the
//     condition, exactly as in the ARM short-circuit chain.
//   * Group 6 (`0x25/0x03/0xba/0xc2/0xe3`) calls `script_vm_func_0026c480()`
//     when `value6 != 0 || value8 >= 0 || object[0x42] != 0 || flagged`; every
//     other id calls it only when `flagged` is set.
//   * If `(s16)object[0x3a] == value8` and `(s8)object[0x44] == value6`, the
//     routine returns the sign-extended byte at `object[0x44]`.
//   * Otherwise `state = object[0x66c]`.  States 2, 3, 4, 0xc, 0xd, 0xe, 0xf and
//     0x10 tail-call `func_001b0454()` and forward its r0 result; every other
//     state returns `state`.
//   * All six helpers are argument-free in the pinned implementation (each
//     starts by overwriting r0-r3); the tail target likewise reloads r0 before
//     use, so forwarding the state byte in r0 is observationally invisible.
//     There are no indirect calls and no stack arguments.  Epilogue is
//     `pop {r4, r5, r6, r7, r8, pc}` (or `pop {r4, r5, r6, r7, r8, lr}` then a
//     tail branch), so SP returns to its entry value.
extern "C" s32 camp_func_0029e2cc();
extern "C" const u16* Status_GetSelectedActorPtr();
extern "C" u8 camp_func_002b8ccc();
extern "C" s32 camp_func_002830e0();
extern "C" s32 camp_func_00282f3c();
// 0x0026C480 is defined later in this translation unit as a naked body, so an
// asm-labelled alias is used instead of redeclaring the symbol here.
extern "C" void script_vm_0026c480_call() __asm__("script_vm_func_0026c480");
// 0x001B0454 has no recovered source signature; only its r0 result is visible
// through the tail branch, so an alias exposes that ABI result.
extern "C" u32 func_001b0454_result() __asm__("func_001b0454");

namespace script_vm_0026d1b8_detail {

constexpr u32 kObjectSlot = 0x0043DCF0;
constexpr u32 kFlagByteOffset = 0x42;
constexpr u32 kCompareHalfwordOffset = 0x3A;
constexpr u32 kCompareByteOffset = 0x44;
constexpr u32 kStateByteOffset = 0x66C;

inline bool in_group_1(u32 id) {
    return id == 0x1C || id == 0x1E || id == 0xB8 || id == 0xBF || id == 0xCC;
}

inline bool in_group_2(u32 id) {
    return id == 0x1B || id == 0x1D || id == 0xB7 || id == 0xBE || id == 0xE3;
}

inline bool in_group_3(u32 id) {
    return id == 0x22 || id == 0x24 || id == 0xB6 || id == 0xC1 || id == 0xCC;
}

inline bool in_group_4(u32 id) {
    return id == 0x21 || id == 0x23 || id == 0xB5 || id == 0xC0 || id == 0xE3;
}

inline bool in_group_5(u32 id) {
    return id == 0x26 || id == 0x04 || id == 0xBB || id == 0xC3 || id == 0xCC;
}

inline bool in_group_6(u32 id) {
    return id == 0x25 || id == 0x03 || id == 0xBA || id == 0xC2 || id == 0xE3;
}

inline bool in_tail_state(u32 state) {
    return state == 2 || state == 3 || state == 4 || state == 0x0C ||
           state == 0x0D || state == 0x0E || state == 0x0F || state == 0x10;
}

inline const u8* global_object() {
    return *reinterpret_cast<const u8* const*>(kObjectSlot);
}

inline u8 flag_byte(const u8* object) {
    return *reinterpret_cast<const u8*>(object + kFlagByteOffset);
}

} // namespace script_vm_0026d1b8_detail

extern "C" u32 script_vm_func_0026d1b8() {
    using namespace script_vm_0026d1b8_detail;

    const s32 gate = camp_func_0029e2cc();
    if (gate != 0) {
        return static_cast<u32>(gate);
    }

    const u8* const object = global_object();

    (void)Status_GetSelectedActorPtr();
    const u32 event = camp_func_002b8ccc();
    const s32 value6 = camp_func_002830e0();
    const s32 value8 = camp_func_00282f3c();

    bool flagged = false;

    if (in_group_1(event)) {
        if (value6 == 0 || flag_byte(object) == 0) {
            flagged = true;
        }
    }
    if (in_group_2(event)) {
        if (value6 == 0 || flag_byte(object) != 0) {
            flagged = true;
        }
    }
    if (in_group_3(event)) {
        if (value6 != 0 || value8 < 0 || flag_byte(object) == 0) {
            flagged = true;
        }
    }
    if (in_group_4(event)) {
        if (value6 != 0 || value8 < 0 || flag_byte(object) != 0) {
            flagged = true;
        }
    }
    if (in_group_5(event)) {
        if (value6 != 0 || value8 >= 0 || flag_byte(object) == 0) {
            flagged = true;
        }
    }
    if (in_group_6(event)) {
        if (value6 != 0 || value8 >= 0 || flag_byte(object) != 0 || flagged) {
            flagged = true;
        }
    }
    if (flagged) {
        script_vm_0026c480_call();
    }

    if (*reinterpret_cast<const s16*>(object + kCompareHalfwordOffset) == value8) {
        const s8 compare_byte =
            *reinterpret_cast<const s8*>(object + kCompareByteOffset);
        if (compare_byte == value6) {
            return static_cast<u32>(static_cast<s32>(compare_byte));
        }
    }

    const u32 state = *reinterpret_cast<const u8*>(object + kStateByteOffset);
    if (in_tail_state(state)) {
        return func_001b0454_result();
    }
    return state;
}

// DECOMP_FUNC(0x002c7090, 504)
//
// Recovered contract (ARM 0x002C7090..0x002C7277; the final 16 bytes at
// 0x002C7278..0x002C7287 are the literal pool: 0x004EA81C, 200.0f, 120.0f and
// 255.0f):
//   * `owner` (r0) supplies `state = owner->state_24`; the refreshed display
//     record is `state + 0xC0`.  `count = state->count_b8` (signed word) is
//     always read.  When `count != 0`, `frame = owner->frame_1c` is read too
//     (a zero count leaves `frame` at zero and never touches owner +0x1C), and
//     a signed `frame > count` test then clears display byte +0x0F and leaves
//     immediately with r0 = 0, before any helper runs.
//   * `0x00269768(state + 0x8C, frame, count)` samples one curve and returns
//     the float in s0; that value drives the rectangle geometry below.  r0 of
//     the first callee is otherwise dead.
//   * `state->flag_bc != 0` selects the two geometry variants:
//       - set: display +4/+8 become 200.0f/120.0f and +0x14/+0x18/+0x1C/+0x20
//         become 200-sample, 120-sample, 200+sample, 120+sample;
//       - clear: the four owner words at owner+0x00..0x0C are copied to the
//         shared colour block 0x004EA81C+0x100 (as raw words), then
//         `0x001E1BB0(0x004EA81C+0x100, owner->scale_14 * sample)` runs and
//         its float return becomes a radius.  display +4/+8 take the two
//         colour components read back from the block and the four bounds are
//         component0 - radius, component1 - radius, component0 + radius,
//         component1 + radius.
//   * The merge point runs `0x002698F4(state, state+0x24, frame, count)`, whose
//     packed-colour return seeds the blend.  `0x00257614(owner->color_10)`
//     converts that colour into four normalized floats at 0x004EA81C+0x100;
//     those are copied to 0x004EA81C+0x110, the sampled colour is converted
//     into the current block by a second `0x00257614`, and the two vectors are
//     multiplied in place.
//   * Each product is scaled by 255.0f and truncated to u32; the low bytes are
//     written in reverse order to display +0x0C..+0x0F so display[0x0C] is
//     component3 and display[0x0F] is component0.  The word at display +0x10
//     is then set to `state->value_28`, which is also the function's r0 result.
//   * All calls are direct; 0x001E1BB0 receives its float in s0.  There are no
//     stack arguments, no loops, no indirect calls, and `sl` is pushed but
//     never used.  Callee-saved r4-r8/sb/sl are preserved by the prologue
//     `push {r4, r5, r6, r7, r8, sb, sl, lr}` / `pop {..., pc}`.

extern "C" f32 func_00269768(void* curve, s32 frame, s32 count);
extern "C" u32 func_002698f4(void* source, void* palette, s32 frame,
                             s32 count);
extern "C" void func_00257614(u32 color);
extern "C" f32 ui_func_001e1bb0(void* color_block, f32 scale);

namespace func_2c7090 {

// Literal pool at 0x002C7278..0x002C7287.
constexpr u32 kColorBlockAddress = 0x004EA81C;  // 0x002C7278
constexpr u32 kColorCurrentOffset = 0x100;      // -> 0x004EA91C
constexpr u32 kColorPreviousOffset = 0x110;     // -> 0x004EA92C

constexpr f32 kDefaultSpanX = 200.0f;  // 0x43480000
constexpr f32 kDefaultSpanY = 120.0f;  // 0x42F00000
constexpr f32 kColorScale = 255.0f;    // 0x437F0000

struct __attribute__((may_alias)) Display {
    u8 pad_00[0x04];
    f32 span_x_04;   // +0x04: 200.0f on the default path
    f32 span_y_08;   // +0x08: 120.0f on the default path
    u32 color_0c;    // +0x0C: packed colour, bytes [component3..component0]
    u32 value_10;    // +0x10: state->value_28
    f32 min_x_14;    // +0x14
    f32 min_y_18;    // +0x18
    f32 max_x_1c;    // +0x1C
    f32 max_y_20;    // +0x20
};

struct __attribute__((may_alias)) State {
    u8 pad_00[0x24];
    u8 palette_24[0x04];  // +0x24: first word handed to 0x002698F4
    u32 value_28;         // +0x28: copied to display +0x10
    u8 pad_2c[0x60];      // +0x2C..+0x8B
    u8 curve_8c[0x2C];    // +0x8C: 0x00269768 sampling record
    s32 count_b8;         // +0xB8: signed record count
    u8 flag_bc;           // +0xBC: selects the default geometry when non-zero
    u8 pad_bd[0x03];
    Display display_c0;   // +0xC0
};

struct __attribute__((may_alias)) Owner {
    u32 color_source_00[0x04];  // +0x00..+0x0C: raw words for the colour block
    u32 color_10;               // +0x10: packed colour converted by 0x00257614
    f32 scale_14;               // +0x14: multiplied into the sampled value
    u8 pad_18[0x04];
    s32 frame_1c;               // +0x1C: read only when count != 0
    u8 pad_20[0x04];
    State* state_24;            // +0x24
};

}  // namespace func_2c7090

extern "C" u32 func_002c7090(func_2c7090::Owner* owner) {
    using namespace func_2c7090;

    State* const state = owner->state_24;
    Display* const display = &state->display_c0;

    const s32 count = state->count_b8;
    s32 frame = 0;
    if (count != 0) {
        frame = owner->frame_1c;
        if (frame > count) {
            reinterpret_cast<u8*>(&display->color_0c)[3] = 0;
            return 0;
        }
    }

    const f32 sample = func_00269768(state->curve_8c, frame, count);

    if (state->flag_bc != 0) {
        display->span_x_04 = kDefaultSpanX;
        display->span_y_08 = kDefaultSpanY;
        display->min_x_14 = kDefaultSpanX - sample;
        display->min_y_18 = kDefaultSpanY - sample;
        display->max_x_1c = kDefaultSpanX + sample;
        display->max_y_20 = kDefaultSpanY + sample;
    } else {
        u32* const block = reinterpret_cast<u32*>(
            kColorBlockAddress + kColorCurrentOffset);
        block[0] = owner->color_source_00[0];
        block[1] = owner->color_source_00[1];
        block[2] = owner->color_source_00[2];
        block[3] = owner->color_source_00[3];

        const f32 radius =
            ui_func_001e1bb0(block, owner->scale_14 * sample);

        const f32 component0 = reinterpret_cast<f32*>(block)[0];
        const f32 component1 = reinterpret_cast<f32*>(block)[1];
        display->span_x_04 = component0;
        display->span_y_08 = component1;
        display->min_x_14 = component0 - radius;
        display->min_y_18 = component1 - radius;
        display->max_x_1c = component0 + radius;
        display->max_y_20 = component1 + radius;
    }

    const u32 sampled = func_002698f4(state, state->palette_24, frame, count);

    func_00257614(owner->color_10);

    u32* const current = reinterpret_cast<u32*>(
        kColorBlockAddress + kColorCurrentOffset);
    u32* const previous = reinterpret_cast<u32*>(
        kColorBlockAddress + kColorPreviousOffset);
    previous[0] = current[0];
    previous[1] = current[1];
    previous[2] = current[2];
    previous[3] = current[3];

    func_00257614(sampled);

    f32* const current_float = reinterpret_cast<f32*>(current);
    const f32* const previous_float = reinterpret_cast<const f32*>(previous);
    current_float[0] = current_float[0] * previous_float[0];
    current_float[1] = current_float[1] * previous_float[1];
    current_float[2] = current_float[2] * previous_float[2];
    current_float[3] = current_float[3] * previous_float[3];

    const u32 scaled0 = static_cast<u32>(current_float[0] * kColorScale);
    const u32 scaled1 = static_cast<u32>(current_float[1] * kColorScale);
    const u32 scaled2 = static_cast<u32>(current_float[2] * kColorScale);
    const u32 scaled3 = static_cast<u32>(current_float[3] * kColorScale);

    u8* const color_bytes = reinterpret_cast<u8*>(&display->color_0c);
    color_bytes[0] = static_cast<u8>(scaled3);
    color_bytes[1] = static_cast<u8>(scaled2);
    color_bytes[2] = static_cast<u8>(scaled1);
    color_bytes[3] = static_cast<u8>(scaled0);

    display->value_10 = state->value_28;
    return state->value_28;
}

// DECOMP_FUNC(0x001aa3a4, 508)
//
// Recovered contract (ARM 0x001AA3A4..0x001AA597 plus the two literal words at
// 0x001AA598/0x001AA59C: the render-register global 0x0044EA00 and +0.0f):
//   * `handle` (r0) is forwarded unchanged to ui_func_002c0ac8, the UI object
//     table lookup (index = handle >> 20, key = handle & 0xFFFFF).  Its result
//     is discarded; the routine only reads the incoming r0.  r1-r3 and the
//     incoming s0 are dead.
//   * This is the "EffectDrawUp3D" draw callback.  Three render command stacks
//     are pushed and then popped in reverse order.  Each stack lives at
//     `*0x0044EA00 + offset` and has the layout
//     `{u32 count; u32 pad; u32 slots[...]; u8 dirty at +0x18;
//     u32 flush_cb at +0x1C}`:
//       1. `+0x126C` receives `engine_func_00286834(6, 0.0f)`; the incoming VFP
//          s0 is forced to +0.0f by the `vldr s0, =0.0f` at 0x001AA3B0.
//       2. `+0x124C` receives `ui_func_002c5f7c(1, 0)` (= 0x1F10).
//       3. `+0x12AC` receives `battle_func_002c5fa4(6, 1, 0)` (= 0x16160000).
//     A push captures `slots[count]`, increments `count`, writes the new value
//     to `slots[count + 1]`, and calls `flush_cb(value)` when the dirty byte is
//     set or the captured slot differs from the new value; the dirty byte is
//     cleared afterwards.  The flat index is unchecked, exactly like the ARM.
//   * `func_0028674c(0)` runs between the pushes and the pops; it walks the
//     per-channel callback lists of render object 0.
//   * The pops visit `+0x12AC`, `+0x124C`, `+0x126C`.  A pop captures
//     `slots[count]`, decrements `count`, reads `slots[count - 1]` and applies
//     the same callback rule with the new top.
//   * Afterwards `ui_func_002c1b64(*0x0044EA00)` and then
//     `ui_func_002c1abc(*0x0044EA00)` consume the render-register base in that
//     exact order (the ARM reloads 0x0044EA00 between the two calls).
//   * 0x0044EA00 is re-read before every push, every pop and both trailing
//     consumers, so a helper or a flush callback that switches the render base
//     is observed.  The base is read *before* each packing helper runs.
//   * Every path returns 0; the callee results are dead in the original.  The
//     frame is `push {r4, r5, r6, lr}` with no stack arguments and the epilogue
//     is `pop {r4, r5, r6, pc}`.
namespace func_001aa3a4 {

// The push/pop protocol and the 0x0044EA00 accessor are byte-identical to
// ui_func_002247c8 above; only the constants and the surrounding calls differ.
constexpr u32 kFirstStackOffset = 0x126C;   // engine packer value
constexpr u32 kSecondStackOffset = 0x124C;  // viewport packer value
constexpr u32 kThirdStackOffset = 0x12AC;   // battle packer value

// `mov r0, #6` before the engine packer and before the battle packer.
constexpr u32 kEngineCommand = 6;

// `mov r0, #1` / `mov r1, #0` before the viewport packer.
constexpr u32 kViewportCommand = 1;
constexpr u32 kViewportEnabled = 0;

// `mov r1, #1` / `mov r2, #0` before the battle packer.
constexpr u32 kBattleFlag = 1;
constexpr u32 kBattleMode = 0;

// Literal at 0x001AA59C: the scale handed to the engine packer.
constexpr f32 kZeroScale = 0.0f;

// `mov r0, #0` before the callback-list walk selects the first channel.
constexpr u32 kSyncChannel = 0;

using func_002247c8::render_base;
using func_002247c8::render_pop;
using func_002247c8::render_push;
using func_002247c8::render_stack;

}  // namespace func_001aa3a4

// 0x0028674C: walks the five per-channel callback lists of the render object
// selected by `which` (0..4); any other value does nothing.  No live result.
extern "C" void func_0028674c(u32 which);

// 0x002C1B64 / 0x002C1ABC: consume the render-register base; their results are
// dead in the original (r0 is overwritten by `mov r0, #0`).
extern "C" void ui_func_002c1b64(void* gpu_state);
extern "C" void ui_func_002c1abc(void* gpu_state);

extern "C" u32 ui_func_001aa3a4(u32 handle) {
    using namespace func_001aa3a4;

    // The lookup result is discarded; the original still performs the call with
    // the caller's handle.
    (void)ui_func_002c0ac8(handle);

    // The base is captured before each helper call; the original re-reads
    // 0x0044EA00 for every push and every pop.
    void* const first_base = render_base();
    const u32 first_value = engine_func_00286834(kEngineCommand, kZeroScale);
    render_push(render_stack(first_base, kFirstStackOffset), first_value);

    void* const second_base = render_base();
    const u32 second_value =
        ui_func_002c5f7c(kViewportCommand, kViewportEnabled);
    render_push(render_stack(second_base, kSecondStackOffset), second_value);

    void* const third_base = render_base();
    const u32 third_value =
        battle_func_002c5fa4(kEngineCommand, kBattleFlag, kBattleMode);
    render_push(render_stack(third_base, kThirdStackOffset), third_value);

    func_0028674c(kSyncChannel);

    render_pop(render_stack(render_base(), kThirdStackOffset));
    render_pop(render_stack(render_base(), kSecondStackOffset));
    render_pop(render_stack(render_base(), kFirstStackOffset));

    ui_func_002c1b64(render_base());
    ui_func_002c1abc(render_base());

    return 0;
}

// DECOMP_FUNC(0x0021aff4, 508)
// 122 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0021aff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021aff4");
extern "C" u32 __h18_lift_0021aff4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4474f0u;
    r0 = 0x49f91cu;
    s[0] = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x60u);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r1 + 0x214u), s[0]);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x19u, N, Z, C, V);
    if (Z) { goto L_0021b03c; }
    (void)_cfg_sub_f(r1, 0x1au, N, Z, C, V);
    if (Z) { goto L_0021b04c; }
    (void)_cfg_sub_f(r1, 0x1bu, N, Z, C, V);
    if (Z) { goto L_0021b05c; }
    (void)_cfg_sub_f(r1, 0x1cu, N, Z, C, V);
    if (Z) { goto L_0021b06c; }
    goto L_0021b078;
L_0021b03c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0021b1d0; }
    goto L_0021b078;
L_0021b04c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0021b1d0; }
    goto L_0021b078;
L_0021b05c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0021b1d0; }
    goto L_0021b078;
L_0021b06c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0021b1d0; }
L_0021b078:;
    r3 = (sp) + (0x4cu);
    r2 = (sp) + (0x1cu);
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x28u);
    r0 = __h18_call_00211708(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0021b1d0; }
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0x48u), r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = _cfg_rd32((r1 + 0x208u));
    r4 = _cfg_rd32((r1 + 0xc4u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { r4 = r2; }
    if (!Z) { goto L_0021b158; }
    r2 = _cfg_rd32((r1 + 0xacu));
    r2 = (r2) + (0x3u);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_0021b128; case 1u: goto L_0021b138; case 2u: goto L_0021b130; case 3u: goto L_0021b140; case 4u: goto L_0021b14c; case 5u: goto L_0021b154; default: break; } }
    goto L_0021b158;
L_0021b128:;
    r4 = 0x5u;
    goto L_0021b158;
L_0021b130:;
    r4 = 0x8u;
    goto L_0021b158;
L_0021b138:;
    r4 = 0x9u;
    goto L_0021b158;
L_0021b140:;
    r0 = _cfg_rd8((r0 + 0x1du));
    r4 = (r4) + (r0);
    goto L_0021b158;
L_0021b14c:;
    r4 = 0x6u;
    goto L_0021b158;
L_0021b154:;
    r4 = 0xau;
L_0021b158:;
    s[0] = _cfg_rd32((r1 + 0x18u));
    s[17] = 0x3c8efa35u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r6 = 0x447e88u;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r6);
    r2 = (r0) + ((r4 << 2u));
    s[1] = _cfg_rd32((r2 + 0x188u));
    s[16] = _cfg_rd32((r1 + 0x1cu));
    s[16] = _cfg_u32(_cfg_f32(s[16]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r6);
    r2 = (sp) + (0x40u);
    r0 = (r0) + ((r4 << 2u));
    s[1] = _cfg_rd32((r1 + 0x24u));
    s[2] = _cfg_rd32((r0 + 0x188u));
    r1 = (sp) + (0x34u);
    r0 = (sp) + (0x10u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = s[16];
    r0 = __h18_call_001e2704(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x214u), s[0]);
L_0021b1d0:;
    sp = (sp) + (0x60u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d52c8, 508)
// 126 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002d52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d52c8");
extern "C" u32 __h18_lift_002d52c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x49fb1cu;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r1 = _cfg_rd16s((r0 + 0x24u));
    r2 = _cfg_rd16s((r0 + 0x26u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x26u), r1); }
    r0 = __h18_call_002f465c(r0, r1, r2, r3);
    r4 = 0x4474f4u;
    r1 = 0x3c23d70au;
    r2 = 0x0u;
    r0 = _cfg_rd32(r4);
    s[2] = _cfg_rd32((r0 + 0x4cu));
    s[19] = _cfg_rd32((r0 + 0x58u));
    s[1] = _cfg_rd32((r0 + 0x50u));
    s[0] = _cfg_rd32((r0 + 0x54u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[19]));
    r0 = (r0) + (0x5cu);
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[16] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    r0 = s[16];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[16] = 0x3c23d70au; }
    r1 = 0x43960000u;
    r0 = s[16];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    s[20] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[16]));
    if (N != V) { s[3] = s[16]; }
    if (N == V) { s[3] = 0x43960000u; }
    r1 = (0x2d5358u) + (0xa8u);
    r0 = 0x1u;
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[20]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[16]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[21] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[16]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[21]) * _cfg_f32(s[3])));
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[19];
    r1 = 0x0u;
    r0 = __h18_call_0025ccb8(r0, r1, r2, r3);
    r1 = 0x42f00000u;
    r0 = s[16];
    s[0] = 0x43020000u;
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = 0x447e88u;
    if (N == V) { s[16] = 0x42f00000u; }
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[18] = _cfg_rd32((r0 + 0x58u));
    s[17] = _cfg_rd32((r0 + 0x60u));
    r1 = (0x2d53bcu) + (0x64u);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[20]) * _cfg_f32(s[16])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[21]) * _cfg_f32(s[16])));
    s[16] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r0 = 0x1u;
    r0 = __h18_call_0025bd6c(r0, r1, r2, r3);
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0025ccb8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0039f858, 508)
// 125 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0039f858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_0039f858");
extern "C" u32 __h18_lift_0039f858(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 320));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r7 = r2;
    r10 = r1;
    r1 = r0;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xbcu);
    r0 = 0x1cu;
    r9 = _cfg_rd32((sp + 0xecu));
    s[16] = _cfg_rd32((sp + 0xe8u));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f8a8; }
    r2 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd16s(r1); }
    if (Z) { r6 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { goto L_0039f8b8; }
L_0039f8a8:;
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r5 = (r1) & ~(0x8000u);
    r6 = (r0) & ~(0x8000u);
L_0039f8b8:;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x10u), r10);
    r11 = r4;
    r10 = 0x1cu;
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = __h18_call_002333ac(r0, r1, r2, r3);
    s[17] = s[0];
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f8fc; }
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039fa20; }
L_0039f8fc:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0039f9d4; }
    r1 = 0x14144cu;
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = (sp) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r9 = (sp) + (0x54u);
    r0 = (r0) + (0x10u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x20u);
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
    r0 = (sp) + (0x30u);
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
    r0 = (sp) + (0x40u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r0) + (0x44u);
    r3 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32((r0 + 0x4cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x50u), r3);
    _cfg_wr32((sp + 0x5cu), r0);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = r3;
    { u32 _b = r9;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r9 = (sp) + (0x70u);
    r0 = 0x0u;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (sp) + (0x80u);
    r9 = (sp) + (0x30u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r9;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r9 = (sp) + (0x90u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r9 = (sp) + (0x20u);
    { u32 _b = r9;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r9 = (sp) + (0xa0u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (sp) + (0x70u);
    r2 = (sp) + (0x80u);
    r1 = (sp) + (0x90u);
    r0 = (sp) + (0xa0u);
    r0 = __h18_call_002b217c(r0, r1, r2, r3);
L_0039f9d4:;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[0] = 0x3b808081u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r8);
    }
    r2 = r11;
    r0 = _cfg_rd32((sp + 0x1cu));
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = r10;
    r0 = __h18_call_00210758(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    sp = (sp) + (0xbcu);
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
    return __h18_call_002bef14(r0, r1, r2, r3);
L_0039fa20:;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r8);
    }
    r2 = r11;
    r0 = _cfg_rd32((sp + 0x1cu));
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = r10;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
    sp = (sp) + (0xbcu);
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

// DECOMP_FUNC(0x002b22fc, 512)
// 124 ARM instructions through unconditional bx; 16 trailing data bytes.
extern "C" u32 __h18_lift_002b22fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b22fc");
extern "C" u32 __h18_lift_002b22fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[3] = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    r1 = 0x47800000u;
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    r2 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_002b2364; }
L_002b2354:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_002b2354; }
L_002b2364:;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_002b2380; }
L_002b2370:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_002b2370; }
L_002b2380:;
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_002b239c; }
L_002b238c:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_002b238c; }
L_002b239c:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r6 = 0x407fc0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = ((r2) & 0xFFFFu);
    r3 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r3 = ((r3) & 0xFFFFu);
    r7 = (r3) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    r2 = (r6) + ((r2 << 4u));
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r3;
    r3 = (r6) + ((r1 << 4u));
    s[8] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[6] = _cfg_rd32((r3 + 0x4u));
    r1 = (r6) + ((r7 << 4u));
    s[0] = _cfg_rd32(r2);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_rd32(r1);
    s[5] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r2 = 0x3f800000u;
    s[7] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r3);
    r3 = (r3) + (0x8u);
    s[2] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    { u32 _b = r3;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[11])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[12])));
    { u32 _b = r1;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[8]) * _cfg_f32(s[9])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[8]) * _cfg_f32(s[10])));
    r1 = 0x0u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[13])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[14])));
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    r3 = (r0) + (0x38u);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    s[7] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32((-_cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x20u), s[5]);
    s[5] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    s[9] = s[8];
    s[10] = s[11];
    _cfg_wr32((r0 + 0x34u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32(r0, s[2]);
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32((-_cfg_f32(s[10])) + (_cfg_f32(s[7]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[7] = _cfg_u32((-_cfg_f32(s[7])) + (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x24u), s[3]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    r1 = (r0) + (0x10u);
    _cfg_wr32((r0 + 0x4u), s[10]);
    _cfg_wr32((r0 + 0x18u), s[7]);
    _cfg_wr32((r0 + 0x8u), s[9]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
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

// DECOMP_FUNC(0x002ce234, 512)
// 123 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_002ce234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ce234");
extern "C" u32 __h18_lift_002ce234(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44dc20u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    r10 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    { u32 _b = r4;
    r9 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd8((r0 + 0x76u));
    r1 = r11;
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r9) * (r0);
    r5 = 0x51eb851fu;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r5)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r4 = (r1) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ce28c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_002ce28c:;
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce2c8; }
    r0 = 0xau;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce2c8; }
    r0 = (r10) + (0x3400u);
    r0 = (r0) + (0x1b4u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r4);
    _cfg_wr32(r0, r1);
L_002ce2c8:;
    s[17] = 0x3f800000u;
    s[18] = 0x3c23d70au;
    s[19] = 0x42c80000u;
    r7 = 0x0u;
L_002ce2d8:;
    r0 = (r8) + (r7);
    r4 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002ce408; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce408; }
    r0 = _cfg_rd32(sp);
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce408; }
    r0 = _cfg_rd32(sp);
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce408; }
    r0 = _cfg_rd8s((r4 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    s[16] = s[17];
    r6 = 0x8u;
    r5 = (r0) + (0x34u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
L_002ce354:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ce388; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2fu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ce388; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_002ce388:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ce354; }
    r5 = 0x51eb851fu;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[19]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r9) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = r11;
    r4 = (((r0 >> 5u)) >= 32u ? 0u : ((r4) >> (((r0 >> 5u)) & 31u)));
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r4) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_002ce3d8; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_002ce3d8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ce3e8; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_002ce3e8:;
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd8((r1 + 0x4au));
    r1 = (r10) + ((r1 << 2u));
    r1 = (r1) + (0x3400u);
    r1 = (r1) + (0x1b8u);
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (r2);
    _cfg_wr32(r1, r0);
L_002ce408:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002ce2d8; }
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x003a7e04, 512)
// 127 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003a7e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a7e04");
extern "C" u32 __h18_lift_003a7e04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r9 = r0;
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a7ff8; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = (r9) + (0x500u);
    if (!Z) { goto L_003a7f60; }
    r0 = _cfg_rd16s((r6 + 0xa8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = (r9) + (0x400u); }
    if (!Z && (N == V)) { r10 = 0x3cu; }
    if (!Z && (N == V)) { r7 = (r7) + (0x1a8u); }
    if (Z || (N != V)) { goto L_003a7f58; }
L_003a7e4c:;
    r0 = (r7) + ((r5 << 5u));
    r8 = _cfg_rd16((r0 + 0x4u));
    r0 = r8;
    r0 = __h18_call_003ad900(r0, r1, r2, r3);
    r4 = r0;
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a7f48; }
    r1 = _cfg_rd8((r4 + 0x48u));
    r0 = (r4) + (0x500u);
    r12 = (sp) + (0x1cu);
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((sp + 0x30u), r1);
    r1 = _cfg_rd16(r4);
    _cfg_wr16((sp + 0x18u), r1);
    r1 = _cfg_rd16((r4 + 0x2u));
    _cfg_wr16((sp + 0x1au), r1);
    r1 = _cfg_rd16((r0 + 0x90u));
    r2 = _cfg_rd16((r4 + 0x4u));
    r1 = (r1) + (r2);
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r4 + 0x20u));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd16((r4 + 0x6u));
    r2 = _cfg_rd16((r0 + 0x92u));
    r1 = (r1) + (r2);
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd16((r4 + 0x22u));
    _cfg_wr16((sp + 0xeu), r1);
    r1 = _cfg_rd16((r4 + 0x8u));
    r2 = _cfg_rd16((r0 + 0x94u));
    r1 = (r1) + (r2);
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd16((r4 + 0x24u));
    _cfg_wr16((sp + 0x10u), r1);
    r1 = _cfg_rd16((r4 + 0xau));
    r2 = _cfg_rd16((r0 + 0x96u));
    r1 = (r1) + (r2);
    _cfg_wr16((sp + 0x8u), r1);
    r1 = _cfg_rd16((r4 + 0x26u));
    _cfg_wr16((sp + 0x12u), r1);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0xcu));
    r0 = (r0) + (r1);
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd16((r4 + 0x28u));
    _cfg_wr16((sp + 0x14u), r0);
    r0 = (r4) + (0x34u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = _cfg_rd8((r4 + 0x601u));
    r0 = _cfg_rd8((sp + 0x16u));
    r1 = (r10) & ((r1 << 2u));
    r0 = (r0) & ~(0x3cu);
    r0 = (r0) | (r1);
    _cfg_wr8((sp + 0x16u), r0);
    r1 = sp;
    r0 = r8;
    r0 = __h18_call_001ad328(r0, r1, r2, r3);
L_003a7f48:;
    r0 = _cfg_rd16s((r6 + 0xa8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a7e4c; }
L_003a7f58:;
    r0 = r9;
    r0 = __h18_call_0022d5c8(r0, r1, r2, r3);
L_003a7f60:;
    /* nop */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xa8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a7fec; }
    r0 = _cfg_rd8((r6 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r9) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r9 = (r9) + (0x14u);
    r0 = 0xbu;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0026c7e8(r0, r1, r2, r3);
L_003a7fec:;
    r9 = (r9) + (0x14u);
    r0 = 0x2u;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
L_003a7ff8:;
    sp = (sp) + (0x38u);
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

// DECOMP_FUNC(0x0012b1ac, 516)
// 127 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0012b1ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012b1ac");
extern "C" u32 __h18_lift_0012b1ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = r2;
    r5 = r3;
    if (Z) { goto L_0012b1d8; }
    r0 = _cfg_rd32(r1);
    r2 = 0x40000422u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r6 = r1; }
    if (Z) { goto L_0012b1dc; }
L_0012b1d8:;
    r6 = 0x0u;
L_0012b1dc:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x17cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { goto L_0012b22c; }
    r1 = r5;
    r3 = r7;
    r2 = r6;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x148u), r1);
    r1 = 0x420ce4u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x170u), r10);
    _cfg_wr32((r0 + 0x174u), r10);
    _cfg_wr32((r0 + 0x178u), r10);
L_0012b22c:;
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012b3a0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_0012b27c; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012b3a0; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012b3a0; }
L_0012b27c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012b3a0; }
    r0 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r3 = (r0) - (r3);
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012b37c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0 << 1u); }
    if (Z) { r6 = 0x1u; }
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_0012b37c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012b2d8; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012b2e0; }
L_0012b2d8:;
    r1 = r10;
    goto L_0012b394;
L_0012b2e0:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r6 << 2u);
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
    if (Z) { goto L_0012b340; }
L_0012b314:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012b314; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0012b340:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012b35c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012b35c:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = r11;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_0012b37c:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0012b394:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012b3a0:;
    r0 = r7;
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

// DECOMP_FUNC(0x0012c348, 516)
// 127 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0012c348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012c348");
extern "C" u32 __h18_lift_0012c348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = r2;
    r5 = r3;
    if (Z) { goto L_0012c374; }
    r0 = _cfg_rd32(r1);
    r2 = 0x40000122u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r6 = r1; }
    if (Z) { goto L_0012c378; }
L_0012c374:;
    r6 = 0x0u;
L_0012c378:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x17cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { goto L_0012c3c8; }
    r1 = r5;
    r3 = r7;
    r2 = r6;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x148u), r1);
    r1 = 0x420f38u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x170u), r10);
    _cfg_wr32((r0 + 0x174u), r10);
    _cfg_wr32((r0 + 0x178u), r10);
L_0012c3c8:;
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c53c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_0012c418; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012c53c; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012c53c; }
L_0012c418:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012c53c; }
    r0 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r3 = (r0) - (r3);
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012c518; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0 << 1u); }
    if (Z) { r6 = 0x1u; }
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_0012c518; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c474; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012c47c; }
L_0012c474:;
    r1 = r10;
    goto L_0012c530;
L_0012c47c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r6 << 2u);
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
    if (Z) { goto L_0012c4dc; }
L_0012c4b0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012c4b0; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0012c4dc:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c4f8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012c4f8:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = r11;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_0012c518:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0012c530:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012c53c:;
    r0 = r7;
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

// DECOMP_FUNC(0x00211484, 516)
// 127 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00211484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00211484");
extern "C" u32 __h18_lift_00211484(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43db10u;
    r4 = 0x44ea00u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r11 = 0x0u;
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
    if (Z) { goto L_002114f4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_002114f4:;
    /* nop/hint */
    r0 = __h18_call_00259a54(r0, r1, r2, r3);
    r3 = r0;
    r2 = 0x0u;
    r1 = r2;
    r0 = (r5) + (0xc8u);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002ec1b8(r0, r1, r2, r3);
    r4 = 0x0u;
L_00211518:;
    r0 = _cfg_rd32((r5 + 0x140u));
    r0 = (r0) + (r4);
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r0 + 0x48u));
    r1 = _cfg_rd32((r5 + 0x13cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x140u));
    if (Z) { r9 = 0x1u; }
    if (!Z) { r9 = 0x0u; }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r8 = 0x1u; }
    if (!Z) { r8 = 0x0u; }
    r1 = (r4) + (0x96u);
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = _cfg_rd16s((r0 + 0xau));
    r10 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r4 << 2u));
    r1 = (r5) + ((r1 << 2u));
    r2 = (r1) + (0xdcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd32((r0 + 0x12cu));
    r3 = r10;
    r1 = r6;
    r0 = __h18_call_001eb788(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002115b0; }
    r0 = _cfg_rd32((r5 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002115b0; }
    r2 = r7;
    r1 = r10;
    r0 = (r5) + (0x118u);
    r0 = __h18_call_002e1584(r0, r1, r2, r3);
L_002115b0:;
    r0 = _cfg_rd8((r6 + 0x20u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_002115d4; }
    r0 = _cfg_rd32((r5 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002115d4; }
    r1 = r7;
    r0 = r10;
    r0 = __h18_call_002ec05c(r0, r1, r2, r3);
L_002115d4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00211518; }
    r0 = _cfg_rd32((r5 + 0x154u));
    r3 = _cfg_rd32((r5 + 0x13cu));
    r1 = _cfg_rd32((r5 + 0x140u));
    r2 = _cfg_rd32((r5 + 0x148u));
    r12 = (r0) & (0x4u);
    r4 = (r0) & (0x2u);
    _cfg_wr32((sp + 0x8u), r3);
    r12 = (r12 >> 2u);
    r3 = (r4 >> 1u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) & (0x1u);
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x0u;
    r1 = r2;
    r0 = (r5) + (0x104u);
    r0 = __h18_call_002ec0a4(r0, r1, r2, r3);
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
    if (Z) { goto L_0021166c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0021166c:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x0025f6ec, 516)
// 125 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0025f6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025f6ec");
extern "C" u32 __h18_lift_0025f6ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = 0x0u;
    r10 = r1;
    r11 = (r0) + (0x3000u);
    r1 = 0x3884u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd8((r11 + 0x84u));
    s[16] = 0x3f000000u;
    s[17] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x4u);
    r1 = _cfg_rd32((r1 + r5));
    if (!Z) { r10 = 0x1u; }
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((r0 + r5));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r5) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    _cfg_wr32((sp + 0x8u), r0);
L_0025f740:;
    r0 = 0x5925u;
    r6 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025f8c8; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025f76c; }
    r0 = _cfg_rd32((r11 + 0x5cu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_002bf710(r0, r1, r2, r3); }
L_0025f76c:;
    r1 = (r4) + (0x36u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r9 = (r0) + (0x400u);
    r9 = (r9) + (0x33cu);
    _cfg_wr32(sp, r0);
    r0 = r9;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x8u));
    r8 = (r0) + (r1);
    r0 = r9;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0xau));
    r9 = (r0) + (r1);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r0) + (r8);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0xcu));
    r1 = r0;
    r0 = (r6) + (0x3800u);
    r8 = (r7) + (r3);
    r2 = _cfg_rd8((r0 + 0xd1u));
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = (r1) + (r9);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r6 = (r1) + (r3);
    if (!Z) { goto L_0025f8c0; }
    r0 = _cfg_rd8((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025f818; }
    r0 = _cfg_rd32(sp);
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x1f8u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop */
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_0025f818:;
    r0 = _cfg_rd32((r11 + 0x5cu));
    r1 = (r5) + ((r4 << 1u));
    r7 = (r1) + (0x3000u);
    r3 = r8;
    r0 = (r5) + ((r0 << 1u));
    r1 = (r0) + (0x3000u);
    r0 = _cfg_rd16s((r7 + 0x74u));
    r1 = _cfg_rd16s((r1 + 0x74u));
    _cfg_wr32(sp, r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = 0x1fu;
    _cfg_wr32((sp + 0x4u), r0);
    if (N == V) { goto L_0025f88c; }
    r2 = 0x12u;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x24u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd16s((r7 + 0x74u));
    r3 = r8;
    r1 = 0x15u;
    r2 = (r0) + (0x17u);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0025f8c0;
L_0025f88c:;
    r2 = 0x11u;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x24u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd16s((r7 + 0x74u));
    r3 = r8;
    r1 = 0x15u;
    r2 = (r0) + (0x13u);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0025f8c0:;
    s[0] = s[17];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_0025f8c8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0025f740; }
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x00138c30, 520)
// 124 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00138c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138c30");
extern "C" u32 __h18_lift_00138c30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[360];
    _cfg_zero_sp(sp_buf, 360u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 360));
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
    r5 = r1;
    r0 = 0x476634u;
    r7 = r2;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xe8u);
    r8 = r3;
    r6 = (sp) + (0x30u);
    r0 = _cfg_rd32(r0);
    s[16] = 0x3f800000u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00138cb4; }
    r0 = 0x476634u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138cb4; }
    r0 = 0x4efd6cu;
    s[0] = 0x0u;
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
    r0 = 0x476634u;
    r0 = r0;
L_00138cb4:;
    r1 = 0x4efd6cu;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = 0x801u;
    _cfg_wr32((sp + 0x60u), s[16]);
    _cfg_wr32((sp + 0x64u), s[16]);
    _cfg_wr32((sp + 0x68u), s[16]);
    _cfg_wr32((sp + 0x6cu), r0);
    r6 = 0x0u;
    r0 = r5;
    r1 = r7;
    r2 = r8;
    r0 = __h18_call_00144c80(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00138e14; }
    r0 = (r6) + (0x4u);
    r8 = (sp) + (0x58u);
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
    r0 = (r6) + (0x10u);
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
    r0 = (sp) + (0xa0u);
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
    r0 = _cfg_rd32((r6 + 0x30u));
    r6 = (r6) + (0x34u);
    _cfg_wr32((sp + 0xc0u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    { u32 _b = r6;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r0) + (0xbcu);
    r0 = (r0) + (0xbcu);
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
    r0 = (sp) + (0x30u);
    s[19] = s[3];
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
    r0 = (r1) + (0x28u);
    s[20] = s[7];
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r5 = _cfg_rd32((r1 + 0x38u));
    { u32 _a = (r1 + 0x20u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x3cu));
    _cfg_wr32((sp + 0x68u), r5);
    _cfg_wr32((sp + 0x6cu), r1);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (sp) + (0x70u);
    { u32 _a = (sp + 0x50u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r7 = (sp) + (0x50u);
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
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r7 = (sp) + (0x90u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = (sp) + (0x70u);
    r0 = (sp) + (0xc4u);
    s[21] = _cfg_rd32((sp + 0x5cu));
    r0 = __h18_call_002a89cc(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0xc4u);
    r0 = r2;
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0xcu);
    r1 = (sp) + (0xc4u);
    r2 = (sp) + (0xa0u);
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[1]));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + _cfg_f32(s[2]));
    r0 = __h18_call_0014dbf0(r0, r1, r2, r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    _cfg_wr32(_b + 8u, s[21]);
    }
    r8 = (sp) + (0xcu);
    s[0] = 0x3f000000u;
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r8 = (r4) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r4 + 0x2cu), r0);
    _cfg_wr32((r4 + 0x38u), s[0]);
    r0 = (r4) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = r4;
    r0 = __h18_call_0014cd44(r0, r1, r2, r3);
    r0 = 0x1u;
L_00138e14:;
    sp = (sp) + (0xe8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001aa19c, 520)
// 128 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_001aa19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001aa19c");
extern "C" u32 __h18_lift_001aa19c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    s[0] = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
    r5 = 0x0u;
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
    if (Z) { goto L_001aa1fc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa1fc:;
    r4 = _cfg_rd32(r6);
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
    if (Z) { goto L_001aa24c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa24c:;
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001aa2a0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa2a0:;
    r0 = 0x1u;
    r0 = __h18_call_0028674c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001aa2ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa2ec:;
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
    if (Z) { goto L_001aa330; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa330:;
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_001aa374; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001aa374:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x001dc954, 520)
// 128 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_001dc954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dc954");
extern "C" u32 __h18_lift_001dc954(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    s[0] = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
    r5 = 0x0u;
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
    if (Z) { goto L_001dc9b4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dc9b4:;
    r4 = _cfg_rd32(r6);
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
    if (Z) { goto L_001dca04; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dca04:;
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001dca58; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dca58:;
    r0 = 0x3u;
    r0 = __h18_call_0028674c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001dcaa4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dcaa4:;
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
    if (Z) { goto L_001dcae8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dcae8:;
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_001dcb2c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r5);
L_001dcb2c:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x00225ba4, 520)
// 129 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00225ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00225ba4");
extern "C" u32 __h18_lift_00225ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0xacu);
    r9 = r1;
    r11 = r3;
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x80u), r0);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((r11 + 0x98u));
    r1 = _cfg_rd32((r11 + 0xa8u));
    r2 = _cfg_rd32((r11 + 0xb8u));
    r3 = (sp) + (0x90u);
    r4 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (Z) { goto L_00225da0; }
L_00225c1c:;
    r0 = _cfg_rd32((r8 + 0x4u));
    r2 = 0x1001u;
    r0 = (r0) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + 0x3cu));
    _cfg_logic_f((r1) & (r2), N, Z);
    if (Z) { goto L_00225d90; }
    r1 = _cfg_rd32((sp + 0x80u));
    { u32 _a = (r1 + 0x1cu); u32 _wb = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225c64; }
    r1 = (r1) + ((r4 << 4u));
    { u32 _a = (r1 + 0x28u); u32 _wb = (r1 + 0x28u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r2) + (r1); }
    if (!Z) { goto L_00225c68; }
L_00225c64:;
    r6 = 0x0u;
L_00225c68:;
    r1 = _cfg_rd32((r6 + 0xd4u));
    r1 = (r1) & (0xffu); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00225d58; }
    r2 = _cfg_rd32((sp + 0x4cu));
    r3 = _cfg_rd32((r2 + 0x4u));
    r2 = (sp) + (0x90u);
    _cfg_wr32((sp + 0x14u), r0);
    r10 = (r3) + ((r4 << 6u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r10);
    }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((sp + 0xb4u));
    r3 = (r11) + (0x178u);
    r2 = (r11) + (0x148u);
    r1 = r5;
    r0 = __h18_call_003e2270(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x3cu));
    r0 = (r0) & (0x200u);
    r0 = (r0 >> 9u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00225d58; }
    r0 = _cfg_rd32((sp + 0x14u));
    r1 = r10;
    r2 = (r0) + (0x30u);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0023d368(r0, r1, r2, r3);
    r1 = (sp) + (0x18u);
    s[3] = _cfg_rd32((sp + 0x28u));
    s[8] = _cfg_rd32((sp + 0x2cu));
    s[4] = _cfg_rd32((sp + 0x30u));
    r0 = 0x0u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (sp) + (0x38u);
    r2 = (sp) + (0x50u);
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    r1 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[8]) * _cfg_f32(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x50u), s[3]);
    _cfg_wr32((sp + 0x54u), r0);
    _cfg_wr32((sp + 0x58u), r0);
    _cfg_wr32((sp + 0x5cu), r0);
    _cfg_wr32((sp + 0x60u), r0);
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_wr32((sp + 0x64u), s[0]);
    _cfg_wr32((sp + 0x68u), r0);
    _cfg_wr32((sp + 0x6cu), r0);
    _cfg_wr32((sp + 0x70u), r0);
    _cfg_wr32((sp + 0x74u), r0);
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    _cfg_wr32((sp + 0x78u), s[1]);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = r1;
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
L_00225d58:;
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = 0x240u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00225d90; }
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r4) + ((r4 << 1u));
    r2 = (r6) + (0xa4u);
    r0 = (r0) + ((r1 << 4u));
    r1 = r5;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
L_00225d90:;
    r5 = (r5) + (0x30u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    r4 = (r4) + (0x1u);
    if (!Z) { goto L_00225c1c; }
L_00225da0:;
    sp = (sp) + (0xbcu);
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

// DECOMP_FUNC(0x0037670c, 520)
// 129 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0037670c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037670c");
extern "C" u32 __h18_lift_0037670c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r10 = 0x0u;
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r9, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_003767c8; }
L_00376734:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r9, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00376734; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_003767ac; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003767ac; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00376780; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r9, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00376780:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003767ac; }
L_00376788:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r9, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r9, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00376788; }
L_003767ac:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r9 + 0xcu), r10); }
L_003767c8:;
    r8 = _cfg_rd32((r9 + 0x34u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376860; }
    r4 = (r8) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00376824; }
L_003767e4:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376818; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376818:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003767e4; }
L_00376824:;
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r8 + 0xcu), r1);
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376848; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376848:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r9 + 0x34u), r10);
L_00376860:;
    { u32 _a = (r9 + 0x28u); u32 _wb = (r9 + 0x28u); r4 = _cfg_rd32(_a); r9 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r9 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376898; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376898:;
    r0 = (r9) - (0x10u);
    r12 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r12;
    r3 = (r9) - (0x18u);
    r2 = (r2) - (r0);
    r4 = (r12) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_003768dc; }
L_003768c0:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003768c0; }
L_003768dc:;
    r0 = _cfg_rd32((r3 + 0x8u));
    r4 = (r3) + (0x4u);
    _cfg_wr32((r3 + 0xcu), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376908; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376908:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x003a9660, 520)
// 125 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_003a9660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a9660");
extern "C" u32 __h18_lift_003a9660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = sp;
    r0 = (r0) + (0xc8u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = (r5) + (0xc8u);
    r0 = __h18_call_0039fe3c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    s[1] = _cfg_rd32((sp + 0x8u));
    r1 = 0x43a00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_003a984c; }
    r0 = s[0];
    r1 = (r1) | ((r1 << 10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_003a984c; }
    r7 = _cfg_rd32((r5 + 0x594u));
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x1u;
    r0 = (r5) + (0xc8u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r4 = 0x1u;
    r3 = 0x0u;
    r1 = 0x47cu;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = 0x47du;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = 0x47eu;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = 0x47fu;
    r2 = r3;
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x480u;
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = (r4) + (0x480u);
    r0 = (r5) + (0xc8u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a984c; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r8 = (r5) + (0x400u);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r8 = (r8) + (0x1a8u);
    if (Z || (N != V)) { goto L_003a97f4; }
L_003a97ac:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a97cc; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a97e8; }
L_003a97cc:;
    r0 = (r9) + (r4);
    r2 = 0x0u;
    r0 = (r8) + ((r0 << 5u));
    r1 = r4;
    r3 = _cfg_rd16s((r0 + 0x4u));
    r0 = r5;
    r0 = __h18_call_003aa014(r0, r1, r2, r3);
L_003a97e8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a97ac; }
L_003a97f4:;
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a9838; }
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a9838; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r8) + ((r0 << 5u));
    r4 = _cfg_rd16s((r0 + 0x4u));
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = r0;
    r3 = r4;
    r2 = 0x1u;
    r0 = r5;
    r0 = __h18_call_003aa014(r0, r1, r2, r3);
L_003a9838:;
    sp = (sp) + (0x14u);
    r1 = r7;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return __h18_call_0022d944(r0, r1, r2, r3);
L_003a984c:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x003cf454, 528)
// 128 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_003cf454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cf454");
extern "C" u32 __h18_lift_003cf454(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r6 = r1;
    r0 = 0x1u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r7 = 0x0u;
    r1 = (r1) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x40000u), N, Z);
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_003cf5dc; }
    r10 = 0x0u;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr32((sp + 0x10u), r10);
    r0 = _cfg_rd32((r6 + 0x20u));
    r1 = sp;
    r0 = __h18_call_0022ad74(r0, r1, r2, r3);
    r4 = 0x0u;
    r11 = 0x1u;
    r9 = sp;
L_003cf4bc:;
    r5 = (r9) + ((r4 << 1u));
    r0 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf4f8; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cf4f4; }
    r0 = _cfg_rd32((r0 + 0x28u));
    _cfg_logic_f((r0) & (0x600u), N, Z);
    if (!Z) { r0 = (((r0 << 21u)) >= 32u ? 0u : ((r0) << (((r0 << 21u)) & 31u))); }
    if (!Z) { (void)_cfg_sub_f(r11, (r0 >> 30u), N, Z, C, V); }
    if (!Z) { r7 = (r7) + (0x1u); }
    if (!Z) { goto L_003cf4f8; }
L_003cf4f4:;
    _cfg_wr16(r5, r10);
L_003cf4f8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003cf4bc; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cf5dc; }
    r3 = 0x3338a4u;
    r2 = 0x2u;
    r1 = 0x9u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x20u));
    r2 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_0022a76c(r0, r1, r2, r3);
    r3 = 0x32c90cu;
    r2 = 0x2u;
    r1 = r7;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = (r7) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x28u));
    r1 = 0x2u;
    r0 = (r9) + ((r0 << 1u));
    r2 = (r2) + (0x100u);
    _cfg_wr16((r2 + 0x4cu), r1);
    r2 = _cfg_rd32((r6 + 0x28u));
    r1 = _cfg_rd16(r0);
    r2 = (r2) + (0x100u);
    _cfg_wr16((r2 + 0x4eu), r1);
    r1 = _cfg_rd32(r6);
    r1 = (r1) | (0x8000u);
    _cfg_wr32(r6, r1);
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = 0x4u;
    r2 = 0x0u;
    r1 = (((r1 << 23u)) >= 32u ? 0u : ((r1) << (((r1 << 23u)) & 31u)));
    (void)_cfg_sub_f(r0, (r1 >> 28u), N, Z, C, V);
    if (!Z) { goto L_003cf5b8; }
    r1 = 0xfu;
    r0 = r8;
    r0 = __h18_call_0024c828(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cf5c4;
L_003cf5b8:;
    r1 = 0x2u;
    r0 = r8;
    r0 = __h18_call_0024c828(r0, r1, r2, r3);
L_003cf5c4:;
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_00229ca4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cf648;
L_003cf5dc:;
    r1 = _cfg_rd32((r6 + 0x20u));
    r2 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_0022a76c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x30u), N, Z);
    if (!Z) { goto L_003cf614; }
    r0 = 0x439ca8u;
    r3 = 0x0u;
    r1 = _cfg_rd16((r6 + 0x2cu));
    r2 = r3;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227ca8(r0, r1, r2, r3);
L_003cf614:;
    r1 = _cfg_rd32((r6 + 0x28u));
    r0 = 0xfu;
    r3 = 0x434278u;
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4cu), r0);
    r2 = _cfg_rd32(r8);
    r0 = (r0) + (0x3b8u);
    r3 = _cfg_rd32((r3 + 0x4u));
    r1 = 0x13u;
    r2 = _cfg_rd32((r2 + 0x84u));
    r0 = (r2) * (r0);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
L_003cf648:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x00140b2c, 532)
// 125 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_00140b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00140b2c");
extern "C" u32 __h18_lift_00140b2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r1; _cfg_logic_f(r6, N, Z);
    sp = (sp) - (0x30u);
    r4 = r0;
    if (Z) { goto L_00140bb0; }
    r0 = __h18_call_00145774(r0, r1, r2, r3);
L_00140b44:;
    r5 = r0;
    r0 = __h18_call_00144ea0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x294u), s[0]);
    r0 = _cfg_rd32((r4 + 0x260u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140b74; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_00140b74:;
    r1 = _cfg_rd32((r5 + 0x34u));
    s[0] = 0x3c8efa35u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r7 = 0x1u;
    r8 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32((r0 + 0x8u), r1);
    s[1] = _cfg_rd32((r5 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x10u), s[0]);
    if (!Z) { goto L_00140bdc; }
    goto L_00140bc4;
L_00140bb0:;
    /* nop/hint */
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00140b44;
L_00140bc4:;
    /* nop/hint */
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x260u)); }
    if (Z) { _cfg_wr8((r0 + 0x8u), r8); }
    if (Z) { goto L_00140be4; }
L_00140bdc:;
    r0 = _cfg_rd32((r4 + 0x260u));
    _cfg_wr8((r0 + 0x8u), r7);
L_00140be4:;
    r0 = (r5) + (0x4u);
    r7 = 0x472140u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x68u), r1);
    _cfg_wr32((r4 + 0x78u), r2);
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x88u), r0);
    r4 = _cfg_rd32((r4 + 0x258u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140c40; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00140c24:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00140c34; }
    r0 = r4;
    goto L_00140c44;
L_00140c34:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00140c24; }
L_00140c40:;
    r0 = r8;
L_00140c44:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = (r5) + (0x10u);
    r4 = (r0) + (0x8u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r5) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00140cd8; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00140cd8; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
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
    r0 = 0x476634u;
    r0 = r0;
L_00140cd8:;
    r1 = 0x4efd6cu;
    r0 = sp;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x1u));
    r1 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x464b9cu;
    if (!Z) { s[0] = 0xbf800000u; }
    if (!Z) { _cfg_wr32((sp + 0x28u), s[0]); }
    r0 = _cfg_rd32((r0 + (r6 << 2u)));
    r4 = (r0) + (0x4cu);
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x3cu), r0);
    sp = (sp) + (0x30u);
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

// DECOMP_FUNC(0x001e0138, 532)
// 130 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001e0138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e0138");
extern "C" u32 __h18_lift_001e0138(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_001e0338; }
    r0 = _cfg_rd8((r4 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e0338; }
    r0 = _cfg_rd8((r4 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e0180; }
    r0 = r4;
    r0 = __h18_call_001a7898(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x15u), r0);
L_001e0180:;
    r6 = 0x44ea00u;
    r1 = 0x1u;
    r0 = 0x5u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e01d8; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001e01d8:;
    r5 = _cfg_rd32(r6);
    s[0] = 0x0u;
    r0 = 0x6u;
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x26cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e0228; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001e0228:;
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = 0x437f0000u;
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    s[1] = static_cast<u32>(_cfg_f32(s[4]));
    s[2] = static_cast<u32>(_cfg_f32(s[5]));
    s[3] = static_cast<u32>(_cfg_f32(s[6]));
    r0 = s[0];
    r3 = s[1];
    r1 = s[2];
    r2 = s[3];
    r0 = (r3) + ((r0 << 8u));
    r3 = (r4) + (0x18u);
    r0 = (r1) + ((r0 << 8u));
    r1 = 0x0u;
    r0 = (r2) + ((r0 << 8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    s[2] = _cfg_rd32((r4 + 0x40u));
    r0 = (r4) + (0x24u);
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = s[2];
    r0 = __h18_call_0033e394(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_001e02dc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e02dc:;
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
    if (Z) { goto L_001e0320; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001e0320:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_001e0338:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024d7d0, 532)
// 129 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0024d7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024d7d0");
extern "C" u32 __h18_lift_0024d7d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    s[5] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(sp, s[2]);
    _cfg_wr32((sp + 0x4u), s[2]);
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[4] = 0x0u;
    r4 = r0;
    _cfg_wr32((sp + 0x8u), s[4]);
    r0 = (sp) + (0x18u);
    _cfg_wr32((sp + 0xcu), s[2]);
    s[2] = s[4];
    _cfg_wr32((sp + 0x10u), s[5]);
    _cfg_wr32((sp + 0x14u), s[4]);
    _cfg_wr32((sp + 0x20u), s[4]);
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    r0 = 0x47800000u;
    r3 = r2;
    lr = 0x0u;
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[3])));
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { s[1] = 0x47800000u; }
    if (N != V) { goto L_0024d854; }
L_0024d844:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0024d844; }
L_0024d854:;
    s[1] = static_cast<u32>(_cfg_f32(s[4]));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = ((r0) & 0xFFFFu);
    r6 = (r0) & (0xffu);
    r1 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r1) & 0xFFFFu);
    r5 = s[1];
    s[1] = r0;
    r0 = 0x407fc0u;
    r5 = ((r5) & 0xFFFFu);
    r7 = (r5) & (0xffu);
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r1;
    r1 = (r1) & (0xffu);
    r1 = (r0) + ((r1 << 4u));
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r5;
    r5 = (r0) + ((r6 << 4u));
    s[3] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    s[7] = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + ((r7 << 4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32(r5);
    r5 = (r5) + (0x8u);
    { u32 _b = r5;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    s[1] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r1;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[9])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[12])));
    _cfg_wr32((r4 + 0xcu), lr);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[13])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[14])));
    _cfg_wr32((r4 + 0x1cu), lr);
    r0 = 0x3f800000u;
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = r4;
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    s[9] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[2]);
    s[11] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    _cfg_wr32((r4 + 0x2cu), lr);
    _cfg_wr32((r4 + 0x30u), lr);
    _cfg_wr32((r4 + 0x34u), lr);
    _cfg_wr32((r4 + 0x3cu), r0);
    s[1] = s[4];
    s[2] = s[10];
    _cfg_wr32((r4 + 0x38u), lr);
    _cfg_wr32(r4, s[8]);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[10]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x10u), s[11]);
    r2 = r1;
    r3 = (r4) + (0x24u);
    r1 = sp;
    r0 = r2;
    _cfg_wr32((r4 + 0x4u), s[2]);
    _cfg_wr32((r4 + 0x18u), s[3]);
    _cfg_wr32((r4 + 0x8u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[9]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r0 = __h18_call_00256ed8(r0, r1, r2, r3);
    r1 = r4;
    r2 = (sp) + (0xcu);
    r0 = r1;
    r0 = __h18_call_002a37a4(r0, r1, r2, r3);
    r2 = r4;
    r1 = (sp) + (0x18u);
    r0 = r2;
    r0 = __h18_call_002a3788(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cf8a8, 532)
// 131 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002cf8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf8a8");
extern "C" u32 __h18_lift_002cf8a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = 0x0u;
    r6 = r0;
    r10 = r4;
L_002cf8c0:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x608u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cf8dc; }
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x608u), r10); }
L_002cf8dc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_002cf8c0; }
L_002cf8e8:;
    r8 = 0x0u;
    r4 = r8;
L_002cf8f0:;
    r5 = (r6) + ((r4 << 2u));
    r7 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x608u));
    r7 = (r7) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cfa04; }
    r1 = _cfg_rd32((r5 + 0x60cu));
    r9 = (r5) + (0x400u);
    r9 = (r9) + (0x20cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cf950; }
    r0 = __h18_call_001eb70c(r0, r1, r2, r3);
    s[16] = s[0];
    r0 = _cfg_rd32((r5 + 0x60cu));
    r0 = __h18_call_001eb70c(r0, r1, r2, r3);
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002cf950; }
    r5 = (r5) + (0x400u);
    r5 = (r5) + (0x208u);
    r8 = 0x1u;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(r7, r1);
    _cfg_wr32(r9, r0);
L_002cf950:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_002cf8f0; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cf8e8; }
    r8 = 0x44ea00u;
    s[0] = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r8);
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002cf9b8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002cf9b8:;
    r0 = _cfg_rd8((r6 + 0x5f2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r7 = (r6) + (0x400u); }
    if (Z) { goto L_002cfa28; }
L_002cf9cc:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x608u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002cf9f4; }
    r1 = (r7) + (0x338u);
    r0 = _cfg_rd32((r5 + 0x608u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_001dbb54(r0, r1, r2, r3);
L_002cf9f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_002cf9cc; }
    goto L_002cfa50;
L_002cfa04:;
    r1 = _cfg_rd32((r5 + 0x60cu));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x20cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cf950; }
    _cfg_wr32((r5 + 0x608u), r1);
    r8 = 0x1u;
    _cfg_wr32(r0, r10);
    goto L_002cf950;
L_002cfa28:;
    r0 = _cfg_rd32((r6 + 0x630u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002cfa50; }
    r1 = (r6) + (0x400u);
    r0 = _cfg_rd32((r6 + 0x630u));
    s[0] = _cfg_rd32((r1 + 0x338u));
    s[1] = _cfg_rd32((r1 + 0x33cu));
    r0 = __h18_call_001dbb54(r0, r1, r2, r3);
L_002cfa50:;
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002cfa94; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002cfa94:;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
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

// DECOMP_FUNC(0x00363878, 532)
// 129 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00363878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363878");
extern "C" u32 __h18_lift_00363878(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x40u), s[1]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    r0 = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    r0 = _cfg_rd8((r1 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x15555cu; }
    if (Z) { goto L_003638c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x151404u; }
    if (!Z) { goto L_003638c8; }
L_003638c4:;
    _cfg_wr32((r4 + 0x4cu), r1);
L_003638c8:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
    r0 = _cfg_rd32(r4);
    r5 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r5 = _cfg_rd32((r6 + 0x18u));
    r9 = r0;
    { u32 _a = (r4 + 0x68u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r10 = 0x0u;
    r1 = (r1) - (r0);
    (void)_cfg_sub_f(r5, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_00363928; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x6cu), r0);
    goto L_00363968;
L_00363928:;
    r0 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_0036395c; }
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363954; }
    r0 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00363978; }
L_00363954:;
    r0 = _cfg_rd32((r4 + 0x70u));
    r5 = (r0) & ~(0xc0000000u);
L_0036395c:;
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x6cu), r0);
L_00363968:;
    r0 = _cfg_rd8((r4 + 0x59u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00363a74; }
    goto L_00363a14;
L_00363978:;
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x68u);
    r8 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_003639d8; }
L_003639ac:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_003639ac; }
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = _cfg_rd32((r4 + 0x68u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r8, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_003639d8:;
    r1 = _cfg_rd32((r4 + 0x68u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003639f4; }
    r0 = _cfg_rd32((r4 + 0x64u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003639f4:;
    r0 = (r7) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x68u), r7);
    r0 = _cfg_rd32((r4 + 0x70u));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r5);
    _cfg_wr32((r4 + 0x70u), r0);
    goto L_0036395c;
L_00363a14:;
    r1 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { goto L_00363a74; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r10);
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363a74; }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r1 = r0;
    r0 = r5;
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5cu), r0);
    r0 = r4;
    r0 = __h18_call_00153be8(r0, r1, r2, r3);
L_00363a74:;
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

// DECOMP_FUNC(0x0012acdc, 536)
// 132 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0012acdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012acdc");
extern "C" u32 __h18_lift_0012acdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = r2;
    r6 = r3;
    if (Z) { goto L_0012ad08; }
    r0 = _cfg_rd32(r1);
    r2 = 0x40000222u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r5 = r1; }
    if (Z) { goto L_0012ad0c; }
L_0012ad08:;
    r5 = 0x0u;
L_0012ad0c:;
    r0 = _cfg_rd32(r6);
    r2 = 0x4u;
    r1 = 0x188u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_0012ad74; }
    r1 = r6;
    r3 = r7;
    r2 = r5;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x148u), r1);
    r1 = 0x420ca8u;
    r5 = (r5) + (0xdcu);
    r8 = (r0) + (0x17cu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x170u), r10);
    _cfg_wr32((r0 + 0x174u), r10);
    _cfg_wr32((r0 + 0x178u), r10);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r7 = r0;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_0012ad74:;
    r1 = r6;
    r0 = _cfg_rd32(r7);
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012aee4; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_0012adc0; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012aee4; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012aee4; }
L_0012adc0:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012aee4; }
    r0 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    r3 = (r0) - (r3);
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012aec0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0 << 1u); }
    if (Z) { r6 = 0x1u; }
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_0012aec0; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ae1c; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012ae24; }
L_0012ae1c:;
    r1 = r10;
    goto L_0012aed8;
L_0012ae24:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r6 << 2u);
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
    if (Z) { goto L_0012ae84; }
L_0012ae58:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012ae58; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0012ae84:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012aea0; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012aea0:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = r11;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_0012aec0:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0012aed8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012aee4:;
    r0 = r7;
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

// DECOMP_FUNC(0x0012daac, 536)
// 131 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0012daac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012daac");
extern "C" u32 __h18_lift_0012daac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r2;
    r5 = r3;
    if (Z) { goto L_0012dad8; }
    r0 = _cfg_rd32(r1);
    r2 = 0x40000042u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r7 = r1; }
    if (Z) { goto L_0012dadc; }
L_0012dad8:;
    r7 = 0x0u;
L_0012dadc:;
    r0 = _cfg_rd32(r5);
    r2 = 0x4u;
    r1 = 0x16cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { goto L_0012db40; }
    r1 = r5;
    r3 = r6;
    r2 = r7;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x4213c4u;
    s[0] = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x148u), r10);
    _cfg_wr32((r0 + 0x14cu), r10);
    _cfg_wr32((r0 + 0x150u), r10);
    _cfg_wr32((r0 + 0x154u), r10);
    _cfg_wr32((r0 + 0x158u), s[0]);
    _cfg_wr32((r0 + 0x15cu), s[0]);
    _cfg_wr32((r0 + 0x160u), s[0]);
    _cfg_wr32((r0 + 0x164u), r10);
    _cfg_wr32((r0 + 0x168u), r10);
L_0012db40:;
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012dcb0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = r7;
    r1 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    if (Z) { goto L_0012db90; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012dcb0; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012dcb0; }
L_0012db90:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012dcb0; }
    r2 = _cfg_rd32((r4 + 0x18u));
    { u32 _a = (r4 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r11 = 0x1u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012dc8c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0 << 1u); }
    if (Z) { r6 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_0012dc8c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012dbec; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    r11 = r8;
    if (Z) { goto L_0012dbf4; }
L_0012dbec:;
    r11 = r10;
    goto L_0012dca4;
L_0012dbf4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r6 << 2u);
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
    if (Z) { goto L_0012dc54; }
L_0012dc28:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012dc28; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0012dc54:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012dc70; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012dc70:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_0012dc8c:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0012dca4:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012dcb0:;
    r0 = r7;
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

// DECOMP_FUNC(0x0024f248, 536)
// 129 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0024f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f248");
extern "C" u32 __h18_lift_0024f248(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x447a78u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r2 = 0x65u;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    r3 = _cfg_rd32(r3);
    r2 = (r1) * (r2);
    r12 = 0x4474f4u;
    _cfg_wr8((r3 + 0x17u), r0);
    r0 = 0x447a78u;
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r2 << 2u));
    r4 = (r2) + (0x100u);
    if (!Z) { r0 = _cfg_rd8((r4 + 0xd0u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0024f29c; }
    r6 = _cfg_rd32(r12);
    r0 = _cfg_rd32((r2 + 0x1f0u));
    r6 = _cfg_rd32((r6 + 0xacu));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { _cfg_wr8((r3 + 0x17u), r5); }
L_0024f29c:;
    r0 = _cfg_rd8((r3 + 0x17u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f3d0; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0024f448; }
    r0 = _cfg_rd8((r4 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f444; }
    r0 = _cfg_rd32((r2 + 0x1d4u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_0024f444; }
    r1 = _cfg_rd32((r2 + 0x1e4u));
    r6 = 0x10001ffu;
    r0 = 0x49f91cu;
    s[0] = 0x3eaaaaabu;
    (void)_cfg_sub_f(r1, 0x22u, N, Z, C, V);
    r3 = 0x7u;
    if (N != V) { goto L_0024f2fc; }
    _cfg_wr32((r2 + 0x1d4u), r3);
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0024f3c8; }
    goto L_0024f384;
L_0024f2fc:;
    r1 = _cfg_rd32((r2 + 0x1f0u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { _cfg_wr32((r2 + 0x1d4u), r0); }
    if (Z) { goto L_0024f3b8; }
    (void)_cfg_add_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xbu; }
    if (Z) { goto L_0024f37c; }
    (void)_cfg_add_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_0024f37c; }
    r1 = _cfg_rd32((r2 + 0x35cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f3a4; }
    _cfg_wr32((r2 + 0x1d4u), r3);
    r1 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f354; }
    r1 = _cfg_rd32(r12);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024f3c8; }
L_0024f354:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { goto L_0024f384; }
L_0024f360:;
    r0 = (r2) + (0x22cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r6;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0024f3c8;
L_0024f37c:;
    _cfg_wr32((r2 + 0x1d4u), r0);
    goto L_0024f360;
L_0024f384:;
    r0 = (r2) + (0x22cu);
    r0 = __h18_call_003e108c(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0024f3c8;
L_0024f3a4:;
    r1 = 0xfu;
    _cfg_wr32((r2 + 0x1d4u), r1);
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0024f3c8; }
L_0024f3b8:;
    r1 = (r2) + (0x22cu);
    r0 = r6;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_0024f3c8:;
    _cfg_wr16((r4 + 0xfcu), r5);
    goto L_0024f444;
L_0024f3d0:;
    r1 = 0x0u;
    r12 = 0x80u;
    r4 = 0x6u;
L_0024f3dc:;
    r0 = 0x65u;
    r0 = (r1) * (r0);
    r2 = (r3) + ((r0 << 2u));
    r0 = _cfg_rd8((r2 + 0x1d0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r2 + 0x1e4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V); }
    if (Z) { goto L_0024f438; }
    (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V); }
    if (Z) { goto L_0024f438; }
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V); }
    if (Z) { goto L_0024f438; }
    r0 = _cfg_rd32((r2 + 0x1d4u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_0024f434; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    if (!Z) { goto L_0024f438; }
L_0024f434:;
    _cfg_wr32((r2 + 0x1d4u), r4);
L_0024f438:;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0024f3dc; }
L_0024f444:;
    r0 = 0x1u;
L_0024f448:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012f0ec, 544)
// 135 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0012f0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f0ec");
extern "C" u32 __h18_lift_0012f0ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r3;
    r8 = r2;
    r5 = r1;
    r0 = _cfg_rd32(r3);
    r2 = 0x4u;
    r1 = 0x4cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    r11 = 0x1u;
    if (Z) { goto L_0012f18c; }
    r1 = 0x421510u;
    _cfg_wr32((r0 + 0x8u), r5);
    r7 = (r0) + (0x3cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x14u), r10);
    _cfg_wr32((r0 + 0x18u), r10);
    _cfg_wr32((r0 + 0x1cu), r10);
    r2 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x28u), r10);
    _cfg_wr8((r0 + 0x2cu), r11);
    _cfg_wr8((r0 + 0x30u), r11);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x34u), r10);
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r0 + 0xcu), r10);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    if (Z) { goto L_0012f18c; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = (r1) & (0x1u);
    _cfg_wr8((r0 + 0x30u), r2);
L_0012f18c:;
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f300; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f1d8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012f300; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012f300; }
L_0012f1d8:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012f300; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r3 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = 0x1u;
    r3 = (r2) - (r3);
    r2 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r2, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012f2dc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
    if (!Z) { r6 = (((r2 << 1u)) >= 32u ? 0u : ((r6) << (((r2 << 1u)) & 31u))); }
    r1 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (N == V) { goto L_0012f2dc; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f238; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012f240; }
L_0012f238:;
    r0 = r10;
    goto L_0012f2f4;
L_0012f240:;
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
    if (Z) { goto L_0012f2a0; }
L_0012f274:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012f274; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r9, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_0012f2a0:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f2bc; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012f2bc:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = r11;
L_0012f2dc:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r5); }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r1);
L_0012f2f4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012f300:;
    r0 = r7;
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

// DECOMP_FUNC(0x002b646c, 544)
// 131 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_002b646c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b646c");
extern "C" u32 __h18_lift_002b646c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0x6u;
    r2 = 0x18u;
    r1 = 0x127eccu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x90u), r1);
    _cfg_wr8((r0 + 0x91u), r1);
    _cfg_wr8((r0 + 0x92u), r1);
    r2 = r1;
    r10 = 0xc0u;
    r11 = 0xc8u;
    _cfg_wr8((r0 + 0x93u), r1);
L_002b64a0:;
    r3 = (r3) & ~(0xffu);
    r3 = (r3) | (r1);
    r3 = (r3) & ~(0xff000000u);
    r6 = (r1 << 16u);
    r3 = (r3) | ((r1 << 24u));
    r7 = (r1 << 8u);
    r6 = (r6) & (0xff0000u);
    r3 = (r3) & ~(0xff0000u);
    r9 = (r7) & (0xff00u);
    r3 = (r3) | (r6);
    r7 = (r8) & ~(0xffu);
    r8 = (r3) & ~(0xff00u);
    r3 = (r2) & (0xffu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0xeu; }
    if (!Z) { r3 = 0xfu; }
    r5 = (r5) & ~(0xff000000u);
    r5 = (r5) | ((r1 << 24u));
    r3 = (r3 << 16u);
    r5 = (r5) & ~(0xff0000u);
    r3 = (r3) & (0xff0000u);
    r6 = (r7) | (r1);
    r3 = (r3) | (r5);
    r7 = (r8) | (r9);
    r5 = (r3 << 8u);
    r8 = (r6) & ~(0xff00u);
    r5 = (r5 >> 24u);
    r6 = (r12) & ~(0xffu);
    r5 = (r5 << 8u);
    r12 = (r1 << 8u);
    r3 = (r3) & ~(0xff00u);
    r5 = (r5) & (0xff00u);
    r12 = (r12) & (0xff00u);
    r3 = (r3) | (r5);
    r12 = (r12) | (r8);
    r5 = (r3 << 16u);
    r3 = (r3) & ~(0xffu);
    r12 = (r12) & ~(0xff000000u);
    r5 = (r3) | ((r5 >> 24u));
    r12 = (r12) | ((r1 << 24u));
    r8 = (r1 << 16u);
    r3 = r1;
    r8 = (r8) & (0xff0000u);
    r12 = (r12) & ~(0xff0000u);
    r12 = (r12) | (r8);
    r6 = (r6) | (r3);
    if (Z) { r8 = 0xeu; }
    if (!Z) { r8 = 0xfu; }
    r6 = (r6) & ~(0xff000000u);
    r6 = (r6) | ((r8 << 24u));
    lr = (lr) & ~(0xffu);
    r8 = (r6 >> 24u);
    r6 = (r6) & ~(0xff0000u);
    r8 = (r8 << 16u);
    r8 = (r8) & (0xff0000u);
    r6 = (r6) | (r8);
    lr = (lr) | (r3);
    r8 = (r6 << 8u);
    r9 = (r1 << 8u);
    r8 = (r8 >> 24u);
    r6 = (r6) & ~(0xff00u);
    r8 = (r8 << 8u);
    r8 = (r8) & (0xff00u);
    r9 = (r9) & (0xff00u);
    lr = (lr) & ~(0xff00u);
    r6 = (r6) | (r8);
    lr = (lr) | (r9);
    r8 = (r3 << 16u);
    lr = (lr) & ~(0xff0000u);
    r8 = (r8) & (0xff0000u);
    lr = (lr) | (r8);
    r4 = (r4) & ~(0xffu);
    r8 = (r3 << 8u);
    r4 = (r4) | (r3);
    r8 = (r8) & (0xff00u);
    lr = (lr) & ~(0xff000000u);
    r4 = (r4) & ~(0xff00u);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    lr = (lr) | ((r1 << 24u));
    r3 = (r4) | (r8);
    if (!C) { switch (r2) { case 0u: goto L_002b6600; case 1u: goto L_002b660c; case 2u: goto L_002b6618; case 3u: goto L_002b6628; case 4u: goto L_002b6638; case 5u: goto L_002b6678; default: break; } }
    goto L_002b6648;
L_002b6600:;
    r3 = ((r3) & 0xFFFFu);
    r4 = (r10 << 16u);
    goto L_002b6644;
L_002b660c:;
    r3 = ((r3) & 0xFFFFu);
    r4 = (r11 << 16u);
    goto L_002b6644;
L_002b6618:;
    r4 = 0xd0u;
    r3 = ((r3) & 0xFFFFu);
    r3 = (r3) | ((r4 << 16u));
    goto L_002b6648;
L_002b6628:;
    r4 = 0xd8u;
    r3 = ((r3) & 0xFFFFu);
    r3 = (r3) | ((r4 << 16u));
    goto L_002b6648;
L_002b6638:;
    r4 = 0xf0u;
    r3 = ((r3) & 0xFFFFu);
    r4 = (r4 << 16u);
L_002b6644:;
    r3 = (r3) | (r4);
L_002b6648:;
    r4 = (r2) + ((r2 << 1u));
    r2 = (r2) + (0x1u);
    r4 = (r0) + ((r4 << 3u));
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    _cfg_wr32(r4, r7);
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), r12);
    _cfg_wr32((r4 + 0xcu), r6);
    _cfg_wr32((r4 + 0x10u), lr);
    _cfg_wr32((r4 + 0x14u), r3);
    if (!C) { goto L_002b64a0; }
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
L_002b6678:;
    r4 = 0xf8u;
    r3 = ((r3) & 0xFFFFu);
    r4 = (r4 << 16u);
    goto L_002b6644;
    return r0;
}

// DECOMP_FUNC(0x00262cb8, 548)
// 134 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00262cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262cb8");
extern "C" u32 __h18_lift_00262cb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = 0x446fe8u;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    sp = (sp) - (0xcu);
    s[27] = s[3];
    s[17] = s[1];
    s[18] = s[0];
    s[16] = s[2];
    s[26] = s[4];
    r2 = _cfg_rd32((r5 + 0x10u));
    r1 = _cfg_rd32((r5 + 0x24u));
    s[25] = s[5];
    s[24] = s[6];
    r2 = ((r2 << 3u)) - (r2);
    s[23] = s[7];
    r2 = (r2) + ((r2 << 1u));
    s[19] = s[8];
    r4 = (r1) + ((r2 << 3u));
    r1 = (r4) + (0xcu);
    r2 = (r4) + (0x8cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[12]);
    _cfg_wr32(_b + 4u, s[13]);
    _cfg_wr32(_b + 8u, s[14]);
    }
    s[12] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    r1 = (r4) + (0x5cu);
    s[20] = s[9];
    s[21] = s[10];
    s[22] = s[11];
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[13]) * _cfg_f32(s[1])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[14]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0x18u), s[12]);
    { u32 _b = r1;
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
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    r1 = 0x4u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[7]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[8]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[9]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[10]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[11]));
    s[0] = 0x3e800000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x94u), s[0]);
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[13])));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    _cfg_wr8((r4 + 0x5u), r1);
    _cfg_wr16((r4 + 0x6u), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x8u), r0);
    r2 = 0x3f666666u;
    r0 = s[0];
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x9u), r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_00262ec4; }
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[14])));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[11] = s[22];
    s[10] = s[21];
    if (N == V) { _cfg_wr8((r4 + 0x4u), r1); }
    if (N != V) { r0 = 0x2u; }
    s[9] = s[20];
    s[8] = s[19];
    s[7] = s[23];
    s[6] = s[24];
    s[5] = s[25];
    s[4] = s[26];
    s[3] = s[27];
    s[2] = s[16];
    s[1] = s[17];
    s[0] = s[18];
    if (N != V) { _cfg_wr8((r4 + 0x4u), r0); }
    r0 = _cfg_rd8s((r4 + 0x4u));
    r1 = sp;
    r0 = __h18_call_0026ea7c(r0, r1, r2, r3);
    s[8] = s[25];
    s[7] = s[26];
    s[6] = s[27];
    s[5] = s[16];
    s[4] = s[17];
    s[3] = s[18];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[19];
    s[7] = s[23];
    s[6] = s[24];
    s[5] = s[25];
    s[4] = s[26];
    s[3] = s[27];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x50u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[22];
    s[7] = s[21];
    s[6] = s[20];
    s[5] = s[19];
    s[4] = s[23];
    s[3] = s[24];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x54u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[16];
    s[7] = s[17];
    s[6] = s[18];
    s[5] = s[22];
    s[4] = s[21];
    s[3] = s[20];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x58u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x40u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x10u), r0);
L_00262ec4:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    sp += 48u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

extern "C" u32 __h18_call_0013bd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bd80"); // 0x0013bd80
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
// DECOMP_FUNC(0x001287b0, 552)
extern "C" u32 __h18_lift_001287b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001287b0");
extern "C" u32 __h18_lift_001287b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r8 = r1;
    r2 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r5 = r0;
    r3 = (r0) + (0x4cu);
    r1 = (r0) + (0x50u);
    r0 = _cfg_rd32(r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = r4;
    r1 = r8;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_0013bd80(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r7 = 0x139f84u;
    r6 = (r0) - (0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N == V) { s[16] = 0x0u; }
    if (N != V) { goto L_001289c4; }
L_00128804:;
    r0 = (r6) + ((r6 << 1u));
    r3 = _cfg_rd16s((r5 + 0x6u));
    r4 = (r8) + ((r0 << 1u));
    r2 = _cfg_rd16s((r5 + 0x4u));
    r0 = _cfg_rd16s(r4);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r7)(r0, r1, r2, r3);
    _cfg_wr16(r4, r0);
    _cfg_wr16((r5 + 0x8u), r0);
    r3 = _cfg_rd16s((r5 + 0x6u));
    r2 = _cfg_rd16s((r5 + 0x4u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r4 + 0x2u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r7)(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x2u), r0);
    _cfg_wr16((r5 + 0xau), r0);
    r3 = _cfg_rd16s((r5 + 0x6u));
    r2 = _cfg_rd16s((r5 + 0x4u));
    r1 = _cfg_rd16s((r5 + 0xcu));
    r0 = _cfg_rd16s((r4 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r7)(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x4u), r0);
    _cfg_wr16((r5 + 0xcu), r0);
    r0 = _cfg_rd8((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012889c; }
    r1 = _cfg_rd16(r4);
    r0 = _cfg_rd16((r5 + 0xeu));
    r0 = (r1) - (r0);
    _cfg_wr16(r4, r0);
    r1 = _cfg_rd16((r4 + 0x2u));
    r0 = _cfg_rd16((r5 + 0x10u));
    r0 = (r1) - (r0);
    _cfg_wr16((r4 + 0x2u), r0);
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = _cfg_rd16((r5 + 0x12u));
    r0 = (r1) - (r0);
    _cfg_wr16((r4 + 0x4u), r0);
L_0012889c:;
    r0 = _cfg_rd8((r5 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001289bc; }
    s[0] = _cfg_rd32((r5 + 0x18u));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r5 + 0x1cu)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0012894c; }
    s[0] = _cfg_rd32((r5 + 0x20u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = _cfg_rd32((r5 + 0x24u)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[0] = _cfg_rd32((r5 + 0x28u)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0012894c; }
    s[0] = _cfg_rd32((r5 + 0x2cu));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r5 + 0x30u)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0012894c; }
    s[0] = _cfg_rd32((r5 + 0x34u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = _cfg_rd32((r5 + 0x38u)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[0] = _cfg_rd32((r5 + 0x3cu)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0012894c; }
    s[0] = _cfg_rd32((r5 + 0x40u));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r5 + 0x44u)); }
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_001289bc; }
L_0012894c:;
    r0 = _cfg_rd16s(r4);
    r2 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0x2u));
    s[2] = r0;
    s[1] = r2;
    s[0] = r1;
    r3 = (sp) + (0x4u);
    r2 = sp;
    r1 = (r5) + (0x18u);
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
L_001289bc:;
    r6 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!N) { goto L_00128804; }
L_001289c4:;
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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


// DECOMP_FUNC(0x002364e8, 552)
// 133 ARM instructions through unconditional bx; 20 trailing data bytes.
extern "C" u32 __h18_lift_002364e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364e8");
extern "C" u32 __h18_lift_002364e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    s[2] = 0x4222f983u;
    s[3] = _cfg_rd32((r1 + 0x8u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x47800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = 0x0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    r3 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_00236568; }
L_00236558:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r3 = s[0];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_00236558; }
L_00236568:;
    r3 = s[1];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_00236584; }
L_00236574:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_00236574; }
L_00236584:;
    r3 = s[2];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_002365a0; }
L_00236590:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r3 = s[2];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_00236590; }
L_002365a0:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r3 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r3 = ((r3) & 0xFFFFu);
    r12 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r12 = ((r12) & 0xFFFFu);
    s[4] = r12;
    r7 = (r12) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r3;
    r12 = 0x407fc0u;
    r3 = (r3) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r1 = (r12) + ((r1 << 4u));
    r3 = (r12) + ((r3 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r12 = (r12) + ((r7 << 4u));
    s[8] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[7] = _cfg_rd32(r12);
    s[6] = _cfg_rd32((r12 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r3);
    r3 = (r3) + (0x8u);
    { u32 _b = r1;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    r12 = (r12) + (0x8u);
    r1 = (r0) + (0x24u);
    { u32 _b = r3;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    { u32 _b = r12;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[9] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32((-_cfg_f32(s[3])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[8]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    _cfg_wr32(r0, s[6]);
    s[0] = s[2];
    _cfg_wr32((r0 + 0x10u), s[7]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[2] = s[10];
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[10]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x18u), s[9]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0x1cu), r3);
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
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

// DECOMP_FUNC(0x00336704, 552)
// 136 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00336704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00336704");
extern "C" u32 __h18_lift_00336704(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x50u);
    r6 = r0;
    r12 = r1;
    s[0] = 0x0u;
    r7 = sp;
    r5 = 0x0u;
    r2 = 0x5u;
    r1 = (sp) - (0x8u);
    r0 = (sp) - (0x4u);
    r3 = (~(0x0u));
L_00336730:;
    _cfg_wr16((r1 + 0x8u), r3);
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = (r0) + (0x10u);
    _cfg_wr16((r1 + 0x10u), r3);
    r1 = (r1 + 0x10u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32(r0, s[0]);
    if (!Z) { goto L_00336730; }
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r4 = (r6) + (0x1c00u); }
    if (!Z) { r2 = 0x4u; }
    if (!Z) { r4 = (r4) + (0x298u); }
    if (Z) { goto L_0033691c; }
L_00336760:;
    r12 = _cfg_rd32(r4);
    r0 = (r2) + ((r2 << 2u));
    r0 = (r0) + ((r2 << 6u));
    r0 = (r12) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_00336838; }
    r1 = (r1) & (0x10u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_003367f0; }
L_0033678c:;
    r8 = (r7) + ((r1 << 3u));
    r3 = _cfg_rd16s(r8);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003367b8; }
L_0033679c:;
    r3 = _cfg_rd16((r0 + 0x62u));
    r1 = (r7) + ((r1 << 3u));
    r5 = (r5) + (0x1u);
    _cfg_wr16(r1, r3);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r8 + 0x4u), r0);
    goto L_00336838;
L_003367b8:;
    r8 = (r3) + ((r3 << 2u));
    r3 = (r8) + ((r3 << 6u));
    r3 = (r12) + ((r3 << 2u));
    r8 = _cfg_rd32((r3 + 0x50u));
    _cfg_logic_f((r8) & (0x10u), N, Z);
    if (Z) { goto L_003367e0; }
    r3 = _cfg_rd32((r3 + 0xfcu));
    r8 = _cfg_rd32((r0 + 0xfcu));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (Z) { goto L_00336838; }
L_003367e0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (N != V) { goto L_0033678c; }
    goto L_00336838;
L_003367f0:;
    r8 = (r7) + ((r1 << 3u));
    r3 = _cfg_rd16s(r8);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033679c; }
    r8 = (r3) + ((r3 << 2u));
    r3 = (r8) + ((r3 << 6u));
    r3 = (r12) + ((r3 << 2u));
    r8 = _cfg_rd32((r3 + 0x50u));
    _cfg_logic_f((r8) & (0x10u), N, Z);
    if (!Z) { goto L_0033682c; }
    s[0] = _cfg_rd32((r3 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x14u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00336838; }
L_0033682c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (N != V) { goto L_003367f0; }
L_00336838:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00336760; }
    r3 = 0x32c934u;
    r2 = 0x8u;
    r1 = r5;
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r2 = 0x4u;
L_0033685c:;
    r12 = _cfg_rd32(r4);
    r0 = (r2) + ((r2 << 2u));
    r0 = (r0) + ((r2 << 6u));
    r1 = (r12) + ((r0 << 2u));
    r8 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r8) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r8) & (0x80u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00336904; }
L_00336880:;
    r3 = (r7) + ((r0 << 3u));
    r3 = _cfg_rd16s(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003368f8; }
    r9 = _cfg_rd16s((r1 + 0x62u));
    (void)_cfg_sub_f(r9, r3, N, Z, C, V);
    if (!Z) { goto L_003368a4; }
L_0033689c:;
    _cfg_wr8((r1 + 0x44u), r0);
    goto L_00336904;
L_003368a4:;
    r10 = (r3) + ((r3 << 2u));
    r3 = (r10) + ((r3 << 6u));
    _cfg_logic_f((r8) & (0x10u), N, Z);
    r3 = (r12) + ((r3 << 2u));
    r9 = _cfg_rd32((r3 + 0x50u));
    r9 = (r9) & (0x10u);
    if (Z) { goto L_003368dc; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003368f8; }
    r3 = _cfg_rd32((r3 + 0xfcu));
    r9 = _cfg_rd32((r1 + 0xfcu));
    (void)_cfg_sub_f(r3, r9, N, Z, C, V);
    if (Z) { goto L_0033689c; }
    goto L_003368f8;
L_003368dc:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003368f8; }
    s[0] = _cfg_rd32((r3 + 0x14u));
    s[1] = _cfg_rd32((r1 + 0x14u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0033689c; }
L_003368f8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_00336880; }
L_00336904:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033685c; }
    r6 = (r6) + (0x1c00u);
    r6 = (r6) + (0x29cu);
    _cfg_wr8(r6, r5);
L_0033691c:;
    sp = (sp) + (0x50u);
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

// DECOMP_FUNC(0x0010bb08, 556)
// 134 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0010bb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010bb08");
extern "C" u32 __h18_lift_0010bb08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x1cu);
    r8 = 0x464af0u;
    r1 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bd18; }
    r1 = _cfg_rd32((r8 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010bd18; }
    r6 = (r8) + (0x80u);
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010bd18; }
    r1 = _cfg_rd8((r8 + 0x4u));
    r4 = 0x1u;
    _cfg_wr32((r8 + 0x58u), r0);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((sp + 0xcu), r7);
    _cfg_wr8((sp + 0x18u), r7);
    r3 = _cfg_rd32((r8 + 0x58u));
    r1 = 0x1u;
    _cfg_wr8((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32(sp, r3);
    r3 = (r5) | (0x2000000u);
    _cfg_wr32((sp + 0x8u), r3);
    _cfg_wr8((sp + 0x11u), r4);
    s[0] = _cfg_rd32((r8 + 0x4cu));
    s[1] = _cfg_rd32((r8 + 0x5cu));
    s[2] = _cfg_rd32((r8 + 0x50u));
    r2 = r0;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    r0 = sp;
    r1 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = __h18_call_001204a4(r0, r1, r2, r3);
    r4 = r7;
    _cfg_wr32((r8 + 0x80u), r0);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x464b70u;
    r2 = r4;
    r0 = __h18_call_002bd688(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_0011f7d8(r0, r1, r2, r3);
    r9 = 0x4dae60u;
    r7 = r0;
    r2 = _cfg_rd32((r9 + 0x4u));
    { u32 _a = (r9 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010bcc0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (((r0 << 1u)) >= 32u ? 0u : ((r4) << (((r0 << 1u)) & 31u))); }
    if (Z) { r4 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { goto L_0010bcc0; }
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bcd8; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0010bcd8; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r4 << 2u)) >= 32u ? 0u : ((r1) << (((r4 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r9) + (0x4u);
    r5 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r5; }
    if (Z) { goto L_0010bc88; }
L_0010bc5c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0010bc5c; }
    r0 = _cfg_rd32((r9 + 0x8u));
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = (r0) - (r1);
    r6 = _cfg_asr32(r6, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_0010bc88:;
    r1 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bca4; }
    r0 = _cfg_rd32(r9);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0010bca4:;
    r0 = (r5) + ((r6 << 2u));
    _cfg_wr32((r9 + 0x8u), r0);
    _cfg_wr32((r9 + 0x4u), r5);
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    _cfg_wr32((r9 + 0xcu), r0);
L_0010bcc0:;
    r0 = _cfg_rd32((r9 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r7); }
    r0 = _cfg_rd32((r9 + 0x8u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r9 + 0x8u), r0);
L_0010bcd8:;
    r0 = 0x472950u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bcf4; }
    r1 = _cfg_rd32((r9 + 0x4u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x4u), r1);
L_0010bcf4:;
    r0 = 0x472958u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010bd10; }
    r0 = _cfg_rd32((r9 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
L_0010bd10:;
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x2u), r0);
L_0010bd18:;
    sp = (sp) + (0x1cu);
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

// DECOMP_FUNC(0x0024c1cc, 556)
// 134 ARM instructions through unconditional bx; 20 trailing data bytes.
extern "C" u32 __h18_lift_0024c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c1cc");
extern "C" u32 __h18_lift_0024c1cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = 0x4222f983u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = 0x0u;
    r1 = 0x47800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[4] = _cfg_rd32((r0 + 0xcu));
    s[5] = _cfg_rd32((r0 + 0x1cu));
    s[6] = _cfg_rd32((r0 + 0x2cu));
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    r2 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_0024c254; }
L_0024c244:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0024c244; }
L_0024c254:;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_0024c270; }
L_0024c260:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0024c260; }
L_0024c270:;
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_0024c28c; }
L_0024c27c:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0024c27c; }
L_0024c28c:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = ((r2) & 0xFFFFu);
    s[7] = r2;
    r2 = (r2) & (0xffu);
    r3 = s[3];
    s[3] = r1;
    s[8] = _cfg_u32(static_cast<float>(s[7]));
    r1 = (r1) & (0xffu);
    r3 = ((r3) & 0xFFFFu);
    s[7] = r3;
    r6 = (r3) & (0xffu);
    r3 = 0x407fc0u;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r1 = (r3) + ((r1 << 4u));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    r2 = (r3) + ((r2 << 4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[8]));
    s[10] = _cfg_rd32((r1 + 0x4u));
    r3 = (r3) + ((r6 << 4u));
    s[8] = _cfg_rd32((r2 + 0x4u));
    s[11] = _cfg_rd32(r3);
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    s[9] = _cfg_rd32((r3 + 0x4u));
    r3 = (r3) + (0x8u);
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    { u32 _b = r2;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[12])));
    { u32 _b = r3;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[3]) * _cfg_f32(s[13])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[14])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[15])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[11] = _cfg_u32((-_cfg_f32(s[11]))); }
    s[12] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[9]));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[14] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[1] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[11]));
    s[13] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[11]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[8]));
    _cfg_wr32((r0 + 0x20u), s[2]);
    s[8] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    _cfg_wr32(r0, s[9]);
    s[7] = s[1];
    s[2] = s[13];
    _cfg_wr32((r0 + 0x10u), s[11]);
    _cfg_wr32((r0 + 0x24u), s[14]);
    _cfg_wr32((r0 + 0x28u), s[8]);
    s[7] = _cfg_u32((-_cfg_f32(s[7])) + (_cfg_f32(s[12]) * _cfg_f32(s[0])));
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[13]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x4u), s[7]);
    _cfg_wr32((r0 + 0x18u), s[12]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[3]);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0xcu), s[4]);
    _cfg_wr32((r0 + 0x1cu), s[5]);
    _cfg_wr32((r0 + 0x2cu), s[6]);
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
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

// DECOMP_FUNC(0x00154dfc, 564)
// 139 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00154dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00154dfc");
extern "C" u32 __h18_lift_00154dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd8((r0 + 0x15u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015501c; }
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00154e64; }
    r0 = _cfg_rd32((r5 + 0x8u));
    s[16] = _cfg_rd32((r5 + 0x28u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00154e58; }
L_00154e38:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_002bd46c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00154e38; }
L_00154e58:;
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (r0) & ~(0x4u);
    _cfg_wr16((r5 + 0x20u), r0);
L_00154e64:;
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00154ebc; }
    r0 = 0x4ea168u;
    s[16] = _cfg_rd32((r5 + 0x24u));
    r0 = __h18_call_00158db8(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00154eb0; }
L_00154e90:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    if (!Z) { r0 = __h18_call_00147288(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00154e90; }
L_00154eb0:;
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (r0) & ~(0x40u);
    _cfg_wr16((r5 + 0x20u), r0);
L_00154ebc:;
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00154edc; }
    r0 = r5;
    r0 = __h18_call_00157460(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (r0) & ~(0x8u);
    _cfg_wr16((r5 + 0x20u), r0);
L_00154edc:;
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00154f64; }
    s[0] = _cfg_rd32((r5 + 0x38u));
    r0 = __h18_call_0015712c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00154f58; }
L_00154f04:;
    r6 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00154f48; }
    (void)_cfg_sub_f(r7, 0x3e80u, N, Z, C, V);
    if (!C) { goto L_00154f30; }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0015a2ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00154f48;
L_00154f30:;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0015a2ec(r0, r1, r2, r3);
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0015632c(r0, r1, r2, r3);
L_00154f48:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00154f04; }
L_00154f58:;
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr16((r5 + 0x20u), r0);
L_00154f64:;
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0015501c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x4ea168u; }
    if (!Z && (N == V)) { s[16] = 0x0u; }
    if (Z || (N != V)) { goto L_00155010; }
L_00154f88:;
    r6 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155000; }
    r0 = _cfg_rd8((r5 + 0x22u));
    r0 = (r8) + ((r0 << 2u));
    r7 = _cfg_rd32((r0 + 0x84u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r5 + 0x3cu)); }
    if (!Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (!Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (C && !Z) { goto L_00154fcc; }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0015630c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00155000;
L_00154fcc:;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0015630c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd8((r5 + 0x22u));
    s[0] = _cfg_rd32((r5 + 0x3cu));
    r2 = sp;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_0015a3a4(r0, r1, r2, r3);
L_00155000:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00154f88; }
L_00155010:;
    r0 = _cfg_rd16((r5 + 0x20u));
    r0 = (r0) & ~(0x20u);
    _cfg_wr16((r5 + 0x20u), r0);
L_0015501c:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x002221f0, 568)
// 137 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_002221f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002221f0");
extern "C" u32 __h18_lift_002221f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r0 = 0x43dee8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222408; }
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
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
    if (Z) { goto L_00222274; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00222274:;
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_002222c8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002222c8:;
    r0 = _cfg_rd32(r6);
    s[0] = 0x3e800000u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    r8 = 0x43df00u;
    r0 = 0x3e8u;
    s[0] = _cfg_rd32((r5 + 0x14u));
    r1 = _cfg_rd32((r8 + 0x4u));
    r4 = (r1) * (r0);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xfau;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    r1 = _cfg_rd32(r8);
    r3 = 0x0u;
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00222350; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00222350:;
    r1 = _cfg_rd32((r8 + 0x10u));
    s[16] = 0x3f800000u;
    r0 = 0x3e8u;
    s[0] = s[16];
    r4 = (r1) * (r0);
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r9 = 0xfbu;
    r3 = 0x0u;
    r0 = (0x0u) - (r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r3 = 0x0u;
    r2 = (r4) + (0x1u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_00222404; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00222404:;
    r0 = 0x0u;
L_00222408:;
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

// DECOMP_FUNC(0x00326bcc, 568)
// 136 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00326bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00326bcc");
extern "C" u32 __h18_lift_00326bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r11 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00326de4; }
    r0 = _cfg_rd32((r0 + 0x4u));
    s[3] = 0x3eaaaaabu;
    r2 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r2 + 0x38u));
    _cfg_wr32((sp + 0x4u), r4);
    r5 = _cfg_rd32((r2 + 0x3cu));
    _cfg_wr32((sp + 0x8u), r5);
    r2 = _cfg_rd32((r0 + 0x58u));
    r2 = (r2) | (0x24u);
    _cfg_wr32((r0 + 0x58u), r2);
    lr = _cfg_rd32((r1 + 0x8cu));
    s[4] = _cfg_rd32((r1 + 0x90u));
    r1 = (r1) + (0x78u);
    s[0] = lr;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r12 = (lr) + (0x1u);
    r5 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r7 = (r12 << 2u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    r3 = s[2];
    _cfg_wr32(sp, s[1]);
    if (!C || Z) { goto L_00326d9c; }
    r1 = _cfg_rd32(sp);
    s[1] = 0x40000000u;
    s[2] = 0x40400000u;
    s[6] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[7] = 0x437f0000u;
    s[5] = 0x0u;
    r1 = (lr) - (r1);
    r2 = (~(0xff000000u));
    _cfg_wr32((sp + 0xcu), r1);
L_00326c84:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N == V) { goto L_00326ca4; }
    s[3] = r0;
    s[4] = r3;
    s[8] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[8]) / _cfg_f32(s[4]));
    goto L_00326ccc;
L_00326ca4:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { s[3] = s[6]; }
    if (Z || (N != V)) { goto L_00326ccc; }
    r1 = (lr) - (r0);
    s[4] = r1;
    s[3] = _cfg_rd32((sp + 0xcu));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[8]));
L_00326ccc:;
    r10 = (~(0xff000000u));
    r1 = (r4) + (0x4u);
    r6 = _cfg_rev32(r10);
    r8 = _cfg_rev32(r10);
    r9 = _cfg_rev32(r10);
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    r6 = (r6 >> 24u);
    _cfg_wr8(r4, r6);
    r8 = (r8 >> 16u);
    _cfg_wr8((r4 + 0x1u), r8);
    r9 = (r9 >> 8u);
    _cfg_wr8((r4 + 0x2u), r9);
    r10 = _cfg_rev32(r10);
    r0 = (r0) + (0x1u);
    _cfg_wr8((r4 + 0x3u), r10);
    s[4] = static_cast<u32>(_cfg_f32(s[4]));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r6 = s[4];
    r6 = (r2) | ((r6 << 24u));
    r8 = _cfg_rev32(r6);
    r9 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r6);
    r8 = (r8 >> 24u);
    r9 = (r9 >> 16u);
    _cfg_wr8(r1, r8);
    _cfg_wr8((r1 + 0x1u), r9);
    r10 = (r10 >> 8u);
    _cfg_wr8((r1 + 0x2u), r10);
    r6 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r2);
    _cfg_wr8((r1 + 0x3u), r6);
    r8 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    r1 = (r4) + (0xcu);
    _cfg_wr32((r6 + 0x8u), r8);
    r6 = _cfg_rev32(r2);
    r8 = _cfg_rev32(r2);
    r10 = (r10 >> 24u);
    r6 = (r6 >> 16u);
    _cfg_wr8(r1, r10);
    r9 = _cfg_rev32(r2);
    r8 = (r8 >> 8u);
    _cfg_wr8((r1 + 0x1u), r6);
    _cfg_wr8((r1 + 0x2u), r8);
    _cfg_wr8((r1 + 0x3u), r9);
    _cfg_wr32(r5, s[5]);
    _cfg_wr32((r5 + 0x8u), s[0]);
    _cfg_wr32((r5 + 0x10u), s[1]);
    _cfg_wr32((r5 + 0x18u), s[2]);
    r4 = (r4) + (0x10u);
    r5 = (r5) + (0x20u);
    if (!C) { goto L_00326c84; }
L_00326d9c:;
    (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V);
    r6 = 0x1u;
    if (C && !Z) { r9 = (r7 << 3u); }
    if (C && !Z) { r8 = (r7 << 2u); }
    if (!C || Z) { goto L_00326de4; }
L_00326db0:;
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = r8;
    r0 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + ((r7 << 2u));
    r2 = r9;
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r11, N, Z, C, V);
    r5 = (r5) + ((r7 << 3u));
    if (!C) { goto L_00326db0; }
L_00326de4:;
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

// DECOMP_FUNC(0x00326e04, 568)
// 136 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00326e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00326e04");
extern "C" u32 __h18_lift_00326e04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r11 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032701c; }
    r0 = _cfg_rd32((r0 + 0x4u));
    s[3] = 0x3eaaaaabu;
    r2 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r2 + 0x38u));
    _cfg_wr32((sp + 0x4u), r4);
    r5 = _cfg_rd32((r2 + 0x3cu));
    _cfg_wr32((sp + 0x8u), r5);
    r2 = _cfg_rd32((r0 + 0x58u));
    r2 = (r2) | (0x24u);
    _cfg_wr32((r0 + 0x58u), r2);
    lr = _cfg_rd32((r1 + 0x8cu));
    s[4] = _cfg_rd32((r1 + 0x90u));
    r1 = (r1) + (0x78u);
    s[0] = lr;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r12 = (lr) + (0x1u);
    r5 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r7 = (r12 << 2u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    r3 = s[2];
    _cfg_wr32(sp, s[1]);
    if (!C || Z) { goto L_00326fd4; }
    r1 = _cfg_rd32(sp);
    s[1] = 0x40000000u;
    s[2] = 0x40400000u;
    s[6] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[7] = 0x437f0000u;
    s[5] = 0x0u;
    r1 = (lr) - (r1);
    r2 = (~(0xff000000u));
    _cfg_wr32((sp + 0xcu), r1);
L_00326ebc:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N == V) { goto L_00326edc; }
    s[3] = r0;
    s[4] = r3;
    s[8] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[8]) / _cfg_f32(s[4]));
    goto L_00326f04;
L_00326edc:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { s[3] = s[6]; }
    if (Z || (N != V)) { goto L_00326f04; }
    r1 = (lr) - (r0);
    s[4] = r1;
    s[3] = _cfg_rd32((sp + 0xcu));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[8]));
L_00326f04:;
    r10 = (~(0xff000000u));
    r1 = (r4) + (0x4u);
    r6 = _cfg_rev32(r10);
    r8 = _cfg_rev32(r10);
    r9 = _cfg_rev32(r10);
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    r6 = (r6 >> 24u);
    _cfg_wr8(r4, r6);
    r8 = (r8 >> 16u);
    _cfg_wr8((r4 + 0x1u), r8);
    r9 = (r9 >> 8u);
    _cfg_wr8((r4 + 0x2u), r9);
    r10 = _cfg_rev32(r10);
    r0 = (r0) + (0x1u);
    _cfg_wr8((r4 + 0x3u), r10);
    s[4] = static_cast<u32>(_cfg_f32(s[4]));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r6 = s[4];
    r6 = (r2) | ((r6 << 24u));
    r8 = _cfg_rev32(r6);
    r9 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r6);
    r8 = (r8 >> 24u);
    r9 = (r9 >> 16u);
    _cfg_wr8(r1, r8);
    _cfg_wr8((r1 + 0x1u), r9);
    r10 = (r10 >> 8u);
    _cfg_wr8((r1 + 0x2u), r10);
    r6 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r2);
    _cfg_wr8((r1 + 0x3u), r6);
    r8 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    r1 = (r4) + (0xcu);
    _cfg_wr32((r6 + 0x8u), r8);
    r6 = _cfg_rev32(r2);
    r8 = _cfg_rev32(r2);
    r10 = (r10 >> 24u);
    r6 = (r6 >> 16u);
    _cfg_wr8(r1, r10);
    r9 = _cfg_rev32(r2);
    r8 = (r8 >> 8u);
    _cfg_wr8((r1 + 0x1u), r6);
    _cfg_wr8((r1 + 0x2u), r8);
    _cfg_wr8((r1 + 0x3u), r9);
    _cfg_wr32(r5, s[5]);
    _cfg_wr32((r5 + 0x8u), s[0]);
    _cfg_wr32((r5 + 0x10u), s[1]);
    _cfg_wr32((r5 + 0x18u), s[2]);
    r4 = (r4) + (0x10u);
    r5 = (r5) + (0x20u);
    if (!C) { goto L_00326ebc; }
L_00326fd4:;
    (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V);
    r6 = 0x1u;
    if (C && !Z) { r9 = (r7 << 3u); }
    if (C && !Z) { r8 = (r7 << 2u); }
    if (!C || Z) { goto L_0032701c; }
L_00326fe8:;
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = r8;
    r0 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + ((r7 << 2u));
    r2 = r9;
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r11, N, Z, C, V);
    r5 = (r5) + ((r7 << 3u));
    if (!C) { goto L_00326fe8; }
L_0032701c:;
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

// DECOMP_FUNC(0x003bb99c, 572)
// 141 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_003bb99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003bb99c");
extern "C" u32 __h18_lift_003bb99c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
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
    r6 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bbbc4; }
    r0 = _cfg_rd8((r6 + 0x630u));
    r9 = (r6) + (0x600u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bbbc4; }
    r0 = __h18_call_002333ac(r0, r1, r2, r3);
    s[16] = s[0];
    r10 = (r6) + (0xc8u);
    r0 = r10;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = r0;
    r8 = 0x1fu;
    r3 = r5;
    r2 = r8;
    r1 = 0x2au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x20u;
    r1 = 0x2au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x21u;
    r0 = 0x2au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x8u));
    r5 = _cfg_rd16s((r0 + 0xau));
    r0 = r10;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = (r0) + (r4);
    r0 = r10;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = (r0) + (r5);
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = _cfg_rd32((r6 + 0xc60u));
    r3 = r7;
    r1 = 0x2au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0xc68u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003bbaac; }
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x3ccu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x20u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r4);
    r2 = _cfg_rd32((r6 + 0xc68u));
    r3 = r7;
    r1 = 0x2au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_003bbaac:;
    r7 = 0x24u;
    r0 = r6;
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = __h18_call_002338ac(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003bbb08; }
L_003bbad0:;
    r0 = r6;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bbafc; }
    r2 = (r8) + (r4);
    r3 = 0x0u;
    r1 = r4;
    r0 = r6;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0022af78(r0, r1, r2, r3);
L_003bbafc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003bbad0; }
L_003bbb08:;
    r0 = _cfg_rd8((r9 + 0x31u));
    r8 = 0x323232ffu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bbb78; }
    r0 = _cfg_rd8((r9 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (!Z) { r4 = 0x2u; }
    r0 = r6;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r7) + (0x1u);
    _cfg_wr32(sp, r1);
    r1 = r0;
    r3 = r4;
    r2 = r5;
    r0 = r6;
    r0 = __h18_call_0022af78(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    r1 = r8;
    r0 = _cfg_rd32((r0 + 0x530u));
    r0 = (r0) + (0x80u);
    goto L_003bbbac;
L_003bbb78:;
    r0 = r6;
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x0u;
    r2 = r4;
    r0 = r6;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0022af78(r0, r1, r2, r3);
    r1 = r8;
    r0 = 0x0u;
L_003bbbac:;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002bf710(r0, r1, r2, r3);
L_003bbbc4:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x003f7570, 572)
// 138 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_003f7570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003f7570");
extern "C" u32 __h18_lift_003f7570(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r10 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r5 + 0x4u));
    r2 = (r0) - (r3);
    (void)_cfg_sub_f(r1, _cfg_asr32(r2, 6u), N, Z, C, V);
    if (N == V) { goto L_003f75d4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    if (N != V) { r10 = r1; }
    (void)_cfg_sub_f(r1, _cfg_asr32(r2, 6u), N, Z, C, V);
    if (N != V) { r0 = (_cfg_asr32(r2, 6u)) - (r1); }
    if (N != V) { r0 = (r0) & (0x1u); }
    if (N == V) { r0 = 0x0u; }
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 6u), N, Z, C, V);
    r12 = r1;
    if (N == V) { goto L_003f75cc; }
L_003f75c0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 6u), N, Z, C, V);
    if (N != V) { goto L_003f75c0; }
L_003f75cc:;
    r0 = (r3) + ((r12 << 6u));
    goto L_003f7788;
L_003f75d4:;
    r2 = _cfg_rd32((r5 + 0xcu));
    r8 = r1;
    r0 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N == V) { goto L_003f7608; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f7600; }
    r1 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_003f764c; }
L_003f7600:;
    r10 = 0x0u;
    r8 = (r2) & ~(0xc0000000u);
L_003f7608:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) - (r1);
    r4 = _cfg_asr32(r0, 6u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N == V) { goto L_003f7780; }
    r7 = 0x476634u;
    r9 = 0x801u;
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
L_003f7630:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = _cfg_add_f(r0, (r4 << 6u), N, Z, C, V);
    if (Z) { goto L_003f7774; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003f7758; }
    goto L_003f7708;
L_003f764c:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r8 << 6u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = (r5) + (0x4u);
    r6 = 0x0u;
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r11 = r0;
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (!Z) { r6 = r0; }
    if (Z) { goto L_003f76cc; }
L_003f767c:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003f76ac; }
    r7 = r6;
    r1 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r1 = (r4) + (0x30u);
    r0 = (r7) + (0x30u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r7 + 0x38u), r3);
    r1 = _cfg_rd32((r4 + 0x3cu));
    _cfg_wr32((r7 + 0x3cu), r1);
L_003f76ac:;
    r4 = (r4) + (0x40u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    r6 = (r6) + (0x40u);
    if (!Z) { goto L_003f767c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) - (r1);
    r6 = _cfg_asr32(r0, 6u);
L_003f76cc:;
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003f76e8; }
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003f76e8:;
    r0 = (r11) + ((r6 << 6u));
    _cfg_wr32((r5 + 0x8u), r0);
    _cfg_wr32((r5 + 0x4u), r11);
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r8);
    _cfg_wr32((r5 + 0xcu), r0);
    goto L_003f7608;
L_003f7708:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003f7758; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[17]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x2cu), s[16]);
    r0 = 0x476634u;
    r0 = r0;
L_003f7758:;
    r1 = 0x4efd6cu;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x30u), s[17]);
    _cfg_wr32((r6 + 0x34u), s[17]);
    _cfg_wr32((r6 + 0x38u), s[17]);
    _cfg_wr32((r6 + 0x3cu), r9);
L_003f7774:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_003f7630; }
L_003f7780:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) + ((r8 << 6u));
L_003f7788:;
    _cfg_wr32((r5 + 0x8u), r0);
    r0 = r10;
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

// DECOMP_FUNC(0x001a74c0, 576)
// 142 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_001a74c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a74c0");
extern "C" u32 __h18_lift_001a74c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r5 = r2;
    r10 = r1;
    r4 = r3;
    r0 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x4cu);
    s[16] = s[0];
    r8 = _cfg_rd32((sp + 0x80u));
    r0 = __h18_call_002888dc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x48u), r0);
    r0 = __h18_call_0029ee60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x65u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r9 = 0x6fu;
    r11 = 0x6au;
    r3 = r5;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r4);
    if (Z) { goto L_001a75dc; }
    r2 = 0x12u;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x95u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x13cu);
    if (N != V) { goto L_001a7598; }
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x6du;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r5;
    r2 = 0x97u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x91u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    goto L_001a75d0;
L_001a7598:;
    /* nop */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop */
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x96u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001a75d0:;
    r8 = (~(0x0u));
    r9 = 0xffu;
    goto L_001a7630;
L_001a75dc:;
    r2 = 0x11u;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x90u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop */
    if (N != V) { goto L_001a7628; }
    r3 = r5;
    r2 = 0x91u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001a7628:;
    r8 = 0xffu;
    r9 = (~(0x0u));
L_001a7630:;
    r0 = r10;
    r0 = __h18_call_0028889c(r0, r1, r2, r3);
    r10 = r0;
    r1 = 0xa4u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    s[17] = 0x0u;
    r0 = (r1) + (r4);
    r1 = (r2) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[18] = 0x3f0ccccdu;
    s[4] = s[16];
    s[3] = s[17];
    s[2] = s[18];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = r10;
    r1 = r8;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0xa6u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = _cfg_rd32((sp + 0x48u));
    r3 = (sp) + (0x8u);
    r2 = r7;
    r0 = r6;
    r0 = __h18_call_00288774(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = _cfg_rd16s((r8 + 0x8u));
    s[4] = s[16];
    r0 = (r0) + (r4);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[17];
    s[2] = s[18];
    r2 = (sp) + (0x8u);
    r1 = r9;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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

// DECOMP_FUNC(0x0030386c, 576)
// 141 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0030386c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030386c");
extern "C" u32 __h18_lift_0030386c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r6 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C || Z) { goto L_00303898; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00303a9c; }
L_00303898:;
    r1 = (r6) + (0x24u);
    r0 = r6;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x30u));
    s[0] = 0x3b808081u;
    r1 = 0x4ea81cu;
    r12 = (r2 << 8u);
    r9 = (r2 << 16u);
    r3 = (r2 >> 24u);
    r8 = (r12 >> 24u);
    s[1] = r3;
    r12 = (r9 >> 24u);
    s[2] = r8;
    r2 = (r2) & (0xffu);
    s[3] = r12;
    s[4] = r2;
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (r0 << 8u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    r12 = (r0 << 16u);
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r0 >> 24u);
    r2 = (r2 >> 24u);
    r12 = (r12 >> 24u);
    r8 = (r0) & (0xffu);
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    r0 = (r1) + (0x108u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x110u), s[4]);
    s[4] = r8;
    _cfg_wr32((r1 + 0x114u), s[2]);
    s[2] = r2;
    _cfg_wr32((r1 + 0x118u), s[1]);
    _cfg_wr32((r1 + 0x11cu), s[3]);
    s[3] = r3;
    s[1] = r12;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    s[6] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x100u), s[2]);
    _cfg_wr32((r1 + 0x104u), s[1]);
    _cfg_wr32((r1 + 0x108u), s[3]);
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[0] = 0x437f0000u;
    s[2] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r7 = (r7) & ~(0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[1];
    r2 = (r1) & (0xffu);
    r1 = s[0];
    r0 = (r0) | ((r2 << 8u));
    r1 = (r1) & (0xffu);
    r0 = (r0) | (r1);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r2 = (r1 >> 24u);
    r1 = _cfg_rev32(r0);
    r0 = (r7) | (r2);
    r3 = (r3 >> 16u);
    r2 = (r12 >> 8u);
    r3 = (r3 << 8u);
    r0 = (r0) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    r0 = (r0) | (r3);
    r2 = (r2 << 16u);
    r0 = (r0) & ~(0xff0000u);
    r2 = (r2) & (0xff0000u);
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = _cfg_rd8((r4 + 0x53u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00303a9c; }
    r3 = (r5) + (0x20u);
    r2 = (r5) + (0x10u);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00246c68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r4);
    if (Z) { r0 = (r0) & ~(0x100u); }
    if (!Z) { r0 = (r0) | (0x100u); }
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00256c90(r0, r1, r2, r3);
L_00303a9c:;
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

// DECOMP_FUNC(0x00303ee8, 576)
// 141 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00303ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00303ee8");
extern "C" u32 __h18_lift_00303ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r6 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C || Z) { goto L_00303f14; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00304118; }
L_00303f14:;
    r1 = (r6) + (0x24u);
    r0 = r6;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x30u));
    s[0] = 0x3b808081u;
    r1 = 0x4ea81cu;
    r12 = (r2 << 8u);
    r9 = (r2 << 16u);
    r3 = (r2 >> 24u);
    r8 = (r12 >> 24u);
    s[1] = r3;
    r12 = (r9 >> 24u);
    s[2] = r8;
    r2 = (r2) & (0xffu);
    s[3] = r12;
    s[4] = r2;
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (r0 << 8u);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    r12 = (r0 << 16u);
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r0 >> 24u);
    r2 = (r2 >> 24u);
    r12 = (r12 >> 24u);
    r8 = (r0) & (0xffu);
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    r0 = (r1) + (0x108u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x110u), s[4]);
    s[4] = r8;
    _cfg_wr32((r1 + 0x114u), s[2]);
    s[2] = r2;
    _cfg_wr32((r1 + 0x118u), s[1]);
    _cfg_wr32((r1 + 0x11cu), s[3]);
    s[3] = r3;
    s[1] = r12;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    s[6] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x100u), s[2]);
    _cfg_wr32((r1 + 0x104u), s[1]);
    _cfg_wr32((r1 + 0x108u), s[3]);
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    s[0] = 0x437f0000u;
    s[2] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r7 = (r7) & ~(0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[1];
    r2 = (r1) & (0xffu);
    r1 = s[0];
    r0 = (r0) | ((r2 << 8u));
    r1 = (r1) & (0xffu);
    r0 = (r0) | (r1);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r2 = (r1 >> 24u);
    r1 = _cfg_rev32(r0);
    r0 = (r7) | (r2);
    r3 = (r3 >> 16u);
    r2 = (r12 >> 8u);
    r3 = (r3 << 8u);
    r0 = (r0) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    r0 = (r0) | (r3);
    r2 = (r2 << 16u);
    r0 = (r0) & ~(0xff0000u);
    r2 = (r2) & (0xff0000u);
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = _cfg_rd8((r4 + 0x53u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00304118; }
    r3 = (r5) + (0x20u);
    r2 = (r5) + (0x10u);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00246c68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r4);
    if (Z) { r0 = (r0) & ~(0x100u); }
    if (!Z) { r0 = (r0) | (0x100u); }
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00256c90(r0, r1, r2, r3);
L_00304118:;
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

// DECOMP_FUNC(0x0034afec, 576)
// 139 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0034afec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034afec");
extern "C" u32 __h18_lift_0034afec(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0x40u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z) { goto L_0034b0d0; }
    s[0] = _cfg_rd32((r4 + 0x3cu));
    s[1] = _cfg_rd32((r4 + 0x48u));
    r0 = (r4) + (0xcu);
    r1 = (sp) + (0x30u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_rd32((r4 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x40u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x44u));
    s[1] = _cfg_rd32((r4 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x44u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x18u));
    s[1] = _cfg_rd32((r4 + 0x3cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_rd32((r4 + 0x44u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r4 + 0x54u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_rd32((r4 + 0x58u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x14u));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = 0x476634u;
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((sp + 0x38u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0034b134; }
    goto L_0034b18c;
L_0034b0d0:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r4) + (0x90u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r4) + (0x9cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r4) + (0xa8u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0023af8c(r0, r1, r2, r3);
L_0034b134:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034b18c; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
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
    r0 = 0x476634u;
    r0 = r0;
L_0034b18c:;
    r1 = 0x4efd6cu;
    r0 = (r4) + (0x60u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r2 = (r4) + (0x60u);
    r1 = (sp) + (0x30u);
    r0 = r2;
    r0 = __h18_call_0023e4e4(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    s[2] = 0x3f360b61u;
    s[3] = _cfg_rd32((r4 + 0x2cu));
    r0 = sp;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r2 = (r4) + (0x60u);
    r1 = sp;
    r0 = r2;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r2 = (r4) + (0x60u);
    r1 = (r4) + (0xcu);
    r0 = r2;
    r0 = __h18_call_0023e4e4(r0, r1, r2, r3);
    r2 = (r4) + (0x60u);
    r1 = (r4) + (0x18u);
    r0 = r2;
    r0 = __h18_call_0023e4e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r4) + (0x60u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00310590(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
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

// DECOMP_FUNC(0x002755d4, 580)
// 142 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_002755d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002755d4");
extern "C" u32 __h18_lift_002755d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r10 = 0x1u;
    r7 = 0x44cd88u;
    r9 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r7);
    s[16] = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_002756ec; }
L_00275604:;
    r0 = _cfg_rd32(r7);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r5 + 0x9d8u));
    r5 = (r5 + 0x9d8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002756e0; }
    r0 = _cfg_rd8((r9 + 0x22u));
    r6 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275654; }
    r1 = _cfg_rd32(r6);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_002756e0; }
    r0 = (r1) | (0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    goto L_002756e0;
L_00275654:;
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00275674; }
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r10);
L_00275674:;
    r0 = _cfg_rd8((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002756e0; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r2 = (r5) + (0xcu);
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    /* nop */
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002756dc; }
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_00287300(r0, r1, r2, r3);
L_002756dc:;
    _cfg_wr8((r5 + 0x20u), r8);
L_002756e0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00275604; }
L_002756ec:;
    r4 = 0x0u;
L_002756f0:;
    r0 = _cfg_rd32(r7);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r5 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r5 + 0x58u));
    r5 = (r5 + 0x58u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r5 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002757f8; }
    r1 = _cfg_rd8((r5 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002757f8; }
    r1 = _cfg_rd8((r5 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r5 + 0x30u)); }
    if (!Z) { goto L_0027573c; }
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = (r0) + ((r1 << 3u));
    r6 = _cfg_rd32((r0 + 0x1cu));
L_0027573c:;
    r0 = _cfg_rd8((r9 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r6);
    r1 = (r0) & (0x2u);
    if (Z) { goto L_00275770; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002757f8; }
    r0 = (r0) | (0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    goto L_002757f8;
L_00275770:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027578c; }
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r10);
L_0027578c:;
    r0 = _cfg_rd8((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002757f8; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r2 = (r5) + (0xcu);
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x18u));
    r1 = 0x0u;
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    /* nop */
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002757f4; }
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_00287300(r0, r1, r2, r3);
L_002757f4:;
    _cfg_wr8((r5 + 0x20u), r8);
L_002757f8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002756f0; }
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

// DECOMP_FUNC(0x0036110c, 580)
// 134 ARM instructions through unconditional pop; 44 trailing data bytes.
extern "C" u32 __h18_lift_0036110c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0036110c");
extern "C" u32 __h18_lift_0036110c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = r1;
    r10 = r0;
    r7 = r2;
    r0 = 0x44e368u;
    r11 = 0x407u;
    r8 = 0xc8a0cffcu;
    r9 = 0xe0a0cc08u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x34u);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x30u), r4);
    _cfg_wr32((sp + 0x10u), r4);
    _cfg_wr32((sp + 0x14u), r4);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0x1cu), r4);
    _cfg_wr8((sp + 0x20u), r4);
    _cfg_wr32((sp + 0x24u), r4);
    _cfg_wr8((sp + 0x28u), r4);
    r6 = _cfg_rd32(r0);
L_00361160:;
    r0 = r11;
    r0 = __h18_call_002a83d0(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    (void)_cfg_sub_f(r1, 0x4400u, N, Z, C, V);
    if (!Z) { goto L_003611a8; }
    r1 = (r0 << 22u);
    r1 = (r1 >> 22u);
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_003611a8; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003611a8; }
    r5 = r0;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a3438(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361314; }
    goto L_003611d4;
L_003611a8:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (Z) { goto L_003611e8; }
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00361160; }
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00361160;
L_003611d4:;
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32((sp + 0x24u), r4);
    /* nop/hint */
    goto L_00361314;
L_003611e8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00361210; }
    r0 = 0x3u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    r2 = 0xc000u;
    r1 = r7;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035771c(r0, r1, r2, r3);
    r6 = _cfg_rd32((sp + 0x24u));
L_00361210:;
    r2 = 0xe30u;
    r1 = r5;
    r3 = r6;
    r0 = r11;
    r0 = __h18_call_002a826c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00360304(r0, r1, r2, r3);
    r6 = 0x3e4ccccdu;
    r0 = s[0];
    s[16] = s[0];
    s[17] = s[0];
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    s[19] = 0x3e4ccccdu;
    if (!Z && (N == V)) { s[18] = 0x3c23d70au; }
    if (Z || (N != V)) { goto L_00361280; }
L_00361250:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    r0 = s[16];
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { s[16] = s[19]; }
    s[0] = s[16];
    r0 = __h18_call_00360314(r0, r1, r2, r3);
    r0 = 0x4c4b40u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = s[16];
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00361250; }
L_00361280:;
    r1 = 0x4719d8u;
    r3 = (sp) + (0x4u);
    r2 = 0xe30u;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r4);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r5;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    _cfg_wr8(r10, r0);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[18] = 0x3dcccccdu; }
    if (C) { goto L_003612e8; }
L_003612b8:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[17]; }
    s[0] = s[16];
    r0 = __h18_call_00360314(r0, r1, r2, r3);
    r0 = 0x4c4b40u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_003612b8; }
L_003612e8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x24u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (sp) + (0x10u); }
    if (!Z) { r0 = __h18_call_002a3438(r0, r1, r2, r3); }
    r5 = 0x0u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a3438(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003611d4; }
L_00361314:;
    sp = (sp) + (0x34u);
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

// DECOMP_FUNC(0x00256c90, 584)
// 142 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90");
extern "C" u32 __h18_lift_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r7 = r1;
    r8 = 0x44ea00u;
    r0 = _cfg_rd16(r0);
    r6 = 0x0u;
    sp = (sp) - (0x40u);
    r5 = _cfg_rd32(r8);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    r1 = r6;
    if (Z) { goto L_00256cfc; }
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00256d44; }
    goto L_00256d38;
L_00256cfc:;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00256d44; }
L_00256d38:;
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r6);
L_00256d44:;
    r0 = _cfg_rd16(r4);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_00256d94; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_001f6ac4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_00256ec0; }
    goto L_00256eb4;
L_00256d94:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = (r4) + (0x10u);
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
    r0 = (r4) + (0x30u);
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
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_003434d0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x53u));
    r1 = _cfg_rd8((r4 + 0x52u));
    r2 = _cfg_rd8((r4 + 0x51u));
    r3 = _cfg_rd8((r4 + 0x50u));
    s[1] = r0;
    s[2] = r1;
    s[3] = r2;
    s[4] = r3;
    s[0] = 0x3b808081u;
    r0 = _cfg_rd32(r8);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    r0 = __h18_call_00343a48(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_0025741c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256e5c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003473fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x54u), r6);
L_00256e5c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_003474b0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_00256ec0; }
L_00256eb4:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00256ec0:;
    sp = (sp) + (0x40u);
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

// DECOMP_FUNC(0x003846b0, 584)
// 142 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_003846b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003846b0");
extern "C" u32 __h18_lift_003846b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003848e0; }
    r6 = 0x44ea00u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_00384738; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00384738:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_00384864; }
    r0 = (r5) + (0x1e8u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[1] = 0x43400000u;
    r4 = _cfg_rd32(r6);
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r8 = (r0) & (0xffu);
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
    if (Z) { goto L_003847b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_003847b0:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c17ac(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32(r6);
    s[17] = _cfg_u32(static_cast<float>(s[0]));
    r0 = _cfg_rd32((r0 + 0x528u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c1784(r0, r1, r2, r3);
    s[0] = r0;
    r3 = r8;
    r2 = r3;
    s[3] = s[17];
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
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00384864; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00384864:;
    r0 = r5;
    r0 = __h18_call_0038389c(r0, r1, r2, r3);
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
    if (Z) { goto L_003848b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_003848b0:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
L_003848e0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x001d12b0, 588)
// 146 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_001d12b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001d12b0");
extern "C" u32 __h18_lift_001d12b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r9 = r0;
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r5 = (r5) + (0x2c8u);
    r1 = 0x0u;
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = __h18_call_002939a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = 0x0u;
L_001d1318:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r7 = (r4) + ((r5 << 2u));
    r6 = (r7) + (0x400u);
    r0 = _cfg_rd32((r7 + 0x6ccu));
    r6 = (r6) + (0x2ccu);
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x6ccu));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = __h18_call_002939a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = (r5) + (0x1u);
    r0 = __h18_call_00269ee0(r0, r1, r2, r3);
    r0 = (r9) + (r5);
    r8 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r8 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x6ccu));
    if (N == V) { goto L_001d1380; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x20u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001d1394;
L_001d1380:;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x20u), r1);
    r1 = _cfg_rd8s((r8 + 0x8u));
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x34u), r1);
L_001d1394:;
    r0 = _cfg_rd32((r7 + 0x6ccu));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001d1318; }
    r5 = 0x0u;
L_001d13c8:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r7 = (r4) + ((r5 << 2u));
    r6 = (r7) + (0x400u);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    r6 = (r6) + (0x2d8u);
    r0 = __h18_call_00293a30(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = __h18_call_002939a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = (r5) + (0x4u);
    r0 = __h18_call_00269ee0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x26u), r1);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r8 = (r4) + ((r5 << 3u));
    r9 = (r8) + (0x400u);
    r0 = _cfg_rd32((r8 + 0x738u));
    r9 = (r9) + (0x338u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    if (N == V) { goto L_001d1458; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x20u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_001d14c8;
L_001d1458:;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r8 + 0x738u));
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x34u), r1);
    r0 = _cfg_rd32(r9);
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_00296020(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x23u), r1);
    r0 = _cfg_rd16((r6 + 0x44u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x24u), r1);
    r0 = _cfg_rd16((r6 + 0x44u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    r0 = _cfg_rd32((r7 + 0x6d8u));
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x29u), r1);
L_001d14c8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001d13c8; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r0 = __h18_call_0026cc2c(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001d14f4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002e3684(r0, r1, r2, r3);
L_001d14f4:;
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

// DECOMP_FUNC(0x0026c480, 592)
// 145 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0026c480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c480");
extern "C" u32 __h18_lift_0026c480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x66cu));
    r5 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0026c4b4; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (!Z) { goto L_0026c4b8; }
L_0026c4b4:;
    r5 = 0x0u;
L_0026c4b8:;
    /* nop */
    r0 = __h18_call_002830e0(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_00282f3c(r0, r1, r2, r3);
    r1 = 0x401u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c558; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c514; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x42u));
    if (Z) { goto L_0026c504; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1eu; }
    if (Z) { r0 = 0x1du; }
L_0026c4fc:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_0026c66c;
L_0026c504:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xb8u; }
    if (Z) { r0 = 0xb7u; }
    goto L_0026c4fc;
L_0026c514:;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0026c544; }
    r0 = r1;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026c544; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xbfu; }
    if (Z) { r0 = 0xbeu; }
    goto L_0026c4fc;
L_0026c544:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1cu; }
    if (Z) { r0 = 0x1bu; }
    goto L_0026c4fc;
L_0026c558:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0026c5dc; }
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c598; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x42u));
    if (Z) { goto L_0026c588; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { r0 = 0x3u; }
    goto L_0026c4fc;
L_0026c588:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xbbu; }
    if (Z) { r0 = 0xbau; }
    goto L_0026c4fc;
L_0026c598:;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { goto L_0026c5c8; }
    r0 = r1;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026c5c8; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xc3u; }
    if (Z) { r0 = 0xc2u; }
    goto L_0026c4fc;
L_0026c5c8:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x26u; }
    if (Z) { r0 = 0x25u; }
    goto L_0026c4fc;
L_0026c5dc:;
    r0 = _cfg_rd8((r4 + 0x66cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c614; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x42u));
    if (Z) { goto L_0026c604; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x24u; }
    if (Z) { r0 = 0x23u; }
    goto L_0026c4fc;
L_0026c604:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xb6u; }
    if (Z) { r0 = 0xb5u; }
    goto L_0026c4fc;
L_0026c614:;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x42u));
    if (Z) { goto L_0026c65c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x22u; }
    if (Z) { r0 = 0x21u; }
L_0026c62c:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c66c; }
    r0 = __h18_call_00282f24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c66c; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe3u; }
    if (!Z) { r0 = 0xccu; }
    goto L_0026c4fc;
L_0026c65c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xc1u; }
    if (Z) { r0 = 0xc0u; }
    goto L_0026c62c;
L_0026c66c:;
    r0 = 0x17f0u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c694; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r3 = 0x1u;
    r2 = 0x0u;
    r1 = 0x12u;
    r0 = 0x3u;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_0026c694:;
    r0 = 0x3u;
    r0 = __h18_call_0028df70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0026c6c0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x3u;
    r3 = 0x1u;
    r2 = 0xbu;
    r0 = r1;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_0026c6c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a5a54, 592)
// 145 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54");
extern "C" u32 __h18_lift_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0x78u), s[0]);
    if (N == V) { r0 = _cfg_rd32((r6 + 0x34u)); }
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002a5c90; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a5c90; }
    r0 = _cfg_rd32(r6);
    s[17] = 0x0u;
    r9 = 0x1u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r8 = 0x0u;
    if (Z) { goto L_002a5b64; }
    r0 = _cfg_rd32((r6 + 0x2cu));
    r2 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x228u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002a5acc; }
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x22cu));
    r3 = _cfg_rd32((r1 + 0x28u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = r2 + (r0 * r3);
    r4 = _cfg_rd32((r1 + (r0 << 2u)));
L_002a5acc:;
    r7 = 0x4722a0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5b64; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a5ae8:;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_002a5c70; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5b64; }
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x4u), s[17]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x4u), s[17]);
    _cfg_wr8((r4 + 0x41u), r9);
    r1 = _cfg_rd32((r6 + 0x50u));
    r0 = (r6) + (0x4cu);
    r7 = _cfg_rd32((r6 + 0x4cu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x4u), r8);
    if (Z) { goto L_002a5b58; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002a5b58:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r6, r0);
L_002a5b64:;
    r4 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5c90; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r6 + 0x30u));
    r2 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    _cfg_wr32((r6 + 0x38u), r5);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002a5c00; }
    r1 = _cfg_rd32((r6 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a5c80; }
    r0 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x48u)); }
    if (Z) { goto L_002a5c80; }
L_002a5bb4:;
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002a5bd8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a5c88; }
    r0 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = _cfg_rd32((r0 + 0x48u)); }
    if (Z) { goto L_002a5c88; }
L_002a5bd8:;
    r1 = (r4) + (0x44u);
    s[2] = s[16];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x50u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr8((r4 + 0x58u), r9);
L_002a5c00:;
    r0 = _cfg_rd32((r6 + 0xa0u));
    r7 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z || (N != V)) { goto L_002a5c3c; }
L_002a5c14:;
    r0 = _cfg_rd32((r6 + 0xa4u));
    r1 = (r4) + ((r4 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c2430(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r8);
    r0 = _cfg_rd32((r6 + 0xa0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a5c14; }
L_002a5c3c:;
    r0 = _cfg_rd32((r6 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a5c50; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xa4u), r8);
L_002a5c50:;
    _cfg_wr32((r6 + 0xa0u), r8);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = r7;
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0014ece0(r0, r1, r2, r3);
L_002a5c70:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a5ae8; }
    goto L_002a5b64;
L_002a5c80:;
    s[0] = s[17];
    goto L_002a5bb4;
L_002a5c88:;
    s[16] = s[17];
    goto L_002a5bd8;
L_002a5c90:;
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

// DECOMP_FUNC(0x002f88fc, 592)
// 144 ARM instructions through unconditional bx; 16 trailing data bytes.
extern "C" u32 __h18_lift_002f88fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f88fc");
extern "C" u32 __h18_lift_002f88fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, r9);
    r12 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x168u));
    r2 = _cfg_rd32((r0 + 0x164u));
    r1 = (r1) - (r2);
    r9 = _cfg_asr32(r9, (_cfg_asr32(r1, 2u)) >= 32u ? 31u : (_cfg_asr32(r1, 2u)));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f8b34; }
    s[6] = 0x3f800000u;
    s[4] = 0x0u;
    s[5] = 0x437f0000u;
    s[7] = 0x3f000000u;
L_002f892c:;
    r1 = _cfg_rd32((r0 + 0x164u));
    r1 = _cfg_rd32((r1 + (r12 << 2u)));
    r2 = _cfg_rd32((r1 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = _cfg_rd32((r1 + 0x10u)); }
    if (!Z && (N == V)) { r1 = _cfg_rd32(r1); }
    if (Z || (N != V)) { r1 = 0x0u; }
    r1 = (r1) + (0x24u);
    r3 = (r1) + (0x20u);
    r2 = r3;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[9] = _cfg_rd32((r1 + 0x20u));
    r3 = s[9];
    (void)_cfg_sub_f(r3, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[9] = s[6]; }
    if (!Z && (N == V)) { goto L_002f8978; }
    _cfg_vcmp_f(s[9], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[9] = s[4]; }
L_002f8978:;
    s[10] = s[7];
    s[8] = _cfg_rd32((r2 + 0x4u));
    r3 = s[8];
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[9]) * _cfg_f32(s[5])));
    (void)_cfg_sub_f(r3, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[8] = s[6]; }
    s[9] = static_cast<u32>(_cfg_f32(s[10]));
    r4 = s[9];
    r5 = (r4) & (0xffu);
    if (!Z && (N == V)) { goto L_002f89ac; }
    _cfg_vcmp_f(s[8], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[8] = s[4]; }
L_002f89ac:;
    s[10] = s[7];
    s[9] = _cfg_rd32((r2 + 0x8u));
    r2 = s[9];
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[9] = s[6]; }
    s[8] = static_cast<u32>(_cfg_f32(s[10]));
    r3 = s[8];
    r6 = (r3) & (0xffu);
    if (!Z && (N == V)) { goto L_002f89e0; }
    _cfg_vcmp_f(s[9], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[9] = s[4]; }
L_002f89e0:;
    s[10] = s[7];
    s[8] = s[3];
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[9]) * _cfg_f32(s[5])));
    r2 = s[8];
    (void)_cfg_sub_f(r2, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[8] = s[6]; }
    s[9] = static_cast<u32>(_cfg_f32(s[10]));
    r2 = s[9];
    r7 = (r2) & (0xffu);
    if (!Z && (N == V)) { goto L_002f8a14; }
    _cfg_vcmp_f(s[8], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[8] = s[4]; }
L_002f8a14:;
    s[9] = s[7];
    r2 = (r1) + (0x50u);
    r3 = (r1) + (0x50u);
    r8 = r1;
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    s[8] = static_cast<u32>(_cfg_f32(s[9]));
    r4 = s[8];
    r4 = (((r4 << 24u)) >= 32u ? 0u : ((r4) << (((r4 << 24u)) & 31u)));
    r4 = (r4) | ((r7 << 16u));
    r4 = (r4) | ((r6 << 8u));
    r4 = (r4) | (r5);
    _cfg_wr32((r1 + 0xb8u), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    s[10] = _cfg_rd32((r1 + 0x50u));
    r1 = s[10];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[10] = s[6]; }
    if (!Z && (N == V)) { goto L_002f8a68; }
    _cfg_vcmp_f(s[10], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[10] = s[4]; }
L_002f8a68:;
    s[9] = s[7];
    s[8] = _cfg_rd32((r3 + 0x4u));
    r1 = s[8];
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[10]) * _cfg_f32(s[5])));
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[8] = s[6]; }
    s[9] = static_cast<u32>(_cfg_f32(s[9]));
    r2 = s[9];
    r2 = (r2) & (0xffu);
    if (!Z && (N == V)) { goto L_002f8a9c; }
    _cfg_vcmp_f(s[8], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[8] = s[4]; }
L_002f8a9c:;
    s[9] = s[7];
    s[10] = _cfg_rd32((r3 + 0x8u));
    r1 = s[10];
    s[11] = s[9];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[10] = s[6]; }
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    s[8] = static_cast<u32>(_cfg_f32(s[11]));
    r3 = s[8];
    r3 = (r3) & (0xffu);
    if (!Z && (N == V)) { goto L_002f8ad4; }
    _cfg_vcmp_f(s[10], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[10] = s[4]; }
L_002f8ad4:;
    s[11] = s[9];
    s[8] = s[3];
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[10]) * _cfg_f32(s[5])));
    r1 = s[8];
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[8] = s[6]; }
    s[10] = static_cast<u32>(_cfg_f32(s[11]));
    r1 = s[10];
    r4 = (r1) & (0xffu);
    if (!Z && (N == V)) { goto L_002f8b08; }
    _cfg_vcmp_f(s[8], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[8] = s[4]; }
L_002f8b08:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r9, N, Z, C, V);
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    s[8] = static_cast<u32>(_cfg_f32(s[9]));
    r1 = s[8];
    r1 = (((r1 << 24u)) >= 32u ? 0u : ((r1) << (((r1 << 24u)) & 31u)));
    r1 = (r1) | ((r4 << 16u));
    r1 = (r1) | ((r3 << 8u));
    r1 = (r1) | (r2);
    _cfg_wr32((r8 + 0xc4u), r1);
    if (N != V) { goto L_002f892c; }
L_002f8b34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032814c, 592)
// 142 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0032814c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032814c");
extern "C" u32 __h18_lift_0032814c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r0;
    r11 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032837c; }
    r0 = _cfg_rd32((r2 + 0x4u));
    s[3] = 0x3eaaaaabu;
    r3 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r3 + 0x38u));
    _cfg_wr32((sp + 0x4u), r4);
    r3 = _cfg_rd32((r0 + 0x58u));
    r3 = (r3) | (0x20u);
    _cfg_wr32((r0 + 0x58u), r3);
    r0 = _cfg_rd32((r2 + 0x4u));
    r4 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r5 = _cfg_rd32((r2 + 0x3cu));
    r2 = (r3) | (0x4u);
    _cfg_wr32((sp + 0x8u), r5);
    _cfg_wr32((r0 + 0x58u), r2);
    lr = _cfg_rd32((r1 + 0x8cu));
    s[2] = _cfg_rd32((r1 + 0x78u));
    s[1] = _cfg_rd32((r1 + 0x7cu));
    s[0] = lr;
    s[4] = _cfg_rd32((r1 + 0x90u));
    r5 = _cfg_rd32((sp + 0x8u));
    r12 = (lr) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r7 = (r12 << 2u);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    r3 = s[2];
    _cfg_wr32(sp, s[1]);
    if (!C || Z) { goto L_00328334; }
    r1 = _cfg_rd32(sp);
    s[1] = 0x40000000u;
    s[2] = 0x40400000u;
    s[6] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[7] = 0x437f0000u;
    s[5] = 0x0u;
    r1 = (lr) - (r1);
    r2 = (~(0xff000000u));
    _cfg_wr32((sp + 0xcu), r1);
L_0032821c:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N == V) { goto L_0032823c; }
    s[3] = r0;
    s[4] = r3;
    s[8] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[8]) / _cfg_f32(s[4]));
    goto L_00328264;
L_0032823c:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { s[3] = s[6]; }
    if (Z || (N != V)) { goto L_00328264; }
    r1 = (lr) - (r0);
    s[4] = r1;
    s[3] = _cfg_rd32((sp + 0xcu));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[8]));
L_00328264:;
    r10 = (~(0xff000000u));
    r1 = (r4) + (0x4u);
    r6 = _cfg_rev32(r10);
    r8 = _cfg_rev32(r10);
    r9 = _cfg_rev32(r10);
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    r6 = (r6 >> 24u);
    _cfg_wr8(r4, r6);
    r8 = (r8 >> 16u);
    _cfg_wr8((r4 + 0x1u), r8);
    r9 = (r9 >> 8u);
    _cfg_wr8((r4 + 0x2u), r9);
    r10 = _cfg_rev32(r10);
    r0 = (r0) + (0x1u);
    _cfg_wr8((r4 + 0x3u), r10);
    s[4] = static_cast<u32>(_cfg_f32(s[4]));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r6 = s[4];
    r6 = (r2) | ((r6 << 24u));
    r8 = _cfg_rev32(r6);
    r9 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r6);
    r8 = (r8 >> 24u);
    r9 = (r9 >> 16u);
    _cfg_wr8(r1, r8);
    _cfg_wr8((r1 + 0x1u), r9);
    r10 = (r10 >> 8u);
    _cfg_wr8((r1 + 0x2u), r10);
    r6 = _cfg_rev32(r6);
    r10 = _cfg_rev32(r2);
    _cfg_wr8((r1 + 0x3u), r6);
    r8 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    r1 = (r4) + (0xcu);
    _cfg_wr32((r6 + 0x8u), r8);
    r6 = _cfg_rev32(r2);
    r8 = _cfg_rev32(r2);
    r10 = (r10 >> 24u);
    r6 = (r6 >> 16u);
    _cfg_wr8(r1, r10);
    r9 = _cfg_rev32(r2);
    r8 = (r8 >> 8u);
    _cfg_wr8((r1 + 0x1u), r6);
    _cfg_wr8((r1 + 0x2u), r8);
    _cfg_wr8((r1 + 0x3u), r9);
    _cfg_wr32(r5, s[5]);
    _cfg_wr32((r5 + 0x8u), s[0]);
    _cfg_wr32((r5 + 0x10u), s[1]);
    _cfg_wr32((r5 + 0x18u), s[2]);
    r4 = (r4) + (0x10u);
    r5 = (r5) + (0x20u);
    if (!C) { goto L_0032821c; }
L_00328334:;
    (void)_cfg_sub_f(r11, 0x1u, N, Z, C, V);
    r6 = 0x1u;
    if (C && !Z) { r9 = (r7 << 3u); }
    if (C && !Z) { r8 = (r7 << 2u); }
    if (!C || Z) { goto L_0032837c; }
L_00328348:;
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = r8;
    r0 = r4;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + ((r7 << 2u));
    r2 = r9;
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r11, N, Z, C, V);
    r5 = (r5) + ((r7 << 3u));
    if (!C) { goto L_00328348; }
L_0032837c:;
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

// DECOMP_FUNC(0x0026407c, 596)
// 148 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0026407c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026407c");
extern "C" u32 __h18_lift_0026407c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0x18u);
    r5 = r8;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00264118; }
L_0026409c:;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00264108; }
    r6 = (r0) + (0x14u);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _a = (r6 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_002640bc:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r3, r2, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_002640bc; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002640e8; }
    r2 = r0;
    r0 = (r0) + (0x4u);
    r3 = (sp) + (0x8u);
    r0 = __h18_call_002b780c(r0, r1, r2, r3);
L_002640e8:;
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r6 + 0x8u), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32((r0 + 0xcu), r8); }
L_00264108:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0026409c; }
L_00264118:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00264194; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026418c; }
L_00264140:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = (r0) + ((r5 << 2u));
    r7 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026417c; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r6, r8);
L_0026417c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00264140; }
L_0026418c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00264194:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00264210; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00264208; }
L_002641bc:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r6 = (r0) + ((r5 << 2u));
    r7 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002641f8; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r6, r8);
L_002641f8:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002641bc; }
L_00264208:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00264210:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026426c; }
L_00264220:;
    r0 = _cfg_rd32(r4);
    r6 = (r0) + ((r5 << 2u));
    r7 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026425c; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r6, r8);
L_0026425c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00264220; }
L_0026426c:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a409c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x20u));
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x464b84u;
    r1 = _cfg_rd32(r0);
    r0 = (r0) - (0x8u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002abdb0(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210d3c, 600)
// 148 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00210d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00210d3c");
extern "C" u32 __h18_lift_00210d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xcfu;
    r0 = 0x43dad0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r4 = _cfg_rd32(r0);
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = _cfg_rd32((r4 + 0x138u));
    r1 = 0x97u;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r4 + 0x128u));
    r7 = (r4) + (0x100u);
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210df0; }
    r0 = __h18_call_00259a54(r0, r1, r2, r3);
    r1 = 0x1u;
    r3 = r0;
    r2 = 0x0u;
    _cfg_wr32(sp, r1);
    r1 = r2;
    r0 = (r4) + (0x3cu);
    r0 = __h18_call_002ec1b8(r0, r1, r2, r3);
    r3 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = r3;
    r1 = (r4) + (0x50u);
    r0 = __h18_call_00259a70(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r2 = (r4) + (0x64u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_001eb788(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00210df0; }
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = (r4) + (0x78u);
    r0 = __h18_call_002e1584(r0, r1, r2, r3);
L_00210df0:;
    r0 = _cfg_rd8((r7 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210f7c; }
    r10 = 0x44ea00u;
    r9 = _cfg_rd32((r4 + 0x90u));
    s[16] = _cfg_rd32((r4 + 0x94u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00210e6c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r8);
L_00210e6c:;
    r0 = 0xbu;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r9;
    r2 = 0x12u;
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = _cfg_rd32((r4 + 0x148u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd32((r4 + 0xb0u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r3 = _cfg_rd32((r4 + 0x138u));
    r0 = (r4) + (0x8cu);
    r0 = __h18_call_002d669c(r0, r1, r2, r3);
    r0 = (r4) + (0x130u);
    r2 = _cfg_rd32((r4 + 0x12cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r6, 0xbu, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r2);
    r3 = (r0) & (0x4u);
    r12 = (r0) & (0x2u);
    r3 = (r3 >> 2u);
    r2 = (r12 >> 1u);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (r0) & (0x1u);
    r0 = (sp) + (0xcu);
    if (N != V) { r6 = 0xbu; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x8cu);
    r0 = __h18_call_00309e90(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0x41u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210f24; }
    r0 = _cfg_rd32((r4 + 0x13cu));
    r1 = _cfg_rd32((r4 + 0x14cu));
    r2 = _cfg_rd32((r4 + 0x144u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    { u32 _a = (r4 + 0xacu); u32 _wb = (r4 + 0xacu); r1 = _cfg_rd32(_a); r4 = _wb; }
    { u32 _a = (r4 + 0x4u); u32 _wb = (r4 + 0x4u); r0 = _cfg_rd32(_a); r4 = _wb; }
    { u32 _a = (r4 + 0x84u); u32 _wb = (r4 + 0x84u); r2 = _cfg_rd32(_a); r4 = _wb; }
    r3 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_002ec288(r0, r1, r2, r3);
L_00210f24:;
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
    if (Z) { goto L_00210f68; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r8);
L_00210f68:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
L_00210f7c:;
    sp = (sp) + (0x18u);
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
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c07cc, 600)
// 148 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002c07cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c07cc");
extern "C" u32 __h18_lift_002c07cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r9 = r0;
    r8 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    s[18] = s[2];
    sp = (sp) - (0x2cu);
    r0 = __h18_call_0012d23c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r6 = (r0) + (0x8u);
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = r9;
    r0 = __h18_call_0012d53c(r0, r1, r2, r3);
    r6 = r0;
    _cfg_wr8((r0 + 0x8u), r8);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x10u), s[18]);
    r0 = (r0) + (0x4u);
    r8 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = 0x0u;
    _cfg_wr8((sp + 0x8u), r8);
    r1 = (sp) + (0x18u);
    r2 = sp;
    _cfg_wr8((sp + 0x9u), r8);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr8((sp + 0x24u), r8);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r4 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x1cu), r8);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32(sp, r7);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_002c08b0; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr8((sp + 0x1cu), r0);
    _cfg_wr32(sp, r2);
L_002c08b0:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c08ec; }
    r7 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c08ec; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c08ec:;
    r0 = (r4) + (0x18u);
    r1 = sp;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r6);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_002c0920; }
    r2 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x20u), r6);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((sp + 0x24u));
    _cfg_wr8((sp + 0x24u), r0);
    _cfg_wr8((sp + 0x4u), r2);
L_002c0920:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0960; }
    r0 = _cfg_rd8((sp + 0x4u));
    r6 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0960; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c0960:;
    r0 = r4;
    r1 = r9;
    r0 = __h18_call_002c03ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c09b0; }
    r0 = _cfg_rd8((sp + 0x24u));
    r6 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c09b0; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c09b0:;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c09f0; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r6 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c09f0; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c09f0:;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x68u), r1);
    _cfg_wr32((r4 + 0x78u), r2);
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x88u), r0);
    sp = (sp) + (0x2cu);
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

// DECOMP_FUNC(0x003914b8, 600)
// 148 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_003914b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003914b8");
extern "C" u32 __h18_lift_003914b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x30u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { goto L_003916fc; }
    r9 = 0x44ea00u;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_00391548; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_00391548:;
    r0 = 0x81u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = 0x7u;
    r1 = 0x3au;
    r0 = 0x2u;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = (r5) + (0x240u);
    /* nop/hint */
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r7 = _cfg_rd32((r5 + 0x244u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003915c4; }
L_00391590:;
    r6 = 0x0u;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r2 = (r8) + (r4);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
    r3 = r6;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_00390be8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00391590; }
L_003915c4:;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r1 = r0;
    r2 = r4;
    r0 = (r5) + (0x2e8u);
    r0 = __h18_call_0023347c(r0, r1, r2, r3);
    r4 = (r5) + (0x2e8u);
    r7 = 0x81u;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x58u));
    r5 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x54u));
    r6 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x56u));
    r1 = _cfg_rd8((r4 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00391628; }
    r5 = (~(0x0u));
    r6 = r5;
    r0 = r5;
L_00391628:;
    r1 = (sp) + (0x24u);
    _cfg_wr32((sp + 0x20u), r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r10);
    }
    r1 = 0x48u;
    r2 = 0x49u;
    _cfg_wr32((sp + 0x14u), r1);
    r3 = 0x47u;
    _cfg_wr32((sp + 0x10u), r2);
    r7 = 0x4bu;
    r8 = (sp) + (0x18u);
    _cfg_wr32((sp + 0xcu), r3);
    r0 = 0x4au;
    _cfg_wr32(sp, r7);
    r1 = (sp) + (0x4u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r12 = 0x4du;
    r6 = 0x4cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x50u));
    r3 = 0x3au;
    r1 = r2;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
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
    if (Z) { goto L_003916c8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_003916c8:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    sp = (sp) + (0x30u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
L_003916fc:;
    sp = (sp) + (0x30u);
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

// DECOMP_FUNC(0x00137314, 604)
// 147 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00137314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00137314");
extern "C" u32 __h18_lift_00137314(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r0) & (0x1fu);
    r8 = 0x1u;
    r6 = 0x4c6290u;
    r1 = (r6) + ((r1 << 2u));
    r4 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013734c; }
L_00137338:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x40u)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00137338; }
L_0013734c:;
    r0 = _cfg_rd32((r6 + 0x9cu));
    r7 = 0x4652a0u;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0013736c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r7);
    r0 = (r1) - (r0);
    _cfg_wr32((r4 + 0xcu), r0);
L_0013736c:;
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = (r5) + (0x10u);
    r3 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd32((r4 + 0x18u));
    r12 = ((r3 << 3u)) - (r3);
    r3 = ((r0 << 3u)) - (r0);
    r0 = (r2) + ((r12 << 2u));
    r2 = (r3 << 2u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00137480; }
    r10 = 0x8025eu;
    r11 = 0x4652a4u;
    r3 = 0x0u;
    r12 = (r10) - (0x80000u);
L_001373b8:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = (r1) + (r2);
    r1 = ((r1 << 3u)) - (r1);
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00137470; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00137450; }
    r1 = _cfg_rd32((r4 + 0xcu));
    r8 = _cfg_rd32((r0 + 0x8u));
    r9 = (r1) & (0x8u);
    r8 = (r8) & (0x8u);
    (void)_cfg_sub_f(r8, r9, N, Z, C, V);
    if (Z) { goto L_00137438; }
    r8 = _cfg_rd32((r6 + 0x9cu));
    (void)_cfg_sub_f(r8, r4, N, Z, C, V);
    if (!Z) { goto L_00137420; }
    r8 = _cfg_rd32(r11);
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (C) { goto L_0013742c; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r10);
    }
    r8 = (r1) + (0x8u);
    _cfg_wr32(r7, r8);
    goto L_0013742c;
L_00137420:;
    r8 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
L_0013742c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) + (0x8u);
    _cfg_wr32((r4 + 0xcu), r1);
L_00137438:;
    r8 = _cfg_rd32((r4 + 0x14u));
    r9 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) - (r8);
    r1 = (r1) + (r9);
    r8 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
L_00137450:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r9 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r9);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x14u), r0);
L_00137470:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C && !Z) { goto L_001373b8; }
L_00137480:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x8u));
    r0 = (r1) + (r3);
    r1 = (r5) + (0x10u);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001374d4; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = ((r0 << 3u)) - (r0);
    r1 = (r1) + ((r0 << 2u));
    r0 = r4;
    r0 = __h18_call_002aa8b0(r0, r1, r2, r3);
L_001374d4:;
    r0 = _cfg_rd32((r6 + 0x9cu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0013754c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32(r7);
    r0 = (r0) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013755c; }
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r6 + 0xa0u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_00137544; }
    r0 = _cfg_rd8((r6 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00137544; }
    r0 = _cfg_rd8((r6 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00137544; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x11u), r0);
    r0 = __h18_call_002ba5f8(r0, r1, r2, r3);
L_00137544:;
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
    return __h18_call_0013af88(r0, r1, r2, r3);
L_0013754c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x20u), r0);
L_0013755c:;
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

// DECOMP_FUNC(0x001dbb54, 604)
// 146 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_001dbb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dbb54");
extern "C" u32 __h18_lift_001dbb54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    s[19] = s[0];
    s[16] = s[1];
    sp = (sp) - (0x10u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbd90; }
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[24] = 0x0u;
    _cfg_vcmp_f(s[0], s[24], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_001dbb9c; }
    r0 = _cfg_rd32((r4 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbd90; }
L_001dbb9c:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dbbc0; }
    r0 = __h18_call_002b89a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001dbd90; }
L_001dbbc0:;
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[2] = _cfg_rd32((r4 + 0x58u));
    s[0] = _cfg_rd32((r4 + 0x38u));
    r0 = _cfg_rd8((r4 + 0x31u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[20] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1cu);
    s[21] = _cfg_rd32((r4 + 0x3cu));
    if (!Z) { s[16] = _cfg_rd32((r4 + 0x2cu)); }
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    }
    s[19] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[19]));
    if (!Z) { goto L_001dbc00; }
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = 0x3f000000u;
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
L_001dbc00:;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    s[25] = 0x437f0000u;
    s[22] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dbcb8; }
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[25]));
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[25]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[0];
    r1 = (r0) + ((r0 << 8u));
    r2 = s[1];
    r0 = (r0) + ((r1 << 8u));
    r5 = (r2) + ((r0 << 8u));
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[4] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[18]));
    s[6] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[17]));
    s[12] = s[24];
    s[15] = s[22];
    r3 = r5;
    r2 = r3;
    s[11] = s[21];
    s[8] = s[21];
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    s[14] = s[12];
    s[13] = s[12];
    s[10] = s[4];
    s[9] = s[6];
    s[7] = s[1];
    s[5] = s[21];
    s[3] = s[0];
    s[2] = s[21];
    _cfg_wr32((sp + 0x4u), s[12]);
    r1 = r2;
    _cfg_wr32(sp, s[15]);
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001dbcb8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x84u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001dbd90; }
    r0 = _cfg_rd8((r4 + 0x8du));
    s[23] = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001dbcf8; }
    s[23] = _cfg_rd32((r4 + 0x28u));
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001dbd90; }
L_001dbcf8:;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[25]));
    s[1] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[25]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[0];
    r1 = s[1];
    r2 = (r0) + ((r0 << 8u));
    r0 = (r0) + ((r2 << 8u));
    r5 = (r1) + ((r0 << 8u));
    r0 = _cfg_rd32((r4 + 0x80u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[4] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[18]));
    s[6] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[17]));
    s[12] = s[24];
    s[15] = s[22];
    r3 = r5;
    r2 = r3;
    s[11] = s[21];
    s[8] = s[21];
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    s[14] = s[12];
    s[13] = s[12];
    s[10] = s[4];
    s[9] = s[6];
    s[7] = s[1];
    s[5] = s[21];
    s[3] = s[0];
    s[2] = s[21];
    _cfg_wr32((sp + 0x4u), s[12]);
    r1 = r2;
    _cfg_wr32(sp, s[15]);
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001dbd90:;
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
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010c2d4, 608)
// 151 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0010c2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c2d4");
extern "C" u32 __h18_lift_0010c2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r4;
    r9 = 0x40u;
L_0010c2e4:;
    r0 = 0x4e1f68u;
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (C) { goto L_0010c334; }
    r1 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r1 << 4u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0xbcu);
    r5 = r0;
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c334; }
    _cfg_wr32((r0 + 0x48u), r9);
    r1 = _cfg_rd32((r0 + 0x44u));
    r0 = __h18_call_002bd3fc(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr32((r5 + 0x44u), r8);
    r0 = __h18_call_00121ad8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_0010c334:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0010c2e4; }
    r0 = 0x4e1f68u;
    r4 = 0x0u;
    goto L_0010c354;
L_0010c34c:;
    /* nop */
    if (C) { goto L_0010c3a8; }
L_0010c354:;
    r1 = ((r4 << 4u)) - (r4);
    r0 = (r0) + ((r1 << 2u));
    r5 = (r0) + (0x400u);
    r0 = _cfg_rd32((r0 + 0x60cu));
    r5 = (r5) + (0x1fcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c3a8; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (C) { goto L_0010c390; }
    _cfg_wr32((r5 + 0x34u), r8);
    _cfg_wr8((r5 + 0x39u), r9);
    _cfg_wr8((r5 + 0x38u), r8);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = r5;
    r0 = __h18_call_002bd3fc(r0, r1, r2, r3);
L_0010c390:;
    r0 = r5;
    _cfg_wr32((r5 + 0x2cu), r8);
    r0 = __h18_call_00121ad8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_0010c3a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { r0 = 0x4e1f68u; }
    if (N != V) { goto L_0010c34c; }
    r0 = 0x4e1f68u;
    r4 = 0x0u;
    goto L_0010c3cc;
L_0010c3c4:;
    /* nop */
    if (C) { goto L_0010c42c; }
L_0010c3cc:;
    r0 = (r0) + ((r4 << 4u));
    r5 = (r0) + (0x400u);
    r0 = _cfg_rd8((r0 + 0x682u));
    r5 = (r5) + (0x274u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c42c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0010c404; }
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
L_0010c404:;
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr8((r5 + 0xeu), r8);
    if (C) { goto L_0010c42c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_002bdc08(r0, r1, r2, r3); }
    _cfg_wr32((r5 + 0x8u), r8);
    _cfg_wr8((r5 + 0xdu), r9);
    _cfg_wr8((r5 + 0xcu), r8);
L_0010c42c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { r0 = 0x4e1f68u; }
    if (N != V) { goto L_0010c3c4; }
    r0 = 0x4e1f68u;
    r5 = 0x0u;
    goto L_0010c450;
L_0010c448:;
    /* nop */
    if (C) { goto L_0010c51c; }
L_0010c450:;
    r1 = ((r5 << 4u)) - (r5);
    r0 = (r0) + ((r1 << 2u));
    r7 = (r0) + (0x400u);
    r0 = _cfg_rd8((r0 + 0x6ceu));
    r7 = (r7) + (0x294u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0010c51c; }
L_0010c470:;
    r6 = (r7) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c494; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
L_0010c494:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0010c470; }
    r0 = _cfg_rd8((r7 + 0x3bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c4c8; }
    r0 = r7;
    r0 = __h18_call_00121ad8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x30u));
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x34u), r8);
    _cfg_wr8((r7 + 0x3bu), r8);
L_0010c4c8:;
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    _cfg_wr8((r7 + 0x3au), r8);
    if (C) { goto L_0010c51c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0010c51c; }
L_0010c4e0:;
    r0 = (r7) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_002bdc08(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0010c4e0; }
    r0 = _cfg_rd8((r7 + 0x3bu));
    _cfg_wr8((r7 + 0x38u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c51c; }
    r1 = _cfg_rd32((r7 + 0x34u));
    r0 = r7;
    r0 = __h18_call_002bd3fc(r0, r1, r2, r3);
L_0010c51c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { r0 = 0x4e1f68u; }
    if (N != V) { goto L_0010c448; }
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

// DECOMP_FUNC(0x0028e974, 612)
// 152 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0028e974(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_0028e974");
extern "C" u32 __h18_lift_0028e974(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r6 = r1;
    r7 = r2;
    r5 = r3;
    r1 = 0x8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    { u32 _a = (sp + 0x40u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r0 + 0x4u));
    s[16] = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0xa38u));
    r10 = _cfg_rd8((r4 + 0x8u));
    r11 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_002c4bf0(r0, r1, r2, r3);
    r0 = __h18_call_002d6560(r0, r1, r2, r3);
    r0 = __h18_call_002e2040(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x2cu), r0); }
    if (Z) { goto L_0028ea70; }
    r2 = _cfg_rd8((r4 + 0x2du));
    r1 = 0x0u;
    r0 = 0x3u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x2cu), r1);
    if (Z) { goto L_0028ea0c; }
    r1 = (0x28e9f4u) + (0x1e0u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    goto L_0028ea70;
L_0028ea0c:;
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (Z) { goto L_0028eabc; }
    (void)_cfg_sub_f(r5, 0xbu, N, Z, C, V);
    if (Z) { goto L_0028eae0; }
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z) { goto L_0028eaf8; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0028eb10; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0028eb10; }
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0028eb10; }
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x11u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x12u, N, Z, C, V); }
    if (Z) { goto L_0028eb10; }
    r12 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = 0x0u;
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x3u;
L_0028ea6c:;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
L_0028ea70:;
    /* nop/hint */
    r0 = __h18_call_002d6560(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e2040(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xa11u));
    r1 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x9u), r5); }
    if (!Z) { _cfg_wr8((r4 + 0x9u), r0); }
    r0 = _cfg_rd8((r4 + 0x34u));
    _cfg_wr32((r4 + 0xcu), r8);
    _cfg_wr32((r4 + 0x18u), s[16]);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x1cu), r1);
    if (Z) { goto L_0028eb44; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0028eb28; }
    goto L_0028eb44;
L_0028eabc:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028ea70;
L_0028eae0:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = 0x3u;
    goto L_0028ea6c;
L_0028eaf8:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = (~(0x0u));
    r1 = 0x4u;
    goto L_0028ea6c;
L_0028eb10:;
    r12 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r3 = 0x0u;
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x4u;
    goto L_0028ea6c;
L_0028eb28:;
    r1 = _cfg_rd8((r4 + 0x35u));
    r0 = (r8) & ~(0x8u);
    _cfg_wr32((r4 + 0xcu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x0u; }
    if (!Z) { _cfg_wr8((r4 + 0xau), r9); }
    if (!Z) { goto L_0028eb64; }
L_0028eb44:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xau), r9);
    if (Z) { goto L_0028eb64; }
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0x2u, N, Z, C, V); }
    r0 = 0x2u;
    if (Z) { _cfg_wr8((r4 + 0x8u), r0); }
    goto L_0028eb6c;
L_0028eb64:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x8u), r0);
L_0028eb6c:;
    _cfg_logic_f((r8) & (0x1u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0028eb88; }
    _cfg_logic_f((r11) & (0x1u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0028eb90; }
L_0028eb88:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r0);
L_0028eb90:;
    /* nop/hint */
    r0 = __h18_call_00309b64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0028ebb8; }
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0028ebc8; }
L_0028ebb8:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (Z) { _cfg_wr8((r4 + 0x8u), r0); }
L_0028ebc8:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x0014e9f4, 616)
// 149 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0014e9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014e9f4");
extern "C" u32 __h18_lift_0014e9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r6 = 0x464af0u;
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ec40; }
    r0 = (r6) + (0x80u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ec40; }
    r5 = _cfg_rd32((sp + 0x38u));
    r4 = 0x472180u;
    r0 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = r0;
    _cfg_wr32((sp + 0x18u), r0);
    if (Z) { goto L_0014ea5c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0014ea48:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_0014ea60; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014ea48; }
L_0014ea5c:;
    r5 = r7;
L_0014ea60:;
    r0 = (r5) + (0x164u);
    r4 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r11 = (0x14ea74u) + (0x1dcu);
    r0 = (r1) - (r0);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { r8 = 0x274u; }
    if (N == V) { goto L_0014ec3c; }
L_0014ea80:;
    r0 = _cfg_rd32((r5 + 0x164u));
    r9 = 0x0u;
    r2 = r9;
    r6 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = _cfg_rd32((r6 + 0x8u));
L_0014ea94:;
    r1 = (r8) + ((r2 << 2u));
    r1 = (r1) + (r0);
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    if (Z) { r1 = r7; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ead0; }
    r12 = _cfg_rd32((r1 + 0x8u));
    r3 = (r1) + (0x8u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r12); }
    if (Z) { r3 = r7; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r9) + (0x1u); }
L_0014ead0:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0014ea94; }
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014ec24; }
    r1 = _cfg_rd32((r0 + 0x170u));
    r10 = r7;
    r1 = (r1) & (0xffu);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0014ec24; }
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r9 = r11;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (sp) + (0x8u);
    if (!Z) { (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V); }
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r1);
    if (Z) { goto L_0014eb5c; }
    r0 = r11;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = r9;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0014eb5c; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
    goto L_0014eb60;
L_0014eb5c:;
    r0 = 0x0u;
L_0014eb60:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ec24; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000000u), N, Z);
    if (Z) { r0 = 0x0u; }
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014ebfc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0014ebb0; }
    r0 = 0x464af0u;
    r1 = 0x0u;
    r2 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014eba8; }
    s[0] = _cfg_rd32((r0 + 0x64u));
    r0 = r6;
    r0 = __h18_call_002a34a4(r0, r1, r2, r3);
L_0014eba8:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x18u), r0);
L_0014ebb0:;
    r6 = _cfg_rd32((sp + 0x38u));
    r9 = 0x472288u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ebe4; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0014ebd0:;
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (Z) { goto L_0014ebe8; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014ebd0; }
L_0014ebe4:;
    r6 = r10;
L_0014ebe8:;
    r0 = 0x1u;
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r6 + 0x21cu), r0);
    goto L_0014ec24;
L_0014ebfc:;
    r0 = 0x464af0u;
    r1 = 0x0u;
    r2 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ec1c; }
    s[0] = _cfg_rd32((r0 + 0x60u));
    r0 = r6;
    r0 = __h18_call_002a34a4(r0, r1, r2, r3);
L_0014ec1c:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x18u), r0);
L_0014ec24:;
    r0 = _cfg_rd32((r5 + 0x168u));
    r1 = _cfg_rd32((r5 + 0x164u));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_0014ea80; }
L_0014ec3c:;
    r0 = _cfg_rd32((sp + 0x18u));
L_0014ec40:;
    sp = (sp) + (0x3cu);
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

// DECOMP_FUNC(0x0029960c, 616)
// 153 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029960c");
extern "C" u32 __h18_lift_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    sp = (sp) - (0x3cu);
    if (!Z) { goto L_00299624; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
L_00299624:;
    r6 = 0x0u;
    r0 = _cfg_rd32((r4 + 0xeu));
    r7 = r6;
    r5 = r6;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r4 + 0x12u));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x16u));
    _cfg_wr32((r4 + 0x24u), r0);
    r0 = _cfg_rd16((r4 + 0x1au));
    _cfg_wr16((r4 + 0x28u), r0);
L_00299650:;
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_00299678; case 1u: goto L_00299680; case 2u: goto L_00299688; case 3u: goto L_00299690; case 4u: goto L_00299698; case 5u: goto L_002996a0; case 6u: goto L_002996a8; default: break; } }
    goto L_002996ac;
L_00299678:;
    r0 = _cfg_rd16(r4);
    goto L_002996ac;
L_00299680:;
    r0 = _cfg_rd16((r4 + 0x2u));
    goto L_002996ac;
L_00299688:;
    r0 = _cfg_rd16((r4 + 0x4u));
    goto L_002996ac;
L_00299690:;
    r0 = _cfg_rd16((r4 + 0x6u));
    goto L_002996ac;
L_00299698:;
    r0 = _cfg_rd16((r4 + 0x8u));
    goto L_002996ac;
L_002996a0:;
    r0 = _cfg_rd16((r4 + 0xau));
    goto L_002996ac;
L_002996a8:;
    r0 = _cfg_rd16((r4 + 0xcu));
L_002996ac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029972c; }
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029972c; }
    r1 = _cfg_rd16((r4 + 0x20u));
    r2 = _cfg_rd8s((r0 + 0x61u));
    r1 = (r1) + (r2);
    _cfg_wr16((r4 + 0x20u), r1);
    r1 = _cfg_rd16((r4 + 0x22u));
    r2 = _cfg_rd8s((r0 + 0x62u));
    r1 = (r1) + (r2);
    _cfg_wr16((r4 + 0x22u), r1);
    r1 = _cfg_rd16((r4 + 0x24u));
    r2 = _cfg_rd8s((r0 + 0x63u));
    r1 = (r1) + (r2);
    _cfg_wr16((r4 + 0x24u), r1);
    r1 = _cfg_rd16((r4 + 0x26u));
    r2 = _cfg_rd8s((r0 + 0x64u));
    r1 = (r1) + (r2);
    _cfg_wr16((r4 + 0x26u), r1);
    r1 = _cfg_rd16((r4 + 0x28u));
    r2 = _cfg_rd8s((r0 + 0x65u));
    r1 = (r1) + (r2);
    _cfg_wr16((r4 + 0x28u), r1);
    r1 = _cfg_rd16((r0 + 0x66u));
    r0 = _cfg_rd16((r0 + 0x68u));
    r1 = (r1) + (r6);
    r0 = (r0) + (r7);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_0029972c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_00299650; }
    r0 = 0x3e7u;
    r1 = _cfg_rd16s((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r1 = r0; }
    if (N != V) { goto L_00299754; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_00299754:;
    _cfg_wr16((r4 + 0x20u), r1);
    r1 = _cfg_rd16s((r4 + 0x24u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_00299770; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_00299770:;
    _cfg_wr16((r4 + 0x24u), r1);
    r1 = _cfg_rd16s((r4 + 0x26u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_0029978c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0029978c:;
    _cfg_wr16((r4 + 0x26u), r1);
    r1 = _cfg_rd16s((r4 + 0x28u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_002997a8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_002997a8:;
    _cfg_wr16((r4 + 0x28u), r1);
    r1 = _cfg_rd16s((r4 + 0x22u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002997c4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    r0 = r1;
L_002997c4:;
    _cfg_wr16((r4 + 0x22u), r0);
    r1 = 0x0u;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_003c2078(r0, r1, r2, r3);
    r5 = (sp) + (0x18u);
    { u32 _b = r5;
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
    r2 = (sp) + (0x8u);
    r1 = (r4) + (0x1cu);
    r0 = _cfg_rd8((r4 + 0x76u));
    r0 = __h18_call_003c1cdc(r0, r1, r2, r3);
    r2 = (r4) + (0x34u);
    r0 = _cfg_rd16((r4 + 0x1cu));
    r1 = _cfg_rd16((r4 + 0x1eu));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r5 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r0) + (r6);
    r1 = (r1) + (r7);
    _cfg_wr16((r4 + 0x1cu), r0);
    _cfg_wr16((r4 + 0x1eu), r1);
    r1 = (sp) + (0x28u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd16((r4 + 0xcu));
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x6au)); }
    r2 = 0x9u;
    r1 = (sp) + (0x28u);
    _cfg_wr16((sp + 0x38u), r0);
    r0 = (r4) + (0x1cu);
    r0 = __h18_call_002dad3c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x2au));
    r0 = _cfg_rd16s((r4 + 0x1cu));
    r2 = _cfg_rd16s((r4 + 0x1eu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = r1; }
    r1 = _cfg_rd16s((r4 + 0x2cu));
    _cfg_wr16((r4 + 0x2au), r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r2; }
    _cfg_wr16((r4 + 0x2cu), r1);
    sp = (sp) + (0x3cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108840, 624)
// 142 ARM instructions through unconditional pop; 56 trailing data bytes.
// DECOMP_FUNC(0x00108840, 568)
extern "C" u32 __h18_lift_00108840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00108840");
extern "C" u32 __h18_lift_00108840(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x18u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108a6c; }
    r0 = _cfg_rd8((r0 + 0x2bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108a70; }
    r0 = _cfg_rd8((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108a6c; }
    r1 = (0x108880u) + (0x1f8u);
    s[2] = 0x3e051eb8u;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r6 = sp;
    r5 = _cfg_rd32((r1 + 0x10u));
    r1 = _cfg_rd32((r1 + 0x14u));
    s[1] = 0x3de147b0u;
    _cfg_wr32((sp + 0x10u), r5);
    _cfg_wr32((sp + 0x14u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108978; }
    r0 = _cfg_rd32((r4 + 0x20u));
    s[0] = _cfg_rd32((r4 + 0x28u));
    r1 = (r0) + (0x1u);
    r0 = s[0];
    _cfg_wr32((r4 + 0x20u), r1);
    (void)_cfg_sub_f(r0, 0x3e800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001088d8; }
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x28u), s[0]);
L_001088d8:;
    r0 = s[0];
    s[3] = 0x3e800000u;
    (void)_cfg_sub_f(r0, 0x3e800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[2] = s[0]; }
    if (Z || (N != V)) { s[2] = s[3]; }
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r0 = s[0];
    _cfg_wr32((r4 + 0x28u), s[2]);
    (void)_cfg_sub_f(r0, 0x3e800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00108910; }
    s[2] = _cfg_rd32((r4 + 0x30u));
    s[4] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
L_00108910:;
    r0 = s[0];
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x3e800000u, N, Z, C, V);
    if (Z || (N != V)) { s[0] = s[3]; }
    _cfg_wr32((r4 + 0x2cu), s[0]);
L_00108924:;
    r0 = _cfg_rd8s((r6 + r5));
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0010894c; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x54u);
    _cfg_wr8((r0 + 0x85u), r1);
L_0010894c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00108924; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xe8u);
    r0 = _cfg_rd8s((r0 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0xc00u); }
    if (Z) { r0 = (r0) + (0x174u); }
    if (!Z) { goto L_00108a64; }
    goto L_00108a60;
L_00108978:;
    s[0] = _cfg_rd32((r4 + 0x28u));
    r1 = 0x3ec28f5cu;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0010899c; }
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[4] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x28u), s[0]);
L_0010899c:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { s[2] = s[0]; }
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r1 = 0x3eb851ecu;
    r0 = s[0];
    if (!Z && (N == V)) { s[2] = 0x3ec28f5cu; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), s[2]);
    if (N == V) { goto L_001089d4; }
    s[2] = _cfg_rd32((r4 + 0x30u));
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
L_001089d4:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3eb851ecu; }
    r0 = (r4) + (0xc00u);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = (r0) + (0x174u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00108a64; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x20u), r0);
    if (Z) { r0 = 0x100025au; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r5 = 0x0u;
L_00108a18:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd8s((r6 + r5));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00108a3c; }
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x54u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_00108a3c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00108a18; }
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0xe8u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0xe00u); }
    if (Z) { goto L_00108a64; }
L_00108a60:;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_00108a64:;
    r0 = 0x1u;
    r0 = __h18_call_00113318(r0, r1, r2, r3);
L_00108a6c:;
    r0 = 0x0u;
L_00108a70:;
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

// DECOMP_FUNC(0x00196c70, 624)
// 146 ARM instructions through unconditional pop; 40 trailing data bytes.
extern "C" u32 __h18_lift_00196c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00196c70");
extern "C" u32 __h18_lift_00196c70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dd68u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r10 = (r0) + (0x13u);
    r0 = _cfg_rd8((r0 + 0x13u));
    r1 = 0x1u;
    r2 = (r0) & (0x7fu);
    r0 = (r1) & ~((r0 >> 7u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { goto L_00196ce0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x789cu;
    r1 = _cfg_rd32((r0 + r4));
    if (Z) { goto L_00196ccc; }
    r0 = (r4) + (0x6c00u);
    r3 = 0x1f5eacu;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    goto L_00196ce0;
L_00196ccc:;
    r0 = (r4) + (0x6c00u);
    r3 = 0x2dc738u;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00196ce0:;
    r0 = _cfg_rd8(r10);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00196d38; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x789cu;
    r1 = _cfg_rd32((r0 + r4));
    if (Z) { goto L_00196d24; }
    r0 = (r4) + (0x6c00u);
    r3 = 0x1b15a4u;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00196d38;
L_00196d24:;
    r0 = (r4) + (0x6c00u);
    r3 = 0x219164u;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00196d38:;
    r0 = _cfg_rd8(r10);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00196e54; }
    r9 = (r4) + (0x7800u);
    r9 = (r9) + (0x9cu);
    r5 = 0x0u;
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0x3u; }
    if (!C || Z) { goto L_00196e10; }
L_00196d64:;
    r0 = (r4) + ((r5 << 1u));
    r8 = (r0) + (0x6c00u);
    r6 = 0x0u;
    r0 = _cfg_rd16((r8 + 0xe2u));
    r7 = (r4) + ((r0 << 3u));
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x390u);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r11, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00196db0; }
    r1 = 0x0u;
    r0 = (((r0 << 17u)) >= 32u ? 0u : ((r0) << (((r0 << 17u)) & 31u)));
    r3 = r1;
    r2 = r1;
    _cfg_wr32(sp, r1);
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r1 = 0x1u;
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r6 = r0;
L_00196db0:;
    { u32 _a = r7; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r1 = (((r1 << 30u)) >= 32u ? 0u : ((r1) << (((r1 << 30u)) & 31u)));
    r0 = (r1) | ((r0 >> 2u));
    (void)_cfg_sub_f(r11, (r0 >> 30u), N, Z, C, V);
    if (!Z) { goto L_00196dec; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r7);
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x1u;
    r0 = (((r0 << 2u)) >= 32u ? 0u : ((r0) << (((r0 << 2u)) & 31u)));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r6 = (r6) + (r0);
L_00196dec:;
    r0 = _cfg_rd16((r8 + 0xe2u));
    r5 = (r5) + (0x1u);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x7000u);
    r0 = (r0) + (0x8a0u);
    _cfg_wr32(r0, r6);
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00196d64; }
L_00196e10:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196e40; }
    r0 = (r4) + (0x6c00u);
    r3 = 0x1f5fb0u;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00196e54;
L_00196e40:;
    r0 = (r4) + (0x6c00u);
    r3 = 0x2dc840u;
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_00196e54:;
    r0 = _cfg_rd8(r10);
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00196eb0; }
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x789cu;
    r1 = _cfg_rd32((r0 + r4));
    if (Z) { goto L_00196e94; }
    sp = (sp) + (0xcu);
    r0 = (r4) + (0x6c00u);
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
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r3 = 0x1e1440u;
    return __h18_call_0027f3d4(r0, r1, r2, r3);
L_00196e94:;
    sp = (sp) + (0xcu);
    r0 = (r4) + (0x6c00u);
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
    r2 = 0x2u;
    r0 = (r0) + (0xe2u);
    r3 = 0x2d0204u;
    return __h18_call_0027f3d4(r0, r1, r2, r3);
L_00196eb0:;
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

// DECOMP_FUNC(0x0026ce10, 624)
// 154 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0026ce10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ce10");
extern "C" u32 __h18_lift_0026ce10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = 0x43dcf0u;
    r6 = r2;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd16((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d074; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0026ce48; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0026d074; }
L_0026ce48:;
    /* nop/hint */
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r0 + 0x6eu));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0026d068; }
    r5 = (r5) | (r6); _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0026ceac; }
    r0 = r8;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x1000u);
    r2 = 0x604u;
    r0 = (r0) + (0x1ecu);
L_0026ce80:;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd16((r7 + 0x60u));
    r0 = (r0) - (0x1fu);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0026cec8; case 1u: goto L_0026cf0c; case 2u: goto L_0026cf54; case 3u: goto L_0026cfa0; case 4u: goto L_0026cfec; default: break; } }
    goto L_0026d014;
L_0026ceac:;
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x1000u);
    r2 = 0x8cu;
    r0 = (r0) + (0x160u);
    goto L_0026ce80;
L_0026cec8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1100u);
    if (Z) { goto L_0026cef0; }
    r1 = _cfg_rd16((r0 + 0xf0u));
    r3 = _cfg_rd16((r0 + 0xfeu));
    r2 = (r1) + (0x3u);
    r1 = (r3) + (0x3u);
    _cfg_wr16((r0 + 0xf0u), r2);
    _cfg_wr16((r0 + 0xfeu), r1);
    goto L_0026d014;
L_0026cef0:;
    r1 = _cfg_rd16((r0 + 0x72u));
    r3 = _cfg_rd16((r0 + 0x80u));
    r2 = (r1) + (0x3u);
    r1 = (r3) + (0x3u);
    _cfg_wr16((r0 + 0x72u), r2);
    _cfg_wr16((r0 + 0x80u), r1);
    goto L_0026d014;
L_0026cf0c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1100u);
    if (Z) { goto L_0026cf38; }
    r2 = _cfg_rd16((r0 + 0xf4u));
    r1 = (r4) + (0x1200u);
    r2 = (r2) + (0x3u);
    _cfg_wr16((r0 + 0xf4u), r2);
    r0 = _cfg_rd16((r1 + 0x2u));
    r0 = (r0) + (0x3u);
    _cfg_wr16((r1 + 0x2u), r0);
    goto L_0026d014;
L_0026cf38:;
    r1 = _cfg_rd16((r0 + 0x76u));
    r3 = _cfg_rd16((r0 + 0x84u));
    r2 = (r1) + (0x3u);
    r1 = (r3) + (0x3u);
    _cfg_wr16((r0 + 0x76u), r2);
    _cfg_wr16((r0 + 0x84u), r1);
    goto L_0026d014;
L_0026cf54:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026cf80; }
    r1 = (r4) + (0x1100u);
    r0 = (r4) + (0x1200u);
    r2 = _cfg_rd16((r1 + 0xf2u));
    r2 = (r2) + (0x3u);
    _cfg_wr16((r1 + 0xf2u), r2);
    r1 = _cfg_rd16(r0);
    r1 = (r1) + (0x3u);
    _cfg_wr16(r0, r1);
    goto L_0026d014;
L_0026cf80:;
    r0 = (r4) + (0x1100u);
    r1 = _cfg_rd16((r0 + 0x74u));
    r3 = _cfg_rd16((r0 + 0x82u));
    r2 = (r1) + (0x3u);
    r1 = (r3) + (0x3u);
    _cfg_wr16((r0 + 0x74u), r2);
    _cfg_wr16((r0 + 0x82u), r1);
    goto L_0026d014;
L_0026cfa0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026cfcc; }
    r1 = (r4) + (0x1100u);
    r0 = (r4) + (0x1200u);
    r2 = _cfg_rd16((r1 + 0xf6u));
    r2 = (r2) + (0x3u);
    _cfg_wr16((r1 + 0xf6u), r2);
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + (0x3u);
    _cfg_wr16((r0 + 0x4u), r1);
    goto L_0026d014;
L_0026cfcc:;
    r0 = (r4) + (0x1100u);
    r1 = _cfg_rd16((r0 + 0x78u));
    r2 = _cfg_rd16((r0 + 0x86u));
    r1 = (r1) + (0x3u);
    r2 = (r2) + (0x3u);
    _cfg_wr16((r0 + 0x78u), r1);
    _cfg_wr16((r0 + 0x86u), r2);
    goto L_0026d014;
L_0026cfec:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1100u);
    if (Z) { goto L_0026d03c; }
    r2 = _cfg_rd16((r0 + 0xf8u));
    r1 = (r4) + (0x1200u);
    r2 = (r2) + (0x3u);
    _cfg_wr16((r0 + 0xf8u), r2);
    r0 = _cfg_rd16((r1 + 0x6u));
    r0 = (r0) + (0x3u);
    _cfg_wr16((r1 + 0x6u), r0);
L_0026d014:;
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026d058; }
    r0 = (r4) + (0x1000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    r0 = (r0) + (0x1ecu);
    return __h18_call_0029c784(r0, r1, r2, r3);
L_0026d03c:;
    r1 = _cfg_rd16((r0 + 0x7au));
    r3 = _cfg_rd16((r0 + 0x88u));
    r2 = (r1) + (0x3u);
    r1 = (r3) + (0x3u);
    _cfg_wr16((r0 + 0x7au), r2);
    _cfg_wr16((r0 + 0x88u), r1);
    goto L_0026d014;
L_0026d058:;
    r0 = (r4) + (0x1000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = (r0) + (0x160u);
    return __h18_call_0029a368(r0, r1, r2, r3);
L_0026d068:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x0u;
    return __h18_call_0029c768(r0, r1, r2, r3);
L_0026d074:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027f414, 624)
// 155 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0027f414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f414");
extern "C" u32 __h18_lift_0027f414(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (!Z) { (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V); }
    r9 = 0x51eb851fu;
    if (!Z) { (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V); }
    r8 = r1;
    if (!Z) { goto L_0027f4b8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_0027f4b8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_0027f4b8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x1cu));
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r6 = _cfg_rd16s((r0 + 0x2au));
    r0 = (r4) * (r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    r4 = (r6) - (r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r4 = 0x1u; }
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x1cu));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z && (N == V)) { r5 = r1; }
    if (!Z && (N == V)) { goto L_0027f4a4; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (N != V) { r5 = 0x1u; }
L_0027f4a4:;
    r1 = (r6) - (r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r0 + 0x2au), r5);
    if (!Z && (N == V)) { r0 = 0x17u; }
    if (!Z && (N == V)) { r0 = __h18_call_0029c0fc(r0, r1, r2, r3); }
L_0027f4b8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0027f4d4; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0027f4f4; }
    goto L_0027f5a8;
L_0027f4d4:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0xf0u);
    goto L_0027f504;
L_0027f4f4:;
    r5 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
L_0027f504:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0027f5a0; }
L_0027f510:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027f594; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_0027f594; }
    r2 = _cfg_rd16s((r0 + 0xeu));
    r12 = _cfg_rd16s((r0 + 0x2au));
    r1 = (r2) * (r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r1))); r3 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r1, 5u);
    r1 = (r3) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    r3 = (r12) - (r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r3 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    if (Z) { goto L_0027f584; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r2; }
    if (!Z && (N == V)) { goto L_0027f580; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0027f580:;
    _cfg_wr16((r0 + 0x2au), r1);
L_0027f584:;
    r1 = (r12) - (r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x17u; }
    if (!Z && (N == V)) { r0 = __h18_call_0029c0fc(r0, r1, r2, r3); }
L_0027f594:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_0027f510; }
L_0027f5a0:;
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (Z) { goto L_0027f5b0; }
L_0027f5a8:;
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0027f67c; }
L_0027f5b0:;
    /* nop/hint */
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027f67c; }
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027f600; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027f600; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0027f600; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0027f67c; }
    r0 = _cfg_rd16((r0 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027f67c; }
L_0027f600:;
    /* nop/hint */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r6 = _cfg_rd16s((r0 + 0xeu));
    r5 = r0;
    r7 = 0x0u;
    r0 = (r6) * (r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r1 = (r1) - (_cfg_asr32(r0, 31u));
    r0 = _cfg_rd16s((r5 + 0x2au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r1 = 0x1u; }
    r4 = (r0) - (r1);
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r7 = 0x1u; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z) { r4 = 0x1u; }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r6; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r5 + 0x2au), r0);
    if (!Z) { goto L_0027f67c; }
    r0 = _cfg_rd16((r5 + 0x44u));
    r0 = (r0) | (0x2u);
    _cfg_wr16((r5 + 0x44u), r0);
L_0027f67c:;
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

// DECOMP_FUNC(0x0031cf9c, 624)
// 153 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0031cf9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031cf9c");
extern "C" u32 __h18_lift_0031cf9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x54u);
    r9 = r0;
    r0 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d1f8; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((sp + 0x44u), r0);
    r0 = 0x1u;
    r0 = __h18_call_002525d4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x48u), r0);
    r0 = _cfg_rd32((r9 + 0x9cu));
    r4 = _cfg_rd32((r9 + 0xa0u));
    r5 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0x1u; }
    if (!C || Z) { goto L_0031d1dc; }
L_0031cfe8:;
    r0 = _cfg_rd32((sp + 0x44u));
    r6 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r10 = 0x0u;
    _cfg_wr8((sp + 0x20u), r11);
    r7 = (sp) + (0x24u);
    _cfg_wr8((sp + 0x21u), r11);
    r1 = 0x4u;
    r2 = 0x8u;
    _cfg_wr32((sp + 0x34u), r10);
    _cfg_wr32((sp + 0x38u), r10);
    _cfg_wr32((sp + 0x3cu), r10);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r11);
    }
    r3 = r0;
    _cfg_wr32((sp + 0x30u), r1);
    r0 = (sp) + (0x20u);
    r2 = r6;
    r1 = r10;
    r0 = __h18_call_002b3cb0(r0, r1, r2, r3);
    r7 = _cfg_rd32((sp + 0x48u));
    r6 = r0;
    r1 = r0;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r7 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d068; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0031d1b4; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0031d1b4; }
L_0031d068:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r8 = r6;
    r7 = (r7) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031d1b4; }
    r2 = _cfg_rd32((r7 + 0xcu));
    r3 = _cfg_rd32((r7 + 0x8u));
    r1 = _cfg_rd32((r7 + 0x10u));
    r6 = (r7) + (0x4u);
    r2 = (r2) - (r3);
    r3 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r3, _cfg_asr32(r2, 2u), N, Z, C, V);
    r0 = 0x1u;
    if (!Z && (N == V)) { goto L_0031d190; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (!Z) { r2 = (r3 << 1u); }
    r1 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32((sp + 0x50u), r2);
    if (N == V) { goto L_0031d190; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d0d8; }
    r0 = _cfg_rd32((r6 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0031d0e0; }
L_0031d0d8:;
    r0 = r10;
    goto L_0031d1a8;
L_0031d0e0:;
    r0 = _cfg_rd32(r6);
    r1 = (r2 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r6) + (0x4u);
    r10 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r0 = r10; }
    if (Z) { goto L_0031d148; }
L_0031d118:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32(r1); }
    r1 = (r1) + (0x4u);
    if (!Z) { _cfg_wr32(r0, s[0]); }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_0031d118; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) - (r1);
    r0 = _cfg_asr32(r0, 2u);
    _cfg_wr32((sp + 0xcu), r0);
L_0031d148:;
    r1 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031d168; }
    r3 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0031d168:;
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r10) + ((r0 << 2u));
    _cfg_wr32((r6 + 0x8u), r0);
    _cfg_wr32((r6 + 0x4u), r10);
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = _cfg_rd32((sp + 0x50u));
    r1 = (r1) & (0xc0000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((r6 + 0xcu), r0);
    r0 = r11;
L_0031d190:;
    r1 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r8); }
    r1 = _cfg_rd32((r6 + 0x8u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r6 + 0x8u), r1);
L_0031d1a8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r7); }
    if (!Z) { _cfg_wr32((r8 + 0xcu), r0); }
L_0031d1b4:;
    r0 = 0x4dad80u;
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x1cu);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r9 + 0x9cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_0031cfe8; }
L_0031d1dc:;
    r0 = 0x464b84u;
    r1 = _cfg_rd32(r0);
    r0 = 0x464b7cu;
    r0 = _cfg_rd32(r0);
    sp = (sp) + (0x54u);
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
    return __h18_call_002abdb0(r0, r1, r2, r3);
L_0031d1f8:;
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

// DECOMP_FUNC(0x00333da8, 624)
// 143 ARM instructions through unconditional pop; 52 trailing data bytes.
extern "C" u32 __h18_lift_00333da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333da8");
extern "C" u32 __h18_lift_00333da8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r11 = r1;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00333fe0; }
    r0 = r11;
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r1 = (r0 << 28u);
    r0 = (r1 >> 31u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 2u));
    r6 = (r0) + (0x154u);
    if (Z) { goto L_00333df8; }
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = (r4) + (0x154u); }
L_00333df8:;
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333e20; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r6 + 0x4u)); }
    if (Z) { _cfg_wr32((r7 + 0x30u), r0); }
    if (Z) { goto L_00333f84; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00333e34; }
    goto L_00333f84;
L_00333e20:;
    r0 = _cfg_rd16((r6 + 0x2u));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd16((r6 + 0x4u));
    _cfg_wr32((r7 + 0x18u), r0);
    goto L_00333f84;
L_00333e34:;
    r0 = 0x433158u;
    r4 = _cfg_rd16((r6 + 0x2u));
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x390u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00333e80; }
    r1 = _cfg_rd32((r1 + 0x38cu));
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00333e80; }
L_00333e5c:;
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00333e70; }
    r4 = (r0) + (0x4u);
    goto L_00333eac;
L_00333e70:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x54u);
    if (C && !Z) { goto L_00333e5c; }
L_00333e80:;
    r1 = 0x1u;
    r0 = 0x1cu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r4) + ((r4 << 2u));
    r4 = (r5) + ((r0 << 4u));
L_00333eac:;
    r0 = (r4) + (0x2eu);
    r2 = _cfg_rd16((r4 + 0x32u));
    r0 = (r0) + (0x4u);
    r1 = 0x0u;
    r3 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r2; }
    r5 = 0x0u;
    r12 = 0x3u;
L_00333ed0:;
    r2 = _cfg_rd16((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r3); }
    r3 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (r2); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00333ed0; }
    r0 = _cfg_rd16((r4 + 0x4eu));
    r8 = (r1) + (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r8) + (r0); }
    r0 = 0x5u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r5 = _cfg_add_f(r0, 0x3u, N, Z, C, V);
    r9 = 0x0u;
    if (!Z) { r10 = 0x1u; }
    if (!Z) { r8 = (r8) - (0x1u); }
    if (Z) { goto L_00333f84; }
L_00333f1c:;
    r0 = ((r8) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_00333f2c:;
    r2 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd16((r2 + 0x32u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00333f70; }
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!N) { goto L_00333f70; }
    (void)_cfg_sub_f(r9, 0x6u, N, Z, C, V);
    if (N == V) { goto L_00333f7c; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd16((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00333f7c; }
    r1 = (r7) + ((r9 << 2u));
    _cfg_wr32((r7 + (r9 << 2u)), r0);
    r9 = (r9) + (0x1u);
    _cfg_wr32((r1 + 0x18u), r10);
    goto L_00333f7c;
L_00333f70:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00333f2c; }
L_00333f7c:;
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00333f1c; }
L_00333f84:;
    r0 = _cfg_rd16((r6 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r6 + 0x8u)); }
    if (Z) { goto L_00333fd8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!C) { goto L_00333fb8; }
    r0 = 0x62u;
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x34u), r0);
    /* nop/hint */
    goto L_00333fc4;
L_00333fb8:;
    /* nop/hint */
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x34u), r0);
L_00333fc4:;
    r2 = _cfg_rd16((r6 + 0x6u));
    r1 = 0x51eb851fu;
    r0 = (r0) * (r2);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (r0 >> 5u);
L_00333fd8:;
    _cfg_wr32((r7 + 0x34u), r0);
    _cfg_wr16((r7 + 0x38u), r11);
L_00333fe0:;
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

// DECOMP_FUNC(0x00347580, 632)
// 155 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00347580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00347580");
extern "C" u32 __h18_lift_00347580(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = r0;
    r7 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x80u);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[16] = 0xc1300000u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r2 = (r5) + (0x18u);
    r1 = (sp) + (0x30u);
    r0 = r5;
    r0 = __h18_call_0023b73c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r5 + 0x60u));
    r6 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + 0x18u));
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
    if (Z) { goto L_00347608; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00347608:;
    r4 = _cfg_rd32(r7);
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
    if (Z) { goto L_00347658; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_00347658:;
    r0 = _cfg_rd32((r5 + 0x14u));
    s[0] = 0x3f800000u;
    r8 = sp;
    r2 = r8;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x70u), s[0]);
    _cfg_wr32((sp + 0x74u), s[0]);
    _cfg_wr32((sp + 0x78u), s[0]);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r3 = 0x4u;
    s[0] = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x14u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x30u));
    r1 = _cfg_rd32((r0 + 0x28u));
    s[1] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x1cu), s[1]);
    _cfg_wr32((sp + 0x20u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x44u));
    { u32 _a = (r1 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = (sp + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (sp) + (0x30u);
    r0 = r2;
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = __h18_call_0023b650(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
    r9 = 0x10u;
    r10 = 0xcu;
L_00347714:;
    r0 = (r4) + ((r4 << 2u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r2 = (r9) + ((r0 << 2u));
    r12 = (r4) + ((r4 << 1u));
    r3 = (r10) + ((r0 << 2u));
    r2 = (r2) + (r1);
    r0 = (r8) + ((r12 << 2u));
    r1 = (r1) + (r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x70u);
    s[4] = _cfg_rd32(r2);
    s[3] = _cfg_rd32(r1);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00347714; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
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
    if (Z) { goto L_0034779c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034779c:;
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_003477e0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003477e0:;
    sp = (sp) + (0x80u);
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

// DECOMP_FUNC(0x001a8bf0, 636)
// 151 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_001a8bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8bf0");
extern "C" u32 __h18_lift_001a8bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r5 = r0;
    r10 = 0x5u;
    r9 = r0;
    r8 = 0x49f91cu;
    r11 = 0xc2b40000u;
    r7 = 0x447a60u;
    r6 = (r8) + (0x100u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    s[19] = 0x42c80000u;
    _cfg_wr32((sp + 0x4u), r0);
L_001a8c24:;
    r1 = _cfg_rd32(r7);
    r0 = ((r5 << 4u)) - (r5);
    r4 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd8((r4 + 0x24u));
    r4 = (r4 + 0x24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8e30; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001a8e30; case 1u: goto L_001a8c64; case 2u: goto L_001a8d68; case 3u: goto L_001a8e30; case 4u: goto L_001a8e0c; case 5u: goto L_001a8e14; default: break; } }
    goto L_001a8e30;
L_001a8c64:;
    r0 = _cfg_rd8((r6 + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = _cfg_rd16((r6 + 0x92u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001a8e30; }
    r0 = (r8) + (0x180u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    s[2] = _cfg_rd32((r4 + 0x18u));
    s[1] = s[0];
    s[0] = s[2];
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r11, r0, N, Z, C, V);
    if (!C || Z) { goto L_001a8cc0; }
    r1 = 0x42b40000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { _cfg_wr32(sp, r0); }
L_001a8cc0:;
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r8) + (0x180u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[16] = s[3];
    s[18] = s[5];
    s[17] = s[4];
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r1 = 0x43960000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_001a8e30; }
    r0 = (r8) + (0x180u);
    s[6] = s[18];
    s[5] = s[17];
    s[4] = s[16];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_00287ce0(r0, r1, r2, r3);
    r1 = 0x428c0000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_001a8e30; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((r4 + 0x1cu), r0); }
    if (Z) { goto L_001a8e30; }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x10001fbu;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[19]));
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x1u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002df7b0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x20u), r0);
    r4 = (r4) + (0x4u);
    r1 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_001a8e30;
L_001a8d68:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z) { goto L_001a8d8c; }
    r2 = 0x1u;
    r1 = 0x1eu;
    r0 = 0xfu;
    r0 = __h18_call_00287c44(r0, r1, r2, r3);
L_001a8d8c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (!Z) { goto L_001a8da4; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
L_001a8da4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (N != V) { goto L_001a8e30; }
    r0 = _cfg_rd8((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8ddc; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8e30; }
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = 0x4u;
    _cfg_wr8((r4 + 0x30u), r9);
L_001a8dd4:;
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_001a8e30;
L_001a8ddc:;
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = _cfg_rd32(r7);
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r9);
    r0 = 0x3u;
    goto L_001a8dd4;
L_001a8e0c:;
    _cfg_wr32((r4 + 0x4u), r10);
    goto L_001a8e30;
L_001a8e14:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8e28; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_001a8e28:;
    _cfg_wr8(r4, r9);
    _cfg_wr32((r4 + 0x4u), r9);
L_001a8e30:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001a8c24; }
    r0 = _cfg_rd32((sp + 0x4u));
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x002253fc, 636)
// 154 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_002253fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002253fc");
extern "C" u32 __h18_lift_002253fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    s[17] = 0x3e947ae1u;
    r0 = _cfg_rd32(r8);
    s[0] = s[17];
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_00225448; }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r4) + (0x1c4u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00225448:;
    s[0] = s[17];
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd8((r4 + 0x25cu));
    r7 = (r4) + (0x200u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = s[0];
    if (Z) { goto L_00225580; }
    r0 = (r4) + (0x20u);
    s[16] = 0x0u;
    s[0] = _cfg_rd32((r0 + 0x20u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00225580; }
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x1fu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r6;
    r2 = 0x3e8u;
    r1 = 0x14u;
    r0 = 0x2u;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r4) + (0x138u);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00225578; }
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_00225510; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00225510:;
    r0 = 0x24u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x3e9u;
    r3 = r6;
    r1 = 0x14u;
    r0 = 0x2u;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_00225578; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00225578:;
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00225580:;
    r0 = _cfg_rd8((r7 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225658; }
    s[0] = r6;
    r0 = (r4) + (0x20u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_002255e4; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_002255e4:;
    s[0] = r6;
    r0 = (r4) + (0x138u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_0022563c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_0022563c:;
    s[0] = r6;
    sp = (sp) + (0xcu);
    r0 = (r4) + (0xacu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    return __h18_call_002b9708(r0, r1, r2, r3);
L_00225658:;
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

// DECOMP_FUNC(0x00259d88, 636)
// 150 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00259d88");
extern "C" u32 __h18_lift_00259d88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 384));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x100u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0x8cu);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r7 = _cfg_rd32(r4);
    r0 = (r0) * (r1);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r8 = sp; }
    s[0] = r0;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_00259f9c; }
L_00259dc4:;
    r0 = _cfg_rd32((r4 + 0x7cu));
    r5 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259ef4; }
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = (r5) + (0x6u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00259f74; case 1u: goto L_00259e08; case 2u: goto L_00259e38; case 3u: goto L_00259e60; case 4u: goto L_00259ec0; default: break; } }
    goto L_00259f74;
L_00259e08:;
    r2 = (r5) + (0x100u);
    r2 = (r2) + (0x6u);
    r1 = (0x259e18u) + (0x1c8u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    goto L_00259f74;
L_00259e38:;
    r0 = r8;
    r1 = (0x259e44u) + (0x1a0u);
    r0 = __h18_call_0024f060(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    goto L_00259f74;
L_00259e60:;
    r0 = _cfg_rd8((r5 + 0x5u));
    r2 = _cfg_rd32((r5 + 0x208u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259e98; }
    r1 = (0x259e78u) + (0x174u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    goto L_00259f74;
L_00259e98:;
    r1 = (0x259ea0u) + (0x154u);
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    goto L_00259f74;
L_00259ec0:;
    s[0] = _cfg_rd32((r5 + 0x20cu));
    r1 = (0x259eccu) + (0x130u);
    r0 = sp;
    { u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[0]))); s[0] = static_cast<u32>(_d); s[1] = static_cast<u32>(_d >> 32); }
    r2 = s[0]; r3 = s[1];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x80u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (r6);
    r6 = (r0) + (r1);
    goto L_00259f74;
L_00259ef4:;
    r0 = (r5) + (0x6u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = _cfg_rd8((r5 + 0x4u));
    r6 = (r2) * (r0);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00259f74; case 1u: goto L_00259f2c; case 2u: goto L_00259f48; case 3u: goto L_00259f54; case 4u: goto L_00259f70; default: break; } }
    goto L_00259f74;
L_00259f2c:;
    r0 = (r5) + (0x100u);
    r0 = (r0) + (0x6u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (0x1u);
    r6 = r6 + (r0 * r1);
    goto L_00259f74;
L_00259f48:;
    r0 = (r0) + ((r0 << 1u));
    r6 = (r6) + ((r0 << 1u));
    goto L_00259f74;
L_00259f54:;
    r1 = _cfg_rd8((r5 + 0x5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r0) + ((r0 << 3u)); }
    if (!Z) { r1 = (r0) + ((r0 << 1u)); }
    if (!Z) { r0 = (r1) + ((r0 << 3u)); }
    r6 = (r6) + (r0);
    goto L_00259f74;
L_00259f70:;
    r6 = (r6) + ((r0 << 3u));
L_00259f74:;
    r0 = (r6) + (0x4u);
    s[0] = r0;
    r7 = _cfg_rd32((r7 + 0x18u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = r0; }
    if (!C) { s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259dc4; }
L_00259f9c:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = _cfg_rd32((r4 + 0x68u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x50u), s[16]);
    if (N == V) { r0 = r1; }
    r1 = _cfg_rd32((r4 + 0x5cu));
    s[0] = r1;
    r0 = (r1) * (r0);
    r0 = (r0) + (0x4u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x54u), s[0]);
    sp = (sp) + (0x100u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00119d74, 640)
// 154 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00119d74(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00119d74");
extern "C" u32 __h18_lift_00119d74(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r6 = r2;
    r9 = r0;
    r8 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x2cu);
    s[18] = s[0]; s[19] = s[1];
    s[17] = s[2];
    r4 = _cfg_rd32((sp + 0x58u));
    r0 = __h18_call_0012d23c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r0) + (0x8u);
    s[16] = 0x0u;
    r0 = (r0) + (0x14u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    s[0] = 0x3f800000u;
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = r9;
    r0 = __h18_call_0012d120(r0, r1, r2, r3);
    r6 = r0;
    _cfg_wr8((r0 + 0x8u), r4);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = (r0) + (0x4u);
    r4 = (sp) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x1u;
    _cfg_wr32((r0 + 0x10u), s[17]);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x0u;
    _cfg_wr8((sp + 0x8u), r8);
    r1 = (sp) + (0x18u);
    r2 = sp;
    _cfg_wr8((sp + 0x9u), r8);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr8((sp + 0x24u), r8);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr8((sp + 0x1cu), r8);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32(sp, r7);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_00119e6c; }
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr8((sp + 0x1cu), r0);
    _cfg_wr32(sp, r2);
L_00119e6c:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119ea8; }
    r7 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119ea8; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00119ea8:;
    r0 = (r4) + (0x18u);
    r1 = sp;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r6);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_00119edc; }
    r2 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x20u), r6);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((sp + 0x24u));
    _cfg_wr8((sp + 0x24u), r0);
    _cfg_wr8((sp + 0x4u), r2);
L_00119edc:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119f1c; }
    r0 = _cfg_rd8((sp + 0x4u));
    r6 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119f1c; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00119f1c:;
    r0 = r4;
    r1 = r9;
    r0 = __h18_call_002c03ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119f6c; }
    r0 = _cfg_rd8((sp + 0x24u));
    r6 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119f6c; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00119f6c:;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119fac; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r6 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119fac; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00119fac:;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x58u), r0);
    _cfg_wr32((r4 + 0x68u), r1);
    _cfg_wr32((r4 + 0x78u), r2);
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x88u), r0);
    _cfg_wr32((r4 + 0x294u), s[16]);
    sp = (sp) + (0x2cu);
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

// DECOMP_FUNC(0x0039658c, 640)
// 152 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0039658c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039658c");
extern "C" u32 __h18_lift_0039658c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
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
    sp = (sp) - (0xcu);
    r6 = r0;
    r8 = (~(0x0u));
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r7 = 0xf423fu;
    r11 = 0x447e88u;
    r9 = 0x49f91cu;
    r4 = 0x0u;
    s[16] = 0x3eaaaaabu;
    r10 = r4;
    _cfg_wr32((sp + 0x8u), r0);
L_003965c8:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003967d0; }
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003967d0; }
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { goto L_003967d0; }
    r1 = _cfg_rd32(r11);
    r0 = (r0) + (0x28u);
    r2 = (r0) + (0x4u);
    r1 = (r1) + (0x1cu);
    s[0] = _cfg_rd32(r0);
    s[1] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r2;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x96u, N, Z, C, V);
    if (N != V) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (N == V) { goto L_003967d0; }
    r7 = r1;
    _cfg_wr8((r9 + 0x199u), r10);
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396664; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039676c; }
    goto L_003966b8;
L_00396664:;
    r2 = _cfg_rd32((sp + 0x4u));
    r8 = _cfg_rd32((r1 + 0x1cu));
    r2 = _cfg_rd32((r2 + 0xdc0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039676c; }
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((r1 + 0x64u));
    r2 = _cfg_rd8((r2 + 0x76u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039676c; }
    r1 = 0x1u;
    _cfg_wr8((r9 + 0x199u), r1);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000187u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0039676c;
L_003966b8:;
    _cfg_wr32((r9 + 0x1b8u), r10);
    _cfg_wr32((r9 + 0x1bcu), r10);
    r0 = _cfg_rd32((r5 + 0x18u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd8((r0 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039676c; }
    r0 = _cfg_rd32((r9 + 0x36cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003966f4; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = _cfg_rd32((sp + 0x4u)); }
    if (!Z && (N == V)) { _cfg_wr16((r1 + 0x22u), r0); }
L_003966f4:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039673c; }
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd32((r1 + 0x84u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003967a0; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x145u), r0);
    r0 = _cfg_rd32(sp);
    r1 = (0x396728u) + (0xd8u);
    r0 = _cfg_rd32((r0 + 0x88u));
    _cfg_wr32((r9 + 0x148u), r0);
    r0 = _cfg_rd32(sp);
    { u32 _a = (r0 + 0x88u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = (r9) + (0x14cu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_0039673c:;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x7cu));
    r8 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039676c; }
    _cfg_wr32((r9 + 0x1b8u), r0);
    r0 = _cfg_rd32((r1 + 0x80u));
    _cfg_wr32((r9 + 0x1bcu), r0);
L_0039676c:;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { _cfg_wr32(sp, r1); }
    if (Z) { goto L_003967d0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r5 + 0x18u), r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003967c4; }
    goto L_003967b8;
L_003967a0:;
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd32((r1 + 0x8cu));
    r0 = __h18_call_00259544(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0039673c;
L_003967b8:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x14u), r1);
L_003967c4:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x10u), r1);
L_003967d0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_003965c8; }
    sp = (sp) + (0xcu);
    r0 = r8;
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

extern "C" u32 __h18_call_0025cb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cb28"); // 0x0025cb28
extern "C" u32 __h18_call_002a3bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3bf8"); // 0x002a3bf8
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
// DECOMP_FUNC(0x00281e20, 644)
extern "C" u32 __h18_lift_00281e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00281e20");
extern "C" u32 __h18_lift_00281e20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r2 = (r5) + (0x40u);
    r7 = 0x4ea81cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = (r7) + (0x100u);
    sp = (sp) - (0x30u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r7) + (0x110u);
    { u32 _b = r5;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r7) + (0x100u);
    r0 = r2;
    s[0] = _cfg_rd32((r7 + 0x100u));
    s[1] = _cfg_rd32((r7 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x104u));
    s[1] = _cfg_rd32((r7 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x108u));
    s[1] = _cfg_rd32((r7 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x10cu));
    s[1] = _cfg_rd32((r7 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x10cu), s[0]);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r5 + 0x68u));
    _cfg_logic_f((r0) & (0x60u), N, Z);
    if (Z) { goto L_00281ee0; }
    r0 = (r5) + (0x50u);
    r2 = (sp) + (0x20u);
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    }
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0025cb28(r0, r1, r2, r3);
    r1 = (sp) + (0x20u);
    r0 = r5;
    r0 = __h18_call_002a3bf8(r0, r1, r2, r3);
    r0 = (r5) + (0x50u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
L_00281ee0:;
    s[0] = _cfg_rd32((r5 + 0x60u));
    s[1] = _cfg_rd32((r5 + 0x74u));
    r4 = _cfg_rd32((r5 + 0x8cu));
    r6 = _cfg_rd32((r5 + 0x84u));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x464110u; }
    if (!Z) { s[17] = 0x40a00000u; }
    if (Z) { goto L_00282070; }
L_00281f04:;
    r0 = _cfg_rd32((r4 + 0x80u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00282064; }
    r0 = _cfg_rd32((r4 + 0x84u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00282064; }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x18u), N, Z);
    if (Z) { goto L_00282008; }
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r7) + (0x100u);
    r1 = r7;
    r2 = (sp) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { _cfg_wr32((r1 + 0x104u), s[17]); }
    r0 = (r1) + (0x110u);
    { u32 _b = r2;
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
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_00281f90; }
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[3] = _cfg_rd32((r1 + 0x114u));
    s[2] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_rd32((r1 + 0x11cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r1 + 0x110u), s[1]);
    _cfg_wr32((r1 + 0x114u), s[3]);
    _cfg_wr32((r1 + 0x118u), s[2]);
    _cfg_wr32((r1 + 0x11cu), s[0]);
L_00281f90:;
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    r0 = (r1) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    r1 = _cfg_rd32((r1 + 0x10cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x1cu), r1);
    r1 = (sp) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r4 + 0x90u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r8) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
L_00282008:;
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x60u), N, Z);
    if (Z) { goto L_00282048; }
    r2 = (sp) + (0x20u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0025cb28(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = (sp) + (0x20u);
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r8) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
L_00282048:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00282064:;
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00281f04; }
L_00282070:;
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = (r0) | (0x80000000u);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x84u));
    r0 = (r0) + (r1);
    _cfg_wr32((r5 + 0x84u), r0);
    sp = (sp) + (0x30u);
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


// DECOMP_FUNC(0x003632c4, 648)
// 161 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003632c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003632c4");
extern "C" u32 __h18_lift_003632c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420d30u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0xe8u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0xecu));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003632fc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003632fc:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363324; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363324:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036334c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036334c:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363374; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363374:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036339c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036339c:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003633c4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003633c4:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003633ec; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003633ec:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363414; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363414:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036343c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036343c:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363464; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363464:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036348c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036348c:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003634b4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003634b4:;
    r0 = _cfg_rd32((r4 - 0xcu));
    _cfg_wr32((r4 - 0x8u), r0);
    r0 = _cfg_rd32((r4 - 0x10u));
    r4 = (r4 - 0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003634dc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003634dc:;
    r4 = (r4) - (0x28u);
    r0 = (r4) + (0x18u);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((r4 + 0x20u), r1);
    r2 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363510; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363510:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r1);
    r2 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363540; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363540:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a74c0, 652)
// 162 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003a74c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a74c0");
extern "C" u32 __h18_lift_003a74c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7744; }
    r6 = (r4) + (0xa500u);
    r0 = (r4) + (0xdcu);
    r1 = _cfg_rd16s((r6 + 0xb4u));
    r0 = __h18_call_002334d8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xb4u));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r5 = (r0) + (0xfcu);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r7;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = __h18_call_0026c8a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r5 = (r4) + (0x500u);
    if (Z) { goto L_003a753c; }
    r0 = __h18_call_00293d50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a75a8; }
L_003a753c:;
    /* nop */
    r0 = __h18_call_0026c8a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003a7744; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a7744; }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r7 = r0;
    /* nop */
    r0 = __h18_call_00293e30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a7640; }
    r0 = __h18_call_00293e30(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a7654; }
    r0 = _cfg_rd8((r5 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a7668; }
    goto L_003a76f8;
L_003a75a8:;
    r1 = (r4) + (0x14u);
    r0 = 0xau;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { _cfg_wr16((r6 + 0xb4u), r8); }
    if (!Z) { _cfg_wr16((r6 + 0xb4u), r0); }
    r1 = _cfg_rd16s((r6 + 0xb4u));
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a7744; }
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r2 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr32(sp, r8);
    r1 = _cfg_rd8s((r4 + 0x94u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r0 = ((r0) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r0 = (0x0u) - (r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r1 = 0x0u;
    return __h18_call_0029e8c0(r0, r1, r2, r3);
L_003a7640:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_003c2d9c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a76cc;
L_003a7654:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_003c2e94(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a76cc;
L_003a7668:;
    /* nop */
    r0 = __h18_call_0024c48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a76cc; }
    r0 = _cfg_rd8((r5 + 0xa5u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + 0x5a5u), r0);
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0x5a5u), r8); }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x5a7u), r1);
    r1 = 0x43d9c8u;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = r4;
    r0 = __h18_call_0022e008(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_003a76cc:;
    r0 = _cfg_rd8((r5 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a76f8; }
    r0 = _cfg_rd8((r5 + 0xa5u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a7728; }
    r2 = 0x41u;
    r1 = 0x4u;
    r0 = 0x2u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
L_003a76f8:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003a7720; }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a7744; }
L_003a7720:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00233598(r0, r1, r2, r3);
L_003a7728:;
    r2 = 0x40u;
    r1 = 0x4u;
    r0 = 0x2u;
    r0 = __h18_call_002b8794(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a76f8;
L_003a7744:;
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

// DECOMP_FUNC(0x001176e0, 656)
// 161 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001176e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001176e0");
extern "C" u32 __h18_lift_001176e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4e1f68u;
    r0 = r6;
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117960; }
    r8 = (r6) + (0x1000u);
    r7 = _cfg_rd32((r8 + 0x204u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00117740; }
L_0011770c:;
    r5 = (r7) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117730; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
L_00117730:;
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (!C) { goto L_0011770c; }
L_00117740:;
    r7 = 0x4e1f68u;
    r4 = 0x0u;
L_00117748:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0011776c; }
L_00117754:;
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!C) { goto L_00117748; }
    r4 = 0x0u;
    goto L_00117848;
L_0011776c:;
    r0 = (r7) + ((r4 << 2u));
    r0 = (r0) + (0x1000u);
    r5 = _cfg_rd32((r0 + 0x208u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x20u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00117754; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00117754;
L_001177a8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00117848; }
L_001177b4:;
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!C) { goto L_001177a8; }
    r7 = _cfg_rd32((r8 + 0x218u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00117808; }
L_001177d4:;
    r5 = (r7) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001177f8; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
L_001177f8:;
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_001177d4; }
L_00117808:;
    r9 = 0x0u;
    r1 = (~(0x0u));
    r0 = r1;
    _cfg_wr32((r8 + 0x204u), r9);
    r0 = __h18_call_00126694(r0, r1, r2, r3);
    r1 = (~(0x0u));
    r0 = r1;
    r0 = __h18_call_0011a0d8(r0, r1, r2, r3);
    r0 = (~(0x0u));
    /* nop */
    r0 = __h18_call_00119cc8(r0, r1, r2, r3);
    r0 = 0x11ccu;
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00117884; }
    goto L_00117904;
L_00117848:;
    r0 = (r7) + ((r4 << 2u));
    r0 = (r0) + (0x1000u);
    r5 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001177b4; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001177b4;
L_00117884:;
    r0 = 0x4e1f68u;
    r5 = (r0) + (0x400u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x184u);
    r5 = (r5) + (0x384u);
    r0 = _cfg_rd8((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_001178dc; }
L_001178a8:;
    r7 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r7 + 0x87cu));
    r7 = (r7 + 0x87cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001178cc; }
    r1 = 0x0u;
    r0 = __h18_call_002bdc08(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = __h18_call_002bdbcc(r0, r1, r2, r3);
L_001178cc:;
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (!C) { goto L_001178a8; }
L_001178dc:;
    r1 = (r6) + (0x1000u);
    r0 = (r6) + (0x790u);
    r1 = (r1) + (0x164u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x384u);
    r0 = __h18_call_0012f588(r0, r1, r2, r3);
    r0 = 0x11c8u;
    r0 = _cfg_rd32((r0 + r6));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00117904:;
    r0 = (r6) + (0x244u);
    _cfg_wr8((r6 + 0x47cu), r9);
    r0 = __h18_call_0012f708(r0, r1, r2, r3);
    r0 = (r6) + (0x184u);
    /* nop */
    r0 = __h18_call_0012f768(r0, r1, r2, r3);
    r0 = r6;
    /* nop */
    r0 = __h18_call_0013fdec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x468u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x46cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x470u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x474u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117960; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002c4360(r0, r1, r2, r3);
L_00117960:;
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

// DECOMP_FUNC(0x001ad5f8, 656)
// 160 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_001ad5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ad5f8");
extern "C" u32 __h18_lift_001ad5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r5 = r6;
    r8 = 0x43df28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = (r8) + (0x18u);
    r4 = _cfg_rd32(r8);
L_001ad614:;
    r0 = (r5) + ((r5 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001ad614; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    r9 = 0x0u;
    r10 = 0x3u;
    if (!Z) { goto L_001ad668; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ad668; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x24u), r9); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r10); }
L_001ad668:;
    r0 = _cfg_rd32((r4 + 0xcu));
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001ad68c; case 1u: goto L_001ad750; case 2u: goto L_001ad7cc; default: break; } }
    goto L_001ad86c;
L_001ad68c:;
    r6 = 0x0u;
    r5 = r6;
L_001ad694:;
    r0 = (r5) + ((r5 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001ad694; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001ad86c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ad86c; }
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    r6 = 0x1u;
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + ((r0 << 4u)); }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ad724; }
    _cfg_wr32((r4 + 0x20u), s[16]);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x1cu), s[16]);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = (~(0x0u));
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001ad71c:;
    _cfg_wr8((r4 + 0x24u), r6);
    goto L_001ad86c;
L_001ad724:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + (0x1u);
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), s[17]);
    _cfg_wr32((r4 + 0x1cu), s[17]);
    _cfg_wr32((r4 + 0xcu), r6);
    goto L_001ad71c;
L_001ad750:;
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    s[1] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[17];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + ((r1 << 4u)); }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x18u));
    r2 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N != V) { goto L_001ad7ac; }
    r0 = _cfg_rd32(r5);
    s[1] = s[16];
    s[0] = s[17];
    r0 = (r0) - (r2);
    r1 = (r1) - (r2);
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), s[0]);
L_001ad7ac:;
    s[0] = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_001ad86c; }
    goto L_001ad860;
L_001ad7cc:;
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    s[1] = s[17];
    r1 = _cfg_rd32((r1 + 0x8u));
    s[0] = s[16];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + ((r0 << 4u)); }
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001ad828; }
    r2 = _cfg_rd32((r5 + 0x8u));
    s[1] = s[17];
    s[0] = s[16];
    r0 = (r2) - (r0);
    r1 = (r1) - (0x32u);
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), s[0]);
L_001ad828:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x3f733333u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r1);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N != V) { goto L_001ad854; }
    r1 = 0x0u;
    r2 = (~(0x0u));
    r0 = r1;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001ad854:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_001ad86c; }
L_001ad860:;
    _cfg_wr32((r4 + 0xcu), r10);
    _cfg_wr8((r4 + 0x24u), r9);
    _cfg_wr32((r4 + 0x18u), r9);
L_001ad86c:;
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
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00222428, 656)
// 159 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_00222428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00222428");
extern "C" u32 __h18_lift_00222428(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x2u;
    r7 = 0x43df00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = (r7) - (0x18u);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x0u; }
    if (Z) { r4 = r6; }
    if (Z) { goto L_00222460; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00222650; }
    goto L_002224a8;
L_00222460:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00222460; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00222650; }
    r0 = 0x0u;
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r5 + 0x8u), r0);
    _cfg_wr8((r5 + 0x18u), r0);
    goto L_00222650;
L_002224a8:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0xfu);
    (void)_cfg_sub_f(r1, 0x78u, N, Z, C, V);
    if (C && !Z) { goto L_002224d0; }
    r3 = r1;
    r2 = 0x78u;
    r1 = (~(0xb3u));
    r0 = 0x28u;
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_002224d0:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x88u);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (C && !Z) { goto L_002224f8; }
    r3 = r1;
    r2 = 0x6u;
    r1 = 0x28u;
    r0 = (~(0xb3u));
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_002224f8:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x8fu);
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (C && !Z) { goto L_00222520; }
    r3 = r1;
    r2 = 0x7u;
    r1 = (~(0xb3u));
    r0 = 0x28u;
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_00222520:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0xc3u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C && !Z) { goto L_00222548; }
    r3 = r1;
    r2 = 0x4u;
    r1 = 0x28u;
    r0 = (~(0xb3u));
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_00222548:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0xc8u);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (C && !Z) { goto L_00222570; }
    r3 = r1;
    r2 = 0x6u;
    r1 = (~(0xb3u));
    r0 = 0x28u;
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_00222570:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0xcfu);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C && !Z) { goto L_00222598; }
    r3 = r1;
    r2 = 0x4u;
    r1 = 0x28u;
    r0 = (~(0xb3u));
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_00222598:;
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0xd4u, N, Z, C, V);
    if (N != V) { goto L_002225bc; }
    r3 = (r0) - (0xd4u);
    r2 = 0x2du;
    r1 = (~(0xb3u));
    r0 = 0x28u;
    r0 = __h18_call_0024ddd8(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r0);
L_002225bc:;
    r0 = _cfg_rd32((r5 + 0x10u));
    s[16] = 0x3f19999au;
    r1 = (r0) - (0xfu);
    (void)_cfg_sub_f(r1, 0xbbu, N, Z, C, V);
    if (C && !Z) { goto L_002225e4; }
    s[1] = s[16];
    r0 = 0xcau;
    s[0] = 0x3f800000u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), s[0]);
L_002225e4:;
    r0 = _cfg_rd32((r5 + 0x10u));
    s[17] = 0x3f333333u;
    r1 = (r0) - (0xcbu);
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (C && !Z) { goto L_0022260c; }
    s[1] = s[17];
    s[0] = s[16];
    r0 = 0x8u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), s[0]);
L_0022260c:;
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0xf0u, N, Z, C, V);
    if (N != V) { goto L_00222630; }
    s[0] = s[17];
    r1 = (r0) - (0xf0u);
    r0 = 0x3cu;
    s[1] = 0x0u;
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), s[0]);
L_00222630:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    _cfg_wr32((r5 + 0x10u), r0);
    if (Z || (N != V)) { goto L_00222650; }
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
    _cfg_wr32((r5 + 0x8u), r8);
L_00222650:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x0u; }
    if (!Z) { r4 = r6; }
    if (Z) { goto L_00222698; }
L_00222668:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00222668; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x8u), r8); }
L_00222698:;
    r0 = 0x0u;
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

// DECOMP_FUNC(0x00310d18, 656)
// 157 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00310d18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310d18");
extern "C" u32 __h18_lift_00310d18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x40u);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    r0 = 0x1u;
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    r0 = 0x2u;
    s[18] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    r0 = 0x3u;
    s[19] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    r0 = 0x4u;
    s[21] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    r0 = 0x5u;
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = 0xbf800000u;
    r0 = (sp) + (0x4u);
    r5 = 0x0u;
    r3 = 0x0u;
    r6 = r5;
    s[20] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = 0x0u;
    _cfg_wr32(sp, s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[1] = 0x3f360b61u;
    r0 = 0x47800000u;
    s[1] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[2] = s[0];
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    s[3] = 0x47800000u;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00310de8; }
L_00310dd8:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00310dd8; }
L_00310de8:;
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00310e04; }
L_00310df4:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00310df4; }
L_00310e04:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = ((r0) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = r0;
    r0 = (r0) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r1;
    r1 = (r1) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = 0x407fc0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r0 = (r2) + ((r0 << 4u));
    r1 = (r2) + ((r1 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_rd32(r0);
    s[6] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r0 = (r0) + (0x8u);
    s[7] = _cfg_rd32((r1 + 0x4u));
    r2 = (r2) + ((r12 << 4u));
    { u32 _b = r0;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r2;
    s[5] = _cfg_rd32(_b + 0u);
    r2 = _b + 4u;
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r2;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    { u32 _b = r1;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    r2 = sp;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[8] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[12]));
    s[11] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[7]));
    s[13] = _cfg_u32((-_cfg_f32(s[3])));
    s[9] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x10u), s[11]);
    s[0] = s[9];
    s[2] = s[10];
    _cfg_wr32((sp + 0x20u), s[5]);
    _cfg_wr32((sp + 0x34u), s[4]);
    _cfg_wr32((sp + 0x38u), s[6]);
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[3])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[10]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x28u), s[1]);
    _cfg_wr32((sp + 0x18u), s[2]);
    _cfg_wr32((sp + 0x24u), s[8]);
    _cfg_wr32((sp + 0x30u), s[13]);
    _cfg_wr32((sp + 0x1cu), r6);
    _cfg_wr32((sp + 0x2cu), r6);
    _cfg_wr32((sp + 0x3cu), r6);
    r1 = (sp) + (0x10u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[3] = s[17];
    r0 = 0x49f91cu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    r1 = (r0) + (0xc4u);
    r0 = (r0) + (0xd0u);
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[3] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[1]));
    s[3] = s[19];
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    sp = (sp) + (0x40u);
    r0 = 0x1u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// DECOMP_FUNC(0x001c23e4, 660)
// 162 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c23e4");
extern "C" u32 __h18_lift_001c23e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r10 = 0x446fe8u;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r10 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001c2660; }
    r6 = 0x0u;
    s[28] = 0x3eaaaaabu;
    s[29] = 0x0u;
    r8 = 0x3u;
    r7 = 0x1u;
    _cfg_wr32(sp, s[0]);
L_001c2424:;
    r2 = _cfg_rd32((r10 + 0x30u));
    r3 = _cfg_rd32((r10 + 0x4u));
    r0 = _cfg_rd32((r10 + 0x18u));
    r1 = (r5) + ((r5 << 1u));
    r12 = _cfg_rd32((r2 + 0x10u));
    r3 = ((r3 << 3u)) - (r3);
    s[25] = s[29];
    r3 = (r3) + ((r3 << 1u));
    r1 = (r12) + ((r1 << 3u));
    r4 = (r0) + ((r3 << 3u));
    r0 = _cfg_rd32(r1);
    r3 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = (r3) + ((r0 << 4u));
    s[16] = _cfg_rd32(r0);
    s[18] = _cfg_rd32((r0 + 0x4u));
    s[17] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r1 + 0x4u));
    r0 = (r3) + ((r0 << 4u));
    s[21] = _cfg_rd32(r0);
    s[24] = _cfg_rd32((r0 + 0x4u));
    s[22] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x10u));
    s[3] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[22]));
    r0 = (r3) + ((r0 << 4u));
    s[19] = _cfg_rd32(r0);
    s[23] = _cfg_rd32((r0 + 0x4u));
    s[20] = _cfg_rd32((r0 + 0x8u));
    r0 = (r2) + ((r1 << 4u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x5cu), s[16]);
    _cfg_wr32((r4 + 0x60u), s[18]);
    _cfg_wr32((r4 + 0x64u), s[17]);
    _cfg_wr32((r4 + 0x68u), s[21]);
    _cfg_wr32((r4 + 0x6cu), s[24]);
    _cfg_wr32((r4 + 0x70u), s[22]);
    _cfg_wr32((r4 + 0x74u), s[19]);
    _cfg_wr32((r4 + 0x78u), s[23]);
    _cfg_wr32((r4 + 0x7cu), s[20]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    s[1] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[23]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[20]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x90u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[28]));
    s[1] = s[21];
    _cfg_wr32((r4 + 0x94u), s[0]);
    s[0] = s[16];
    _cfg_wr8((r4 + 0x5u), r8);
    _cfg_wr8((r4 + 0x4u), r7);
    _cfg_wr32(r4, r9);
    _cfg_wr16((r4 + 0x6u), r6);
    _cfg_wr8((r4 + 0x8u), r7);
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[17];
    s[1] = s[22];
    _cfg_wr8((r4 + 0x9u), r6);
    _cfg_wr16((r4 + 0xau), r6);
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[19];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[26] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    s[8] = s[22];
    s[7] = s[24];
    s[6] = s[21];
    s[5] = s[17];
    s[4] = s[18];
    s[3] = s[16];
    s[27] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    s[1] = s[25];
    r0 = _cfg_rd8s((r4 + 0x4u));
    s[0] = s[26];
    r3 = (r4) + (0x4cu);
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    s[2] = s[27];
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[20];
    s[7] = s[23];
    s[6] = s[19];
    s[5] = s[22];
    s[4] = s[24];
    s[3] = s[21];
    s[2] = s[27];
    s[1] = s[25];
    s[0] = s[26];
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0x50u);
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[17];
    s[7] = s[18];
    s[6] = s[16];
    s[5] = s[20];
    s[4] = s[23];
    s[3] = s[19];
    s[2] = s[27];
    s[1] = s[25];
    s[0] = s[26];
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0x54u);
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[10] = s[31];
    s[9] = s[30];
    s[8] = s[20];
    s[7] = s[23];
    s[6] = s[19];
    s[5] = s[22];
    s[4] = s[24];
    s[3] = s[21];
    s[2] = s[17];
    s[1] = s[18];
    s[0] = s[16];
    r1 = _cfg_rd8s((r4 + 0x5u));
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0xa0u);
    r2 = (r4) + (0x98u);
    s[11] = _cfg_rd32(sp);
    r0 = __h18_call_0026eb14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x4u));
    r5 = (r5) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0x4u), r0);
    r0 = _cfg_rd32((r10 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001c2424; }
L_001c2660:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x001f41ec, 660)
// 162 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001f41ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001f41ec");
extern "C" u32 __h18_lift_001f41ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r5 = r0;
    r1 = 0x0u;
    r0 = 0x1u;
    r4 = _cfg_rd32(r8);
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
    if (Z) { goto L_001f4250; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f4250:;
    r4 = _cfg_rd32(r8);
    s[0] = 0x0u;
    r0 = 0x6u;
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_001f42a0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f42a0:;
    r4 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r4) + ((r1 << 2u));
    _cfg_wr32(r4, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_001f42f4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f42f4:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x43ded0u; }
    if (Z || (N != V)) { goto L_001f438c; }
L_001f4308:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x4u));
    if (Z) { goto L_001f4334; }
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f437c; }
    goto L_001f435c;
L_001f4334:;
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f437c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002b756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001f437c; }
L_001f435c:;
    r0 = (r5) + (0x60u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r6 + 0x4u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r2 = s[1];
    r0 = __h18_call_002857f4(r0, r1, r2, r3);
L_001f437c:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f4308; }
L_001f438c:;
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001f43d0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f43d0:;
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_001f4414; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f4414:;
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_001f4458; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001f4458:;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x00247de4, 664)
// 159 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00247de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00247de4");
extern "C" u32 __h18_lift_00247de4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r1) + (0x1u);
    r9 = 0x0u;
    r6 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r2 = 0x2u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r9;
    r1 = 0x2du;
    r0 = r2;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r8 = (r6) + (0x4u);
    r4 = (r6) + (0x2u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00247e68; }
    r3 = 0x0u;
    r2 = 0x11u;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x13u;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32(sp, r9);
    goto L_00247fc0;
L_00247e68:;
    r1 = 0x43dc48u;
    r0 = _cfg_rd32((r5 + 0x18u));
    r3 = 0x0u;
    r2 = 0x11u;
    r7 = _cfg_rd8s((r1 + r0));
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x1cu));
    s[0] = 0x3f4ccccdu;
    s[4] = 0x0u;
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N == V) { goto L_00247ec8; }
    s[1] = r0;
    s[2] = 0x41a00000u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[0] = s[4];
    r0 = __h18_call_0026e97c(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop */
    goto L_00247ee4;
L_00247ec8:;
    r0 = (r0) - (0x14u);
    s[1] = r0;
    s[2] = 0x42200000u;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[4];
    r0 = __h18_call_0026e97c(r0, r1, r2, r3);
    s[16] = s[0];
L_00247ee4:;
    r10 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r5 = _cfg_rd32(r10);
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
    if (Z) { goto L_00247f30; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00247f30:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (r6) + (0x3u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = 0x12u;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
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
    if (Z) { goto L_00247fac; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_00247fac:;
    r3 = 0x0u;
    r2 = 0x13u;
    r1 = 0x2du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
L_00247fc0:;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r6) + (0x5u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = 0x14u;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0xdu;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0xeu;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0xfu;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10u;
    r1 = 0x2du;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0038a3f0, 664)
// 164 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0038a3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0038a3f0");
extern "C" u32 __h18_lift_0038a3f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x418u));
    r1 = 0xcccccccdu;
    r0 = (r0) + (0x1u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1 >> 5u);
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 3u));
    _cfg_wr32((r4 + 0x418u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0038a44c; case 1u: goto L_0038a5d0; case 2u: goto L_0038a614; case 3u: goto L_0038a634; case 4u: goto L_0038a664; default: break; } }
    goto L_0038a670;
L_0038a44c:;
    r0 = _cfg_rd32(r4);
    s[16] = 0x3f800000u;
    r5 = 0xbu;
    r0 = (r0) & ~(0x20u);
    _cfg_wr32(r4, r0);
    r0 = 0x1u;
    s[0] = s[16];
    _cfg_wr32((r4 + 0x8u), r0);
    r3 = (r4) + (0x420u);
    r2 = (~(0x0u));
    r1 = 0xeu;
    r0 = (r4) + (0x440u);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xccu);
    r3 = (r4) + (0x420u);
    r2 = (~(0x0u));
    r1 = 0xeu;
    r6 = r0;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x158u);
    _cfg_wr32(sp, r5);
    r3 = (r4) + (0x420u);
    r2 = (~(0x0u));
    r1 = 0xeu;
    r5 = r0;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038a534; }
    r1 = 0x6u;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x36u;
    r1 = 0xeu;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = r5;
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x36u;
    r1 = 0xeu;
    r0 = r5;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038a584;
L_0038a534:;
    r1 = 0x4u;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x22u;
    r1 = 0xeu;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = r5;
    r0 = __h18_call_00262430(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x22u;
    r1 = 0xeu;
    r0 = r5;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
L_0038a584:;
    r1 = 0x1u;
    r0 = (r4) + (0x440u);
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = 0x1u;
    r0 = r5;
    _cfg_wr8((r0 + 0x3cu), r1);
    r1 = 0x7u;
    r0 = r6;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x47u;
    r1 = 0xeu;
    r0 = r6;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r4) + (0x440u);
L_0038a5c8:;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    goto L_0038a670;
L_0038a5d0:;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x158u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x440u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038a670; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) | (0x20u);
    _cfg_wr32(r4, r0);
    r0 = 0x2u;
L_0038a60c:;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0038a670;
L_0038a614:;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x158u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xccu);
    goto L_0038a5c8;
L_0038a634:;
    r0 = (r4) + (0x440u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x158u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x440u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { goto L_0038a670; }
    goto L_0038a60c;
L_0038a664:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x30u);
    _cfg_wr32(r4, r0);
L_0038a670:;
    sp = (sp) + (0x8u);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x0012d638, 668)
// 161 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0012d638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012d638");
extern "C" u32 __h18_lift_0012d638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0xccu;
    r7 = r0;
    r10 = r1;
    r6 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r5 = r0;
L_0012d668:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r6);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0012d668; }
    r1 = 0x474f4643u;
    r2 = 0x40000042u;
    r0 = 0x6000000u;
    _cfg_wr32((r5 + 0x8u), r0);
    _cfg_wr32((r5 + 0x4u), r1);
    _cfg_wr32(r5, r2);
    _cfg_wr32((r5 + 0x10u), r6);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r4 = (r5) + (0xcu);
    r8 = 0x100u;
    _cfg_wr32((r5 + 0x14u), r6);
    if (Z) { goto L_0012d740; }
    r0 = r10;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (!C) { r8 = r0; }
    r0 = _cfg_rd32(r7);
    r1 = (r8) + (0x1u);
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r9 = r0;
    r2 = r8;
    r1 = r10;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r9) - (r4); }
    _cfg_wr8((r9 + r8), r6);
    if (!Z) { _cfg_wr32(r4, r0); }
    if (Z) { goto L_0012d740; }
L_0012d6f0:;
    _cfg_wr32((r5 + 0x20u), r6);
    _cfg_wr32((r5 + 0x24u), r6);
    s[17] = 0x3f800000u;
    _cfg_wr32((r5 + 0x28u), r6);
    _cfg_wr32((r5 + 0x2cu), r6);
    _cfg_wr32((r5 + 0x30u), s[17]);
    s[16] = 0x0u;
    _cfg_wr32((r5 + 0x34u), s[17]);
    _cfg_wr32((r5 + 0x38u), s[17]);
    _cfg_wr32((r5 + 0x3cu), s[16]);
    _cfg_wr32((r5 + 0x40u), s[16]);
    r0 = 0x476634u;
    _cfg_wr32((r5 + 0x44u), s[16]);
    _cfg_wr32((r5 + 0x48u), s[16]);
    _cfg_wr32((r5 + 0x4cu), s[16]);
    _cfg_wr32((r5 + 0x50u), s[16]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0012d79c; }
    goto L_0012d748;
L_0012d740:;
    _cfg_wr32(r4, r6);
    goto L_0012d6f0;
L_0012d748:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0012d79c; }
    r0 = 0x4efd6cu;
    s[0] = s[16];
    _cfg_wr32(r0, s[17]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[17]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[17]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_0012d79c:;
    r0 = 0x4efd6cu;
    lr = (r5) + (0x84u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r4 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r9 = _cfg_rd32(_b + 20u);
    r10 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r4);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x20u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r5 + 0xb0u), r0);
    r0 = (r5) + (0xa4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r7;
    r1 = _cfg_rd32((r5 + 0x18u));
    r2 = 0x4u;
    r1 = (r1) | (0x1u);
    _cfg_wr32((r5 + 0x18u), r1);
    r1 = _cfg_rd32(r7);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x14u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x14u;
L_0012d7f0:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r6);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0012d7f0; }
    r1 = _cfg_rd32(r7);
    r0 = r7;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x10u;
L_0012d81c:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r6);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0012d81c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r5) + (0xc8u);
    if (!Z) { r1 = (r3) - (r0); }
    if (Z) { _cfg_wr32(r0, r6); }
    if (!Z) { _cfg_wr32(r0, r1); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = (r5) + (0xc4u);
    if (!Z) { r1 = (r8) - (r0); }
    if (Z) { _cfg_wr32(r0, r6); }
    if (!Z) { _cfg_wr32(r0, r1); }
    r0 = 0x80000000u;
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32(r7);
    r0 = r7;
    r4 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x210u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (!Z) { r1 = (r2) - (0x4u); }
    if (!Z) { r0 = 0x42u; }
    if (Z) { goto L_0012d894; }
L_0012d884:;
    _cfg_wr32((r1 + 0x4u), r4);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0x8u), r4);
    r1 = (r1 + 0x8u);
    if (!Z) { goto L_0012d884; }
L_0012d894:;
    r0 = 0x210u;
    _cfg_wr32((r8 + 0xcu), r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r8) + (0x10u);
    if (!Z) { r1 = (r2) - (r0); }
    if (Z) { _cfg_wr32(r0, r6); }
    if (!Z) { _cfg_wr32(r0, r1); }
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
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015a050, 668)
// 159 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0015a050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a050");
extern "C" u32 __h18_lift_0015a050(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = _cfg_rd16((r0 + 0x6cu));
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0015a078; }
    r0 = r4;
    r0 = __h18_call_00153830(r0, r1, r2, r3);
    r5 = 0x1u;
L_0015a078:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0015a0d0; }
    r0 = _cfg_rd32((r4 + 0x20u));
    s[1] = 0x3800280du;
    s[0] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_00153408(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015a0cc; }
    r0 = _cfg_rd16((r4 + 0x6cu));
    r1 = (r0) | (0x20u);
    _cfg_wr16((r4 + 0x6cu), r1);
L_0015a0cc:;
    r5 = 0x1u;
L_0015a0d0:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_0015a0f4; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd8((r4 + 0xfu));
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_00153698(r0, r1, r2, r3);
    r5 = 0x1u;
L_0015a0f4:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0015a118; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd16s((r4 + 0x10u));
    r3 = _cfg_rd16s((r4 + 0x12u));
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_001536f0(r0, r1, r2, r3);
L_0015a118:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0015a14c; }
    r1 = _cfg_rd16s((r4 + 0x1au));
    r12 = _cfg_rd16s((r4 + 0x1cu));
    r0 = _cfg_rd16s((r4 + 0x18u));
    r2 = _cfg_rd16s((r4 + 0x14u));
    r3 = _cfg_rd16s((r4 + 0x16u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_00153750(r0, r1, r2, r3);
L_0015a14c:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0015a1c0; }
    r0 = _cfg_rd8((r4 + 0xeu));
    r2 = 0x2u;
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015a178; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    goto L_0015a1a4;
L_0015a178:;
    s[0] = _cfg_rd32((r4 + 0x28u));
    r1 = 0x3faaaaabu;
    r0 = s[0];
    r3 = 0x1u;
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x0u; }
    if (!Z && (N == V)) { goto L_0015a1a4; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { r3 = 0x2u; }
L_0015a1a4:;
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_001533a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0015a1c8;
L_0015a1c0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015a2b8; }
L_0015a1c8:;
    r1 = 0x578u;
    r3 = _cfg_rd16((r4 + 0x1eu));
    r2 = 0x0u;
    r2 = 0x40b690u;
    _cfg_wr32((r4 + 0x2cu), r1);
    r1 = 0x18u;
    r1 = (r1) & ((r3 << 1u));
    r0 = (r3) & (0x3u);
    r1 = (r1) + (r2);
    r2 = (r1) + ((r0 << 2u));
    s[2] = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r2 - 0x4u));
    s[0] = 0x44af0000u;
    r3 = 0x40b6a8u;
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    _cfg_wr32((r4 + 0x2cu), r1);
    r2 = _cfg_rd8((r4 + 0xeu));
    r2 = (r3) + ((r2 << 3u));
    r2 = (r2) + ((r0 << 2u));
    r3 = (r3) + (0x18u);
    r2 = _cfg_rd32((r2 - 0x4u));
    r1 = (r1) + (r2);
    _cfg_wr32((r4 + 0x2cu), r1);
    r2 = _cfg_rd8((r4 + 0xfu));
    r2 = (r3) + ((r2 << 3u));
    r0 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x4u));
    r1 = (r1) + (r0);
    _cfg_wr32((r4 + 0x2cu), r1);
    r2 = _cfg_rd32((r4 + 0x48u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r4 + 0x4cu)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0015a278; }
    r2 = _cfg_rd32((r4 + 0x50u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r4 + 0x54u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015a27c; }
L_0015a278:;
    r0 = 0x2u;
L_0015a27c:;
    r2 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r4 + 0x5cu)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0015a2a4; }
    r2 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r4 + 0x64u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015a2a8; }
L_0015a2a4:;
    r0 = (r0) + (0x1u);
L_0015a2a8:;
    r2 = 0x113u;
    r0 = (r0) * (r2);
    r1 = (r1) + ((r0 << 3u));
    _cfg_wr32((r4 + 0x2cu), r1);
L_0015a2b8:;
    r0 = _cfg_rd16((r4 + 0x6cu));
    r0 = (r0) & (0x8000u);
    _cfg_wr16((r4 + 0x6cu), r0);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013d110, 672)
// 161 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_0013d110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013d110");
extern "C" u32 __h18_lift_0013d110(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = 0x134u;
    r9 = r1;
    r5 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = r0;
L_0013d140:;
    r7 = _cfg_sub_f(r7, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r5);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0013d140; }
    r0 = 0x7010000u;
    r1 = 0x4e465443u;
    r2 = 0x400000a2u;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(r4, r2);
    _cfg_wr32((r4 + 0x10u), r5);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r7 = (r4) + (0xcu);
    r8 = 0x100u;
    _cfg_wr32((r4 + 0x14u), r5);
    if (Z) { goto L_0013d218; }
    r0 = r9;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x100u, N, Z, C, V);
    if (!C) { r8 = r0; }
    r0 = _cfg_rd32(r6);
    r1 = (r8) + (0x1u);
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0;
    r2 = r8;
    r1 = r9;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r10) - (r7); }
    _cfg_wr8((r10 + r8), r5);
    if (!Z) { _cfg_wr32(r7, r0); }
    if (Z) { goto L_0013d218; }
L_0013d1c8:;
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    s[17] = 0x3f800000u;
    _cfg_wr32((r4 + 0x28u), r5);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x30u), s[17]);
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x34u), s[17]);
    _cfg_wr32((r4 + 0x38u), s[17]);
    _cfg_wr32((r4 + 0x3cu), s[16]);
    _cfg_wr32((r4 + 0x40u), s[16]);
    r0 = 0x476634u;
    _cfg_wr32((r4 + 0x44u), s[16]);
    _cfg_wr32((r4 + 0x48u), s[16]);
    _cfg_wr32((r4 + 0x4cu), s[16]);
    _cfg_wr32((r4 + 0x50u), s[16]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0013d270; }
    goto L_0013d220;
L_0013d218:;
    _cfg_wr32(r7, r5);
    goto L_0013d1c8;
L_0013d220:;
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013d270; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[17]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x2cu), s[16]);
    r0 = 0x476634u;
    r0 = r0;
L_0013d270:;
    r0 = 0x4efd6cu;
    lr = (r4) + (0x84u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r9 = _cfg_rd32(_b + 20u);
    r10 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x20u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0xb0u), r0);
    r0 = (r4) + (0xa4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r6;
    r1 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x4u;
    r1 = (r1) | (0x1u);
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = _cfg_rd32(r6);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x10u;
L_0013d2c4:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r5);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0013d2c4; }
    r9 = 0x40000000u;
    _cfg_wr32((r8 + 0xcu), r5);
    _cfg_wr32(r8, r9);
    _cfg_wr32((r8 + 0x4u), r5);
    r1 = _cfg_rd32(r6);
    r0 = r6;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0xcu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xcu;
L_0013d300:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r5);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0013d300; }
    r1 = _cfg_rd32(r6);
    r0 = r6;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x10u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r3 = r0;
    r1 = 0x10u;
L_0013d32c:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r5);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0013d32c; }
    _cfg_wr32((r3 + 0x4u), r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r7) + (0x8u);
    _cfg_wr32(r3, r9);
    _cfg_wr32((r3 + 0xcu), r5);
    if (!Z) { r1 = (r3) - (r0); }
    if (Z) { _cfg_wr32(r0, r5); }
    if (!Z) { _cfg_wr32(r0, r1); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x118u);
    _cfg_wr32(r7, r5);
    _cfg_wr32((r7 + 0x4u), r5);
    if (!Z) { r1 = (r8) - (r0); }
    if (Z) { _cfg_wr32(r0, r5); }
    if (!Z) { _cfg_wr32(r0, r1); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x11cu);
    if (!Z) { r1 = (r7) - (r0); }
    if (Z) { _cfg_wr32(r0, r5); }
    if (!Z) { _cfg_wr32(r0, r1); }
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
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_00246c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246c68"); // 0x00246c68
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
// DECOMP_FUNC(0x002f9bf4, 672)
extern "C" u32 __h18_lift_002f9bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f9bf4");
extern "C" u32 __h18_lift_002f9bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x34u));
    { u32 _a = (r4 + 0x3cu); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r3 = _cfg_rd32((r7 + 0x34u));
    r5 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C || Z) { goto L_002f9c1c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002f9e80; }
L_002f9c1c:;
    r1 = (r7) + (0x24u);
    r0 = r7;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x30u));
    s[0] = 0x3b808081u;
    r1 = 0x4ea81cu;
    r12 = (r2 << 8u);
    r10 = (r2 << 16u);
    r3 = (r2 >> 24u);
    r9 = (r12 >> 24u);
    s[2] = r3;
    r12 = (r10 >> 24u);
    s[1] = r9;
    r2 = (r2) & (0xffu);
    s[3] = r12;
    s[4] = r2;
    s[6] = _cfg_u32(static_cast<float>(s[2]));
    r2 = (r1) + (0x118u);
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    r12 = (r0 << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r0 >> 24u);
    r12 = (r12 >> 24u);
    r9 = (r0) & (0xffu);
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x110u), s[1]);
    s[1] = r3;
    _cfg_wr32((r1 + 0x114u), s[4]);
    s[4] = r9;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r2 = (r0 << 8u);
    s[2] = r12;
    r2 = (r2 >> 24u);
    s[3] = r2;
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r0 = (r1) + (0x100u);
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    _cfg_wr32((r1 + 0x10cu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = (r1) + (0x100u);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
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
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r8 = (r8) & ~(0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[1];
    r2 = (r1) & (0xffu);
    r1 = s[0];
    r0 = (r0) | ((r2 << 8u));
    r1 = (r1) & (0xffu);
    r0 = (r0) | (r1);
    r1 = _cfg_rev32(r0);
    r2 = _cfg_rev32(r0);
    r12 = _cfg_rev32(r0);
    r3 = (r1 >> 24u);
    r1 = _cfg_rev32(r0);
    r2 = (r2 >> 16u);
    r0 = (r8) | (r3);
    r2 = (r2 << 8u);
    r0 = (r0) & ~(0xff00u);
    r2 = (r2) & (0xff00u);
    r3 = (r12 >> 8u);
    r0 = (r0) | (r2);
    r2 = (r3 << 16u);
    r0 = (r0) & ~(0xff0000u);
    r2 = (r2) & (0xff0000u);
    r0 = (r0) | (r2);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    _cfg_wr32((r5 + 0x50u), r0);
    r0 = _cfg_rd8((r5 + 0x53u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f9e80; }
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r1 + 0x30u), r0);
    r1 = (r4) + (0x20u);
    r0 = _cfg_rd32((r6 + 0x4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r0) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((r6 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r4) + (0x10u);
    r0 = _cfg_rd32((r6 + 0x4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r0) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f9e40; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r2 = 0x472718u;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002f9e40:;
    r3 = (r4) + (0x20u);
    r2 = (r4) + (0x10u);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_00246c68(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r5);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r5, r0);
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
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
    return __h18_call_00256c90(r0, r1, r2, r3);
L_002f9e80:;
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


// DECOMP_FUNC(0x0032c630, 672)
// 165 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0032c630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032c630");
extern "C" u32 __h18_lift_0032c630(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    s[0] = 0x0u;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    s[16] = 0x3f800000u;
    r5 = r1;
    _cfg_wr32((r0 + 0x2fcu), s[16]);
    _cfg_wr32((r0 + 0x300u), s[16]);
    _cfg_wr32((r0 + 0x304u), s[0]);
    _cfg_wr32((r0 + 0x2dcu), r1);
    r0 = (r0 + 0x2dcu);
    r6 = 0x97u;
    _cfg_wr8((r0 + 0x4u), r1);
L_0032c668:;
    r0 = ((r5 << 3u)) - (r5);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r3 = r4;
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x20u);
    r2 = (~(0x0u));
    r1 = 0x18u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0032c668; }
    r0 = _cfg_rd32((r4 + 0x2f8u));
    r1 = 0x3e8u;
    r1 = (r0) * (r1);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2f0u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0032c8b8; case 1u: goto L_0032c8b8; case 2u: goto L_0032c71c; case 3u: goto L_0032c770; case 4u: goto L_0032c8b8; case 5u: goto L_0032c8b8; case 6u: goto L_0032c8b8; case 7u: goto L_0032c8b8; case 8u: goto L_0032c7e4; case 9u: goto L_0032c8b8; case 10u: goto L_0032c8b8; case 11u: goto L_0032c8b8; case 12u: goto L_0032c83c; case 13u: goto L_0032c814; case 14u: goto L_0032c8b8; case 15u: goto L_0032c8b8; case 16u: goto L_0032c83c; case 17u: goto L_0032c71c; case 18u: goto L_0032c8b8; case 19u: goto L_0032c898; default: break; } }
    goto L_0032c8b8;
L_0032c71c:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x1u;
    r2 = (r1) + ((r1 << 1u));
    r1 = ((r1 << 7u)) - (r2);
    r1 = (r0) + ((r1 << 3u));
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2f8u));
    sp = (sp) + (0x8u);
    r1 = 0x2u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = (r0) + ((r0 << 1u));
    r0 = ((r0 << 7u)) - (r2);
    r2 = (r1) + ((r0 << 3u));
    r0 = (r4) + (0xacu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x18u;
    return __h18_call_00296154(r0, r1, r2, r3);
L_0032c770:;
    r0 = _cfg_rd32((r4 + 0x2f8u));
    r1 = 0x3e8u;
    r2 = (r0) * (r1);
    r1 = 0x18u;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x20u);
    _cfg_wr8((r0 + 0x3cu), r1);
    r0 = _cfg_rd32((r4 + 0x2f8u));
    r1 = 0x3e8u;
    r1 = (r0) * (r1);
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2f8u));
    r1 = 0x3e8u;
    r2 = (r0) * (r1);
    r1 = 0x18u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = (r4) + (0xacu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002eb724(r0, r1, r2, r3);
L_0032c7e4:;
    r5 = 0x13881u;
    r0 = (r4) + (0x20u);
    r1 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r3 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = (r5) - (0x1u);
    r0 = (r4) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x18u;
    return __h18_call_00262448(r0, r1, r2, r3);
L_0032c814:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = (r1) + ((r1 << 1u));
    r1 = ((r1 << 7u)) - (r2);
    r1 = (r0) + ((r1 << 3u));
    r0 = (r4) + (0xacu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b90e0(r0, r1, r2, r3);
L_0032c83c:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x1u;
    r2 = (r1) + ((r1 << 1u));
    r1 = ((r1 << 7u)) - (r2);
    r1 = (r0) + ((r1 << 3u));
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x2u;
    r2 = (r1) + ((r1 << 1u));
    r1 = ((r1 << 7u)) - (r2);
    r1 = (r0) + ((r1 << 3u));
    r0 = (r4) + (0x138u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = (r4) + (0x138u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf030(r0, r1, r2, r3);
L_0032c898:;
    r0 = _cfg_rd32((r4 + 0x2f8u));
    r1 = 0x3e8u;
    r1 = (r0) * (r1);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032c814;
L_0032c8b8:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c2678, 676)
// 167 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_001c2678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c2678");
extern "C" u32 __h18_lift_001c2678(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r9 = 0x446fe8u;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r9 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001c2908; }
    r6 = 0x0u;
    s[28] = 0x3e800000u;
    r7 = 0x4u;
    r10 = 0x1u;
L_001c26b0:;
    r0 = _cfg_rd32((r9 + 0x8u));
    r1 = _cfg_rd32((r9 + 0x30u));
    r2 = _cfg_rd32((r9 + 0x1cu));
    r3 = (r5) + ((r5 << 1u));
    r0 = ((r0 << 3u)) - (r0);
    r4 = _cfg_rd32((r1 + 0x18u));
    r12 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r3 << 3u));
    r4 = (r2) + ((r12 << 3u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[25] = _cfg_rd32(_b + 0u);
    s[26] = _cfg_rd32(_b + 4u);
    s[27] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0x8u));
    s[5] = s[27];
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x10u));
    s[6] = s[22];
    s[8] = s[24];
    r2 = (r3) + ((r2 << 4u));
    r0 = (r1) + ((r0 << 4u));
    { u32 _b = r2;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    s[21] = _cfg_rd32(_b + 8u);
    }
    r1 = (r4) + (0x5cu);
    s[7] = s[23];
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xcu);
    s[11] = s[21];
    s[10] = s[20];
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[9] = s[19];
    r0 = r10;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[26]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[2] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[25]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[27]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[22]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[23]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[24]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[20]));
    s[4] = s[26];
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[28]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    s[3] = s[25];
    _cfg_wr32((r4 + 0x8cu), s[1]);
    _cfg_wr32((r4 + 0x90u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    s[2] = s[18];
    s[1] = s[17];
    _cfg_wr32((r4 + 0x94u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r1 = (r4) + (0x80u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    _cfg_wr32(_b + 8u, s[21]);
    }
    r1 = (r4) + (0x74u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    _cfg_wr32(_b + 8u, s[24]);
    }
    r1 = (r4) + (0x68u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    _cfg_wr32(_b + 8u, s[27]);
    }
    r1 = sp;
    _cfg_wr8((r4 + 0x5u), r7);
    _cfg_wr8((r4 + 0x4u), r10);
    _cfg_wr32(r4, r8);
    _cfg_wr16((r4 + 0x6u), r6);
    _cfg_wr8((r4 + 0x8u), r0);
    _cfg_wr8((r4 + 0x9u), r6);
    _cfg_wr16((r4 + 0xau), r6);
    s[0] = s[16];
    r0 = __h18_call_0026ea7c(r0, r1, r2, r3);
    s[8] = s[27];
    s[7] = s[26];
    s[6] = s[25];
    s[5] = s[18];
    s[4] = s[17];
    s[3] = s[16];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[27];
    s[4] = s[26];
    s[3] = s[25];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x50u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[21];
    s[7] = s[20];
    s[6] = s[19];
    s[5] = s[24];
    s[4] = s[23];
    s[3] = s[22];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x54u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[18];
    s[7] = s[17];
    s[6] = s[16];
    s[5] = s[21];
    s[4] = s[20];
    s[3] = s[19];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x58u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x40u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[11] = s[21];
    s[10] = s[20];
    s[9] = s[19];
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[27];
    s[4] = s[26];
    s[3] = s[25];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r1 = _cfg_rd8s((r4 + 0x5u));
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0xa0u);
    r2 = (r4) + (0x98u);
    r0 = __h18_call_0026eb14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x8u));
    r5 = (r5) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r9 + 0x8u), r0);
    r0 = _cfg_rd32((r9 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001c26b0; }
L_001c2908:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x00132240, 680)
// 163 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00132240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132240");
extern "C" u32 __h18_lift_00132240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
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
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r4 = r0;
    sp = (sp) - (0x10cu);
    if (Z) { r7 = 0x0u; }
    if (!Z) { r7 = 0x1u; }
    r10 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x4dad80u;
    r0 = (r7) + ((r7 << 1u));
    r8 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd8((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013235c; }
    r0 = _cfg_rd8((r8 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013235c; }
    r9 = 0x464b84u;
    r11 = 0x464b8cu;
    r0 = _cfg_rd32((r9 + (r7 << 2u)));
    r1 = _cfg_rd32((r11 + (r7 << 2u)));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_002abe74(r0, r1, r2, r3);
    r0 = 0x464b7cu;
    r6 = _cfg_rd32((r9 + (r7 << 2u)));
    r5 = _cfg_rd32((r0 + (r7 << 2u)));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002abdf4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002abde8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r0 = __h18_call_002c50d0(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = r10;
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002abc9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_002c52f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r11 + (r7 << 2u)));
    r0 = _cfg_rd32((r9 + (r7 << 2u)));
    r0 = __h18_call_002c028c(r0, r1, r2, r3);
    r1 = 0x464b94u;
    r0 = _cfg_rd32((r9 + (r7 << 2u)));
    r1 = _cfg_rd32((r1 + (r7 << 2u)));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_002abe74(r0, r1, r2, r3);
    r0 = 0x464b7cu;
    r6 = _cfg_rd32((r9 + (r7 << 2u)));
    r5 = _cfg_rd32((r0 + (r7 << 2u)));
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002abdf4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002abde8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r8 + 0x5u), r0);
L_0013235c:;
    r0 = _cfg_rd8((r8 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00132460; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132420; }
    r1 = _cfg_rd32((sp + 0x110u));
    r2 = 0x0u;
    r0 = r10;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
L_00132380:;
    r0 = _cfg_rd32((sp + 0x118u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132434; }
    r6 = 0x4652a0u;
    r9 = 0x0u;
    r3 = r10;
    r5 = _cfg_rd32(r6);
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002abc9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r9 = _cfg_rd32(r6); }
    if (!Z) { (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_sub_f(r9, r5, N, Z, C, V); }
    if (Z) { goto L_00132454; }
    (void)_cfg_sub_f(r9, r5, N, Z, C, V);
    r4 = 0x0u;
    r6 = r4;
    if (C && !Z) { r11 = (sp) + (0x8u); }
    if (!C || Z) { goto L_00132454; }
L_001323e0:;
    r0 = _cfg_rd32(r5);
    r3 = 0x410348u;
    r2 = (0xffu) - (r4);
    _cfg_wr32(sp, r0);
    r1 = (0x100u) - (r4);
    r0 = (r11) + (r4);
    r0 = __h18_call_0013c030(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    r4 = (r4) + (r0);
    if (Z) { r4 = 0x0u; }
    r5 = (r5) + (0x4u);
    if (Z) { r6 = r4; }
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (!C) { goto L_001323e0; }
    goto L_00132454;
L_00132420:;
    r0 = _cfg_rd32((r8 + 0x10u));
    r0 = __h18_call_002abb68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00132380;
L_00132434:;
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = r10;
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002abc9c(r0, r1, r2, r3);
L_00132454:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r8 + 0x10u)); }
    if (Z) { r0 = __h18_call_00138bb8(r0, r1, r2, r3); }
L_00132460:;
    r0 = _cfg_rd8((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x5u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0013249c; }
    r1 = _cfg_rd32((sp + 0x110u));
    r2 = 0x0u;
    r0 = r10;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x8u));
    /* nop/hint */
    r0 = __h18_call_002c5094(r0, r1, r2, r3);
    r0 = r10;
    /* nop/hint */
    r0 = __h18_call_002b77b8(r0, r1, r2, r3);
L_0013249c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001324c4; }
    r1 = _cfg_rd32((sp + 0x110u));
    r2 = 0x0u;
    r0 = r10;
    r0 = __h18_call_002abbb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x10u));
    sp = (sp) + (0x11cu);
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
    return __h18_call_002abb50(r0, r1, r2, r3);
L_001324c4:;
    sp = (sp) + (0x11cu);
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

extern "C" u32 __h18_call_002a2f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2f1c"); // 0x002a2f1c
// DECOMP_FUNC(0x002a3d50, 680)
extern "C" u32 __h18_lift_002a3d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3d50");
extern "C" u32 __h18_lift_002a3d50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r4) + (0x40u);
    r11 = 0x4ea81cu;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    r6 = (r11) + (0x100u);
    sp = (sp) - (0x14u);
    r5 = r11;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r1 = (r11) + (0x110u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r4) + (0x50u);
    r0 = (r5) + (0x100u);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_rd32((r11 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x104u));
    s[1] = _cfg_rd32((r11 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x108u));
    s[1] = _cfg_rd32((r11 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_rd32((r6 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xcu), s[0]);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    s[20] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r6);
    }
    _cfg_wr32((r5 + 0x10cu), r12);
    r0 = __h18_call_002a2f1c(r0, r1, r2, r3);
    r0 = (r5) + (0x144u);
    s[0] = _cfg_rd32((r4 + 0x60u));
    s[1] = _cfg_rd32((r4 + 0x74u));
    r4 = _cfg_rd32((r4 + 0x8cu));
    r6 = (r5) + (0x16cu);
    { u32 _b = r0;
    s[23] = _cfg_rd32(_b + 0u);
    s[24] = _cfg_rd32(_b + 4u);
    }
    r0 = (r5) + (0x150u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    { u32 _b = r0;
    s[25] = _cfg_rd32(_b + 0u);
    s[26] = _cfg_rd32(_b + 4u);
    }
    r0 = (r5) + (0x158u);
    r7 = _cfg_rd32((r5 + 0x164u));
    r8 = _cfg_rd32((r5 + 0x178u));
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[21] = _cfg_rd32((r5 + 0x140u));
    s[22] = _cfg_rd32((r5 + 0x14cu));
    s[31] = _cfg_rd32((r5 + 0x168u));
    s[27] = _cfg_rd32((r5 + 0x17cu));
    if (!Z) { r5 = 0x464110u; }
    { u32 _b = r0;
    s[28] = _cfg_rd32(_b + 0u);
    s[29] = _cfg_rd32(_b + 4u);
    s[30] = _cfg_rd32(_b + 8u);
    }
    if (Z) { goto L_002a3fe0; }
L_002a3e38:;
    r0 = (r11) + (0x100u);
    r1 = r11;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_002a3e58; }
    s[0] = 0x40a00000u;
    _cfg_wr32((r1 + 0x104u), s[0]);
L_002a3e58:;
    r2 = (r4) + (0x40u);
    r0 = (r1) + (0x110u);
    { u32 _b = r2;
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
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_002a3ea4; }
    s[3] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_rd32((r1 + 0x114u));
    s[2] = _cfg_rd32((r1 + 0x118u));
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r1 + 0x110u), s[3]);
    _cfg_wr32((r1 + 0x114u), s[0]);
    _cfg_wr32((r1 + 0x118u), s[2]);
    _cfg_wr32((r1 + 0x11cu), s[1]);
L_002a3ea4:;
    _cfg_wr32((r1 + 0x140u), s[21]);
    _cfg_wr32((r1 + 0x14cu), s[22]);
    r0 = (r1) + (0x144u);
    lr = (r1) + (0x114u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[23]);
    _cfg_wr32(_b + 4u, s[24]);
    }
    r0 = (r1) + (0x150u);
    r3 = (r1) + (0x110u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    }
    r0 = (r1) + (0x158u);
    r2 = (r1) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[28]);
    _cfg_wr32(_b + 4u, s[29]);
    _cfg_wr32(_b + 8u, s[30]);
    }
    r0 = (r1) + (0x16cu);
    _cfg_wr32((r1 + 0x164u), r7);
    _cfg_wr32((r1 + 0x168u), s[31]);
    _cfg_wr32((r1 + 0x178u), r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = (r1) + (0x140u);
    _cfg_wr32((r1 + 0x17cu), s[27]);
    s[0] = _cfg_rd32((r1 + 0x110u));
    s[3] = _cfg_rd32((r1 + 0x140u));
    s[6] = _cfg_rd32((r1 + 0x144u));
    s[9] = _cfg_rd32((r1 + 0x148u));
    s[12] = _cfg_rd32((r1 + 0x14cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[9] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[9]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[12]));
    { u32 _b = lr;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r12 = r2;
    s[4] = _cfg_rd32((r1 + 0x150u));
    s[7] = _cfg_rd32((r1 + 0x154u));
    s[10] = _cfg_rd32((r1 + 0x158u));
    s[13] = _cfg_rd32((r1 + 0x15cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[13])));
    s[5] = _cfg_rd32((r1 + 0x160u));
    s[8] = _cfg_rd32((r1 + 0x164u));
    s[11] = _cfg_rd32((r1 + 0x168u));
    s[14] = _cfg_rd32((r0 + 0x2cu));
    r0 = (sp) + (0x8u);
    r1 = sp;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[8])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[11])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    _cfg_wr32(r3, s[3]);
    _cfg_wr32((r3 + 0x4u), s[6]);
    _cfg_wr32((r3 + 0x8u), s[9]);
    _cfg_wr32((r3 + 0xcu), s[0]);
    s[1] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32(r2, s[1]);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[9]));
    _cfg_wr32((r2 + 0x8u), s[1]);
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r12 + 0x8u));
    s[1] = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r12;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = _cfg_rd32((r4 + 0x90u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r5) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a3e38; }
L_002a3fe0:;
    sp = (sp) + (0x14u);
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


// DECOMP_FUNC(0x0036f674, 680)
// 169 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0036f674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f674");
extern "C" u32 __h18_lift_0036f674(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = 0x0u;
    if (Z) { goto L_0036f69c; }
    r0 = _cfg_rd32(r1);
    r2 = 0x80000002u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r5 = r1; }
    if (Z) { goto L_0036f6a0; }
L_0036f69c:;
    r5 = 0x0u;
L_0036f6a0:;
    r0 = (r5) + (0x34u);
    r2 = _cfg_rd32((r5 + 0x34u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r10; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f910; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x471c40u; }
    r2 = 0x0u;
    if (Z) { r6 = _cfg_rd32(r0); }
    _cfg_wr32((r5 + 0x44u), r6);
    r0 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036f70c; }
L_0036f6e4:;
    r3 = _cfg_rd32((r5 + 0x34u));
    r0 = (r5) + (0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r10; }
    _cfg_wr32((r0 + (r2 << 2u)), r1);
    r0 = _cfg_rd32((r5 + 0x20u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036f6e4; }
L_0036f70c:;
    r0 = _cfg_rd32(r6);
    r2 = 0x4u;
    r1 = 0x298u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f780; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r2 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r10; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r10);
    }
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x88u), r10);
    _cfg_wr32((r0 + 0x8cu), r10);
    _cfg_wr32((r0 + 0x290u), r10);
    r1 = r2;
    _cfg_wr32((r0 + 0x294u), r10);
L_0036f75c:;
    r3 = (r0) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    r12 = (r0) + ((r2 << 2u));
    _cfg_wr32((r3 + 0x8u), r10);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x8u), r10);
    if (N != V) { goto L_0036f75c; }
L_0036f780:;
    r4 = r0;
    _cfg_wr32((r5 + 0x40u), r0);
    r0 = __h18_call_00368638(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_003e2d24(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r6);
    r2 = 0x4u;
    r1 = r9;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r1 = r0;
    r2 = r9;
    r0 = r4;
    r0 = __h18_call_003e2490(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), r8);
    r0 = _cfg_rd32((r5 + 0x28u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036f910; }
L_0036f7e0:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = (r5) + (0x2cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    { u32 _a = (r1 + (r4 << 2u)); u32 _wb = (r1 + (r4 << 2u)); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r10; }
    _cfg_wr32(sp, r1);
    r12 = _cfg_rd32((r5 + 0x34u));
    r2 = r1;
    r1 = (r5) + (0x34u);
    r2 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r12); }
    if (Z) { r1 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r1 + (r2 << 2u)));
    r1 = (r5) + (0x2cu);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = r10; }
    r2 = 0x0u;
    { u32 _a = (r1 + (r4 << 2u)); u32 _wb = (r1 + (r4 << 2u)); r8 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r8); }
    if (Z) { r1 = r10; }
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { lr = _cfg_rd32((r5 + 0x30u)); }
    if (N == V) { (void)_cfg_sub_f(lr, r1, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0036f878; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = (r5) + (0x34u);
    if (!Z) { r2 = (r2) + (r12); }
    if (Z) { r2 = r10; }
    r2 = _cfg_rd32((r2 + (r1 << 2u)));
L_0036f878:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = (r5) + (0x2cu);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    _cfg_wr32(sp, r0);
    _cfg_wr32((r0 + 0x4u), r3);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    _cfg_wr32(sp, r0);
    _cfg_wr32((r0 + 0x8u), r2);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = (r5) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    _cfg_wr32(sp, r0);
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_0036ff14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x28u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036f7e0; }
L_0036f910:;
    r0 = r7;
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

// DECOMP_FUNC(0x001d03a4, 684)
// 168 ARM instructions through unconditional bx; 12 trailing data bytes.
extern "C" u32 __h18_lift_001d03a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d03a4");
extern "C" u32 __h18_lift_001d03a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = (r1) - (0x34u);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    r2 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (!C) { switch (r0) { case 0u: goto L_001d0420; case 1u: goto L_001d044c; case 2u: goto L_001d047c; case 3u: goto L_001d04ac; case 4u: goto L_001d04e0; case 5u: goto L_001d04fc; case 6u: goto L_001d0518; case 7u: goto L_001d0534; case 8u: goto L_001d05bc; case 9u: goto L_001d05a4; case 10u: goto L_001d05bc; case 11u: goto L_001d05bc; case 12u: goto L_001d0550; case 13u: goto L_001d056c; case 14u: goto L_001d0588; case 15u: goto L_001d0420; case 16u: goto L_001d044c; case 17u: goto L_001d047c; case 18u: goto L_001d04ac; case 19u: goto L_001d047c; case 20u: goto L_001d0420; case 21u: goto L_001d044c; case 22u: goto L_001d04ac; default: break; } }
    goto L_001d05bc;
L_001d0420:;
    r0 = 0x432cf8u;
    r2 = (r2 >> 16u);
    r2 = (r2 << 16u);
    r12 = _cfg_rd16((r0 + 0x90u));
    r0 = (r0) + (0x100u);
    r4 = _cfg_rd16((r0 + 0x44u));
    r5 = _cfg_rd16((r0 + 0xd4u));
    r12 = ((r12) & 0xFFFFu);
    r1 = (r12) | ((r4 << 16u));
    r0 = ((r5) & 0xFFFFu);
    goto L_001d04d8;
L_001d044c:;
    r0 = 0x432cf8u;
    r2 = (r2 >> 16u);
    r2 = (r2 << 16u);
    r12 = _cfg_rd16((r0 + 0xd8u));
    r0 = (r0) + (0x100u);
    r5 = _cfg_rd16((r0 + 0xf8u));
    r4 = _cfg_rd16((r0 + 0x68u));
    r12 = ((r12) & 0xFFFFu);
    r0 = ((r5) & 0xFFFFu);
    r1 = (r12) | ((r4 << 16u));
    r2 = (r2) | (r0);
    goto L_001d05bc;
L_001d047c:;
    r0 = 0x432cf8u;
    r2 = (r2 >> 16u);
    r2 = (r2 << 16u);
    r12 = _cfg_rd16((r0 + 0x6cu));
    r0 = (r0) + (0x100u);
    r5 = _cfg_rd16((r0 + 0xb0u));
    r4 = _cfg_rd16((r0 + 0x20u));
    r12 = ((r12) & 0xFFFFu);
    r0 = ((r5) & 0xFFFFu);
    r1 = (r12) | ((r4 << 16u));
    r2 = (r2) | (r0);
    goto L_001d05bc;
L_001d04ac:;
    r0 = 0x432cf8u;
    r5 = 0x432df8u;
    r2 = (r2 >> 16u);
    r0 = _cfg_rd16((r0 + 0xb4u));
    r12 = (r5) + (0x100u);
    r1 = _cfg_rd16((r5 + 0x8cu));
    r12 = _cfg_rd16((r12 + 0x1cu));
    r4 = ((r0) & 0xFFFFu);
    r2 = (r2 << 16u);
    r1 = (r4) | ((r1 << 16u));
    r0 = ((r12) & 0xFFFFu);
L_001d04d8:;
    r2 = (r2) | (r0);
    goto L_001d05bc;
L_001d04e0:;
    r0 = 0x432cf8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0xfcu));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d04fc:;
    r0 = 0x432cf8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d0518:;
    r0 = 0x432ef8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0x40u));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d0534:;
    r0 = 0x432ef8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0x64u));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d0550:;
    r0 = 0x432cf8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0x24u));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d056c:;
    r0 = 0x432ef8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0x88u));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d0588:;
    r0 = 0x432ef8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16((r0 + 0xacu));
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
    goto L_001d05bc;
L_001d05a4:;
    r0 = 0x432cf8u;
    r1 = (r2 >> 16u);
    r1 = (r1 << 16u);
    r0 = _cfg_rd16(r0);
    r0 = ((r0) & 0xFFFFu);
    r1 = (r1) | (r0);
L_001d05bc:;
    r4 = _cfg_rd32((r3 + 0x5e4u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d0638; }
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = _cfg_asr32(r1, 16u);
L_001d05d8:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d05f4; }
    r5 = (r3) + ((r0 << 2u));
    r5 = _cfg_rd32((r5 + 0x594u));
    r5 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (Z) { goto L_001d063c; }
L_001d05f4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d0610; }
    r5 = (r3) + ((r0 << 2u));
    r5 = _cfg_rd32((r5 + 0x594u));
    r5 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_001d063c; }
L_001d0610:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d062c; }
    r5 = (r3) + ((r0 << 2u));
    r5 = _cfg_rd32((r5 + 0x594u));
    r5 = _cfg_rd16s(r5);
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    if (Z) { goto L_001d063c; }
L_001d062c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d05d8; }
L_001d0638:;
    r0 = 0x0u;
L_001d063c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}
