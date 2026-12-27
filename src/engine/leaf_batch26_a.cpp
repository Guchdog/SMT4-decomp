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

extern "C" u32 __h18_call_002ad4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4d0"); // 0x002ad4d0
extern "C" u32 __h18_call_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad630"); // 0x002ad630
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_002a2d34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2d34"); // 0x002a2d34
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244

extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_00129a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00129a24"); // 0x00129a24
extern "C" u32 __h18_call_0014d7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d7e0"); // 0x0014d7e0
extern "C" u32 __h18_call_001303bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001303bc"); // 0x001303bc
extern "C" u32 __h18_call_00121550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121550"); // 0x00121550
extern "C" u32 __h18_call_002b5048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5048"); // 0x002b5048
extern "C" u32 __h18_call_001218b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001218b0"); // 0x001218b0
extern "C" u32 __h18_call_002c39f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c39f4"); // 0x002c39f4
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_00121944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121944"); // 0x00121944
extern "C" u32 __h18_call_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270"); // 0x002bb270
extern "C" u32 __h18_call_001219f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001219f8"); // 0x001219f8
extern "C" u32 __h18_call_001219a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001219a0"); // 0x001219a0
extern "C" u32 __h18_call_001215dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001215dc"); // 0x001215dc
extern "C" u32 __h18_call_001218dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001218dc"); // 0x001218dc
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_00121890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121890"); // 0x00121890
extern "C" u32 __h18_call_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb1bc"); // 0x002bb1bc
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0015bcac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015bcac"); // 0x0015bcac
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5188"); // 0x002c5188
extern "C" u32 __h18_call_00288310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288310"); // 0x00288310
extern "C" u32 __h18_call_002c3568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c3568"); // 0x002c3568
extern "C" u32 __h18_call_001107f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001107f0"); // 0x001107f0
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_001482c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001482c4"); // 0x001482c4


extern "C" u32 __h18_call_00287a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a3c"); // 0x00287a3c


extern "C" u32 __h18_call_0013d980(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013d980"); // 0x0013d980
extern "C" u32 __h18_call_00149d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149d98"); // 0x00149d98


extern "C" u32 __h18_call_00154d90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00154d90"); // 0x00154d90
extern "C" u32 __h18_call_00154dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00154dfc"); // 0x00154dfc
extern "C" u32 __h18_call_00155030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155030"); // 0x00155030


extern "C" u32 __h18_call_0015bf0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bf0c"); // 0x0015bf0c
extern "C" u32 __h18_call_0015bf60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bf60"); // 0x0015bf60
extern "C" u32 __h18_call_0015c408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c408"); // 0x0015c408
extern "C" u32 __h18_call_0015c418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c418"); // 0x0015c418
extern "C" u32 __h18_call_002a2404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2404"); // 0x002a2404
extern "C" u32 __h18_call_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414"); // 0x002a2414


extern "C" u32 __h18_call_0011d6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d6b8"); // 0x0011d6b8
extern "C" u32 __h18_call_002a2404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2404"); // 0x002a2404
extern "C" u32 __h18_call_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414"); // 0x002a2414
extern "C" u32 __h18_call_002ad8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad8f8"); // 0x002ad8f8
extern "C" u32 __h18_call_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770"); // 0x002b7770
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c586c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c586c"); // 0x002c586c


extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_00126fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00126fcc"); // 0x00126fcc
extern "C" u32 __h18_call_001294a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001294a8"); // 0x001294a8
extern "C" u32 __h18_call_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138f5c"); // 0x00138f5c
extern "C" u32 __h18_call_0013a8f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a8f4"); // 0x0013a8f4
extern "C" u32 __h18_call_0014dab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dab4"); // 0x0014dab4
extern "C" u32 __h18_call_00158f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158f48"); // 0x00158f48
extern "C" u32 __h18_call_0015d568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d568"); // 0x0015d568
extern "C" u32 __h18_call_0015d5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d5b4"); // 0x0015d5b4
extern "C" u32 __h18_call_0015e1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e1a4"); // 0x0015e1a4
extern "C" u32 __h18_call_00280cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00280cc8"); // 0x00280cc8
extern "C" u32 __h18_call_002a2d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2d50"); // 0x002a2d50
extern "C" u32 __h18_call_002a826c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a826c"); // 0x002a826c
extern "C" u32 __h18_call_002a83d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a83d0"); // 0x002a83d0
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_0012a900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a900"); // 0x0012a900
extern "C" u32 __h18_call_0013c05c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c05c"); // 0x0013c05c
extern "C" u32 __h18_call_0013c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c0f0"); // 0x0013c0f0
extern "C" u32 __h18_call_001419bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001419bc"); // 0x001419bc
extern "C" u32 __h18_call_0014ffb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ffb8"); // 0x0014ffb8
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976ac"); // 0x002976ac
extern "C" u32 __h18_call_002ac42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac42c"); // 0x002ac42c
extern "C" u32 __h18_call_002ac4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac4b8"); // 0x002ac4b8
extern "C" u32 __h18_call_002b5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b5070"); // 0x002b5070
extern "C" u32 __h18_call_002b52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b52c8"); // 0x002b52c8
extern "C" u32 __h18_call_002b5318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5318"); // 0x002b5318
extern "C" u32 __h18_call_002bb978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb978"); // 0x002bb978
extern "C" u32 __h18_call_002bc9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bc9c8"); // 0x002bc9c8
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002cd7c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002cd7c8"); // 0x002cd7c8
extern "C" u32 __h18_call_002d65e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002d65e8"); // 0x002d65e8
extern "C" u32 __h18_call_002ef664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("MobiclipCtrlProcess_func_002ef664"); // 0x002ef664



extern "C" u32 AsdScene_func_0010bd34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010bd34
extern "C" u32 AsdScene_func_0010e5f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010e5f0
extern "C" u32 AsdTMTexTable_func_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4e28
extern "C" u32 BustupEffect_func_002ebe10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ebe10
extern "C" u32 SearchWin_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ced28
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_00117970(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00117970
extern "C" u32 battle_func_001287b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001287b0
extern "C" u32 battle_func_0025779c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025779c
extern "C" u32 battle_func_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029abc0
extern "C" u32 battle_func_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ac70
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_002892c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892c0
extern "C" u32 camp_func_002976ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002976ac
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002bb490(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb490
extern "C" u32 effGeometry_func_002691f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002691f0
extern "C" u32 effP2A_func_0025722c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025722c
extern "C" u32 effPolygonTex_func_002f3290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f3290
extern "C" u32 engine_func_0010797c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010797c
extern "C" u32 engine_func_00108c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00108c00
extern "C" u32 engine_func_00109624(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00109624
extern "C" u32 engine_func_00128708(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128708
extern "C" u32 engine_func_00130fe8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00130fe8
extern "C" u32 engine_func_001311a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001311a0
extern "C" u32 engine_func_00131950(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00131950
extern "C" u32 engine_func_0014c00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c00c
extern "C" u32 engine_func_001556f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001556f4
extern "C" u32 engine_func_0025721c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025721c
extern "C" u32 engine_func_0025733c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025733c
extern "C" u32 engine_func_0026e8fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026e8fc
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a7dd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7dd8
extern "C" u32 engine_func_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7ebc
extern "C" u32 engine_func_002b49a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b49a0
extern "C" u32 engine_func_002bb1bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb1bc
extern "C" u32 engine_func_002bb270(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb270
extern "C" u32 engine_func_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb2f0
extern "C" u32 engine_func_002bb360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb360
extern "C" u32 engine_func_002bb648(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb648
extern "C" u32 engine_func_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb6b8
extern "C" u32 engine_func_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00d4
extern "C" u32 engine_func_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1f28
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b34
extern "C" u32 engine_func_002c2b90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b90
extern "C" u32 engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c34a4
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b48
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4460
extern "C" u32 engine_func_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b84
extern "C" u32 engine_func_002c541c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c541c
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ab8
extern "C" u32 func_0010a13c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010a13c
extern "C" u32 func_0010e560(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010e560
extern "C" u32 func_0011d778(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011d778
extern "C" u32 func_00126f24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126f24
extern "C" u32 func_001270ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001270ac
extern "C" u32 func_00128bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128bcc
extern "C" u32 func_0012a654(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012a654
extern "C" u32 func_001318f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001318f4
extern "C" u32 func_00139e64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00139e64
extern "C" u32 func_001407e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001407e8
extern "C" u32 func_001468e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001468e4
extern "C" u32 func_0014bf04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014bf04
extern "C" u32 func_0014c0d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c0d4
extern "C" u32 func_0014c368(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c368
extern "C" u32 func_0014c818(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c818
extern "C" u32 func_0014d4cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d4cc
extern "C" u32 func_0014d534(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d534
extern "C" u32 func_0014d5a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d5a0
extern "C" u32 func_00150e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00150e28
extern "C" u32 func_00151ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00151ff4
extern "C" u32 func_00152054(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152054
extern "C" u32 func_00152074(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152074
extern "C" u32 func_0015209c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015209c
extern "C" u32 func_001520d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001520d0
extern "C" u32 func_001520f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001520f4
extern "C" u32 func_00152120(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152120
extern "C" u32 func_00152144(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152144
extern "C" u32 func_0015217c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015217c
extern "C" u32 func_001521a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001521a4
extern "C" u32 func_002a22f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a22f8
extern "C" u32 func_002a4cb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a4cb4
extern "C" u32 func_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6d28
extern "C" u32 func_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6d58
extern "C" u32 func_002a80b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a80b4
extern "C" u32 func_002ad4d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad4d0
extern "C" u32 func_002b4a0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4a0c
extern "C" u32 func_002bb480(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb480
extern "C" u32 func_002bfcb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfcb4
extern "C" u32 func_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00e8
extern "C" u32 nn_sdk_func_002c4244(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4244
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_001dbaa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001dbaa0
extern "C" u32 script_vm_func_002705f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002705f4
extern "C" u32 script_vm_func_0029909c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029909c
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b49d8
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 script_vm_func_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2ba4
extern "C" u32 script_vm_func_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2bd0
extern "C" u32 ui_func_00113208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00113208
extern "C" u32 ui_func_001191e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001191e8
extern "C" u32 ui_func_00257390(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257390
extern "C" u32 ui_func_002b5070(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5070
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7fc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3ba8
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58
extern "C" u32 ui_func_002c615c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c615c


// Batch 26 A exact instruction encodings preserve ARM/Thumb state and bounded data tails.

// DECOMP_FUNC(0x001a7f30, 116)
extern "C" u32 camp_func_001a7f30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a7f94; }
    r1 = 0x44e098u;
    r0 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4c53c4u; }
    if (Z) { goto L_001a7f68; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x4c53e4u; }
L_001a7f68:;
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_001a7f94; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x8u), r4);
    r0 = (r0 + 0x8u);
    r2 = 0x13u;
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = (r0 + 0xcu);
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_001a7f94:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e1694, 116)
extern "C" u32 script_vm_func_001e1694(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r0 = _cfg_rd16(r0);
    r0 = script_vm_func_0029909c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r6);
    r4 = 0x0u;
    r0 = script_vm_func_0029909c(r0, r1, r2, r3);
    r1 = (r7) & ~(r0); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = (~(0x0u)); }
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { r4 = 0x1u; }
    if (Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001e1700; }
    r0 = _cfg_rd16(r5);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r6);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    r4 = 0x0u;
    if (Z) { goto L_001e1700; }
    r1 = _cfg_rd16((r5 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r4 = (r1) - (r0);
L_001e1700:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f5e38, 116)
extern "C" u32 func_001f5e38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (N == V) { goto L_001f5e60; }
    r1 = 0x1u;
    r0 = battle_func_0029ac70(r0, r1, r2, r3);
    goto L_001f5e68;
L_001f5e60:;
    /* nop */
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
L_001f5e68:;
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (N == V) { goto L_001f5e88; }
    r1 = 0x1u;
    r0 = battle_func_0029ac70(r0, r1, r2, r3);
    goto L_001f5e90;
L_001f5e88:;
    /* nop */
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
L_001f5e90:;
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_001f5ea8; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_0025779c(r0, r1, r2, r3);
L_001f5ea8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f7090, 116)
extern "C" u32 engine_func_001f7090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = 0x1c2u;
    r0 = 0x41015cu;
    sp = (sp) - (0x8u);
    r6 = 0x5cu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r6;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = r6;
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    r1 = (~(0x0u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(r4, r5);
    _cfg_wr32((r4 + 0x8u), s[0]);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012070c, 120)
extern "C" u32 __h18_lift_0012070c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012070c");
extern "C" u32 __h18_lift_0012070c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r2;
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    r7 = r4;
    r2 = _cfg_rd32((r0 + 0xc4u));
    r0 = (r0 + 0xc4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00120748; }
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_00120748:;
    /* nop/hint */
    r0 = __h18_call_002b5318(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0012077c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0xc4u));
    r0 = (r0 + 0xc4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    r0 = sp;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b52c8(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_0012077c:;
    r0 = (r6) | (r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128b54, 120)
extern "C" u32 __h18_lift_00128b54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00128b54");
extern "C" u32 __h18_lift_00128b54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = r0;
    r0 = (sp) + (0x20u);
    r6 = r1;
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r7 = r2;
    r8 = r3;
    r4 = _cfg_get_tls();
    r0 = 0xa0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x472ab0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00128bc4; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32(r8, r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00128bc4:;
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

// DECOMP_FUNC(0x0014c7a0, 120)
extern "C" u32 ui_func_0014c7a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x0u;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    r0 = func_00150e28(r0, r1, r2, r3);
    r0 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r0 = (r0) + (0x4cu);
    r0 = engine_func_002a7ebc(r0, r1, r2, r3);
    r1 = 0x421988u;
    r3 = 0x20u;
    r2 = 0x50u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x20u);
    r1 = (r0) + (0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r4);
    r1 = 0x150eccu;
    r0 = (r0) + (0x10u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r4 = (r0) - (0x90u);
    r2 = 0xa00u;
    r0 = (r0) - (0x4u);
    r1 = (r4) + (0x90u);
    r3 = 0x50u;
    r0 = ui_func_002b5070(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d448, 120)
extern "C" u32 engine_func_0014d448(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = func_002a6d58(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0014d4bc; }
    r0 = func_002a6d28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0014d4bc; }
    r0 = r5;
    r0 = func_001521a4(r0, r1, r2, r3);
    r5 = r0;
    r0 = func_00152054(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = r5;
    r0 = func_00152074(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r0);
    r0 = r5;
    r0 = func_0015209c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x19u), r0);
    r1 = (r4) + (0x4u);
    r0 = r5;
    r0 = func_00151ff4(r0, r1, r2, r3);
    r0 = 0x1u;
L_0014d4bc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00157948, 120)
extern "C" u32 __h18_lift_00157948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00157948");
extern "C" u32 __h18_lift_00157948(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r4 = r0;
    r6 = r1;
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = r3;
    r0 = _cfg_rd8((r0 + 0xcu));
    r5 = _cfg_rd32((sp + 0x20u));
    s[16] = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0xdu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00157990; }
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = (r4) + (0x50u);
    r0 = __h18_call_002b7770(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xdu), r1);
L_00157990:;
    r0 = (r4) + (0x64u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    _cfg_wr8((r4 + 0x70u), r5);
    _cfg_wr32((r4 + 0x74u), s[16]);
    r0 = __h18_call_002a2414(r0, r1, r2, r3);
    r1 = (r4) + (0x44u);
    /* nop/hint */
    r0 = __h18_call_002a2404(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xcu), r0);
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

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x001a0ea4, 120)
extern "C" u32 __h18_lift_001a0ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001a0ea4");
extern "C" u32 __h18_lift_001a0ea4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3u;
    r0 = 0x1u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001a0f14; }
L_001a0ed8:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_001a0efc; }
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001a0f18; }
    goto L_001a0f14;
L_001a0efc:;
    r4 = (r4) + (0x1u);
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (C && !Z) { goto L_001a0ed8; }
L_001a0f14:;
    r0 = 0x32u;
L_001a0f18:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x001ce124, 120)
extern "C" u32 __h18_lift_001ce124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ce124");
extern "C" u32 __h18_lift_001ce124(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = r6;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    r7 = (r0) + (0x9300u);
    r0 = _cfg_rd16((r7 + 0x3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x0u; }
    if (Z || (N != V)) { goto L_001ce190; }
L_001ce150:;
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0x1au));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001ce180; }
    r0 = (r5) + ((r4 << 1u));
    r3 = 0x0u;
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd16((r0 + 0x2u));
    r2 = r3;
    r1 = 0x1u;
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r6 = (r6) + (r0);
L_001ce180:;
    r0 = _cfg_rd16((r7 + 0x3au));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001ce150; }
L_001ce190:;
    r0 = r6;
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

// DECOMP_FUNC(0x001d1c78, 120)
extern "C" u32 camp_func_001d1c78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001d1cec; }
    r0 = _cfg_rd16(r4);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_001d1cec; }
    r0 = _cfg_rd8((r1 + 0x3u));
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_001d1cec; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r1);
    r0 = (r0) - (r1);
L_001d1cec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fa614, 120)
extern "C" u32 script_vm_func_001fa614(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x447a60u;
L_001fa620:;
    r0 = ((r4 << 4u)) - (r4);
    r1 = _cfg_rd32(r5);
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd8((r0 + 0x24u));
    r0 = (r0 + 0x24u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001fa654; }
    r1 = _cfg_rd8((r0 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x2cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = script_vm_func_00152af8(r0, r1, r2, r3); }
L_001fa654:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001fa620; }
    r4 = 0x0u;
L_001fa664:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = script_vm_func_00152af8(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001fa664; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001303bc, 124)
extern "C" u32 engine_func_001303bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472370u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00130420; }
    r0 = 0x472370u;
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130420; }
    r0 = 0x4ea7bcu;
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(r0, r2);
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x8u), r2);
    r3 = (~(0x0u));
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr8((r0 + 0x14u), r2);
    _cfg_wr8((r0 + 0x15u), r2);
    r2 = 0x100000u;
    r1 = 0x140060u;
    r0 = r0;
    r0 = 0x472370u;
    r0 = r0;
L_00130420:;
    r0 = 0x4ea7bcu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b2a4, 124)
