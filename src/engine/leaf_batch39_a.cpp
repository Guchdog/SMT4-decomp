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

extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002a6458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6458"); // 0x002a6458
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a728c"); // 0x002a728c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002a71c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a71c0"); // 0x002a71c0
extern "C" u32 __h18_call_0014ec5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014ec5c"); // 0x0014ec5c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002a6300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6300"); // 0x002a6300
extern "C" u32 __h18_call_002a6324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6324"); // 0x002a6324
extern "C" u32 __h18_call_002a6330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6330"); // 0x002a6330


extern "C" u32 __h18_call_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858"); // 0x00123858
extern "C" u32 __h18_call_0019feac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019feac"); // 0x0019feac
extern "C" u32 __h18_call_00253f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f24"); // 0x00253f24
extern "C" u32 __h18_call_00253f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f64"); // 0x00253f64
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_00288718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_CanOpenSubScreen"); // 0x00288718
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b4a0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4a0c"); // 0x002b4a0c
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8



extern "C" u32 __h18_call_00146d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146d40"); // 0x00146d40
extern "C" u32 __h18_call_00153268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153268"); // 0x00153268
extern "C" u32 __h18_call_00155d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155d60"); // 0x00155d60
extern "C" u32 __h18_call_0015a30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a30c"); // 0x0015a30c
extern "C" u32 __h18_call_0015e07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015e07c"); // 0x0015e07c
extern "C" u32 __h18_call_001db890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001db890"); // 0x001db890
extern "C" u32 __h18_call_0023167c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023167c"); // 0x0023167c
extern "C" u32 __h18_call_0026d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetVisibility"); // 0x0026d8c0
extern "C" u32 __h18_call_0027d35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d35c"); // 0x0027d35c
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a4528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4528"); // 0x002a4528
extern "C" u32 __h18_call_002b09c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b09c4"); // 0x002b09c4
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002bbb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bbb2c"); // 0x002bbb2c
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002e0d38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e0d38"); // 0x002e0d38
extern "C" u32 __h18_call_002e0d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e0d84"); // 0x002e0d84
extern "C" u32 __h18_call_0039983c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039983c"); // 0x0039983c
extern "C" u32 __h18_call_0039bf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039bf14"); // 0x0039bf14
extern "C" u32 __h18_call_0039c26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c26c"); // 0x0039c26c
extern "C" u32 __h18_call_0039c4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c4dc"); // 0x0039c4dc
extern "C" u32 __h18_call_003bbed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bbed4"); // 0x003bbed4
extern "C" u32 __h18_call_003c8130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c8130"); // 0x003c8130
extern "C" u32 __h18_call_003da0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003da0b4"); // 0x003da0b4


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0013af78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013af78
extern "C" u32 battle_func_0013af88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013af88
extern "C" u32 battle_func_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ba5f8
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 bibleMain_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269cc8
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 engine_func_0011c240(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011c240
extern "C" u32 engine_func_00155a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155a80
extern "C" u32 engine_func_0024db60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024db60
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002b9438(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9438
extern "C" u32 engine_func_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b34
extern "C" u32 engine_func_002c3628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3628
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4460
extern "C" u32 func_0010f83c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f83c
extern "C" u32 func_0010f9fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f9fc
extern "C" u32 func_0010fa10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fa10
extern "C" u32 func_0010fa60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fa60
extern "C" u32 func_0010ffd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010ffd8
extern "C" u32 func_0011d020(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011d020
extern "C" u32 func_00138274(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138274
extern "C" u32 func_0022507c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022507c
extern "C" u32 func_00225128(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00225128
extern "C" u32 func_00245060(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245060
extern "C" u32 func_002568f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002568f4
extern "C" u32 func_002e0e5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e0e5c
extern "C" u32 func_00313128(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00313128
extern "C" u32 nn_sdk_func_002c5644(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5644
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_0039ce04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039ce04
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 39 A: 100 smallest disjoint TODO functions in the lower address band, encoded byte-for-byte.

// DECOMP_FUNC(0x00211b30, 20)
extern "C" u32 func_00211b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dea8u));
    return battle_func_002c45b8(t0, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x0022b144, 20)
extern "C" u32 engine_func_0022b144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x33u, a1, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0023e548, 20)
extern "C" u32 __h18_lift_0023e548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e548");
extern "C" u32 __h18_lift_0023e548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x20000u;
    return __h18_call_002a6458(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00241e74, 20)
extern "C" u32 func_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x241e84u))) : (a0);
    u32 t1 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(t0))) : (t0);
    return func_002e0e5c(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x0026e9c4, 20)
