#include <stdarg.h>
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

extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828

extern "C" u32 __h18_call_001558f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001558f8"); // 0x001558f8


extern "C" u32 __h18_call_00158c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00158c48"); // 0x00158c48


extern "C" u32 __h18_call_0013b26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b26c"); // 0x0013b26c
extern "C" u32 __h18_call_00148350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00148350"); // 0x00148350
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4


extern "C" u32 __h18_call_0014fc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fc4c"); // 0x0014fc4c
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d81c"); // 0x0027d81c
extern "C" u32 __h18_call_002854ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002854ec"); // 0x002854ec
extern "C" u32 __h18_call_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002857e4"); // 0x002857e4
extern "C" u32 __h18_call_0028ef28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028ef28"); // 0x0028ef28
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_00144200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144200"); // 0x00144200
extern "C" u32 __h18_call_0014bda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bda4"); // 0x0014bda4
extern "C" u32 __h18_call_0014ffb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ffb8"); // 0x0014ffb8
extern "C" u32 __h18_call_0015a320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015a320"); // 0x0015a320
extern "C" u32 __h18_call_0015a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a420"); // 0x0015a420
extern "C" u32 __h18_call_001921e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001921e4"); // 0x001921e4
extern "C" u32 __h18_call_001eb7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001eb7b0"); // 0x001eb7b0
extern "C" u32 __h18_call_00241dc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241dc8"); // 0x00241dc8
extern "C" u32 __h18_call_00259454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259454"); // 0x00259454
extern "C" u32 __h18_call_00259490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259490"); // 0x00259490
extern "C" u32 __h18_call_0025be50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025be50"); // 0x0025be50
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_002946f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946f4"); // 0x002946f4
extern "C" u32 __h18_call_002981b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002981b8"); // 0x002981b8
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002abde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abde8"); // 0x002abde8
extern "C" u32 __h18_call_002abdf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdf4"); // 0x002abdf4
extern "C" u32 __h18_call_002ac42c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac42c"); // 0x002ac42c
extern "C" u32 __h18_call_002ac4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac4b8"); // 0x002ac4b8
extern "C" u32 __h18_call_002ae2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae2b4"); // 0x002ae2b4
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_00353800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353800"); // 0x00353800
extern "C" u32 __h18_call_003a167c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a167c"); // 0x003a167c


extern "C" u32 __h18_call_001382bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001382bc"); // 0x001382bc
extern "C" u32 __h18_call_001382e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001382e4"); // 0x001382e4



