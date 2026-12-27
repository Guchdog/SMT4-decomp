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

extern "C" u32 __h18_call_00129138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00129138"); // 0x00129138
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244

extern "C" u32 __h18_call_00146df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146df8"); // 0x00146df8


extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_002582f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002582f8"); // 0x002582f8


extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_002a7060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7060"); // 0x002a7060
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a8d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8d68"); // 0x002a8d68


extern "C" u32 __h18_call_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d960"); // 0x0014d960
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8


extern "C" u32 __h18_call_001311d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001311d8"); // 0x001311d8
extern "C" u32 __h18_call_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0"); // 0x002b4fb0


extern "C" u32 __h18_call_0011bd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bd08"); // 0x0011bd08
extern "C" u32 __h18_call_0011bd78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bd78"); // 0x0011bd78
extern "C" u32 __h18_call_00127220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127220"); // 0x00127220
extern "C" u32 __h18_call_00128308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128308"); // 0x00128308
extern "C" u32 __h18_call_001283a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001283a0"); // 0x001283a0
extern "C" u32 __h18_call_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0"); // 0x00139ae0
extern "C" u32 __h18_call_00144200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144200"); // 0x00144200
extern "C" u32 __h18_call_00155bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155bd8"); // 0x00155bd8
extern "C" u32 __h18_call_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5e10"); // 0x002b5e10
extern "C" u32 __h18_call_002b5f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5f6c"); // 0x002b5f6c
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_0014d608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d608"); // 0x0014d608
extern "C" u32 __h18_call_00151fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151fa0"); // 0x00151fa0
extern "C" u32 __h18_call_00151fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151fc8"); // 0x00151fc8
extern "C" u32 __h18_call_00152170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152170"); // 0x00152170
extern "C" u32 __h18_call_0015e840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e840"); // 0x0015e840
extern "C" u32 __h18_call_0015e930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e930"); // 0x0015e930
extern "C" u32 __h18_call_001d2058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d2058"); // 0x001d2058
extern "C" u32 __h18_call_00297724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297724"); // 0x00297724
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d28"); // 0x002a6d28
extern "C" u32 __h18_call_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d58"); // 0x002a6d58
extern "C" u32 __h18_call_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8"); // 0x002ac5d8
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8


extern "C" u32 __h18_call_0028df98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028df98"); // 0x0028df98
extern "C" u32 __h18_call_0028e974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028e974"); // 0x0028e974
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218



extern "C" u32 __h18_call_00125174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00125174"); // 0x00125174
extern "C" u32 __h18_call_00138ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138ac4"); // 0x00138ac4
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_0013b808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b808"); // 0x0013b808
extern "C" u32 __h18_call_0013b844(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b844"); // 0x0013b844
extern "C" u32 __h18_call_0013b880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b880"); // 0x0013b880
extern "C" u32 __h18_call_0013b8bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b8bc"); // 0x0013b8bc
extern "C" u32 __h18_call_0013bef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bef4"); // 0x0013bef4
extern "C" u32 __h18_call_0013bf64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bf64"); // 0x0013bf64
extern "C" u32 __h18_call_0013bff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bff4"); // 0x0013bff4
extern "C" u32 __h18_call_0013c024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c024"); // 0x0013c024
extern "C" u32 __h18_call_00146d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146d58"); // 0x00146d58
extern "C" u32 __h18_call_001472a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001472a8"); // 0x001472a8
extern "C" u32 __h18_call_0014ad58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ad58"); // 0x0014ad58
extern "C" u32 __h18_call_0014b0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014b0f0"); // 0x0014b0f0
extern "C" u32 __h18_call_0014fc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fc74"); // 0x0014fc74
extern "C" u32 __h18_call_00153940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153940"); // 0x00153940
extern "C" u32 __h18_call_00155748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155748"); // 0x00155748
extern "C" u32 __h18_call_001557dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001557dc"); // 0x001557dc
extern "C" u32 __h18_call_00155808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155808"); // 0x00155808
extern "C" u32 __h18_call_0015582c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015582c"); // 0x0015582c
extern "C" u32 __h18_call_0015d160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015d160"); // 0x0015d160
extern "C" u32 __h18_call_0015d3a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d3a0"); // 0x0015d3a0
extern "C" u32 __h18_call_0015d3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d3fc"); // 0x0015d3fc
extern "C" u32 __h18_call_0015e7c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015e7c0"); // 0x0015e7c0
extern "C" u32 __h18_call_0018f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0018f554"); // 0x0018f554
extern "C" u32 __h18_call_001f9c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001f9c3c"); // 0x001f9c3c
extern "C" u32 __h18_call_001fb520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001fb520"); // 0x001fb520
extern "C" u32 __h18_call_00201040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00201040"); // 0x00201040
extern "C" u32 __h18_call_0020d4fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020d4fc"); // 0x0020d4fc
extern "C" u32 __h18_call_00220458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00220458"); // 0x00220458
extern "C" u32 __h18_call_002580a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002580a8"); // 0x002580a8
extern "C" u32 __h18_call_002582e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002582e8"); // 0x002582e8
extern "C" u32 __h18_call_0028686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028686c"); // 0x0028686c
extern "C" u32 __h18_call_00286928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286928"); // 0x00286928
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028df3c"); // 0x0028df3c
extern "C" u32 __h18_call_002916b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002916b8"); // 0x002916b8
extern "C" u32 __h18_call_00291950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291950"); // 0x00291950
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a232c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a232c"); // 0x002a232c
extern "C" u32 __h18_call_002a4cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4cb4"); // 0x002a4cb4
extern "C" u32 __h18_call_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84ec"); // 0x002a84ec
extern "C" u32 __h18_call_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8"); // 0x002acbd8
extern "C" u32 __h18_call_002ad4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4d0"); // 0x002ad4d0
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bbb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bbb2c"); // 0x002bbb2c
extern "C" u32 __h18_call_002bffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bffac"); // 0x002bffac
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1320"); // 0x002c1320
extern "C" u32 __h18_call_002c2430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2430"); // 0x002c2430
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002dfe88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfe88"); // 0x002dfe88
extern "C" u32 __h18_call_002fb0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002fb0d8"); // 0x002fb0d8
extern "C" u32 __h18_call_00357ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357ac8"); // 0x00357ac8


extern "C" u32 engine_func_00141080(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00141080
extern "C" u32 engine_func_002b4d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4d78
extern "C" u32 engine_func_002b5124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5124
extern "C" u32 engine_func_002b5148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5148
extern "C" u32 engine_func_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb0b4
extern "C" u32 engine_func_002bb218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb218
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 func_0014d278(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d278
extern "C" u32 func_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb5b4
extern "C" u32 script_vm_func_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c6c00


extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 engine_func_001511e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001511e4
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_00286880(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286880
extern "C" u32 func_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a49d0
extern "C" u32 script_vm_func_002919d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002919d4
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_00291c3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291c3c
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b85bc


// Batch 25 A: exact ARMv6K encodings and bounded post-return data.

// DECOMP_FUNC(0x001aa010, 68)
extern "C" u32 __h18_lift_001aa010(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001aa010");
extern "C" u32 __h18_lift_001aa010(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_00297724(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0xbcu));
    r2 = 0x2u;
    r0 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd16((r1 + r0));
    r1 = 0x4c4d44u;
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32(r0, s[0]);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00123484, 88)
extern "C" u32 __h18_lift_00123484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123484");
extern "C" u32 __h18_lift_00123484(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4c6290u;
    r4 = _cfg_rd32((r5 + 0xa0u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001234d4; }
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x12u), r0); }
    if (Z) { goto L_001234cc; }
    r2 = _cfg_rd32((r4 + 0x18u));
    r4 = (r4 + 0x18u);
    r3 = (~(0x19u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x1u;
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r3) + ((r1 << 2u));
    _cfg_wr8((r2 + r1), r0);
    _cfg_wr8((r5 + 0x18u), r0);
L_001234cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0013af88(r0, r1, r2, r3);
L_001234d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00125f7c, 88)
extern "C" u32 __h18_lift_00125f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00125f7c");
extern "C" u32 __h18_lift_00125f7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x4c5634u;
    r0 = 0x0u;
    r1 = r0;
    r3 = r0;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_00125f90:;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!C) { r2 = ((r1 << 4u)) - (r1); }
    if (C) { r2 = 0x0u; }
    if (!C) { r2 = (r12) + ((r2 << 3u)); }
    r4 = _cfg_rd8((r2 + 0x76u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125fbc; }
    r4 = _cfg_rd8((r2 + 0x74u));
    _cfg_logic_f((r4) & (0x4u), N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r2 + 0x76u), r3); }
L_00125fbc:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00125f90; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130d74, 88)
extern "C" u32 __h18_lift_00130d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130d74");
extern "C" u32 __h18_lift_00130d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x52415343u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_00130dc4; }
    r3 = _cfg_rd32((r1 + 0x8u));
    r12 = (r3) + (0xfe000000u);
    (void)_cfg_sub_f(r12, 0x20000u, N, Z, C, V);
    if (C && !Z) { goto L_00130dc4; }
    r12 = (r1) + (0xcu);
    s[5] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x20u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r12 = (r0) + (0xcu);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), s[5]);
    _cfg_wr32((r0 + 0x8u), r3);
    r0 = (r0) + (0x20u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
L_00130dc4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013f960, 88)
extern "C" u32 __h18_lift_0013f960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013f960");
extern "C" u32 __h18_lift_0013f960(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r0);
    r2 = 0x473500u;
    r4 = 0x0u;
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x80000001u, N, Z, C, V);
    if (Z) { goto L_0013f99c; }
    (void)_cfg_sub_f(r0, 0x80000002u, N, Z, C, V);
    if (!Z) { goto L_0013f9ac; }
    r2 = _cfg_rd32(r2);
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
    goto L_0013f9ac;
