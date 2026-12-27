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

extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8


extern "C" u32 __h18_call_002b4a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4a50"); // 0x002b4a50


extern "C" u32 __h18_call_002adbe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adbe4"); // 0x002adbe4


extern "C" u32 __h18_call_002b5c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5c40"); // 0x002b5c40


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0"); // 0x00139ae0
extern "C" u32 __h18_call_00235a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a08"); // 0x00235a08
extern "C" u32 __h18_call_00235ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00235ac4"); // 0x00235ac4
extern "C" u32 __h18_call_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235ddc"); // 0x00235ddc
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170"); // 0x002bb170
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002572dc"); // 0x002572dc
extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002de208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002de208"); // 0x002de208



extern "C" u32 __h18_call_00103ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00103ccc"); // 0x00103ccc
extern "C" u32 __h18_call_00104184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00104184"); // 0x00104184
extern "C" u32 __h18_call_00131454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00131454"); // 0x00131454
extern "C" u32 __h18_call_0014c978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014c978"); // 0x0014c978
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_001dcb5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dcb5c"); // 0x001dcb5c
extern "C" u32 __h18_call_001eb410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb410"); // 0x001eb410
extern "C" u32 __h18_call_00208b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00208b00"); // 0x00208b00
extern "C" u32 __h18_call_00210278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00210278"); // 0x00210278
extern "C" u32 __h18_call_0023e030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e030"); // 0x0023e030
extern "C" u32 __h18_call_0023e4d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023e4d4"); // 0x0023e4d4
extern "C" u32 __h18_call_0025721c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025721c"); // 0x0025721c
extern "C" u32 __h18_call_0025722c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effP2A_func_0025722c"); // 0x0025722c
extern "C" u32 __h18_call_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025733c"); // 0x0025733c
extern "C" u32 __h18_call_00257390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00257390"); // 0x00257390
extern "C" u32 __h18_call_00266e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266e10"); // 0x00266e10
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002aa224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa224"); // 0x002aa224
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002bb804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb804"); // 0x002bb804
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbd58"); // 0x002bbd58
extern "C" u32 __h18_call_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac"); // 0x002bbdac
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdc08"); // 0x002bdc08
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1a48"); // 0x002c1a48
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002d2e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002d2e50"); // 0x002d2e50
extern "C" u32 __h18_call_0033eadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EnemyDraw_func_0033eadc"); // 0x0033eadc
extern "C" u32 __h18_call_0033f3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f3ac"); // 0x0033f3ac
extern "C" u32 __h18_call_0033f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f460"); // 0x0033f460
extern "C" u32 __h18_call_003ae25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae25c"); // 0x003ae25c
extern "C" u32 __h18_call_003ae4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae4d0"); // 0x003ae4d0
extern "C" u32 __h18_call_003ae610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae610"); // 0x003ae610
extern "C" u32 __h18_call_003ae91c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae91c"); // 0x003ae91c


// Batch 35 A: byte-exact ARM/Thumb encodings with complete decode, explicit terminal returns, and bounded tails.

// DECOMP_FUNC(0x002b4d6c, 12)
extern "C" __attribute__((naked)) void func_002b4d6c() {
    asm volatile(
        ".thumb\n"
        ".hword 0xb510\n"
        ".hword 0xf64b\n"
        ".hword 0xfc35\n"
        ".hword 0xf011\n"
        ".hword 0xef46\n"
        ".hword 0xbd10\n"
    );
}

// DECOMP_FUNC(0x002b9424, 20)
extern "C" __attribute__((naked)) void engine_func_002b9424() {
    asm volatile(
        ".thumb\n"
        ".hword 0xbd70\n"
        ".hword 0x2800\n"
        ".hword 0xd004\n"
        ".hword 0x6800\n"
        ".hword 0x2800\n"
        ".hword 0xd001\n"
        ".hword 0x2000\n"
        ".hword 0x4770\n"
        ".hword 0x2001\n"
        ".hword 0x4770\n"
    );
}

// DECOMP_FUNC(0x00252520, 24)
extern "C" __attribute__((naked)) void engine_func_00252520() {
    asm volatile(
        ".thumb\n"
        ".hword 0x060b\n"
        ".hword 0x2200\n"
        ".hword 0x0e1b\n"
        ".hword 0x7801\n"
        ".hword 0x1c40\n"
        ".hword 0x4299\n"
        ".hword 0xd100\n"
        ".hword 0x1e42\n"
        ".hword 0x2900\n"
        ".hword 0xd1f8\n"
        ".hword 0x0010\n"
        ".hword 0x4770\n"
    );
}

// DECOMP_FUNC(0x002b67e0, 24)
extern "C" __attribute__((naked)) void engine_func_002b67e0() {
    asm volatile(
        ".thumb\n"
        ".hword 0x1e42\n"
        ".hword 0x1c52\n"
        ".hword 0x7813\n"
        ".hword 0x2b00\n"
        ".hword 0xd1fb\n"
        ".hword 0x780b\n"
        ".hword 0x1c49\n"
        ".hword 0x7013\n"
        ".hword 0x1c52\n"
        ".hword 0x2b00\n"
        ".hword 0xd1f9\n"
        ".hword 0x4770\n"
    );
}

// DECOMP_FUNC(0x002adb14, 32)
extern "C" u32 __h18_lift_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adb14");
extern "C" u32 __h18_lift_002adb14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x471a68u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a23d8, 36)
extern "C" __attribute__((naked)) void func_002a23d8() {
    asm volatile(
        ".thumb\n"
        ".hword 0xb510\n"
        ".hword 0x1e43\n"
        ".hword 0x1c5b\n"
        ".hword 0x781c\n"
        ".hword 0x2c00\n"
        ".hword 0xd1fb\n"
        ".hword 0xe005\n"
        ".hword 0x780c\n"
        ".hword 0x1c49\n"
        ".hword 0x701c\n"
        ".hword 0x1c5b\n"
        ".hword 0x2c00\n"
        ".hword 0xd003\n"
        ".hword 0x1e52\n"
        ".hword 0xd2f7\n"
        ".hword 0x2100\n"
        ".hword 0x7019\n"
        ".hword 0xbd10\n"
    );
}

// DECOMP_FUNC(0x0023a308, 40)
extern "C" u32 __h18_lift_0023a308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a308");
extern "C" u32 __h18_lift_0023a308(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_0023a328; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
L_0023a328:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028cba8, 40)
extern "C" u32 __h18_lift_0028cba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028cba8");
extern "C" u32 __h18_lift_0028cba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4u;
    r1 = (0x28cbb4u) + (0x14u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c1a49u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a5ac, 48)
