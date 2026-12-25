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

extern "C" u32 __h18_call_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d188"); // 0x0023d188
extern "C" u32 __h18_call_0023e030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e030"); // 0x0023e030
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_0023b834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b834"); // 0x0023b834
extern "C" u32 __h18_call_0023b934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023b934"); // 0x0023b934
extern "C" u32 __h18_call_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624"); // 0x002af624
extern "C" u32 __h18_call_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488"); // 0x002b7488
extern "C" u32 __h18_call_002bbb04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbb04"); // 0x002bbb04
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_00118fd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00118fd0"); // 0x00118fd0
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_00297724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297724"); // 0x00297724
extern "C" u32 __h18_call_002977b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002977b0"); // 0x002977b0
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_00220c28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00220c28"); // 0x00220c28
extern "C" u32 __h18_call_0022e58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e58c"); // 0x0022e58c
extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454"); // 0x00236454
extern "C" u32 __h18_call_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0"); // 0x002364b0
extern "C" u32 __h18_call_002543d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002543d8"); // 0x002543d8
extern "C" u32 __h18_call_00254890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254890"); // 0x00254890
extern "C" u32 __h18_call_00259b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b28"); // 0x00259b28
extern "C" u32 __h18_call_00288918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00288918"); // 0x00288918
extern "C" u32 __h18_call_00288930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00288930"); // 0x00288930
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8"); // 0x002954b8
extern "C" u32 __h18_call_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920"); // 0x00297920
extern "C" u32 __h18_call_00299084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299084"); // 0x00299084
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_0029923c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029923c"); // 0x0029923c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0de8"); // 0x002a0de8
extern "C" u32 __h18_call_002a8898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8898"); // 0x002a8898
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8a8c"); // 0x002a8a8c
extern "C" u32 __h18_call_002aa268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa268"); // 0x002aa268
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcf34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bcf34"); // 0x002bcf34
extern "C" u32 __h18_call_002bda10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bda10"); // 0x002bda10
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002d8bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d8bc0"); // 0x002d8bc0
extern "C" u32 __h18_call_003f7570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003f7570"); // 0x003f7570


extern "C" u32 __h18_call_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138f5c"); // 0x00138f5c
extern "C" u32 __h18_call_0015d298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0015d298"); // 0x0015d298
extern "C" u32 __h18_call_0015d44c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d44c"); // 0x0015d44c
extern "C" u32 __h18_call_0015d4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d4ec"); // 0x0015d4ec
extern "C" u32 __h18_call_002b0208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0208"); // 0x002b0208
extern "C" u32 __h18_call_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b03b8"); // 0x002b03b8
extern "C" u32 __h18_call_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b80d4"); // 0x002b80d4
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628



extern "C" u32 AsdText_func_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bda1c
extern "C" u32 battle_func_00123484(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00123484
extern "C" u32 battle_func_00293074(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293074
extern "C" u32 battle_func_002bf148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf148
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_0030bc00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0030bc00
extern "C" u32 battle_func_003cf664(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003cf664
extern "C" u32 camp_func_002983dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002983dc
extern "C" u32 camp_func_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e3d0
extern "C" u32 camp_func_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e41c
extern "C" u32 camp_func_0029e468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e468
extern "C" u32 camp_func_0029f248(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f248
extern "C" u32 camp_func_0029f260(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f260
extern "C" u32 camp_func_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fac
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf6d0
extern "C" u32 camp_func_0038adcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0038adcc
extern "C" u32 effGeometry_func_002474a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002474a0
extern "C" u32 engine_func_00123090(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00123090
extern "C" u32 engine_func_001232f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001232f8
extern "C" u32 engine_func_00141a1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00141a1c
extern "C" u32 engine_func_00234920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00234920
extern "C" u32 engine_func_0023e688(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e688
extern "C" u32 engine_func_00284c14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00284c14
extern "C" u32 engine_func_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029eba8
extern "C" u32 engine_func_002b5bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5bcc
extern "C" u32 engine_func_002bad80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bad80
extern "C" u32 engine_func_002bbb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbb2c
extern "C" u32 engine_func_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c14f4
extern "C" u32 engine_func_002c25f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c25f4
extern "C" u32 engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c34a4
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b48
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c5468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5468
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_0037b750(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037b750
extern "C" u32 engine_func_003db7e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003db7e8
extern "C" u32 engine_func_003dc104(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003dc104
extern "C" u32 func_001232bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001232bc
extern "C" u32 func_0012342c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012342c
extern "C" u32 func_00123444(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00123444
extern "C" u32 func_0019db8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019db8c
extern "C" u32 func_001eb740(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001eb740
extern "C" u32 func_00235eec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00235eec
extern "C" u32 func_002b7a10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7a10
extern "C" u32 func_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be4dc
extern "C" u32 func_002bf558(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf558
extern "C" u32 func_002c68bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c68bc
extern "C" u32 func_00343584(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343584
extern "C" u32 func_00343590(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00343590
extern "C" u32 func_003525b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003525b0
extern "C" u32 func_00377624(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00377624
extern "C" u32 func_00378d50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00378d50
extern "C" u32 script_vm_func_00189b24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00189b24
extern "C" u32 script_vm_func_002105f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002105f4
extern "C" u32 script_vm_func_002509d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002509d8
extern "C" u32 script_vm_func_00264900(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00264900
extern "C" u32 script_vm_func_00277e4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00277e4c
extern "C" u32 script_vm_func_0027b8cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027b8cc
extern "C" u32 script_vm_func_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e00c
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_002819f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002819f4
extern "C" u32 script_vm_func_00284aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00284aa8
extern "C" u32 script_vm_func_002857e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002857e4
extern "C" u32 script_vm_func_002900b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002900b0
extern "C" u32 script_vm_func_00291000(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291000
extern "C" u32 script_vm_func_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296d8c
extern "C" u32 script_vm_func_00297c9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297c9c
extern "C" u32 script_vm_func_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7b50
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002bda10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bda10
extern "C" u32 script_vm_func_002bef14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef14
extern "C" u32 script_vm_func_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e2c
extern "C" u32 ui_func_00126084(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126084
extern "C" u32 ui_func_00126094(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126094
extern "C" u32 ui_func_00210c0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00210c0c
extern "C" u32 ui_func_0024ae60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ae60
extern "C" u32 ui_func_002aed6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aed6c
extern "C" u32 ui_func_002b740c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b740c
extern "C" u32 ui_func_002b74b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b74b4
extern "C" u32 ui_func_002bda00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bda00
extern "C" u32 ui_func_002bf710(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf710
extern "C" u32 ui_func_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1d3c
extern "C" u32 ui_func_002c540c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c540c
extern "C" u32 ui_func_003ccb70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003ccb70
extern "C" u32 unite_func_0022e290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022e290


// Batch 42 C: 100 fresh disjoint TODO functions, encoded byte-for-byte.

// DECOMP_FUNC(0x00286880, 168)
extern "C" __attribute__((naked)) void func_00286880() {
    asm volatile(
        ".arm\n"
        ".hword 0x009c, 0xe59f, 0x4010, 0xe92d\n"
        ".hword 0x0000, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x0021, 0x0a00, 0x12f4, 0xe5d0\n"
        ".hword 0x0000, 0xe351, 0x0308, 0x1590\n"
        ".hword 0x0000, 0x1350, 0x001c, 0x0a00\n"
        ".hword 0x0070, 0xe6ff, 0x5518, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0x0018, 0x0a00\n"
        ".hword 0x00a3, 0xe5d0, 0x0007, 0xe350\n"
        ".hword 0xf100, 0x379f, 0x0012, 0xea00\n"
        ".hword 0x6914, 0x0028, 0x68e4, 0x0028\n"
        ".hword 0x68ec, 0x0028, 0x68f4, 0x0028\n"
        ".hword 0x68fc, 0x0028, 0x6904, 0x0028\n"
        ".hword 0x690c, 0x0028, 0x0003, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0004, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0005, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0010, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0011, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0012, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0002, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x0014, 0xe3a0\n"
        ".hword 0x8010, 0xe8bd, 0x4210, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0029e8e8, 168)
extern "C" u32 __h18_lift_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8");
extern "C" u32 __h18_lift_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x43e188u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = 0x1u;
    r4 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr8((r4 + 0x7du), r0);
    _cfg_wr8((r4 + 0x7cu), r0);
    if (Z) { goto L_0029e970; }
    r0 = __h18_call_002d8bc0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x78u), r0);
L_0029e918:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x80u), r0);
    _cfg_wr8((r4 + 0x7fu), r5);
    _cfg_wr8((r4 + 0xa1u), r0);
    r1 = 0xbu;
    r0 = (r4) + (0x400u);
    r3 = (r4) + (0xa4u);
    r0 = (r0) + (0x354u);
    _cfg_wr32(sp, r1);
    s[0] = 0x3f800000u;
    r2 = (~(0x0u));
    r1 = 0xeu;
    r4 = r0;
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = r4;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0029e970:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x78u), r0);
    goto L_0029e918;
    return r0;
}

// DECOMP_FUNC(0x002a755c, 168)
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xe8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a757c; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xe8u), r5);
L_002a757c:;
    r0 = _cfg_rd32((r4 + 0xecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7590; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xecu), r5);
L_002a7590:;
    r0 = _cfg_rd32((r4 + 0xd4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a75a4; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd4u), r5);
L_002a75a4:;
    r0 = 0x44de78u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r4 + 0xf4u)); }
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    if (!Z) { r1 = (r4) + (0xf0u); }
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (!Z) { _cfg_wr32((r1 + 0xf4u), r2); }
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r4 + 0xf0u)); }
    if (Z) { _cfg_wr32((r0 + 0x8u), r1); }
    if (!Z) { r1 = (r4) + (0xf0u); }
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (!Z) { _cfg_wr32((r2 + 0xf0u), r1); }
    _cfg_wr32((r4 + 0xf0u), r5);
    _cfg_wr32((r4 + 0xf4u), r5);
    r1 = _cfg_rd32(r0);
    r1 = (r1) - (0x1u);
    _cfg_wr32(r0, r1);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bd1b0, 168)
extern "C" u32 __h18_lift_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0");
extern "C" u32 __h18_lift_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r1 = 0x4e0d88u; }
    r4 = 0x4095acu;
    r3 = r2;
    r5 = (~(0x7u));
    r6 = 0x1u;
L_002bd1d0:;
    r12 = _cfg_rd8((r0 + r3));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bd1fc; }
    _cfg_logic_f((r12) & (0x80u), N, Z);
    if (Z) { goto L_002bd218; }
    _cfg_wr8((r1 + r2), r12);
    r12 = _cfg_rd8((r0 + r3));
    r7 = (r1) + (r2);
    r3 = (r3) + (0x1u);
    goto L_002bd234;
L_002bd1fc:;
    r0 = 0x0u;
    r3 = (r1) + (r2);
    _cfg_wr8((r1 + r2), r0);
    _cfg_wr8((r3 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x4e0d88u;
    return r0;
L_002bd218:;
    (void)_cfg_sub_f(r12, 0xau, N, Z, C, V);
    if (Z) { goto L_002bd240; }
    r12 = (r4) + ((r12 << 1u));
    r7 = (r1) + (r2);
    r8 = _cfg_rd8(r12);
    _cfg_wr8((r1 + r2), r8);
    r12 = _cfg_rd8((r12 + 0x1u));
L_002bd234:;
    _cfg_wr8((r7 + 0x1u), r12);
L_002bd238:;
    r2 = (r2) + (0x2u);
    goto L_002bd1d0;
L_002bd240:;
    r12 = (r1) + (r2);
    _cfg_wr8((r1 + r2), r5);
    _cfg_wr8((r12 + 0x1u), r6);
    goto L_002bd238;
    return r0;
}

// DECOMP_FUNC(0x00223c00, 172)
extern "C" u32 script_vm_func_00223c00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r6 = 0x43dd50u;
    r4 = _cfg_rd32(r6);
    _cfg_wr8((r4 + 0x5c4u), r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_00223c78; }
    r0 = script_vm_func_002509d8(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    r0 = camp_func_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x660u);
    r0 = camp_func_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x8au));
    r0 = script_vm_func_002900b0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x34u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00223c78:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0xa0u;
    return script_vm_func_00291000(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00241dc8, 172)
extern "C" u32 __h18_lift_00241dc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241dc8");
extern "C" u32 __h18_lift_00241dc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4c5830u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = (r1) + ((r0 << 4u));
    r4 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00241e58; }
L_00241de0:;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00241e5c; }
    r0 = (r0) - (0x1u);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    _cfg_wr8((r4 + 0x2u), r0);
    if (!Z) { goto L_00241e4c; }
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = (r4) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x20u), r5); }
    if (Z) { _cfg_wr32(r6, r5); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r5 + 0x1cu), r0); }
    if (Z) { _cfg_wr32((r6 + 0x4u), r0); }
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = (r0) - (0x1u);
    r0 = r4;
    _cfg_wr32((r6 + 0x8u), r1);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5;
    /* nop/hint */
    goto L_00241e50;
L_00241e4c:;
    r4 = _cfg_rd32((r4 + 0x20u));
L_00241e50:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00241de0; }
L_00241e58:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00241e5c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    goto L_00241e4c;
    return r0;
}

// DECOMP_FUNC(0x002a232c, 172)
extern "C" u32 __h18_lift_002a232c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a232c");
extern "C" u32 __h18_lift_002a232c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e7c0u;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a2374; }
    r2 = 0x952b80u;
    r0 = 0x4e6f64u;
    r3 = 0x0u;
    r0 = __h18_call_0015d44c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x1u), r0); }
    if (Z) { goto L_002a2374; }
L_002a2364:;
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015d298(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002a2374:;
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a2394; }
    r0 = 0x44e7c8u;
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r0 = 0x44e7c8u;
    /* nop */
    r0 = __h18_call_00138f5c(r0, r1, r2, r3);
L_002a2394:;
    r0 = _cfg_rd8((r4 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a23b0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    r0 = 0x4a95c0u;
    return __h18_call_002bb490(r0, r1, r2, r3);
L_002a23b0:;
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015d4ec(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002a2364;
    return r0;
}

// DECOMP_FUNC(0x00123964, 176)
extern "C" u32 engine_func_00123964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    _cfg_wr32(r0, r5);
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    r4 = r0;
    _cfg_wr8((r0 + 0x10u), r5);
    r0 = 0x471b54u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001239c4; }
    r0 = (r1) + (0xf00u);
    r0 = (r0) + (0xffu);
    r1 = r4;
    r2 = (((r0 >> 12u)) >= 32u ? 0u : ((r2) >> (((r0 >> 12u)) & 31u)));
    r0 = 0x4e6ef0u;
    r2 = (((r2 << 12u)) >= 32u ? 0u : ((r2) << (((r2 << 12u)) & 31u)));
    r3 = 0x0u;
    r0 = engine_func_002bbb2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd8601837u; }
    if (Z) { r0 = engine_func_002c5468(r0, r1, r2, r3); }
    _cfg_wr8((r4 + 0x10u), r5);
L_001239c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139d80, 176)
extern "C" __attribute__((naked)) void func_00139d80() {
    asm volatile(
        ".arm\n"
        ".hword 0x40f0, 0xe92d, 0xd00c, 0xe24d\n"
        ".hword 0x7000, 0xe3a0, 0x608c, 0xe59f\n"
        ".hword 0x7000, 0xe5c6, 0x0002, 0xe5d6\n"
        ".hword 0x0000, 0xe350, 0x0016, 0x0a00\n"
        ".hword 0x1018, 0xe286, 0x0008, 0xe596\n"
        ".hword 0x0006, 0xe891, 0x30b4, 0xe1d6\n"
        ".hword 0xc0b6, 0xe1d6, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x4001, 0xe5d6\n"
        ".hword 0x0000, 0xe354, 0x000e, 0x0a00\n"
        ".hword 0x0054, 0xe59f, 0x100f, 0xe1a0\n"
        ".hword 0x2fa0, 0xe1b0, 0x1dc6, 0x1b06\n"
        ".hword 0x5048, 0xe59f, 0x4000, 0xe3a0\n"
        ".hword 0x0104, 0xe795, 0x0000, 0xe350\n"
        ".hword 0xff30, 0x112f, 0x4001, 0xe284\n"
        ".hword 0x0008, 0xe354, 0xfff9, 0xbaff\n"
        ".hword 0x7002, 0xe5c6, 0xd00c, 0xe28d\n"
        ".hword 0x80f0, 0xe8bd, 0x4020, 0xe59f\n"
        ".hword 0xc000, 0xe58d, 0x4004, 0xe58d\n"
        ".hword 0xef6d, 0xeb05, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xffea, 0xeaff\n"
        ".hword 0xe458, 0x0044, 0xa7fc, 0xc8a0\n"
        ".hword 0x6484, 0x004c, 0xe459, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0014f464, 176)
extern "C" u32 __h18_lift_0014f464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f464");
extern "C" u32 __h18_lift_0014f464(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r5 = 0x471b58u;
    r4 = r0;
L_0014f474:;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014f498; }
    r1 = (r2) - (0x1u);
    _cfg_wr32(r4, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f474; }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0014f498:;
    /* nop/hint */
    r2 = (r4) + (0x4u);
L_0014f4a0:;
    r0 = _cfg_rd16(r2);
    r0 = (r0) + (0x1u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16(r2, r3); r0 = 0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f4a0; }
    r2 = 0x0u;
    _cfg_wr16(sp, r3);
    r0 = _cfg_rd16(sp);
    r3 = r2;
    r1 = r4;
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32(r5);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0x1u;
    r2 = r3;
    r0 = __h18_call_002a8898(r0, r1, r2, r3);
    r2 = (r4) + (0x4u);
L_0014f4e8:;
    r0 = _cfg_rd16(r2);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16(r2, r0); r1 = 0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f4e8; }
    _cfg_wr16(sp, r0);
    r0 = ((r0) & 0xFFFFu);
    _cfg_wr16(sp, r0);
    goto L_0014f474;
    return r0;
}

// DECOMP_FUNC(0x00192320, 176)
extern "C" u32 engine_func_00192320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e58u;
    r1 = 0x0u;
    s[1] = 0x40800000u;
    s[2] = 0xc1100000u;
    r2 = _cfg_rd32(r0);
    s[0] = 0x0u;
    s[3] = 0x42b40000u;
    r3 = r1;
    _cfg_wr32((r2 + 0x8u), r1);
    _cfg_wr32(r2, r1);
    _cfg_wr32((r2 + 0x4u), r1);
    _cfg_wr8((r2 + 0xe0cu), r1);
    _cfg_wr8((r2 + 0xe3cu), r1);
    r12 = (~(0x0u));
    _cfg_wr32((r2 + 0xe10u), r1);