L_0013f99c:;
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_0013f9ac:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001471b4, 88)
extern "C" u32 __h18_lift_001471b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001471b4");
extern "C" u32 __h18_lift_001471b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00147204; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00147204; }
    r0 = 0x131eu;
    r0 = _cfg_rd16((r0 + r5));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xa0u));
    _cfg_wr16((r0 + 0x1eu), r4);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x40000000u);
    _cfg_wr32(r0, r1);
    r0 = 0x1u;
L_00147204:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001472a8, 88)
extern "C" u32 __h18_lift_001472a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001472a8");
extern "C" u32 __h18_lift_001472a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0xc8a0cffcu;
    r5 = 0xe0a0cc08u;
L_001472b8:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c1320(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (Z) { goto L_001472f0; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_001472b8; }
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001472b8;
L_001472f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00148210, 88)
extern "C" u32 __h18_lift_00148210(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00148210");
extern "C" u32 __h18_lift_00148210(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r7 = 0xc0104u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r7);
    r4 = (r4 + 0x80u);
    r8 = (r4) + (0x4u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r12);
    }
    r0 = (r6) | ((r5 << 14u));
    r6 = (r4) + (0x1cu);
    r0 = (r0) | (0x2u);
    { u32 _b = r6;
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

// DECOMP_FUNC(0x00153698, 88)
extern "C" u32 func_00153698(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    *reinterpret_cast<u16*>((t7 + 0x3au)) = static_cast<u16>(a2);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x400000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x0015f060, 88)
extern "C" u32 func_0015f060(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    *reinterpret_cast<u16*>((t7 + 0xa2u)) = static_cast<u16>(a2);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x10000000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x001924fc, 88)
extern "C" u32 script_vm_func_001924fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x001aa144, 88)
extern "C" u32 engine_func_001aa144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = func_00286880(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x14u) ? (0x5u) : (t0);
    u32 t2 = func_0028686c(t1, 0u, 0u, 0u);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = engine_func_00289640(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t5 = engine_func_00286928(t2, t3, t4, t1);
    return t5;
}

// DECOMP_FUNC(0x001ad328, 88)
extern "C" u32 __h18_lift_001ad328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad328");
extern "C" u32 __h18_lift_001ad328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_001ad378; }
    r2 = 0x43e2a8u;
    r3 = (r0) + ((r0 << 2u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r3) + ((r0 << 3u));
    r1 = (r1) + (0x20u);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x1f8u);
    r2 = (r0) + (0x20u);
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
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
    r1 = _cfg_rd8((r0 + 0x16u));
    r1 = (r1) | (0x1u);
    _cfg_wr8((r0 + 0x16u), r1);
    r0 = 0x1u;
L_001ad378:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dce70, 88)
extern "C" u32 __h18_lift_001dce70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dce70");
extern "C" u32 __h18_lift_001dce70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r4 = 0x0u;
    if (Z) { goto L_001dcec4; }
L_001dce80:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x238u));
    r0 = __h18_call_002916b8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_001dce80; }
    r1 = _cfg_rd32((r5 + 0x228u));
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x24u), r0);
    _cfg_wr32((r5 + 0x28u), r0);
    _cfg_wr32((r5 + 0x2cu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x30u), r0);
    if (!Z) { _cfg_wr32(r1, r0); }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291950(r0, r1, r2, r3);
L_001dcec4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dcec8, 88)
extern "C" u32 __h18_lift_001dcec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dcec8");
extern "C" u32 __h18_lift_001dcec8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r4 = 0x0u;
    if (Z) { goto L_001dcf1c; }
L_001dced8:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x238u));
    r0 = __h18_call_002916b8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_001dced8; }
    r1 = _cfg_rd32((r5 + 0x228u));
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x24u), r0);
    _cfg_wr32((r5 + 0x28u), r0);
    _cfg_wr32((r5 + 0x2cu), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x30u), r0);
    if (!Z) { _cfg_wr32(r1, r0); }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00291950(r0, r1, r2, r3);
L_001dcf1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f3600, 88)
extern "C" u32 __h18_lift_001f3600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001f3600");
extern "C" u32 __h18_lift_001f3600(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002582f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f3654; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001f3648; }
L_001f362c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = __h18_call_002582f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_001f362c; }
L_001f3648:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002582f8(r0, r1, r2, r3);
L_001f3654:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00115b74, 92)
extern "C" u32 __h18_lift_00115b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00115b74");
extern "C" u32 __h18_lift_00115b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4dad80u;
    r1 = 0x464af0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00115bb8; }
    r2 = (r1) + (0x84u);
    r3 = _cfg_rd32(r2);
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { goto L_00115bb8; }
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00115bb8; }
    r0 = _cfg_rd32((r2 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8(r1, r0); }
    if (Z) { goto L_00115bc4; }
L_00115bb8:;
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
    return __h18_call_00125174(r0, r1, r2, r3);
L_00115bc4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011bd1c, 92)
extern "C" u32 __h18_lift_0011bd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bd1c");
extern "C" u32 __h18_lift_0011bd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (sp) + (0x4u);
    r0 = __h18_call_001283a0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_0011bd40; }
    r1 = 0x11bd3cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_0011bd40:;
    r0 = sp;
    r2 = 0x130000u;
    r1 = 0x4u;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r1 = 0x11bd58u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd8((sp + 0x4u));
    /* nop/hint */
    r0 = __h18_call_00128308(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x2u));
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    if (!Z) { 
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0xf80000" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0xf80000u, r0, r1, r2, r3);
#endif
 }
    return __h18_call_0011bd78(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0011d5b4, 92)
extern "C" u32 __h18_lift_0011d5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d5b4");
extern "C" u32 __h18_lift_0011d5b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r3;
    r4 = _cfg_get_tls();
    r0 = 0x10040u;
    r4 = (r4) + (0x80u);
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0011d604; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0011d604:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121944, 92)
extern "C" u32 __h18_lift_00121944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00121944");
extern "C" u32 __h18_lift_00121944(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012199c; }
    r4 = _cfg_rd32((r5 + 0x8u));
    r0 = (r5) + (0x8u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00121984; }