extern "C" u32 __h18_lift_0021a5ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021a5ac");
extern "C" u32 __h18_lift_0021a5ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472718u;
    r0 = (r0) + ((r0 << 1u));
    r1 = _cfg_rd32((r1 + (r0 << 3u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021ad14, 48)
extern "C" u32 __h18_lift_0021ad14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021ad14");
extern "C" u32 __h18_lift_0021ad14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472840u;
    r0 = ((r0 << 3u)) - (r0);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002adb54, 48)
extern "C" u32 __h18_lift_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb54");
extern "C" u32 __h18_lift_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x80e0080u;
    r4 = (r4) + (0x80u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c7a14, 48)
extern "C" u32 __h18_lift_002c7a14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7a14");
extern "C" u32 __h18_lift_002c7a14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472608u;
    r0 = ((r0 << 3u)) - (r0);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002df410, 48)
extern "C" u32 __h18_lift_002df410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002df410");
extern "C" u32 __h18_lift_002df410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x4727a8u;
    r0 = (r0) + ((r0 << 1u));
    r1 = _cfg_rd32((r1 + (r0 << 3u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x28u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002390a8, 52)
extern "C" u32 __h18_lift_002390a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002390a8");
extern "C" u32 __h18_lift_002390a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x14u;
    r1 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32(r0);
    r2 = 0x60u;
    r12 = _cfg_rd32((r1 + 0x30u));
    r1 = (r0) + (0x19cu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    if (!Z && (N == V)) { { u32 _b = r1; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r3); _cfg_wr32(_b + 8u, r5); _cfg_wr32(_b + 12u, r6); _cfg_wr32(_b + 16u, r7); _cfg_wr32(_b + 20u, r8); _cfg_wr32(_b + 24u, r9); _cfg_wr32(_b + 28u, r11); } }
    return r0;
}

// DECOMP_FUNC(0x002aa234, 52)
extern "C" u32 __h18_lift_002aa234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa234");
extern "C" u32 __h18_lift_002aa234(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x44u);
    r2 = 0x151a7cu;
    _cfg_wr16((sp + 0x24u), r1);
    r3 = 0x3cu;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r0 + 0x43cu));
    r0 = (r0 + 0x43cu);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207c0c, 56)
extern "C" u32 __h18_lift_00207c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207c0c");
extern "C" u32 __h18_lift_00207c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472840u;
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a40c, 56)
extern "C" u32 __h18_lift_0021a40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021a40c");
extern "C" u32 __h18_lift_0021a40c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472608u;
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00270514, 56)
extern "C" u32 __h18_lift_00270514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270514");
extern "C" u32 __h18_lift_00270514(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x3fu;
    r5 = 0x447e58u;
L_00270520:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = _cfg_rd32(r5);
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    /* nop */
    if (!N) { goto L_00270520; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027b4ec, 56)
extern "C" u32 __h18_lift_0027b4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b4ec");
extern "C" u32 __h18_lift_0027b4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x447a60u;
L_0027b4f8:;
    r1 = ((r4 << 4u)) - (r4);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r0 + 0x24u));
    r0 = (r0 + 0x24u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002d2e50(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0027b4f8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207b98, 60)
extern "C" u32 __h18_lift_00207b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207b98");
extern "C" u32 __h18_lift_00207b98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x472718u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a2b0, 60)
extern "C" u32 __h18_lift_0023a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0023a2b0");
extern "C" u32 __h18_lift_0023a2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x40b59cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0xa0002u;
    r1 = 0x1u;
    r0 = _cfg_rd8(r0);
    _cfg_wr8(sp, r0);
    r0 = sp;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r1 = 0x23a2d8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd8(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d1804, 60)
extern "C" u32 __h18_lift_002d1804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d1804");
extern "C" u32 __h18_lift_002d1804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    r1 = 0x4727a8u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (r1);
    _cfg_wr32((r4 + 0x28u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210600, 64)
extern "C" u32 __h18_lift_00210600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210600");
extern "C" u32 __h18_lift_00210600(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x4e1f68u;
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r4 = _cfg_rd32((r0 + 0x210u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210638; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdc08(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0x8u), r0);
L_00210638:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00294a98, 64)
extern "C" u32 __h18_lift_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294a98");
extern "C" u32 __h18_lift_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420338u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r3 = 0x3u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x10u);
    r1 = 0x335358u;
    r2 = 0x50u;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r0 = (r0) - (0x10u);
    r1 = 0x0u;
    r3 = (r0) + (0x8u);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x4u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00235f4c, 68)
extern "C" u32 __h18_lift_00235f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235f4c");
extern "C" u32 __h18_lift_00235f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00235f68; }
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[0] = 0x3f000000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    return r0;
L_00235f68:;
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002563d4, 68)
extern "C" u32 __h18_lift_002563d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002563d4");
extern "C" u32 __h18_lift_002563d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = (r0) + (0x600u);
    r1 = _cfg_rd16((r4 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_00256410; }
    r1 = _cfg_rd16((r0 + 0x46u));
    r2 = (r1) - (0x400u);
    r2 = _cfg_sub_f(r2, 0xb1u, N, Z, C, V);
    if (Z) { r1 = 0x604u; }
    if (Z) { r0 = __h18_call_002c4b30(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr16((r4 + 0xau), r0);
    _cfg_wr16((r4 + 0xcu), r0);
    _cfg_wr16((r4 + 0xeu), r0);
L_00256410:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a05fc, 68)
extern "C" u32 __h18_lift_002a05fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a05fc");
extern "C" u32 __h18_lift_002a05fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43dd68u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0638; }
    r0 = _cfg_rd8((r0 + 0x430u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0628; }
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00297128(r0, r1, r2, r3); }
L_002a0628:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (~(0x0u)); }
    if (!Z) { _cfg_wr32((r0 + 0x478u), r1); }
L_002a0638:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026e97c, 72)
extern "C" u32 __h18_lift_0026e97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e97c");
extern "C" u32 __h18_lift_0026e97c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[4] = 0x0u;
    _cfg_vcmp_f(s[2], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0026e9a4; }
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_0026e9a8; }
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_0026e9ac; }
L_0026e9a4:;
    s[0] = s[1];
L_0026e9a8:;
    return r0;
L_0026e9ac:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f9e94, 72)
extern "C" u32 __h18_lift_002f9e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f9e94");
extern "C" u32 __h18_lift_002f9e94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x472560u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x3cu));
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r1 + 0x50u), r2);
    r4 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x472718u;
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = (r0) + ((r0 << 1u));
    r1 = _cfg_rd32((r1 + (r0 << 3u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x34u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273640, 76)
extern "C" u32 __h18_lift_00273640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273640");
extern "C" u32 __h18_lift_00273640(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a78u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = _cfg_rd32(r0);
L_00273650:;
    r0 = 0x65u;
    r0 = (r4) * (r0);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd8((r0 + 0x1d0u));
    r0 = (r0 + 0x1d0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273678; }
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x24u)); }
    if (Z) { r0 = __h18_call_00208b00(r0, r1, r2, r3); }