extern "C" u32 __h18_lift_0013b2a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0013b2a4");
extern "C" u32 __h18_lift_0013b2a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r6 = _cfg_rd32((sp + 0x24u));
    r12 = _cfg_rd32((sp + 0x20u));
    r4 = _cfg_get_tls();
    r5 = 0x4b00c2u;
    r9 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r7 = (r4) + (0x4u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = 0x400u;
    r0 = (r0) | ((r2 << 14u));
    r0 = (r0) | (0x2u);
    { u32 _a = (r4 + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_get_tls();
    r5 = (r0) + (0x180u);
    r0 = (r9) | ((r12 << 14u));
    { u32 _b = r5;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) | (0x2u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0013b314; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0013b314:;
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

// DECOMP_FUNC(0x00140ab0, 124)
extern "C" u32 func_00140ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = func_0014bf04(r0, r1, r2, r3);
    r1 = 0x421b68u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0xf4u);
    r0 = func_0014c818(r0, r1, r2, r3);
    r0 = (r0) - (0xf4u);
    _cfg_wr32((r0 + 0x194u), r4);
    r0 = (r0 + 0x194u);
    r0 = (r0) + (0x4u);
    r0 = engine_func_002a7ebc(r0, r1, r2, r3);
    r1 = 0x421b54u;
    r4 = 0x0u;
    r2 = (~(0x0u));
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr32((r0 + 0x20u), r4);
    _cfg_wr32((r0 + 0x24u), r4);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr32((r0 + 0x38u), r4);
    r0 = (r0 + 0x38u);
    r0 = (r0) + (0x8u);
    r0 = func_0014c368(r0, r1, r2, r3);
    r0 = (r0) - (0x1d8u);
    _cfg_wr32((r0 + 0x450u), r4);
    _cfg_wr32((r0 + 0x454u), r4);
    _cfg_wr32((r0 + 0x458u), r4);
    _cfg_wr8((r0 + 0x45du), r4);
    _cfg_wr8((r0 + 0x45eu), r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d314, 124)
extern "C" u32 engine_func_0014d314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = func_002a6d58(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0014d38c; }
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd8((r5 + 0x8u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r5;
    r0 = func_001520d0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x14u), r0);
    r0 = r5;
    r0 = func_001520f4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x15u), r0);
    r0 = r5;
    r0 = func_0015217c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r5;
    r0 = func_00152144(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = r5;
    r0 = func_00152120(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x16u), r0);
    r0 = 0x1u;
L_0014d38c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dda38, 124)
extern "C" u32 engine_func_001dda38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43dd20u;
    r0 = _cfg_rd8s((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001dda9c; }
    r0 = 0x1eu;
    r0 = AsdTMTexTable_func_002c4e28(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1eu;
    r0 = engine_func_002c5ab8(r0, r1, r2, r3);
    r0 = 0x38u;
    r0 = camp_func_002976ac(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x38u;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r4 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x1f61f4u;
    r2 = 0x72u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001dda9c:;
    r0 = _cfg_rd8((r6 + 0x1u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed3f4, 124)
extern "C" u32 __h18_lift_001ed3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_001ed3f4");
extern "C" u32 __h18_lift_001ed3f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = 0x43e088u;
    r5 = r0;
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ed450; }
    r0 = 0x0u;
    r0 = __h18_call_002d65e8(r0, r1, r2, r3);
    r0 = __h18_call_002cd7c8(r0, r1, r2, r3);
    r0 = r5;
    r0 = (r0) + (0x800u);
    r4 = r0;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_002ef664(r0, r1, r2, r3);
    r2 = 0x1u;
    _cfg_wr32((r6 + 0x8u), r0);
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_001ed450:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { _cfg_wr32((r6 + 0x8u), r0); }
    if (Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002920cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920cc"); // 0x002920cc
extern "C" u32 __h18_call_002d4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d4eb8"); // 0x002d4eb8
extern "C" u32 __h18_call_002d2954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d2954"); // 0x002d2954
extern "C" u32 __h18_call_002d29ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d29ac"); // 0x002d29ac
// DECOMP_FUNC(0x001fc270, 124)
extern "C" u32 __h18_lift_001fc270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fc270");
extern "C" u32 __h18_lift_001fc270(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002920cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fc2e8; }
L_001fc288:;
    r0 = r4;
    r0 = __h18_call_002d4eb8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fc2e8; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_001fc2d4; }
    r0 = _cfg_rd8((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001fc2d4; }
    r0 = _cfg_rd8s((r5 + 0x3u));
    r0 = __h18_call_002d2954(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fc2d4; }
    r0 = _cfg_rd8s((r5 + 0x3u));
    r1 = 0x0u;
    r0 = __h18_call_002d29ac(r0, r1, r2, r3);
L_001fc2d4:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002920cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001fc288; }
L_001fc2e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0012e320, 128)
extern "C" u32 engine_func_0012e320(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = r1;
    r1 = _cfg_rd32(r4);
    r0 = 0x472308u;
    r5 = 0x0u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x10000001u, N, Z, C, V);
    if (Z) { goto L_0012e350; }
    (void)_cfg_sub_f(r2, 0x10000002u, N, Z, C, V);
    if (!Z) { goto L_0012e394; }
    goto L_0012e374;
L_0012e350:;
    r2 = _cfg_rd32(r0);
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r1 + 0x18u), r0);
    goto L_0012e394;