extern "C" u32 func_0026e9c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
    return engine_func_002b9438(t0, a0, a2, a3);
}

// DECOMP_FUNC(0x0029ea14, 20)
extern "C" u32 __h18_lift_0029ea14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea14");
extern "C" u32 __h18_lift_0029ea14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_0029ea28(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a06c8, 20)
extern "C" u32 __h18_lift_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8");
extern "C" u32 __h18_lift_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x200000u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    return __h18_call_001db890(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002a6214, 20)
extern "C" u32 __h18_lift_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214");
extern "C" u32 __h18_lift_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x10000u;
    return __h18_call_002a6458(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b5c2c, 20)
extern "C" __attribute__((naked)) void ui_func_002b5c2c() {
    asm volatile(
        ".arm\n"
        ".hword 0x2100, 0xe001, 0x1c49, 0x1c80\n"
        ".hword 0x8802, 0x2a00, 0xd1fa, 0x0008\n"
        ".hword 0x4770, 0xffff\n"
    );
}

// DECOMP_FUNC(0x002bdaac, 20)
extern "C" u32 __h18_lift_002bdaac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bdaac");
extern "C" u32 __h18_lift_002bdaac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r0 = (r0) + (0x1000u);
    r1 = r2;
    r0 = (r0) + (0x2b8u);
    r0 = r0;
    return __h18_call_002bdac0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00100bd4, 24)
extern "C" s32 crt_func_00100bd4(const char* s) {
    s32* err_ptr = reinterpret_cast<s32* (*)()>(0x002c6840u)(); // ARM blx #0x2c6840
    s32 saved_err = *err_ptr;
    s32 val = reinterpret_cast<s32 (*)(const char*, char**, s32)>(0x002c607du)(s, nullptr, 10); // Thumb bl #0x2c607c
    *err_ptr = saved_err;
    return val;
}

// DECOMP_FUNC(0x00103c08, 24)
extern "C" u32 func_00103c08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e368u));
    return nn_sdk_func_002c5644(0x0u, 0x0u, t0, a3);
}

// DECOMP_FUNC(0x00104274, 24)
extern "C" u32 engine_func_00104274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c3a24(0x4e4138u, a1, a2, a3);
    return func_0011d020(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010fbe8, 24)
extern "C" u32 func_0010fbe8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x40b5b4u + 0x8u)));
    return engine_func_0011c240(0x4e6c74u, t0, a2, a3);
}

// DECOMP_FUNC(0x001130a4, 24)
extern "C" u32 battle_func_001130a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0013af78(a0, a1, a2, a3);
    u32 t1 = battle_func_002ba5f8(t0, 0u, 0u, 0u);
    return battle_func_0013af88(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0013a00c, 24)
extern "C" u32 __h18_lift_0013a00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a00c");
extern "C" u32 __h18_lift_0013a00c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r2;
    r2 = r1;
    r1 = r0;
    r0 = 0x4e6f14u;
    return __h18_call_00153268(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001a8b4c, 24)
extern "C" u32 script_vm_func_001a8b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001b0c98, 24)
extern "C" u32 func_001b0c98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433048u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001b45c8, 24)
extern "C" u32 func_001b45c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e28u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d1b1c, 24)
extern "C" u32 camp_func_001d1b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x0u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d2e0c, 24)
extern "C" u32 func_001d2e0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d38e4, 24)
extern "C" u32 __h18_lift_001d38e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001d38e4");
extern "C" u32 __h18_lift_001d38e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44d180u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001d3a84, 24)
extern "C" u32 func_001d3a84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44d1c8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001e1300, 24)
extern "C" u32 func_001e1300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43de80u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001e2848, 24)
extern "C" u32 func_001e2848(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4475b8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001ea910, 24)
extern "C" u32 func_001ea910(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e110u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001eb238, 24)
extern "C" u32 func_001eb238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e300u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002116ac, 24)
extern "C" u32 camp_func_002116ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x15u, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00229870, 24)
extern "C" u32 func_00229870(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00313128(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x00229bb8, 24)
extern "C" u32 func_00229bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_0022507c(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x0022a094, 24)
extern "C" u32 camp_func_0022a094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x5u, 0x4u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0022a0ac, 24)
extern "C" u32 camp_func_0022a0ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x5u, 0x0u, a2, a3);
    return Tbb_GetPayloadData(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00230a90, 24)