L_00273678:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00273650; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b52c8, 80)
extern "C" u32 __h18_lift_002b52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b52c8");
extern "C" u32 __h18_lift_002b52c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = 0x4734c0u;
    r4 = 0x0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_002b52f0; }
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_002b530c; }
    goto L_002b5300;
L_002b52f0:;
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
    goto L_002b530c;
L_002b5300:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = (r4) | (r0);
L_002b530c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b2cec, 84)
extern "C" u32 __h18_lift_002b2cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2cec");
extern "C" u32 __h18_lift_002b2cec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x464110u; }
    if (Z) { goto L_002b2d30; }
L_002b2d04:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b2d04; }
L_002b2d30:;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x84u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00233354, 88)
extern "C" u32 __h18_lift_00233354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00233354");
extern "C" u32 __h18_lift_00233354(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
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
    if (Z) { goto L_002333a4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002333a4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c7e8, 88)
extern "C" u32 __h18_lift_0023c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023c7e8");
extern "C" u32 __h18_lift_0023c7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x10u);
    r1 = 0x2u;
    r0 = 0x11u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1b1710u;
    r2 = r0;
    r3 = 0xcu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00248fa4, 88)
extern "C" u32 __h18_lift_00248fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248fa4");
extern "C" u32 __h18_lift_00248fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447a78u;
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r12 = r1; }
    if (Z) { return r0; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_00248fc0:;
    r2 = 0x65u;
    r2 = (r1) * (r2);
    r2 = (r3) + ((r2 << 2u));
    r4 = _cfg_rd8((r2 + 0x1d0u));
    r2 = (r2 + 0x1d0u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00248fe4; }
    r4 = _cfg_rd32((r2 + 0x18u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x4u), r12); }
L_00248fe4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00248fc0; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00257744, 88)
extern "C" u32 __h18_lift_00257744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257744");
extern "C" u32 __h18_lift_00257744(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x78u);
    r1 = 0x0u;
    r0 = 0xcu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x206bc8u;
    r2 = r0;
    r3 = 0x74u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x78u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026ad50, 88)
extern "C" u32 __h18_lift_0026ad50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ad50");
extern "C" u32 __h18_lift_0026ad50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x78u);
    r1 = 0x0u;
    r0 = 0xcu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x206bc8u;
    r2 = r0;
    r3 = 0x74u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x78u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ec14, 88)
extern "C" u32 __h18_lift_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14");
extern "C" u32 __h18_lift_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x8u);
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x2dca30u;
    r2 = r0;
    r3 = 0x4u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bacec, 88)
extern "C" u32 __h18_lift_002bacec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bacec");
extern "C" u32 __h18_lift_002bacec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x318u));
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x310u), r5);
    _cfg_wr32((r4 + 0x314u), r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x350u), r5);
    if (Z) { goto L_002bad1c; }
    r1 = 0x13188cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b4d6du)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x318u), r5);
L_002bad1c:;
    r0 = r4;
    r0 = __h18_call_002b4a50(r0, r1, r2, r3);
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x10000u);
    _cfg_wr32((r0 + 0x754u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cc19c, 88)
extern "C" u32 __h18_lift_002cc19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cc19c");
extern "C" u32 __h18_lift_002cc19c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r1);
    r4 = (r1) + (0x1000u);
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
    if (Z) { goto L_002cc1ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002cc1ec:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002235e8, 92)
extern "C" u32 __h18_lift_002235e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002235e8");
extern "C" u32 __h18_lift_002235e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r6 = r0;
    r7 = 0x4bce8cu;
    _cfg_wr8((r7 + 0x250u), r0);
L_002235fc:;
    r4 = 0x1u;
    r5 = (r7) + ((r6 << 8u));