L_0012e374:;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r1 + 0x18u), r0);
L_0012e394:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001476d8, 128)
extern "C" u32 func_001476d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r12 = _cfg_rd32((sp + 0x38u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_001476f8; }
    r12 = (r0) + (0xe1000000u);
    (void)_cfg_sub_f(r12, 0x600000u, N, Z, C, V);
    if (C) { goto L_0014774c; }
L_001476f8:;
    r4 = 0x472a88u;
    lr = (sp) + (0x10u);
    r7 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r7);
    r5 = _cfg_rd32((r7 + 0x10u));
    r6 = _cfg_rd32((r7 + 0x14u));
    r7 = _cfg_rd32((r7 + 0x18u));
    _cfg_wr32(sp, r12);
    r12 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    _cfg_wr8(sp, r12);
    r12 = _cfg_rd8(r4);
    r4 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr8((sp + 0x3u), r12);
    _cfg_wr32((sp + 0x1cu), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = func_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = func_002a4cb4(r0, r1, r2, r3);
L_0014774c:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014e584, 128)
extern "C" u32 func_0014e584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!C || Z) { return ui_func_002bcf58(r0, r1, r2, r3); }
    r0 = (r0) + (r2);
    _cfg_logic_f((r0) & (0x3u), N, Z);
    r1 = (r1) + (r2);
L_0014e59c:;
    if (!Z) { r2 = (r2) - (0x1u); }
    if (!Z) { r3 = _cfg_rd8((r1 - 0x1u)); r1 = (r1 - 0x1u); }
    if (!Z) { _cfg_wr8((r0 - 0x1u), r3); r0 = (r0 - 0x1u); }
    _cfg_logic_f((r0) & (0x3u), N, Z);
    if (!Z) { goto L_0014e59c; }
    r2 = _cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!C) { goto L_0014e5d0; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
L_0014e5bc:;
    { u32 _b = r1;
    r3 = _cfg_rd32(_b - 16u);
    r4 = _cfg_rd32(_b - 12u);
    r12 = _cfg_rd32(_b - 8u);
    lr = _cfg_rd32(_b - 4u);
    r1 = _b - 16u;
    }
    r2 = _cfg_sub_f(r2, 0x10u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b - 16u, r3);
    _cfg_wr32(_b - 12u, r4);
    _cfg_wr32(_b - 8u, r12);
    _cfg_wr32(_b - 4u, lr);
    r0 = _b - 16u;
    }
    if (C) { goto L_0014e5bc; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
L_0014e5d0:;
    r3 = (((r2 << 29u)) >= 32u ? 0u : ((r3) << (((r2 << 29u)) & 31u))); _cfg_logic_f(r3, N, Z);
    if (C) { { u32 _b = r1; r3 = _cfg_rd32(_b - 8u); r12 = _cfg_rd32(_b - 4u); r1 = _b - 8u; } }
    if (C) { { u32 _b = r0; _cfg_wr32(_b - 8u, r3); _cfg_wr32(_b - 4u, r12); r0 = _b - 8u; } }
    if (N) { r3 = _cfg_rd32((r1 - 0x4u)); r1 = (r1 - 0x4u); }
    if (N) { _cfg_wr32((r0 - 0x4u), r3); r0 = (r0 - 0x4u); }
    _cfg_logic_f((r2) & (0x3u), N, Z);
    if (Z) { return r0; }
    r2 = (((r2 << 31u)) >= 32u ? 0u : ((r2) << (((r2 << 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (C) { r3 = _cfg_rd16((r1 - 0x2u)); r1 = (r1 - 0x2u); }
    if (N) { r2 = _cfg_rd8((r1 - 0x1u)); }
    if (C) { _cfg_wr16((r0 - 0x2u), r3); r0 = (r0 - 0x2u); }
    if (N) { _cfg_wr8((r0 - 0x1u), r2); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e07c, 128)
extern "C" u32 __h18_lift_0015e07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015e07c");
extern "C" u32 __h18_lift_0015e07c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    sp = (sp) - (0x14u);
    r0 = _cfg_rd8(r0);
    r7 = r1;
    r5 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e0f4; }
    r4 = (r6) + (0x34u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r6) + ((r7 << 2u));
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e0e4; }
    r6 = (sp) + (0x4u);
    r1 = (r5) + (0x280u);
    r2 = (r5) + (0x500u);
    r3 = (r5) + (0x780u);
    _cfg_wr32(sp, r5);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = 0xa0u;
    r3 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0015e0e4:;
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_0015e0f4:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd0d8, 128)
extern "C" u32 __h18_lift_001dd0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd0d8");
extern "C" u32 __h18_lift_001dd0d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[6] = 0x43c80000u;
    r12 = 0x43e278u;
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[5] = 0x43700000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = _cfg_rd32(r12);
    s[3] = _cfg_u32((-_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    r12 = (r4) + (0xc00u);
    s[4] = 0x0u;
    _cfg_wr32((r12 + 0x2e8u), s[2]);
    _cfg_wr32((r12 + 0x2ecu), s[0]);
    _cfg_wr32((r12 + 0x2f0u), s[2]);
    _cfg_wr32((r12 + 0x2f4u), s[0]);
    _cfg_wr32((r12 + 0x2f8u), s[3]);
    _cfg_wr32((r12 + 0x2fcu), s[3]);
    _cfg_wr32((r12 + 0x300u), s[1]);
    _cfg_wr32((r12 + 0x304u), s[1]);
    _cfg_wr32((r4 + 0xf10u), r1);
    _cfg_wr32((r12 + 0x314u), s[4]);
    _cfg_wr8((r4 + 0xf1cu), r2);
    _cfg_wr32((r4 + 0xf18u), r0);
    r5 = 0x1u;
    _cfg_wr32((r4 + 0xee0u), r3);
    _cfg_wr8((r4 + 0xeddu), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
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

// DECOMP_FUNC(0x001e29e8, 128)
extern "C" u32 script_vm_func_001e29e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x17u;
    r7 = 0x0u;
    r6 = 0x447a48u;
L_001e29f8:;
    r5 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e2a20; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    _cfg_wr32((r0 + 0x34u), r7);
L_001e2a20:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!N) { goto L_001e29f8; }
    r2 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = r1;
L_001e2a34:;
    r3 = (r1) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r3 = (r2) + ((r3 << 3u));
    r12 = (r1) + ((r1 << 2u));
    r0 = (r0) + (0x2u);
    r12 = (r2) + ((r12 << 3u));
    _cfg_wr8((r3 + 0x1cu), r7);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr8((r12 + 0x1cu), r7);
    if (N != V) { goto L_001e2a34; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001051f8, 132)
extern "C" u32 engine_func_001051f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4dae3cu;
    r5 = r1;
    r0 = engine_func_002c2b90(r0, r1, r2, r3);
    r0 = 0x4dae48u;
    r0 = engine_func_002c2b90(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = engine_func_00108c00(r0, r1, r2, r3);
    r0 = engine_func_0010797c(r0, r1, r2, r3);
    r0 = AsdScene_func_0010e5f0(r0, r1, r2, r3);
    r0 = AsdScene_func_0010bd34(r0, r1, r2, r3);
    r6 = 0x464b84u;
    r4 = 0x0u;
    r5 = (r6) - (0x8u);
L_00105238:;
    r1 = _cfg_rd32((r6 + (r4 << 2u)));
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = engine_func_002c2b34(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    /* nop */
    r0 = engine_func_00131950(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00105238; }
    r1 = 0x464af0u;
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x1cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001080d0, 132)
extern "C" u32 ui_func_001080d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010814c; }
    r1 = _cfg_rd8((r4 + 0xe8cu));
    r0 = (r4) + (0xe00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010814c; }
    r1 = _cfg_rd8((r0 + 0x8du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010814c; }
    r0 = _cfg_rd8((r0 + 0x96u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xfdcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00108150; }
    r1 = _cfg_rd8((r4 + 0xfd8u));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010814c; }
    r0 = _cfg_rd8((r0 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_00108144; }
    r0 = ui_func_001191e8(r0, r1, r2, r3);
    goto L_0010814c;
L_00108144:;
    /* nop */
    r0 = battle_func_00117970(r0, r1, r2, r3);
L_0010814c:;
    r0 = 0x0u;
L_00108150:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109440, 132)
extern "C" u32 ui_func_00109440(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x9au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001094bc; }
    r0 = _cfg_rd8((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001094c0; }
    r0 = _cfg_rd32((r4 + 0xfd0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xfd0u), r0);
    r1 = _cfg_rd32((r4 + 0xfd4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { _cfg_wr8((r4 + 0xf9au), r0); }
    if (!Z && (N == V)) { goto L_001094bc; }
    r0 = ((r0 << 8u)) - (r0);
    r0 = ui_func_002c615c(r0, r1, r2, r3);
    r0 = (0xffu) - (r0);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xffu; }
    if (!Z && (N == V)) { goto L_001094a8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_001094a8:;
    r1 = (~(0xffu));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0xfc8u), r0);
    r0 = 0x1u;
    r0 = ui_func_00113208(r0, r1, r2, r3);
L_001094bc:;
    r0 = 0x0u;
L_001094c0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a150, 132)
extern "C" u32 battle_func_0010a150(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a178; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_0010a178:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0010a198; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_0010a198:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0010a1b8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_0010a1b8:;
    r0 = r4;
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r1 = 0x464be8u;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001101d4, 132)
extern "C" u32 __h18_lift_001101d4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_001101d4");
extern "C" u32 __h18_lift_001101d4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0x18u);
    r8 = r0;
    r7 = _cfg_rd32((sp + 0x30u));
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    _cfg_wr32(sp, r1);
    r3 = (sp) + (0xcu);
    r2 = (sp) + (0x8u);
    r1 = (sp) + (0x4u);
    r0 = r8;
    r0 = __h18_call_0011d6b8(r0, r1, r2, r3);
    r1 = 0x110218u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0x4u)); }
    if (!Z) { _cfg_wr8(r4, r0); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { _cfg_wr32(r5, r0); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0xcu)); }
    if (!Z) { _cfg_wr32(r6, r0); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x10u)); }
    if (!Z) { _cfg_wr32(r7, r0); }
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

// DECOMP_FUNC(0x0011c380, 132)
extern "C" u32 __h18_lift_0011c380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c380");
extern "C" u32 __h18_lift_0011c380(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r1;
    r1 = (~(0x0u));
    r3 = (sp) + (0x10u);
    r2 = r1;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (sp) + (0xcu);
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32(r0);
    r1 = (sp) + (0x10u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (sp) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = 0x1u;
    r1 = r4;
    r0 = __h18_call_0012a900(r0, r1, r2, r3);
    r0 = __h18_call_002bb978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011c3ec; }
    r0 = __h18_call_002bc9c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011c3ec; }
    r0 = 0x0u;
    _cfg_wr16(r4, r0);
    _cfg_wr16((r4 + 0x2u), r0);
    _cfg_wr8((r4 + 0x4u), r0);