extern "C" u32 script_vm_func_00230a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x17u, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00240e8c, 24)
extern "C" u32 __h18_lift_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c");
extern "C" u32 __h18_lift_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8(r0);
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00240e9c; }
    return __h18_call_0029e3bc(r0, r1, r2, r3);
L_00240e9c:;
    /* nop */
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x00242a80, 24)
extern "C" u32 script_vm_func_00242a80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00225128(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x00246a98, 24)
extern "C" u32 __h18_lift_00246a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246a98");
extern "C" u32 __h18_lift_00246a98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = r0;
    s[1] = 0x3b808081u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return __h18_call_002bf710(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00247414, 24)
extern "C" u32 engine_func_00247414(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00249f1c, 24)
extern "C" u32 ui_func_00249f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return engine_func_002c4460(t1, a0, a2, a3);
}

// DECOMP_FUNC(0x0024f6e4, 24)
extern "C" u32 script_vm_func_0024f6e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0024f7e8, 24)
extern "C" u32 script_vm_func_0024f7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x2u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002533cc, 24)
extern "C" u32 script_vm_func_002533cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002533e4, 24)
extern "C" u32 script_vm_func_002533e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00253814, 24)
extern "C" u32 engine_func_00253814(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x42200000u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    u32 t1 = 0x40a00000u; f32 f1; __builtin_memcpy(&f1, &t1, 4);
    return func_002568f4(0xau, a1, a2, a3);
}

// DECOMP_FUNC(0x00276bc0, 24)
extern "C" u32 script_vm_func_00276bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t1 = (t0 + 0x40u);
    return script_vm_func_0039ce04(t1, a0, t0, a3);
}

// DECOMP_FUNC(0x00288700, 24)
extern "C" u32 __h18_lift_00288700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288700");
extern "C" u32 __h18_lift_00288700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e190u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x2300u);
    r0 = _cfg_rd8((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00288718(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00289628, 24)
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return engine_func_002c4460(t1, a0, a2, a3);
}

// DECOMP_FUNC(0x002920cc, 24)
extern "C" u32 script_vm_func_002920cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0029ebc4, 24)
extern "C" u32 __h18_lift_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4");
extern "C" u32 __h18_lift_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8(r0);
    r0 = (r0 + 0x10u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029ebd4; }
    return __h18_call_0029f260(r0, r1, r2, r3);
L_0029ebd4:;
    /* nop */
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x002b0188, 24)
extern "C" void* func_00138b90(void* manager_entry, u32 node_index);

extern "C" void* ui_func_002b0188(u32 group, u32 node_index) {
    const u32 table = *reinterpret_cast<const u32*>(0x0044ea28u);
    const u32 manager_entry = *reinterpret_cast<const u32*>(table + group * 24u);
    return func_00138b90(
        reinterpret_cast<void*>(static_cast<uintptr_t>(manager_entry)), node_index);
}

// DECOMP_FUNC(0x002b49f4, 24)
extern "C" u32 __h18_lift_002b49f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b49f4");
extern "C" u32 __h18_lift_002b49f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002b4a0c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b4ea0, 24)
extern "C" u32 __h18_lift_002b4ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ea0");
extern "C" u32 __h18_lift_002b4ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r2;
    r2 = r1;
    r1 = r0;
    r0 = 0x4e6f14u;
    return __h18_call_00146d40(r0, r1, r2, r3);
    return r0;
}

// 0x00145798 is an existing ARM tail helper inside func_00145788's span.
asm(".global AsdResource_ResolveSubindexTail\n"
    ".set AsdResource_ResolveSubindexTail, 0x00145798");
extern "C" u32 AsdResource_ResolveSubindexTail(u32 manager_entry, u32 subindex);