L_0019235c:;
    r0 = ((r3 << 3u)) - (r3);
    r3 = (r3) + (0x1u);
    r0 = (r2) + ((r0 << 3u));
    (void)_cfg_sub_f(r3, 0x40u, N, Z, C, V);
    _cfg_wr8((r0 + 0xdu), r1);
    _cfg_wr8((r0 + 0xeu), r1);
    _cfg_wr16((r0 + 0x14u), r12);
    _cfg_wr16((r0 + 0x16u), r1);
    _cfg_wr32((r0 + 0x18u), s[1]);
    _cfg_wr32((r0 + 0x1cu), s[2]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[3]);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr16((r0 + 0x12u), r12);
    _cfg_wr32((r0 + 0x3cu), r1);
    _cfg_wr16((r0 + 0x34u), r1);
    _cfg_wr16((r0 + 0x36u), r1);
    _cfg_wr32((r0 + 0x40u), r1);
    _cfg_wr8((r0 + 0xcu), r1);
    if (N != V) { goto L_0019235c; }
    return func_0019db8c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00192884, 176)
extern "C" u32 __h18_lift_00192884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00192884");
extern "C" u32 __h18_lift_00192884(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r4) + (0x1fu);
    r6 = 0x0u;
    r5 = (r4) + (0x20u);
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001928bc; case 1u: goto L_00192908; case 2u: goto L_001928bc; case 3u: goto L_00192908; default: break; } }
    goto L_001928f4;
L_001928bc:;
    r0 = r4;
    r0 = __h18_call_002977b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00192920; }
    goto L_00192928;
L_001928d4:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr8((r1 + r5), r6);
    r1 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r4) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x3cu), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_001928f4:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00192908:;
    r0 = r4;
    r0 = __h18_call_00297724(r0, r1, r2, r3);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00192928; }
L_00192920:;
    r0 = 0x1u;
    goto L_001928d4;
L_00192928:;
    r0 = 0x0u;
    goto L_001928d4;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001c0a88, 176)
extern "C" u32 ui_func_001c0a88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = 0x0u;
    r5 = r4;
    r6 = r4;
    r10 = r1;
    r11 = r2;
    r0 = 0x4d4680u;
    r8 = _cfg_rd32((sp + 0x38u));
    r9 = r3;
    r7 = r4;
    r1 = _cfg_rd8((r0 + 0x7du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c0acc; }
    r4 = (r0) + (0x2cu);
    r5 = (r0) + (0x3cu);
    r6 = (r0) + (0x4cu);
    r7 = (r0) + (0x5cu);
L_001c0acc:;
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c1d3c(r0, r1, r2, r3);
    r0 = (0x100u) - (r8);
    s[0] = r0;
    s[1] = 0x3b800000u;
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = r9;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r11;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r10;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_rd32(sp);
    sp = (sp) + (0x10u);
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
    return func_002b7a10(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0022cb88, 176)
extern "C" __attribute__((naked)) void camp_func_0022cb88() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0c05, 0xe280, 0x5001, 0xe1a0\n"
        ".hword 0x0ab8, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0x0023, 0x0a00, 0xd100, 0xeb01\n"
        ".hword 0x100c, 0xe5f0, 0x207f, 0xe201\n"
        ".hword 0x0006, 0xe352, 0xf102, 0x379f\n"
        ".hword 0x000f, 0xea00, 0xcbfc, 0x0022\n"
        ".hword 0xcbdc, 0x0022, 0xcbd4, 0x0022\n"
        ".hword 0xcbf4, 0x0022, 0xcbe4, 0x0022\n"
        ".hword 0xcbec, 0x0022, 0x1002, 0xe3a0\n"
        ".hword 0x000b, 0xea00, 0x1006, 0xe3a0\n"
        ".hword 0x0009, 0xea00, 0x100e, 0xe3a0\n"
        ".hword 0x0007, 0xea00, 0x1014, 0xe3a0\n"
        ".hword 0x0005, 0xea00, 0x1016, 0xe3a0\n"
        ".hword 0x0003, 0xea00, 0x207f, 0xe3c1\n"
        ".hword 0x2001, 0xe382, 0x1006, 0xe3a0\n"
        ".hword 0x2000, 0xe5c0, 0x0000, 0xe355\n"
        ".hword 0x0003, 0x0a00, 0x0000, 0xe5d0\n"
        ".hword 0x0080, 0xe310, 0x0001, 0x1281\n"
        ".hword 0x1070, 0x16af, 0x0b01, 0xe284\n"
        ".hword 0x4070, 0xe8bd, 0x0f6a, 0xe280\n"
        ".hword 0x0596, 0xea00, 0x8070, 0xe8bd\n"
    );
}

// DECOMP_FUNC(0x00259a78, 176)
extern "C" u32 __h18_lift_00259a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a78");
extern "C" u32 __h18_lift_00259a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    sp = (sp) - (0xcu);
    r4 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r8 = r3;
    r1 = 0x6fu;
    r0 = (r0) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = r2;
    r2 = 0xeu;
    r3 = (r0) + (r7);
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x9eu;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r5 + 0x90u));
    r1 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s(r1);
    r0 = (r1) - (r0);
    r1 = (~(0xffu));
    r0 = (r0) + ((r0 >> 31u));
    r9 = _cfg_asr32(r9, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r0 = _cfg_rd32((r5 + 0x8cu));
    r0 = __h18_call_002bda10(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd16s((r6 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x8cu));
    s[0] = _cfg_rd32(r4);
    r1 = (r1) + (r2);
    r6 = (r9) + (r7);
    r3 = (r3) + (r12);
    r2 = (r1) + (r8);
    sp = (sp) + (0xcu);
    r1 = (r3) + (r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    r3 = 0x70u;
    r0 = r0;
    return __h18_call_00259b28(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a7aa0, 176)
extern "C" __attribute__((naked)) void script_vm_func_002a7aa0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0008, 0xe590, 0x100c, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x0003, 0xba00\n"
        ".hword 0x1000, 0xe595, 0x1602, 0xe381\n"
        ".hword 0x1000, 0xe585, 0xac10, 0xebfa\n"
        ".hword 0x0005, 0xe1a0, 0xb7d9, 0xebfa\n"
        ".hword 0x0018, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x000f, 0x0a00, 0x0008, 0xe595\n"
        ".hword 0x0028, 0xe590, 0x6000, 0xe250\n"
        ".hword 0x4000, 0xe3a0, 0x0006, 0xda00\n"
        ".hword 0x0018, 0xe595, 0x1184, 0xe064\n"
        ".hword 0x0101, 0xe790, 0x7217, 0xeb00\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe156\n"
        ".hword 0xfff8, 0xcaff, 0x0018, 0xe595\n"
        ".hword 0x7212, 0xeb00, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe585, 0x0008, 0xe595\n"
        ".hword 0x1004, 0xe595, 0xab1d, 0xebfa\n"
        ".hword 0x001c, 0xe59f, 0x1005, 0xe1a0\n"
        ".hword 0xad7f, 0xebfa, 0x1000, 0xe1b0\n"
        ".hword 0x000c, 0x159f, 0x2b52, 0x1b00\n"
        ".hword 0x0005, 0xe1a0, 0x4070, 0xe8bd\n"
        ".hword 0x7204, 0xea00, 0xad60, 0x004d\n"
    );
}

// DECOMP_FUNC(0x002b787c, 176)
extern "C" uint32_t engine_func_002ae6b0(uint32_t code);
extern "C" uint32_t func_002ae664(uint32_t code);
extern "C" __attribute__((minsize)) uint32_t engine_func_002b787c(
    uint32_t raw_handle) {
    const auto* handle = reinterpret_cast<const uint8_t*>(
        static_cast<uintptr_t>(raw_handle));
    if (*reinterpret_cast<const uint32_t*>(handle + 0x14) == 0) return 0;

    const uint32_t start = *reinterpret_cast<const uint32_t*>(handle + 0x0c);
    const int32_t signed_limit = static_cast<int32_t>(start + 0x3e7);
    uint32_t index = start;
    uint32_t count = 0;
    for (;;) {
        const uint32_t table_base = *reinterpret_cast<const uint32_t*>(handle);
        const uint32_t record_address = table_base + (index << 5);
        const uint32_t code = *reinterpret_cast<const uint16_t*>(
            static_cast<uintptr_t>(record_address));
        if (code == 0xffff) return count;

        if (engine_func_002ae6b0(code) != 0) {
            // The retained predicate has already constrained this to F801..F88F,
            // so its low byte uniquely selects the three special values.
            const uint8_t control_code = static_cast<uint8_t>(code);
            if (control_code == 1) {
                count += 1;
            } else if (control_code == 2) {
                return count;
            } else if (control_code == 0x1a) {
                index += 1;
                const uint32_t payload_table =
                    *reinterpret_cast<const uint32_t*>(handle);
                const uint32_t payload_address = payload_table + (index << 5);
                count = *reinterpret_cast<const uint16_t*>(
                    static_cast<uintptr_t>(payload_address));
            } else {
                index += func_002ae664(code);
            }
        }

        index += 1;
        if (static_cast<int32_t>(index) >= signed_limit) return count;
    }
}

// DECOMP_FUNC(0x00227414, 180)
extern "C" u32 ui_func_00227414(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_00227474; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00227478; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[1] = 0x3fc90fdbu;
    s[2] = 0x4222f983u;
    if (Z) { goto L_00227490; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00227474; }
    s[0] = r2;
    s[3] = r1;
    s[4] = 0x4096cbe4u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = ui_func_002b740c(r0, r1, r2, r3);
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_00227474:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00227478:;
    s[0] = r2;
    s[1] = r1;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00227490:;
    s[0] = r2;
    s[3] = r1;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    return ui_func_002b740c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00239c78, 180)
extern "C" __attribute__((naked)) void engine_func_00239c78() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xd010, 0xe24d\n"
        ".hword 0x4000, 0xe1a0, 0x0000, 0xe590\n"
        ".hword 0x3002, 0xe1a0, 0x201c, 0xe59d\n"
        ".hword 0xc018, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x1003, 0xe080\n"
        ".hword 0x000c, 0xe1a0, 0x30d2, 0xeb02\n"
        ".hword 0x0016, 0xea00, 0x1008, 0xe594\n"
        ".hword 0x0000, 0xe351, 0x0013, 0x0a00\n"
        ".hword 0x0004, 0xe591, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x03a0, 0x0012, 0xaa00\n"
        ".hword 0x0008, 0xe370, 0x0001, 0xa3a0\n"
        ".hword 0x0000, 0xb3a0, 0x0100, 0xe081\n"
        ".hword 0x000c, 0xe590, 0x2004, 0xe58d\n"
        ".hword 0xc000, 0xe58d, 0x100c, 0xe594\n"
        ".hword 0x2003, 0xe081, 0x1000, 0xe590\n"
        ".hword 0x3000, 0xe3a0, 0xc000, 0xe591\n"
        ".hword 0x1008, 0xe28d, 0xff3c, 0xe12f\n"
        ".hword 0x1fa0, 0xe1b0, 0x0000, 0x1a00\n"
        ".hword 0x0000, 0xe3a0, 0xd010, 0xe28d\n"
        ".hword 0x8010, 0xe8bd, 0xf000, 0xe320\n"
        ".hword 0xffed, 0xdaff, 0x0008, 0xe350\n"
        ".hword 0x0003, 0xd3a0, 0x0004, 0xc3a0\n"
        ".hword 0xffe9, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0023a068, 180)
extern "C" u32 func_0023a068(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0x20u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023a0b4; }
    if (!Z && (N == V)) { goto L_0023a094; }
    (void)_cfg_add_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_0023a0f8; }
    (void)_cfg_add_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023a0dc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023a0ac; }
    goto L_0023a0bc;
L_0023a094:;
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    if (Z) { goto L_0023a0c4; }
    (void)_cfg_sub_f(r2, 0xbu, N, Z, C, V);
    if (Z) { goto L_0023a0cc; }
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    if (Z) { goto L_0023a0d4; }
L_0023a0ac:;
    r1 = 0xc9613918u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0b4:;
    r1 = 0x0u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0bc:;
    r1 = 0xc9213801u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0c4:;
    r1 = 0xc9213802u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0cc:;
    r1 = 0xc9213803u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0d4:;
    r1 = 0xc9213804u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0dc:;
    r1 = _cfg_rd32((r1 + 0x24u));
    r2 = (r1) & (0x80000000u); _cfg_logic_f(r2, N, Z);
    if (N) { goto L_0023a0f0; }
    r1 = 0xf9613919u;
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0f0:;
    /* nop */
    return engine_func_002bad80(r0, r1, r2, r3);
L_0023a0f8:;
    r1 = (r1) + (0x24u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    return func_003525b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023b880, 180)
extern "C" u32 __h18_lift_0023b880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b880");
extern "C" u32 __h18_lift_0023b880(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r3;
    r0 = _cfg_rd32((r0 + 0x4u));
    r8 = 0x0u;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_0023b8d8; }
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr8((sp + 0x8u), r8);
    r0 = _cfg_rd32((r4 + 0x48u));
    r0 = (r0) + ((r2 << 1u));
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = sp;
    r1 = (r4) + (0x4cu);
    r0 = r4;
    _cfg_wr8((sp + 0x8u), r8);
    r0 = __h18_call_0023b934(r0, r1, r2, r3);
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
L_0023b8d8:;
    r5 = (r4) + (0x400u);
    r9 = (r6 << 1u);
    r7 = r2;
    r5 = (r5) + (0x3dcu);
    r0 = r9;
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((r4 + 0x48u));
    r2 = r9;
    r1 = (r0) + ((r7 << 1u));
    r0 = r10;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r10;
    /* nop/hint */
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = r5;
    _cfg_wr8((r5 + 0x8u), r8);
    sp = (sp) + (0x10u);
    r1 = (r4) + (0x4cu);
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
    r0 = r0;
    return __h18_call_0023b934(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c2430, 180)
extern "C" __attribute__((naked)) void engine_func_002c2430() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x7000, 0xe1a0\n"
        ".hword 0x408c, 0xe590, 0x0000, 0xe354\n"
        ".hword 0x9098, 0x159f, 0x8000, 0x13a0\n"
        ".hword 0x0021, 0x0a00, 0x0098, 0xe594\n"
        ".hword 0x60ac, 0xe594, 0x0001, 0xe310\n"
        ".hword 0x0018, 0x1a00, 0x5090, 0xe594\n"
        ".hword 0x0008, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x0a00, 0x10b4, 0xe1d5\n"
        ".hword 0x1201, 0xe081, 0x1101, 0xe089\n"
        ".hword 0x1010, 0xe591, 0xff31, 0xe12f\n"
        ".hword 0x0018, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x0003, 0x0a00, 0x07b3, 0xeb00\n"
        ".hword 0x8010, 0xe585, 0x8014, 0xe585\n"
        ".hword 0x8018, 0xe585, 0x0028, 0xe595\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x07ac, 0xeb00, 0x8020, 0xe585\n"
        ".hword 0x8024, 0xe585, 0x8028, 0xe585\n"
        ".hword 0x0005, 0xe1a0, 0x07a7, 0xeb00\n"
        ".hword 0x0004, 0xe1a0, 0x07a5, 0xeb00\n"
        ".hword 0x4006, 0xe1b0, 0xf000, 0xe320\n"
        ".hword 0xffdd, 0x1aff, 0x0007, 0xe1a0\n"
        ".hword 0x47f0, 0xe8bd, 0x079f, 0xea00\n"
        ".hword 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x0033a594, 180)
extern "C" u32 engine_func_0033a594(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r6 = 0x43427cu;
    r0 = _cfg_rd32(r6);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r5 = r0;
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r2 = 0x1u;
    r0 = battle_func_003cf664(r0, r1, r2, r3);
    r0 = 0x0u;
    r2 = 0x6du;
    r1 = (~(0x0u));
L_0033a5c8:;
    r3 = ((r0 << 3u)) - (r0);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r3 = (r4) + ((r3 << 2u));
    r3 = (r3) + (0x2000u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r3 + 0x318u), r1);
    _cfg_wr32((r3 + 0x31cu), r1);
    _cfg_wr32((r3 + 0x330u), r1);
    if (!Z) { goto L_0033a5c8; }
    r4 = 0x435d18u;
    r0 = _cfg_rd32(r4);
    r0 = engine_func_003db7e8(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r2 = 0x5u;
    r1 = r5;
    r0 = engine_func_0023e688(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r2 = 0x1u;
    r1 = r5;
    r0 = ui_func_003ccb70(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop */
    r0 = script_vm_func_0027e00c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x594u));
    r0 = _cfg_rd32(r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return engine_func_003dc104(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010b7f4, 184)
extern "C" u32 __h18_lift_0010b7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b7f4");
extern "C" u32 __h18_lift_0010b7f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; } }
    r12 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r3 = 0x4e3154u;
    r1 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010b884; }