L_0011c3ec:;
    r0 = _cfg_rd32((sp + 0x8u));
    sp = (sp) + (0x18u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012be48, 132)
extern "C" u32 func_0012be48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = 0x420e3cu;
    r2 = 0x0u;
    r3 = 0x7fff0000u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0xcu), r2);
    r1 = r2;
    _cfg_wr8((r0 + 0x10u), r2);
    r2 = 0x804f02b0u;
    _cfg_wr32((r0 + 0x1cu), r1);
    r12 = 0x10244u;
    _cfg_wr32((r0 + 0x18u), r2);
    r4 = (r2) - (0x30u);
    _cfg_wr32((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x30u), r4);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x40u), r1);
    _cfg_wr32((r0 + 0x44u), r1);
    _cfg_wr32((r0 + 0x48u), r12);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00131248, 132)
extern "C" u32 __h18_lift_00131248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00131248");
extern "C" u32 __h18_lift_00131248(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00131288; }
    r0 = r4;
    r0 = __h18_call_002ac4b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x3u;
    r0 = __h18_call_0014ffb8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0013c0f0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r1);
L_00131288:;
    r0 = (r5) + (0x3u);
    r1 = (r5) + (r6);
    r0 = (r0) & ~(0x3u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_001312c8; }
    r1 = (r1) - (r0);
    r2 = 0x0u;
    r0 = __h18_call_0013c05c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_001312c8; }
    r0 = r4;
    r0 = __h18_call_002ac42c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_001312c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158368, 132)
extern "C" u32 __h18_lift_00158368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158368");
extern "C" u32 __h18_lift_00158368(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r0 = 0x40b7b0u;
    r5 = 0x0u;
    r7 = _cfg_rd32((r0 + 0x4u));
    r8 = _cfg_rd32(r0);
L_00158388:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001583e4; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_001583d4; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001583d4; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001583d4; }
    r2 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r2); }
    if (Z) { r0 = r8; }
    r1 = r9;
    if (!Z) { r0 = _cfg_rd32((r0 + r8)); }
    r3 = r0;
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_001583d4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_00158388; }
L_001583e4:;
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

// DECOMP_FUNC(0x001585d4, 132)
extern "C" u32 __h18_lift_001585d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001585d4");
extern "C" u32 __h18_lift_001585d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r0 = 0x40b7b0u;
    r5 = 0x0u;
    r8 = _cfg_rd32((r0 + 0x60u));
    r0 = (r0 + 0x60u);
    r7 = _cfg_rd32((r0 + 0x4u));
L_001585f4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158650; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_00158640; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00158640; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158640; }
    r2 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r2); }
    if (Z) { r0 = r8; }
    r1 = r9;
    if (!Z) { r0 = _cfg_rd32((r0 + r8)); }
    r3 = r0;
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00158640:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_001585f4; }
L_00158650:;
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

// DECOMP_FUNC(0x00158700, 132)
extern "C" u32 __h18_lift_00158700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158700");
extern "C" u32 __h18_lift_00158700(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r0 = 0x40b7b0u;
    r5 = 0x0u;
    r8 = _cfg_rd32((r0 + 0x68u));
    r0 = (r0 + 0x68u);
    r7 = _cfg_rd32((r0 + 0x4u));
L_00158720:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015877c; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0015876c; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015876c; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015876c; }
    r2 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r2); }
    if (Z) { r0 = r8; }
    r1 = r9;
    if (!Z) { r0 = _cfg_rd32((r0 + r8)); }
    r3 = r0;
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0015876c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_00158720; }
L_0015877c:;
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

// DECOMP_FUNC(0x0018bf54, 132)
extern "C" u32 ui_func_0018bf54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r2 = 0x4035b4u;
    s[0] = r0;
    r5 = 0x43ded0u;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = sp;
    r0 = (r0) + ((r4 << 2u));
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + (0x64u);
    r0 = (r0) + (0x60u);
    r0 = BustupEffect_func_002ebe10(r0, r1, r2, r3);
    r4 = r0;
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0018bfc4; }
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = engine_func_002c4460(r0, r1, r2, r3);
L_0018bfc4:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b45e0, 132)
extern "C" u32 script_vm_func_001b45e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r4;
    r6 = 0x447e70u;
L_001b45f0:;
    r5 = (r4) + ((r4 << 3u));
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b4618; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r5 << 3u));
    _cfg_wr32((r0 + 0x3cu), r7);
L_001b4618:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001b45f0; }
    r2 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = r1;
L_001b4630:;
    r3 = (r1) + ((r1 << 3u));
    r1 = (r1) + (0x1u);
    r3 = (r2) + ((r3 << 3u));
    r12 = (r1) + ((r1 << 3u));
    r0 = (r0) + (0x2u);
    r12 = (r2) + ((r12 << 3u));
    _cfg_wr8((r3 + 0x14u), r7);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr8((r12 + 0x14u), r7);
    if (N != V) { goto L_001b4630; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e0594, 132)
extern "C" u32 __h18_lift_001e0594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001e0594");
extern "C" u32 __h18_lift_001e0594(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x16u;
    r0 = __h18_call_002976ac(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x32c8fcu;
    r2 = 0x60u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x32c8fcu;
    r2 = 0x60u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109f4c, 136)
extern "C" u32 ui_func_00109f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (!Z) { _cfg_wr8((r4 + 0xf9eu), r5); }
    if (!Z) { goto L_00109fc8; }
    r1 = _cfg_rd8((r4 + 0xf9au));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109fc8; }
    r1 = _cfg_rd8((r0 + 0x9du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x9eu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00109fc8; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf9bu), r0);
    _cfg_wr8((r4 + 0xf9du), r5);
L_00109fc8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00113150, 136)
extern "C" u32 __h18_lift_00113150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00113150");
extern "C" u32 __h18_lift_00113150(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4c6290u;
    r5 = (r4) + (0x154u);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
L_00113164:;
    (void)_cfg_sub_f(r7, 0x400u, N, Z, C, V);
    if (Z) { goto L_00113184; }
    r0 = (r7) - (0x400u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00113194; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001131bc; }
    goto L_001131a4;
L_00113184:;
    r0 = _cfg_rd32((r4 + 0x154u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_001131d0; }
    goto L_001131bc;
L_00113194:;
    r0 = _cfg_rd32((r4 + 0x158u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_001131d0; }
    goto L_001131bc;
L_001131a4:;
    r0 = _cfg_rd32((r4 + 0x154u));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_001131bc; }
    r0 = _cfg_rd32((r4 + 0x158u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_001131d0; }
L_001131bc:;
    /* nop/hint */
    r0 = __h18_call_00129a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00113164;
L_001131d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c544, 136)
extern "C" u32 func_0011c544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    _cfg_wr32(r4, r1);
    r12 = 0x80u;
    _cfg_wr16((r4 + 0x4u), r5);
    _cfg_wr16((r4 + 0x6u), r12);
    r2 = (~(0x0u));
    r12 = (r4) + (0x4cu);
    _cfg_wr8((r4 + 0x48u), r5);
    r3 = r2;
    r0 = r2;
    _cfg_wr8((r4 + 0x49u), r5);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = func_00128bcc(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x8u), r5);
    _cfg_wr16((r4 + 0xau), r5);
    _cfg_wr16((r4 + 0xcu), r5);
    _cfg_wr16((r4 + 0xeu), r5);
    _cfg_wr16((r4 + 0x10u), r5);
    r0 = r4;
    _cfg_wr16((r4 + 0x12u), r5);
    r0 = engine_func_00128708(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x48u), r5);
    r3 = 0x1u;
    r2 = (sp) + (0x8u);
    r1 = sp;
    r0 = r4;
    _cfg_wr8((r4 + 0x49u), r5);
    r0 = battle_func_001287b0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001428a0, 136)
extern "C" u32 __h18_lift_001428a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_001428a0");
extern "C" u32 __h18_lift_001428a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x8u);
    r12 = r0;
    r6 = 0x4c6290u;
    r5 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) & (0x1fu);
    r7 = _cfg_rd32((sp + 0x28u));
    r0 = (r6) + ((r0 << 2u));
    r4 = ((r5 << 3u)) - (r5);
    r0 = _cfg_rd32((r0 + 0x1cu));
    r4 = (r2) + ((r4 << 2u));
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001428ec; }
L_001428d8:;
    r8 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r8, r12, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x40u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001428d8; }
L_001428ec:;
    r12 = _cfg_rd32((r6 + 0x9cu));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_0014290c; }
    r6 = 0x4652a0u;
    r12 = _cfg_rd32((r0 + 0x4u));
    r6 = _cfg_rd32(r6);
    r12 = (r6) - (r12);
    _cfg_wr32((r0 + 0xcu), r12);
L_0014290c:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_0014d7e0(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158448, 136)
extern "C" u32 __h18_lift_00158448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158448");
extern "C" u32 __h18_lift_00158448(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r10 = r2;
    r0 = 0x40b7b0u;
    r9 = r3;
    r5 = 0x0u;
    r8 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r7 = _cfg_rd32((r0 + 0x4u));
L_0015846c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001584c8; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_001584b8; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001584b8; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001584b8; }
    r0 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = r8; }
    r2 = r9;
    if (!Z) { r1 = _cfg_rd32((r1 + r8)); }
    r3 = r1;
    r1 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_001584b8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_0015846c; }
L_001584c8:;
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

// DECOMP_FUNC(0x00158894, 136)
extern "C" u32 __h18_lift_00158894(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00158894");
extern "C" u32 __h18_lift_00158894(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = r0;
    r7 = r2;
    r4 = _cfg_rd32((r0 + 0x8cu));
    r2 = _cfg_rd32((sp + 0x1cu));
    r6 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r8 = r3;
    if (Z) { goto L_00158918; }
    r0 = r4;
    r0 = __h18_call_0015c408(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0015c418(r0, r1, r2, r3);
    r4 = 0x0u;
L_001588cc:;
    r0 = (r4) + ((r4 << 1u));
    r1 = _cfg_rd32((r7 + (r4 << 2u)));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x130u);
    r0 = __h18_call_0015bf0c(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 4u));
    r2 = _cfg_rd8s((r6 + r4));
    r1 = _cfg_rd32((r8 + (r4 << 2u)));
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_0015bf60(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_001588cc; }
    r0 = __h18_call_002a2414(r0, r1, r2, r3);
    r1 = (r5) + (0x44u);
    /* nop/hint */
    r0 = __h18_call_002a2404(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xcu), r0);
L_00158918:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00192298, 136)
extern "C" u32 mapEpl_func_00192298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4044d4u;
    r1 = 0x43u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x188u;
    r2 = 0x0u;
    r0 = r1;
    r0 = engine_func_002c4b84(r0, r1, r2, r3);
    r1 = 0x447a10u;
    r2 = 0x0u;
    s[0] = 0x0u;
    r3 = r2;
    _cfg_wr32(r1, r0);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r2);
L_001922e0:;
    r1 = (r3) + ((r3 << 1u));
    r3 = (r3) + (0x1u);
    r1 = (r0) + ((r1 << 3u));
    r1 = (r1) + (0x8u);
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    _cfg_wr32((r1 + 0x10u), r2);
    _cfg_wr32((r1 + 0x14u), r2);
    _cfg_wr32(r1, s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    if (N != V) { goto L_001922e0; }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c3500, 136)