// DECOMP_FUNC(0x002b96f0, 24)
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex) {
    const u32 table = *reinterpret_cast<const u32*>(0x0044ea28u);
    const u32 manager_entry = *reinterpret_cast<const u32*>(table + group * 24u);
    return AsdResource_ResolveSubindexTail(manager_entry, subindex);
}

// DECOMP_FUNC(0x002bd48c, 24)
extern "C" u32 __h18_lift_002bd48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd48c");
extern "C" u32 __h18_lift_002bd48c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r2;
    r2 = r1;
    r1 = r0;
    r0 = 0x4e8568u;
    return __h18_call_00155d60(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bf75c, 24)
extern "C" u32 __h18_lift_002bf75c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf75c");
extern "C" u32 __h18_lift_002bf75c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = (r0) + (0x18u);
    r1 = (r0) + (0x4u);
    r2 = (r2) + (0x18u);
    r0 = r0;
    return __h18_call_002bf774(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00103c54, 28)
extern "C" u32 func_00103c54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0010ffd8(0x1u, a1, a2, a3);
    return engine_func_002c3628(0x46519cu, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010fc44, 28)
extern "C" u32 __h18_lift_0010fc44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010fc44");
extern "C" u32 __h18_lift_0010fc44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0e0ebf6u; }
    if (Z) { return r0; }
    r2 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0e0ebebu; }
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x001596c0, 28)
extern "C" u32 __h18_lift_001596c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001596c0");
extern "C" u32 __h18_lift_001596c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    r2 = r1;
    r0 = 0x4eac5cu;
    r3 = 0x1000u;
    r1 = r12;
    return __h18_call_002bbb2c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001e0578, 28)
extern "C" u32 camp_func_001e0578(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x1u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001f4aa8, 28)
extern "C" u32 camp_func_001f4aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x2u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001ff3a8, 28)
extern "C" u32 ui_func_001ff3a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_00155a80(t0, 0u, 0u, 0u);
    return engine_func_002c4360(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0020d530, 28)
extern "C" u32 script_vm_func_0020d530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbd0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0021df5c, 28)
extern "C" u32 engine_func_0021df5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc10u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0021e054, 28)
extern "C" u32 __h18_lift_0021e054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021e054");
extern "C" u32 __h18_lift_0021e054(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e068; }
    return __h18_call_0027d35c(r0, r1, r2, r3);
L_0021e068:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c840, 28)
extern "C" u32 __h18_lift_0023c840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c840");
extern "C" u32 __h18_lift_0023c840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023c854; }
    return __h18_call_003c8130(r0, r1, r2, r3);
L_0023c854:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023f640, 28)
extern "C" u32 __h18_lift_0023f640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023f640");
extern "C" u32 __h18_lift_0023f640(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023f654; }
    return __h18_call_003da0b4(r0, r1, r2, r3);
L_0023f654:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00244f04, 28)
extern "C" u32 func_00244f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b84u + (a0 << 0x2u))));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b7cu + (a0 << 0x2u))));
    return engine_func_002c2b34(t1, t0, 0x464b7cu, a3);
}

// DECOMP_FUNC(0x00248268, 28)
extern "C" u32 engine_func_00248268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc30u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0024aed4, 28)
extern "C" u32 engine_func_0024aed4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc50u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x00298fa8, 28)
extern "C" u32 __h18_lift_00298fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fa8");
extern "C" u32 __h18_lift_00298fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x1000u);
    _cfg_wr8((r1 + 0x2f1u), r0);
    r0 = (r0) ^ (0x1u);
    return __h18_call_0026d8c0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0029a368, 28)
extern "C" u32 engine_func_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = (t1 + 0x8b0u);
    return engine_func_0024db60(t2, a0, t0, a3);
}

// DECOMP_FUNC(0x0029a504, 28)
extern "C" u32 __h18_lift_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a504");
extern "C" u32 __h18_lift_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x85u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029a518; }
    s[0] = 0x0u;
    return __h18_call_002b9708(r0, r1, r2, r3);
L_0029a518:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a2d34, 28)
extern "C" u32 __h18_lift_002a2d34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2d34");
extern "C" u32 __h18_lift_002a2d34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a2d48; }
    r0 = 0x4ead10u;
    return __h18_call_0015e07c(r0, r1, r2, r3);