L_00121968:;
    r0 = r4;
    r4 = _cfg_rd32(r4);
    r0 = (r0) - (0x13cu);
    r0 = __h18_call_001311d8(r0, r1, r2, r3);
    r0 = (r5) + (0x8u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00121968; }
L_00121984:;
    r1 = (r5) + (0x18u);
    r0 = r5;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002b4fb0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x10u), r0);
L_0012199c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012954c, 92)
extern "C" u32 __h18_lift_0012954c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0012954c");
extern "C" u32 __h18_lift_0012954c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r3;
    r4 = _cfg_get_tls();
    r0 = 0x50100u;
    r4 = (r4) + (0x80u);
    r2 = (r4) + (0x4u);
    _cfg_wr32(r4, r0);
    r0 = r2;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r0 = 0x471ba4u;
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0012959c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0012959c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130d18, 92)
extern "C" u32 __h18_lift_00130d18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130d18");
extern "C" u32 __h18_lift_00130d18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x16cu), r0);
    _cfg_wr32((r4 + 0x170u), r0);
    _cfg_wr32((r4 + 0x174u), r0);
    _cfg_wr32((r4 + 0x184u), r0);
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r0);
    r0 = (r4) + (0x17cu);
    r2 = (r2 >> 2u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x20u;
    r1 = (r4) + (0x34u);
    r0 = r4;
    r0 = __h18_call_00144200(r0, r1, r2, r3);
    r2 = 0x21u;
    r1 = (r4) + (0xe8u);
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_00144200(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x18du), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001318f4, 92)
extern "C" u32 __h18_lift_001318f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001318f4");
extern "C" u32 __h18_lift_001318f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[4112];
    _cfg_zero_sp(sp_buf, 4112u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 4112));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0xf90u);
    r4 = r0;
    r5 = sp;
    r0 = r5;
    r0 = __h18_call_0013bef4(r0, r1, r2, r3);
    r2 = 0x76cu;
    r1 = (r5) + (0xcu);
    r0 = r4;
    r0 = __h18_call_00138ac4(r0, r1, r2, r3);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0xee4u), r1);
    r0 = __h18_call_001472a8(r0, r1, r2, r3);
    r0 = __h18_call_0013bff4(r0, r1, r2, r3);
    r0 = __h18_call_0013c024(r0, r1, r2, r3);
    r1 = r5;
    r0 = (sp) + (0xf80u);
    r0 = __h18_call_0013bf64(r0, r1, r2, r3);
    sp = (sp) + (0xf90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146660, 92)
extern "C" u32 __h18_lift_00146660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00146660");
extern "C" u32 __h18_lift_00146660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xd8a103f9u; }
    if (!Z) { goto L_001466b0; }
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x0u;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0xd92103fbu; }
L_001466b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147d00, 92)
extern "C" u32 __h18_lift_00147d00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147d00");
extern "C" u32 __h18_lift_00147d00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x20u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_0014fc74(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00148268, 92)
extern "C" u32 __h18_lift_00148268(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00148268");
extern "C" u32 __h18_lift_00148268(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r5 = _cfg_rd32((sp + 0x20u));
    r4 = _cfg_get_tls();
    r0 = 0xf0100u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd8((sp + 0x8u));
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = 0x4656b0u;
    _cfg_wr32((r4 + 0x10u), r3);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_001482b4; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_001482b4:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001523d8, 92)
extern "C" u32 __h18_lift_001523d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001523d8");
extern "C" u32 __h18_lift_001523d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = (r0) + (0x1c4u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r4) + (0x8u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00152418; }
L_00152400:;
    r1 = _cfg_rd32((r0 - 0x50u));
    r0 = _cfg_rd32(r0);
    r5 = (r5) + (r1);
    r1 = (r4) + (0x8u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00152400; }
L_00152418:;
    /* nop/hint */
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = (r0) + (0x1c4u);
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00159ee4, 92)
extern "C" u32 __h18_lift_00159ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00159ee4");
extern "C" u32 __h18_lift_00159ee4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e7c0u;
    r0 = _cfg_rd8s((r4 + 0x1u));
    r1 = _cfg_rd8s((r4 + 0x3u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00159f2c; }
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a232c(r0, r1, r2, r3); }
    r0 = 0x1ff81000u;
    r1 = _cfg_rd8s((r0 + 0xc0u));
    r0 = 0x4e6f14u;
    _cfg_wr8((r4 + 0x4u), r1);
    r0 = __h18_call_00146d58(r0, r1, r2, r3);
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015d160(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5u), r0);
L_00159f2c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d3a0, 92)
extern "C" u32 func_0015d3a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t7 + 0xa0u)));
    u32 t9 = (t8 & ~(0xffu));
    *reinterpret_cast<u16*>((t7 + 0xa0u)) = static_cast<u16>(t9);
    u32 t10 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t11 = (t10 | 0x10000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t11);
    return 0x1u;
}

// DECOMP_FUNC(0x001ecad8, 92)
extern "C" u32 __h18_lift_001ecad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ecad8");
extern "C" u32 __h18_lift_001ecad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r6 = 0xeu;
    r4 = 0x0u;
    r0 = __h18_call_0028686c(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r2 = r0;
    r3 = r6;
    r1 = r7;
    r0 = r8;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_00286928(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00120ce4, 96)
extern "C" u32 __h18_lift_00120ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00120ce4");
extern "C" u32 __h18_lift_00120ce4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r4 = r1;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00120d40; }
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x7u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x33u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0x10u), r6);
    r1 = r0;
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = r5;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = 0x1u;
L_00120d40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012f708, 96)
extern "C" u32 engine_func_0012f708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb218(a0, a1, a2, a3);
    u32 t1 = engine_func_002b5148(t0, 0x5u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x184u)));
    *reinterpret_cast<u32*>((t1 + 0xcu)) = static_cast<u32>(t2);
    *reinterpret_cast<u8*>((t1 + 0x4u)) = static_cast<u8>(0x32u);
    *reinterpret_cast<u32*>((t1 + 0x10u)) = static_cast<u32>(a0);
    u32 t3 = engine_func_002b5124(t0, t1, 0u, 0u);
    u32 t4 = engine_func_002bb0b4(t0, 0x1u, 0u, 0u);
    u32 t5 = engine_func_002b4d78(t0, t4, 0u, 0u);
    *reinterpret_cast<u32*>((a0 + 0x21cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x218u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0013aef0, 96)
extern "C" u32 __h18_lift_0013aef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_0013aef0");
extern "C" u32 __h18_lift_0013aef0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r12 = _cfg_rd32((sp + 0x10u));
    r4 = _cfg_get_tls();
    r6 = 0x20084u;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r6);
    r4 = (r4 + 0x80u);
    lr = (r4) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r5) | ((r12 << 14u));
    r5 = (r4) + (0xcu);
    r1 = (r1) | (0x2u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x400u;
    r1 = (r1) | ((r12 << 14u));
    r5 = (r4) + (0x14u);
    r1 = (r1) | (0x2u);
    { u32 _b = r5;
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
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013f68c, 96)
extern "C" u32 __h18_lift_0013f68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013f68c");
extern "C" u32 __h18_lift_0013f68c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r6 = r0;
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = 0x0u; }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_0014b0f0(r0, r1, r2, r3);
    r4 = (r4) | (r0);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = 0x1u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0013f6e4; }
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0014ad58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = (r4) | (0x8u); }
L_0013f6e4:;
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001419bc, 96)
extern "C" u32 engine_func_001419bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_0014d278(t1, a1, a2, a3);
    if (t2 == 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>(t2));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x2u)));
    *reinterpret_cast<u32*>((a1 + 0x4u)) = static_cast<u32>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x4u)));
    *reinterpret_cast<u32*>((a1 + 0x8u)) = static_cast<u32>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x6u)));
    *reinterpret_cast<u32*>((a1 + 0xcu)) = static_cast<u32>(t6);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x8u)));
    *reinterpret_cast<u32*>((a1 + 0x10u)) = static_cast<u32>(t7);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0xau)));
    *reinterpret_cast<u32*>((a1 + 0x14u)) = static_cast<u32>(t8);
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0xcu)));
    *reinterpret_cast<u32*>((a1 + 0x18u)) = static_cast<u32>(t9);
    return 0x1u;
}

extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
// DECOMP_FUNC(0x00153408, 96)
extern "C" u32 __h18_lift_00153408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153408");
extern "C" u32 __h18_lift_00153408(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015345c; }
    r0 = 0x131au;
    r0 = _cfg_rd16((r0 + r4));
    r0 = (r0) & (0x1u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xb0u));
    _cfg_wr32((r0 + 0x34u), s[16]);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x40000u);
    _cfg_wr32(r0, r1);
    r0 = 0x1u;
L_0015345c:;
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


// DECOMP_FUNC(0x001536f0, 96)
extern "C" u32 func_001536f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    *reinterpret_cast<u16*>((t7 + 0x3cu)) = static_cast<u16>(a2);
    *reinterpret_cast<u16*>((t7 + 0x3eu)) = static_cast<u16>(a3);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x800000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x00155584, 96)
extern "C" u32 __h18_lift_00155584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155584");
extern "C" u32 __h18_lift_00155584(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x12cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001555dc; }
    r1 = (r4) + (0x8cu);
    r0 = (r4) + (0xfcu);
    r0 = __h18_call_002a84ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001555d4; }
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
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
    r1 = (r4) + (0xfcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r1 = (r0) + (0x20u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x128u), r0);
    r0 = (r4) + (0x11cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001555d4:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x12cu), r0);
L_001555dc:;
    r0 = (r4) + (0xfcu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001953a8, 96)
extern "C" u32 __h18_lift_001953a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001953a8");
extern "C" u32 __h18_lift_001953a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r6);
    r3 = 0x0u;
    r4 = 0x4bce8cu;
    r0 = r3;
L_001953b8:;
    r2 = 0x0u;
    r12 = (r4) + ((r3 << 2u));
    r1 = r2;
    _cfg_wr32((r12 + 0x26cu), r0);
    r12 = (r4) + ((r3 << 8u));
L_001953cc:;
    r5 = (r12) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r1 = (r1) + (0x2u);
    r6 = (r12) + ((r2 << 2u));
    _cfg_wr32((r5 + 0x284u), r0);
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r6 + 0x284u), r0);
    if (N != V) { goto L_001953cc; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001953b8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a82a4, 96)
extern "C" u32 __h18_lift_001a82a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a82a4");
extern "C" u32 __h18_lift_001a82a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_001d2058(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a82f8; }
    r2 = _cfg_rd32((r1 + 0x18u));
    r3 = 0x472480u;
    r2 = (r2) + ((r2 << 1u));
    r2 = (r3) + ((r2 << 3u));
    r2 = _cfg_rd8((r2 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a82f8; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r1 + 0x28u), r0);
L_001a82f8:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed560, 96)
extern "C" u32 __h18_lift_001ed560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ed560");
extern "C" u32 __h18_lift_001ed560(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x43e188u;
    r6 = r1;
    r8 = 0x0u;
    r7 = r2;
    r4 = _cfg_rd32((r0 + 0x4u));
    r1 = r5;
    r0 = r4;
    _cfg_wr8((r4 + 0x2cu), r8);
    r0 = __h18_call_0028df98(r0, r1, r2, r3);
    r12 = (sp) + (0x4u);
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = r5;
    r2 = r7;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0028e974(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0011bca4, 100)
extern "C" u32 __h18_lift_0011bca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bca4");
extern "C" u32 __h18_lift_0011bca4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (sp) + (0x4u);
    r0 = __h18_call_001283a0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_0011bcc8; }
    r1 = 0x11bcc4u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_0011bcc8:;
    r0 = sp;
    r2 = 0x130000u;
    r1 = 0x4u;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r1 = 0x11bce0u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd8((sp + 0x4u));
    /* nop/hint */
    r0 = __h18_call_00128308(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x1u));
    sp = (sp) + (0xcu);
    r0 = (r0) & (0x1u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    sp += 4u;
    return r0;
    if (!Z) { 
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0xf80000" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0xf80000u, r0, r1, r2, r3);
#endif
 }
    return __h18_call_0011bd08(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001238f8, 100)
extern "C" u32 __h18_lift_001238f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001238f8");
extern "C" u32 __h18_lift_001238f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_00123924; }
    r12 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r12);
    _cfg_wr32((r0 + 0xcu), r12);
    r4 = (~(0x0u));
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x10u), r12);
    _cfg_wr32((r0 + 0x4u), r12);
    _cfg_wr32(r0, r12);
L_00123924:;
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00123958; }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = (r5) + (r6);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r5);
L_00123958:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001286a4, 100)
extern "C" u32 __h18_lift_001286a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001286a4");
extern "C" u32 __h18_lift_001286a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x28u;
    r3 = 0x24u;
    _cfg_wr16(r0, r2);
    _cfg_wr16((r0 + 0x2u), r3);
    r1 = 0x91u;
    _cfg_wr16((r0 + 0x4u), r2);
    _cfg_wr16((r0 + 0x6u), r1);
    _cfg_wr16((r0 + 0x8u), r1);
    _cfg_wr16((r0 + 0xau), r1);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0xcu), r1);
    r1 = 0x8du;
    s[0] = 0x0u;
    _cfg_wr16((r0 + 0xeu), r1);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[1] = 0x3fc00000u;
    s[2] = 0x430d0000u;
    _cfg_wr32((r0 + 0x20u), s[0]);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x00132894, 100)
extern "C" u32 __h18_lift_00132894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00132894");
extern "C" u32 __h18_lift_00132894(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_001328f0; }
L_001328cc:;
    r2 = (r5) + ((r0 << 1u));
    r3 = _cfg_rd8(r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { r2 = _cfg_rd8((r2 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r2, r6, N, Z, C, V); }
    if (Z) { goto L_001328f4; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_001328cc; }
L_001328f0:;
    r0 = 0x0u;
L_001328f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00147930, 100)
extern "C" u32 __h18_lift_00147930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147930");
extern "C" u32 __h18_lift_00147930(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r4 = (sp) + (0x40u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    r4 = 0x472a88u;
    r3 = (r3) | ((r5 << 16u));
    r5 = (r6) | ((r7 << 16u));
    r9 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r9);
    r9 = _cfg_rd32((r9 + 0x1cu));
    _cfg_wr32(sp, r12);
    r12 = 0x4u;
    _cfg_wr32((sp + 0x1cu), r9);
    _cfg_wr8(sp, r12);
    r12 = _cfg_rd8(r4);
    r4 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x3u), r12);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r8);
    }
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002a4cb4(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0014c818, 100)
extern "C" u32 func_0014c818(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_001511e4(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x44u);
    *reinterpret_cast<u32*>((t1 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(0x0u);
    u32 t2 = (0x4219c4u + 0x30u);
    *reinterpret_cast<u32*>((t0 + 0x54u)) = static_cast<u32>(0x0u);
    u32 t3 = (0x4219c4u + 0x44u);
    *reinterpret_cast<u32*>((t0 + 0x44u)) = static_cast<u32>(t2);
    *reinterpret_cast<u32*>((t0 + 0x50u)) = static_cast<u32>(t3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x4219c4u);
    u32 t4 = (t0 + 0x78u);
    *reinterpret_cast<u32*>((t0 + 0x58u)) = static_cast<u32>(0x0u);
    u32 t5 = func_002a49d0(t4, t2, t3, 0x4219c4u);
    *reinterpret_cast<u8*>((t0 + 0x8cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8du)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8eu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8fu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x90u)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0015dc64, 100)
extern "C" u32 __h18_lift_0015dc64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015dc64");
extern "C" u32 __h18_lift_0015dc64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r5 = r1;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0015e7c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015dcc0; }
    r0 = _cfg_rd32((r4 + 0x754u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_0015dcbc; }
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x358u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r0 = (sp) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0xd60u), r0);
    r0 = _cfg_rd32((r4 + 0x754u));
    r0 = (r0) | (0x9u);
    _cfg_wr32((r4 + 0x754u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0015dcbc:;
    r0 = 0x1u;
L_0015dcc0:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a9408, 100)
extern "C" u32 __h18_lift_001a9408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a9408");
extern "C" u32 __h18_lift_001a9408(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x448c20u;
    r0 = 0x0u;
    s[0] = 0x0u;
    r2 = r0;
    r3 = _cfg_rd32(r1);
    _cfg_wr32(r3, r0);
    _cfg_wr32((r3 + 0x4u), r0);
    _cfg_wr8((r3 + 0x8u), r0);
    _cfg_wr8((r3 + 0x9u), r0);
L_001a942c:;
    r1 = (r3) + ((r2 << 5u));
    r2 = (r2) + (0x1u);
    _cfg_wr8((r1 + 0xcu), r0);
    r1 = (r1 + 0xcu);
    (void)_cfg_sub_f(r2, 0x20u, N, Z, C, V);
    _cfg_wr32((r1 + 0x14u), s[0]);
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r1 + 0xcu), r0);
    _cfg_wr16((r1 + 0x10u), r0);
    _cfg_wr16((r1 + 0x12u), r0);
    if (N != V) { goto L_001a942c; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c1cc8, 100)