L_0010b814:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0010b840; }
    r4 = _cfg_rd32((r1 + 0x70u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (!Z) { goto L_0010b814; }
    _cfg_wr32((r0 + 0x74u), r1);
    _cfg_wr32((r1 + 0x70u), r0);
    r1 = _cfg_rd32((r3 + 0x4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x4u), r1);
L_0010b840:;
    s[0] = 0x3f800000u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = r2;
    s[1] = s[0];
    if (Z) { s[0] = 0x0u; }
    if (Z) { goto L_0010b87c; }
    s[2] = r12;
    s[4] = 0x42800000u;
    s[3] = 0x3c810204u;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    r2 = s[0];
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x40000000u; }
L_0010b87c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00118fd0(r0, r1, r2, r3);
L_0010b884:;
    r4 = _cfg_rd32((r3 + 0x4u));
    r1 = (r4) + (0x1u);
    { u32 _a = r3; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0010b840;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0028d850, 184)
extern "C" u32 __h18_lift_0028d850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028d850");
extern "C" u32 __h18_lift_0028d850(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dd20u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r0 = 0x4u;
    r4 = 0x0u;
    r5 = _cfg_rd32((r1 + 0x4u));
    r6 = (r5) + (0x700u);
    _cfg_wr32((r5 + 0x744u), r0);
    r0 = _cfg_rd16s((r6 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_0028d89c; }
L_0028d87c:;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x700u);
    _cfg_wr16((r0 + 0x6cu), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x86u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028d87c; }
L_0028d89c:;
    r0 = _cfg_rd8((r5 + 0x74eu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0028d8f0; }
    r0 = _cfg_rd8((r6 + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d8f4; }
    r0 = _cfg_rd8((r6 + 0xf5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d8d8; }
    r0 = 0x1u;
    r0 = __h18_call_00220c28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028d8e8;
L_0028d8d8:;
    r0 = (r5) + (0x700u);
    r1 = 0x323232ffu;
    r0 = (r0) + (0xf6u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_0028d8e8:;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x7f4u), r0);
L_0028d8f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0028d8f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x0u;
    return __h18_call_002954b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002abab0, 184)
extern "C" __attribute__((naked)) void ui_func_002abab0() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x6002, 0xe1a0\n"
        ".hword 0x7407, 0xe382, 0x78ff, 0xe387\n"
        ".hword 0x5020, 0xe59d, 0x807c, 0xe59f\n"
        ".hword 0x0000, 0xe593, 0x0080, 0xe355\n"
        ".hword 0x0010, 0x8a00, 0x2070, 0xe59f\n"
        ".hword 0x0000, 0xe581, 0x4004, 0xe281\n"
        ".hword 0x2a05, 0xe082, 0x2006, 0xe182\n"
        ".hword 0x080f, 0xe382, 0x0004, 0xe484\n"
        ".hword 0x0105, 0xe1a0, 0x2004, 0xe240\n"
        ".hword 0x1004, 0xe283, 0x0004, 0xe1a0\n"
        ".hword 0x4514, 0xeb00, 0x0105, 0xe084\n"
        ".hword 0x0004, 0xe240, 0x0001, 0xe315\n"
        ".hword 0x8004, 0x0480, 0x87f0, 0xe8bd\n"
        ".hword 0x4008, 0xe281, 0x0081, 0xe881\n"
        ".hword 0x9004, 0xe283, 0x2f7f, 0xe3a0\n"
        ".hword 0x1009, 0xe1a0, 0x0004, 0xe1a0\n"
        ".hword 0x4508, 0xeb00, 0x81fc, 0xe5a4\n"
        ".hword 0x3f7f, 0xe289, 0x5080, 0xe245\n"
        ".hword 0x1004, 0xe284, 0xffdf, 0xeaff\n"
        ".hword 0xfead, 0xead0, 0x0000, 0xfff0\n"
        ".hword 0x1004, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x0001, 0xda00, 0x0000, 0xe590\n"
        ".hword 0x86df, 0xeafa, 0xff1e, 0xe12f\n"
    );
}

// DECOMP_FUNC(0x002c50d0, 184)
extern "C" __attribute__((naked)) void engine_func_002c50d0() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x1fc2, 0xe280, 0x0098, 0xe59f\n"
        ".hword 0xde3c, 0xebff, 0x6094, 0xe59f\n"
        ".hword 0x7094, 0xe59f, 0x0008, 0xe596\n"
        ".hword 0x0000, 0xe350, 0x0011, 0x0a00\n"
        ".hword 0x0100, 0xe087, 0x4004, 0xe510\n"
        ".hword 0xe306, 0xebff, 0x0304, 0xe594\n"
        ".hword 0x0080, 0xe080, 0x0180, 0xe084\n"
        ".hword 0x3010, 0xe280, 0x200c, 0xe280\n"
        ".hword 0x1008, 0xe280, 0x0004, 0xe280\n"
        ".hword 0xc935, 0xebf9, 0x0002, 0xe3a0\n"
        ".hword 0x030c, 0xe584, 0x0004, 0xe1a0\n"
        ".hword 0x83a7, 0xebf9, 0x0304, 0xe594\n"
        ".hword 0x0001, 0xe280, 0x0304, 0xe584\n"
        ".hword 0x0000, 0xe3a0, 0x0304, 0xe585\n"
        ".hword 0x0000, 0xe595, 0xe7fd, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0xc904, 0xebf9, 0x0001, 0xe3a0\n"
        ".hword 0x030c, 0xe585, 0x0008, 0xe596\n"
        ".hword 0x1001, 0xe280, 0x5100, 0xe787\n"
        ".hword 0x1008, 0xe586, 0x41f0, 0xe8bd\n"
        ".hword 0xe84d, 0xeaff, 0x0207, 0x0000\n"
        ".hword 0x5058, 0x0046, 0x39a0, 0x004e\n"
    );
}

// DECOMP_FUNC(0x00343b84, 184)
extern "C" u32 __h18_lift_00343b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343b84");
extern "C" u32 __h18_lift_00343b84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x420410u;
    r7 = r5;
    _cfg_wr32(r6, r0);
L_00343b9c:;
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00343bcc; }
    r1 = _cfg_rd32((r0 + 0x40u));
    r2 = 0x47e508u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r1 = (r1) - (0x1u); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r0 + 0x40u), r1); }
    if (Z) { goto L_00343be0; }
L_00343bcc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00343b9c; }
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00343be0:;
    r4 = (r2) + ((r0 << 2u));
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00343c24; }
    r12 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00343c24; }
    r0 = r1;
    r0 = __h18_call_0023e030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00343c1c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00343c1c:;
    _cfg_wr32((r4 + 0x4u), r7);
    goto L_00343bcc;
L_00343c24:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00343be0; }
    goto L_00343bcc;
    return r0;
}

// DECOMP_FUNC(0x0035a350, 184)
extern "C" u32 __h18_lift_0035a350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a350");
extern "C" u32 __h18_lift_0035a350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r0);
    r12 = 0x1u;
    r2 = (r2) - (r3);
    r2 = _cfg_asr32(r2, 1u);
    _cfg_wr32(r1, r2);
    r2 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    _cfg_wr32(r0, r2);
L_0035a37c:;
    r3 = (r2) + ((r1 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0035a3b0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { goto L_0035a37c; }
    r1 = (r2) + ((r1 << 1u));
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0xcu), r12);
    _cfg_wr32((r0 + 0x8u), r1);
L_0035a3a8:;
    r0 = 0x0u;
L_0035a3ac:;
    return r0;
L_0035a3b0:;
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C) { r0 = 0xe0e046c8u; }
    if (C) { goto L_0035a3ac; }
    r1 = (r2) + ((r1 << 1u));
    r3 = (r0) + (0x4u);
    r2 = (r1) + (0x2u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r1, 0x2fu, N, Z, C, V);
    if (!Z) { goto L_0035a3f0; }
L_0035a3d8:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x2u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0035a3d8; }
L_0035a3f0:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 + 0xcu), r12); }
    goto L_0035a3a8;
    return r0;
}

// DECOMP_FUNC(0x0036af14, 184)
extern "C" u32 __h18_lift_0036af14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036af14");
extern "C" u32 __h18_lift_0036af14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x59u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036af44; }
    { u32 _a = (r4 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0036af44; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = (r4) + (0x60u);
    r0 = __h18_call_003f7570(r0, r1, r2, r3);
L_0036af44:;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r5);
    _cfg_wr32((r4 + 0x40u), s[1]);
    _cfg_wr32((r4 + 0x44u), s[0]);
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    r0 = _cfg_rd8((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x15555cu; }
    if (Z) { goto L_0036af84; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x151404u; }
    if (!Z) { goto L_0036af88; }
L_0036af84:;
    _cfg_wr32((r4 + 0x4cu), r1);
L_0036af88:;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r1);
    r0 = _cfg_rd32(r4);
    r5 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00121e08, 188)
extern "C" u32 __h18_lift_00121e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocThread_func_00121e08");
extern "C" u32 __h18_lift_00121e08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0xcu);
    r1 = 0x28u;
    r0 = (0x121e24u) + (0x68u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x1000u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x100u;
    r3 = r5;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = r5;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121e74; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0x10u), r1);
L_00121e74:;
    _cfg_wr32((r4 + 0xcu), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    sp = (sp) + (0xcu);
    r2 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002bcf34(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00139cc4, 188)
extern "C" u32 func_00139cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r6 = 0x44e458u;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139d4c; }
    r7 = 0x0u;
    _cfg_wr8(r6, r7);
    r0 = _cfg_rd8((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139d4c; }
    r1 = (r6) + (0x18u);
    r0 = _cfg_rd32((r6 + 0x8u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd16((r6 + 0x4u));
    r12 = _cfg_rd16((r6 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139d18; }
    r4 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139d54; }
L_00139d18:;
    r0 = 0xc8a0a7fcu;
L_00139d1c:;
    r1 = 0x139d24u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = engine_func_002c14f4(r0, r1, r2, r3); }
    r5 = 0x4c6484u;
    r4 = 0x0u;
L_00139d30:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00139d30; }
    _cfg_wr8((r6 + 0x2u), r7);
L_00139d4c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00139d54:;
    r4 = 0x44e459u;
    _cfg_wr32(sp, r12);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = engine_func_002b5bcc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00139d1c;
    return r0;
}

// DECOMP_FUNC(0x00139e64, 188)
extern "C" __attribute__((naked)) void func_00139e64() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0018, 0xe59d, 0x1000, 0xe585\n"
        ".hword 0x1004, 0xe3a0, 0x00ff, 0xe200\n"
        ".hword 0x0020, 0xe585, 0x000c, 0xe285\n"
        ".hword 0x21f8, 0xe1c5, 0x33a4, 0xeb00\n"
        ".hword 0x4084, 0xe59f, 0x0000, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x1a00\n"
        ".hword 0x0078, 0xe59f, 0x1004, 0xe3a0\n"
        ".hword 0x339d, 0xeb00, 0x0001, 0xe3a0\n"
        ".hword 0x0000, 0xe5c4, 0x6064, 0xe59f\n"
        ".hword 0x4000, 0xe3a0, 0x7000, 0xe286\n"
        ".hword 0x1004, 0xe1a0, 0x0007, 0xe1a0\n"
        ".hword 0x55c9, 0xeb00, 0x4000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x000c, 0x0a00\n"
        ".hword 0x1018, 0xe594, 0x0005, 0xe1a0\n"
        ".hword 0x0005, 0xe151, 0xfff5, 0x8aff\n"
        ".hword 0x101c, 0xe594, 0x0001, 0xe155\n"
        ".hword 0xfff2, 0x2aff, 0x1000, 0xe1a0\n"
        ".hword 0x000c, 0xe284, 0x3348, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x01a0\n"
        ".hword 0x600c, 0xe280, 0x0006, 0xe1a0\n"
        ".hword 0x1005, 0xe1a0, 0x41f0, 0xe8bd\n"
        ".hword 0x3357, 0xea00, 0x2a70, 0x0047\n"
        ".hword 0xac44, 0x004e\n"
    );
}

// DECOMP_FUNC(0x002d84ac, 188)
extern "C" __attribute__((naked)) void func_002d84ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe350, 0xff1e, 0x012f\n"
        ".hword 0xc002, 0xe1a0, 0xe004, 0xe52d\n"
        ".hword 0x000b, 0xe350, 0xd00c, 0xe24d\n"
        ".hword 0x2000, 0xe3a0, 0xf100, 0x379f\n"
        ".hword 0x001d, 0xea00, 0x8548, 0x002d\n"
        ".hword 0x84fc, 0x002d, 0x853c, 0x002d\n"
        ".hword 0x8544, 0x002d, 0x8504, 0x002d\n"
        ".hword 0x850c, 0x002d, 0x8514, 0x002d\n"
        ".hword 0x851c, 0x002d, 0x8524, 0x002d\n"
        ".hword 0x852c, 0x002d, 0x8534, 0x002d\n"
        ".hword 0x200f, 0xe3a0, 0x0010, 0xea00\n"
        ".hword 0x2012, 0xe3a0, 0x000e, 0xea00\n"
        ".hword 0x200c, 0xe3a0, 0x000c, 0xea00\n"
        ".hword 0x200b, 0xe3a0, 0x000a, 0xea00\n"
        ".hword 0x200a, 0xe3a0, 0x0008, 0xea00\n"
        ".hword 0x200d, 0xe3a0, 0x0006, 0xea00\n"
        ".hword 0x200e, 0xe3a0, 0x0004, 0xea00\n"
        ".hword 0x2014, 0xe3a0, 0x0002, 0xea00\n"
        ".hword 0x2010, 0xe3a0, 0x0000, 0xea00\n"
        ".hword 0x2023, 0xe3a0, 0x3004, 0xe58d\n"
        ".hword 0x3001, 0xe1a0, 0x1013, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0xc000, 0xe58d\n"
        ".hword 0x59c7, 0xebff, 0xd00c, 0xe28d\n"
        ".hword 0xf004, 0xe49d\n"
    );
}

// DECOMP_FUNC(0x0034c8fc, 188)
extern "C" u32 __h18_lift_0034c8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034c8fc");
extern "C" u32 __h18_lift_0034c8fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = 0x4205dcu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r8 = 0x40u; }
    _cfg_wr32(r5, r1);
    if (Z) { goto L_0034c958; }
L_0034c924:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r4) + ((r4 << 4u));
    r6 = (r8) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + r6));
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    _cfg_wr32((r0 + r6), r7);
    if (N != V) { goto L_0034c924; }
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x18u), r7);
L_0034c958:;
    r1 = 0x4203e0u;
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32(r5, r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034c974; }
    r0 = __h18_call_0023d188(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r7);
L_0034c974:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034c988; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r7);
L_0034c988:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034c9a4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r7);
L_0034c9a4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010b8b4, 192)
extern "C" u32 __h18_lift_0010b8b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b8b4");
extern "C" u32 __h18_lift_0010b8b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r2 = 0x4e3154u;
    r1 = r0;
    r7 = 0x100u;
    r0 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010b954; }
L_0010b8d8:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0010b948; }
    r6 = (r2) + (0x8u);
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x90u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0010b964; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0010b958; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = (r0) & ~(0x20u); }
    if (!Z) { _cfg_wr32((r4 + 0x90u), r0); }
    r0 = (r0) | (0x10u);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x84u), r1);
    _cfg_wr32((r4 + 0x78u), r5);
    r1 = _cfg_rd32((r4 + 0x38u));
    s[0] = _cfg_rd32((r4 + 0x94u));
    r0 = (r0) | (r7);
    s[1] = _cfg_rd32((r1 + 0x64u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[1] = s[0]; }
    _cfg_wr32((r4 + 0x94u), s[1]);
    _cfg_wr32((r4 + 0x90u), r0);
    goto L_0010b964;
L_0010b948:;
    r0 = _cfg_rd32((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010b8d8; }
L_0010b954:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_0010b958:;
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = 0x1u;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
L_0010b964:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001f4d6c, 192)
extern "C" __attribute__((naked)) void camp_func_001f4d6c() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x6001, 0xe1a0, 0x8001, 0xe3a0\n"
        ".hword 0x2086, 0xe085, 0x4c59, 0xe282\n"
        ".hword 0x1106, 0xe085, 0x7006, 0xe085\n"
        ".hword 0x0000, 0xe3a0, 0x1b16, 0xe281\n"
        ".hword 0x0a23, 0xed9f, 0x7b16, 0xe287\n"
        ".hword 0x85b0, 0xe1c4, 0x7f5e, 0xe287\n"
        ".hword 0x05ba, 0xe1c4, 0x0a59, 0xed81\n"
        ".hword 0x0000, 0xe5c7, 0x07be, 0xe1c4\n"
        ".hword 0x08b8, 0xe1c4, 0x09b2, 0xe1c4\n"
        ".hword 0x09bc, 0xe1c4, 0x0ab6, 0xe1c4\n"
        ".hword 0x0bb0, 0xe1c4, 0x0dc1, 0xe3a0\n"
        ".hword 0x0005, 0xe790, 0x79bf, 0xeb02\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x0005, 0xe3a0, 0x8000, 0xe5c7\n"
        ".hword 0x05b0, 0xe1c4, 0x81f0, 0xe8bd\n"
        ".hword 0x0186, 0xe066, 0x100b, 0xe3a0\n"
        ".hword 0x0100, 0xe080, 0x4100, 0xe085\n"
        ".hword 0x0a01, 0xe284, 0x0e3d, 0xe280\n"
        ".hword 0x2889, 0xeb03, 0x0c16, 0xe284\n"
        ".hword 0x100d, 0xe3a0, 0x2886, 0xeb03\n"
        ".hword 0x0a01, 0xe284, 0x41f0, 0xe8bd\n"
        ".hword 0x0e83, 0xe280, 0x100e, 0xe3a0\n"
        ".hword 0x2881, 0xea03, 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x001f81ec, 192)
extern "C" __attribute__((naked)) void script_vm_func_001f81ec() {
    asm volatile(
        ".arm\n"
        ".hword 0x4030, 0xe92d, 0xd014, 0xe24d\n"
        ".hword 0x5000, 0xe1a0, 0x0000, 0xe590\n"
        ".hword 0x2090, 0xe59f, 0x1088, 0xe59f\n"
        ".hword 0x4004, 0xe28d, 0x2000, 0xe58d\n"
        ".hword 0x000c, 0xe58d, 0x3000, 0xe3a0\n"
        ".hword 0x0022, 0xe884, 0x2003, 0xe1a0\n"
        ".hword 0x1002, 0xe3a0, 0x0070, 0xe28f\n"
        ".hword 0x3275, 0xeb03, 0x0004, 0xe585\n"
        ".hword 0x8e7f, 0xeb02, 0x0f5d, 0xe285\n"
        ".hword 0x708c, 0xeb00, 0x0f6d, 0xe285\n"
        ".hword 0xac09, 0xeb00, 0x03f0, 0xe595\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x0006, 0xda00, 0x0184, 0xe085\n"
        ".hword 0x0e1f, 0xe280, 0x57f5, 0xeb03\n"
        ".hword 0x03f0, 0xe595, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe150, 0xfff8, 0xcaff\n"
        ".hword 0x4034, 0xe59f, 0x0000, 0xe3a0\n"
        ".hword 0x03f0, 0xe585, 0x0000, 0xe594\n"
        ".hword 0xbf39, 0xeb01, 0x0000, 0xe594\n"
        ".hword 0xd014, 0xe28d, 0x4030, 0xe8bd\n"
        ".hword 0xdc31, 0xea06, 0x45a0, 0x002c\n"
        ".hword 0x4ae4, 0x001e, 0x7462, 0x526c\n"
        ".hword 0x7365, 0x6c75, 0x2074, 0x6143\n"
        ".hword 0x636c, 0x0000, 0x9ca8, 0x0043\n"
    );
}

// DECOMP_FUNC(0x00235614, 192)
extern "C" u32 script_vm_func_00235614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r2 = 0x1u;
    r6 = 0x43dd50u;
    r1 = _cfg_rd32(r6);
    _cfg_wr8((r1 + 0x5f1u), r2);
    _cfg_wr8((r1 + 0x5f8u), r0);
    r0 = script_vm_func_00189b24(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x5c4u), r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_002356a0; }
    r0 = script_vm_func_002509d8(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    r0 = camp_func_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x660u);
    r0 = camp_func_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x8au));
    r0 = script_vm_func_002900b0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x34u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002356a0:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0xa0u;
    return script_vm_func_00291000(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023de58, 192)
