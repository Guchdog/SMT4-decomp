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
    
#if defined(__arm__)
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
#else
    r = _cfg_sqrtf(x);
#endif

    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    
#if defined(__arm__)
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
#else
    r = reinterpret_cast<decltype(r)>(_cfg_get_tls());
#endif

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

extern "C" u32 __h18_call_003e88e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e88e0"); // 0x003e88e0


extern "C" u32 __h18_call_0023d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d448"); // 0x0023d448
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002bb774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb774"); // 0x002bb774
extern "C" u32 __h18_call_002bb7a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb7a0"); // 0x002bb7a0
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0efc"); // 0x002c0efc
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002c7a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonRing_func_002c7a54"); // 0x002c7a54
extern "C" u32 __h18_call_002c9c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9c2c"); // 0x002c9c2c
extern "C" u32 __h18_call_002e3830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002e3830"); // 0x002e3830
extern "C" u32 __h18_call_002eb174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eb174"); // 0x002eb174
extern "C" u32 __h18_call_003422c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003422c0"); // 0x003422c0
extern "C" u32 __h18_call_00351e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00351e24"); // 0x00351e24
extern "C" u32 __h18_call_0035607c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035607c"); // 0x0035607c
extern "C" u32 __h18_call_00359f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00359f04"); // 0x00359f04
extern "C" u32 __h18_call_00368820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368820"); // 0x00368820
extern "C" u32 __h18_call_0036ed00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ed00"); // 0x0036ed00
extern "C" u32 __h18_call_00370454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370454"); // 0x00370454
extern "C" u32 __h18_call_00394638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394638"); // 0x00394638
extern "C" u32 __h18_call_003dc110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc110"); // 0x003dc110
extern "C" u32 __h18_call_003e0a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0a18"); // 0x003e0a18
extern "C" u32 __h18_call_003e7024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7024"); // 0x003e7024
extern "C" u32 __h18_call_003e706c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e706c"); // 0x003e706c
extern "C" u32 __h18_call_003f5ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f5ad4"); // 0x003f5ad4
extern "C" u32 __h18_call_003f5e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5e9c"); // 0x003f5e9c
extern "C" u32 __h18_call_003f63b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f63b8"); // 0x003f63b8
extern "C" u32 __h18_call_003f6620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f6620"); // 0x003f6620
extern "C" u32 __h18_call_003f6708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f6708"); // 0x003f6708
extern "C" u32 __h18_call_003f6794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f6794"); // 0x003f6794
extern "C" u32 __h18_call_003f686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f686c"); // 0x003f686c



extern "C" u32 __h18_call_00266c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266c58"); // 0x00266c58
extern "C" u32 __h18_call_002a80e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a80e0"); // 0x002a80e0
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002e198c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecProcess_func_002e198c"); // 0x002e198c
extern "C" u32 __h18_call_00360128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360128"); // 0x00360128
extern "C" u32 __h18_call_00361b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361b14"); // 0x00361b14