extern "C" u32 __h18_lift_001c1cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c1cc8");
extern "C" u32 __h18_lift_001c1cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x18u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x2u;
    r1 = _cfg_rd32((r0 + 0xbcu));
    r4 = (r0) + (0x20u);
    r2 = (r5) + ((r2 << 2u));
    r3 = 0x1u;
    r1 = _cfg_rd16((r1 + r2));
    r2 = 0x4c4d44u;
    r1 = _cfg_rd32((r2 + (r1 << 2u)));
    _cfg_wr8((r12 + r4), r3);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c1d84, 100)
extern "C" u32 __h18_lift_001c1d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c1d84");
extern "C" u32 __h18_lift_001c1d84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r0 + 0xbcu));
    r5 = 0x2u;
    r4 = _cfg_rd32((r0 + 0x1cu));
    r12 = (r5) + ((r12 << 2u));
    r3 = (r0) + (0x20u);
    r1 = _cfg_rd16((r1 + r12));
    r12 = 0x4c4744u;
    r2 = 0x0u;
    r1 = _cfg_rd32((r12 + (r1 << 2u)));
    _cfg_wr8((r4 + r3), r2);
    r2 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x3cu), r1);
    r1 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c291c, 100)
extern "C" u32 engine_func_001c291c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x14u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(t1); }
    u32 t2 = func_0028686c(t0, t1, a2, a3);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = engine_func_00289640(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t5 = engine_func_00286928(t2, t3, t4, 0x7u);
    return t5;
}

// DECOMP_FUNC(0x001d33ac, 100)
extern "C" u32 __h18_lift_001d33ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d33ac");
extern "C" u32 __h18_lift_001d33ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bffac(r0, r1, r2, r3);
    r6 = 0x447a98u;
    r0 = _cfg_rd32(r6);
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d3404; }
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3404; }
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d3404; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return __h18_call_002dfe88(r0, r1, r2, r3);
L_001d3404:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dc808, 100)
extern "C" u32 engine_func_001dc808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[12] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_00286880(t0, 0u, 0u, 0u);
    u32 t2 = (t1 == 0x14u) ? (0x5u) : (t1);
    u32 t3 = func_0028686c(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t5 = engine_func_00289640(t4, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x1u);
    u32 t6 = engine_func_00286928(t3, t4, t5, t2);
    return t6;
}

// DECOMP_FUNC(0x001dfadc, 100)
extern "C" u32 __h18_lift_001dfadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001dfadc");
extern "C" u32 __h18_lift_001dfadc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dfb34; }
    r0 = (r4) + (0x4u);
    s[2] = 0x3f800000u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { r0 = (~(0x0u)); }
    if (!C || Z) { goto L_001dfb38; }
L_001dfb34:;
    r0 = 0x0u;
L_001dfb38:;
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

// DECOMP_FUNC(0x001f63d8, 100)
extern "C" u32 __h18_lift_001f63d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001f63d8");
extern "C" u32 __h18_lift_001f63d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r6);
    r4 = 0x0u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    r1 = (r7) & ~(r0); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = 0x1u; }
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { r4 = (~(0x0u)); }
    if (Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001f6434; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
    r1 = _cfg_rd16((r4 + 0x24u));
    r4 = (r0) - (r1);
L_001f6434:;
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

// DECOMP_FUNC(0x0010f73c, 104)
extern "C" u32 __h18_lift_0010f73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f73c");
extern "C" u32 __h18_lift_0010f73c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x471b54u;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010f794; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f794; }
    r0 = (r1) + (0xf00u);
    r0 = (r0) + (0xffu);
    r1 = r4;
    r2 = (((r0 >> 12u)) >= 32u ? 0u : ((r2) >> (((r0 >> 12u)) & 31u)));
    r0 = 0x4e6ef0u;
    r2 = (((r2 << 12u)) >= 32u ? 0u : ((r2) << (((r2 << 12u)) & 31u)));
    r3 = 0x0u;
    r0 = __h18_call_002bbb2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd8601837u; }
    if (Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x10u), r0);
L_0010f794:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001218dc, 104)
extern "C" u32 __h18_lift_001218dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001218dc");
extern "C" u32 __h18_lift_001218dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x1f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121904; }
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x1f7u), r1);
    r0 = __h18_call_00146df8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r5 + 0x1f4u), r1);
L_00121904:;
    r4 = _cfg_rd32((r5 + 0x1e0u));
    r0 = (r5) + (0x1e0u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00121938; }
L_00121914:;
    r1 = (r4) - (0x4u);
    r0 = r4;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) - (0x4u);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r5) + (0x1e0u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00121914; }
L_00121938:;
    r0 = (~(0x0u));
    _cfg_wr32((r5 + 0x1ccu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012939c, 104)
// DECOMP_FUNC(0x0012939c, 104)
extern "C" u32 __h18_lift_0012939c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012939c");
extern "C" u32 __h18_lift_0012939c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e7c0u;
    r0 = _cfg_rd8s(r4);
    r1 = _cfg_rd8s((r4 + 0x1u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_001293f0; }
    r0 = 0x4e6f64u;
    r1 = 0x1u;
    r0 = __h18_call_00129138(r0, r1, r2, r3);
    r0 = 0x1ff81000u;
    r1 = _cfg_rd8s((r0 + 0xc0u));
    r0 = 0x4e6f14u;
    _cfg_wr8((r4 + 0x4u), r1);
    r0 = __h18_call_00146d58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1u), r0);
    _cfg_wr8((r4 + 0x2u), r0);
    __sync_synchronize();
    r0 = (r4) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4244(r0, r1, r2, r3);