extern "C" u32 ui_func_001c3500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001c3584; }
    r0 = r4;
    r0 = _cfg_rd32((r0 + 0x24u));
    r10 = r0;
    r0 = r4;
    r0 = _cfg_rd32((r0 + 0x20u));
    r7 = r0;
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd32((r0 + 0x10u));
    r6 = r0;
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd32((r0 + 0x20u));
    r5 = _cfg_rd32((r4 + 0x50u));
    r8 = r0;
    r1 = r6;
    r0 = (r5) - (0x1u);
    r0 = ui_func_002c615c(r0, r1, r2, r3);
    r9 = r1;
    r1 = (r10) + (r7);
    r1 = r8 + (r1 * r6);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001c3584; }
    r1 = r0;
    r0 = r4;
    r0 = camp_func_002892c0(r0, r1, r2, r3);
    r1 = r9;
    r0 = (r4) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return camp_func_002892c0(r0, r1, r2, r3);
L_001c3584:;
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

// DECOMP_FUNC(0x001e2a68, 136)
extern "C" u32 script_vm_func_001e2a68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r4;
    r6 = 0x447a60u;
L_001e2a78:;
    r0 = ((r4 << 4u)) - (r4);
    r1 = _cfg_rd32(r6);
    r5 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0x24u));
    r5 = (r5 + 0x24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32((r5 + 0x2cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e2aa8; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x2cu), r7);
L_001e2aa8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001e2a78; }
    r4 = 0x0u;
L_001e2ab8:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e2adc; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r4 << 3u));
    _cfg_wr32((r0 + 0x18u), r7);
L_001e2adc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001e2ab8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eb36c, 136)
extern "C" u32 __h18_lift_001eb36c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001eb36c");
extern "C" u32 __h18_lift_001eb36c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3cf4u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = (r0 << 12u);
    r12 = 0x0u;
    r2 = _cfg_rd32(r1);
    r1 = (r0 >> 20u);
    r3 = (r3 >> 12u);
    r1 = _cfg_rd32((r2 + (r1 << 3u)));
    r2 = r1; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_001eb3e4; }
L_001eb394:;
    r4 = _cfg_rd32((r2 + 0x28u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_001eb3ac; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001eb3bc; }
    goto L_001eb3d4;
L_001eb3ac:;
    r2 = _cfg_rd32((r2 + 0x4cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001eb394; }
    goto L_001eb3e4;
L_001eb3bc:;
    r0 = _cfg_rd32((r1 + 0x24u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z) { goto L_001eb3d8; }
    r1 = _cfg_rd32((r1 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001eb3bc; }
L_001eb3d4:;
    r1 = r12;
L_001eb3d8:;
    r0 = _cfg_rd8((r1 + 0x98u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C || Z) { goto L_001eb3e8; }
L_001eb3e4:;
    r0 = 0x0u;
L_001eb3e8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f7224, 136)
extern "C" u32 engine_func_001f7224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = effPolygonTex_func_002f3290(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0xc8u));
    r0 = effGeometry_func_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xc8u), r0);
    r2 = 0x98u;
    r1 = (r4) + (0x30u);
    r0 = (r5) + (0x30u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f727c; }
    r0 = _cfg_rd32((r5 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = ui_func_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r0 = effP2A_func_0025722c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xd0u), r0);
    goto L_001f72a4;
L_001f727c:;
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f72a4; }
    r0 = _cfg_rd32((r5 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xccu));
    /* nop */
    r0 = engine_func_0025721c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xccu), r0);
L_001f72a4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00104e68, 140)
extern "C" u32 script_vm_func_00104e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x446e00u;
    r2 = 0x19u;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00109624(r0, r1, r2, r3);
    r1 = 0x446f2cu;
    r2 = 0x14u;
    r0 = 0xc9u;
    r0 = func_0010a13c(r0, r1, r2, r3);
    r1 = 0x118194u;
    r0 = 0x118070u;
    r0 = func_0010e560(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00104eb8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = script_vm_func_002c2ba4(r0, r1, r2, r3);
L_00104eb8:;
    r0 = 0x1u;
    r0 = script_vm_func_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00104ee0; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    return script_vm_func_002c2ba4(r0, r1, r2, r3);
L_00104ee0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001105ac, 140)
extern "C" u32 camp_func_001105ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0xeu;
    r0 = func_002bb480(r0, r1, r2, r3);
    r4 = 0xc8a0cff0u;
    r5 = 0xe0a0cc08u;
    r6 = 0xc8a0cc02u;
L_001105c4:;
    /* nop */
    r0 = engine_func_002bb6b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_0011d778(r0, r1, r2, r3);
    r7 = r0;
    /* nop */
    r0 = engine_func_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    r0 = r7;
    if (!Z) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r7, r6, N, Z, C, V); }
    if (!Z) { goto L_00110624; }
    r12 = 0xf4240u;
    r1 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r2 = r7 + (r2 * r12);
    r1 = r2 + (r1 * r3);
    r0 = camp_func_002bb490(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001105c4;
L_00110624:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110884, 140)
extern "C" u32 __h18_lift_00110884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110884");
extern "C" u32 __h18_lift_00110884(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e908u;
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00110904; }
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r0 = r0;
    r0 = __h18_call_001303bc(r0, r1, r2, r3);
    r0 = __h18_call_00121550(r0, r1, r2, r3);
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r0 = __h18_call_002b5048(r0, r1, r2, r3);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = __h18_call_001218b0(r0, r1, r2, r3);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = __h18_call_002c39f4(r0, r1, r2, r3);
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    r0 = __h18_call_00121944(r0, r1, r2, r3);
    r0 = __h18_call_002bb270(r0, r1, r2, r3);
    r0 = __h18_call_001219f8(r0, r1, r2, r3);
    r0 = 0x4ea168u;
    r0 = __h18_call_001219a0(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_001215dc(r0, r1, r2, r3);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = __h18_call_001218dc(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r0 = __h18_call_00121890(r0, r1, r2, r3);
    r0 = __h18_call_002bb1bc(r0, r1, r2, r3);
    r0 = __h18_call_00121890(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x2u), r0);
    _cfg_wr8((r4 + 0x1u), r0);
L_00110904:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120e68, 140)
extern "C" u32 __h18_lift_00120e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00120e68");
extern "C" u32 __h18_lift_00120e68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd8((r0 + 0x38u));
    r7 = r2;
    r5 = r3;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00120eec; }
    r0 = r1;
    r6 = 0x0u;
    r1 = sp;
    r0 = __h18_call_001419bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00120eb8; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((sp + 0x14u));
    r0 = (r0) + (r2);
    r6 = (r1) + (r0);
L_00120eb8:;
    r0 = 0x2cu;
    r1 = r7;
    r6 = (r6) * (r0);
    r2 = r5;
    r0 = (r4) + (0x8u);
    r3 = 0x2cu;
    r0 = __h18_call_002b5070(r0, r1, r2, r3);
    r1 = (r5) - (r6);
    _cfg_wr32((r4 + 0x34u), r1);
    _cfg_wr32((r4 + 0x30u), r5);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r7);
    _cfg_wr8((r4 + 0x38u), r0);
L_00120eec:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121550, 140)
extern "C" u32 __h18_lift_00121550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121550");
extern "C" u32 __h18_lift_00121550(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x15u));
    sp = (sp) - (0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001215d4; }
    r5 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r5);
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r0 = __h18_call_0014dab4(r0, r1, r2, r3);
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
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = r4;
    _cfg_wr8((r4 + 0x4u), r5);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001215c8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_001215c8:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr8((r4 + 0x15u), r5);
L_001215d4:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121d7c, 140)
extern "C" u32 ui_func_00121d7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00121e00; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00121da4; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00121db8; }
L_00121da4:;
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00121e00; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00121dd0; }
    goto L_00121e00;
L_00121db8:;
    r0 = _cfg_rd32((r4 + 0xd60u));
    r0 = func_002b4a0c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x754u));
    r0 = (r0) & ~(0xfu);
    _cfg_wr32((r4 + 0x754u), r0);
    goto L_00121e00;
L_00121dd0:;
    r5 = _cfg_rd32((r4 + 0xd54u));
    r0 = 0x42u;
    r0 = script_vm_func_002b49d8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r5;
    r0 = engine_func_002b49a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_001318f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x754u));
    r0 = (r0) & ~(0x7u);
    _cfg_wr32((r4 + 0x754u), r0);
L_00121e00:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00137570, 140)
extern "C" u32 __h18_lift_00137570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00137570");
extern "C" u32 __h18_lift_00137570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4c6290u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = 0x4652a0u;
    r12 = _cfg_rd32((r3 + 0x9cu));
    r0 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r12 + 0x4u));
    r2 = (r0) - (r2);
    _cfg_logic_f((r2) & (0x8u), N, Z);
    _cfg_wr32((r12 + 0xcu), r2);
    if (Z) { goto L_001375c0; }
    r2 = 0x4652a4u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C || Z) { goto L_001375c0; }
    r4 = 0x8025eu;
    r12 = 0x0u;
    r5 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32(r0, r12);
    _cfg_wr32(r1, r5);
L_001375c0:;
    r0 = 0x1u;
    _cfg_wr8((r3 + 0x13u), r0);
    r0 = _cfg_rd32((r3 + 0x9cu));
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) - (r2);
    _cfg_wr32((r3 + 0x168u), r1);
    r0 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r3 + 0x16cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b364, 140)