extern "C" u32 __h18_call_001422f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001422f8"); // 0x001422f8
extern "C" u32 __h18_call_00147c48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147c48"); // 0x00147c48
extern "C" u32 __h18_call_00147c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147c70"); // 0x00147c70
extern "C" u32 __h18_call_00155ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00155ce4"); // 0x00155ce4
extern "C" u32 __h18_call_002020f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002020f0"); // 0x002020f0
extern "C" u32 __h18_call_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002572dc"); // 0x002572dc
extern "C" u32 __h18_call_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025733c"); // 0x0025733c
extern "C" u32 __h18_call_00257390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00257390"); // 0x00257390
extern "C" u32 __h18_call_0027154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_OpcodeEvaluator"); // 0x0027154c
extern "C" u32 __h18_call_0027f13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f13c"); // 0x0027f13c
extern "C" u32 __h18_call_0029705c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029705c"); // 0x0029705c
extern "C" u32 __h18_call_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976ac"); // 0x002976ac
extern "C" u32 __h18_call_002983dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002983dc"); // 0x002983dc
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002ad4e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4e0"); // 0x002ad4e0
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002ad784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad784"); // 0x002ad784
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b24fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b24fc"); // 0x002b24fc
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b90c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b90c0"); // 0x002b90c0
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002d52c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d52c8"); // 0x002d52c8
extern "C" u32 __h18_call_0030e458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030e458"); // 0x0030e458
extern "C" u32 __h18_call_003358f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003358f4"); // 0x003358f4
extern "C" u32 __h18_call_00359554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00359554"); // 0x00359554
extern "C" u32 __h18_call_003599cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003599cc"); // 0x003599cc
extern "C" u32 __h18_call_0039bee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039bee0"); // 0x0039bee0
extern "C" u32 __h18_call_0039c798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039c798"); // 0x0039c798
extern "C" u32 __h18_call_0039cd3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039cd3c"); // 0x0039cd3c
extern "C" u32 __h18_call_0039d730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039d730"); // 0x0039d730
extern "C" u32 __h18_call_003b8c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b8c74"); // 0x003b8c74
extern "C" u32 __h18_call_003bbe9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bbe9c"); // 0x003bbe9c
extern "C" u32 __h18_call_003c2c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c2c20"); // 0x003c2c20
extern "C" u32 __h18_call_003d9050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d9050"); // 0x003d9050


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad4f0
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f10c
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 engine_func_001e3408(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e3408
extern "C" u32 engine_func_00253538(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00253538
extern "C" u32 engine_func_002b777c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b777c
extern "C" u32 engine_func_002bac34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bac34
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c2cf0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2cf0
extern "C" u32 engine_func_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c31bc
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 func_0011ce24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011ce24
extern "C" u32 func_0012395c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012395c
extern "C" u32 func_00147c0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00147c0c
extern "C" u32 func_0020d4cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0020d4cc
extern "C" u32 func_00259454(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259454
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002c36fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c36fc
extern "C" u32 func_002c4320(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4320
extern "C" u32 script_vm_func_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e9e4
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e2c
extern "C" u32 ui_func_00294180(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00294180
extern "C" u32 ui_func_00297920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297920


// Batch 39 B: next 100 smallest disjoint TODO functions in the lower address band, encoded byte-for-byte.

// DECOMP_FUNC(0x0028ef08, 32)
extern "C" u32 __h18_lift_0028ef08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028ef08");
extern "C" u32 __h18_lift_0028ef08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_lift_0028ef08(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_0028ef28(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bd46c, 32)
extern "C" u32 __h18_lift_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd46c");
extern "C" u32 __h18_lift_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[1] = s[0]; }
    _cfg_wr32((r0 + 0x1cu), s[1]);
    r0 = _cfg_rd32((r0 + 0x68u));
    return __h18_call_0014fc4c(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0013b210, 36)
extern "C" u32 __h18_lift_0013b210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b210");
extern "C" u32 __h18_lift_0013b210(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r0 = __h18_call_00148350(r0, r1, r2, r3);
    r1 = 0x13b228u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bb648(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001441dc, 36)
extern "C" u32 __h18_lift_001441dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001441dc");
extern "C" u32 __h18_lift_001441dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x2cu);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r1 = (r4) + (0x6cu);
    r0 = (r4) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x20u;
    r0 = r0;
    return __h18_call_00144200(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002359e4, 36)
extern "C" u32 __h18_lift_002359e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002359e4");
extern "C" u32 __h18_lift_002359e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_001558f8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0024a9d4, 36)
extern "C" u32 __h18_lift_0024a9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024a9d4");
extern "C" u32 __h18_lift_0024a9d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r1;
    r1 = 0x4ea7d4u;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024a9f0; }
    r0 = 0x0u;
    return __h18_call_0030e458(r0, r1, r2, r3);
L_0024a9f0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002594cc, 36)
extern "C" u32 camp_func_002594cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x43e2a8u + 0x1u)) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x14u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x14u)) = static_cast<u32>(t1);
    return func_002c4320(0x0u, 0x43e2a8u, t0, a3);
}

// DECOMP_FUNC(0x002597f4, 36)
extern "C" u32 __h18_lift_002597f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002597f4");
extern "C" u32 __h18_lift_002597f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259810; }
    r0 = _cfg_rd32((r1 + 0x4u));
    return __h18_call_003bbe9c(r0, r1, r2, r3);
L_00259810:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026b7ec, 36)
extern "C" u32 ui_func_0026b7ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>(0x43e2a8u) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x10u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x10u)) = static_cast<u32>(t1);
    return func_002c36fc(0x0u, 0x43e2a8u, t0, a3);
}

// DECOMP_FUNC(0x0026c9e8, 36)
extern "C" u32 script_vm_func_0026c9e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u8*>((t0 + 0x12u)) = static_cast<u8>(a0);
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x1u);
    u32 t1 = (t0 + 0x3cu);
    return camp_func_002bf030(t1, 0x0u, t0, a3);
}

// DECOMP_FUNC(0x002766cc, 36)
extern "C" u32 __h18_lift_002766cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002766cc");
extern "C" u32 __h18_lift_002766cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44cdf0u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002766e8; }
    r1 = r0;
    r0 = (r2) + (0x40u);
    return __h18_call_0039bee0(r0, r1, r2, r3);
L_002766e8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac408, 36)
extern "C" u32 __h18_lift_002ac408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac408");
extern "C" u32 __h18_lift_002ac408(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ac4b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x3u;
    r0 = __h18_call_0014ffb8(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002ac42c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bb624, 36)
extern "C" u32 __h18_lift_002bb624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb624");
extern "C" u32 __h18_lift_002bb624(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r0 = __h18_call_0013b26c(r0, r1, r2, r3);
    r1 = 0x2bb63cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002bb648(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00105438, 40)
extern "C" u32 engine_func_00105438(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x464af0u + 0x7cu)) = static_cast<u32>(a0);
    u32 t0 = engine_func_002c31bc(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464af0u + 0x7cu)));
    u32 t2 = (0x464af0u + 0x7cu);
    return engine_func_002c2cf0(t2, t0, t1, 0u);
}