L_001293f0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013188c, 104)
extern "C" u32 engine_func_0013188c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421e24u);
    u32 t0 = engine_func_00141080(a0, 0x1u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4cu)));
    if (t1 != 0x0u) {
        u32 t2 = script_vm_func_002c6c00(t1, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((a0 + 0x4cu)) = static_cast<u32>(0x0u);
    }
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x48u)));
    if (t3 != 0x0u) {
        u32 t4 = engine_func_002c4360(t3, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((a0 + 0x48u)) = static_cast<u32>(0x0u);
    }
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    if (t5 != 0x0u) {
        u32 t6 = engine_func_002c4360(t5, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(0x0u);
    }
    return a0;
}

// DECOMP_FUNC(0x00137138, 104)
extern "C" u32 __h18_lift_00137138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00137138");
extern "C" u32 __h18_lift_00137138(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e330u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00137198; }
    r3 = 0x28u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00137198; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
L_00137198:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013e5a4, 104)
extern "C" u32 __h18_lift_0013e5a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e5a4");
extern "C" u32 __h18_lift_0013e5a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013e600; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    s[0] = 0x3f000000u;
    _cfg_wr8((r0 + 0x9u), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    r1 = 0x421194u;
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r5);
L_0013e600:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013ecc4, 104)
extern "C" u32 __h18_lift_0013ecc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ecc4");
extern "C" u32 __h18_lift_0013ecc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ed20; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    s[0] = 0x3f000000u;
    _cfg_wr8((r0 + 0x9u), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    r1 = 0x421244u;
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r5);
L_0013ed20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013ed2c, 104)
extern "C" u32 __h18_lift_0013ed2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ed2c");
extern "C" u32 __h18_lift_0013ed2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ed88; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr8((r0 + 0x8u), r1);
    s[0] = 0x3f000000u;
    _cfg_wr8((r0 + 0x9u), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    r1 = 0x421304u;
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r5);
L_0013ed88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f54c, 104)
extern "C" u32 __h18_lift_0014f54c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0014f54c");
extern "C" u32 __h18_lift_0014f54c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r7 = _cfg_rd32((sp + 0x1cu));
    r4 = _cfg_get_tls();
    r5 = 0x1000c0u;
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16((r4 + 0xcu), r1);
    r2 = _cfg_get_tls();
    r5 = (r2) + (0x180u);
    r1 = (r12) | ((r1 << 14u));
    { u32 _b = r5;
    r6 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) | (0x2u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0014f5ac; }
    r0 = _cfg_rd16((r4 + 0x8u));
    _cfg_wr16(r7, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0014f5ac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001533a0, 104)
extern "C" u32 func_001533a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((0x131au + a0)));
    u32 t2 = (t1 & 0x1u);
    u32 t3 = (t2 + (t2 << 0x1u));
    u32 t4 = (a0 + (t3 << 0x5u));
    u32 t5 = (t4 + (a1 << 0x2u));
    u32 t6 = (t5 + 0x1000u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0xb0u)));
    u32 t8 = (t7 + 0x4u);
    *reinterpret_cast<u8*>((t7 + 0x38u)) = static_cast<u8>(a2);
    if (a2 == 0x0u) { *reinterpret_cast<u8*>((t8 + 0x35u)) = static_cast<u8>(a3); }
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t10 = (t9 | 0x20000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t10);
    return 0x1u;
}

// DECOMP_FUNC(0x001573d4, 104)
extern "C" u32 __h18_lift_001573d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573d4");
extern "C" u32 __h18_lift_001573d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[2] = 0x3f800000u;
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_001573f8; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_001573f8:;
    r3 = _cfg_rd8((r0 + 0x22u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0x22u), r1); }
    s[1] = _cfg_rd32((r0 + 0x3cu));
    if (!Z) { r2 = 0x1u; }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { _cfg_wr32((r0 + 0x3cu), s[0]); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00157430; }
    r1 = _cfg_rd16((r0 + 0x20u));
    r1 = (r1) | (0x20u);
    _cfg_wr16((r0 + 0x20u), r1);
L_00157430:;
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

// DECOMP_FUNC(0x001fc1a4, 104)
extern "C" u32 __h18_lift_001fc1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fc1a4");
extern "C" u32 __h18_lift_001fc1a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cda0u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001fc200; }
    r2 = 0x0u;
    r12 = 0x2u;
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32(r1, r12);
    r3 = 0x1u;
    _cfg_wr8((r1 + 0xcu), r2);
    r0 = (r1) + (0x10u);
    _cfg_wr8((r1 + 0x10u), r3);
    r1 = 0x447e88u;
    r1 = _cfg_rd32(r1);
    r12 = (r1) + (0x1cu);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r12 = (r0) + (0x4u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r12 = (r0) + (0x10u);
    r1 = _cfg_rd32((r1 + 0x4cu));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8((r0 + 0x18u), r3);
L_001fc200:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012a6ec, 108)
extern "C" u32 __h18_lift_0012a6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a6ec");
extern "C" u32 __h18_lift_0012a6ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4656c8u;
    sp = (sp) - (0x8u);
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a74c; }
    r0 = sp;
    r0 = __h18_call_0013b880(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0012a74c; }
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0013b808(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0012a74c; }
    r0 = _cfg_rd8(sp);
    r1 = _cfg_rd8((sp + 0x4u));
    r0 = (r0) | (r1);
    _cfg_wr8((r4 + 0x1u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0013b844(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { r0 = __h18_call_0013b8bc(r0, r1, r2, r3); }
L_0012a74c:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001390c0, 108)
extern "C" u32 __h18_lift_001390c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001390c0");
extern "C" u32 __h18_lift_001390c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139124; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139110; }
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x8u), r5); }
    if (Z) { _cfg_wr32((r4 + 0xcu), r5); }
    if (Z) { goto L_00139110; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x20" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x20u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x4eac5cu;
    r1 = r4;
    r0 = __h18_call_00155bd8(r0, r1, r2, r3);
L_00139110:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00139124; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_00139124:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001407e8, 108)
extern "C" u32 __h18_lift_001407e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001407e8");
extern "C" u32 __h18_lift_001407e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
L_001407f4:;
    r1 = sp;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d960(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00140850; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x178u), r1);
    if (Z) { goto L_001407f4; }
L_00140820:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_00140820; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r5);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r5); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r5); }
    goto L_001407f4;
L_00140850:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140d40, 108)
extern "C" u32 __h18_lift_00140d40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00140d40");
extern "C" u32 __h18_lift_00140d40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r2;
    r2 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x40u);
    r6 = r3;
    s[16] = _cfg_rd32((sp + 0x58u));
    r1 = 0x1au;
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    r3 = r6;
    r2 = r5;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(r0);
    _cfg_wr32(sp, s[16]);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a7060(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = r4;
    r1 = (sp) + (0x4u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a8d68(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147074, 108)
extern "C" u32 __h18_lift_00147074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147074");
extern "C" u32 __h18_lift_00147074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001470d8; }
    r0 = 0x131eu;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r0 + r5));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xa0u));
    r1 = (r0) + (0x4u);
    r1 = (r1) + ((r4 << 1u));
    _cfg_wr16((r1 + 0x20u), r6);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x40u); }
    if (Z) { goto L_001470d0; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x80u); }
    if (!Z) { goto L_001470d4; }
L_001470d0:;
    _cfg_wr32(r0, r1);
L_001470d4:;
    r0 = 0x1u;
L_001470d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147b4c, 108)
extern "C" u32 __h18_lift_00147b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147b4c");
extern "C" u32 __h18_lift_00147b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r4 = (sp) + (0x40u);
    r1 = (r1) | ((r2 << 16u));
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    r4 = 0x472a88u;
    r2 = (r5) | ((r6 << 16u));
    r9 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r9);
    { u32 _a = (r9 + 0x18u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r12);
    r12 = 0x3u;
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    _cfg_wr8(sp, r12);
    r12 = _cfg_rd8(r4);
    r4 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x3u), r12);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r4 = (sp) + (0xcu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r7);
    }
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002a4cb4(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00151404, 108)
extern "C" u32 __h18_lift_00151404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151404");
extern "C" u32 __h18_lift_00151404(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[18] = s[0];
    s[0] = 0x0u;
    s[17] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[18]));
    _cfg_vcmp_f(s[17], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = s[18]; }
    if (Z) { goto L_00151460; }
    s[16] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[18]));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00151450; }
    s[1] = _cfg_u32((-_cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[17]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
L_00151450:;
    s[1] = s[17];
    s[0] = s[16];
    r0 = __h18_call_0014d608(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
L_00151460:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x0015a420, 108)
extern "C" u32 __h18_lift_0015a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a420");
extern "C" u32 __h18_lift_0015a420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr8((r0 + 0xdu), r1);
    if (Z) { goto L_0015a484; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0015a458; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0015a484; }
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    return __h18_call_0015d3a0(r0, r1, r2, r3);
L_0015a458:;
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = __h18_call_0015d3a0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xcu), r0);
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    return __h18_call_0015d3fc(r0, r1, r2, r3);
L_0015a484:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a9db8, 108)
extern "C" u32 __h18_lift_001a9db8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9db8");
extern "C" u32 __h18_lift_001a9db8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x464fa8u;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9e04; }
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9df4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001a9df4:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
L_001a9e04:;
    /* nop */
    r0 = __h18_call_00357ac8(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r4 = 0x1u; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001aba28, 108)