extern "C" u32 __h18_lift_0013b364(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0013b364");
extern "C" u32 __h18_lift_0013b364(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r8 = r0;
    r9 = r2;
    r2 = (sp) + (0x28u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r12 = 0xd0080u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = _cfg_get_tls();
    r5 = (r1) + (0x180u);
    r0 = (r2) | ((r0 << 14u));
    r0 = (r0) | (0x2u);
    { u32 _a = r5; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    { u32 _a = r5; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N) { goto L_0013b3e4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r8, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32(r11, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0013b3e4:;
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

// DECOMP_FUNC(0x0013ffd4, 140)
extern "C" u32 engine_func_0013ffd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014005c; }
L_0013ffe8:;
    /* nop */
    r0 = engine_func_002bb360(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_0014c0d4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014005c; }
    r5 = (r4) + (0x8u);
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = engine_func_002bb360(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = engine_func_0014c00c(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = engine_func_002bb1bc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_001407e8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ffe8; }
L_0014005c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001482c4, 140)
extern "C" u32 __h18_lift_001482c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_001482c4");
extern "C" u32 __h18_lift_001482c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r8 = r0;
    r9 = r2;
    r2 = (sp) + (0x28u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_get_tls();
    r12 = 0xe0080u;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r12);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = _cfg_get_tls();
    r5 = (r1) + (0x180u);
    r0 = (r2) | ((r0 << 14u));
    r0 = (r0) | (0x2u);
    { u32 _a = r5; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    { u32 _a = r5; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (N) { goto L_00148344; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r8, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32(r11, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00148344:;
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

// DECOMP_FUNC(0x00151278, 140)
extern "C" u32 __h18_lift_00151278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151278");
extern "C" u32 __h18_lift_00151278(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r5 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_001512a8; }
L_0015128c:;
    r0 = r5;
    r5 = _cfg_rd32(r5);
    r0 = (r0) - (0x58u);
    r0 = __h18_call_00154d90(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_0015128c; }
L_001512a8:;
    r5 = _cfg_rd32((r4 + 0x8u));
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_001512d4; }
L_001512b8:;
    r0 = r5;
    r5 = _cfg_rd32(r5);
    r0 = (r0) - (0x58u);
    r0 = __h18_call_00154dfc(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_001512b8; }
L_001512d4:;
    r5 = _cfg_rd32((r4 + 0x8u));
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z) { goto L_00151300; }
L_001512e4:;
    r0 = r5;
    r5 = _cfg_rd32(r5);
    r0 = (r0) - (0x58u);
    r0 = __h18_call_00155030(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_001512e4; }
L_00151300:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153be8, 140)
extern "C" u32 __h18_lift_00153be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00153be8");
extern "C" u32 __h18_lift_00153be8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r9 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x54u));
    r5 = _cfg_rd32((r6 + 0x5cu));
    r8 = 0x8u;
    r4 = r9;
    r7 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00153c70; }
L_00153c10:;
    r1 = _cfg_rd32((r6 + 0x68u));
    _cfg_wr32((r1 + (r4 << 2u)), r5);
    r0 = _cfg_rd32((r6 + 0x54u));
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153c48; }
    r0 = (r0) + ((r4 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r9; }
    if (!Z) { r0 = (r0) + (r1); }
L_00153c48:;
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00158f48(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    r5 = (r5) + (r0);
    if (N != V) { goto L_00153c10; }
L_00153c70:;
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

// DECOMP_FUNC(0x00156cb4, 140)
extern "C" u32 func_00156cb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156cd4; }
    r0 = _cfg_rd32(r4);
    r1 = 0x400000a2u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r4 = 0x0u; }
L_00156cd4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156d38; }
    r1 = _cfg_rd32((r4 + 0x118u));
    r0 = (r4) + (0x118u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = func_002a22f8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x11cu));
    r4 = (r4 + 0x11cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156d38; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = sp; }
    _cfg_wr32(sp, r5);
    if (!Z) { r0 = func_002a22f8(r0, r1, r2, r3); }
L_00156d38:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a85b0, 140)
extern "C" u32 script_vm_func_001a85b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x4474d8u;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a85d8; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0xcu), r4);
L_001a85d8:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a85f4; }
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x10u), r4);
L_001a85f4:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8614; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x20u), r4);
    _cfg_wr32((r0 + 0x24u), r4);
L_001a8614:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a8634; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr32((r0 + 0x2cu), r4);
L_001a8634:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a8b64, 140)
extern "C" u32 engine_func_001a8b64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447a48u;
    r0 = 0x0u;
    s[0] = 0x0u;
    s[1] = 0x42b40000u;
    r2 = _cfg_rd32(r1);
    r3 = r0;
    _cfg_wr32(r2, r0);
    _cfg_wr8((r2 + 0x4u), r0);
    _cfg_wr16((r2 + 0x6u), r0);
    _cfg_wr16((r2 + 0x8u), r0);
    _cfg_wr16((r2 + 0xau), r0);
    _cfg_wr16((r2 + 0xcu), r0);
    _cfg_wr32((r2 + 0x10u), r0);
    _cfg_wr8((r2 + 0x14u), r0);
L_001a8b9c:;
    r1 = (r3) + ((r3 << 2u));
    r3 = (r3) + (0x1u);
    r1 = (r2) + ((r1 << 3u));
    (void)_cfg_sub_f(r3, 0x18u, N, Z, C, V);
    _cfg_wr8((r1 + 0x1cu), r0);
    r1 = (r1 + 0x1cu);
    r12 = (r1) + (0xcu);
    _cfg_wr8((r1 + 0x1u), r0);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr16((r1 + 0x14u), r0);
    _cfg_wr16((r1 + 0x16u), r0);
    _cfg_wr32((r1 + 0x18u), r0);
    _cfg_wr32((r1 + 0x1cu), r0);
    _cfg_wr16((r1 + 0x20u), r0);
    _cfg_wr16((r1 + 0x22u), r0);
    if (N != V) { goto L_001a8b9c; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c3420, 140)
extern "C" u32 battle_func_001c3420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43ded0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c349c; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c349c; }
    r5 = 0x493790u;
    r4 = 0x0u;
    r7 = r4;
L_001c3450:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001c347c; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r1 = 0x0u;
    r0 = engine_func_0026e8fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    /* nop */
    r0 = script_vm_func_001dbaa0(r0, r1, r2, r3);
L_001c347c:;
    _cfg_wr32((r5 + (r4 << 2u)), r7);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001c3450; }
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_001c349c:;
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

// DECOMP_FUNC(0x001db804, 140)
extern "C" u32 __h18_lift_001db804(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_001db804");
extern "C" u32 __h18_lift_001db804(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r6 = r1;
    r4 = r0;
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r1 = (sp) + (0x38u);
    r5 = _cfg_rd32((sp + 0x40u));
    r8 = r3;
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x80u;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = (sp) + (0x8u);
    _cfg_wr32((r4 + 0xcu), s[16]);
    r0 = __h18_call_002c586c(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = sp;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002ad8f8(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x10u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    _cfg_wr32((r4 + 0x40u), s[17]);
    if (Z) { goto L_001db884; }
    r2 = 0x3cu;
    r1 = (r4) + (0x44u);
    r0 = r5;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
L_001db884:;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x00120d44, 144)
extern "C" u32 engine_func_00120d44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((r4 + 0x14u));
    r7 = (r0) + (r1);
    r0 = engine_func_002bb270(r0, r1, r2, r3);
    r5 = 0x44e908u;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = engine_func_001311a0(r0, r1, r2, r3);
    r6 = r0;
    r0 = engine_func_002bb2f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = engine_func_00130fe8(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x1cu));
    r0 = (r0) + (r6);
    r0 = (r0) + (r7);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r4 + 0x8u)); }
    if (Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00120db4; }
    r1 = _cfg_rd8((r4 + 0x1eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { r0 = (r0) + (r1); }
L_00120db4:;
    r1 = _cfg_rd8((r4 + 0x1du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x20u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = (r0) + ((r1 << 3u)); }
    if (Z || (N != V)) { goto L_00120dcc; }
L_00120dcc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012701c, 144)
extern "C" u32 __h18_lift_0012701c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012701c");
extern "C" u32 __h18_lift_0012701c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00138f5c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_00138f5c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00126fcc(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    r1 = 0x4d42b4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x207u;
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = 0x4d42b4u;
    r1 = r4;
    r0 = __h18_call_001294a8(r0, r1, r2, r3);
    r1 = 0x127080u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_0013a8f4(r0, r1, r2, r3);
    r1 = 0x127094u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_001270a0; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bbd10(r0, r1, r2, r3);
L_001270a0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013bf64, 144)
extern "C" u32 __h18_lift_0013bf64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bf64");
extern "C" u32 __h18_lift_0013bf64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = 0x406u;
    r5 = r0;
    r6 = r1;
    r0 = r7;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x10u), r4);
    r0 = __h18_call_002a83d0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0xc8a0cffcu; }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = 0x44e368u;
    r2 = 0xf80u;
    r1 = r6;
    r3 = _cfg_rd32(r0);
    r0 = r7;
    r0 = __h18_call_002a826c(r0, r1, r2, r3);
    r1 = 0x44e620u;
    r3 = (sp) + (0x4u);
    r2 = 0xf80u;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r4);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r6;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140288, 144)
extern "C" u32 engine_func_00140288(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x50524743u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_0014030c; }
    r0 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (0xff000000u);
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (C && !Z) { goto L_0014030c; }
    r7 = r1;
    r0 = r1;
    r0 = func_0014d534(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = func_0014d4cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = func_0014d5a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014030c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014030c; }
    r1 = (r5) + (0x8u);
    r2 = (r6) + (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!Z) { r0 = (r0) + (0x8u); }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
L_0014030c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014ffb8, 144)
extern "C" u32 func_0014ffb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r0 = r0;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0014fff4; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r2 = (r0) - (r1);
    r0 = r4;
    r0 = func_002a80b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x28u), r1);
L_0014fff4:;
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_00150038; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = (r0) - (r1);
    r0 = r4;
    r0 = func_002a80b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150030; }
L_0015001c:;
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015001c; }
L_00150030:;
    r1 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x2cu), r1);
L_00150038:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00156bf8, 144)
extern "C" u32 __h18_lift_00156bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156bf8");
extern "C" u32 __h18_lift_00156bf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    { u32 _a = (r1 + 0x1cu); u32 _wb = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r1 = _wb; }
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r1) + (0x1cu); }
    if (Z) { r4 = 0x0u; }
    r5 = (r4) + ((r0 << 4u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { r6 = 0x4734c8u; }
    if (Z) { goto L_00156c80; }
L_00156c38:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156c74; }
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x80000000u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r6); }
    if (Z) { goto L_00156c70; }
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r6 + 0x4u)); }
    if (!Z) { goto L_00156c74; }
L_00156c70:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00156c74:;
    r4 = (r4) + (0x10u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00156c38; }
L_00156c80:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158670, 144)
extern "C" u32 __h18_lift_00158670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158670");
extern "C" u32 __h18_lift_00158670(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r0 = 0x40b7b0u;
    r5 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r8 = _cfg_rd32((r0 + 0x38u));
    r0 = (r0 + 0x38u);
    r7 = _cfg_rd32((r0 + 0x4u));
L_00158698:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001586f4; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_001586e4; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001586e4; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001586e4; }
    r0 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = r8; }
    s[0] = s[16];
    if (!Z) { r1 = _cfg_rd32((r1 + r8)); }
    r2 = r1;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001586e4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_00158698; }
L_001586f4:;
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

// DECOMP_FUNC(0x001a946c, 144)
extern "C" u32 __h18_lift_001a946c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a946c");
extern "C" u32 __h18_lift_001a946c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x448c20u;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r0 + 0x9u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a94f4; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r7 = 0x0u;
    r4 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a94e4; }
L_001a9498:;
    r0 = _cfg_rd32(r6);
    r5 = (r0) + ((r4 << 5u));
    { u32 _a = (r5 + 0xcu); u32 _wb = (r5 + 0xcu); r0 = _cfg_rd8(_a); r5 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a94d0; }
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a94cc; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00287a3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r7);
    _cfg_wr16((r5 + 0x12u), r7);
    _cfg_wr32((r5 + 0x8u), r7);
L_001a94cc:;
    _cfg_wr8(r5, r7);
L_001a94d0:;
    r0 = _cfg_rd32(r6);
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001a9498; }
L_001a94e4:;
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x4u), r7);
    _cfg_wr8((r0 + 0x8u), r7);
    _cfg_wr8((r0 + 0x9u), r7);