L_002a2d48:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a61f8, 28)
extern "C" u32 __h18_lift_002a61f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a61f8");
extern "C" u32 __h18_lift_002a61f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[544];
    _cfg_zero_sp(sp_buf, 544u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 544));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x2fu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = 0x2fu;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x10000u;
    return __h18_call_002a6458(r0, r1, r2, r3);
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r0;
    sp = (sp) - (0x19cu);
    r8 = r2;
    r7 = r3;
    r6 = r1;
    r0 = r1;
    r0 = __h18_call_002a728c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_002a62f4; }
    r1 = 0x80u;
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x98u);
    r2 = r8;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_002a62f4; }
    r9 = 0x0u;
    _cfg_wr8((r5 + 0xdu), r9);
    r1 = r8;
    r0 = r6;
    _cfg_wr32((r5 + 0x8u), r9);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002a62f4; }
    r6 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_0014ec5c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r0) + (0xcu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { return __h18_call_002a6300(r0, r1, r2, r3); }
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return __h18_call_002a6324(r0, r1, r2, r3); }
    r1 = (0x2a62e4u) + (0xfcu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b67e1u)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    return __h18_call_002a6330(r0, r1, r2, r3);
L_002a62f4:;
    sp = (sp) + (0x19cu);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x002aea60, 28)
extern "C" u32 __h18_lift_002aea60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aea60");
extern "C" u32 __h18_lift_002aea60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = 0x24u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x24u;
    r0 = r0;
    return __h18_call_002aea7c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b2504, 28)
extern "C" u32 __h18_lift_002b2504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b2504");
extern "C" u32 __h18_lift_002b2504(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00253f64(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00253f24(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002b2520(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b9408, 28)
extern "C" u32 engine_func_002b9408(u32 a0, u32 a1, u32 a2) {
    if (a2 == 0u) {
        a2 = reinterpret_cast<u32 (*)(u32, u32)>(0x002c68e3u)(0u, 4u); // Thumb bl #0x2c68e2
    }
    return reinterpret_cast<u32 (*)(u32, u32, u32, u32)>(0x002c6389u)(0u, a0, a1, a2); // Thumb bl #0x2c6388
}

// DECOMP_FUNC(0x00100b44, 32)
extern "C" s32 crt_func_00100b44(s32 c) {
    const u8* const* tbl = reinterpret_cast<const u8* const* (*)()>(0x002c6c40u)(); // ARM blx #0x2c6c40
    if (((*tbl)[c] & 0x08u) != 0u && c != 0xdf) {
        return c - 0x20;
    }
    return c;
}

// DECOMP_FUNC(0x00106d58, 32)
extern "C" u32 func_00106d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0010f83c(a0, a1, a2, a3);
    u32 t1 = func_0010fa60(t0, 0u, 0u, 0u);
    u32 t2 = func_0010fa10(t1, 0u, 0u, 0u);
    u32 t3 = func_0010f9fc(t2, 0u, 0u, 0u);
    return func_00138274(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010decc, 32)
extern "C" u32 __h18_lift_0010decc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010decc");
extern "C" u32 __h18_lift_0010decc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00126754, 32)
extern "C" u32 __h18_lift_00126754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126754");
extern "C" u32 __h18_lift_00126754(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    r2 = r1;
    r1 = 0x12u;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[0];
    return __h18_call_002b09c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0014dbd0, 32)
extern "C" u32 __h18_lift_0014dbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dbd0");
extern "C" u32 __h18_lift_0014dbd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420b00u;
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr32((r0 + 0x24u), r1); }
    return __h18_call_002a4528(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0015630c, 32)
extern "C" u32 __h18_lift_0015630c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015630c");
extern "C" u32 __h18_lift_0015630c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r0 + 0x7u));
    if (!Z) { r1 = (r1) | (0x2u); }
    if (Z) { r1 = (r1) & ~(0x2u); }
    _cfg_wr8((r0 + 0x7u), r1);
    r0 = _cfg_rd32((r0 + 0x68u));
    r1 = (r1) & (0xffu);
    return __h18_call_0015a30c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0017fac4, 32)
extern "C" u32 camp_func_0017fac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x4u);
    u32 t1 = (t0 + 0x3cu);
    return camp_func_002bf030(t1, 0x1u, a2, a3);
}