// DECOMP_FUNC(0x001058ec, 40)
extern "C" u32 engine_func_001058ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c4b30(0x4d92f0u, 0x200u, a2, a3);
    return engine_func_002c4b30(0x4d94f0u, 0x200u, 0u, 0u);
}

// DECOMP_FUNC(0x00129af4, 40)
extern "C" u32 __h18_lift_00129af4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129af4");
extern "C" u32 __h18_lift_00129af4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad4e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x202bf8u; }
    if (Z) { goto L_00129b14; }
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00147c48(r0, r1, r2, r3);
L_00129b14:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00136fa4, 40)
extern "C" u32 __h18_lift_00136fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00136fa4");
extern "C" u32 __h18_lift_00136fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4655c0u;
    r2 = 0x1c00u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r1 + 0x770u));
    r0 = (r0) & ~(0x2000u);
    r0 = (r0) | (0x11000u);
    _cfg_wr32((r1 + 0x770u), r0);
    return __h18_call_001422f8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013adac, 40)
extern "C" u32 __h18_lift_0013adac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013adac");
extern "C" u32 __h18_lift_0013adac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad4e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x202bf8u; }
    if (Z) { goto L_0013adcc; }
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00147c70(r0, r1, r2, r3);
L_0013adcc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014bd7c, 40)
extern "C" u32 __h18_lift_0014bd7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014bd7c");
extern "C" u32 __h18_lift_0014bd7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = (r0) + (0xcu);
    r1 = (r1) + (0xe4u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_0014bda4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001a9920, 40)
extern "C" u32 __h18_lift_001a9920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9920");
extern "C" u32 __h18_lift_001a9920(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x44db88u;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001d3c7c, 40)
extern "C" u32 engine_func_001d3c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c583c(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e050u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(t1));
    return battle_func_002c45b8(t2, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x001e0550, 40)
extern "C" u32 engine_func_001e0550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c583c(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da10u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(t1));
    return battle_func_002c45b8(t2, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x001eb788, 40)
extern "C" u32 __h18_lift_001eb788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001eb788");
extern "C" u32 __h18_lift_001eb788(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    s[0] = _cfg_rd32(r2);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { return r0; }
    return __h18_call_001eb7b0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001fb224, 40)
extern "C" u32 script_vm_func_001fb224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e88u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x194u)));
    u32 t2 = ui_func_00297920(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e88u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x194u)));
    return ui_func_00294180(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0020730c, 40)
extern "C" u32 __h18_lift_0020730c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020730c");
extern "C" u32 __h18_lift_0020730c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_002b24fc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0020e984, 40)
extern "C" u32 __h18_lift_0020e984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020e984");
extern "C" u32 __h18_lift_0020e984(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cfd0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0020e9a4; }
    return __h18_call_003b8c74(r0, r1, r2, r3);
L_0020e9a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020ec0c, 40)
extern "C" u32 __h18_lift_0020ec0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020ec0c");
extern "C" u32 __h18_lift_0020ec0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r0 = 0x434260u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ec2c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_003358f4(r0, r1, r2, r3);
L_0020ec2c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002197ac, 40)
extern "C" u32 __h18_lift_002197ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002197ac");
extern "C" u32 __h18_lift_002197ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r0 + 0x4cu));
    r0 = r0;
    r1 = _cfg_rd16(r0);
    r2 = 0x473590u;
    r1 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00239c50, 40)
extern "C" u32 __h18_lift_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50");
extern "C" u32 __h18_lift_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a046dau; }
    if (Z) { r1 = 0x239c6cu; }
    if (Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00239f84, 40)
extern "C" u32 __h18_lift_00239f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239f84");
extern "C" u32 __h18_lift_00239f84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a046dau; }
    if (Z) { r1 = 0x239fa0u; }
    if (Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002766f0, 40)
extern "C" u32 __h18_lift_002766f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002766f0");
extern "C" u32 __h18_lift_002766f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = r2;
    r2 = 0x44cdf0u;
    r3 = _cfg_rd32(r2);
    r2 = (r3) + (0xcu);
    _cfg_wr32((r3 + 0x14u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r3) + (0x40u);
    return __h18_call_0039c798(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0027d334, 40)
extern "C" u32 script_vm_func_0027d334(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(static_cast<s16>(a1));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e58u));
    u32 t3 = (t2 + 0xe00u);
    *reinterpret_cast<u16*>((t3 + 0x42u)) = static_cast<u16>(t0);
    *reinterpret_cast<u16*>((t3 + 0x44u)) = static_cast<u16>(t1);
    return engine_func_001e3408(t0, t1, 0x0u, a3);
}

// DECOMP_FUNC(0x002a06a0, 40)
extern "C" u32 __h18_lift_002a06a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06a0");
extern "C" u32 __h18_lift_002a06a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = r2;
    r2 = 0x7u;
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    r0 = r0;
    return __h18_call_002a06c8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0010ffac, 44)