extern "C" u32 func_00242aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00242aa8
extern "C" u32 func_00395d60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00395d60
extern "C" u32 script_vm_func_00227220(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00227220
extern "C" u32 ui_func_00243e8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243e8c


extern "C" u32 InfoWin_SetState(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010af48
extern "C" u32 PlaceWin_IsActive(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026394c
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0010a6a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010a6a0
extern "C" u32 bibleMain_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269cc8
extern "C" u32 camp_func_001f4d6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f4d6c
extern "C" u32 camp_func_002347f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002347f4
extern "C" u32 camp_func_002bb490(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb490
extern "C" u32 camp_func_002e42f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e42f8
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bb360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb360
extern "C" u32 engine_func_002bb7c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb7c4
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 engine_func_0037a4b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037a4b8
extern "C" u32 func_0010fa74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fa74
extern "C" u32 func_00191fbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00191fbc
extern "C" u32 func_001e0cb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e0cb4
extern "C" u32 func_002061e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002061e0
extern "C" u32 func_002061f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002061f8
extern "C" u32 func_00211840(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00211840
extern "C" u32 func_00217858(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00217858
extern "C" u32 func_00218364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00218364
extern "C" u32 func_0022514c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022514c
extern "C" u32 func_0024bb18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb18
extern "C" u32 func_002be7f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7f4
extern "C" u32 func_002c3b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b4c
extern "C" u32 func_002c5fe4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5fe4
extern "C" u32 func_002d01d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d01d4
extern "C" u32 func_003008c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003008c8
extern "C" u32 func_003009c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003009c0
extern "C" u32 func_00300b0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00300b0c
extern "C" u32 func_0030bc38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0030bc38
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_001e0cdc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e0cdc
extern "C" u32 script_vm_func_003356d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003356d4
extern "C" u32 ui_func_0024bb80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb80
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002adb40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adb40


// Batch 37 A: exact raw byte encodings in ARM mode; semantics are not reconstructed.

// DECOMP_FUNC(0x00351e18, 12)
extern "C" u32 __h18_lift_00351e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351e18");
extern "C" u32 __h18_lift_00351e18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0409fffu; }
    if (Z) { return r0; }
    return __h18_call_00351e24(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00359ef8, 12)
extern "C" u32 __h18_lift_00359ef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359ef8");
extern "C" u32 __h18_lift_00359ef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0e10bfdu; }
    if (Z) { return r0; }
    return __h18_call_00359f04(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00360314, 12)
extern "C" u32 __h18_lift_00360314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360314");
extern "C" u32 __h18_lift_00360314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6f14u;
    return __h18_call_00360128(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003613c8, 12)
extern "C" u32 __h18_lift_003613c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003613c8");
extern "C" u32 __h18_lift_003613c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0xb2c8u;
    return __h18_call_002c4b30(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003619fc, 12)
extern "C" u32 __h18_lift_003619fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003619fc");
extern "C" u32 __h18_lift_003619fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x401u;
    return __h18_call_002a80e0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00361b70, 12)
extern "C" u32 __h18_lift_00361b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00361b70");
extern "C" u32 __h18_lift_00361b70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x406u;
    return __h18_call_00361b14(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003dc104, 12)
extern "C" u32 __h18_lift_003dc104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc104");
extern "C" u32 __h18_lift_003dc104(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x16u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_003dc110(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003e0a0c, 12)
extern "C" u32 __h18_lift_003e0a0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e0a0c");
extern "C" u32 __h18_lift_003e0a0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0e10bfdu; }
    if (Z) { return r0; }
    return __h18_call_003e0a18(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c0a6c, 16)
extern "C" u32 __h18_lift_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c");
extern "C" u32 __h18_lift_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x002c4450, 16)
extern "C" u32 camp_func_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a2 & 0xffu);
    u32 t1 = (t0 | (t0 << 0x8u));
    u32 t2 = (t1 | (t1 << 0x10u));
    return func_002c3b4c(a0, a1, t2, t0);
}

// DECOMP_FUNC(0x002c5810, 16)
extern "C" u32 script_vm_func_002c5810(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0xcu)));
    return func_0010fa74(t0, a1, a2, a3);
}

// DECOMP_FUNC(0x002c59a8, 16)
extern "C" u32 __h18_lift_002c59a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c59a8");
extern "C" u32 __h18_lift_002c59a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x1u;
    r0 = r0;
    return __h18_call_002c59b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5e2c, 16)
extern "C" u32 __h18_lift_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c");
extern "C" u32 __h18_lift_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r3 = 0x4u;
    r1 = r2;
    r0 = r0;
    return __h18_call_002c5e3c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c7a44, 16)
extern "C" u32 __h18_lift_002c7a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7a44");
extern "C" u32 __h18_lift_002c7a44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x38u));
    r0 = (r0 + 0x38u);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = ((r2) & 0xFFFFu);
    r0 = r0;
    return __h18_call_002c7a54(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c9c1c, 16)
extern "C" u32 __h18_lift_002c9c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9c1c");
extern "C" u32 __h18_lift_002c9c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002c9c2c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002e3820, 16)
extern "C" u32 __h18_lift_002e3820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e3820");
extern "C" u32 __h18_lift_002e3820(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x435d90u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002e3830(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002eb164, 16)
extern "C" u32 __h18_lift_002eb164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eb164");
extern "C" u32 __h18_lift_002eb164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cdf0u;
    r12 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002eb174(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00324b58, 16)
extern "C" u32 func_00324b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x24u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    return ui_func_00243e8c(t0, t1, t2, a3);
}

// DECOMP_FUNC(0x0032714c, 16)
extern "C" u32 func_0032714c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x24u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    return ui_func_00243e8c(t0, t1, t2, a3);
}