extern "C" __attribute__((naked)) void script_vm_func_0023de58() {
    asm volatile(
        ".arm\n"
        ".hword 0x1000, 0xe1a0, 0x001e, 0xe351\n"
        ".hword 0x0000, 0xe3a0, 0xf101, 0x379f\n"
        ".hword 0xff1e, 0xe12f, 0xdee4, 0x0023\n"
        ".hword 0xdee4, 0x0023, 0xdf0c, 0x0023\n"
        ".hword 0xdee4, 0x0023, 0xdee4, 0x0023\n"
        ".hword 0xdee4, 0x0023, 0xdee4, 0x0023\n"
        ".hword 0xdeec, 0x0023, 0xdeec, 0x0023\n"
        ".hword 0xdeec, 0x0023, 0xdeec, 0x0023\n"
        ".hword 0xdeec, 0x0023, 0xdefc, 0x0023\n"
        ".hword 0xdeec, 0x0023, 0xdef4, 0x0023\n"
        ".hword 0xdef4, 0x0023, 0xdef4, 0x0023\n"
        ".hword 0xdef4, 0x0023, 0xdef4, 0x0023\n"
        ".hword 0xdef4, 0x0023, 0xdef4, 0x0023\n"
        ".hword 0xdefc, 0x0023, 0xdf04, 0x0023\n"
        ".hword 0xdf04, 0x0023, 0xdf04, 0x0023\n"
        ".hword 0xdf04, 0x0023, 0xdefc, 0x0023\n"
        ".hword 0xdf04, 0x0023, 0xdf04, 0x0023\n"
        ".hword 0xdf04, 0x0023, 0x007f, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0003, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0001, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0002, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0063, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0000, 0xe59f\n"
        ".hword 0xff1e, 0xe12f, 0xffff, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00289f00, 192)
extern "C" u32 __h18_lift_00289f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289f00");
extern "C" u32 __h18_lift_00289f00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x43da28u;
    r7 = r4;
    r5 = _cfg_rd32((r8 + 0x4u));
L_00289f18:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x34u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 2u));
    r1 = _cfg_rd8((r0 + 0x494u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289f4c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0x494u), r7); }
    r0 = __h18_call_002a8a8c(r0, r1, r2, r3);
L_00289f4c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00289f18; }
    r4 = 0x0u;
L_00289f5c:;
    r0 = _cfg_rd8((r5 + 0x4c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x37cu);
    if (Z) { goto L_00289fa4; }
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = __h18_call_002aa268(r0, r1, r2, r3);
L_00289f84:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00289f5c; }
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = 0x3u;
    _cfg_wr32((r0 + 0xcu), r7);
    r0 = (r0 + 0xcu);
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00289fa4:;
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00289f84;
    return r0;
}

// DECOMP_FUNC(0x00292310, 192)
extern "C" u32 engine_func_00292310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r6 = r2;
    r7 = r0;
    r8 = r1;
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00292390; }
    r10 = 0x4c53c4u;
    r5 = 0x0u;
    r9 = r5;
L_0029233c:;
    r4 = (r10) + ((r5 << 5u));
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00292354; }
    _cfg_logic_f((r0) & (0x30u), N, Z);
    if (Z) { goto L_00292394; }
L_00292354:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00292384; }
L_0029235c:;
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = script_vm_func_002105f4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r9);
    _cfg_wr32((r4 + 0x4u), r9);
    _cfg_wr32((r4 + 0x8u), r9);
    _cfg_wr32((r4 + 0x10u), r9);
    _cfg_wr32((r4 + 0x18u), r9);
    _cfg_wr32((r4 + 0x14u), r9);
    _cfg_wr32((r4 + 0x1cu), r9);
L_00292384:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0029233c; }
L_00292390:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00292394:;
    (void)_cfg_add_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_002923b4; }
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z) { goto L_00292384; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002923bc; }
    goto L_0029235c;
L_002923b4:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029235c; }
L_002923bc:;
    _cfg_wr32((r4 + 0x8u), r8);
    r4 = (r4 + 0x8u);
    r0 = (r0) | (0x8u);
    _cfg_wr32((r4 + 0x14u), r0);
    goto L_00292384;
    return r0;
}

// DECOMP_FUNC(0x00295904, 192)
extern "C" __attribute__((naked)) void script_vm_func_00295904() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x0080, 0xe080, 0x10a0, 0xe59f\n"
        ".hword 0x4280, 0xe081, 0x1060, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x16f6, 0xebfd\n"
        ".hword 0x0000, 0xe354, 0x408c, 0x059f\n"
        ".hword 0x308c, 0xe59f, 0x0000, 0xe3a0\n"
        ".hword 0x1000, 0xe1a0, 0xc007, 0xe3e0\n"
        ".hword 0x6001, 0xe3a0, 0x2001, 0xe7d5\n"
        ".hword 0x1001, 0xe281, 0x0000, 0xe352\n"
        ".hword 0x0006, 0x0a00, 0x0080, 0xe312\n"
        ".hword 0x0009, 0x0a00, 0x2000, 0xe7c4\n"
        ".hword 0x2001, 0xe7d5, 0x7000, 0xe084\n"
        ".hword 0x1001, 0xe281, 0x000b, 0xea00\n"
        ".hword 0x1000, 0xe3a0, 0x2000, 0xe084\n"
        ".hword 0x1000, 0xe7c4, 0x1001, 0xe5c2\n"
        ".hword 0x81f0, 0xe8bd, 0x000a, 0xe352\n"
        ".hword 0x0007, 0x0a00, 0x2082, 0xe083\n"
        ".hword 0x7000, 0xe084, 0x8000, 0xe5d2\n"
        ".hword 0x8000, 0xe7c4, 0x2001, 0xe5d2\n"
        ".hword 0x2001, 0xe5c7, 0x0002, 0xe280\n"
        ".hword 0xffe5, 0xeaff, 0x2000, 0xe084\n"
        ".hword 0xc000, 0xe7c4, 0x6001, 0xe5c2\n"
        ".hword 0xfff9, 0xeaff, 0xef48, 0x004d\n"
        ".hword 0x0d88, 0x004e, 0x95ac, 0x0040\n"
    );
}

// DECOMP_FUNC(0x002c2a5c, 192)
extern "C" u32 battle_func_002c2a5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    r5 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x14u), r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r1;
    if (!C || Z) { goto L_002c2a94; }
L_002c2a80:;
    _cfg_wr32((r4 + (r0 << 2u)), r1);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_002c2a80; }
L_002c2a94:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r4;
    r0 = engine_func_001232f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_002c2aec; }
L_002c2ab0:;
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r0 = battle_func_002bf148(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop */
    r0 = engine_func_00123090(r0, r1, r2, r3);
    r1 = 0x300u;
    r0 = 0x200u;
    r0 = func_00123444(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = engine_func_002c25f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_002c2ab0; }
L_002c2aec:;
    r0 = _cfg_rd32(r4);
    r0 = battle_func_002bf148(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = battle_func_00123484(r0, r1, r2, r3);
    r0 = 0x1191e4u;
    /* nop */
    r0 = func_0012342c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (~(0x0u));
    return func_001232bc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002d5558, 192)
extern "C" __attribute__((naked)) void engine_func_002d5558() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0000, 0xe3e0, 0x5000, 0xe594\n"
        ".hword 0x0001, 0xe375, 0x0000, 0x1584\n"
        ".hword 0x0014, 0x0a00, 0x0090, 0xe59f\n"
        ".hword 0x1004, 0xe594, 0x0105, 0xe790\n"
        ".hword 0x0010, 0xe280, 0x5a3a, 0xebff\n"
        ".hword 0x0000, 0xe594, 0x607c, 0xe59f\n"
        ".hword 0x707c, 0xe59f, 0x0000, 0xe350\n"
        ".hword 0x0000, 0x1355, 0x0002, 0x1a00\n"
        ".hword 0x1000, 0xe596, 0x0000, 0xe597\n"
        ".hword 0x5a00, 0xebff, 0x0000, 0xe594\n"
        ".hword 0x0001, 0xe350, 0x0001, 0x1355\n"
        ".hword 0x0002, 0x1a00, 0x1004, 0xe596\n"
        ".hword 0x0004, 0xe597, 0x59f9, 0xebff\n"
        ".hword 0x5004, 0xe594, 0x0000, 0xe355\n"
        ".hword 0x000a, 0x0a00, 0x0000, 0xe595\n"
        ".hword 0x1000, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe595\n"
        ".hword 0x1000, 0xe590, 0x200c, 0xe591\n"
        ".hword 0x1005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0004, 0xe584\n"
        ".hword 0x0004, 0xe1a0, 0x41f0, 0xe8bd\n"
        ".hword 0xbb54, 0xeaff, 0x4ba4, 0x0046\n"
        ".hword 0x4b84, 0x0046, 0x4b7c, 0x0046\n"
    );
}

// DECOMP_FUNC(0x002467b0, 196)
extern "C" u32 __h18_lift_002467b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002467b0");
extern "C" u32 __h18_lift_002467b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r3) {  default: break; } }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b9100, 196)
extern "C" __attribute__((naked)) void camp_func_002b9100() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0xee07, 0xebff, 0x0000, 0xe350\n"
        ".hword 0x001d, 0x0a00, 0x1009, 0xe5d0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x03a0\n"
        ".hword 0x0019, 0x0a00, 0x0001, 0xe351\n"
        ".hword 0x0000, 0x13a0, 0x0016, 0x1a00\n"
        ".hword 0x0008, 0xe5d0, 0x5084, 0xe59f\n"
        ".hword 0x0009, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x001c, 0xea00, 0x91b8, 0x002b\n"
        ".hword 0x9168, 0x002b, 0x9190, 0x002b\n"
        ".hword 0x9190, 0x002b, 0x9190, 0x002b\n"
        ".hword 0x9190, 0x002b, 0x9190, 0x002b\n"
        ".hword 0x9190, 0x002b, 0x9190, 0x002b\n"
        ".hword 0x0004, 0xe1a0, 0xedb8, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0003, 0x0a00, 0x0070, 0xe590\n"
        ".hword 0x10ff, 0xe3d0, 0x0420, 0x11a0\n"
        ".hword 0x000a, 0x0a00, 0x8070, 0xe8bd\n"
        ".hword 0x0004, 0xe1a0, 0xed8c, 0xebff\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0xfff9, 0x0aff, 0x09ba, 0xe1d0\n"
        ".hword 0x007c, 0xe310, 0x0c80, 0x11a0\n"
        ".hword 0x0da0, 0x11a0, 0xfff4, 0x1aff\n"
        ".hword 0x0005, 0xe1a0, 0x8070, 0xe8bd\n"
        ".hword 0x03e7, 0x0000\n"
    );
}

// DECOMP_FUNC(0x002c3628, 196)
extern "C" __attribute__((naked)) void engine_func_002c3628() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0xd008, 0xe24d\n"
        ".hword 0x50b0, 0xe59f, 0x4000, 0xe1a0\n"
        ".hword 0x0000, 0xe594, 0x0002, 0xe370\n"
        ".hword 0x0009, 0x0a00, 0x0001, 0xe370\n"
        ".hword 0x001b, 0x0a00, 0x0000, 0xe350\n"
        ".hword 0xc000, 0x03a0, 0x3000, 0x03e0\n"
        ".hword 0x000d, 0x0a00, 0x0001, 0xe350\n"
        ".hword 0x0015, 0x1a00, 0xd008, 0xe28d\n"
        ".hword 0x8070, 0xe8bd, 0x3000, 0xe3a0\n"
        ".hword 0x1004, 0xe1a0, 0x0000, 0xe595\n"
        ".hword 0x4003, 0xe1a0, 0xc003, 0xe1a0\n"
        ".hword 0x2001, 0xe3a0, 0x1010, 0xe88d\n"
        ".hword 0x9482, 0xebff, 0xd008, 0xe28d\n"
        ".hword 0x8070, 0xe8bd, 0x2f9f, 0xe194\n"
        ".hword 0x000c, 0xe152, 0x0003, 0x1a00\n"
        ".hword 0x6f93, 0xe184, 0x0000, 0xe356\n"
        ".hword 0xfff9, 0x1aff, 0x0000, 0xea00\n"
        ".hword 0xf01f, 0xf57f, 0x0000, 0xe352\n"
        ".hword 0xffe9, 0x0aff, 0x3000, 0xe3a0\n"
        ".hword 0x0000, 0xe595, 0x6003, 0xe1a0\n"
        ".hword 0xc003, 0xe1a0, 0x1004, 0xe1a0\n"
        ".hword 0x2001, 0xe3a0, 0x1040, 0xe88d\n"
        ".hword 0x946e, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xffd3, 0xeaff\n"
        ".hword 0x1b58, 0x0047\n"
    );
}

// DECOMP_FUNC(0x0031543c, 196)
extern "C" u32 effPolygonFlash_func_0031543c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r5 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x1edu;
    r0 = ((r5 << 3u)) - (r5);
    r4 = (((r0 << 2u)) >= 32u ? 0u : ((r4) << (((r0 << 2u)) & 31u)));
    r0 = (0x31545cu) + (0x64u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r4) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r2 = 0x48u;
    r4 = r0;
    _cfg_wr32(sp, r2);
    r0 = ((r5) & 0xFFFFu);
    r3 = 0x47377au;
    r2 = 0xdu;
    r1 = 0xcu;
    r0 = effGeometry_func_002474a0(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x4u), r1);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031f9d0, 196)
extern "C" u32 effPolygonFlash_func_0031f9d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r1 = 0x2cu;
    r5 = _cfg_rd32((r0 + 0x38u));
    sp = (sp) - (0xcu);
    r0 = (0x31f9e8u) + (0x6cu);
    r4 = (r5) * (r1);
    r1 = 0x359u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r4) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r2 = 0x48u;
    r4 = r0;
    _cfg_wr32(sp, r2);
    r0 = ((r5) & 0xFFFFu);
    r3 = 0x47377au;
    r2 = 0xdu;
    r1 = 0xcu;
    r0 = effGeometry_func_002474a0(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x4u), r1);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037b564, 196)
extern "C" u32 func_0037b564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x54u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x58u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037b5c4; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x60u), r1); }
    if (Z) { goto L_0037b5c0; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x60u)); }
    if (Z) { r0 = (r0) + (r1); }
    if (Z) { goto L_0037b5bc; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0037b5c0; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r0) - (r5);
L_0037b5bc:;
    _cfg_wr32((r4 + 0x60u), r0);
L_0037b5c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0037b5c4:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x40u)); }
    if (Z) { goto L_0037b620; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x3cu)); }
    if (Z) { goto L_0037b620; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0037b5c0; }
    { u32 _a = (r4 + 0x40u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    r1 = (r0) - (r5);
L_0037b5f0:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037b60c; }
    r2 = _cfg_rd32((r4 + 0x44u));
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0037b610; }
L_0037b60c:;
    r1 = r0;
L_0037b610:;
    r0 = (r4) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    return func_00235eec(r0, r1, r2, r3);
L_0037b620:;
    r1 = (r1) + (r0);
    goto L_0037b5f0;
    return r0;
}

// DECOMP_FUNC(0x00138878, 200)
extern "C" __attribute__((naked)) void ui_func_00138878() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x6002, 0xe1a0, 0x8b02, 0xed2d\n"
        ".hword 0x8b40, 0xeeb0, 0x208d, 0xeb06\n"
        ".hword 0x0000, 0xe355, 0x4000, 0xe1a0\n"
        ".hword 0x001d, 0x0a00, 0x6a90, 0xee00\n"
        ".hword 0x0a21, 0xed9f, 0x0058, 0xe594\n"
        ".hword 0x0a1b, 0xed84, 0x0a1c, 0xed84\n"
        ".hword 0x1000, 0xe3a0, 0x0ae0, 0xeef8\n"
        ".hword 0x1a1c, 0xed9f, 0x2003, 0xe3a0\n"
        ".hword 0x0a1a, 0xedc4, 0x1024, 0xe584\n"
        ".hword 0x1a0a, 0xed84, 0x2078, 0xe584\n"
        ".hword 0x1030, 0xe5c4, 0x1060, 0xe284\n"
        ".hword 0x005c, 0xe584, 0x0021, 0xe881\n"
        ".hword 0x0034, 0xe284, 0x0ac8, 0xee38\n"
        ".hword 0x0007, 0xe890, 0x304c, 0xe284\n"
        ".hword 0x0040, 0xe584, 0x2048, 0xe584\n"
        ".hword 0x0007, 0xe883, 0x0a12, 0xedd4\n"
        ".hword 0x1044, 0xe584, 0x0a80, 0xee30\n"
        ".hword 0x0a12, 0xed84, 0x8b02, 0xecbd\n"
        ".hword 0x8070, 0xe8bd, 0x2000, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0xc063, 0xeb05\n"
        ".hword 0x0002, 0xe3a0, 0x0078, 0xe584\n"
        ".hword 0xffec, 0xeaff, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0xe351\n"
        ".hword 0x1078, 0xe580, 0xff1e, 0x012f\n"
    );
}