extern "C" u32 func_0010ffac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0012395c(0x4d45ecu, a0, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4d45ecu + 0x8u)));
    return func_0011ce24(t1, a0, 0u, 0u);
}

// DECOMP_FUNC(0x001466bc, 44)
extern "C" u32 __h18_lift_001466bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001466bc");
extern "C" u32 __h18_lift_001466bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x465710u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r1) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x4u), r1); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { return r0; }
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0015a3f4, 44)
extern "C" u32 __h18_lift_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4");
extern "C" u32 __h18_lift_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x4u), r1);
    if (Z) { r0 = _cfg_rd32((r5 + 0x68u)); }
    r4 = r1;
    if (Z) { r0 = __h18_call_0015a320(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x68u));
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_0015a420(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015c6bc, 44)
extern "C" u32 func_0015c6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = (a1 + 0x58u);
    u32 t2 = engine_func_002b777c(t0, t1, a2, a3);
    u32 t3 = (a0 + 0x10u);
    u32 t4 = (a0 + 0x14u);
    u32 t5 = (a1 + 0x58u);
    return engine_func_002bf774(t3, t4, t5, 0u);
}

// DECOMP_FUNC(0x00207bd4, 44)
extern "C" u32 __h18_lift_00207bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207bd4");
extern "C" u32 __h18_lift_00207bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00207bf8; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r2 = 0x472718u;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x10u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00207bf8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207d58, 44)
extern "C" u32 __h18_lift_00207d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00207d58");
extern "C" u32 __h18_lift_00207d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00207d7c; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r2 = 0x472840u;
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x14u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00207d7c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219780, 44)
extern "C" u32 __h18_lift_00219780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00219780");
extern "C" u32 __h18_lift_00219780(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16(r0);
    r1 = 0x473590u;
    r2 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002197a4; }
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002197a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a3e0, 44)
extern "C" u32 __h18_lift_0021a3e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a3e0");
extern "C" u32 __h18_lift_0021a3e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = 0x464110u;
    r2 = (r2) + ((r2 << 4u));
    r2 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021a404; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0021a404:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a580, 44)
extern "C" u32 __h18_lift_0021a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021a580");
extern "C" u32 __h18_lift_0021a580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0021a5a4; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r2 = 0x472608u;
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x14u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0021a5a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002250e8, 44)
extern "C" u32 __h18_lift_002250e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002250e8");
extern "C" u32 __h18_lift_002250e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x304cu;
    r2 = 0x1u;
    r1 = _cfg_rd32((r0 + r4));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002983dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00239b84, 44)
extern "C" u32 __h18_lift_00239b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b84");
extern "C" u32 __h18_lift_00239b84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00239ba8; }
    r0 = 0x472a38u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239ba8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00239ba8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002473ac, 44)
extern "C" u32 __h18_lift_002473ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002473ac");
extern "C" u32 __h18_lift_002473ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c0a6c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00257390(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0024c584, 44)
extern "C" u32 __h18_lift_0024c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c584");
extern "C" u32 __h18_lift_0024c584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r0 + 0x4u));
    r3 = 0x464110u;
    r2 = (r2) + ((r2 << 4u));
    r2 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024c5a8; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0024c5a8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024c5b0, 44)
extern "C" u32 __h18_lift_0024c5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5b0");
extern "C" u32 __h18_lift_0024c5b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = 0x464110u;
    r1 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024c5d4; }
    r0 = _cfg_rd32((r0 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0024c5d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00270770, 44)
extern "C" u32 __h18_lift_00270770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270770");
extern "C" u32 __h18_lift_00270770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x44cdf0u;
    r3 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00270794; }
    r2 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = (r3) + (0x12000u);
    r0 = (r0) + (0x334u);
    return __h18_call_003c2c20(r0, r1, r2, r3);
L_00270794:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002764a8, 44)
extern "C" u32 script_vm_func_002764a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a98u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    if (t1 != 0x0u) {
        *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
        *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(0x0u);
    }
    return func_0020d4cc(t0, t1, a2, a3);
}

// DECOMP_FUNC(0x00295e48, 44)
extern "C" u32 script_vm_func_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e128u));
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x5u);
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(0x1eu);
    u32 t1 = (t0 + 0x44u);
    return camp_func_002bdac0(t1, 0x1u, 0x0u, a3);
}

// DECOMP_FUNC(0x002a7b50, 44)
extern "C" u32 __h18_lift_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50");
extern "C" u32 __h18_lift_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7b70; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_002a7b70:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002a80b4, 44)
extern "C" u32 __h18_lift_002a80b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a80b4");
extern "C" u32 __h18_lift_002a80b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x24u));
    r3 = r1;
    r1 = r2;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_002a80d8; }
    r0 = 0x4765e4u;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r3;
    return __h18_call_002c4450(r0, r1, r2, r3);