L_00223604:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00223604; }
    r0 = (r7) + ((r6 << 2u));
    r0 = _cfg_rd32((r0 + 0x26cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002235fc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022e290, 92)
extern "C" u32 __h18_lift_0022e290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e290");
extern "C" u32 __h18_lift_0022e290(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0xa000u);
    sp = (sp) - (0x88u);
    r2 = _cfg_rd8s((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd16s(r4); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0022e2e0; }
    _cfg_wr8((r0 + 0x4u), r1);
    r5 = r1;
    r1 = 0x4022d4u;
    r2 = 0x88u;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + (r5 << 2u)));
    r2 = 0x20u;
    r1 = r6;
    r0 = (r4) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_0022e2e0:;
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae818, 92)
extern "C" u32 __h18_lift_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818");
extern "C" u32 __h18_lift_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_002ae868; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1455dcu;
    _cfg_wr16((sp + 0x28u), r4);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002ae868:;
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aece4, 92)
extern "C" u32 __h18_lift_002aece4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aece4");
extern "C" u32 __h18_lift_002aece4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = _cfg_rd32(r1);
    r7 = 0x0u;
    r4 = r7;
    r5 = r7;
    r1 = _cfg_rd32((r1 + 0x48u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = r0;
    r0 = 0x4091d4u;
    if (Z) { { u32 _a = r0; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); } }
    if (Z) { goto L_002aed30; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { { u32 _a = (r0 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); } }
    if (Z) { goto L_002aed30; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { { u32 _a = (r0 + 0x10u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); } }
L_002aed30:;
    _cfg_wr32(r6, r7);
    { u32 _a = (r6 + 0x4u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002af060, 92)
extern "C" u32 __h18_lift_002af060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002af060");
extern "C" u32 __h18_lift_002af060(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dcb0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = (r1) + (0x600u);
    r3 = _cfg_rd16s((r2 + 0x4eu));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_002af0a8; }
    r0 = _cfg_rd8((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_002af0a8; }
    r0 = _cfg_rd16s((r2 + 0x50u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_002af0b0; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (N != V) { goto L_002af0a8; }
    r0 = (r0) - (0xfu);
    _cfg_logic_f((r0) & (0x3u), N, Z);
    if (Z) { goto L_002af0b0; }
L_002af0a8:;
    r0 = 0x0u;
    return r0;
L_002af0b0:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4528, 96)
extern "C" u32 __h18_lift_002a4528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4528");
extern "C" u32 __h18_lift_002a4528(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0xcu));
    r4 = r0;
    r0 = 0x420bc0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r4 + 0x10u));
    r4 = (r4 + 0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_002a457c; }
L_002a4560:;
    r2 = r1;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r2 + 0x4u), r0);
    _cfg_wr32(r2, r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a4560; }
    _cfg_wr32(r4, r0);
L_002a457c:;
    r0 = (r4) - (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a49fc, 96)
extern "C" u32 __h18_lift_002a49fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a49fc");
extern "C" u32 __h18_lift_002a49fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x2cu);
    r6 = r1;
    r7 = r2;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = (r6) + ((r6 << 1u));
    r1 = _cfg_rd32((r4 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a4a4c; }
    r0 = (r4) + ((r0 << 2u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = (r1) - (0x4u);
    if (!Z) { r0 = __h18_call_002bb170(r0, r1, r2, r3); }
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002a4a4c:;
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

// DECOMP_FUNC(0x002a4df0, 96)
extern "C" u32 __h18_lift_002a4df0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_002a4df0");
extern "C" u32 __h18_lift_002a4df0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0xcu);
    r8 = r0;
    r0 = (sp) + (0x28u);
    r4 = r1; _cfg_logic_f(r4, N, Z);
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r6 = r2;
    r7 = r3;
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xe0e046bcu; }
    if (Z) { goto L_002a4e44; }
    r0 = 0x1u;
    r0 = __h18_call_002adbe4(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd32(r4);
    r2 = r6;
    r3 = r7;
    r1 = r8;
    r12 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002a4e44:;
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x002adb84, 96)
extern "C" u32 __h18_lift_002adb84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_002adb84");
extern "C" u32 __h18_lift_002adb84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    r5 = r1;
    r1 = _cfg_rd32((sp + 0x1cu));
    r12 = _cfg_rd32((sp + 0x18u));
    r4 = _cfg_get_tls();
    r7 = 0x80c00c2u;
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r7);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = (r6) | ((r1 << 14u));
    r6 = (r4) + (0x10u);
    r1 = (r1) | (0x2u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002adbdc; }
    r1 = (r4) + (0x8u);
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x4u));
L_002adbdc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5bcc, 96)
extern "C" u32 __h18_lift_002b5bcc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_002b5bcc");
extern "C" u32 __h18_lift_002b5bcc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r5 = _cfg_rd32((sp + 0x24u));
    r4 = _cfg_get_tls();
    r3 = 0x1100c2u;
    _cfg_wr32((r4 + 0x80u), r3);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r2);
    r3 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0x8u), r3);
    r3 = _cfg_rd16((sp + 0x20u));
    _cfg_wr16((r4 + 0xcu), r3);
    r3 = 0xau;
    r2 = (r3) | ((r2 << 4u));
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002b5c20; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_002b5c20:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bf984, 96)
extern "C" u32 __h18_lift_002bf984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf984");
extern "C" u32 __h18_lift_002bf984(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r5 = r1;
    r2 = 0x4u;
    r1 = 0x148u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002bf9c8; }
    r2 = 0x0u;
    r3 = r4;
    r1 = r5;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r4 = r0;
L_002bf9c8:;
    r1 = r5;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3290, 96)
extern "C" u32 __h18_lift_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290");
extern "C" u32 __h18_lift_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x1u);
    goto L_002c32a8;
L_002c3298:;
    r1 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r0) - (r3); }
    if (Z) { return r0; }
L_002c32a8:;
    _cfg_logic_f((r0) & (0x3u), N, Z);
    if (Z) { r2 = 0x1010101u; }
    if (!Z) { goto L_002c3298; }
L_002c32b4:;
    r1 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r1 = _cfg_uqsub8(r2, r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c32b4; }
    r2 = (r1 << 24u); _cfg_logic_f(r2, N, Z);
    r0 = (r0) - (r3);
    if (!Z) { r0 = (r0) - (0x3u); }
    if (!Z) { return r0; }
    r2 = (r1 << 16u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = (r0) - (0x2u); }
    if (!Z) { return r0; }
    r1 = (r1 << 8u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = (r0) - (0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f30c0, 96)
extern "C" u32 __h18_lift_002f30c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f30c0");
extern "C" u32 __h18_lift_002f30c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x464110u; }
    if (Z) { goto L_002f3114; }
L_002f30d4:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f3108; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f3108; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002f3108:;
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002f30d4; }
L_002f3114:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f9ee4, 96)
extern "C" u32 __h18_lift_002f9ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f9ee4");
extern "C" u32 __h18_lift_002f9ee4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0xd0u));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f9f18; }
    r0 = _cfg_rd32((r5 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xd0u));
    r0 = __h18_call_0025722c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xd0u), r0);
L_002f9f14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002f9f18:;
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f9f14; }
    r0 = _cfg_rd32((r5 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xccu));
    /* nop */
    r0 = __h18_call_0025721c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xccu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fe2b8, 96)
extern "C" u32 __h18_lift_002fe2b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fe2b8");
extern "C" u32 __h18_lift_002fe2b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x14u));
    r12 = _cfg_rd32((r0 + 0x10u));
    { u32 _a = (r0 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_sub_f(r12, r2, N, Z, C, V);
    r4 = (r4) - (r3) - (C ? 0u : 1u);
    r12 = _cfg_sub_f(r12, r1, N, Z, C, V);
    { u32 _sa = (r4), _sb = (0x0u), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r12 = static_cast<u32>(_sw); N = (r12 >> 31) != 0; Z = (r12 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r12)) >> 31) != 0); }
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002fe314; }
    r2 = _cfg_add_f(r2, r1, N, Z, C, V);
    r12 = 0x0u;
    r3 = (r3) + (r12) + (C ? 1u : 0u);
    { u32 _a = (r0 + 0x18u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_add_f(r2, r1, N, Z, C, V);
    r5 = (r3) + (r12) + (C ? 1u : 0u);
    { u32 _a = r0; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = _cfg_rd32((r0 + 0x4cu));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
L_002fe314:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00235938, 100)
extern "C" u32 __h18_lift_00235938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235938");
extern "C" u32 __h18_lift_00235938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00235ac4(r0, r1, r2, r3);
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023596c; }
L_00235950:;
    r0 = _cfg_rd8((r4 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_00235a08(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00235950; }
L_0023596c:;
    r4 = _cfg_rd32((r5 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023598c; }
L_00235978:;
    r0 = r4;
    r0 = __h18_call_00235ddc(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00235978; }
L_0023598c:;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0xc4u), r0);
    _cfg_wr8((r5 + 0x5u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b4fe4, 100)
extern "C" u32 __h18_lift_002b4fe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b4fe4");
extern "C" u32 __h18_lift_002b4fe4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x1cu));
    r5 = r3;
    r3 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = r1;
    if (Z) { goto L_002b5020; }
    r1 = r5;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002bb804(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r0 = (r0) + (0x1u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002b5020:;
    r0 = (r4) + (0x4u);
    r1 = sp;
    r0 = __h18_call_002bb804(r0, r1, r2, r3);
    r1 = 0x2b5034u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r5, r0);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002215e8, 104)
extern "C" u32 __h18_lift_002215e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002215e8");
extern "C" u32 __h18_lift_002215e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_001dcb5c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00221644; }
    r4 = 0x43dea8u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x2u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