// DECOMP_FUNC(0x0014c00c, 200)
extern "C" __attribute__((naked)) void engine_func_0014c00c() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x7000, 0xe3a0, 0x8003, 0xe3a0\n"
        ".hword 0x602c, 0xe285, 0x0006, 0xe1a0\n"
        ".hword 0xde9f, 0xeb05, 0x2001, 0xe3a0\n"
        ".hword 0x1002, 0xe3a0, 0x0005, 0xe1a0\n"
        ".hword 0x6270, 0xeb05, 0x4000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x0004, 0x0a00\n"
        ".hword 0x0006, 0xe1a0, 0xde75, 0xeb05\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0010, 0xea00, 0x2001, 0xe3a0\n"
        ".hword 0x1002, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x6264, 0xeb05, 0x4000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0xfff3, 0x1aff\n"
        ".hword 0x2001, 0xe3a0, 0x1000, 0xe3a0\n"
        ".hword 0x0005, 0xe1a0, 0x625d, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x000d, 0x0a00, 0x4000, 0xe1a0\n"
        ".hword 0x0006, 0xe1a0, 0xde61, 0xeb05\n"
        ".hword 0x4024, 0xe585, 0x0000, 0xe594\n"
        ".hword 0x1008, 0xe590, 0x0004, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x000c, 0xe284\n"
        ".hword 0x8014, 0xe5c4, 0xe061, 0xeb05\n"
        ".hword 0x7024, 0xe585, 0xf000, 0xe320\n"
        ".hword 0xffd4, 0xeaff, 0x0006, 0xe1a0\n"
        ".hword 0x41f0, 0xe8bd, 0xde53, 0xea05\n"
    );
}

// DECOMP_FUNC(0x0014d9ec, 200)
extern "C" __attribute__((naked)) void engine_func_0014d9ec() {
    asm volatile(
        ".arm\n"
        ".hword 0x40f8, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe280, 0x1f9f, 0xe190\n"
        ".hword 0x1001, 0xe281, 0x3f91, 0xe180\n"
        ".hword 0x0000, 0xe353, 0xfffa, 0x1aff\n"
        ".hword 0x1000, 0xe58d, 0x5014, 0xe284\n"
        ".hword 0x0005, 0xe1a0, 0xd822, 0xeb05\n"
        ".hword 0x0028, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x001a, 0xda00, 0x0024, 0xe594\n"
        ".hword 0x1000, 0xe594, 0x6100, 0xe791\n"
        ".hword 0x1020, 0xe594, 0x0001, 0xe280\n"
        ".hword 0xe473, 0xeb05, 0x1024, 0xe584\n"
        ".hword 0x0028, 0xe594, 0x1001, 0xe240\n"
        ".hword 0x1028, 0xe584, 0x1030, 0xe594\n"
        ".hword 0x0000, 0xe351, 0x0002, 0xda00\n"
        ".hword 0x1001, 0xe3a0, 0x000c, 0xe284\n"
        ".hword 0x5ac7, 0xeb05, 0x0005, 0xe1a0\n"
        ".hword 0xd7ec, 0xeb05, 0x002c, 0xe284\n"
        ".hword 0x1f9f, 0xe190, 0x1001, 0xe241\n"
        ".hword 0x3f91, 0xe180, 0x0000, 0xe353\n"
        ".hword 0xfffa, 0x1aff, 0x1000, 0xe58d\n"
        ".hword 0x0006, 0xe1a0, 0x80f8, 0xe8bd\n"
        ".hword 0x0005, 0xe1a0, 0xd7e1, 0xeb05\n"
        ".hword 0x0004, 0xe284, 0xf000, 0xe320\n"
        ".hword 0x066e, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xffd6, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x002015b0, 200)
extern "C" __attribute__((naked)) void func_002015b0() {
    asm volatile(
        ".arm\n"
        ".hword 0xc000, 0xe1a0, 0x0002, 0xe1a0\n"
        ".hword 0x2003, 0xe1a0, 0x40f8, 0xe92d\n"
        ".hword 0x301c, 0xe28d, 0x0050, 0xe893\n"
        ".hword 0x3000, 0xe590, 0x5018, 0xe59d\n"
        ".hword 0x0a26, 0xed9f, 0x0a26, 0xeddf\n"
        ".hword 0x0004, 0xe353, 0x0004, 0xba00\n"
        ".hword 0x0a00, 0xed85, 0x0a01, 0xed85\n"
        ".hword 0x5008, 0xe285, 0x0a02, 0xec85\n"
        ".hword 0x80f8, 0xe8bd, 0x3000, 0xe591\n"
        ".hword 0x3001, 0xe283, 0x3000, 0xe581\n"
        ".hword 0x7000, 0xe592, 0x0003, 0xe157\n"
        ".hword 0x000b, 0xaa00, 0x3000, 0xe3a0\n"
        ".hword 0x3000, 0xe581, 0x0a00, 0xed84\n"
        ".hword 0x0a01, 0xed84, 0x3008, 0xe284\n"
        ".hword 0x1000, 0xe1a0, 0x0a02, 0xec83\n"
        ".hword 0x3004, 0xe1a0, 0x000c, 0xe1a0\n"
        ".hword 0x6000, 0xe58d, 0xb25e, 0xebff\n"
        ".hword 0x80f8, 0xe8bd, 0x0a00, 0xedd6\n"
        ".hword 0x0a00, 0xed94, 0x0005, 0xe1a0\n"
        ".hword 0x3f17, 0xeb02, 0x0a01, 0xedd6\n"
        ".hword 0x0a01, 0xed94, 0x0004, 0xe285\n"
        ".hword 0x3f13, 0xeb02, 0x0a02, 0xedd6\n"
        ".hword 0x0a02, 0xed94, 0x0008, 0xe285\n"
        ".hword 0x40f8, 0xe8bd, 0x3f0e, 0xea02\n"
        ".hword 0x0000, 0x3f00, 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00230f98, 200)
extern "C" __attribute__((naked)) void shop_func_00230f98() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x4000, 0xe3a0, 0x60b0, 0xe1d0\n"
        ".hword 0x0006, 0xe1a0, 0xf5a7, 0xeb01\n"
        ".hword 0x70a0, 0xe59f, 0x0009, 0xe350\n"
        ".hword 0xf100, 0x379f, 0x0013, 0xea00\n"
        ".hword 0x1010, 0x0023, 0x0fe4, 0x0023\n"
        ".hword 0x0ffc, 0x0023, 0x0ffc, 0x0023\n"
        ".hword 0x0ffc, 0x0023, 0x0ffc, 0x0023\n"
        ".hword 0x0ffc, 0x0023, 0x0ffc, 0x0023\n"
        ".hword 0x0ffc, 0x0023, 0x0006, 0xe1a0\n"
        ".hword 0x0e19, 0xeb02, 0x0000, 0xe350\n"
        ".hword 0x4078, 0x1590, 0x0005, 0x1a00\n"
        ".hword 0x0014, 0xea00, 0x0006, 0xe1a0\n"
        ".hword 0x0df1, 0xeb02, 0x0000, 0xe350\n"
        ".hword 0x409c, 0x1590, 0x000f, 0x0a00\n"
        ".hword 0x00b2, 0xe1d5, 0x0002, 0xe310\n"
        ".hword 0x0006, 0x0a00, 0x0b00, 0xe1a0\n"
        ".hword 0x1034, 0xe59f, 0x0c20, 0xe1a0\n"
        ".hword 0x0490, 0xe000, 0x1091, 0xe0c0\n"
        ".hword 0x12c0, 0xe1a0, 0x4fc0, 0xe041\n"
        ".hword 0xf000, 0xe320, 0x9991, 0xeb01\n"
        ".hword 0x0002, 0xe350, 0x4084, 0x0084\n"
        ".hword 0x0004, 0xe1a0, 0x81f0, 0xe8bd\n"
        ".hword 0x4007, 0xe1a0, 0xffed, 0xeaff\n"
        ".hword 0xe0ff, 0x05f5, 0x851f, 0x51eb\n"
    );
}

// DECOMP_FUNC(0x002bab5c, 200)
extern "C" u32 __h18_lift_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c");
extern "C" u32 __h18_lift_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r2) + (r0);
    r12 = 0x1010101u;
    r3 = (r2) - (0x1u);
    r2 = (r0) | (r1);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    lr = r1;
    r5 = 0x0u;
    _cfg_logic_f((r2) & (0x3u), N, Z);
    if (Z) { goto L_002babbc; }
L_002bab80:;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!C || Z) { goto L_002bab9c; }
    r2 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    if (!Z) { goto L_002bab80; }
L_002bab9c:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!C || Z) { _cfg_wr8(r0, r5); }
L_002baba4:;
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { goto L_002baba4; }
L_002babb4:;
    r0 = (r1) - (lr);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002babbc:;
    r2 = _cfg_rd32(r1);
    r4 = (r0) + (0x4u);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!C || Z) { r4 = _cfg_uqsub8(r12, r2); }
    if (!C || Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { r1 = (r1) + (0x4u); }
    if (Z) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
    if (Z) { goto L_002babbc; }
L_002babdc:;
    r4 = _cfg_rd32(r1);
    r4 = _cfg_uqsub8(r12, r4);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r1 = (r1) + (0x4u); }
    if (Z) { goto L_002babdc; }
L_002babf0:;
    r12 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { goto L_002babf0; }
L_002bac00:;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z) { _cfg_wr8(r0, r5); }
    if (C) { goto L_002babb4; }
    r12 = (r2) & (0xffu); _cfg_logic_f(r12, N, Z);
    if (!Z) { r2 = (((r2 >> 8u)) >= 32u ? 0u : ((r2) >> (((r2 >> 8u)) & 31u))); }
    _cfg_wr8(r0, r12);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_002bac00; }
    goto L_002babb4;
    return r0;
}

// DECOMP_FUNC(0x002e4328, 200)
extern "C" u32 engine_func_002e4328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = (r0) + (0x3000u);
    r5 = r0;
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x7fu), r1);
    _cfg_wr16((r4 + 0x72u), r0);
    r1 = _cfg_rd16s((r4 + 0x74u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r0) + (0x1u); }
    if (N == V) { _cfg_wr16((r4 + 0x72u), r0); }
    r0 = _cfg_rd16s((r4 + 0x76u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002e436c; }
    r0 = _cfg_rd16((r4 + 0x72u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x72u), r0);
L_002e436c:;
    r0 = _cfg_rd16s((r4 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002e4384; }
    r0 = _cfg_rd16((r4 + 0x72u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x72u), r0);
L_002e4384:;
    r0 = _cfg_rd16s((r4 + 0x7au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002e439c; }
    r0 = _cfg_rd16((r4 + 0x72u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x72u), r0);
L_002e439c:;
    /* nop */
    r0 = func_001eb740(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002e43dc; }
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = engine_func_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r0 = battle_func_00293074(r0, r1, r2, r3);
L_002e43dc:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = 0xeu;
    return camp_func_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003af3fc, 200)
extern "C" u32 ui_func_003af3fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32((r0 + 0x20u));
    r0 = 0x0u;
    lr = (r2) + (0x7e00u);
    r3 = _cfg_rd8s((lr + 0x9cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r3) & (0x1u); }
    if (Z || (N != V)) { r12 = 0x0u; }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003af448; }
L_003af428:;
    r4 = (r2) + ((r0 << 1u));
    r4 = (r4) + (0x7e00u);
    r4 = _cfg_rd16((r4 + 0x54u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { goto L_003af488; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003af428; }
L_003af448:;
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    r0 = r12;
    if (N == V) { goto L_003af488; }
L_003af454:;
    r12 = (r2) + ((r0 << 1u));
    r12 = (r12) + (0x7e00u);
    r4 = _cfg_rd16((r12 + 0x54u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { goto L_003af488; }
    r12 = _cfg_rd16((r12 + 0x56u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003af47c; }
    r0 = (r0) + (0x1u);
    goto L_003af488;
L_003af47c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003af454; }
L_003af488:;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003af4ac; }
    r3 = (r2) + ((r3 << 1u));
    r3 = (r3) + (0x7e00u);
    r0 = 0x7e9cu;
    _cfg_wr16((r3 + 0x54u), r1);
    r1 = _cfg_rd8((lr + 0x9cu));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + r2), r1);
L_003af4ac:;
    r0 = (r2) + (0x2000u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0x460u);
    return battle_func_0030bc00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011a178, 204)
extern "C" u32 __h18_lift_0011a178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a178");
extern "C" u32 __h18_lift_0011a178(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r2;
    r6 = r3;
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r12 = 0xf0111u;
    r3 = 0x1u;
    r2 = r0;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r0) + (0x4u);
    r1 = (r0) + (0x4u);
    r8 = (r12) & ~(r3);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    }
    r9 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r9 = (r1) | ((r9 << 16u));
    _cfg_wr32((r0 + 0xcu), r9);
    r9 = 0xfffff000u;
    r1 = (r8) | (_cfg_asr32(r8, 17u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((r4 + 0xcu));
    r4 = (r9) + ((r6 << 12u));
    r4 = (r4) | (r7);
    r4 = (r4) | (0x1000000u);
    r6 = (r1 >> 3u);
    r1 = (r8) + (0xdu);
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr32((r0 + 0x14u), r6);
    r6 = (r1) - (0x8u);
    r1 = _cfg_rd32((r5 + 0x4u));
    r9 = (r0) + (0x24u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = _cfg_rd32((r5 + 0xcu));
    r5 = (r1 >> 3u);
    _cfg_wr32((r0 + 0x2cu), r5);
    r0 = (r0 + 0x2cu);
    r1 = (r6) + (0x6u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r1 = (r0) + (0x4u);
    r0 = (r6) - (0xa8u);
    _cfg_wr32(r1, r4);
    r1 = (r1 + 0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    r1 = _b + 12u;
    }
    r0 = r2;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r8);
    r1 = _b + 8u;
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002af624(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0023466c, 204)
extern "C" __attribute__((naked)) void engine_func_0023466c() {
    asm volatile(
        ".arm\n"
        ".hword 0x407f, 0xe92d, 0xd010, 0xe24d\n"
        ".hword 0x0000, 0xe3e0, 0x6003, 0xe1a0\n"
        ".hword 0x4001, 0xe1a0, 0x0004, 0xe58d\n"
        ".hword 0x3004, 0xe28d, 0x2006, 0xe1a0\n"
        ".hword 0x100d, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0x97e3, 0xeb04, 0x1fa0, 0xe1b0\n"
        ".hword 0x000f, 0x1a00, 0x0000, 0xe59d\n"
        ".hword 0x1004, 0xe1a0, 0x0080, 0xe1a0\n"
        ".hword 0x0002, 0xe280, 0xb902, 0xeb00\n"
        ".hword 0x5000, 0xe1a0, 0x3004, 0xe28d\n"
        ".hword 0x2006, 0xe1a0, 0x100d, 0xe1a0\n"
        ".hword 0x97d7, 0xeb04, 0x6000, 0xe1a0\n"
        ".hword 0x0102, 0xe210, 0x0004, 0x5a00\n"
        ".hword 0x0005, 0xe1a0, 0x4948, 0xeb02\n"
        ".hword 0x0006, 0xe1a0, 0xd020, 0xe28d\n"
        ".hword 0x8070, 0xe8bd, 0x0000, 0xe59d\n"
        ".hword 0x6000, 0xe3a0, 0x1018, 0xe28d\n"
        ".hword 0x0080, 0xe085, 0x60b0, 0xe1c0\n"
        ".hword 0x2000, 0xe59d, 0x3018, 0xe59d\n"
        ".hword 0x0008, 0xe28d, 0x2001, 0xe282\n"
        ".hword 0x0002, 0xe153, 0x0001, 0x31a0\n"
        ".hword 0x2008, 0xe58d, 0x2000, 0xe590\n"
        ".hword 0x1005, 0xe1a0, 0x0004, 0xe1a0\n"
        ".hword 0x3152, 0xfafb, 0x0018, 0xe59d\n"
        ".hword 0x0080, 0xe084, 0x60b2, 0xe140\n"
        ".hword 0xffe6, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00257678, 204)
extern "C" __attribute__((naked)) void func_00257678() {
    asm volatile(
        ".arm\n"
        ".hword 0x0010, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x002d, 0xea00, 0x76cc, 0x0025\n"
        ".hword 0x76d4, 0x0025, 0x76dc, 0x0025\n"
        ".hword 0x76e4, 0x0025, 0x76fc, 0x0025\n"
        ".hword 0x76ec, 0x0025, 0x76f4, 0x0025\n"
        ".hword 0x773c, 0x0025, 0x76c4, 0x0025\n"
        ".hword 0x7704, 0x0025, 0x771c, 0x0025\n"
        ".hword 0x770c, 0x0025, 0x7714, 0x0025\n"
        ".hword 0x7724, 0x0025, 0x772c, 0x0025\n"
        ".hword 0x7734, 0x0025, 0x0001, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0002, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0003, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0004, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0005, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0006, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0007, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0008, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0009, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000a, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000b, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000c, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000d, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000e, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x000f, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0xff1e, 0xe12f\n"
    );
}

// DECOMP_FUNC(0x0029705c, 204)
extern "C" u32 __h18_lift_0029705c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029705c");
extern "C" u32 __h18_lift_0029705c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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
    r6 = r1;
    r4 = r2;
    sp -= 48u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    s[23] = s[0];
    s[25] = s[1];
    s[24] = s[2];
    s[16] = s[3];
    s[17] = s[4];
    s[18] = s[5];
    s[19] = s[6];
    s[20] = s[7];
    s[21] = s[8];
    s[22] = s[9];
    s[26] = s[10]; s[27] = s[11];
    r7 = r3;
    r0 = 0x1u;
    r0 = __h18_call_002b03b8(r0, r1, r2, r3);
    s[0] = s[23];
    s[23] = 0x0u;
    s[1] = s[25];
    s[2] = s[24];
    s[4] = s[23];
    s[3] = s[23];
    r0 = r5;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[0] = s[16]; s[1] = s[17];
    s[2] = s[18];
    s[4] = s[23];
    s[3] = s[23];
    r0 = r6;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[0] = s[19];
    s[1] = s[20];
    s[2] = s[21];
    s[4] = s[23];
    s[3] = s[23];
    r0 = r4;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[0] = s[22];
    s[1] = s[26];
    s[2] = s[27];
    s[4] = s[23];
    s[3] = s[23];
    r0 = r7;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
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
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b80d4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b5a1c, 204)
extern "C" __attribute__((naked)) void func_002b5a1c() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0xd018, 0xe24d\n"
        ".hword 0x4000, 0xe3a0, 0xa000, 0xe1a0\n"
        ".hword 0x8001, 0xe1a0, 0x9002, 0xe1a0\n"
        ".hword 0x5003, 0xe1a0, 0x63d8, 0xe1cd\n"
        ".hword 0x4008, 0xe58d, 0x400c, 0xe58d\n"
        ".hword 0x171b, 0xeb00, 0x0000, 0xe355\n"
        ".hword 0x0010, 0xe28d, 0x0020, 0x0a00\n"
        ".hword 0x0000, 0xe356, 0x1006, 0x11a0\n"
        ".hword 0x1001, 0x03a0, 0x3005, 0x11a0\n"
        ".hword 0x0004, 0xe58d, 0x1000, 0xe58d\n"
        ".hword 0x0000, 0x1a00, 0x300c, 0xe28d\n"
        ".hword 0x0000, 0xe358, 0x2001, 0x03a0\n"
        ".hword 0x0004, 0x0a00, 0x0000, 0xe359\n"
        ".hword 0x9001, 0x03a0, 0x2009, 0xe1a0\n"
        ".hword 0x1008, 0x11a0, 0x0000, 0x1a00\n"
        ".hword 0x1008, 0xe28d, 0x000a, 0xe1a0\n"
        ".hword 0x1600, 0xebfa, 0x8000, 0xe1a0\n"
        ".hword 0x100f, 0xe1a0, 0x2fa0, 0xe1b0\n"
        ".hword 0x2e90, 0x1b00, 0x0000, 0xe355\n"
        ".hword 0x0000, 0x1356, 0x4010, 0x058d\n"
        ".hword 0x0000, 0xe357, 0x0010, 0x159d\n"
        ".hword 0x0000, 0x1587, 0x16de, 0xeb00\n"
        ".hword 0xd018, 0xe28d, 0x0008, 0xe1a0\n"
        ".hword 0x87f0, 0xe8bd, 0x1001, 0xe3a0\n"
        ".hword 0x0004, 0xe58d, 0x1000, 0xe58d\n"
        ".hword 0xffe1, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x0030eec8, 204)
extern "C" u32 effPolygonFlash_func_0030eec8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x2cu;
    sp = (sp) - (0xcu);
    r4 = (r0) * (r1);
    r1 = 0x9e7u;
    r0 = (0x30eeecu) + (0x68u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r4) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r2 = 0x48u;
    _cfg_wr32((r0 + 0x8u), r0);
    r4 = r0;
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd32((r5 + 0x38u));
    r3 = 0x473768u;
    r2 = 0x5u;
    r1 = 0x3u;
    r0 = ((r0) & 0xFFFFu);
    r0 = effGeometry_func_002474a0(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x4u), r1);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ac38, 208)
extern "C" __attribute__((naked)) void engine_func_0014ac38() {
    asm volatile(
        ".arm\n"
        ".hword 0x5ff0, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x8000, 0xe1a0, 0x7000, 0xe3a0\n"
        ".hword 0x0000, 0xe590, 0x0290, 0xe590\n"
        ".hword 0x0000, 0xe350, 0xb000, 0xc3a0\n"
        ".hword 0x6005, 0xc042, 0x0026, 0xda00\n"
        ".hword 0x0000, 0xe598, 0x1294, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x000b, 0x01a0, 0x1107, 0xe7b0\n"
        ".hword 0x0000, 0xe351, 0x9000, 0x1081\n"
        ".hword 0x900b, 0x01a0, 0x0000, 0xe359\n"
        ".hword 0x0016, 0x0a00, 0x1000, 0xe599\n"
        ".hword 0x0000, 0xe351, 0xa009, 0x1091\n"
        ".hword 0x0012, 0x0a00, 0x4000, 0xe3a0\n"
        ".hword 0x0126, 0xe154, 0x000f, 0xaa00\n"
        ".hword 0x0104, 0xe085, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x000b, 0x01a0, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x1000, 0x1081\n"
        ".hword 0x000a, 0xe1a0, 0x7ec8, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0008, 0x0a00, 0x4001, 0xe284\n"
        ".hword 0x0126, 0xe154, 0xffef, 0xbaff\n"
        ".hword 0x0000, 0xe598, 0x7001, 0xe287\n"
        ".hword 0x0290, 0xe590, 0x0000, 0xe157\n"
        ".hword 0xffd8, 0xbaff, 0x9ff0, 0xe8bd\n"
        ".hword 0x4004, 0xe589, 0xfff7, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x00236350, 208)
extern "C" u32 __h18_lift_00236350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236350");
extern "C" u32 __h18_lift_00236350(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r1 + 0x3cu));
    r1 = (r1) & ~(0x40000000u);
    _cfg_wr32((r4 + 0x3cu), r1);
    r2 = _cfg_rd8((r0 + 0x5bu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x8u); }
    if (Z) { r1 = (r1) & ~(0x8u); }
    _cfg_wr32((r4 + 0x3cu), r1);
    r1 = _cfg_rd8((r0 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r4 + 0x3cu));
    if (!Z) { r1 = (r1) | (0x10u); }
    if (Z) { r1 = (r1) & ~(0x10u); }
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd8((r0 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r1) | (0x4u); }
    if (Z) { r0 = (r1) & ~(0x4u); }
    _cfg_wr32((r4 + 0x3cu), r0);
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = 0x8u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00236400; }
    r1 = (r1) & ~(0x600u);
    _cfg_wr32((r4 + 0x3cu), r1);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = (r4) + (0x30u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00236400; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00236400; }
    r1 = (r1) | (0x400u);
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd32(r0);
    r2 = r4;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = (r1) | (0x200u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r0); }
L_00236400:;
    r0 = r4;
    r0 = __h18_call_002364b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00236454(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_00236420(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0024504c, 208)
extern "C" u32 __h18_lift_0024504c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024504c");
extern "C" u32 __h18_lift_0024504c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    r1 = r0;
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r1) { case 8u: goto L_00245070; case 9u: goto L_00245070; case 10u: goto L_00245070; case 11u: goto L_00245070; case 12u: goto L_00245070; case 13u: goto L_00245070; case 14u: goto L_00245070; case 15u: goto L_00245070; case 16u: goto L_00245070; default: break; } }
L_00245070:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00297850, 208)
extern "C" u32 __h18_lift_00297850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297850");
extern "C" u32 __h18_lift_00297850(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0xeu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297874; }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00254890(r0, r1, r2, r3);
L_00297874:;
    r0 = 0xfu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00297894; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00254890(r0, r1, r2, r3);