L_002a80d8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a88b0, 44)
extern "C" u32 __h18_lift_002a88b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a88b0");
extern "C" u32 __h18_lift_002a88b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0; _cfg_logic_f(r2, N, Z);
    r0 = r1;
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xe0e046bcu; }
    if (Z) { goto L_002a88d4; }
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r2;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_002a88d4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002be7fc, 44)
extern "C" s32 ui_func_002be7fc(char* dst, const char* fmt, ...) {
    struct OutCtx { char* ptr; };
    OutCtx ctx = { dst };
    va_list ap;
    va_start(ap, fmt);
    using Vfn = s32 (*)(const char*, OutCtx*, va_list, u32);
    using FlushFn = void (*)(u32, OutCtx*);
    // 0x002c6a2e & 0x002c6a1a are Thumb helpers; set bit 0.
    s32 n = reinterpret_cast<Vfn>(0x002c6a2fu)(fmt, &ctx, ap, 0x002c6a1bu);
    va_end(ap);
    reinterpret_cast<FlushFn>(0x002c6a1bu)(0u, &ctx);
    return n;
}

// DECOMP_FUNC(0x00158c18, 48)
extern "C" u32 __h18_lift_00158c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00158c18");
extern "C" u32 __h18_lift_00158c18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr8((r0 + 0x231u), r1);
    r2 = _cfg_rd32((r0 + 0x220u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r3 + 0x28u));
    if (!Z) { r2 = (r2) | (0x1u); }
    if (Z) { r2 = (r2) & ~(0x1u); }
    _cfg_wr32((r3 + 0x28u), r2);
    r3 = _cfg_rd32((r0 + 0x228u));
    r2 = r1;
    r1 = r3;
    r0 = r0;
    return __h18_call_00158c48(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0016e438, 48)
extern "C" u32 __h18_lift_0016e438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e438");
extern "C" u32 __h18_lift_0016e438(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    r6 = (r6) - (0x1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r10 = _cfg_rd16(_a); r1 = _wb; }
    r2 = (r2) + (0x10u);
    r9 = (0x10u) - (r2);
    r3 = (r3) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r10 << (r9 & 31u))));
    return lr;
    return r0;
}

// DECOMP_FUNC(0x00174a38, 48)
extern "C" u32 __h18_lift_00174a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a38");
extern "C" u32 __h18_lift_00174a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    r6 = (r6) - (0x1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r10 = _cfg_rd16(_a); r1 = _wb; }
    r2 = (r2) + (0x10u);
    r9 = (0x10u) - (r2);
    r3 = (r3) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r10 << (r9 & 31u))));
    return lr;
    return r0;
}

// DECOMP_FUNC(0x0017b038, 48)
extern "C" u32 __h18_lift_0017b038(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b038");
extern "C" u32 __h18_lift_0017b038(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r10 = _cfg_clz32(r3);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r3 = (r3) + (r3);
    r9 = (0x20u) - (r10);
    r6 = (((r9) & 0xFFu) >= 32u ? 0u : ((r3) >> ((r9) & 31u)));
    r9 = 0x1u;
    r6 = (r6) + ((((r10 & 0xFFu) >= 32u) ? 0u : (r9 << (r10 & 31u))));
    r6 = (r6) - (0x1u);
    r3 = (((r10) & 0xFFu) >= 32u ? 0u : ((r3) << ((r10) & 31u)));
    r2 = (r2) - ((r10 << 1u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N == V) { return lr; }
    { u32 _a = r1; u32 _wb = (r1 + 0x2u); r10 = _cfg_rd16(_a); r1 = _wb; }
    r2 = (r2) + (0x10u);
    r9 = (0x10u) - (r2);
    r3 = (r3) | ((((r9 & 0xFFu) >= 32u) ? 0u : (r10 << (r9 & 31u))));
    return lr;
    return r0;
}

// DECOMP_FUNC(0x0020d788, 48)
extern "C" u32 __h18_lift_0020d788(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020d788");
extern "C" u32 __h18_lift_0020d788(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a78u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020d7ac; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x5cu));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    return __h18_call_002c1d3c(r0, r1, r2, r3);
L_0020d7ac:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00239b54, 48)
extern "C" u32 __h18_lift_00239b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239b54");
extern "C" u32 __h18_lift_00239b54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    r0 = 0x472a38u;
    r2 = r1;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239b7c; }
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r1);
    r1 = r12;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00239b7c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024742c, 48)
extern "C" u32 __h18_lift_0024742c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024742c");
extern "C" u32 __h18_lift_0024742c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[6] = 0x41200000u;
    r3 = r0;
    s[11] = s[5];
    s[10] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[8] = s[2];
    r2 = r3;
    r1 = r2;
    return __h18_call_0029705c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00254810, 48)