// DECOMP_FUNC(0x0032715c, 16)
extern "C" u32 func_0032715c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x24u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    return ui_func_00243e8c(t0, t1, t2, a3);
}

// DECOMP_FUNC(0x003286c4, 16)
extern "C" u32 func_003286c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x24u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    return ui_func_00243e8c(t0, t1, t2, a3);
}

// DECOMP_FUNC(0x003422b0, 16)
extern "C" u32 __h18_lift_003422b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003422b0");
extern "C" u32 __h18_lift_003422b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x6eu, N, Z, C, V);
    if (C) { return r0; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { return r0; }
    return __h18_call_003422c0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00344084, 16)
extern "C" u32 func_00344084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_003356d4(a0, a1, a2, a3);
    return engine_func_002b2520(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00351698, 16)
extern "C" u32 nn_sdk_func_00351698(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002bb490(0x7a120u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x0035606c, 16)
extern "C" u32 __h18_lift_0035606c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035606c");
extern "C" u32 __h18_lift_0035606c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xe0e046bcu; }
    if (Z) { return r0; }
    return __h18_call_0035607c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00370444, 16)
extern "C" u32 __h18_lift_00370444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370444");
extern "C" u32 __h18_lift_00370444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32(r0);
    r0 = r2;
    r1 = _cfg_rd32((r2 + 0x4u));
    r0 = r0;
    return __h18_call_00370454(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00385488, 16)
extern "C" u32 __h18_lift_00385488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00385488");
extern "C" u32 __h18_lift_00385488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20000u), N, Z);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0038b030, 16)
extern "C" u32 func_0038b030(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002347f4(a0, a1, a2, a3);
    return engine_func_002b2520(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00394628, 16)
extern "C" u32 __h18_lift_00394628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394628");
extern "C" u32 __h18_lift_00394628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x1au));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_00394638(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0039fd44, 16)
extern "C" u32 func_0039fd44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002347f4(a0, a1, a2, a3);
    return engine_func_002b2520(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003aad50, 16)
extern "C" u32 func_003aad50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002347f4(a0, a1, a2, a3);
    return engine_func_002b2520(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003e0de8, 16)
extern "C" u32 func_003e0de8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_002adb40(a1, a0, a1, a3);
}

// DECOMP_FUNC(0x003e7014, 16)
extern "C" u32 __h18_lift_003e7014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7014");
extern "C" u32 __h18_lift_003e7014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_003e7024(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003e705c, 16)
extern "C" u32 __h18_lift_003e705c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e705c");
extern "C" u32 __h18_lift_003e705c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_003e706c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f5ac4, 16)
extern "C" u32 __h18_lift_003f5ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5ac4");
extern "C" u32 __h18_lift_003f5ac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f5ad4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f5e8c, 16)
extern "C" u32 __h18_lift_003f5e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5e8c");
extern "C" u32 __h18_lift_003f5e8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f5e9c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f63a8, 16)
extern "C" u32 __h18_lift_003f63a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f63a8");
extern "C" u32 __h18_lift_003f63a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f63b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f6610, 16)
extern "C" u32 __h18_lift_003f6610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6610");
extern "C" u32 __h18_lift_003f6610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f6620(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f66f8, 16)
extern "C" u32 __h18_lift_003f66f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f66f8");
extern "C" u32 __h18_lift_003f66f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f6708(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f6784, 16)
extern "C" u32 __h18_lift_003f6784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6784");
extern "C" u32 __h18_lift_003f6784(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f6794(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x003f685c, 16)
extern "C" u32 __h18_lift_003f685c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f685c");
extern "C" u32 __h18_lift_003f685c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_003f686c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c00d4, 20)
extern "C" u32 __h18_lift_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4");
extern "C" u32 __h18_lift_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    if (C) { { u32 _b = r0; _cfg_wr32(_b - 16u, r0); _cfg_wr32(_b - 12u, r11); _cfg_wr32(_b - 8u, sp); _cfg_wr32(_b - 4u, lr); } }
    if (C) { sp = (r0) & (r1); }
    return r0;
}

// DECOMP_FUNC(0x002c4b1c, 20)
extern "C" u32 __h18_lift_002c4b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c4b1c");
extern "C" u32 __h18_lift_002c4b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x2380u;
    r0 = r0;
    return __h18_call_002c4b30(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c57fc, 20)