L_00297894:;
    r0 = 0xdu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002978b4; }
    r1 = 0x3u;
    r0 = r4;
    r0 = __h18_call_00254890(r0, r1, r2, r3);
L_002978b4:;
    r0 = 0xcu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002978d4; }
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00254890(r0, r1, r2, r3);
L_002978d4:;
    r0 = 0x2u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029790c; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x4u;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x24u), r0);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { _cfg_wr32((r4 + 0x24u), r0); }
    r0 = r4;
    r0 = __h18_call_00254890(r0, r1, r2, r3);
L_0029790c:;
    /* nop/hint */
    r0 = __h18_call_002a0de8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_00297920(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ec1b8, 208)
extern "C" u32 ui_func_002ec1b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    sp = (sp) - (0x8u);
    r4 = r0;
    r5 = _cfg_rd32((sp + 0x20u));
    r6 = r1;
    r7 = r2;
    r8 = r3;
    r0 = script_vm_func_002bef14(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r4);
    r0 = ui_func_002bf710(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x6fu;
    _cfg_wr32((sp + 0x4u), r0);
    r5 = (r1) + (r6);
    r4 = (r2) + (r7);
    r3 = r5;
    _cfg_wr32(sp, r4);
    if (Z) { goto L_002ec264; }
    r2 = 0x8u;
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = func_002bf558(r0, r1, r2, r3);
L_002ec218:;
    r0 = 0xb4ff8200u;
    r0 = func_002be4dc(r0, r1, r2, r3);
    r1 = 0x53u;
    r0 = 0x39u;
    r0 = camp_func_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x71u;
    r2 = (r1) + (r4);
    r1 = (r0) + (r5);
    r0 = r8;
    r0 = ui_func_00210c0c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_002bef14(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    s[0] = 0x3f800000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return ui_func_002bf710(r0, r1, r2, r3);
L_002ec264:;
    r2 = 0x7u;
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = func_002bf558(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002ec218;
    return r0;
}

// DECOMP_FUNC(0x00309650, 208)
extern "C" __attribute__((naked)) void func_00309650() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0xb747, 0xebfe, 0x00a4, 0xe59f\n"
        ".hword 0x10a4, 0xe59f, 0x20a4, 0xe59f\n"
        ".hword 0x3c0f, 0xe3c4, 0x0000, 0xe590\n"
        ".hword 0xc0a0, 0xe59f, 0x2000, 0xe592\n"
        ".hword 0x00a0, 0xe280, 0x1000, 0xe791\n"
        ".hword 0x0101, 0xe080, 0x0a01, 0xe280\n"
        ".hword 0x11f4, 0xe590, 0x0080, 0xe59f\n"
        ".hword 0x1003, 0xe181, 0x3000, 0xe590\n"
        ".hword 0x1103, 0xe782, 0x1000, 0xe590\n"
        ".hword 0x1101, 0xe082, 0xc004, 0xe581\n"
        ".hword 0x1000, 0xe590, 0x3002, 0xe281\n"
        ".hword 0x1070, 0xe204, 0x3000, 0xe580\n"
        ".hword 0x1221, 0xe1b0, 0x0001, 0x1351\n"
        ".hword 0x0003, 0x0a00, 0x0006, 0xe351\n"
        ".hword 0x0007, 0x1351, 0x1002, 0x03a0\n"
        ".hword 0x1003, 0x13a0, 0xc040, 0xe59f\n"
        ".hword 0x1c01, 0xe1a0, 0x1103, 0xe782\n"
        ".hword 0x1000, 0xe590, 0x1101, 0xe082\n"
        ".hword 0xc004, 0xe581, 0x1000, 0xe590\n"
        ".hword 0x1002, 0xe281, 0x1000, 0xe580\n"
        ".hword 0xb715, 0xebfe, 0x4010, 0xe8bd\n"
        ".hword 0x0001, 0xe3a0, 0xfd53, 0xeafc\n"
        ".hword 0xea00, 0x0044, 0x11ec, 0x0000\n"
        ".hword 0x29e0, 0x0047, 0x29e4, 0x0047\n"
        ".hword 0x0107, 0x000f, 0x0126, 0x0008\n"
    );
}

// DECOMP_FUNC(0x00119ff4, 212)
extern "C" u32 battle_func_00119ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[308];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 308));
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
    r8 = r0;
    r10 = r1;
    r11 = r2;
    r0 = 0x43dfc0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4u);
    r6 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r9 = 0x0u; }
    if (!Z) { r4 = 0x1u; }
    if (Z) { goto L_0011a080; }
L_0011a02c:;
    r5 = (r6) + ((r4 << 2u));
    r7 = (r5) + (0x630u);
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0011a070; }
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = ui_func_002b74b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0011a070; }
    r0 = _cfg_rd32((r5 + 0x630u));
    r0 = ui_func_00126084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0011a090; }
L_0011a070:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0011a02c; }
L_0011a07c:;
    r0 = r9;
L_0011a080:;
    sp = (sp) + (0x4u);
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
L_0011a090:;
    r0 = (r6) + ((r4 << 2u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x630u));
    r0 = ui_func_00126094(r0, r1, r2, r3);
    _cfg_wr32(sp, s[16]);
    r0 = _cfg_rd32(r7);
    r3 = _cfg_rd32((sp + 0x18u));
    r2 = r11;
    r1 = r10;
    r0 = ui_func_002aed6c(r0, r1, r2, r3);
    r9 = 0x1u;
    /* nop */
    goto L_0011a07c;
    return r0;
}

// DECOMP_FUNC(0x0012a1b8, 212)
extern "C" u32 engine_func_0012a1b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x4c644cu;
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0012a1f0; }
    r3 = 0x44e3b0u;
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0012a1fc; }
L_0012a1f0:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c3a24(r0, r1, r2, r3);
L_0012a1fc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x10u)); }
    r12 = 0x0u;
    if (Z) { goto L_0012a244; }
L_0012a20c:;
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012a25c; }
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r3 + 0x4u), r4); }
    if (!Z) { _cfg_wr32((r1 + 0x4u), r4); }
    _cfg_wr32(r0, r4);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c3a24(r0, r1, r2, r3);
L_0012a244:;
    _cfg_wr32((r3 + 0x4u), r4);
    _cfg_wr32((r3 + 0x8u), r4);
    r0 = r5;
    _cfg_wr32(r4, r12);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c3a24(r0, r1, r2, r3);
L_0012a25c:;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012a20c; }
    r0 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r0 + 0x4u), r4);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = r5;
    _cfg_wr32((r3 + 0x8u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001e2878, 212)
extern "C" u32 __h18_lift_001e2878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e2878");
extern "C" u32 __h18_lift_001e2878(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    (void)_cfg_sub_f(r2, 0x15u, N, Z, C, V);
    r0 = 0x0u;
    if (!C) { switch (r2) { case 0u: goto L_001e28e0; case 1u: goto L_001e28e0; case 2u: goto L_001e28e8; case 3u: goto L_001e28f0; case 4u: goto L_001e28fc; case 5u: goto L_001e2904; case 6u: goto L_001e28fc; case 7u: goto L_001e290c; case 8u: goto L_001e2918; case 9u: goto L_001e290c; case 10u: goto L_001e2924; case 11u: goto L_001e28e0; case 12u: goto L_001e28e8; case 13u: goto L_001e28f0; case 14u: goto L_001e28fc; case 15u: goto L_001e2904; case 16u: goto L_001e28fc; case 17u: goto L_001e290c; case 18u: goto L_001e2918; case 19u: goto L_001e290c; case 20u: goto L_001e2924; default: break; } }
    goto L_001e292c;
L_001e28e0:;
    r0 = 0x1000242u;
    goto L_001e2928;
L_001e28e8:;
    r0 = 0xfefffdbbu;
    goto L_001e2910;
L_001e28f0:;
    r0 = (r1) + (0x1000000u);
    r0 = (r0) + (0x248u);
    goto L_001e292c;
L_001e28fc:;
    r0 = 0x100024bu;
    goto L_001e2928;
L_001e2904:;
    r0 = 0x100024eu;
    goto L_001e2928;
L_001e290c:;
    r0 = 0xfefffdafu;
L_001e2910:;
    r0 = (r1) - (r0);
    goto L_001e292c;
L_001e2918:;
    r0 = (r1) + (0x1000000u);
    r0 = (r0) + (0x254u);
    goto L_001e292c;
L_001e2924:;
    r0 = 0x1000257u;
L_001e2928:;
    r0 = (r0) + (r1);
L_001e292c:;
    /* nop/hint */
    return __h18_call_002920e4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00225750, 212)
extern "C" __attribute__((naked)) void func_00225750() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x6002, 0xe1a0\n"
        ".hword 0x7000, 0xe3a0, 0x2018, 0xe591\n"
        ".hword 0x1004, 0xe590, 0x30c8, 0xe5b1\n"
        ".hword 0x0000, 0xe353, 0x1003, 0x1081\n"
        ".hword 0x1007, 0x01a0, 0x2102, 0xe7b1\n"
        ".hword 0x0000, 0xe352, 0x4001, 0x1082\n"
        ".hword 0x4007, 0x01a0, 0x102c, 0xe594\n"
        ".hword 0x0001, 0xe351, 0x0008, 0x0a00\n"
        ".hword 0x101c, 0xe5b4, 0x2006, 0xe1a0\n"
        ".hword 0x0000, 0xe351, 0x7004, 0x1081\n"
        ".hword 0x1000, 0xe590, 0x0004, 0xe287\n"
        ".hword 0x108c, 0xe281, 0x00b0, 0xeb00\n"
        ".hword 0x81f0, 0xe8bd, 0x2030, 0xe594\n"
        ".hword 0x1030, 0xe284, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x1002, 0x1081\n"
        ".hword 0x1007, 0x01a0, 0x0220, 0xe590\n"
        ".hword 0x2000, 0xe591, 0x0000, 0xe352\n"
        ".hword 0x1002, 0x1081, 0x1007, 0x01a0\n"
        ".hword 0x2004, 0xe5b1, 0x0000, 0xe352\n"
        ".hword 0x1002, 0x1081, 0x1007, 0x01a0\n"
        ".hword 0x5000, 0xe591, 0x1000, 0xe590\n"
        ".hword 0x101c, 0xe591, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe590, 0x1085, 0xe085\n"
        ".hword 0x2006, 0xe1a0, 0x1201, 0xe080\n"
        ".hword 0x001c, 0xe5b4, 0x0000, 0xe350\n"
        ".hword 0x7004, 0x1080, 0x0004, 0xe287\n"
        ".hword 0xffe1, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x002466dc, 212)
extern "C" u32 __h18_lift_002466dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002466dc");
extern "C" u32 __h18_lift_002466dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = _cfg_rd16(r0);
    r4 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00246770; case 1u: goto L_0024672c; case 2u: goto L_00246744; case 3u: goto L_00246744; case 4u: goto L_00246744; case 5u: goto L_00246744; case 6u: goto L_00246744; case 7u: goto L_00246744; case 8u: goto L_00246744; case 9u: goto L_00246770; case 10u: goto L_0024675c; default: break; } }
    goto L_00246770;
L_0024672c:;
    r0 = r6;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r0 + 0x7cu)); }
    if (!Z) { goto L_00246770; }
    goto L_002467a0;
L_00246744:;
    r0 = r6;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r0 + 0xa0u)); }
    if (!Z) { goto L_00246770; }
    goto L_002467a0;
L_0024675c:;
    r0 = r6;
    r0 = __h18_call_0022e58c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r0 + 0x2cu)); }
    if (Z) { goto L_002467a0; }
L_00246770:;
    r0 = _cfg_rd16((r5 + 0x2u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00246798; }
    r0 = (((r0 << 22u)) >= 32u ? 0u : ((r0) << (((r0 << 22u)) & 31u)));
    r1 = 0x51eb851fu;
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
    r0 = (r0) * (r4);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r4 = (r1) - (_cfg_asr32(r0, 31u));
L_00246798:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002467a0:;
    r4 = 0x5f5e0ffu;
    goto L_00246770;
    return r0;
}