extern "C" u32 __h18_lift_00254810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254810");
extern "C" u32 __h18_lift_00254810(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[6] = 0x41200000u;
    r3 = r0;
    s[11] = s[5];
    s[10] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[8] = s[2];
    r2 = r3;
    r1 = r2;
    return __h18_call_0029705c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00274200, 48)
extern "C" u32 __h18_lift_00274200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274200");
extern "C" u32 __h18_lift_00274200(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4bce8cu;
    r0 = _cfg_rd8((r0 + 0x250u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00274224; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00274224; }
    return __h18_call_002020f0(r0, r1, r2, r3);
L_00274224:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ec00, 48)
extern "C" u32 camp_func_0027ec00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433130u));
    u32 t1 = (t0 + 0x4400u);
    u32 t2 = (t1 + 0x10cu);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t4 = (t3 + 0x88u);
    return engine_func_002bac34(t4, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002bb490, 48)
extern "C" u32 __h18_lift_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490");
extern "C" u32 __h18_lift_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x3477u;
    r2 = _cfg_sub_f(r0, r2, N, Z, C, V);
    { u32 _sa = (r1), _sb = (0x0u), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r2 = static_cast<u32>(_sw); N = (r2 >> 31) != 0; Z = (r2 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r2)) >> 31) != 0); }
    if (N != V) { goto L_002bb4a4; }
    return __h18_call_001382e4(r0, r1, r2, r3);
L_002bb4a4:;
    r2 = 0x44a2fa85u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r2)); r3 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r2)); r1 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    return __h18_call_001382bc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002bbd10, 48)
extern "C" u32 __h18_lift_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10");
extern "C" u32 __h18_lift_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0x4d4200u;
    r12 = 0xbca3u;
    r3 = 0x0u;
    _cfg_wr8((r0 + 0x1u), r3);
    _cfg_wr16((r0 + 0x2u), r12);
    _cfg_wr8(r0, r3);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    return __h18_call_002ad784(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0014782c, 52)
extern "C" u32 func_0014782c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x40b5acu));
    u32 t1 = battle_func_002ad4f0(0x40b5acu, a1, a2, a3);
    return func_00147c0c(t1, t0, a0, a1);
}

// DECOMP_FUNC(0x00201964, 52)
extern "C" u32 __h18_lift_00201964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00201964");
extern "C" u32 __h18_lift_00201964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x19u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_00201974:;
    r1 = r4;
    r0 = 0x19u;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00201974; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x39u;
    return __h18_call_002976ac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0020d4fc, 52)
extern "C" u32 engine_func_0020d4fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u8*>((t0 + 0x18u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x1cu)) = static_cast<u32>(0x0u);
    u32 t1 = engine_func_00253538(a0, t0, 0x0u, 0x1u);
    return script_vm_func_0027e9e4(0x0u, 0x1u, 0u, 0u);
}

// DECOMP_FUNC(0x0020ec74, 52)
extern "C" u32 __h18_lift_0020ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020ec74");
extern "C" u32 __h18_lift_0020ec74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = 0x435ce8u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0020eca0; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return __h18_call_003d9050(r0, r1, r2, r3);
L_0020eca0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021a5dc, 52)
extern "C" u32 __h18_lift_0021a5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a5dc");
extern "C" u32 __h18_lift_0021a5dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xd0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xc8u));
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00222f18, 52)
extern "C" u32 camp_func_00222f18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002892a0(a0, a1, a2, a3);
    u32 t1 = (t0 + 0xc00u);
    u32 t2 = (t1 + 0x1acu);
    u32 t3 = camp_func_0029f10c(0x0u, 0x323232ffu, 0u, 0u);
    u32 t4 = func_002892a0(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0xfc0u)));
    return func_00259454(t2, t5, 0u, 0u);
}

// DECOMP_FUNC(0x00259420, 52)
extern "C" u32 __h18_lift_00259420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259420");
extern "C" u32 __h18_lift_00259420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_001921e4(r0, r1, r2, r3);
    r0 = (r0) + (0x170u);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00259490(r0, r1, r2, r3); }
    r0 = __h18_call_001921e4(r0, r1, r2, r3);
    r0 = __h18_call_003a167c(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_00259454(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002919d4, 52)
extern "C" u32 __h18_lift_002919d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002919d4");
extern "C" u32 __h18_lift_002919d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0xb7cu));
    r4 = (r0) + (0x800u);
    r4 = (r4) + (0x37cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002919fc; }
    r0 = 0x33u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_002919fc:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x33u;
    return __h18_call_002aea7c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00294a64, 52)
extern "C" u32 __h18_lift_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294a64");
extern "C" u32 __h18_lift_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (0x294a74u) + (0x10u);
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r1);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a22f8, 52)
extern "C" u32 __h18_lift_002a22f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a22f8");
extern "C" u32 __h18_lift_002a22f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r1 = 0x4734c8u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_002a231c; }
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_002a2324; }
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a231c:;
    r1 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a2324:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bbcdc, 52)