extern "C" u32 __h18_lift_001aba28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001aba28");
extern "C" u32 __h18_lift_001aba28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x30u;
    r7 = 0x43dd08u;
    r6 = _cfg_rd32(r7);
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x37u;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r5 = (r6) + (0x300u);
    r4 = 0x0u;
    r0 = _cfg_rd16s((r5 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001aba74; }
L_001aba5c:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x58u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001aba5c; }
L_001aba74:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001aba8c; }
    r0 = r6;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r7, r0);
L_001aba8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e8390, 108)
extern "C" u32 __h18_lift_001e8390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e8390");
extern "C" u32 __h18_lift_001e8390(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x447a78u;
    r4 = _cfg_rd32(r0);
    if (!Z) { goto L_001e83e8; }
    r0 = __h18_call_001fb520(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { r0 = __h18_call_001f9c3c(r0, r1, r2, r3); }
    r0 = 0xccd8u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e83e8; }
    r4 = (r4) + (0xcc00u);
    r4 = (r4) + (0xdcu);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002fb0d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r4, r0);
L_001e83e8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ecba4, 108)
extern "C" u32 __h18_lift_001ecba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ecba4");
extern "C" u32 __h18_lift_001ecba4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = __h18_call_00220458(r0, r1, r2, r3);
    r0 = __h18_call_00201040(r0, r1, r2, r3);
    r0 = 0x43e188u;
    r4 = 0x6u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x14u; }
    if (!Z) { _cfg_wr8((r0 + 0xa11u), r1); }
    r0 = __h18_call_0028686c(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r3 = r4;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00286928(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011b860, 112)
extern "C" u32 __h18_lift_0011b860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011b860");
extern "C" u32 __h18_lift_0011b860(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r4 = r0;
    r3 = 0x0u;
    r2 = r1;
    r1 = r3;
    r0 = sp;
    r0 = __h18_call_002b5f6c(r0, r1, r2, r3);
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00127220(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0011b8c8; }
    r3 = 0x0u;
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = r3;
    r0 = r4;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0011b8c8; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
L_0011b8c8:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d6b8, 112)
extern "C" u32 __h18_lift_0011d6b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0011d6b8");
extern "C" u32 __h18_lift_0011d6b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r5 = r1;
    r6 = r2;
    r8 = _cfg_rd32((sp + 0x28u));
    r7 = r3;
    r4 = _cfg_get_tls();
    r0 = 0x50040u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd8(sp);
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0011d718; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32(r8, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_0011d718:;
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

// DECOMP_FUNC(0x001311d8, 112)
extern "C" u32 __h18_lift_001311d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001311d8");
extern "C" u32 __h18_lift_001311d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00131244; }
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x12cu));
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x134u), r5);
    _cfg_wr8((r4 + 0xc5u), r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xc6u), r5);
    if (Z) { goto L_00131224; }
    r2 = _cfg_rd32((r4 + 0x130u));
    r1 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00131224:;
    r0 = _cfg_rd8((r4 + 0xc7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00131244; }
    _cfg_wr8((r4 + 0xc7u), r5);
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002ac5d8(r0, r1, r2, r3);
L_00131244:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013ae14, 112)
extern "C" u32 __h18_lift_0013ae14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013ae14");
extern "C" u32 __h18_lift_0013ae14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r3 = r6;
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_get_tls();
    r5 = 0x10082u;
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r5);
    r4 = (r4 + 0x80u);
    r6 = (r4) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r12) | ((r3 << 14u));
    r6 = (r4) + (0xcu);
    r1 = (r1) | (0x2u);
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

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001477bc, 112)
extern "C" u32 __h18_lift_001477bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001477bc");
extern "C" u32 __h18_lift_001477bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r4 = (sp) + (0x40u);
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    }
    r4 = 0x472a88u;
    r9 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r9);
    r9 = _cfg_rd32((r9 + 0x1cu));
    _cfg_wr32(sp, r12);
    r12 = 0x2u;
    _cfg_wr32((sp + 0x1cu), r9);
    _cfg_wr8(sp, r12);
    r12 = _cfg_rd8(r4);
    r4 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x18u), r6);
    _cfg_wr8((sp + 0x3u), r12);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r4 = (sp) + (0xcu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r7);
    }
    _cfg_wr16((sp + 0x1cu), r3);
    _cfg_wr16((sp + 0x1eu), r8);
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002a4cb4(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0014be88, 112)
extern "C" u32 __h18_lift_0014be88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be88");
extern "C" u32 __h18_lift_0014be88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    r3 = (r0) + (0x10u);
    { u32 _a = (r0 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = (r0) + (0x18u);
    _cfg_wr32((r0 + 0x14u), r3);
    r3 = (r0) + (0x1cu);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r12 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x20u), r3);
    r1 = 0x1u;
    r3 = (~(0x80000000u));
    s[1] = 0x3f800000u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x2cu), s[1]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001539a4, 112)
extern "C" u32 __h18_lift_001539a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_001539a4");
extern "C" u32 __h18_lift_001539a4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = r1;
    r6 = r2;
    r7 = r3;
    { u32 _a = (sp + 0x20u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_get_tls();
    r1 = 0x60040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x4656b0u;
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00153a08; }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr8(r6, r0);
    r0 = _cfg_rd8((r4 + 0x14u));
    _cfg_wr8(r7, r0);
    r0 = _cfg_rd8((r4 + 0x18u));
    _cfg_wr8(r8, r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00153a08:;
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

// DECOMP_FUNC(0x0019db00, 112)
extern "C" u32 __h18_lift_0019db00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019db00");
extern "C" u32 __h18_lift_0019db00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x447a98u;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019db68; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0019db68; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r1);
    if (!Z) { goto L_0019db4c; }
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019db68; }
    r0 = __h18_call_0020d4fc(r0, r1, r2, r3);
L_0019db4c:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x3cu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0019db68; }
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
L_0019db68:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a07cc, 112)
extern "C" u32 __h18_lift_001a07cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a07cc");
extern "C" u32 __h18_lift_001a07cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xbcu));
    r5 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x2u;
    r1 = (r1) + ((r5 << 2u));
    r0 = _cfg_rd16((r0 + r1));
    r1 = 0x44de98u;
    _cfg_wr32((r1 + 0x20u), r4);
    r1 = 0x406038u;
    r6 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32(r6);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_001a0830; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r1) - (r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { r0 = (r0) + (0x1u); }
    if (Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r0 = 0x1u;
L_001a0830:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b427c, 112)
extern "C" u32 __h18_lift_001b427c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001b427c");
extern "C" u32 __h18_lift_001b427c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r4;
    r6 = 0x447a10u;
L_001b428c:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r1 << 3u));
    r5 = (r0) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b42b0; }
    r0 = __h18_call_002c2430(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r7);