// DECOMP_FUNC(0x002509d8, 212)
extern "C" u32 script_vm_func_002509d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x43dd50u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32(r0);
    r0 = (0x2509f0u) + (0x94u);
    r0 = script_vm_func_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5e4u), r0);
    r0 = 0x0u;
    r0 = AsdText_func_002bda1c(r0, r1, r2, r3);
    r6 = 0x320202ffu;
    _cfg_wr32((r4 + 0x5d4u), r0);
    r1 = r6;
    r0 = script_vm_func_002bda10(r0, r1, r2, r3);
    s[16] = 0x0u;
    r5 = 0x646464ffu;
    r0 = _cfg_rd32((r4 + 0x5d4u));
    s[0] = s[16];
    r2 = r5;
    r1 = 0x0u;
    r0 = ui_func_002bda00(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = AsdText_func_002bda1c(r0, r1, r2, r3);
    r1 = (r6) | (_cfg_asr32(r5, 1u));
    _cfg_wr32((r4 + 0x5d8u), r0);
    r0 = script_vm_func_002bda10(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x5d8u));
    r2 = r5;
    r1 = 0x0u;
    r0 = ui_func_002bda00(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = AsdText_func_002bda1c(r0, r1, r2, r3);
    r1 = r6;
    _cfg_wr32((r4 + 0x5dcu), r0);
    r0 = script_vm_func_002bda10(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5dcu));
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return ui_func_002bda00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0027ec98, 212)
extern "C" u32 engine_func_0027ec98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    sp = (sp) - (0xcu);
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32(r0);
    r6 = r1;
    r7 = r2;
    r0 = (r0) | (0x40u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x41cu));
    r8 = r3;
    r5 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ecdc; }
    r0 = script_vm_func_002a7b50(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_0027ecdc:;
    r0 = 0x0u;
    r0 = AsdText_func_002bda1c(r0, r1, r2, r3);
    r1 = 0x320202ffu;
    _cfg_wr32((r4 + 0x41cu), r0);
    r0 = script_vm_func_002bda10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0x646464ffu;
    s[0] = 0x0u;
    r1 = 0x0u;
    r0 = ui_func_002bda00(r0, r1, r2, r3);
    r9 = 0x432fc8u;
    r1 = (~(0x0u));
    r0 = _cfg_rd32(r9);
    r0 = engine_func_00234920(r0, r1, r2, r3);
    r1 = 0x3u;
    r2 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = 0x0u;
    r0 = _cfg_rd32(r5);
    r2 = (~(0x0u));
    r0 = script_vm_func_00296d8c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = r6;
    r0 = engine_func_00234920(r0, r1, r2, r3);
    r1 = r0;
    sp = (sp) + (0xcu);
    r3 = r8;
    r2 = r7;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return camp_func_0038adcc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0029dc00, 212)
extern "C" __attribute__((naked)) void camp_func_0029dc00() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x6b01, 0xe280\n"
        ".hword 0x4000, 0xe1a0, 0xde61, 0xe24d\n"
        ".hword 0x6f6a, 0xe286, 0x0020, 0xe280\n"
        ".hword 0x56e0, 0xebfe, 0x0280, 0xe086\n"
        ".hword 0x15a4, 0xe5d4, 0x00b4, 0xe1d0\n"
        ".hword 0x7c05, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x5070, 0xe6bf, 0x0012, 0x0a00\n"
        ".hword 0x0020, 0xe284, 0x56d7, 0xebfe\n"
        ".hword 0x0280, 0xe086, 0x10a5, 0xe5d7\n"
        ".hword 0x00b4, 0xe1d0, 0x0001, 0xe351\n"
        ".hword 0x4070, 0xe6bf, 0x0015, 0x0a00\n"
        ".hword 0x500d, 0xe1a0, 0x0074, 0xe6ff\n"
        ".hword 0x1005, 0xe1a0, 0xff69, 0xebff\n"
        ".hword 0x2074, 0xe6ff, 0x3005, 0xe1a0\n"
        ".hword 0x1001, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x0015, 0xeb00, 0xde61, 0xe28d\n"
        ".hword 0x81f0, 0xe8bd, 0x400d, 0xe1a0\n"
        ".hword 0x0075, 0xe6ff, 0x1004, 0xe1a0\n"
        ".hword 0xff5e, 0xebff, 0x2075, 0xe6ff\n"
        ".hword 0x3004, 0xe1a0, 0x1001, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x000a, 0xeb00\n"
        ".hword 0xde61, 0xe28d, 0x81f0, 0xe8bd\n"
        ".hword 0x0074, 0xe6ff, 0x4ada, 0xeb00\n"
        ".hword 0xde61, 0xe28d, 0x2074, 0xe6ff\n"
        ".hword 0x41f0, 0xe8bd, 0x3000, 0xe1a0\n"
        ".hword 0x1001, 0xe3a0, 0x0000, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x0029ee60, 212)
extern "C" __attribute__((naked)) void camp_func_0029ee60() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x084f, 0xeb00, 0x000e, 0xe354\n"
        ".hword 0x001c, 0xe280, 0xf104, 0x379f\n"
        ".hword 0x002b, 0xea00, 0xeeb4, 0x0029\n"
        ".hword 0xeee0, 0x0029, 0xeef0, 0x0029\n"
        ".hword 0xef00, 0x0029, 0xef10, 0x0029\n"
        ".hword 0xef20, 0x0029, 0xef2c, 0x0029\n"
        ".hword 0xef2c, 0x0029, 0xef2c, 0x0029\n"
        ".hword 0xef2c, 0x0029, 0xef2c, 0x0029\n"
        ".hword 0xef2c, 0x0029, 0xef2c, 0x0029\n"
        ".hword 0xeec4, 0x0029, 0x00f0, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0x0003, 0xaa00\n"
        ".hword 0x0019, 0xea00, 0x00f2, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0x0016, 0xba00\n"
        ".hword 0xf000, 0xe320, 0x26c2, 0xeb00\n"
        ".hword 0x04b6, 0xe1d0, 0x8010, 0xe8bd\n"
        ".hword 0x00ba, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xfffb, 0x1aff, 0x000e, 0xea00\n"
        ".hword 0x00f8, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xfff7, 0xcaff, 0x000a, 0xea00\n"
        ".hword 0x00bc, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xfff3, 0x1aff, 0x0006, 0xea00\n"
        ".hword 0x01d5, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xffef, 0xaaff, 0x0002, 0xea00\n"
        ".hword 0x00fe, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xffeb, 0xaaff, 0x0000, 0xe3e0\n"
        ".hword 0x8010, 0xe8bd\n"
    );
}

// DECOMP_FUNC(0x0034d840, 212)
extern "C" __attribute__((naked)) void script_vm_func_0034d840() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x7000, 0xe1a0\n"
        ".hword 0x9000, 0xe3a0, 0x00bc, 0xe59f\n"
        ".hword 0x4009, 0xe1a0, 0x0201, 0xe887\n"
        ".hword 0x5104, 0xe087, 0x600c, 0xe285\n"
        ".hword 0x800c, 0xe595, 0x0000, 0xe358\n"
        ".hword 0x0009, 0x0a00, 0x0000, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x0008, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x200c, 0xe591\n"
        ".hword 0x1008, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x9000, 0xe586, 0x8018, 0xe595\n"
        ".hword 0x6018, 0xe285, 0x0000, 0xe358\n"
        ".hword 0x0009, 0x0a00, 0x0000, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x0008, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x200c, 0xe591\n"
        ".hword 0x1008, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x9000, 0xe586, 0x4001, 0xe284\n"
        ".hword 0x0003, 0xe354, 0x900c, 0xe585\n"
        ".hword 0xffde, 0xbaff, 0x0008, 0xe597\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x686c, 0xebfd, 0x9008, 0xe587\n"
        ".hword 0x0024, 0xe597, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x0a00, 0xda97, 0xebfd\n"
        ".hword 0x9024, 0xe587, 0x0007, 0xe1a0\n"
        ".hword 0x47f0, 0xe8bd, 0x9303, 0xeafd\n"
        ".hword 0x0618, 0x0042\n"
    );
}

// DECOMP_FUNC(0x0010c1fc, 216)
extern "C" u32 __h18_lift_0010c1fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c1fc");
extern "C" u32 __h18_lift_0010c1fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4e3154u;
    r0 = (r5) + (0x8u);
    r6 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0010c264; }
L_0010c220:;
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0010c294; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c264; }
L_0010c230:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_0010c2c0; }
    r0 = _cfg_rd32((r4 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c2a4; }
    r1 = _cfg_rd32((r4 + 0x70u));
    _cfg_wr32((r0 + 0x70u), r1);
    r2 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x74u), r0); }
L_0010c258:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x4u), r0);
L_0010c264:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bd620(r0, r1, r2, r3); }
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0010c294:;
    r1 = _cfg_rd32((r1 + 0x70u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010c220; }
    goto L_0010c264;
L_0010c2a4:;
    r0 = _cfg_rd32((r4 + 0x70u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x74u), r1); }
    if (!Z) { _cfg_wr32(r5, r0); }
    if (Z) { _cfg_wr32(r5, r1); }
    goto L_0010c258;
L_0010c2c0:;
    r0 = _cfg_rd32((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010c230; }
    goto L_0010c258;
    return r0;
}

// DECOMP_FUNC(0x0016ddc8, 216)
extern "C" __attribute__((naked)) void func_0016ddc8() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0199, 0xeb00\n"
        ".hword 0x4f45, 0xe24f, 0x4006, 0xe7d4\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x4004, 0xe52d, 0x5059, 0xe280\n"
        ".hword 0x0001, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x004a, 0x0a00, 0x009b, 0x1a00\n"
        ".hword 0xb008, 0xe28b, 0x505b, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x0043, 0x0a00\n"
        ".hword 0x0094, 0x1a00, 0xba02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x5069, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0004, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x003b, 0x0a00\n"
        ".hword 0x008c, 0x1a00, 0xb008, 0xe28b\n"
        ".hword 0x506b, 0xe280, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x0034, 0x0a00, 0x0085, 0x1a00\n"
        ".hword 0xba02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x004b, 0xea00\n"
        ".hword 0x0f00, 0x0104, 0x0208, 0x030c\n"
        ".hword 0x0a05, 0x070d, 0x0b0e, 0x091f\n"
        ".hword 0x1006, 0x1e3f, 0x1d17, 0x1c1b\n"
        ".hword 0x1813, 0x121a, 0x1411, 0x2015\n"
        ".hword 0x162f, 0x3719, 0x3e3d, 0x3c3b\n"
        ".hword 0x3533, 0x2421, 0x2822, 0x2c23\n"
        ".hword 0x2730, 0x252d, 0x2b3a, 0x2a2e\n"
        ".hword 0x3431, 0x3238, 0x2629, 0x3639\n"
    );
}

// DECOMP_FUNC(0x001743c8, 216)
extern "C" __attribute__((naked)) void func_001743c8() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0199, 0xeb00\n"
        ".hword 0x4f45, 0xe24f, 0x4006, 0xe7d4\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x4004, 0xe52d, 0x5059, 0xe280\n"
        ".hword 0x0001, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x004a, 0x0a00, 0x009b, 0x1a00\n"
        ".hword 0xb008, 0xe28b, 0x505b, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x0043, 0x0a00\n"
        ".hword 0x0094, 0x1a00, 0xbb02, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x5069, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0004, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x003b, 0x0a00\n"
        ".hword 0x008c, 0x1a00, 0xb008, 0xe28b\n"
        ".hword 0x506b, 0xe280, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x0034, 0x0a00, 0x0085, 0x1a00\n"
        ".hword 0xbb02, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x004b, 0xea00\n"
        ".hword 0x0f00, 0x0104, 0x0208, 0x030c\n"
        ".hword 0x0a05, 0x070d, 0x0b0e, 0x091f\n"
        ".hword 0x1006, 0x1e3f, 0x1d17, 0x1c1b\n"
        ".hword 0x1813, 0x121a, 0x1411, 0x2015\n"
        ".hword 0x162f, 0x3719, 0x3e3d, 0x3c3b\n"
        ".hword 0x3533, 0x2421, 0x2822, 0x2c23\n"
        ".hword 0x2730, 0x252d, 0x2b3a, 0x2a2e\n"
        ".hword 0x3431, 0x3238, 0x2629, 0x3639\n"
    );
}

// DECOMP_FUNC(0x0017a9c8, 216)
extern "C" __attribute__((naked)) void func_0017a9c8() {
    asm volatile(
        ".arm\n"
        ".hword 0x5010, 0xe92d, 0x0199, 0xeb00\n"
        ".hword 0x4f45, 0xe24f, 0x4006, 0xe7d4\n"
        ".hword 0xa00c, 0xe590, 0xb00a, 0xe08b\n"
        ".hword 0x4004, 0xe52d, 0x5059, 0xe280\n"
        ".hword 0x0001, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x004a, 0x0a00, 0x009b, 0x1a00\n"
        ".hword 0xb008, 0xe28b, 0x505b, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0002, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x0043, 0x0a00\n"
        ".hword 0x0094, 0x1a00, 0xba01, 0xe28b\n"
        ".hword 0xb008, 0xe24b, 0x5069, 0xe280\n"
        ".hword 0x4000, 0xe59d, 0x0004, 0xe314\n"
        ".hword 0xe004, 0xe28f, 0x003b, 0x0a00\n"
        ".hword 0x008c, 0x1a00, 0xb008, 0xe28b\n"
        ".hword 0x506b, 0xe280, 0x4000, 0xe59d\n"
        ".hword 0x0008, 0xe314, 0xe004, 0xe28f\n"
        ".hword 0x0034, 0x0a00, 0x0085, 0x1a00\n"
        ".hword 0xba01, 0xe24b, 0xb008, 0xe24b\n"
        ".hword 0xb00a, 0xe04b, 0x004b, 0xea00\n"
        ".hword 0x0f00, 0x0104, 0x0208, 0x030c\n"
        ".hword 0x0a05, 0x070d, 0x0b0e, 0x091f\n"
        ".hword 0x1006, 0x1e3f, 0x1d17, 0x1c1b\n"
        ".hword 0x1813, 0x121a, 0x1411, 0x2015\n"
        ".hword 0x162f, 0x3719, 0x3e3d, 0x3c3b\n"
        ".hword 0x3533, 0x2421, 0x2822, 0x2c23\n"
        ".hword 0x2730, 0x252d, 0x2b3a, 0x2a2e\n"
        ".hword 0x3431, 0x3238, 0x2629, 0x3639\n"
    );
}

// DECOMP_FUNC(0x001f7104, 216)
extern "C" __attribute__((naked)) void engine_func_001f7104() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0038, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x000e, 0x0a00, 0x004c, 0xe595\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x6008, 0x1590, 0x6000, 0x0595\n"
        ".hword 0x0000, 0xe356, 0x0005, 0x9a00\n"
        ".hword 0x0034, 0xe595, 0x0104, 0xe790\n"
        ".hword 0x2ce8, 0xeb03, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe156, 0xfff9, 0x8aff\n"
        ".hword 0x0038, 0xe595, 0x3482, 0xeb03\n"
        ".hword 0x0040, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x000e, 0x0a00, 0x004c, 0xe595\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x6008, 0x1590, 0x6000, 0x0595\n"
        ".hword 0x0000, 0xe356, 0x0005, 0x9a00\n"
        ".hword 0x003c, 0xe595, 0x0104, 0xe790\n"
        ".hword 0x2ca9, 0xeb03, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe156, 0xfff9, 0x8aff\n"
        ".hword 0x0040, 0xe595, 0x3470, 0xeb03\n"
        ".hword 0x0044, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x8079, 0x1b01, 0x0048, 0xe595\n"
        ".hword 0x0000, 0xe350, 0x8061, 0x1b01\n"
        ".hword 0x000e, 0xe5d5, 0x0001, 0xe310\n"
        ".hword 0x004c, 0x1595, 0xc8f3, 0x1b01\n"
        ".hword 0x0050, 0xe595, 0x0000, 0xe350\n"
        ".hword 0x8042, 0x1b01, 0x0005, 0xe1a0\n"
        ".hword 0x4070, 0xe8bd, 0x3460, 0xea03\n"
    );
}

// DECOMP_FUNC(0x0022ac9c, 216)
extern "C" u32 __h18_lift_0022ac9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ac9c");
extern "C" u32 __h18_lift_0022ac9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!C) { switch (r0) { case 8u: goto L_0022aca4; case 10u: goto L_0022aca4; default: break; } }
L_0022aca4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023f440, 216)
extern "C" __attribute__((naked)) void engine_func_0023f440() {
    asm volatile(
        ".arm\n"
        ".hword 0x1101, 0xe081, 0x4070, 0xe92d\n"
        ".hword 0x5201, 0xe080, 0x6002, 0xe1a0\n"
        ".hword 0x1018, 0xe595, 0x4010, 0xe285\n"
        ".hword 0x31b4, 0xe1c5, 0x0000, 0xe351\n"
        ".hword 0x001c, 0x0a00, 0x1002, 0xe1a0\n"
        ".hword 0x0010, 0xe284, 0xace0, 0xeb01\n"
        ".hword 0x0000, 0xe350, 0x0023, 0x0a00\n"
        ".hword 0x1018, 0xe595, 0x0010, 0xe285\n"
        ".hword 0x0000, 0xe351, 0x000e, 0x0a00\n"
        ".hword 0x1002, 0xe3a0, 0x1000, 0xe580\n"
        ".hword 0x1008, 0xe590, 0x2000, 0xe3a0\n"
        ".hword 0x3000, 0xe591, 0x3002, 0xe383\n"
        ".hword 0x3000, 0xe581, 0x1008, 0xe591\n"
        ".hword 0x102c, 0xe591, 0x21f6, 0xe5c1\n"
        ".hword 0x0008, 0xe590, 0x1008, 0xe590\n"
        ".hword 0x100c, 0xe591, 0x0000, 0xe351\n"
        ".hword 0x4d8c, 0xabfc, 0x1006, 0xe1a0\n"
        ".hword 0x0010, 0xe284, 0x4070, 0xe8bd\n"
        ".hword 0x2040, 0xe3a0, 0x8da1, 0xea00\n"
        ".hword 0x1004, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x0009, 0x1a00, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x2001, 0xe3a0, 0x100c, 0xe284\n"
        ".hword 0x0006, 0xe1a0, 0x6080, 0xeb01\n"
        ".hword 0x0004, 0xe3a0, 0x0000, 0xe584\n"
        ".hword 0x8070, 0xe8bd, 0x0005, 0xe3a0\n"
        ".hword 0x0000, 0xe584, 0xffea, 0xeaff\n"
    );
}