extern "C" u32 __h18_lift_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbcdc");
extern "C" u32 __h18_lift_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e644u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a046dbu; }
    if (Z) { r1 = 0x2bbcf8u; }
    if (Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = 0x44e640u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001284a8, 56)
extern "C" u32 __h18_lift_001284a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001284a8");
extern "C" u32 __h18_lift_001284a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = 0x4d4200u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = 0xbca3u;
    r4 = 0x0u;
    _cfg_wr8((r0 + 0x1u), r4);
    _cfg_wr8(r0, r1);
    _cfg_wr16((r0 + 0x2u), r12);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002ad784(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00229df0, 56)
extern "C" u32 __h18_lift_00229df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229df0");
extern "C" u32 __h18_lift_00229df0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = 0x7e38u;
    r4 = 0x7u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r3 = r2;
    r2 = (~(0x0u));
    _cfg_wr32((r12 + r0), r4);
    r0 = (r0) + (0x2000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) + (0x460u);
    return __h18_call_002981b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00241af0, 56)
extern "C" u32 __h18_lift_00241af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00241af0");
extern "C" u32 __h18_lift_00241af0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0027f13c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!Z) { goto L_00241b1c; }
    r0 = 0x447e88u;
    r1 = _cfg_rd32(r0);
    r0 = 0xau;
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = __h18_call_002d52c8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0027154c(r0, r1, r2, r3);
L_00241b1c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (Z) { r7 = (r4) - ((r8 >> 28u)); }
    return r0;
}

// DECOMP_FUNC(0x00276580, 56)
extern "C" u32 __h18_lift_00276580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276580");
extern "C" u32 __h18_lift_00276580(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44cdf0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002765b0; }
    r0 = (r4) + (0x40u);
    r0 = __h18_call_0039d730(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002765b0; }
    r0 = (r4) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0039cd3c(r0, r1, r2, r3);
L_002765b0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002abdb0, 56)
extern "C" u32 __h18_lift_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdb0");
extern "C" u32 __h18_lift_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002abdf4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002abde8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b2574, 56)
extern "C" s32 engine_func_002b2574(char* dst, u32 size, const char* fmt, va_list ap) {
    struct BoundedCtx { char* ptr; char* end; };
    BoundedCtx ctx = { dst, (size != 0u) ? (dst + size - 1u) : dst };
    using Vfn = s32 (*)(const char*, BoundedCtx*, va_list, u32);
    using FlushFn = void (*)(u32, BoundedCtx*);
    // 0x002c6a2e, 0x001008b8, 0x002c6a1a are Thumb helpers; set bit 0.
    s32 n = reinterpret_cast<Vfn>(0x002c6a2fu)(fmt, &ctx, ap, 0x001008b9u);
    if (size != 0u) {
        reinterpret_cast<FlushFn>(0x002c6a1bu)(0u, &ctx);
    }
    return n;
}

// DECOMP_FUNC(0x002b8584, 56)
extern "C" u32 __h18_lift_002b8584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b8584");
extern "C" u32 __h18_lift_002b8584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43da28u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = (r1) + (0x400u);
    _cfg_wr8((r1 + 0x4c7u), r0);
    if (Z) { goto L_002b85b4; }
    r3 = 0x0u;
    r0 = (r1) + (0x400u);
    _cfg_wr32((r1 + 0x4b8u), r3);
    r0 = (r0) + (0xbeu);
    _cfg_wr16((r2 + 0xbcu), r3);
    return __h18_call_002ae2b4(r0, r1, r2, r3);
L_002b85b4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002be744, 56)
extern "C" u32 __h18_lift_002be744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be744");
extern "C" u32 __h18_lift_002be744(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r0;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    s[8] = _cfg_rd32(_b + 12u);
    }
    r12 = r1;
    r1 = r2;
    r2 = r3;
    r0 = r12;
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = r0;
    return __h18_call_002be77c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002235ac, 60)
extern "C" u32 __h18_lift_002235ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002235ac");
extern "C" u32 __h18_lift_002235ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r1 = 0x447f40u;
    r0 = (r0) + ((r0 << 4u));
    r0 = (r1) + ((r0 << 2u));
    r2 = _cfg_rd8s((r0 + 0x17u));
    r1 = _cfg_rd8s((r0 + 0x16u));
    r0 = _cfg_rd8s((r0 + 0x15u));
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_002854ec(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00231664, 60)
extern "C" u32 camp_func_00231664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00239bb0, 60)
extern "C" u32 __h18_lift_00239bb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239bb0");
extern "C" u32 __h18_lift_00239bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x47384cu;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00239bc4; }
    return __h18_call_003599cc(r0, r1, r2, r3);
L_00239bc4:;
    r1 = 0x473848u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0810bf8u; }
    if (Z) { goto L_00239bdc; }
    return __h18_call_00359554(r0, r1, r2, r3);