L_00221644:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002263d4, 104)
extern "C" u32 __h18_lift_002263d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002263d4");
extern "C" u32 __h18_lift_002263d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    s[4] = 0x0u;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    _cfg_vcmp_f(s[0], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0022640c; }
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r2);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_0022640c:;
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[4] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[3]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002420c8, 104)
extern "C" u32 __h18_lift_002420c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002420c8");
extern "C" u32 __h18_lift_002420c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00242120; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1455dcu;
    _cfg_wr16((sp + 0x28u), r4);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00242124; }
L_00242120:;
    r0 = 0x0u;
L_00242124:;
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024c74c, 104)
extern "C" u32 __h18_lift_0024c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024c74c");
extern "C" u32 __h18_lift_0024c74c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x23u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_0024c764; case 1u: goto L_0024c764; case 2u: goto L_0024c764; case 3u: goto L_0024c794; case 4u: goto L_0024c79c; case 5u: goto L_0024c7ac; case 6u: goto L_0024c7ac; case 7u: goto L_0024c7a4; case 8u: goto L_0024c7a4; case 9u: goto L_0024c7a4; case 10u: goto L_0024c7ac; default: break; } }
L_0024c764:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024c794:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024c79c:;
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024c7a4:;
    r0 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0024c7ac:;
    r0 = 0x4u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a904, 104)
extern "C" u32 __h18_lift_0026a904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a904");
extern "C" u32 __h18_lift_0026a904(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x8u);
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x2dca30u;
    r3 = 0x4u;
    r1 = r6;
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = 0x40442eu;
    r0 = _cfg_rd8((r1 + r0));
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00280cc8, 104)
extern "C" u32 __h18_lift_00280cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00280cc8");
extern "C" u32 __h18_lift_00280cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[9] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[11] = 0x0u;
    s[10] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[9]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[8])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[10])));
    _cfg_vcmp_f(s[5], s[11], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[7]));
    if (Z) { s[5] = 0x3c23d70au; }
    _cfg_vcmp_f(s[3], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[0]); _cfg_wr32(_b + 4u, s[1]); _cfg_wr32(_b + 8u, s[2]); } }
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00280d24; }
    s[2] = _cfg_u32(_cfg_f32(s[9]) / _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[8]) / _cfg_f32(s[5]));
    _cfg_wr32(r0, s[4]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x8u), s[6]);
    r0 = 0x1u;
L_00280d24:;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00289a58, 104)
extern "C" u32 __h18_lift_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58");
extern "C" u32 __h18_lift_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r1);
    sp = (sp) - (0x18u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x8u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = 0x10u;
    _cfg_wr32((sp + 0xcu), r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr16((sp + 0x14u), r0);
    r2 = 0x1e15ccu;
    r0 = 0x43e3b0u;
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r2);
    r1 = (r0) + (0x18u);
    r2 = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0xeu)); }
    sp = (sp) + (0x18u);
    if (!Z) { r4 = (r0) + (0x820u); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_00139c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139c9c"); // 0x00139c9c
// DECOMP_FUNC(0x002bb54c, 104)
extern "C" u32 __h18_lift_002bb54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb54c");
extern "C" u32 __h18_lift_002bb54c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44e458u;
    r0 = _cfg_rd8s((r6 + 0x1u));
    r1 = _cfg_rd8s((r6 + 0x2u));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r5 = 0x4c6464u; }
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002bb5a8; }
L_002bb56c:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002bb56c; }
    r0 = _cfg_rd8((r6 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb5a0; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_00139c9c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x1u), r0);
L_002bb5a0:;
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x2u), r0);
L_002bb5a8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x002bf86c, 104)
extern "C" u32 __h18_lift_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c");
extern "C" u32 __h18_lift_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) | (r1);
    r2 = r0;
    _cfg_logic_f((r3) & (0x3u), N, Z);
    if (Z) { r12 = 0x1010101u; }
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    if (!Z) { goto L_002bf8ac; }
L_002bf884:;
    r3 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    lr = _cfg_uqsub8(r12, r3);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32(r2, r3); r2 = (r2 + 0x4u); }
    if (Z) { goto L_002bf884; }
L_002bf898:;
    r1 = (r3) & (0xffu); _cfg_logic_f(r1, N, Z);
    if (!Z) { r3 = (r3 >> 8u); }
    _cfg_wr8(r2, r1);
    r2 = (r2 + 0x1u);
    if (!Z) { goto L_002bf898; }
    sp += 4u;
    return r0;
L_002bf8ac:;
    r3 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8(r2, r3);
    r2 = (r2 + 0x1u);
    if (Z) { sp += 4u; return r0; }
    r3 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8(r2, r3);
    r2 = (r2 + 0x1u);
    if (!Z) { goto L_002bf8ac; }
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a028, 108)
extern "C" u32 __h18_lift_0022a028(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a028");
extern "C" u32 __h18_lift_0022a028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r5 = r1;
    sp = (sp) - (0xcu);
    r1 = 0x3u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    _cfg_wr8((sp + 0x4u), r4);
    r3 = _cfg_rd32((sp + 0x4u));
    r1 = 0x2d0630u;
    r2 = r0;
    r3 = (r3) & ~(0xff0000u);
    r3 = (r3) & ~(0xff00u);
    r3 = (r3) | ((r5 << 8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x4u;
    r1 = r7;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024205c, 108)
extern "C" u32 __h18_lift_0024205c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024205c");
extern "C" u32 __h18_lift_0024205c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = 0xbu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_002420b8; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1455dcu;
    _cfg_wr16((sp + 0x28u), r4);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x26u)); }
    if (!Z) { goto L_002420bc; }
L_002420b8:;
    r0 = 0x0u;
L_002420bc:;
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a882c, 108)
extern "C" u32 __h18_lift_002a882c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a882c");
extern "C" u32 __h18_lift_002a882c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002b5c40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    if (!Z) { r5 = r0; }
    if (!Z) { r6 = sp; }
    if (Z) { goto L_002a888c; }
L_002a8850:;
    { u32 _a = r4; u32 _wb = (r4 + 0x2u); r0 = _cfg_rd16(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x3au, N, Z, C, V);
    if (!Z) { goto L_002a8850; }
    r1 = 0x4u;
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    r1 = r6;
    r0 = (r0 << 1u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002a888c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c4b84, 108)
extern "C" u32 __h18_lift_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84");
extern "C" u32 __h18_lift_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r8 = 0x465120u;
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((r8 + 0x4u));
    r5 = r3;
    s[16] = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    _cfg_wr32(sp, s[16]);
    r3 = r5;
    r2 = r7;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r1 = r5; }
    if (!Z) { r0 = __h18_call_002c3b48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r8 + 0x4u));
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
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