// DECOMP_FUNC(0x002ba520, 216)
extern "C" u32 __h18_lift_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520");
extern "C" u32 __h18_lift_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    u32 s[32] = {};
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
    r4 = r0;
    r6 = r1;
    r5 = r2;
    r7 = r3;
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    _cfg_wr32(sp + 16u, s[4]); _cfg_wr32(sp + 20u, s[5]);
    _cfg_wr32(sp + 24u, s[6]); _cfg_wr32(sp + 28u, s[7]);
    _cfg_wr32(sp + 32u, s[8]); _cfg_wr32(sp + 36u, s[9]);
    _cfg_wr32(sp + 40u, s[10]); _cfg_wr32(sp + 44u, s[11]);
    _cfg_wr32(sp + 48u, s[12]); _cfg_wr32(sp + 52u, s[13]);
    _cfg_wr32(sp + 56u, s[14]); _cfg_wr32(sp + 60u, s[15]);
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    r0 = (sp) + (0xa8u);
    s[29] = s[0];
    s[31] = s[2];
    s[16] = s[3];
    s[17] = s[4];
    s[18] = s[5];
    s[19] = s[6];
    s[26] = s[7];
    s[27] = s[8];
    s[30] = s[9];
    s[28] = s[12];
    s[20] = s[13];
    s[21] = s[15];
    { u32 _b = r0;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    s[25] = _cfg_rd32(_b + 12u);
    }
    r0 = 0x1u;
    r0 = __h18_call_002b03b8(r0, r1, r2, r3);
    s[0] = s[29];
    s[2] = s[31];
    s[3] = s[28];
    s[4] = s[20];
    s[1] = _cfg_rd32((sp + 0x44u));
    r0 = r4;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[0] = s[16]; s[1] = s[17];
    s[2] = s[18];
    s[4] = s[21];
    s[3] = _cfg_rd32((sp + 0x78u));
    r0 = r6;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[0] = s[19];
    s[1] = s[26];
    s[2] = s[27];
    s[3] = s[22];
    s[4] = s[23];
    r0 = r5;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    r1 = (sp) + (0x68u);
    s[0] = s[30];
    s[3] = s[24];
    s[4] = s[25];
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = r7;
    r0 = __h18_call_002b0208(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
    sp = (sp) + (0x50u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b80d4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ac020, 216)
extern "C" u32 camp_func_003ac020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = camp_func_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac050; }
    r0 = camp_func_0029e41c(r0, r1, r2, r3);
    r0 = 0x3eu;
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003ac04c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003ac050:;
    /* nop */
    r0 = camp_func_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003ac04c; }
    r0 = 0x5a8u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac04c; }
    r0 = camp_func_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    r2 = (r1) & (0x7fu);
    (void)_cfg_sub_f(r2, 0xbu, N, Z, C, V);
    if (Z) { r1 = 0x1cu; }
    if (Z) { goto L_003ac0d4; }
    if (!Z && (N == V)) { goto L_003ac0ac; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x1au; }
    if (Z) { goto L_003ac0d4; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { r1 = 0x18u; }
    if (Z) { goto L_003ac0d4; }
    goto L_003ac0c4;
L_003ac0ac:;
    (void)_cfg_sub_f(r2, 0xfu, N, Z, C, V);
    if (Z) { r1 = 0x1eu; }
    if (Z) { goto L_003ac0d4; }
    (void)_cfg_sub_f(r2, 0x11u, N, Z, C, V);
    if (Z) { r1 = 0x20u; }
    if (Z) { goto L_003ac0d4; }
L_003ac0c4:;
    r2 = (r1) & ~(0x7fu);
    r2 = (r2) | (0xbu);
    r1 = 0x1cu;
    _cfg_wr8(r0, r2);
L_003ac0d4:;
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r0 = (r1) + (0x1u); }
    if (!Z) { r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    r0 = (r4) + (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0x1a8u);
    return unite_func_0022e290(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013348c, 220)
extern "C" u32 battle_func_0013348c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r1 = 0x40000u;
    _cfg_wr32(r0, r1);
    r2 = 0x40b510u;
    r3 = _cfg_rd32(r0);
    r12 = 0x0u;
    r1 = 0x1u;
L_001334a8:;
    r5 = _cfg_rd32((r2 + (r1 << 2u)));
    r4 = (r2) + ((r1 << 2u));
    r1 = (r1) + (0x2u);
    r3 = (r3) | (r5);
    _cfg_wr32(r0, r3);
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    r3 = (r3) | (r4);
    _cfg_wr32(r0, r3);
    if (N != V) { goto L_001334a8; }
    r6 = 0x4655c4u;
    r2 = 0x1010000u;
    r1 = 0x1f40u;
    r3 = 0xff00ff10u;
    _cfg_wr32(r6, r2);
    r2 = 0x4655c8u;
    r0 = 0x3u;
    r4 = (~(0xff000000u));
    r5 = 0x3000000u;
    _cfg_wr32(r2, r1);
    r1 = 0x4655ccu;
    _cfg_wr32(r1, r3);
    r1 = 0x4655dcu;
    _cfg_wr32(r1, r0);
    r1 = 0x4655e0u;
    _cfg_wr32(r1, r4);
    r1 = 0x4655d0u;
    _cfg_wr32(r1, r12);
    r1 = 0x4655d4u;
    _cfg_wr32(r1, r0);
    r0 = 0x4655d8u;
    _cfg_wr32(r0, r12);
    r0 = 0x4655e4u;
    _cfg_wr32(r0, r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_00141a1c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001409d4, 220)
extern "C" __attribute__((naked)) void engine_func_001409d4() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x6000, 0xe1a0\n"
        ".hword 0x7001, 0xe1b0, 0x0017, 0x0a00\n"
        ".hword 0x4246, 0xeb00, 0x8000, 0xe1a0\n"
        ".hword 0x9000, 0xe3a0, 0x0004, 0xe596\n"
        ".hword 0x0007, 0xe150, 0x0023, 0xda00\n"
        ".hword 0x500c, 0xe596, 0x0000, 0xe358\n"
        ".hword 0x9014, 0x15c5, 0x0014, 0xe5d5\n"
        ".hword 0x0000, 0xe350, 0x400c, 0x1285\n"
        ".hword 0x0012, 0x0a00, 0x000c, 0xe595\n"
        ".hword 0x0000, 0xe154, 0x000f, 0x0a00\n"
        ".hword 0x4004, 0xe594, 0x3010, 0xe594\n"
        ".hword 0x0000, 0xe353, 0xfff8, 0x0aff\n"
        ".hword 0x2014, 0xe594, 0x00d8, 0xe1c4\n"
        ".hword 0xff33, 0xe12f, 0xfff4, 0xeaff\n"
        ".hword 0xf000, 0xe320, 0xae9a, 0xeb05\n"
        ".hword 0x0000, 0xe596, 0x1003, 0xe3a0\n"
        ".hword 0x3d57, 0xeb00, 0x0006, 0xe1a0\n"
        ".hword 0x47f0, 0xe8bd, 0xae71, 0xea05\n"
        ".hword 0x100c, 0xe595, 0x200c, 0xe285\n"
        ".hword 0x0008, 0xe285, 0xb045, 0xeb05\n"
        ".hword 0x1005, 0xe1a0, 0x0004, 0xe286\n"
        ".hword 0xdb3e, 0xeb05, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xffd8, 0xeaff\n"
        ".hword 0x0000, 0xe596, 0x1007, 0xe1a0\n"
        ".hword 0x1e67, 0xeb00, 0x00d0, 0xe1c6\n"
        ".hword 0xf000, 0xe320, 0x1e8d, 0xeb00\n"
        ".hword 0x0006, 0xe1a0, 0x47f0, 0xe8bd\n"
        ".hword 0xae5e, 0xea05\n"
    );
}

// DECOMP_FUNC(0x00273de8, 220)
extern "C" u32 script_vm_func_00273de8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = _cfg_rd8((r0 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x447e28u;
    r4 = _cfg_rd32(r0);
    if (Z) { goto L_00273e78; }
    r0 = script_vm_func_002857e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273e40; }
    r0 = script_vm_func_002819f4(r0, r1, r2, r3);
    r0 = script_vm_func_00297c9c(r0, r1, r2, r3);
    r0 = script_vm_func_002857e4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r1 = r0;
    r0 = r2;
    r0 = script_vm_func_0027b8cc(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = engine_func_00284c14(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return script_vm_func_00264900(r0, r1, r2, r3);
L_00273e40:;
    /* nop */
    r0 = script_vm_func_002819f4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00297c9c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = engine_func_00284c14(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00284aa8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return script_vm_func_00264900(r0, r1, r2, r3);
L_00273e78:;
    /* nop */
    r0 = script_vm_func_002819f4(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x2cu));
    r4 = _cfg_rd32((r4 + 0x30u));
    r0 = script_vm_func_00297c9c(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = script_vm_func_0027b8cc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00277e4c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00284aa8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return script_vm_func_00264900(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0033b8a0, 220)
extern "C" u32 func_0033b8a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r0) + (0x400u);
    r4 = r0;
    r1 = 0x376b84u;
    r5 = (r5) + (0x384u);
    r3 = 0x10u;
    r2 = 0x4u;
    r0 = (r0) + (0x1000u);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r1 = 0x376f84u;
    r3 = 0x10u;
    r2 = 0x84u;
    r0 = (r5) + (0x3cu);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r0 = 0x4215d4u;
    r3 = 0x4u;
    r2 = 0x3cu;
    r1 = (r0) + (0x20u);
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x400u);
    r1 = 0x347554u;
    r0 = (r0) + (0x294u);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0x349758u;
    r3 = 0x2u;
    r2 = 0x10u;
    r0 = (r0) + (0x274u);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0x380b8cu;
    r3 = 0x2u;
    r2 = 0x3cu;
    r0 = (r0) + (0x1fcu);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = 0x3408ecu;
    r3 = 0x4u;
    r2 = 0x50u;
    r0 = (r0) + (0xbcu);
    r0 = func_002c68bc(r0, r1, r2, r3);
    r0 = (r4) + (0x244u);
    r0 = func_00377624(r0, r1, r2, r3);
    r0 = (r0) - (0xc0u);
    r0 = func_00378d50(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) - (0x184u);
    return engine_func_0037b750(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00361710, 220)
extern "C" u32 engine_func_00361710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x0u;
    r6 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = 0x66u;
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x10u), r5);
    r0 = 0xfde8u;
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x18u), r5);
    _cfg_wr32((r4 + 0x1cu), r5);
    _cfg_wr16((r4 + 0x20u), r0);
    _cfg_wr16((r4 + 0x22u), r5);
    r0 = (r4) + (0x26u);
    _cfg_wr16((r4 + 0x24u), r5);
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    r1 = 0x82u;
    r0 = (r4) + (0x90u);
    _cfg_wr32((r4 + 0x8cu), r5);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x112u), r5);
    _cfg_wr8((r4 + 0x113u), r6);
    _cfg_wr8((r4 + 0x114u), r5);
    _cfg_wr8((r4 + 0x115u), r6);
    _cfg_wr8((r4 + 0x116u), r5);
    _cfg_wr8((r4 + 0x117u), r6);
    _cfg_wr8((r4 + 0x118u), r5);
    _cfg_wr8((r4 + 0x119u), r5);
    _cfg_wr8((r4 + 0x11au), r5);
    _cfg_wr8((r4 + 0x11bu), r5);
    _cfg_wr8((r4 + 0x11cu), r6);
    _cfg_wr8((r4 + 0x11du), r5);
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x354u), r5);
    _cfg_wr32((r4 + 0x120u), r0);
    r2 = (r4) + (0x12cu);
    _cfg_wr32((r4 + 0x124u), r0);
    _cfg_wr32((r4 + 0x128u), r0);
    r1 = (r4) + (0x100u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr16((r1 + 0x34u), r5);
    _cfg_wr32((r4 + 0x138u), r0);
    _cfg_wr32((r4 + 0x13cu), r0);
    _cfg_wr32((r4 + 0x140u), r0);
    _cfg_wr32((r4 + 0x144u), r0);
    _cfg_wr16((r1 + 0x48u), r5);
    r0 = (r4) + (0x150u);
    _cfg_wr32((r4 + 0x14cu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x202u;
    return engine_func_002c4b30(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010f8dc, 224)
extern "C" u32 __h18_lift_0010f8dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f8dc");
extern "C" u32 __h18_lift_0010f8dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0xe0e01bf2u;
    r0 = (r0 << 20u); _cfg_logic_f(r0, N, Z);
    sp = (sp) - (0x10u);
    if (!Z) { goto L_0010f920; }
    r5 = 0x471b48u;
    r1 = (r5) + (0x0u);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C || Z) { goto L_0010f97c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010f92c; }
    r3 = (r0) | (r4);
    r3 = (r3 << 12u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_0010f92c; }
L_0010f920:;
    r0 = r2;
L_0010f924:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0010f92c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = (r4) - (r0);
    if (!Z) { r1 = (r1) + (r0); }
    r2 = 0x3u;
    r0 = (r2) + (0x10000u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    if (Z) { r1 = 0x0u; }
    r2 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bbb04(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_0010f924; }
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((sp + 0x8u)); }
    if (Z) { _cfg_wr32(r5, r1); }
L_0010f970:;
    _cfg_wr32((r5 + 0x4u), r4);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0010f97c:;
    r6 = 0x0u;
    r2 = 0x1u;
    r3 = (r0) - (r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r1) + (r4);
    r2 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bbb04(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_0010f924; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32(r5, r6); }
    goto L_0010f970;
    return r0;
}

// DECOMP_FUNC(0x001464f8, 224)
extern "C" u32 __h18_lift_001464f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001464f8");
extern "C" u32 __h18_lift_001464f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
L_001464fc:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014651c; }
    r1 = (0x0u) - (r1);
    _cfg_wr32(r0, r1); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001464fc; }
    return r0;
L_0014651c:;
    /* nop/hint */
    r0 = r2;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r4 = r0;
L_00146534:;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00146558; }
    r1 = (r2) - (0x1u);
    _cfg_wr32(r4, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00146534; }
    r5 = 0x471b58u;
    goto L_00146588;
L_00146558:;
    /* nop/hint */
L_0014655c:;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00146580; }
    r1 = (0x0u) - (r2);
    _cfg_wr32(r4, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014655c; }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00146580:;
    /* nop/hint */
    goto L_00146534;
L_00146588:;
    r3 = 0x0u;
    r0 = _cfg_rd32(r5);
    r6 = r3;
    r12 = r3;
    r1 = r4;
    r2 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002a8898(r0, r1, r2, r3);
L_001465a8:;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001465cc; }
    r1 = (0x1u) - (r2);
    _cfg_wr32(r4, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001465a8; }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001465cc:;
    /* nop/hint */
    goto L_00146588;
    return r0;
}

// DECOMP_FUNC(0x002542f8, 224)
extern "C" u32 __h18_lift_002542f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002542f8");
extern "C" u32 __h18_lift_002542f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x900u);
    r0 = _cfg_rd8((r0 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r4 + 0x82u));
    if (Z) { goto L_00254354; }
    r1 = 0x0u;
    r0 = __h18_call_0029923c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254350; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254350; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00288930(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002543cc; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00288918(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002543cc; }
L_00254350:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00254354:;
    /* nop/hint */
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r4 + 0x82u));
    if (Z) { goto L_0025437c; }
    r0 = __h18_call_00288930(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002543cc; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0025437c:;
    r1 = 0x0u;
    r0 = __h18_call_0029923c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00254350; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00254350; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00288930(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002543cc; }
    r0 = _cfg_rd16((r4 + 0x82u));
    r0 = __h18_call_00288918(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00254350; }
L_002543cc:;
    r0 = _cfg_rd16((r4 + 0x82u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002543d8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00287b64, 224)
extern "C" u32 script_vm_func_00287b64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (Z) { return r0; }
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    r5 = 0x0u;
    r6 = 0x446fe8u;
    r7 = _cfg_rd32((r6 + 0x8u));
    r8 = _cfg_rd32((r6 + 0x4u));
    r9 = _cfg_rd32((r6 + 0x1cu));
    r10 = _cfg_rd32((r6 + 0x18u));
    goto L_00287c30;
L_00287b90:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287c30; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { r3 = r9; }
    if (Z) { goto L_00287bbc; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r6 + 0xcu)); }
    if (Z) { r3 = _cfg_rd32((r6 + 0x20u)); }
    if (!Z) { r1 = _cfg_rd32((r6 + 0x10u)); }
    if (!Z) { r3 = _cfg_rd32((r6 + 0x24u)); }
L_00287bbc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r3) + (0x6u); }
    if (!Z && (N == V)) { r3 = (r3) + (0x8u); }
    if (Z || (N != V)) { goto L_00287be8; }
L_00287bcc:;
    r4 = _cfg_rd16s(r2);
    r2 = (r2) + (0xa8u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { _cfg_wr8(r3, r5); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r3) + (0xa8u);
    if (!Z) { goto L_00287bcc; }
L_00287be8:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00287b90; }
    r1 = _cfg_rd32((r6 + 0x14u));
    r3 = 0x493c5cu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r3) + (0x6u); }
    if (!Z && (N == V)) { r3 = (r3) + (0x8u); }
    if (Z || (N != V)) { goto L_00287c28; }
L_00287c0c:;
    r12 = _cfg_rd16s(r2);
    r2 = (r2) + (0xa8u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (Z) { _cfg_wr8(r3, r5); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r3 = (r3) + (0xa8u);
    if (!Z) { goto L_00287c0c; }
L_00287c28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 28u;
    return r0;
L_00287c30:;
    r1 = r8;
    r3 = r10;
    goto L_00287bbc;
    return r0;
}

// DECOMP_FUNC(0x0028cbd0, 224)
extern "C" u32 ui_func_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x528u));
    r1 = _cfg_rd32(r5);
    r7 = r0;
    r6 = 0x0u;
    r0 = _cfg_rd8((r1 + 0x5f4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0028cc6c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0028cc80; }
    r0 = r7;
    r0 = ui_func_0024ae60(r0, r1, r2, r3);
    r5 = r0;
L_0028cc10:;
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x38u); }
    if (Z) { goto L_0028cc30; }
    r0 = ui_func_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r5) + (0x38u); }
    if (Z) { goto L_0028cc94; }
L_0028cc30:;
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
    r1 = (r0) + (0x20u);
    r5 = (r4) + (0x20u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x2cu));
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    _cfg_wr32((r4 + 0x2cu), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r4 = (r4) + (0x38u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0028cc6c:;
    r0 = r1;
    r0 = func_00343590(r0, r1, r2, r3);
    r5 = r0;
    r6 = 0x1u;
    goto L_0028cc10;
L_0028cc80:;
    r0 = r1;
    r0 = func_00343584(r0, r1, r2, r3);
    r5 = r0;
    r6 = 0x1u;
    goto L_0028cc10;
L_0028cc94:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r5) + (0x288u); }
    if (!Z) { r0 = (r5) + (0x1d8u); }
    goto L_0028cc30;
    return r0;
}

// End of Batch 42 C.