extern "C" u32 func_002c57fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44d0c8u + (a0 << 0x2u))));
    u32 t1 = (t0 & 0xffu);
    return battle_func_0010a6a0(t1, 0x44d0c8u, a2, a3);
}

// DECOMP_FUNC(0x002c5820, 20)
extern "C" u32 func_002c5820(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44d0c8u + (a0 << 0x2u))));
    u32 t1 = (t0 & 0xffu);
    return InfoWin_SetState(t1, 0x44d0c8u, a2, a3);
}

// DECOMP_FUNC(0x002d5544, 20)
extern "C" u32 __h18_lift_002d5544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d5544");
extern "C" u32 __h18_lift_002d5544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x464fa8u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = _cfg_rd32((r1 + 0xcu));
    return __h18_call_002adb40(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00307964, 20)
extern "C" u32 func_00307964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4474f0u + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x2b4u)));
    return PlaceWin_IsActive(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x00327ae4, 20)
extern "C" u32 func_00327ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = (t0 + 0x60u);
    u32 t3 = (t1 + 0x1u);
    return func_00242aa8(t2, t3, a2, a3);
}

// DECOMP_FUNC(0x00328d3c, 20)
extern "C" u32 func_00328d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (t0 + 0x70u);
    u32 t3 = (t1 + 0x1u);
    return func_00242aa8(t2, t3, a2, a3);
}

// DECOMP_FUNC(0x00328eb0, 20)
extern "C" u32 func_00328eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x60u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x80u)));
    u32 t3 = (t0 + 0x3cu);
    return ui_func_00243e8c(t3, t1, t2, a3);
}

// DECOMP_FUNC(0x0034b3c0, 20)
extern "C" u32 __h18_lift_0034b3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034b3c0");
extern "C" u32 __h18_lift_0034b3c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r1;
    r1 = 0x44e990u;
    r1 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00354f50, 20)
extern "C" u32 func_00354f50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb7c4(a0, 0x0u, a2, a3);
    return engine_func_002b2520(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0036880c, 20)
extern "C" u32 __h18_lift_0036880c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036880c");
extern "C" u32 __h18_lift_0036880c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_rd32((r0 + 0x40u));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { return r0; }
    return __h18_call_00368820(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0037c490, 20)
extern "C" u32 func_0037c490(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002bf774((a0 + 0x1dcu), ((a0 + 0x1dcu) + 0x4u), (a1 + 0x4u), a3);
}

// DECOMP_FUNC(0x003ae340, 20)
extern "C" u32 func_003ae340(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    return script_vm_func_001e0cdc(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x003aecb0, 20)
extern "C" u32 func_003aecb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    return func_0022514c(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x003aed14, 20)
extern "C" u32 func_003aed14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    return func_002d01d4(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x003af2d0, 20)
extern "C" u32 func_003af2d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    return func_00300b0c(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbd00, 20)
extern "C" u32 engine_func_003bbd00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x33u, a1, a2, a3);
    return Tbb_GetPayloadData(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003dd14c, 20)
extern "C" u32 engine_func_003dd14c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x3048u + a0)) = static_cast<u32>(0x0u);
    return script_vm_func_00227220(a0, 0x0u, 0x3048u, a3);
}

// DECOMP_FUNC(0x003e0da8, 20)
extern "C" u32 func_003e0da8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c5ff4(a1, a0, 0x70u, a1);
}

// DECOMP_FUNC(0x003e8b30, 20)
extern "C" u32 __h18_lift_003e8b30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e8b30");
extern "C" u32 __h18_lift_003e8b30(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(sp);
    r2 = r3;
    r3 = 0x3u;
    s[0] = _cfg_rd32(r12);
    return __h18_call_003e88e0(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002c0e34, 24)
extern "C" u32 __h18_lift_002c0e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0e34");
extern "C" u32 __h18_lift_002c0e34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = 0x18u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002c0e4c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c45a0, 24)
extern "C" u32 __h18_lift_002c45a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c45a0");
extern "C" u32 __h18_lift_002c45a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_002c45b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002f2e3c, 24)
extern "C" u32 ui_func_002f2e3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x21u);
    return func_002be7f4(a1, 0x2f2e50u, t0, a1);
}