L_00239bdc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00252538, 60)
extern "C" s32 engine_func_00252538(char* dst, u32 size, const char* fmt, ...) {
    struct BoundedCtx { char* ptr; char* end; };
    BoundedCtx ctx = { dst, (size != 0u) ? (dst + size - 1u) : dst };
    va_list ap;
    va_start(ap, fmt);
    using Vfn = s32 (*)(const char*, BoundedCtx*, va_list, u32);
    using FlushFn = void (*)(u32, BoundedCtx*);
    // 0x002c6a2e, 0x001008b8, 0x002c6a1a are Thumb helpers; set bit 0.
    s32 n = reinterpret_cast<Vfn>(0x002c6a2fu)(fmt, &ctx, ap, 0x001008b9u);
    va_end(ap);
    if (size != 0u) {
        reinterpret_cast<FlushFn>(0x002c6a1bu)(0u, &ctx);
    }
    return n;
}

// DECOMP_FUNC(0x0026a7c4, 60)
extern "C" u32 __h18_lift_0026a7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a7c4");
extern "C" u32 __h18_lift_0026a7c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026a7f8; }
    r0 = 0x43e110u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x1u;
    r0 = (r0) + (0x30u);
    return __h18_call_002bf030(r0, r1, r2, r3);
L_0026a7f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002946b8, 60)
extern "C" u32 __h18_lift_002946b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946b8");
extern "C" u32 __h18_lift_002946b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x4000u);
    r2 = 0x7u;
    r0 = _cfg_rd32((r4 + 0x394u));
    r1 = 0x0u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x394u));
    r2 = 0x7u;
    r1 = 0x1u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x394u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x7u;
    r1 = 0x2u;
    r0 = r0;
    return __h18_call_002946f4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002993d4, 60)
extern "C" u32 __h18_lift_002993d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002993d4");
extern "C" u32 __h18_lift_002993d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00299408; }
    r0 = 0x43e110u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = (r0) + (0x30u);
    return __h18_call_002bf030(r0, r1, r2, r3);
L_00299408:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4db4, 60)
extern "C" u32 __h18_lift_002a4db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4db4");
extern "C" u32 __h18_lift_002a4db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r1;
    r1 = 0x44e458u;
    r2 = r0;
    r0 = 0xc8a0a7f8u;
    r12 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a4de0; }
    r0 = 0x407f28u;
    r1 = _cfg_rd32(r0);
    r0 = r12;
    return __h18_call_00155ce4(r0, r1, r2, r3);
L_002a4de0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bad44, 60)
extern "C" u32 __h18_lift_002bad44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bad44");
extern "C" u32 __h18_lift_002bad44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = r2;
    r0 = __h18_call_00353800(r0, r1, r2, r3);
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002bad70; }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_002bad70:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_002bad80(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001d1b34, 64)
extern "C" u32 battle_func_001d1b34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002c5e2c(0x1d1b4cu, a1, a2, a3);
    *reinterpret_cast<u32*>(0x4398d0u) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x002122e0, 64)
extern "C" u32 __h18_lift_002122e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002122e0");
extern "C" u32 __h18_lift_002122e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00212318; }
    r1 = _cfg_rd8((r0 + 0x83u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00212318; }
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x83u), r1);
    _cfg_logic_f((r2) & (0x20u), N, Z);
    if (!Z) { goto L_00212318; }
    r0 = _cfg_rd32((r0 + 0x4u));
    return __h18_call_002b90c0(r0, r1, r2, r3);
L_00212318:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230e14, 64)
// DECOMP_FUNC(0x00230e14, 44)
extern "C" u32 __h18_lift_00230e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230e14");
extern "C" u32 __h18_lift_00230e14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00230e3c; }
    r0 = 0x4c5344u;
    r2 = r4;
    r1 = (0x230e38u) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = 0x4c5344u;
L_00230e3c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00241d88, 64)
extern "C" u32 __h18_lift_00241d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241d88");
extern "C" u32 __h18_lift_00241d88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r0 = 0x2u;
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r0 = 0x4u;
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_00241dc8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x4u;
    r0 = r0;
    return __h18_call_00241dc8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0024736c, 64)
extern "C" u32 __h18_lift_0024736c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024736c");
extern "C" u32 __h18_lift_0024736c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00247394; }
L_00247380:;
    r4 = _cfg_rd32((r0 + 0x40u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = r4; _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00247380; }
L_00247394:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002480f0, 64)
extern "C" u32 camp_func_002480f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e158u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    if (t1 == 0x2u) { *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x3u); }
    if (t1 != 0x2u) { *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(0x3u); }
    u32 t2 = (t0 + 0x38u);
    u32 t3 = camp_func_002bf030(t2, 0x1u, t1, a3);
    return script_vm_func_002bf9e8(0x10001feu, 0u, 0u, 0u);
}

// End of Batch 39 B.