// DECOMP_FUNC(0x0019fe8c, 32)
extern "C" u32 __h18_lift_0019fe8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019fe8c");
extern "C" u32 __h18_lift_0019fe8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    s[0] = _cfg_rd32(r1);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { return r0; }
    return __h18_call_0019feac(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00215938, 32)
extern "C" u32 battle_func_00215938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (0x478000u + (t1 << 0x3u));
    u32 t3 = (t2 + 0x2cu);
    return ui_func_002bcf58(t3, a1, 0x90u, a3);
}

// DECOMP_FUNC(0x0021e8b0, 32)
extern "C" u32 __h18_lift_0021e8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e8b0");
extern "C" u32 __h18_lift_0021e8b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cdf0u;
    r1 = 0x0u;
    r2 = _cfg_rd32(r2);
    { u32 _a = (r2 + 0x28u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r0;
    r0 = (r2) + (0x40u);
    return __h18_call_0023167c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0021e8d0, 32)
extern "C" u32 __h18_lift_0021e8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e8d0");
extern "C" u32 __h18_lift_0021e8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e8e8; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039983c(r0, r1, r2, r3);
L_0021e8e8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00220f00, 32)
extern "C" u32 __h18_lift_00220f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220f00");
extern "C" u32 __h18_lift_00220f00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220f18; }
    r0 = _cfg_rd32((r0 + 0x4u));
    return __h18_call_002e0d38(r0, r1, r2, r3);
L_00220f18:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024c564, 32)
extern "C" u32 __h18_lift_0024c564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c564");
extern "C" u32 __h18_lift_0024c564(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = 0x464110u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0xcu));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00250420, 32)
extern "C" u32 __h18_lift_00250420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00250420");
extern "C" u32 __h18_lift_00250420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = 0x464110u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0025485c, 32)
extern "C" u32 __h18_lift_0025485c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025485c");
extern "C" u32 __h18_lift_0025485c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254874; }
    r0 = _cfg_rd32((r0 + 0x4u));
    return __h18_call_003bbed4(r0, r1, r2, r3);
L_00254874:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002594f0, 32)
extern "C" u32 __h18_lift_002594f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002594f0");
extern "C" u32 __h18_lift_002594f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x10u;
    s[3] = s[0];
    s[2] = s[0];
    s[1] = s[0];
    return __h18_call_002b09c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002599f8, 32)
extern "C" u32 __h18_lift_002599f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002599f8");
extern "C" u32 __h18_lift_002599f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259a10; }
    r0 = _cfg_rd32((r0 + 0x4u));
    return __h18_call_002e0d84(r0, r1, r2, r3);
L_00259a10:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025ce6c, 32)
extern "C" u32 script_vm_func_0025ce6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x4u)));
    u32 t2 = engine_func_002b47cc(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x54u)));
    u32 t4 = (t3 >> 0x14u);
    return func_00245060(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0025cec4, 32)
extern "C" u32 script_vm_func_0025cec4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>(t0));
    u32 t2 = engine_func_002b47cc(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x54u)));
    u32 t4 = (t3 >> 0x14u);
    return func_00245060(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00262b40, 32)
extern "C" u32 __h18_lift_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40");
extern "C" u32 __h18_lift_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x100u;
    r0 = (r0) + (0x8cu);
    r0 = r0;
    return __h18_call_00262b60(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00275a18, 32)
extern "C" u32 __h18_lift_00275a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a18");
extern "C" u32 __h18_lift_00275a18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275a30; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039c26c(r0, r1, r2, r3);
L_00275a30:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00275e38, 32)
extern "C" u32 __h18_lift_00275e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e38");
extern "C" u32 __h18_lift_00275e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275e50; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039c4dc(r0, r1, r2, r3);
L_00275e50:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276488, 32)
extern "C" u32 script_vm_func_00276488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x8u)));
    u32 t2 = (t0 + 0x88u);
    return ui_func_002bcf58(t1, t2, 0x24d28u, a3);
}

// DECOMP_FUNC(0x0027dbb8, 32)
extern "C" u32 __h18_lift_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbb8");
extern "C" u32 __h18_lift_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027dbd0; }
    r0 = (r0) + (0x40u);
    return __h18_call_0039bf14(r0, r1, r2, r3);
L_0027dbd0:;
    return r0;
    return r0;
}

// End of Batch 39 A.