// DECOMP_FUNC(0x002ef824, 108)
extern "C" u32 __h18_lift_002ef824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ef824");
extern "C" u32 __h18_lift_002ef824(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r4 = 0x43e310u;
    r0 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr8((r4 + 0x1u), r1);
    if (!Z) { goto L_002ef888; }
    r0 = __h18_call_00104184(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00103ccc(r0, r1, r2, r3); }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_001eb410(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r5 = 0x0u;
    if (N) { goto L_002ef884; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_00210278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_002ef888; }
L_002ef884:;
    _cfg_wr8((r4 + 0x1u), r5);
L_002ef888:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021ddac, 112)
extern "C" u32 __h18_lift_0021ddac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021ddac");
extern "C" u32 __h18_lift_0021ddac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x447a28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = _cfg_rd32((r3 + 0x4u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0021ddf8; }
L_0021ddc8:;
    r5 = ((r3 << 4u)) - (r3);
    r5 = (r5) + ((r3 << 5u));
    r5 = (r12) + ((r5 << 3u));
    r5 = _cfg_rd32((r5 + 0x12cu));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_0021de00; }
    r0 = ((r3 << 4u)) - (r3);
    r0 = (r0) + ((r3 << 5u));
    r0 = (r12) + ((r0 << 3u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x66u), r1);
    _cfg_wr16((r0 + 0x68u), r2);
L_0021ddf8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0021de00:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0021ddc8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024b804, 112)
extern "C" u32 __h18_lift_0024b804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024b804");
extern "C" u32 __h18_lift_0024b804(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x20u));
    { u32 _a = (r2 + 0xc0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) * (r3);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; } }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd32((r0 + 0x18u));
    r12 = 0xcccccccdu;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = (r1) - (r3);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u64 _p = (static_cast<u64>(r12) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r12 = (~(0x0u));
    r0 = (r0 >> 5u);
    r0 = r4 + (r0 * r2);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 3u));
    r3 = (r1) + (0xcu);
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    s[6] = _cfg_rd32(_b + 12u);
    s[7] = _cfg_rd32(_b + 16u);
    }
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
    r2 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x10u), r12);
    r0 = (r0 + 0x10u);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x002ebd80, 112)
extern "C" u32 __h18_lift_002ebd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ebd80");
extern "C" u32 __h18_lift_002ebd80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4e1f68u;
    r6 = r1;
    r5 = (r0) + (0x400u);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x184u);
    r5 = (r5) + (0x384u);
    r0 = _cfg_rd8((r0 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ebde8; }
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (C) { goto L_002ebde8; }
    r0 = r4;
    r0 = __h18_call_00266e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ebde8; }
    r0 = (r5) + ((r4 << 2u));
    r1 = r6;
    r0 = _cfg_rd32((r0 + 0x87cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdc08(r0, r1, r2, r3); }
    r2 = _cfg_rd32((r5 + 0xa40u));
    r1 = 0x1u;
    r1 = (r2) & ~(((r4 >= 32u) ? 0u : (r1 << (r4 & 31u))));
    _cfg_wr32((r5 + 0xa40u), r1);
L_002ebde8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f46e4, 112)
extern "C" u32 __h18_lift_002f46e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f46e4");
extern "C" u32 __h18_lift_002f46e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r3 = 0x448e18u;
    r5 = 0x3e7u;
    r2 = 0x0u;
L_002f46f4:;
    r12 = ((r2 << 3u)) - (r2);
    r12 = (r12) + ((r2 << 4u));
    r4 = _cfg_rd32((r3 + (r12 << 2u)));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f4740; }
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_002f4734; }
    r12 = (r3) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_002f4734; }
    r0 = ((r2 << 3u)) - (r2);
    r0 = (r0) + ((r2 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r3) + ((r0 << 2u));
    return r0;
L_002f4734:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N != V) { goto L_002f46f4; }
L_002f4740:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a36c, 116)
extern "C" u32 __h18_lift_0021a36c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a36c");
extern "C" u32 __h18_lift_0021a36c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x464110u; }
    if (!Z) { r7 = (~(0x0u)); }
    if (Z) { goto L_0021a3d4; }
L_0021a388:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r7; }
    if (Z) { goto L_0021a3b8; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021a3d8; }
L_0021a3b8:;
    r1 = _cfg_rd32((r4 + 0x80u));
    r4 = _cfg_rd32((r4 + 0xacu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { r5 = r0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0021a388; }
L_0021a3d4:;
    r0 = r5;
L_0021a3d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245b44, 116)
extern "C" u32 __h18_lift_00245b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245b44");
extern "C" u32 __h18_lift_00245b44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x433158u;
    sp = (sp) - (0x30u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00131454(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00245ba8; }
    r1 = 0x0u;
    r0 = 0x19u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x124704u;
    r2 = r0;
    r3 = 0x2cu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_00245ba8:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e094, 116)
extern "C" u32 __h18_lift_0027e094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e094");
extern "C" u32 __h18_lift_0027e094(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r8 = r4;
L_0027e0a4:;
    r5 = (r7) + ((r4 << 4u));
    r0 = _cfg_rd32((r5 + 0x968u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e0c4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x968u), r8);
L_0027e0c4:;
    r0 = _cfg_rd32((r5 + 0x960u));
    r6 = (r5) + (0x960u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e0f4; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x960u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r6, r8);
L_0027e0f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    _cfg_wr32((r5 + 0x96cu), r8);
    if (!C) { goto L_0027e0a4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002840b8, 116)
extern "C" u32 __h18_lift_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8");
extern "C" u32 __h18_lift_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x433158u;
    sp = (sp) - (0x40u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002aa224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028411c; }
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1453fcu;
    r2 = r0;
    r3 = 0x3cu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0028411c:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e5c8, 116)
extern "C" u32 __h18_lift_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8");
extern "C" u32 __h18_lift_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dd20u;
    r12 = _cfg_rd32((r1 + 0x4u));
    r2 = (r12) + (0x400u);
    r1 = _cfg_rd32((r12 + 0x754u));
    r2 = (r2) + (0x354u);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (N == V) { return r0; }
    r3 = (r12) + (0x400u);
    r3 = (r3) + (0x358u);
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    _cfg_wr8((r1 + r3), r0);
    r0 = _cfg_rd32(r2);
    r1 = (r0) + (0x1u);
    _cfg_wr32(r2, r1);
    r0 = _cfg_rd8((r12 + 0x74eu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r0 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r12) + (0x400u);
    if (Z) { r2 = 0xau; }
    if (!Z) { r2 = 0x9u; }
    r0 = (r0) + (0x388u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029fa74, 116)
extern "C" u32 __h18_lift_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74");
extern "C" u32 __h18_lift_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x433158u;
    sp = (sp) - (0x20u);
    r0 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029fad8; }
    r1 = 0x4u;
    r0 = 0x5u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1f64c4u;
    r2 = r0;
    r3 = 0x1cu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0029fad8:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae3f0, 116)