L_001a94f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d12c, 148)
extern "C" u32 func_0011d12c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x129d08u;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = func_0012a654(r0, r1, r2, r3);
    r0 = 0x44e3b0u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x5cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x60u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x64u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x6cu), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    _cfg_wr32((r0 + 0x70u), r1);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x74u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x78u), r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x7cu), r1);
    _cfg_wr32((r0 + 0x48u), r1);
    _cfg_wr32((r0 + 0x88u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001284e0, 148)
extern "C" u32 nn_sdk_func_001284e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r3 = (r1) + (r2);
    r1 = (r1) + (0x3u);
    r2 = (r1) & ~(0x3u);
    r3 = (r3) & ~(0x3u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C) { r1 = (r3) - (r2); }
    if (C) { (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V); }
    if (!C) { r0 = 0x0u; }
    if (!C) { goto L_00128568; }
    r1 = 0x45585048u;
    r4 = r0;
    r5 = (r0) + (0x24u);
    _cfg_wr32(sp, r12);
    r0 = func_00139e64(r0, r1, r2, r3);
    r2 = 0x0u;
    _cfg_wr16((r5 + 0x10u), r2);
    _cfg_wr16((r5 + 0x12u), r2);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r4 + 0x1cu));
    r3 = 0x4652u;
    lr = (r1) + (0x4u);
    r0 = (r0) - (r1);
    _cfg_wr16(r1, r3);
    r0 = (r0) - (0x10u);
    _cfg_wr16((r1 + 0x2u), r2);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r4;
    r4 = (r5) + (0x4u);
    _cfg_wr32((r1 + 0xcu), r2);
    _cfg_wr32(r5, r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r5 + 0xcu), r2);
L_00128568:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001511e4, 148)
extern "C" u32 engine_func_001511e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x421a24u;
    r5 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(r4, r0);
    r0 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x4u), r5);
    _cfg_wr32((r4 + 0x8u), r5);
    r0 = engine_func_002c541c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xcu), r5);
    _cfg_wr8((r4 + 0xdu), r5);
    _cfg_wr8((r4 + 0xeu), r5);
    s[1] = 0x3f800000u;
    _cfg_wr8((r4 + 0xfu), r5);
    _cfg_wr8((r4 + 0x10u), r5);
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x14u), s[1]);
    _cfg_wr32((r4 + 0x18u), s[1]);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x20u), s[0]);
    _cfg_wr32((r4 + 0x24u), s[0]);
    _cfg_wr8((r4 + 0x2eu), r5);
    _cfg_wr8((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x28u), s[0]);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr8((r4 + 0x34u), r5);
    _cfg_wr8((r4 + 0x35u), r5);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), s[0]);
    r0 = (r4) + (0x4u);
    r0 = nn_sdk_func_002c4244(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015330c, 148)
// DECOMP_FUNC(0x0015330c, 148)
extern "C" u32 __h18_lift_0015330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015330c");
extern "C" u32 __h18_lift_0015330c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad630(r0, r1, r2, r3);
    r6 = 0x4e6f64u;
    r4 = r0;
    r0 = 0x1u;
    r7 = 0x0u;
    r5 = (r6) + (0x1300u);
    _cfg_wr8((r4 + 0xfu), r0);
L_0015332c:;
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = _cfg_rd16((r5 + 0x1cu));
    r1 = 0x0u;
    r0 = (r6) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r2 = _cfg_rd32((r0 + 0x2f0u));
    r0 = 0x4e6f14u;
    r0 = __h18_call_002a2d34(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x1cu));
    r1 = 0x1u;
    r0 = (r6) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    r2 = _cfg_rd32((r0 + 0x2f4u));
    r0 = 0x4e6f14u;
    r0 = __h18_call_002a2d34(r0, r1, r2, r3);
    __sync_synchronize();
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xfu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015332c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001923d0, 148)
extern "C" u32 engine_func_001923d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e70u;
    r1 = 0x0u;
    s[0] = 0x0u;
    s[1] = 0x42b40000u;
    r2 = _cfg_rd32(r0);
    r3 = r1;
    r12 = (~(0x0u));
    _cfg_wr32(r2, r1);
    _cfg_wr16((r2 + 0x4u), r1);
    _cfg_wr16((r2 + 0x6u), r1);
    _cfg_wr16((r2 + 0x8u), r1);
    _cfg_wr16((r2 + 0xau), r1);
    _cfg_wr32((r2 + 0x10u), r1);
L_00192404:;
    r0 = (r3) + ((r3 << 3u));
    r3 = (r3) + (0x1u);
    r0 = (r2) + ((r0 << 3u));
    (void)_cfg_sub_f(r3, 0x18u, N, Z, C, V);
    _cfg_wr8((r0 + 0x14u), r1);
    _cfg_wr8((r0 + 0x15u), r1);
    _cfg_wr8((r0 + 0x16u), r1);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[0]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[1]);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    _cfg_wr8((r0 + 0x40u), r1);
    _cfg_wr32((r0 + 0x58u), r12);
    if (N != V) { goto L_00192404; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a8e6c, 148)
extern "C" u32 script_vm_func_001a8e6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x447a60u;
    r0 = 0x0u;
    s[0] = 0x0u;
    r3 = r0;
    r2 = _cfg_rd32(r12);
    _cfg_wr32(r2, r0);
    _cfg_wr16((r2 + 0x4u), r0);
    _cfg_wr16((r2 + 0x6u), r0);
    _cfg_wr16((r2 + 0x8u), r0);
    _cfg_wr16((r2 + 0xau), r0);
    _cfg_wr32((r2 + 0x10u), r0);
L_001a8e98:;
    r1 = ((r3 << 4u)) - (r3);
    r3 = (r3) + (0x1u);
    r1 = (r2) + ((r1 << 2u));
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    _cfg_wr8((r1 + 0x24u), r0);
    r1 = (r1 + 0x24u);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r1 + 0xcu), s[0]);
    _cfg_wr32((r1 + 0x10u), s[0]);
    _cfg_wr32((r1 + 0x14u), s[0]);
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), r0);
    _cfg_wr8((r1 + 0x20u), r0);
    _cfg_wr8((r1 + 0x28u), r0);
    _cfg_wr32((r1 + 0x2cu), r0);
    _cfg_wr8((r1 + 0x30u), r0);
    _cfg_wr32((r1 + 0x34u), r0);
    if (N != V) { goto L_001a8e98; }
    r1 = _cfg_rd32(r12);
    _cfg_wr32((r1 + 0x14u), r0);
    _cfg_wr32((r1 + 0x18u), r0);
    _cfg_wr32((r1 + 0x1cu), r0);
    _cfg_wr32((r1 + 0x20u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c2980, 148)
extern "C" u32 ui_func_001c2980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x43e170u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c29fc; }
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001c29fc; }
    r0 = SearchWin_Init(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c29c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c29dc; }
    goto L_001c29fc;
L_001c29c4:;
    r1 = 0x403d58u;
    r0 = (r4) + (0xc4u);
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001c29e8;
L_001c29dc:;
    r1 = 0x403d6cu;
    r0 = (r4) + (0xc4u);
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
L_001c29e8:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x1000180u;
    r0 = script_vm_func_002bf9e8(r0, r1, r2, r3);
L_001c29fc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00137aa0, 152)
extern "C" u32 __h18_lift_00137aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00137aa0");
extern "C" u32 __h18_lift_00137aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x44e330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_00137b24; }
    r3 = 0x78u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00137b24; }
    r1 = 0x78u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x2901u;
    r0 = 0x2600u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r0);
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x24u), s[0]);
    _cfg_wr32((r4 + 0x28u), s[0]);
    r3 = (r2) - (0x3e8u);
    _cfg_wr32((r4 + 0x2cu), r2);
    _cfg_wr32((r4 + 0x14u), r3);
    _cfg_wr32((r4 + 0x20u), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr32((r4 + 0x74u), r5);
L_00137b24:;
    r0 = r4;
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

// DECOMP_FUNC(0x00139c04, 152)
extern "C" u32 func_00139c04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r0;
    r4 = 0x44e458u;
    r0 = 0xc8a0a7f8u;
    r6 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139c90; }
    r3 = (r4) + (0x0u);
    r7 = (r1) + (r2);
    r5 = 0x1u;
    r3 = _cfg_rd32((r3 + 0xcu));
    r5 = ((r7) >= 32u ? 0u : ((r5) << ((r7) & 31u)));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r3 = (r3) & (r5);
    if (Z) { goto L_00139c68; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00139c90; }
    r3 = r2;
    r2 = r1;
    r1 = r12;
    r0 = r6;
    r0 = func_001468e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) | (r5);
    goto L_00139c8c;
L_00139c68:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139c90; }
    r3 = r2;
    r2 = r1;
    r1 = r12;
    r0 = r6;
    r0 = func_001468e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) & ~(r5);
L_00139c8c:;
    _cfg_wr32((r4 + 0xcu), r1);
L_00139c90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013aaf0, 152)
// DECOMP_FUNC(0x0013aaf0, 152)
extern "C" u32 __h18_lift_0013aaf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0013aaf0");
extern "C" u32 __h18_lift_0013aaf0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = r0;
    r0 = (sp) + (0x28u);
    r8 = 0x0u;
    r7 = r1;
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    }
    r5 = r2;
    r6 = r3;
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    r0 = (r0) + (0x5cu);
    if (C) { goto L_0013ab84; }
    r2 = _cfg_rd32((r0 + (r4 << 2u)));
    r3 = 0x4u;
    r1 = _cfg_rd8(r2);
    r1 = (0x1u) - (r1);
    r1 = (r1) & (0xffu);
    lr = ((r1 << 3u)) - (r1);
    r3 = (r3) + ((lr << 2u));
    _cfg_wr32((r2 + r3), r7);
    r2 = (r2 + r3);
    r3 = (r2) + (0x4u);
    _cfg_wr32((r2 + 0x18u), r8);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    _cfg_wr32(_b + 16u, r11);
    }
    __sync_synchronize();
    r3 = 0x1u;
L_0013ab54:;
    r2 = _cfg_rd32((r0 + (r4 << 2u)));
    r5 = (r3 << 8u);
    r12 = r2;
    r2 = _cfg_rd32(r2);
    r2 = (r2) & ~(0xffu);
    r2 = (r2) | (r1);
    r5 = (r5) & (0xff00u);
    r2 = (r2) & ~(0xff00u);
    r2 = (r2) | (r5);
    _cfg_wr32(r12, r2); r5 = 0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013ab54; }
L_0013ab84:;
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

// DECOMP_FUNC(0x00156b60, 152)
extern "C" u32 __h18_lift_00156b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156b60");
extern "C" u32 __h18_lift_00156b60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32(r0);
    r8 = 0x0u;
    sp = (sp) - (0x10u);
    r0 = (r1) + (0x4u);
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r2) + (r0); }
    r0 = _cfg_rd32(r1);
    if (Z) { r4 = r8; }
    r5 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00156be0; }
L_00156b9c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r0) + (r4); }
    if (Z) { r1 = r8; }
    r2 = _cfg_rd32((r1 + 0x18u));
    r0 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (r0) + (r2);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = r7;
    r0 = sp;
    r0 = __h18_call_0015bcac(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00156b9c; }
L_00156be0:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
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