// DECOMP_FUNC(0x0030b828, 24)
extern "C" u32 func_0030b828(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0024bb80(a0, a1, a2, a3);
    return func_0024bb18(0x0u, t0, 0u, 0u);
}

// DECOMP_FUNC(0x0031d6a4, 24)
extern "C" u32 script_vm_func_0031d6a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x3u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d6bc, 24)
extern "C" u32 engine_func_0031d6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324154, 24)
extern "C" u32 camp_func_00324154(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x5u, 0x9u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324720, 24)
extern "C" u32 script_vm_func_00324720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00327074, 24)
extern "C" u32 script_vm_func_00327074(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x2u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0036ece8, 24)
extern "C" u32 __h18_lift_0036ece8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036ece8");
extern "C" u32 __h18_lift_0036ece8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r1;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    r0 = r3;
    r0 = r0;
    return __h18_call_0036ed00(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0037cbf8, 24)
extern "C" u32 func_0037cbf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb360(a0, a1, a2, a3);
    return engine_func_0037a4b8(t0, a0, 0u, 0u);
}

// DECOMP_FUNC(0x00385d14, 24)
extern "C" u32 camp_func_00385d14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x27u, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00396048, 24)
extern "C" u32 func_00396048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t1, 4);
    *reinterpret_cast<u32*>((t0 + 0x58u)) = static_cast<u32>(0x50u);
    return func_00395d60(a0, t0, 0x50u, a3);
}

// DECOMP_FUNC(0x0039fec4, 24)
extern "C" u32 camp_func_0039fec4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x3u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0039fedc, 24)
extern "C" u32 camp_func_0039fedc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x2u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003ad974, 24)
extern "C" u32 script_vm_func_003ad974(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_002061f8(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003ae328, 24)
extern "C" u32 func_003ae328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_001e0cb4(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003ae794, 24)
extern "C" u32 func_003ae794(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return camp_func_001f4d6c(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003ae828, 24)
extern "C" u32 func_003ae828(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_002061e0(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003ae840, 24)
extern "C" u32 func_003ae840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return camp_func_002e42f8(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003aea40, 24)
extern "C" u32 func_003aea40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00217858(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003aea58, 24)
extern "C" u32 func_003aea58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00218364(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003aea70, 24)
extern "C" u32 func_003aea70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_002c5fe4(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003af25c, 24)
extern "C" u32 engine_func_003af25c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_0030bc38(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003af274, 24)
extern "C" u32 func_003af274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_003008c8(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003af28c, 24)
extern "C" u32 func_003af28c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_003009c0(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003af3e4, 24)
extern "C" u32 engine_func_003af3e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00191fbc(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbcd0, 24)
extern "C" u32 camp_func_003bbcd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x33u, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bbce8, 24)
extern "C" u32 camp_func_003bbce8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + 0x1u);
    u32 t1 = Tbb_GetGlobalSubTable(0x33u, t0, a2, a3);
    return Tbb_GetRowCount(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bc164, 24)
extern "C" u32 battle_func_003bc164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2u, 0x2u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bc898, 24)
extern "C" u32 battle_func_003bc898(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x3u, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c0ee0, 28)
extern "C" u32 __h18_lift_002c0ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0ee0");
extern "C" u32 __h18_lift_002c0ee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002bb7a0(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002bb774(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002c0efc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5a9c, 28)
extern "C" u32 __h18_lift_002c5a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5a9c");
extern "C" u32 __h18_lift_002c5a9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x24u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = 0x24u;
    r0 = r0;
    return __h18_call_002c5ab8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c85d4, 28)
extern "C" u32 __h18_lift_002c85d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c85d4");
extern "C" u32 __h18_lift_002c85d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c85e8; }
    return __h18_call_00266c58(r0, r1, r2, r3);
L_002c85e8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cfb38, 28)
extern "C" u32 camp_func_002cfb38(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x3u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002dfe6c, 28)
extern "C" u32 engine_func_002dfe6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbf0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x002e1aac, 28)
extern "C" u32 __h18_lift_002e1aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1aac");
extern "C" u32 __h18_lift_002e1aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1ac0; }
    return __h18_call_002e198c(r0, r1, r2, r3);
L_002e1ac0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4250, 28)
extern "C" u32 ui_func_002e4250(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x234u)));
    return func_00211840(t2, 0x5u, 0u, 0u);
}