extern "C" u32 __h18_lift_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0");
extern "C" u32 __h18_lift_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x433158u;
    sp = (sp) - (0x70u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0014c978(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ae454; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x14514cu;
    _cfg_wr16((sp + 0x28u), r4);
    r2 = r0;
    _cfg_wr32(sp, r1);
    r3 = 0x68u;
    r1 = r6;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002ae454:;
    sp = (sp) + (0x70u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b492c, 116)
extern "C" u32 __h18_lift_002b492c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b492c");
extern "C" u32 __h18_lift_002b492c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x404378u;
    r1 = 0x0u;
L_002b4934:;
    r3 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd32((r2 + (r3 << 2u)));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (C && !Z) { goto L_002b4960; }
    r12 = (r2) + ((r3 << 2u));
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (C && !Z) { goto L_002b4960; }
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 2u));
    return r0;
L_002b4960:;
    r3 = (r2) + ((r3 << 2u));
    r12 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!C || Z) { r3 = _cfg_rd32((r3 + 0x10u)); }
    if (!C || Z) { (void)_cfg_sub_f(r0, r3, N, Z, C, V); }
    if (C && !Z) { goto L_002b4988; }
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0xcu);
    return r0;
L_002b4988:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002b4934; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bac34, 116)
extern "C" u32 __h18_lift_002bac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac34");
extern "C" u32 __h18_lift_002bac34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002baca0; }
    r2 = (~(0x0u));
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002baca0; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_002baca0:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bd13c, 116)
extern "C" u32 __h18_lift_002bd13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd13c");
extern "C" u32 __h18_lift_002bd13c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    r0 = 0x433158u;
    sp = (sp) - (0x30u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00131454(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002bd1a0; }
    r1 = 0x0u;
    r0 = 0x19u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x124704u;
    r2 = r0;
    r3 = 0x2cu;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr16((sp + 0x24u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002bd1a0:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1a48, 116)
extern "C" __attribute__((naked)) void engine_func_002c1a48() {
    asm volatile(
        ".thumb\n"
        ".hword 0x0003\n"
        ".hword 0x430b\n"
        ".hword 0xb510\n"
        ".hword 0x079b\n"
        ".hword 0xd11c\n"
        ".hword 0x2a04\n"
        ".hword 0xd31a\n"
        ".hword 0xc808\n"
        ".hword 0xc910\n"
        ".hword 0x1f12\n"
        ".hword 0x42a3\n"
        ".hword 0xd0f8\n"
        ".hword 0x0618\n"
        ".hword 0x0621\n"
        ".hword 0x0e00\n"
        ".hword 0x0e09\n"
        ".hword 0x1a40\n"
        ".hword 0xd10e\n"
        ".hword 0x0418\n"
        ".hword 0x0421\n"
        ".hword 0x0c00\n"
        ".hword 0x0c09\n"
        ".hword 0x1a40\n"
        ".hword 0xd108\n"
        ".hword 0x0218\n"
        ".hword 0x0221\n"
        ".hword 0x0a00\n"
        ".hword 0x0a09\n"
        ".hword 0x1a40\n"
        ".hword 0xd102\n"
        ".hword 0x0e18\n"
        ".hword 0x0e21\n"
        ".hword 0x1a40\n"
        ".hword 0xbd10\n"
        ".hword 0x2a00\n"
        ".hword 0xd003\n"
        ".hword 0x07d3\n"
        ".hword 0xd003\n"
        ".hword 0x1c52\n"
        ".hword 0xe007\n"
        ".hword 0x2000\n"
        ".hword 0xbd10\n"
        ".hword 0x7803\n"
        ".hword 0x780c\n"
        ".hword 0x1c40\n"
        ".hword 0x1c49\n"
        ".hword 0x1b1b\n"
        ".hword 0xd107\n"
        ".hword 0x7803\n"
        ".hword 0x780c\n"
        ".hword 0x1c40\n"
        ".hword 0x1c49\n"
        ".hword 0x1b1b\n"
        ".hword 0xd101\n"
        ".hword 0x1e92\n"
        ".hword 0xd1f1\n"
        ".hword 0x0018\n"
        ".hword 0xbd10\n"
    );
}

// DECOMP_FUNC(0x00201234, 120)
extern "C" u32 __h18_lift_00201234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00201234");
extern "C" u32 __h18_lift_00201234(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r4;
    if (Z) { goto L_00201264; }
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002012a4; }
    goto L_0020129c;
L_00201264:;
    /* nop */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002012a4; }
    r0 = r4;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r1 = 0x0u;
    r0 = 0x3u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0020129c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002012a4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002543f8, 120)
extern "C" u32 __h18_lift_002543f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002543f8");
extern "C" u32 __h18_lift_002543f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x447a28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = _cfg_rd32((r3 + 0x4u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x4a1264u; }
    if (Z || (N != V)) { goto L_0025444c; }
L_00254414:;
    r5 = ((r3 << 4u)) - (r3);
    r5 = (r5) + ((r3 << 5u));
    r5 = (r12) + ((r5 << 3u));
    r5 = _cfg_rd32((r5 + 0x12cu));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_00254454; }
    r0 = ((r3 << 4u)) - (r3);
    r0 = (r0) + ((r3 << 5u));
    r4 = 0x0u;
    r0 = (r12) + ((r0 << 3u));
    r3 = (r0) + (0x100u);
    _cfg_wr16((r3 + 0x60u), r1);
    _cfg_wr16((r3 + 0x62u), r2);
    _cfg_wr8((r0 + 0x164u), r4);
L_0025444c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00254454:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00254414; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026959c, 120)
extern "C" u32 __h18_lift_0026959c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026959c");
extern "C" u32 __h18_lift_0026959c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002695e8; }
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002695e8; }
    r0 = (r0) - (0x18u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    r1 = (~(0x0u));
    if (!Z) { _cfg_wr32((r0 + 0x28u), r1); r0 = (r0 + 0x28u); }
    r2 = (r2 >> 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002695e8; }
L_002695d8:;
    _cfg_wr32((r0 + 0x28u), r1);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = (r0 + 0x50u);
    if (!Z) { goto L_002695d8; }
L_002695e8:;
    r0 = _cfg_rd16(r4);
    r1 = 0x473590u;
    r0 = (r0) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00292c04, 120)