// DECOMP_FUNC(0x0015bf68, 152)
extern "C" u32 engine_func_0015bf68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r5 = r1;
    r1 = 0x52415743u;
    r6 = r2;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0015bff4; }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1000000u, N, Z, C, V);
    if (!Z) { goto L_0015bff4; }
    r0 = r5;
    _cfg_wr32(r4, r5);
    r0 = engine_func_001556f4(r0, r1, r2, r3);
    r1 = r0;
    r1 = (r1) + (0x8u);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r1);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xcu), r0);
    if (Z) { goto L_0015bff4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015bff4; }
    r6 = _cfg_rd32(r4);
    r0 = r6;
    r0 = engine_func_002a7dd8(r0, r1, r2, r3);
    r1 = 0x54415743u;
    r0 = _cfg_rd32((r6 + r0));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0015bff4; }
    r0 = _cfg_rd32(r4);
    r0 = engine_func_002a7dd8(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    r0 = (r0) + (r5);
    _cfg_wr32((r4 + 0x8u), r0);
L_0015bff4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d0b4, 152)
extern "C" u32 __h18_lift_0015d0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d0b4");
extern "C" u32 __h18_lift_0015d0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x44u);
    r8 = r0;
    r6 = r1;
    r5 = r2;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r7 = (r8) + ((r6 << 3u));
    r0 = _cfg_rd32((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0015d568(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0015d5b4(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r7 + 0x34u), r0);
    r2 = r0;
    _cfg_wr32((r7 + 0x38u), r0);
    r0 = 0x4ead10u;
    r1 = r6;
    r0 = __h18_call_002a2d50(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r4 = (r8) + (0x44u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr32((r7 + 0x38u), r5);
    r0 = __h18_call_0015e1a4(r0, r1, r2, r3);
    r0 = 0x4ead10u;
    r2 = 0x1u;
    r1 = r6;
    r0 = __h18_call_002a2d50(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x001a8304, 152)
extern "C" u32 __h18_lift_001a8304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a8304");
extern "C" u32 __h18_lift_001a8304(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x44ea00u;
    r8 = 0x472480u;
    r0 = _cfg_rd32(r7);
    r4 = _cfg_rd8((r0 + 0x5f4u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a8374; }
    r6 = _cfg_rd32((r0 + 0x6f8u));
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = r5;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r8) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001a8368; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001a8390; }
    r0 = _cfg_rd32(r7);
    r1 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c5188(r0, r1, r2, r3);
L_001a8368:;
    r0 = _cfg_rd32(r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00288310(r0, r1, r2, r3);
L_001a8374:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = r5;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r8) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001a8390:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e266c, 152)
extern "C" u32 script_vm_func_001e266c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = engine_func_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    r5 = r0;
    if (Z) { goto L_001e26f8; }
    r0 = (r4) - (0x19u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C || Z) { goto L_001e2698; }
    (void)_cfg_sub_f(r4, 0x66u, N, Z, C, V);
    if (!Z) { goto L_001e26ac; }
L_001e2698:;
    r0 = 0x144u;
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001e26fc; }
L_001e26ac:;
    r0 = (r4) - (0x1fu);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C || Z) { goto L_001e26c0; }
    (void)_cfg_sub_f(r4, 0x67u, N, Z, C, V);
    if (!Z) { goto L_001e26d4; }
L_001e26c0:;
    r0 = 0x15au;
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001e26fc; }
L_001e26d4:;
    r0 = r4;
    r0 = script_vm_func_002705f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001e26f8; }
    r0 = (r5) + (r4);
    r0 = _cfg_rd8((r0 + 0xe14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e26fc; }
L_001e26f8:;
    r0 = 0x0u;
L_001e26fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001041d8, 156)
extern "C" u32 __h18_lift_001041d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001041d8");
extern "C" u32 __h18_lift_001041d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x464af0u;
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00104264; }
    r0 = _cfg_rd32((r5 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00104264; }
    r0 = (r5) + (0x80u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00104264; }
    r6 = 0x4dae60u;
    r0 = _cfg_rd32((r6 + 0x4u));
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x4u); }
    if (!Z) { _cfg_wr32((r6 + 0x8u), r0); }
    r0 = 0x464b70u;
    r0 = __h18_call_002c3568(r0, r1, r2, r3);
    r0 = 0x464b70u;
    r0 = __h18_call_001107f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x2u), r0);
L_00104264:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c7e0, 156)
extern "C" u32 func_0011c7e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = 0x1u;
    r7 = 0x10302u;
    r8 = 0x400dbu;
    r5 = 0x0u;
    r6 = r0;
    r2 = r7;
    r3 = r8;
    r0 = r5;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = func_001270ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x800u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xd820ebecu; }
    if (!Z && (N == V)) { goto L_0011c864; }
    r0 = _cfg_rd32((r6 + 0x28u));
    r2 = (sp) + (0xcu);
    r1 = 0x800u;
    _cfg_wr32((sp + 0x8u), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r5);
    }
    r2 = r7;
    r0 = 0x40b5d4u;
    r3 = r8;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r5);
    r0 = func_00126f24(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { _cfg_wr8((r6 + 0x19u), r4); }
L_0011c864:;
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

// DECOMP_FUNC(0x0012b728, 156)
extern "C" u32 __h18_lift_0012b728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012b728");
extern "C" u32 __h18_lift_0012b728(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r7 = r1;
    r6 = _cfg_rd32((r1 + 0xe0u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x10000002u; }
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_0012b7c0; }
L_0012b74c:;
    r1 = _cfg_rd32((r7 + 0xe4u));
    r0 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    r1 = _cfg_rd32((r7 + 0xc8u));
    if (Z) { r5 = r10; }
    r0 = (r7) + (0xc8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r1 = _cfg_rd32((r5 + 0x30u));
    r0 = (r5) + (0x30u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = __h18_call_0013d980(r0, r1, r2, r3);
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_00149d98(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_0012b74c; }
L_0012b7c0:;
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

// DECOMP_FUNC(0x0012f4ec, 156)
extern "C" u32 __h18_lift_0012f4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f4ec");
extern "C" u32 __h18_lift_0012f4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r3 = r0;
    r6 = 0x0u;
    (void)_cfg_sub_f(r3, 0xffu, N, Z, C, V);
    r0 = r5;
    r7 = 0x100u;
    r1 = (r4) + (0x8u);
    r2 = r6;
    if (C) { goto L_0012f528; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0012f558; }
L_0012f528:;
    r12 = (r7) - (0x1u);
L_0012f52c:;
    r8 = _cfg_rd8(r0);
    r2 = (r2) + (0x1u);
    _cfg_wr8(r1, r8);
    r1 = (r1 + 0x1u);
    { u32 _a = (r0 + 0x1u); u32 _wb = (r0 + 0x1u); r8 = _cfg_rd8(_a); r0 = _wb; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f558; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    r8 = r3;
    if (!C || Z) { r8 = r12; }
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (C && !Z) { goto L_0012f52c; }
L_0012f558:;
    r0 = (r5) + (r3);
    _cfg_wr8(r1, r6);
    r0 = _cfg_rd8((r0 - 0x1u));
    (void)_cfg_sub_f(r0, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0012f57c; }
    r0 = (r4) + (r3);
    r1 = 0x2fu;
    r3 = (r3) + (0x1u);
    _cfg_wr8((r0 + 0x8u), r1);
L_0012f57c:;
    r0 = (r4) + (r3);
    _cfg_wr8((r0 + 0x8u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013b46c, 156)
extern "C" u32 __h18_lift_0013b46c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0013b46c");
extern "C" u32 __h18_lift_0013b46c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x20u);
    r4 = r1;
    r9 = r0;
    r0 = (sp) + (0x40u);
    r6 = r2;
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = r3;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r9 = (sp) + (0x10u); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = (sp) + (0x14u); }
    r10 = r4;
    r4 = r6; _cfg_logic_f(r4, N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { r4 = (sp) + (0x18u); }
    if (Z) { r5 = 0x0u; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r7 = (sp) + (0x1cu); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r8 = (sp) + (0xcu); }
    _cfg_wr32((sp + 0xcu), r0);
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r1 = r0;
    r3 = r4;
    r2 = r10;
    r0 = r9;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = __h18_call_001482c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { 
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif
 }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = r4;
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

// DECOMP_FUNC(0x0014c8cc, 156)
extern "C" u32 ui_func_0014c8cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_001511e4(r0, r1, r2, r3);
    r3 = 0x421aa8u;
    r4 = 0x0u;
    _cfg_wr32((r0 + 0x48u), r4);
    _cfg_wr32((r0 + 0x4cu), r4);
    _cfg_wr32((r0 + 0x54u), r4);
    r2 = (r3) + (0x48u);
    _cfg_wr32(r0, r3);
    r1 = (r3) + (0x34u);
    _cfg_wr32((r0 + 0x50u), r2);
    _cfg_wr32((r0 + 0x44u), r1);
    _cfg_wr32((r0 + 0x58u), r4);
    r0 = (r0 + 0x58u);
    r1 = 0x150e88u;
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = (r0) + (0x98u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r1 = 0x150c1cu;
    r3 = 0x4u;
    r2 = 0xcu;
    r0 = (r0) + (0x40u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r0) - (0x130u);
    r1 = r2;
L_0014c934:;
    r3 = (r0) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    r12 = (r0) + ((r2 << 2u));
    _cfg_wr32((r3 + 0x8cu), r4);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x8cu), r4);
    if (N != V) { goto L_0014c934; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001564f8, 156)
extern "C" u32 __h18_lift_001564f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001564f8");
extern "C" u32 __h18_lift_001564f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x4u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { _cfg_wr8((r1 + 0x11u), r0); }
    if (Z) { goto L_00156590; }
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = 0x1u;
    r6 = (r4) + (0x70u);
    _cfg_wr8((r5 + 0x11u), r0);
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x30u), r5); }
    if (Z) { goto L_00156564; }
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156560; }
L_00156550:;
    r0 = r1;
    r1 = _cfg_rd32((r1 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00156550; }
L_00156560:;
    _cfg_wr32((r0 + 0x14u), r5);
L_00156564:;
    r0 = _cfg_rd16((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr16((r4 + 0x6u), r0); }
    _cfg_wr16((r5 + 0x12u), r0);
    r0 = _cfg_rd16((r4 + 0x6u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x6u), r0);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00156590:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158538, 156)
extern "C" u32 __h18_lift_00158538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158538");
extern "C" u32 __h18_lift_00158538(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r9 = r2;
    r1 = (r2) + ((r9 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r1 + 0x138u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001585cc; }
    r6 = r0;
    r0 = 0x40b7b0u;
    r5 = 0x0u;
    { u32 _a = (r0 + 0x58u); u32 _wb = (r0 + 0x58u); r8 = _cfg_rd32(_a); r0 = _wb; }
    r7 = _cfg_rd32((r0 + 0x4u));
L_00158570:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001585c8; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_001585b8; }
    (void)_cfg_sub_f(r5, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001585b8; }
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001585b8; }
    r0 = (r0) + (_cfg_asr32(r7, 1u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = r8; }
    if (!Z) { r1 = _cfg_rd32((r1 + r8)); }
    r2 = r1;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001585b8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    r4 = (r4 >> 1u);
    if (N != V) { goto L_00158570; }
L_001585c8:;
    r0 = 0x1u;
L_001585cc:;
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

// DECOMP_FUNC(0x001e294c, 156)
extern "C" u32 __h18_lift_001e294c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e294c");
extern "C" u32 __h18_lift_001e294c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r6 = 0x447a48u;
    r4 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = s[1];
    s[18] = s[2];
    s[16] = s[0];
    s[19] = 0x42480000u;
    sp = (sp) - (0x10u);
L_001e2974:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd8((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e29c4; }
    r0 = _cfg_rd16((r1 + 0x16u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { goto L_001e29c4; }
    s[3] = s[19];
    r1 = (r1) + (0x4u);
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[7] = s[3];
    r0 = sp;
    r0 = __h18_call_00280cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { { u32 _b = sp; s[16] = _cfg_rd32(_b + 0u); s[17] = _cfg_rd32(_b + 4u); s[18] = _cfg_rd32(_b + 8u); } }
L_001e29c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001e2974; }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    sp = (sp) + (0x10u);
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