L_001b42b0:;
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b42c4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x10u), r7);
L_001b42c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001b428c; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b42e4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_001b42e4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ecb34, 112)
extern "C" u32 __h18_lift_001ecb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ecb34");
extern "C" u32 __h18_lift_001ecb34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = 0x43e188u;
    r5 = 0x6u;
    r4 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x14u; }
    if (!Z) { _cfg_wr8((r0 + 0xa11u), r1); }
    r0 = __h18_call_0028686c(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    _cfg_wr32((sp + 0x4u), r1);
    r3 = r5;
    r1 = r6;
    r0 = r7;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00286928(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f417c, 112)
extern "C" u32 __h18_lift_001f417c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001f417c");
extern "C" u32 __h18_lift_001f417c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002582e8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001f41d8; }
    r0 = __h18_call_002580a8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0018f554(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r0);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[2] = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { _cfg_vcmp_f(s[2], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_001f41d8; }
    r1 = 0x43ded0u;
    s[1] = 0x41f00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x60u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x64u), s[0]);
L_001f41d8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d390, 116)
extern "C" u32 __h18_lift_0014d390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d390");
extern "C" u32 __h18_lift_0014d390(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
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
    r0 = __h18_call_002a6d58(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0014d400; }
    r0 = __h18_call_002a6d28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0014d400; }
    r0 = r5;
    r0 = __h18_call_00152170(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r5;
    r0 = __h18_call_00151fa0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = r5;
    r0 = __h18_call_00151fc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r4 + 0x9u), r0);
    r0 = 0x1u;
L_0014d400:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014fc74, 116)
extern "C" u32 __h18_lift_0014fc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fc74");
extern "C" u32 __h18_lift_0014fc74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00153940(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (~(0x0u));
    _cfg_logic_f((r1) & (0x70u), N, Z);
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_0014fcb0; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (Z) { r2 = _cfg_rd32(r4); }
    r1 = (r1) & (0x7u);
    if (Z) { _cfg_wr32((r4 + 0x4u), r2); }
    _cfg_wr32((r4 + 0x8u), r1);
L_0014fcb0:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r2 = _cfg_rd32(r4);
    r1 = (r1) & (0x7u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r1);
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x18u), r0); }
    _cfg_wr32((r4 + 0x14u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152224, 116)
extern "C" u32 __h18_lift_00152224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152224");
extern "C" u32 __h18_lift_00152224(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = __h18_call_00155748(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00152294; }
    r0 = __h18_call_00155808(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152260; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00152284; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00152294; }
    goto L_00152290;
L_00152260:;
    r0 = r5;
    r0 = __h18_call_0015582c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32(r4, r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x8u); }
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_00152290;
L_00152284:;
    r0 = r5;
    r0 = __h18_call_001557dc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
L_00152290:;
    r0 = 0x1u;
L_00152294:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
// DECOMP_FUNC(0x00153750, 116)
extern "C" u32 __h18_lift_00153750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00153750");
extern "C" u32 __h18_lift_00153750(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = r0;
    r0 = (sp) + (0x20u);
    r10 = r1;
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r5 = r2;
    r6 = r3;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001537bc; }
    r0 = 0x131au;
    r0 = _cfg_rd16((r0 + r4));
    r0 = (r0) & (0x1u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 5u));
    r0 = (r0) + ((r10 << 2u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd32((r0 + 0xb0u));
    _cfg_wr16((r1 + 0x40u), r9);
    _cfg_wr16((r1 + 0x42u), r8);
    _cfg_wr16((r1 + 0x44u), r7);
    _cfg_wr16((r1 + 0x46u), r6);
    _cfg_wr16((r1 + 0x48u), r5);
    r0 = _cfg_rd32(r1);
    r0 = (r0) | (0x1000000u);
    _cfg_wr32(r1, r0);
    r0 = 0x1u;
L_001537bc:;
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


// DECOMP_FUNC(0x0015647c, 116)
extern "C" u32 engine_func_0015647c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bb5b4(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = (a0 + 0x1300u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x1au)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x1eu)));
    u32 t4 = (t2 & 0x1u);
    u32 t5 = (t4 + (t4 << 0x1u));
    u32 t6 = (t3 + (t3 << 0x1u));
    u32 t7 = (a0 + (t5 << 0x5u));
    u32 t8 = (t7 + (a1 << 0x2u));
    u32 t9 = (a0 + (t6 << 0x5u));
    u32 t10 = (t8 + 0x1000u);
    u32 t11 = (t9 + (a1 << 0x2u));
    u32 t12 = (t11 + 0x1000u);
    u32 t13 = static_cast<u32>(*reinterpret_cast<const u32*>((t10 + 0xb0u)));
    u32 t14 = static_cast<u32>(*reinterpret_cast<const u32*>((t12 + 0x230u)));
    u32 t15 = engine_func_002c5ff4(t14, a2, 0x20u, 0u);
    u32 t16 = static_cast<u32>(*reinterpret_cast<const u32*>(t13));
    u32 t17 = (t16 | 0x4u);
    *reinterpret_cast<u32*>(t13) = static_cast<u32>(t17);
    return 0x1u;
}

// DECOMP_FUNC(0x0015dcc8, 116)
extern "C" u32 __h18_lift_0015dcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dcc8");
extern "C" u32 __h18_lift_0015dcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r1 = r2;
    r3 = (r0) + (0x2u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0015dcd8:;
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r12 = (r12) + (r0);
    r4 = _cfg_rd8((r12 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8s((r12 + 0x8u)); }
    r4 = 0x271u;
    if (Z) { r12 = 0x0u; }
    r12 = (r12) * (r4);
    r2 = (r2) + ((r12 << 4u));
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r12 = (r12) + (r3);
    r1 = (r1) + (0x1u);
    r4 = _cfg_rd8((r12 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8s((r12 + 0x8u)); }
    r4 = 0x271u;
    if (Z) { r12 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    r12 = (r12) * (r4);
    r2 = (r2) + ((r12 << 6u));
    if (N != V) { goto L_0015dcd8; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015df9c, 116)
extern "C" u32 __h18_lift_0015df9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015df9c");
extern "C" u32 __h18_lift_0015df9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x44u);
    sp = (sp) - (0x14u);
    r7 = r1;
    r5 = r2;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r3 = (sp) + (0x4u);
    r0 = (r5) + (0x280u);
    r1 = (r5) + (0x500u);
    r2 = (r5) + (0x780u);
    _cfg_wr32(sp, r5);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r6) + ((r7 << 3u));
    r0 = _cfg_rd32((r1 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015dff0; }
    r1 = sp;
    r0 = __h18_call_0015e840(r0, r1, r2, r3);
    goto L_0015e000;
L_0015dff0:;
    r0 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = sp; }
    if (!Z) { r0 = __h18_call_0015e930(r0, r1, r2, r3); }
L_0015e000:;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a7c38, 116)
extern "C" u32 __h18_lift_001a7c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a7c38");
extern "C" u32 __h18_lift_001a7c38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x43dcf0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    r12 = _cfg_rd32(r12);
    if (Z) { goto L_001a7c8c; }
    r2 = (((r2 << 2u)) >= 32u ? 0u : ((r2) << (((r2 << 2u)) & 31u)));
    r4 = _cfg_rd8((r12 + 0x42u));
    r2 = (r2) - (0x4u);
    r2 = (r2) + (r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r1 = (r3) + ((r3 << 1u)); }
    if (Z) { r1 = (((r1 << 2u)) >= 32u ? 0u : ((r1) << (((r1 << 2u)) & 31u))); }
    if (!Z) { r1 = 0x0u; }
    r1 = (r1) + (r2);
    r1 = (r12) + ((r1 << 3u));
    r1 = (r1) + (0x700u);
    r1 = _cfg_rd16((r1 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a7ca0; }
    goto L_001a7c9c;
L_001a7c8c:;
    r1 = (r1) + (r12);
    r1 = _cfg_rd8((r1 + 0x678u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a7ca0; }
L_001a7c9c:;
    r0 = 0x1u;
L_001a7ca0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