extern "C" u32 __h18_lift_00292c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292c04");
extern "C" u32 __h18_lift_00292c04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x68u);
    r4 = r0;
    if (Z) { goto L_00292c2c; }
    r1 = 0x0u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    goto L_00292c3c;
L_00292c2c:;
    r1 = 0x1u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
L_00292c3c:;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x32c8fcu;
    r2 = r0;
    r3 = 0x60u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x8u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x68u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a803c, 120)
extern "C" u32 __h18_lift_002a803c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a803c");
extern "C" u32 __h18_lift_002a803c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) + (0x4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = r0;
    r3 = 0x2aaaaaabu;
    r0 = (r2) - (r1);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 3u);
    r2 = (r2) - (_cfg_asr32(r0, 31u));
    if (C && !Z) { r0 = (r2) & (0x1u); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a8088; }
L_002a807c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a807c; }
L_002a8088:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002a80a8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002a80a8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f11c4, 120)
extern "C" u32 __h18_lift_002f11c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f11c4");
extern "C" u32 __h18_lift_002f11c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x439ca8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_002f1208; }
    r0 = __h18_call_003ae91c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { r0 = __h18_call_003ae25c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003ae610(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1204; }
L_002f1200:;
    r0 = 0x1u;
L_002f1204:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f1208:;
    /* nop */
    r0 = __h18_call_003ae610(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { r0 = __h18_call_003ae4d0(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    /* nop */
    r0 = __h18_call_003ae91c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002f1200; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00208a84, 124)
extern "C" u32 __h18_lift_00208a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00208a84");
extern "C" u32 __h18_lift_00208a84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x790u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00208aac; }
    r4 = 0x0u;
    _cfg_wr8((r0 + 0x790u), r4);
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00208ac8; case 1u: goto L_00208ac8; case 2u: goto L_00208aac; case 3u: goto L_00208ac8; case 4u: goto L_00208aac; case 5u: goto L_00208ac8; default: break; } }
L_00208aac:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00208ac8:;
    /* nop/hint */
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00208aac; }
    r0 = r0;
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x3u), r4);
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x1cu), r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021e8f0, 124)
extern "C" u32 __h18_lift_0021e8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021e8f0");
extern "C" u32 __h18_lift_0021e8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_0021e924; }
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e950; }
L_0021e91c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0021e924:;
    /* nop */
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0021e91c; }
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0021e964;
L_0021e950:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_00287990(r0, r1, r2, r3); }
L_0021e964:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295208, 124)
extern "C" u32 __h18_lift_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208");
extern "C" u32 __h18_lift_00295208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x40u));
    r2 = 0x47e508u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r1 = (r1) - (0x1u); }
    if (Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr32((r0 + 0x40u), r1); }
    if (!Z) { goto L_0029526c; }
L_0029522c:;
    r4 = (r2) + ((r1 << 2u));
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295270; }
    r12 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_00295270; }
    r0 = __h18_call_0023e030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295264; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00295264:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
L_0029526c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00295270:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0029522c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295284, 124)
extern "C" u32 __h18_lift_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284");
extern "C" u32 __h18_lift_00295284(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_0023e4d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002952fc; }
    r0 = _cfg_rd8((r4 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002952f8; }
    r0 = r4;
    r0 = __h18_call_0033f3ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_0033f460(r0, r1, r2, r3); }
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x3du), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002952f0; }
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x4u), r1);
L_002952f0:;
    r0 = r4;
    r0 = __h18_call_0033eadc(r0, r1, r2, r3);
L_002952f8:;
    r0 = 0x1u;
L_002952fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ada98, 124)
extern "C" u32 __h18_lift_002ada98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ada98");
extern "C" u32 __h18_lift_002ada98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = r2;
    r8 = r3;
    r0 = __h18_call_002b5c40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8804465u; }
    if (!Z) { r5 = r0; }
    if (!Z) { r6 = sp; }
    if (Z) { goto L_002adb08; }
L_002adac4:;
    { u32 _a = r4; u32 _wb = (r4 + 0x2u); r0 = _cfg_rd16(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x3au, N, Z, C, V);
    if (!Z) { goto L_002adac4; }
    r1 = 0x4u;
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    r1 = r6;
    r0 = (r0 << 1u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r5);
    r2 = r7;
    r3 = r8;
    r12 = _cfg_rd32((r0 + 0x18u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002adb08:;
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

// DECOMP_FUNC(0x00211f0c, 128)
extern "C" u32 __h18_lift_00211f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00211f0c");
extern "C" u32 __h18_lift_00211f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = r3;
    r0 = _cfg_sub_f(r0, r5, N, Z, C, V);
    { u32 _sa = (r1), _sb = (r6), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00211f88; }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = r5;
    r1 = r6;
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x0u;
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32(sp, r2);
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = r5;
    r3 = r6;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = (r4) + (0x40u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
L_00211f88:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00249508, 128)
extern "C" u32 __h18_lift_00249508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00249508");
extern "C" u32 __h18_lift_00249508(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x50u));
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002572dc(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r6, 0xau, N, Z, C, V);
    if (!C) { switch (r6) { case 0u: goto L_0024952c; case 1u: goto L_00249558; case 2u: goto L_0024956c; case 3u: goto L_0024952c; case 4u: goto L_00249558; case 5u: goto L_0024952c; case 6u: goto L_0024952c; case 7u: goto L_0024952c; case 8u: goto L_0024952c; case 9u: goto L_00249558; default: break; } }
L_0024952c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00249558:;
    r0 = ((r5) & 0xFFFFu);
    r1 = 0x20080027u;
    r0 = __h18_call_002de208(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0024956c:;
    r0 = ((r5) & 0xFFFFu);
    r1 = 0x200000a7u;
    r0 = __h18_call_002de208(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b9438, 128)
extern "C" u32 __h18_lift_002b9438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b9438");
extern "C" u32 __h18_lift_002b9438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x5b0u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b9468; }
    r2 = 0x40u;
    r1 = (r4) + (0x530u);
    r0 = r5;
    r0 = __h18_call_002c1a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b94b4; }
L_002b9468:;
    r1 = r5;
    r0 = (r4) + (0x530u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = (r4) + (0x530u);
    r0 = (r4) + (0x570u);
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    r2 = (r4) + (0x1000u);
    r1 = (r4) + (0x1000u);
    r3 = (r4) + (0x530u);
    r2 = (r2) + (0x10cu);
    r1 = (r1) + (0x14cu);
    r0 = r4;
    r0 = __h18_call_002bbdac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = __h18_call_002bbd58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5b0u), r0);
L_002b94b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
