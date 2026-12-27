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

extern "C" u32 __h18_call_00126648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126648"); // 0x00126648
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_0023599c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023599c"); // 0x0023599c
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4


extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_00246a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246a98"); // 0x00246a98
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002be4dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be4dc"); // 0x002be4dc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a6a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6a24"); // 0x002a6a24
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0


extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_0037a55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0037a55c"); // 0x0037a55c
extern "C" u32 __h18_call_0037a750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a750"); // 0x0037a750


extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_002af8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002af8d0"); // 0x002af8d0
extern "C" u32 __h18_call_002b0188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b0188"); // 0x002b0188


extern "C" u32 __h18_call_00225704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225704"); // 0x00225704
extern "C" u32 __h18_call_0023a358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a358"); // 0x0023a358
extern "C" u32 __h18_call_0023a390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a390"); // 0x0023a390
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_00354a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354a44"); // 0x00354a44
extern "C" u32 __h18_call_0035f984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035f984"); // 0x0035f984
extern "C" u32 __h18_call_003f89f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f89f8"); // 0x003f89f8
extern "C" u32 __h18_call_003f8b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8b6c"); // 0x003f8b6c


extern "C" u32 __h18_call_00225704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225704"); // 0x00225704
extern "C" u32 __h18_call_0024f800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024f800"); // 0x0024f800
extern "C" u32 __h18_call_0024f9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024f9e8"); // 0x0024f9e8
extern "C" u32 __h18_call_0024fa94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024fa94"); // 0x0024fa94
extern "C" u32 __h18_call_0024faa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024faa4"); // 0x0024faa4
extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00267fb0"); // 0x00267fb0
extern "C" u32 __h18_call_0028549c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028549c"); // 0x0028549c
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_003f8c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8c24"); // 0x003f8c24


extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48


extern "C" u32 __h18_call_0028cbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028cbd0"); // 0x0028cbd0
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0



extern "C" u32 __h18_call_0011bac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bac0"); // 0x0011bac0
extern "C" u32 __h18_call_001316ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001316ec"); // 0x001316ec
extern "C" u32 __h18_call_001317bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001317bc"); // 0x001317bc
extern "C" u32 __h18_call_00140dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140dfc"); // 0x00140dfc
extern "C" u32 __h18_call_00140eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140eb8"); // 0x00140eb8
extern "C" u32 __h18_call_00140f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00140f9c"); // 0x00140f9c
extern "C" u32 __h18_call_00225704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225704"); // 0x00225704
extern "C" u32 __h18_call_0022abcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022abcc"); // 0x0022abcc
extern "C" u32 __h18_call_0022ac9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ac9c"); // 0x0022ac9c
extern "C" u32 __h18_call_0022ad74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ad74"); // 0x0022ad74
extern "C" u32 __h18_call_00235df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235df8"); // 0x00235df8
extern "C" u32 __h18_call_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eb7c"); // 0x0023eb7c
extern "C" u32 __h18_call_002462a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002462a0"); // 0x002462a0
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_0024a964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a964"); // 0x0024a964
extern "C" u32 __h18_call_0024d648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024d648"); // 0x0024d648
extern "C" u32 __h18_call_0024ff28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ff28"); // 0x0024ff28
extern "C" u32 __h18_call_0024ffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ffbc"); // 0x0024ffbc
extern "C" u32 __h18_call_00250108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250108"); // 0x00250108
extern "C" u32 __h18_call_002502e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002502e8"); // 0x002502e8
extern "C" u32 __h18_call_00252520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00252520"); // 0x00252520
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_00259510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00259510"); // 0x00259510
extern "C" u32 __h18_call_00259b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b28"); // 0x00259b28
extern "C" u32 __h18_call_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70"); // 0x00259b70
extern "C" u32 __h18_call_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259d6c"); // 0x00259d6c
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a13d0"); // 0x002a13d0
extern "C" u32 __h18_call_002a17c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a17c0"); // 0x002a17c0
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002aa224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa224"); // 0x002aa224
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b217c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b217c"); // 0x002b217c
extern "C" u32 __h18_call_002b46e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b46e8"); // 0x002b46e8
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0"); // 0x002b4fb0
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002c68bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c68bc"); // 0x002c68bc
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780
extern "C" u32 __h18_call_0037c9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c9e4"); // 0x0037c9e4
extern "C" u32 __h18_call_0038b8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b8f0"); // 0x0038b8f0
extern "C" u32 __h18_call_003bdc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bdc10"); // 0x003bdc10
extern "C" u32 __h18_call_003f89f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f89f8"); // 0x003f89f8
extern "C" u32 __h18_call_003f8aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8aa8"); // 0x003f8aa8
extern "C" u32 __h18_call_003f8b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8b6c"); // 0x003f8b6c
extern "C" u32 __h18_call_01c6b4f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_01c6b4f4"); // 0x01c6b4f4


extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40


// Batch 35 B: exact ARM/Thumb encodings; terminal unconditional returns with bounded literal tails.

// DECOMP_FUNC(0x00100bec, 8)
extern "C" u32 __h18_lift_00100bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100bec");
extern "C" u32 __h18_lift_00100bec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    if (N != V) { r11 = _cfg_rd32((r0 - 0xd70u)); }
    return r0;
}

// DECOMP_FUNC(0x00100bf4, 8)
extern "C" u32 __h18_lift_00100bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00100bf4");
extern "C" u32 __h18_lift_00100bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    if (N != V) { r11 = _cfg_rd32((r0 - 0xd10u)); }
    return r0;
}

// DECOMP_FUNC(0x00379dec, 28)
extern "C" u32 __h18_lift_00379dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379dec");
extern "C" u32 __h18_lift_00379dec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x41200000u;
    r1 = 0x0u;
    _cfg_wr8(r0, r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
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

// DECOMP_FUNC(0x00343c3c, 40)
extern "C" u32 func_00343c3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1au)));
    u32 t2 = (t1 + a0);
    u32 t3 = (static_cast<s32>(t2) >= static_cast<s32>(0x10000u)) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x343c60u))) : (t2);
    *reinterpret_cast<u16*>((t0 + 0x1au)) = static_cast<u16>(t3);
    return t0;
}

// DECOMP_FUNC(0x00343c64, 40)
extern "C" u32 func_00343c64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x16u)));
    u32 t2 = (t1 + a0);
    u32 t3 = (static_cast<s32>(t2) >= static_cast<s32>(0x10000u)) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x343c88u))) : (t2);
    *reinterpret_cast<u16*>((t0 + 0x16u)) = static_cast<u16>(t3);
    return t0;
}

// DECOMP_FUNC(0x00343cac, 40)
extern "C" u32 func_00343cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x14u)));
    u32 t2 = (t1 + a0);
    u32 t3 = (static_cast<s32>(t2) >= static_cast<s32>(0x10000u)) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x343cd0u))) : (t2);
    *reinterpret_cast<u16*>((t0 + 0x14u)) = static_cast<u16>(t3);
    return t0;
}

// DECOMP_FUNC(0x00343dd8, 40)
extern "C" u32 func_00343dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x18u)));
    u32 t2 = (t1 + a0);
    u32 t3 = (static_cast<s32>(t2) >= static_cast<s32>(0x10000u)) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x343dfcu))) : (t2);
    *reinterpret_cast<u16*>((t0 + 0x18u)) = static_cast<u16>(t3);
    return t0;
}

// DECOMP_FUNC(0x00396260, 56)
extern "C" u32 __h18_lift_00396260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00396260");
extern "C" u32 __h18_lift_00396260(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x8u));
    s[0] = 0x0u;
    s[1] = 0xc3fa0000u;
    r2 = (r2) | (0x4u);
    _cfg_wr8((r0 + 0x8u), r2);
    r1 = _cfg_rd32((r0 + 0x70u));
    r1 = (r1) | (0x4u);
    _cfg_wr32((r0 + 0x70u), r1);
    r1 = (r0) + (0x90u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x98u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f6f0, 60)
extern "C" u32 __h18_lift_0010f6f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f6f0");
extern "C" u32 __h18_lift_0010f6f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r1;
    r1 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(sp, r3);
    r3 = r2;
    _cfg_wr32((sp + 0x4u), r1);
    r1 = r0;
    r2 = r12;
    r0 = (0x10f71cu) + (0x8u);
    r0 = __h18_call_0011bac0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    if (!C) { return __h18_call_01c6b4f4(r0, r1, r2, r3); }
    if (Z) { r0 = (r0) & (r0); }
    return r0;
}

// DECOMP_FUNC(0x00288ad4, 60)
extern "C" u32 __h18_lift_00288ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288ad4");
extern "C" u32 __h18_lift_00288ad4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = (0x288ae0u) + (0x28u);
    sp = (sp) - (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r3 = _cfg_rd8s((sp + r3));
    r1 = _cfg_rd8s((sp + r1));
    sp = (sp) + (0x8u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (~(0x0u)); }
    if (N != V) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037d814, 68)
extern "C" u32 __h18_lift_0037d814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037d814");
extern "C" u32 __h18_lift_0037d814(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0037c9e4(r0, r1, r2, r3);
    r2 = 0xa00u;
    r0 = (r4) + (0x8cu);
    r1 = (r4) + (0x90u);
    r0 = __h18_call_002b4fb0(r0, r1, r2, r3);
    r1 = 0x235df4u;
    r3 = 0x20u;
    r2 = 0x50u;
    r0 = (r4) + (0x90u);
    r0 = __h18_call_002c68bc(r0, r1, r2, r3);
    r0 = (r4) + (0x60u);
    r0 = __h18_call_00235df8(r0, r1, r2, r3);
    r0 = (r0) - (0x60u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00221544, 92)
extern "C" u32 __h18_lift_00221544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00221544");
extern "C" u32 __h18_lift_00221544(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x68u);
    r1 = 0x1u;
    r0 = 0xcu;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x206bd8u;
    r2 = r0;
    r3 = 0x60u;
    _cfg_wr32(sp, r1);
    r1 = r6;
    r0 = (sp) + (0x8u);
    _cfg_wr16((sp + 0x8u), r4);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    sp = (sp) + (0x68u);
    r0 = (r0) + (0x2u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158a60, 96)
extern "C" u32 __h18_lift_00158a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158a60");
extern "C" u32 __h18_lift_00158a60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C) { goto L_00158a8c; }
    r12 = (r3) + (r1);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!C || Z) { _cfg_wr32((r0 + 0x10u), r12); }
    if (!C || Z) { goto L_00158ab8; }
    r3 = (r2) - (r3);
    r1 = (r1) - (r3);
    _cfg_wr32((r0 + 0x10u), r2);
L_00158a8c:;
    s[1] = r1;
    s[3] = 0x3a83126fu;
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x14u), s[0]);
L_00158ab8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00359c28, 116)
extern "C" u32 __h18_lift_00359c28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_00359c28");
extern "C" u32 __h18_lift_00359c28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    _cfg_wr32(sp + 12u, r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = _cfg_rd32((sp + 0x10u));
    r12 = 0xe0e10bfdu;
    { u32 _a = (sp + 0x14u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    if (!Z) { _cfg_wr32((r0 + 0x10u), r1); }
    if (Z) { r1 = r12; }
    if (!Z) { r1 = 0x0u; }
    r7 = (r1 >> 31u); _cfg_logic_f(r7, N, Z);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_00359c8c; }
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    _cfg_wr32((r0 + 0x18u), r2);
    if (!C) { r12 = 0x0u; }
    _cfg_wr8((r0 + 0x34u), r3);
    if (!C) { _cfg_wr8((r0 + 0x35u), r6); }
    r1 = (r12 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = r12; }
    if (!Z) { goto L_00359c8c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr8((r0 + 0x6cu), r4);
    if (C && !Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    _cfg_wr8((r0 + 0x6du), r5);
    if (C && !Z) { r0 = 0xe0e10beeu; }
    if (!C || Z) { r0 = 0x0u; }
L_00359c8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e384c, 128)
extern "C" u32 __h18_lift_002e384c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e384c");
extern "C" u32 __h18_lift_002e384c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_002e3874; }
    r1 = 0x0u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    goto L_002e3884;
L_002e3874:;
    r1 = 0x1u;
    r0 = 0x16u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
L_002e3884:;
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp = (sp) + (0x68u);
    if (!Z) { r0 = (r0) + (0x3u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022e58c, 136)
extern "C" u32 __h18_lift_0022e58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e58c");
extern "C" u32 __h18_lift_0022e58c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x3cu);
    _cfg_wr16((sp + 0x28u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3d0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022e5c0; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_001317bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022e604; }
L_0022e5c0:;
    r1 = 0x4u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_0022e604; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x126470u;
    r2 = r0;
    r3 = 0x30u;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_0022e604:;
    sp = (sp) + (0x3cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00249a44, 136)
extern "C" u32 __h18_lift_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44");
extern "C" u32 __h18_lift_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x34u);
    _cfg_wr16((sp + 0x24u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3dcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00249a78; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002b46e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00249abc; }
L_00249a78:;
    r1 = 0x5u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_00249abc; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1263d8u;
    r2 = r0;
    r3 = 0x2cu;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_00249abc:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256a50, 136)
extern "C" u32 __h18_lift_00256a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00256a50");
extern "C" u32 __h18_lift_00256a50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x44u);
    _cfg_wr16((sp + 0x24u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3c4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256a84; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_001316ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00256ac8; }
L_00256a84:;
    r1 = 0x3u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_00256ac8; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x125d78u;
    r2 = r0;
    r3 = 0x3cu;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_00256ac8:;
    sp = (sp) + (0x44u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002890d0, 136)
extern "C" u32 __h18_lift_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0");
extern "C" u32 __h18_lift_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x34u);
    _cfg_wr16((sp + 0x24u), r1);
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x3dcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289100; }
    r0 = __h18_call_002b46e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00289144; }
L_00289100:;
    r1 = 0x5u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_00289144; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1263d8u;
    r2 = r0;
    r3 = 0x2cu;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_00289144:;
    r0 = _cfg_rd16((r0 + 0x26u));
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ae4c4, 136)
extern "C" u32 __h18_lift_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae4c4");
extern "C" u32 __h18_lift_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x64u);
    _cfg_wr16((sp + 0x58u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3a0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ae4f8; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00140f9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ae53c; }
L_002ae4f8:;
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002ae53c; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x138868u;
    r2 = r0;
    r3 = 0x58u;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002ae53c:;
    sp = (sp) + (0x64u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b47cc, 136)
extern "C" u32 __h18_lift_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc");
extern "C" u32 __h18_lift_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xb4u);
    _cfg_wr16((sp + 0x58u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3b8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4800; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00140eb8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b4844; }
L_002b4800:;
    r1 = 0x2u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002b4844; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x138724u;
    r2 = r0;
    r3 = 0xa8u;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002b4844:;
    sp = (sp) + (0xb4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b4854, 136)
extern "C" u32 __h18_lift_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854");
extern "C" u32 __h18_lift_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433158u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x8cu);
    _cfg_wr16((sp + 0x68u), r0);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r2 + 0x3acu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4888; }
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00140dfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b48cc; }
L_002b4888:;
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002b48cc; }
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = 0x1384e0u;
    r2 = r0;
    r3 = 0x80u;
    _cfg_wr32(sp, r1);
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002b48cc:;
    sp = (sp) + (0x8cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8424, 136)
extern "C" u32 __h18_lift_002d8424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002d8424");
extern "C" u32 __h18_lift_002d8424(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r6 = (r0) + (0x1u);
    r0 = r6;
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    r5 = r0;
    if (!Z) { goto L_002d84a4; }
    r0 = r4;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002d847c; }
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (!Z) { goto L_002d847c; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (Z) { goto L_002d8484; }
L_002d847c:;
    r0 = 0xffu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002d8484:;
    r0 = r6;
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r4;
    /* nop */
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_002d84a4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eb1b0, 136)
extern "C" u32 __h18_lift_002eb1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002eb1b0");
extern "C" u32 __h18_lift_002eb1b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x4u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r2 = r4;
    r1 = (0x2eb1f0u) + (0x10u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (Z) { r6 = (r0) & ((r5 >> 8u)); }
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00259510(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x4u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b087c, 140)
extern "C" u32 __h18_lift_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c");
extern "C" u32 __h18_lift_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0xb0u);
    r6 = 0x144968u;
    _cfg_wr16((sp + 0x8u), r0);
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x368u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b08bc; }
    r2 = _cfg_rd32((r0 + 0x364u));
    r3 = 0xa8u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b08f8; }
L_002b08bc:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xa8u;
    r1 = r5;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002b08f8:;
    sp = (sp) + (0xb0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b9364, 140)
extern "C" u32 __h18_lift_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364");
extern "C" u32 __h18_lift_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x98u);
    r6 = 0x1387f0u;
    _cfg_wr16((sp + 0x4u), r0);
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x360u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b93a4; }
    r2 = _cfg_rd32((r0 + 0x35cu));
    r3 = 0x94u;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b93e0; }
L_002b93a4:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x94u;
    r1 = r5;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
L_002b93e0:;
    sp = (sp) + (0x98u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bd25c, 140)
extern "C" u32 __h18_lift_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c");
extern "C" u32 __h18_lift_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x433158u;
    sp = (sp) - (0x30u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x368u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bd2a8; }
    _cfg_wr16((sp + 0x8u), r4);
    r2 = _cfg_rd32((r0 + 0x374u));
    r0 = (r0 + 0x374u);
    r3 = 0x1250ecu;
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r3);
    r3 = 0x28u;
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x2u); }
    if (!Z) { goto L_002bd2d8; }
L_002bd2a8:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { r0 = (r5) + ((r4 << 5u)); }
    if (!C || Z) { r0 = r5; }
L_002bd2d8:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e21dc, 144)
extern "C" u32 __h18_lift_002e21dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e21dc");
extern "C" u32 __h18_lift_002e21dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002e220c; }
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = 0x3f800000u; }
    goto L_002e2258;
L_002e220c:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r4) + (0x8u);
    if (Z) { goto L_002e2248; }
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r1) - (r0);
    s[0] = r0;
    _cfg_wr32((r4 + 0x10u), r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x8u), s[1]);
    goto L_002e225c;
L_002e2248:;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_002e2258:;
    _cfg_wr32((r4 + 0x8u), s[0]);
L_002e225c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6bd0, 144)
extern "C" u32 __h18_lift_002a6bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6bd0");
extern "C" u32 __h18_lift_002a6bd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4655c0u;
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    r2 = _cfg_rd32(r1);
    r3 = (r2) + (0x400u);
    r1 = (r2) + (0x6a0u);
    r3 = (r3) + (0x58u);
    if (Z) { goto L_002a6c4c; }
    r12 = (r0) + ((r0 << 1u));
    r2 = (r1) + ((r0 << 2u));
    r1 = (r3) + ((r12 << 3u));
    r0 = _cfg_rd32(r1);
    _cfg_wr32((r2 + 0x4u), r0);
    _cfg_wr32((r2 + 0x4cu), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1400u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1400u); }
    if (!Z) { r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002a6c34; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_002a6c34; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x4u; }
L_002a6c34:;
    r3 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { r3 = (r1) * (r0); }
    _cfg_wr32((r2 + 0x8cu), r3);
    return r0;
L_002a6c4c:;
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
    _cfg_wr32((r1 + 0x48u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8778, 144)
extern "C" u32 __h18_lift_003f8778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8778");
extern "C" u32 __h18_lift_003f8778(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x4b7fffffu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r5 = r2;
    r0 = s[0];
    r0 = __h18_call_0023599c(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r1 = 0x0u;
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) & ~(0xff000000u);
    r2 = (r1 << 21u);
    r1 = (r0 >> 11u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    r0 = (r0 << 21u);
    r2 = (r2) | (r1);
    if (Z) { goto L_003f87fc; }
    r1 = _cfg_rd32((r3 + 0x1cu));
    r12 = _cfg_rd32((r12 + 0x164u));
    r12 = _cfg_rd32((r12 + (r1 << 2u)));
    r1 = _cfg_rd32((r12 + 0x8u));
    r12 = _cfg_rd32((r12 + 0x2cu));
    r1 = _cfg_rd32((r1 + 0x2d4u));
    r12 = _cfg_rd32((r12 + 0x20u));
    r1 = (r1 << 11u);
    r1 = (r1 >> 11u);
    r0 = (r0) | (r1);
    r1 = r2;
    r2 = (r12 << 30u);
    r1 = (r1) | ((r2 >> 8u));
    r2 = _cfg_rd8((r3 + 0x25u));
    r2 = (r1) | ((r2 << 13u));
L_003f87fc:;
    r1 = (r2) | ((r5 << 24u));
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

// DECOMP_FUNC(0x002b5d70, 160)
extern "C" u32 __h18_lift_002b5d70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_002b5d70");
extern "C" u32 __h18_lift_002b5d70(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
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
    r4 = (sp) + (0x40u);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x48u);
    r5 = _cfg_rd32((sp + 0x3cu));
    { u32 _b = r4;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x50u);
    r9 = _cfg_rd32((sp + 0x38u));
    { u32 _b = r4;
    r11 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_get_tls();
    r7 = 0x8030204u;
    r8 = 0x0u;
    _cfg_wr32((r4 + 0x80u), r7);
    r4 = (r4 + 0x80u);
    r7 = (r4) + (0x14u);
    _cfg_wr32((r4 + 0xcu), r9);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x1cu), r11);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = 0x800u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r10);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r2) | ((r1 << 14u));
    r7 = (r4) + (0x24u);
    r1 = (r1) | (0x2u);
    _cfg_wr32((r4 + 0x20u), lr);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r8) | ((r12 << 14u));
    r7 = (r4) + (0x2cu);
    r1 = (r1) | (0x2u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002b5e04; }
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r1, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_002b5e04:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x001d1fb0, 164)
extern "C" u32 __h18_lift_001d1fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effAsdLight_func_001d1fb0");
extern "C" u32 __h18_lift_001d1fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x40ffd8u;
    sp = (sp) - (0xcu);
    r1 = 0x22u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x110u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x110u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x4u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x20u), s[0]);
    r2 = 0xb4u;
    r1 = (r5) + (0x30u);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00225a74, 172)
extern "C" u32 __h18_lift_00225a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00225a74");
extern "C" u32 __h18_lift_00225a74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    sp = (sp) - (0x10u);
    r2 = r0;
    r0 = sp;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r2 = sp;
    r1 = (r4) + (0x148u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    s[4] = _cfg_rd32((r4 + 0x1ccu));
    s[5] = _cfg_rd32((r4 + 0x1dcu));
    s[2] = _cfg_rd32(sp);
    s[8] = _cfg_rd32((r4 + 0x1d0u));
    s[6] = _cfg_rd32((r4 + 0x1d4u));
    s[10] = _cfg_rd32((r4 + 0x1c8u));
    s[7] = _cfg_rd32((r4 + 0x1e0u));
    s[3] = _cfg_rd32((r4 + 0x1e4u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[9] = _cfg_rd32((r4 + 0x1d8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[9]) * _cfg_f32(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[8]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[3]));
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x3f800000u; }
    if (!Z && (N == V)) { goto L_00225b10; }
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
L_00225b10:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d12cc, 176)
extern "C" u32 __h18_lift_002d12cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effBlurFilter_func_002d12cc");
extern "C" u32 __h18_lift_002d12cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x34u;
    r5 = _cfg_rd32((r4 + 0xc0u));
    sp = (sp) - (0x8u);
    r1 = 0x530u;
    r6 = (r5) * (r0);
    r0 = 0x410044u;
    r0 = r0;
    r0 = 0x10u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r6;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!Z && (N == V)) { s[0] = 0x0u; }
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_002d1368; }
L_002d1324:;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r2) + ((r0 << 3u));
    s[1] = r0;
    r2 = (r1) + ((r2 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0x4u), s[0]);
    _cfg_wr32(r2, s[0]);
    r12 = _cfg_rd32((r4 + 0xd0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    _cfg_wr32((r2 + 0x10u), r12);
    r12 = _cfg_rd32((r4 + 0xd4u));
    _cfg_wr32((r2 + 0x14u), r12);
    s[2] = _cfg_rd32((r4 + 0xc8u));
    s[1] = _cfg_u32(-(_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32(r2, s[1]);
    if (!Z && (N == V)) { goto L_002d1324; }
L_002d1368:;
    sp = (sp) + (0x8u);
    r0 = r1;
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

// DECOMP_FUNC(0x003f8834, 176)
extern "C" u32 __h18_lift_003f8834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8834");
extern "C" u32 __h18_lift_003f8834(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x4b7fffffu;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r5 = r2;
    r0 = s[0];
    r0 = __h18_call_0023599c(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r0 = (r0) & ~(0xff000000u);
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f88d8; }
    r1 = _cfg_rd32((r3 + 0x1cu));
    r12 = _cfg_rd32((r12 + 0x164u));
    r6 = 0x0u;
    lr = r6;
    r12 = _cfg_rd32((r12 + (r1 << 2u)));
    r1 = _cfg_rd32((r12 + 0x8u));
    r4 = _cfg_rd32((r12 + 0x1cu));
    r7 = _cfg_rd32((r1 + 0x2d4u));
    r1 = _cfg_rd32((r12 + 0x2cu));
    r4 = (r4 >> 2u);
    r12 = (r7) & ~(0x3c00000u);
    r4 = (r4) | ((r6 << 30u));
    r1 = _cfg_rd32((r1 + 0x20u));
    r6 = (r12 << 3u);
    r4 = (r4) & (0x7u);
    r1 = (r1 << 30u);
    r12 = (r1 >> 8u);
    r1 = (r4) | (r6);
    r1 = (r1) & ~(0xe0000000u);
    r4 = (lr << 24u);
    lr = (r4) | ((r1 >> 8u));
    r0 = (r0) | ((r1 << 24u));
    r1 = (r2) | (lr);
    r2 = _cfg_rd8((r3 + 0x25u));
    r1 = (r1) | (r12);
    r2 = (r2 << 28u);
    r2 = (r1) | ((r2 >> 11u));
L_003f88d8:;
    r1 = (r2) | ((r5 << 24u));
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

// DECOMP_FUNC(0x0021e070, 184)
extern "C" u32 __h18_lift_0021e070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021e070");
extern "C" u32 __h18_lift_0021e070(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = r0;
    r0 = 0x447e40u;
    r1 = (r4) + ((r4 << 5u));
    r2 = _cfg_rd32(r0);
    r0 = (r1) + ((r4 << 7u));
    r1 = 0x0u;
    r3 = (r2) + ((r0 << 2u));
L_0021e090:;
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 4u));
    r0 = (r0) + (0x2800u);
    r0 = (r0) + (0x44u);
    r12 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021e0c4; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0021e090; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
L_0021e0c4:;
    r12 = 0x1u;
    r2 = 0x0u;
    _cfg_wr8(r0, r12);
    _cfg_wr8((r0 + 0x1u), r2);
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = (r3) + (0x4u);
    _cfg_wr32((r0 + 0x4u), r4);
    r12 = (r0) + (0xcu);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r2 = (r3) + (0x28u);
    s[4] = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r12 = (r3) + (0x2cu);
    r2 = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r12;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x20u), r2);
    r2 = (r0) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[4]);
    _cfg_wr32((r0 + 0x2cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f8910, 188)
extern "C" u32 __h18_lift_003f8910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8910");
extern "C" u32 __h18_lift_003f8910(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[1] = 0x3f800000u;
    s[2] = 0x4b7fffffu;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r4 = r1;
    r5 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = s[0];
    r0 = __h18_call_0023599c(r0, r1, r2, r3);
    r4 = (r4) + (0x8u);
    r0 = (r0) & ~(0xff000000u);
    { u32 _b = r4;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f89bc; }
    r1 = _cfg_rd32((r3 + 0x1cu));
    r12 = _cfg_rd32((r12 + 0x164u));
    r6 = 0x0u;
    lr = r6;
    r12 = _cfg_rd32((r12 + (r1 << 2u)));
    r1 = _cfg_rd32((r12 + 0x8u));
    r4 = _cfg_rd32((r12 + 0x1cu));
    r7 = _cfg_rd32((r1 + 0x2d4u));
    r1 = _cfg_rd32((r12 + 0x2cu));
    r4 = (r4 >> 2u);
    r12 = (r7) & ~(0x3c00000u);
    r4 = (r4) | ((r6 << 30u));
    r1 = _cfg_rd32((r1 + 0x20u));
    r6 = (r12 << 3u);
    r4 = (r4) & (0x7u);
    r1 = (r1 << 30u);
    r12 = (r1 >> 8u);
    r1 = (r4) | (r6);
    r1 = (r1) & ~(0xe0000000u);
    r4 = (lr << 24u);
    lr = (r4) | ((r1 >> 8u));
    r0 = (r0) | ((r1 << 24u));
    r1 = (r2) | (lr);
    r2 = _cfg_rd8((r3 + 0x25u));
    r1 = (r1) | (r12);
    r2 = (r2 << 28u);
    r2 = (r1) | ((r2 >> 11u));
L_003f89bc:;
    r1 = (r2) | ((r5 << 24u));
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

// DECOMP_FUNC(0x002aa7f4, 188)
extern "C" u32 __h18_lift_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4");
extern "C" u32 __h18_lift_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_logic_f((r0) & (0x3u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x3u), N, Z); }
    if (!Z) { goto L_002aa87c; }
    { u32 _b = sp;
    _cfg_wr32(_b - 4u, lr);
    sp = _b - 4u;
    }
    lr = 0x1010101u;
L_002aa808:;
    { u32 _a = r0; u32 _wb = (r0 + 0x4u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    r12 = (r2) - (lr);
    r12 = (r12) & ~(r2);
    r12 = (r12) & ((lr << 7u)); _cfg_logic_f(r12, N, Z);
    if (Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { goto L_002aa840; }
    { u32 _a = r0; u32 _wb = (r0 + 0x4u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r3 = _cfg_rd32(_a); r1 = _wb; }
    r12 = (r2) - (lr);
    r12 = (r12) & ~(r2);
    r12 = (r12) & ((lr << 7u)); _cfg_logic_f(r12, N, Z);
    if (Z) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (Z) { goto L_002aa808; }
L_002aa840:;
    { u32 _b = sp;
    lr = _cfg_rd32(_b + 0u);
    sp = _b + 4u;
    }
    r0 = (r3 << 24u);
    r0 = _cfg_sub_f(r0, (r2 << 24u), N, Z, C, V);
    if (Z) { _cfg_logic_f((r12) & (0xff0u), N, Z); }
    if (!Z) { goto L_002aa874; }
    r0 = (r3 << 16u);
    r0 = _cfg_sub_f(r0, (r2 << 16u), N, Z, C, V);
    if (Z) { _cfg_logic_f((r12) & (0xff00u), N, Z); }
    if (!Z) { goto L_002aa874; }
    r0 = (r3 << 8u);
    r0 = _cfg_sub_f(r0, (r2 << 8u), N, Z, C, V);
    if (Z) { _cfg_logic_f((r12) & (0xff0000u), N, Z); }
    if (Z) { r0 = _cfg_sub_f(r3, r2, N, Z, C, V); }
L_002aa874:;
    if (!Z) { r0 = (C ? 0x80000000u : 0u) | ((r0) >> 1u); }
    return r0;
L_002aa87c:;
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r2 = _cfg_rd8(_a); r0 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (C) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (!Z) { goto L_002aa8a4; }
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r2 = _cfg_rd8(_a); r0 = _wb; }
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r3 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (C) { (void)_cfg_sub_f(r2, r3, N, Z, C, V); }
    if (Z) { goto L_002aa87c; }
L_002aa8a4:;
    r0 = (r2) - (r3);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fee3c, 192)
extern "C" u32 __h18_lift_002fee3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fee3c");
extern "C" u32 __h18_lift_002fee3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { r5 = 0x7u; }
    if (Z) { goto L_002fee78; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0xau; }
    if (Z) { goto L_002fee78; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0xbu; }
L_002fee78:;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r4 = 0x0u;
L_002fee88:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x1u), N, Z); }
    if (Z) { goto L_002feee0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { r1 = _cfg_rd16((r0 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_002feee0; }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_002feee0; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002feee0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_002fee88; }
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00232b3c, 196)
extern "C" u32 __h18_lift_00232b3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00232b3c");
extern "C" u32 __h18_lift_00232b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = r1;
    sp = (sp) - (0x10u);
    r1 = 0x0u;
    r0 = __h18_call_0028549c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x6cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = 0x1u;
    s[16] = 0x0u;
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = sp;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    r1 = _cfg_rd8((r4 + 0x8u));
    r1 = (r1) | (0x2u);
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = 0x0u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x0026a9fc, 196)
extern "C" u32 __h18_lift_0026a9fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a9fc");
extern "C" u32 __h18_lift_0026a9fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x190u, N, Z, C, V);
    sp = (sp) - (0x40u);
    if (!C || Z) { goto L_0026aa84; }
    r4 = r0;
    r1 = r0;
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002aa224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026aa68; }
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
L_0026aa68:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026aaac; }
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x1u;
    sp = (sp) + (0x40u);
    r0 = (r1) & ~((r0 >> 30u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0026aa84:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026aaac; }
    r0 = _cfg_rd32((r0 + 0x38u));
    sp = (sp) + (0x40u);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r0 = (r0) + (0x1u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0026aaac:;
    sp = (sp) + (0x40u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
// DECOMP_FUNC(0x002fb2f4, 196)
extern "C" u32 __h18_lift_002fb2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb2f4");
extern "C" u32 __h18_lift_002fb2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x23u;
    r1 = 0x3u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = 0x433158u;
    r4 = 0x0u;
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x3fcu));
    r6 = (r1) + (r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_002fb3ac; }
L_002fb32c:;
    r1 = 0x3u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (!C) { r0 = (r7) + ((r0 << 2u)); }
    if (!C) { goto L_002fb384; }
    r1 = _cfg_rd32(r9);
    r2 = _cfg_rd32((r1 + 0x3fcu));
    r1 = _cfg_rd32((r1 + 0x400u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!C) { r0 = (r4) - (r0); }
    if (!C) { r0 = (r0) + ((r0 << 2u)); }
    if (!C) { r0 = (r1) + ((r0 << 2u)); }
    if (C) { r0 = r10; }
L_002fb384:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002fb3ac; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002fb3a0; }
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
L_002fb3a0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002fb32c; }
L_002fb3ac:;
    r0 = (~(0x0u));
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


// DECOMP_FUNC(0x002a6c60, 200)
extern "C" u32 __h18_lift_002a6c60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6c60");
extern "C" u32 __h18_lift_002a6c60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (((r1 >> 7u)) >= 32u ? 0u : ((r4) >> (((r1 >> 7u)) & 31u)));
    r12 = (r1) & ~(0x1u);
    r7 = 0x4652a0u;
    r4 = (r12) + ((r4 << 1u));
    { u32 _b = r7;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r3) + ((r4 << 2u));
    r4 = (r4) + (0x8u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!C || Z) { _cfg_wr32(r7, r12); }
    if (!C || Z) { goto L_002a6d1c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (C && !Z) { r8 = (r6) - (0x100000u); }
    if (!C || Z) { goto L_002a6d18; }
L_002a6c9c:;
    r4 = (r1) - (r6);
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (C && !Z) { r4 = 0x80u; }
    r5 = (r0) + (r6);
    r12 = (((r4 >> 1u)) >= 32u ? 0u : ((r12) >> (((r4 >> 1u)) & 31u)));
    r4 = (r8) + ((r4 << 20u));
    r4 = (r4) | (r5);
    r4 = (r4) | (0x80000000u);
    _cfg_wr32(r3, r2);
    r3 = (r3 + 0x4u);
    r4 = (r4) | (0xf0000u);
    (void)_cfg_add_f(r12, 0x80000001u, N, Z, C, V);
    _cfg_wr32(r3, r4);
    r3 = (r3 + 0x4u);
    if (!C || Z) { goto L_002a6ce4; }
L_002a6cd0:;
    _cfg_wr32(r3, r2);
    r3 = (r3 + 0x4u);
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    _cfg_wr32(r3, r2);
    r3 = (r3 + 0x4u);
    if (!Z) { goto L_002a6cd0; }
    goto L_002a6d0c;
L_002a6ce4:;
    r5 = (((r12 << 1u)) >= 32u ? 0u : ((r5) << (((r12 << 1u)) & 31u)));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = (r3) - (0x4u); }
    if (!Z && (N == V)) { r5 = _cfg_asr32(r5, (_cfg_asr32(r5, 1u)) >= 32u ? 31u : (_cfg_asr32(r5, 1u))); }
    if (Z || (N != V)) { goto L_002a6d0c; }
L_002a6cf8:;
    _cfg_wr32((r4 + 0x4u), r2);
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r2);
    r4 = (r4 + 0x8u);
    if (!Z) { goto L_002a6cf8; }
    r3 = (r3) + ((r12 << 3u));
L_002a6d0c:;
    r6 = (r6) + (0x80u);
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!C) { goto L_002a6c9c; }
L_002a6d18:;
    _cfg_wr32(r7, r3);
L_002a6d1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a71c0, 204)
extern "C" u32 __h18_lift_002a71c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a71c0");
extern "C" u32 __h18_lift_002a71c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r6 = r1;
    r7 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = r3;
    r8 = 0x0u;
    if (Z || (N != V)) { goto L_002a727c; }
L_002a71e4:;
    r0 = _cfg_rd32((r9 + 0x318u));
    r1 = (r8) + ((r8 << 2u));
    r10 = (r0) + ((r1 << 4u));
    r0 = r10;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002a726c; }
    r0 = r10;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_002a726c; }
L_002a7224:;
    r1 = (r5) + ((r4 << 6u));
    r2 = _cfg_rd8s(r1);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (!Z) { goto L_002a7260; }
    r0 = (r5) + ((r4 << 6u));
    r3 = (r0) + (0x1u);
    r2 = (r10) + (0x24u);
    r1 = (0x2a7250u) + (0x34u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x4cu));
    r0 = (r0) + ((r4 << 4u));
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
L_002a7260:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_002a7224; }
L_002a726c:;
    r0 = _cfg_rd32((r9 + 0x310u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a71e4; }
L_002a727c:;
    r0 = 0x0u;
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

// DECOMP_FUNC(0x002b5c40, 204)
extern "C" u32 __h18_lift_002b5c40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5c40");
extern "C" u32 __h18_lift_002b5c40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r2 = r1;
    r3 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
L_002b5c50:;
    r12 = (r0) + ((r3 << 1u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, 0x3au, N, Z, C, V);
    if (Z) { goto L_002b5c8c; }
    r4 = (((r2 << 8u)) >= 32u ? 0u : ((r4) << (((r2 << 8u)) & 31u)));
    r2 = (((r1 >> 24u)) >= 32u ? 0u : ((r2) >> (((r1 >> 24u)) & 31u)));
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r12)));
    r3 = (r3) + (0x1u);
    r2 = (r2) | (r4);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    r1 = (r12) | ((r1 << 8u));
    r2 = (r2) | (_cfg_asr32(r12, 31u));
    if (N != V) { goto L_002b5c50; }
    r1 = 0x0u;
    r2 = r1;
L_002b5c8c:;
    r0 = (r1) | (r2); _cfg_logic_f(r0, N, Z);
    if (!Z) { r3 = 0x4d43e0u; }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_002b5cfc; }
L_002b5c9c:;
    r5 = (r3) + ((r0 << 4u));
    r12 = _cfg_rd32(r5);
    r4 = _cfg_rd32((r5 + 0x4u));
    r12 = (r12) ^ (r1);
    r4 = (r4) ^ (r2);
    r12 = (r12) | (r4); _cfg_logic_f(r12, N, Z);
    if (!Z) { goto L_002b5cc0; }
    r0 = (r3) + ((r0 << 4u));
    goto L_002b5ce0;
L_002b5cc0:;
    r5 = (r5) + (0x10u);
    { u32 _b = r5;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) ^ (r1);
    r12 = (r12) ^ (r2);
    r12 = (r12) | (r4); _cfg_logic_f(r12, N, Z);
    if (!Z) { goto L_002b5cf0; }
    r0 = (r3) + ((r0 << 4u));
    r0 = (r0) + (0x10u);
L_002b5ce0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { goto L_002b5d00; }
    goto L_002b5cfc;
L_002b5cf0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002b5c9c; }
L_002b5cfc:;
    r0 = 0x0u;
L_002b5d00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dceac, 204)
extern "C" u32 __h18_lift_002dceac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dceac");
extern "C" u32 __h18_lift_002dceac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r7);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_002dcf30; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002dcf30; }
    r0 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002dcf30; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002dcf30:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r2 = r0;
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r2 + 0x4u));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = _cfg_sub_f(r0, (r3 >> 17u), N, Z, C, V);
    if (!Z) { goto L_002dcf74; }
    r0 = _cfg_rd32(r2);
    r2 = r3;
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = (((r2 << 15u)) >= 32u ? 0u : ((r2) << (((r2 << 15u)) & 31u)));
    r0 = (r2) | ((r0 >> 17u));
    r1 = (((r1 << 15u)) >= 32u ? 0u : ((r1) << (((r1 << 15u)) & 31u)));
    r1 = (r1) | ((r3 >> 17u));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = (r0) - ((r1 >> 17u));
L_002dcf74:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021ac44, 208)
extern "C" u32 __h18_lift_0021ac44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0021ac44");
extern "C" u32 __h18_lift_0021ac44(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ad00; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0021ad00; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r5 = _cfg_rd32((r4 + 0x28u));
    r6 = _cfg_rd32((r0 + 0x20u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0021acc4; }
    r1 = (sp) + (0x10u);
    r0 = __h18_call_0024faa4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = sp;
    r0 = __h18_call_0024fa94(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32((r5 + 0x10u));
    r2 = (sp) + (0x10u);
    s[0] = s[16];
    r1 = sp;
    r0 = __h18_call_0024f9e8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r5 + 0x14u));
    r2 = (sp) + (0x10u);
    r1 = sp;
    r0 = __h18_call_0024f9e8(r0, r1, r2, r3);
L_0021acc4:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ace0; }
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[1] = 0x3dcccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00267fb0(r0, r1, r2, r3);
L_0021ace0:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r4 = ((r0) & 0xFFFFu);
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = r4;
    r0 = __h18_call_0024f800(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = r4;
    r0 = __h18_call_0024f800(r0, r1, r2, r3);
L_0021ad00:;
    sp = (sp) + (0x20u);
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

// DECOMP_FUNC(0x002ae2c4, 208)
extern "C" u32 __h18_lift_002ae2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae2c4");
extern "C" u32 __h18_lift_002ae2c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x88u);
    r4 = r0;
    r1 = 0x14144cu;
    r3 = 0x4u;
    r2 = 0x10u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x4d4680u;
    lr = (sp) + (0x28u);
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x0u;
    s[0] = _cfg_rd32((r1 + 0x84u));
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x14u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r1 = (sp) + (0x18u);
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x24u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r1 = (sp) + (0x28u);
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x34u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r1 = (sp) + (0x38u);
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r1 = (sp) + (0x44u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((sp + 0x54u), s[0]);
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    lr = (sp) + (0x58u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    lr = (sp) + (0x68u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    lr = (sp) + (0x8u);
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    lr = (sp) + (0x78u);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (sp) + (0x48u);
    r2 = (sp) + (0x58u);
    r1 = (sp) + (0x68u);
    r0 = (sp) + (0x78u);
    r0 = __h18_call_002b217c(r0, r1, r2, r3);
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023494c, 208)
extern "C" u32 __h18_lift_0023494c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023494c");
extern "C" u32 __h18_lift_0023494c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = r1;
    r10 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (Z) { goto L_00234a14; }
    r1 = 0x80u;
    r0 = r10;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0xf890u; }
    r7 = 0x0u;
    r8 = 0x1u;
    r4 = r7;
    _cfg_wr32(sp, r10);
    if (Z || (N != V)) { goto L_00234a10; }
L_00234990:;
    r6 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r6);
    r0 = _cfg_rev16(r0);
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0xff00u); }
    if (!Z) { r1 = _cfg_sub_f(r1, 0xffu, N, Z, C, V); }
    if (!Z) { goto L_002349b8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r8 = (r8) - (0x1u); }
    goto L_00234a10;
L_002349b8:;
    r1 = (r0) - (0xf800u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002349f0; }
    (void)_cfg_sub_f(r8, 0x8u, N, Z, C, V);
    if (N == V) { goto L_00234a10; }
    r10 = (r10) + (0x80u);
    r7 = 0x0u;
    r8 = (r8) + (0x1u);
    r1 = 0x80u;
    r0 = r10;
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    _cfg_wr32(sp, r10);
    /* nop/hint */
    goto L_00234a04;
L_002349f0:;
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd16(r6);
    r0 = (r0) + ((r7 << 1u));
    r7 = (r7) + (0x1u);
    _cfg_wr16(r0, r1);
L_00234a04:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (N != V) { goto L_00234990; }
L_00234a10:;
    r0 = r8;
L_00234a14:;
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

// DECOMP_FUNC(0x002c6d30, 212)
extern "C" u32 __h18_lift_002c6d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c6d30");
extern "C" u32 __h18_lift_002c6d30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r5 + 0x2u));
    if (Z) { goto L_002c6d9c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_002c6d98; }
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x3u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = _cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { goto L_002c6d98; }
    r0 = _cfg_rd8((r1 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002c6d98; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002c6d98:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002c6d9c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_002c6dcc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    return r0;
L_002c6dcc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_002c6df8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    return r0;
L_002c6df8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f8198, 216)
extern "C" u32 __h18_lift_002f8198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f8198");
extern "C" u32 __h18_lift_002f8198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[352];
    _cfg_zero_sp(sp_buf, 352u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xdcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r6 = r0;
    r7 = (sp) + (0x50u);
    r4 = r1;
    r5 = r2;
    if (Z) { goto L_002f81e4; }
    r0 = _cfg_rd32(r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00250108(r0, r1, r2, r3);
    goto L_002f81ec;
L_002f81e4:;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
L_002f81ec:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f821c; }
    r1 = r5;
    r0 = (sp) + (0x90u);
    r0 = __h18_call_002502e8(r0, r1, r2, r3);
    r2 = (sp) + (0x90u);
    r1 = (sp) + (0x10u);
    r0 = r7;
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f8228;
L_002f821c:;
    r1 = (sp) + (0x10u);
    r0 = r7;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
L_002f8228:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f8258; }
    r0 = _cfg_rd32(r4);
    r2 = 0x2u;
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r7;
    r0 = __h18_call_0024ffbc(r0, r1, r2, r3);
L_002f8258:;
    r2 = 0x0u;
    r1 = (sp) + (0x50u);
    r0 = (r6) + (0x18u);
    r0 = __h18_call_0024ff28(r0, r1, r2, r3);
    sp = (sp) + (0xdcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026f294, 220)
extern "C" u32 __h18_lift_0026f294(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0026f294");
extern "C" u32 __h18_lift_0026f294(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r1;
    r4 = r2;
    r2 = (r2) - (r6);
    s[0] = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = r0;
    { u32 _a = (sp + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    if (N == V) { goto L_0026f34c; }
    s[0] = r0;
    s[2] = r3;
    s[1] = 0x3fc90fdbu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { goto L_0026f2f4; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    goto L_0026f304;
L_0026f2f4:;
    /* nop/hint */
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
L_0026f304:;
    s[1] = r6;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    if (N == V) { goto L_0026f334; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    _cfg_wr32(r5, r0);
    if (N == V) { goto L_0026f34c; }
    goto L_0026f35c;
L_0026f334:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    _cfg_wr32(r5, r0);
    if (!Z && (N == V)) { goto L_0026f35c; }
L_0026f34c:;
    _cfg_wr32(r5, r4);
    r0 = 0x1u;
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
L_0026f35c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x002aa2b0, 220)
extern "C" u32 __h18_lift_002aa2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa2b0");
extern "C" u32 __h18_lift_002aa2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dcb0u;
    r4 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x64cu;
    r1 = _cfg_rd16s((r1 + r4));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (N == V) { r0 = (~(0x0u)); }
    if (N == V) { goto L_002aa30c; }
    r1 = _cfg_rd32((r0 + 0xcu));
    r7 = (~(0x0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aa310; }
    r4 = _cfg_rd16s(r1);
    r6 = _cfg_rd16s((r1 + 0x2u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0xau));
    r2 = (r1) + (0x600u);
    r0 = _cfg_rd16s((r2 + 0x4cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_002aa360; }
L_002aa308:;
    r0 = r7;
L_002aa30c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002aa310:;
    r1 = _cfg_rd16((r0 + 0x6u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r4 = _cfg_rd16s((r0 + 0x8u));
    r12 = (r1) & ~(0x8000u);
    r1 = _cfg_rd32((r5 + 0x4u));
    r3 = (r2) & ~(0x8000u);
    r6 = _cfg_rd16s((r0 + 0xau));
    r2 = (r1) + (0x600u);
    r0 = _cfg_rd16s((r2 + 0x4cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N == V) { goto L_002aa308; }
    r1 = (r1) + ((r0 << 3u));
    _cfg_wr16((r1 + 0xau), r4);
    _cfg_wr16((r1 + 0xcu), r6);
    _cfg_wr16((r1 + 0xeu), r3);
    _cfg_wr16((r1 + 0x10u), r12);
    r1 = _cfg_rd16((r2 + 0x4cu));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r2 + 0x4cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002aa360:;
    r1 = (r1) + ((r0 << 3u));
    _cfg_wr16((r1 + 0xau), r3);
    _cfg_wr16((r1 + 0xcu), r12);
    _cfg_wr16((r1 + 0xeu), r4);
    _cfg_wr16((r1 + 0x10u), r6);
    r1 = _cfg_rd16((r2 + 0x4cu));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r2 + 0x4cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002914d8, 220)
extern "C" u32 __h18_lift_002914d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002914d8");
extern "C" u32 __h18_lift_002914d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[0] = 0x0u;
    r5 = r1;
    r6 = r2;
    r4 = r3;
    if (Z) { goto L_00291540; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00291564; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0029153c; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = r6;
    r0 = r5;
    if (Z) { goto L_0029158c; }
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = r4;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
L_0029153c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00291540:;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = r4;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00291564:;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32((-_cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0029158c:;
    /* nop */
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = r4;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32((-_cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f6be8, 220)
extern "C" u32 __h18_lift_002f6be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f6be8");
extern "C" u32 __h18_lift_002f6be8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = 0x43427cu;
    r5 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = 0xcu;
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r4) | (0x20000u);
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    r0 = _cfg_asr32(r1, 31u);
    _cfg_wr32((r2 + 0x4u), r0);
    _cfg_wr32(r2, r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r5) | (0x40000u);
    r2 = (r0) + (0x1c00u);
    r2 = (r2) + (0x3d8u);
    r0 = _cfg_asr32(r1, 31u);
    _cfg_wr32((r2 + 0x4u), r0);
    r6 = 0x2u;
    r5 = 0x0u;
    r4 = 0x4u;
    _cfg_wr32(r2, r1);
L_002f6c64:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40u), N, Z); }
    if (!Z) { goto L_002f6cac; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r5) + (0x1u);
    r0 = (r0) + (r4);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr8((r0 + 0x38u), r4);
    if (N == V) { goto L_002f6cb8; }
L_002f6cac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_002f6c64; }
L_002f6cb8:;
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

// DECOMP_FUNC(0x00256f18, 228)
extern "C" u32 __h18_lift_00256f18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256f18");
extern "C" u32 __h18_lift_00256f18(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x4u));
    r3 = r1;
    r7 = r2;
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { r6 = 0x0u; }
    if (Z) { goto L_00256fb4; }
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r1 = _cfg_rd32((r5 + 0x18u));
    if (Z) { goto L_00256f88; }
    r0 = r3;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r0 = r1;
L_00256f5c:;
    r2 = _cfg_rd32((r5 + 0x10u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r3;
    if (!C || Z) { goto L_00256fb4; }
L_00256f70:;
    r12 = _cfg_rd32(r2);
    r3 = (r3) + (r12);
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (C && !Z) { goto L_00256fa0; }
    r6 = r1;
    goto L_00256fb4;
L_00256f88:;
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C && !Z) { r0 = r3; }
    if (C && !Z) { goto L_00256f5c; }
    r6 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (C) { goto L_00256fb4; }
    goto L_00256f5c;
L_00256fa0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x10u);
    if (C && !Z) { goto L_00256f70; }
L_00256fb4:;
    s[0] = 0x3f800000u;
    _cfg_wr32(r7, s[0]);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { s[0] = 0x40000000u; }
    _cfg_wr32((r7 + 0x4u), s[0]);
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r0 + (r6 << 2u)));
    _cfg_wr32((r7 + 0x10u), r0);
    s[0] = _cfg_rd32((r0 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r7 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r7 + 0xcu), s[0]);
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

// DECOMP_FUNC(0x002aa938, 228)
extern "C" u32 __h18_lift_002aa938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa938");
extern "C" u32 __h18_lift_002aa938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 24u, r10);
    r4 = (((r1 >> 7u)) >= 32u ? 0u : ((r4) >> (((r1 >> 7u)) & 31u)));
    r12 = (r1) & ~(0x1u);
    r4 = (r12) + ((r4 << 1u));
    r6 = 0x4652a0u;
    { u32 _b = r6;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r3) + ((r4 << 2u));
    r4 = (r4) + (0x8u);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!C || Z) { _cfg_wr32(r6, r12); }
    if (!C || Z) { goto L_002aaa10; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (C && !Z) { r7 = (r5) - (0x100000u); }
    if (!C || Z) { goto L_002aaa0c; }
L_002aa974:;
    r12 = (r2) + ((r5 << 2u));
    r8 = (r1) - (r5);
    r4 = _cfg_rd32(r12);
    r12 = (r12 + 0x4u);
    (void)_cfg_sub_f(r8, 0x80u, N, Z, C, V);
    if (C && !Z) { r8 = 0x80u; }
    _cfg_wr32(r3, r4);
    r3 = (r3 + 0x4u);
    r4 = (((r8 >> 1u)) >= 32u ? 0u : ((r4) >> (((r8 >> 1u)) & 31u)));
    r9 = (r0) + (r5);
    r8 = (r7) + ((r8 << 20u));
    r8 = (r8) | (r9);
    r8 = (r8) | (0x80000000u);
    r8 = (r8) | (0xf0000u);
    (void)_cfg_add_f(r4, 0x80000001u, N, Z, C, V);
    _cfg_wr32(r3, r8);
    r3 = (r3 + 0x4u);
    if (!C || Z) { goto L_002aa9cc; }
L_002aa9b0:;
    r8 = _cfg_rd32(r12);
    r12 = (r12 + 0x4u);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr32(r3, r8);
    r3 = (r3 + 0x4u);
    r8 = _cfg_rd32(r12);
    r12 = (r12 + 0x4u);
    _cfg_wr32(r3, r8);
    r3 = (r3 + 0x4u);
    if (!Z) { goto L_002aa9b0; }
    goto L_002aaa00;
L_002aa9cc:;
    r9 = (((r4 << 1u)) >= 32u ? 0u : ((r9) << (((r4 << 1u)) & 31u)));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002aaa00; }
    r12 = (r12) - (0x4u);
    r8 = (r3) - (0x4u);
    r9 = _cfg_asr32(r9, (_cfg_asr32(r9, 1u)) >= 32u ? 31u : (_cfg_asr32(r9, 1u)));
L_002aa9e4:;
    r10 = _cfg_rd32((r12 + 0x4u));
    r9 = _cfg_sub_f(r9, 0x1u, N, Z, C, V);
    _cfg_wr32((r8 + 0x4u), r10);
    r10 = _cfg_rd32((r12 + 0x8u));
    r12 = (r12 + 0x8u);
    _cfg_wr32((r8 + 0x8u), r10);
    r8 = (r8 + 0x8u);
    if (!Z) { goto L_002aa9e4; }
    r3 = (r3) + ((r4 << 3u));
L_002aaa00:;
    r5 = (r5) + (0x80u);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!C) { goto L_002aa974; }
L_002aaa0c:;
    _cfg_wr32(r6, r3);
L_002aaa10:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020746c, 232)
extern "C" u32 __h18_lift_0020746c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020746c");
extern "C" u32 __h18_lift_0020746c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r4 = r0;
    r5 = r1;
    r0 = sp;
    r0 = __h18_call_0028cbd0(r0, r1, r2, r3);
    r3 = 0x4ea81cu;
    s[1] = _cfg_rd32((sp + 0xcu));
    s[2] = _cfg_rd32((sp + 0x1cu));
    s[3] = _cfg_rd32((sp + 0x2cu));
    r2 = (r3) + (0x100u);
    { u32 _b = r4;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    s[7] = _cfg_rd32(_b + 12u);
    }
    r1 = (r3) + (0x110u);
    r0 = (r3) + (0x100u);
    s[0] = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    _cfg_wr32(_b + 12u, s[7]);
    }
    r2 = r1;
    _cfg_wr32((r3 + 0x11cu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    s[2] = _cfg_rd32(r2);
    s[1] = _cfg_rd32((r3 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x104u));
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r3 + 0x108u));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x108u), s[1]);
    s[2] = _cfg_rd32((r2 + 0xcu));
    s[1] = _cfg_rd32((r3 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x10cu), s[1]);
    s[1] = _cfg_rd32((r3 + 0x108u));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00207530; }
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    }
L_00207530:;
    r0 = (r3) + (0x100u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0xcu), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    sp = (sp) + (0x44u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003be898, 232)
extern "C" u32 __h18_lift_003be898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003be898");
extern "C" u32 __h18_lift_003be898(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    s[16] = 0x3f800000u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003be968; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003be968; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003be968; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0022ad74(r0, r1, r2, r3);
    r5 = 0x0u;
    r4 = r5;
    r6 = sp;
L_003be914:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003be940; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003be940; }
    r0 = _cfg_rd16((r0 + 0x36u));
    r0 = (r0) + (r5);
    r5 = ((r0) & 0xFFFFu);
L_003be940:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003be914; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003be968; }
    s[0] = r5;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_003be968:;
    sp = (sp) + (0x18u);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b06a0, 232)
extern "C" u32 __h18_lift_002b06a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b06a0");
extern "C" u32 __h18_lift_002b06a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = r1;
    r5 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x3cu);
    r1 = (sp) + (0x58u);
    r4 = _cfg_rd32((sp + 0x60u));
    r7 = r3;
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r1 = r2;
    r0 = __h18_call_002b0188(r0, r1, r2, r3);
    r1 = 0x10624dd3u;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = (~(0x7cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r5))); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_rd32(r3);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r12 = _cfg_asr32(r1, 6u);
    r1 = (r12) - (_cfg_asr32(r1, 31u));
    r12 = (sp) + (0x8u);
    r1 = (r1) * (r2);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r2 = 0x0u;
    _cfg_wr32((sp + 0x18u), r2);
    r1 = (r5) + ((r1 << 3u));
    _cfg_wr32((sp + 0x10u), r2);
    r1 = (r1) + ((r1 << 2u));
    _cfg_wr32((sp + 0x14u), r2);
    r1 = (r3) + ((r1 << 2u));
    r3 = 0x1u;
    _cfg_wr16((sp + 0x2cu), r3);
    _cfg_wr16((sp + 0x2eu), r3);
    if (Z) { goto L_002b0770; }
    r2 = (r6) | (0x28000u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32(r4);
    _cfg_wr32((sp + 0x1cu), r2);
    r2 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x20u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x24u), r2);
    r2 = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0x28u), r2);
    r2 = (r2) - (r3);
    _cfg_wr32((sp + 0x14u), r2);
    r2 = _cfg_rd32((sp + 0x20u));
    r3 = _cfg_rd32((sp + 0x1cu));
    r2 = (r2) - (r3);
    _cfg_wr32((sp + 0x18u), r2);
L_002b0770:;
    r2 = sp;
    r0 = __h18_call_002af8d0(r0, r1, r2, r3);
    sp = (sp) + (0x3cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035c040, 232)
extern "C" u32 __h18_lift_0035c040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c040");
extern "C" u32 __h18_lift_0035c040(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x5u;
    return r0;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r3 = 0x0u;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0xffffu; }
    _cfg_wr8((r12 + 0x8u), r3);
    r12 = _cfg_rd32(r1);
    _cfg_wr16((r12 + 0xau), r3);
    r12 = r3;
    if (Z || (N != V)) { goto L_0035c10c; }
L_0035c070:;
    r3 = _cfg_rd32(r1);
    r4 = _cfg_rd16((r3 + 0xau));
    r4 = (r6) & ((r4 << 4u));
    _cfg_wr16((r3 + 0xau), r4);
    r3 = (r0) + (0x10u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { goto L_0035c118; }
    r5 = _cfg_rd32((r0 + 0xcu));
    r3 = (r5) + ((r3 << 1u));
    r3 = _cfg_rd16(r3);
    r5 = (r3) - (0x30u);
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (C && !Z) { goto L_0035c0b8; }
    r3 = _cfg_rd32(r1);
    r4 = (r4) | (r5);
    _cfg_wr16((r3 + 0xau), r4);
    goto L_0035c0f4;
L_0035c0b8:;
    r5 = (r3) - (0x61u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_0035c0d8; }
    r5 = _cfg_rd32(r1);
    r3 = (r3) - (0x57u);
    r3 = (r3) | (r4);
    _cfg_wr16((r5 + 0xau), r3);
    goto L_0035c0f4;
L_0035c0d8:;
    r5 = (r3) - (0x41u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_0035c118; }
    r5 = _cfg_rd32(r1);
    r3 = (r3) - (0x37u);
    r3 = (r3) | (r4);
    _cfg_wr16((r5 + 0xau), r3);
L_0035c0f4:;
    r3 = _cfg_rd32((r0 + 0x10u));
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r3);
    if (N != V) { goto L_0035c070; }
L_0035c10c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
L_0035c118:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x6u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f94d0, 232)
extern "C" u32 __h18_lift_003f94d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f94d0");
extern "C" u32 __h18_lift_003f94d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f89f8(r0, r1, r2, r3);
    r2 = _cfg_rd8(r0);
    s[2] = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16(r4);
    s[0] = r2;
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x10u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9538; }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) & (0xfu);
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + ((r1 << 8u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    goto L_003f95a8;
L_003f9538:;
    r2 = _cfg_rd8((r0 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    r1 = (r0) + (0x4u);
    s[0] = r2;
    r2 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    r2 = (r2) & (0xfu);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = (r0) + ((r2 << 8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[4] = s[1];
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
    s[0] = r0;
    s[3] = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd8((r1 + 0x2u));
    r1 = _cfg_rd8((r1 + 0x1u));
    r0 = (r0) & (0xfu);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = (r1) + ((r0 << 8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[4] = r0;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
L_003f95a8:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9798, 232)
extern "C" u32 __h18_lift_003f9798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9798");
extern "C" u32 __h18_lift_003f9798(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8b6c(r0, r1, r2, r3);
    r2 = _cfg_rd8(r0);
    s[2] = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16(r4);
    s[0] = r2;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r4) + ((r1 << 1u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r1 = (r1) + (0xeu);
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9808; }
    r1 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r1) + ((r0 << 8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f9808:;
    r2 = _cfg_rd8((r0 + 0x6u));
    r1 = (r0) + (0x6u);
    s[3] = _cfg_rd32((r4 + 0xcu));
    s[0] = r2;
    r2 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8((r0 + 0x2u));
    s[5] = s[3];
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[6] = 0x3f800000u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = (r2) + ((r0 << 8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = r0;
    r0 = _cfg_rd8((r1 + 0x1u));
    r1 = _cfg_rd8((r1 + 0x2u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r0 = (r0) + ((r1 << 8u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023b650, 236)
extern "C" u32 __h18_lift_0023b650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b650");
extern "C" u32 __h18_lift_0023b650(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r12 = r0;
    r5 = 0x0u;
    if (C && !Z) { s[5] = 0x3f800000u; }
    if (!C || Z) { goto L_0023b72c; }
L_0023b66c:;
    s[8] = _cfg_rd32((r1 + 0x34u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    s[6] = _cfg_rd32((r1 + 0x3cu));
    s[10] = _cfg_rd32((r1 + 0x30u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[2] = _cfg_rd32(r2);
    s[11] = _cfg_rd32((r1 + 0x4u));
    s[14] = _cfg_rd32((r1 + 0x14u));
    s[17] = _cfg_rd32((r1 + 0x24u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    s[10] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[0]));
    s[9] = _cfg_rd32((r1 + 0x38u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[11] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[12] = _cfg_rd32((r1 + 0x8u));
    s[7] = _cfg_rd32((r1 + 0xcu));
    s[13] = _cfg_rd32(r1);
    s[15] = _cfg_rd32((r1 + 0x18u));
    s[3] = _cfg_rd32((r1 + 0x1cu));
    s[16] = _cfg_rd32((r1 + 0x10u));
    s[18] = _cfg_rd32((r1 + 0x28u));
    s[4] = _cfg_rd32((r1 + 0x2cu));
    s[19] = _cfg_rd32((r1 + 0x20u));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[16]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[19]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[6] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[6]));
    r4 = r12;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    r12 = (r12) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[7]));
    r2 = (r2) + (0xcu);
    s[3] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    _cfg_wr32((r4 + 0x4u), s[3]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    if (!C) { goto L_0023b66c; }
L_0023b72c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x0038a258, 236)
extern "C" u32 __h18_lift_0038a258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a258");
extern "C" u32 __h18_lift_0038a258(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r5 = r0;
    r1 = 0x0u;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002a13d0(r0, r1, r2, r3);
    r4 = _cfg_rd32((r5 + 0x310u));
    r0 = 0x8u;
    r1 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r1 << 4u));
    r1 = r6;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038a2b0; }
    r0 = (r0) + (0x8u);
    r2 = (r0) - (0x8u);
    r1 = 0x50u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r1;
    r1 = 0x38be64u;
    r3 = r4;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
L_0038a2b0:;
    _cfg_wr32((r5 + 0x318u), r0);
    r0 = _cfg_rd32((r5 + 0x310u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038a31c; }
L_0038a2c4:;
    r1 = _cfg_rd32((r5 + 0x318u));
    r3 = (r4) + ((r4 << 1u));
    r2 = (r4) + ((r4 << 2u));
    r0 = (r5) + ((r3 << 3u));
    r1 = (r1) + ((r2 << 4u));
    r2 = (r0) + (0x10u);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_0038b8f0(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    /* nop */
    r0 = __h18_call_002a17c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0038a30c; }
    r4 = (sp) + (0x28u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _a = (sp + 0x20u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    goto L_0038a328;
L_0038a30c:;
    r0 = _cfg_rd32((r5 + 0x310u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038a2c4; }
L_0038a31c:;
    r4 = (sp) + (0x14u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _a = (sp + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
L_0038a328:;
    r4 = (r5) + (0x324u);
    r5 = (r5) + (0x31cu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r12);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9e74, 236)
extern "C" u32 __h18_lift_003f9e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9e74");
extern "C" u32 __h18_lift_003f9e74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8c24(r0, r1, r2, r3);
    r2 = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16(r4);
    r3 = (((r2 << 20u)) >= 32u ? 0u : ((r3) << (((r2 << 20u)) & 31u)));
    r3 = (((r3 >> 20u)) >= 32u ? 0u : ((r3) >> (((r3 >> 20u)) & 31u)));
    s[0] = r3;
    r1 = (r4) + ((r1 << 3u));
    r1 = (r1) + (0xcu);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[5], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9ee0; }
    r0 = (((r2 >> 12u)) >= 32u ? 0u : ((r0) >> (((r2 >> 12u)) & 31u)));
    s[0] = r0;
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f9ee0:;
    r3 = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[5]));
    r2 = (((r2 >> 12u)) >= 32u ? 0u : ((r2) >> (((r2 >> 12u)) & 31u)));
    s[3] = _cfg_rd32((r4 + 0x8u));
    r12 = (((r3 << 20u)) >= 32u ? 0u : ((r12) << (((r3 << 20u)) & 31u)));
    r1 = (r0) + (0x8u);
    r12 = (((r12 >> 20u)) >= 32u ? 0u : ((r12) >> (((r12 >> 20u)) & 31u)));
    s[0] = r12;
    r0 = _cfg_rd16s((r0 + 0x6u));
    r1 = _cfg_rd16s((r1 + 0x4u));
    s[6] = 0x3b800000u;
    s[7] = r0;
    s[8] = r1;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = r2;
    r2 = (((r3 >> 12u)) >= 32u ? 0u : ((r2) >> (((r3 >> 12u)) & 31u)));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[2] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = r2;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00282498, 240)
extern "C" u32 __h18_lift_00282498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282498");
extern "C" u32 __h18_lift_00282498(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4474f0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x70u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = (r0) + (0x220u);
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = (r4) + (0x30u);
    r0 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = (r4) + (0xcu);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = (r4) + (0x3cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028257c; }
    s[0] = _cfg_rd32((r4 + 0x20u));
    s[3] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x18u));
    s[5] = _cfg_rd32(r4);
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_rd32((r4 + 0x4cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x54u), s[2]);
    _cfg_wr32((r4 + 0x58u), s[1]);
    _cfg_wr32((r4 + 0x5cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[5] = _cfg_rd32((r4 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_rd32((r4 + 0x4cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r4 + 0x24u));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x60u), s[1]);
    _cfg_wr32((r4 + 0x64u), s[3]);
    _cfg_wr32((r4 + 0x68u), s[0]);
L_0028257c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b45f8, 240)
extern "C" u32 __h18_lift_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8");
extern "C" u32 __h18_lift_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) | (r1);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_logic_f((r3) & (0x3u), N, Z);
    if (Z) { r4 = 0x1010101u; }
    if (!Z) { goto L_002b4690; }
L_002b460c:;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!C) { goto L_002b4690; }
    r3 = _cfg_rd32(r0);
    r0 = (r0 + 0x4u);
    r12 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    r2 = (r2) - (0x4u);
    lr = _cfg_uqsub8(r4, r3);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4670; }
    r0 = (r3) & (0xffu);
    r1 = (r12) & (0xffu);
    r0 = (r0) - (r1);
    r1 = (r0) | ((lr << 24u)); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; return r0; }
    r0 = ((r3) & 0xFFFFu);
    r1 = ((r12) & 0xFFFFu);
    r0 = (r0) - (r1);
    r1 = (r0) | ((lr << 16u)); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; return r0; }
    r0 = (r3) & ~(0xff000000u);
    r1 = (r12) & ~(0xff000000u);
    r0 = (r0) - (r1);
    r1 = (r0) | ((lr << 8u)); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = (((r3 >> 24u)) >= 32u ? 0u : ((r0) >> (((r3 >> 24u)) & 31u))); }
    if (Z) { r0 = (r0) - ((r12 >> 24u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002b4670:;
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { goto L_002b460c; }
    r0 = _cfg_rev32(r3);
    r1 = _cfg_rev32(r12);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r0 = (~(0x0u)); }
    if (C && !Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002b4690:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r4 = _cfg_rd32(sp + 0u); sp += 8u; return r0; }
L_002b469c:;
    r3 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    r12 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b46dc; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_002b46dc; }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_002b46dc; }
    r3 = _cfg_rd8(r0);
    r0 = (r0 + 0x1u);
    r12 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b46dc; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_002b46dc; }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b469c; }
L_002b46dc:;
    r0 = (r3) - (r12);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d669c, 240)
extern "C" u32 __h18_lift_002d669c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d669c");
extern "C" u32 __h18_lift_002d669c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xcfu;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    { u32 _a = (sp + 0x48u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x4u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r9 = r0;
    r4 = 0x0u;
L_002d66cc:;
    r1 = (r4) + (0xd1u);
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r4, N, Z, C, V);
    r5 = r0;
    if (Z || (N != V)) { goto L_002d676c; }
    r1 = _cfg_rd32((sp + 0x1cu));
    r0 = (r4) + (r10);
    r2 = 0x3u;
    r0 = (r0) + (r11);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x2u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r9 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = _cfg_rd16s((r9 + 0x8u));
    r1 = (r1) + (r3);
    s[0] = s[16];
    r0 = (r0) + (r2);
    r2 = (r1) + (r7);
    r1 = (r0) + (r6);
    r0 = _cfg_rd32((sp + 0x18u));
    r3 = 0x15u;
    r0 = __h18_call_00259b28(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0xcu;
    r2 = 0xceu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x39u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002d676c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_002d66cc; }
    sp = (sp) + (0xcu);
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
    return r0;
}

extern "C" u32 __h18_call_00247414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00247414"); // 0x00247414
extern "C" u32 __h18_call_002473d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002473d8"); // 0x002473d8
// DECOMP_FUNC(0x002f5898, 240)
extern "C" u32 __h18_lift_002f5898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5898");
extern "C" u32 __h18_lift_002f5898(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0xc0u;
    r6 = 0x4c3228u;
    r0 = r5;
    r1 = (r6) + (0x0u);
    r2 = (r6) + (0x2u);
    r3 = (r6) + (0x4u);
    r12 = (r6) + (0x6u);
L_002f58bc:;
    _cfg_wr16(r1, r0);
    r1 = (r1 + 0x8u);
    _cfg_wr16(r2, r0);
    r2 = (r2 + 0x8u);
    _cfg_wr16(r3, r0);
    r3 = (r3 + 0x8u);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    _cfg_wr16(r12, r0);
    r12 = (r12 + 0x8u);
    if (!Z) { goto L_002f58bc; }
    r0 = sp;
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_002f5980; }
L_002f58e8:;
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002473d8(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f5980; }
    r1 = _cfg_rd8((r0 + 0x4u));
    r4 = (r4) + (0x1u);
    r1 = (r6) + ((r1 << 3u));
    _cfg_wr16(r1, r5);
    r1 = _cfg_rd8s((r0 + 0x8u));
    r3 = _cfg_rd8s((r0 + 0x6u));
    r2 = _cfg_rd8s((r0 + 0x9u));
    r12 = _cfg_rd8s((r0 + 0x7u));
    r1 = (r1) - (r3);
    r3 = _cfg_rd8((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    r2 = (r2) - (r12);
    r1 = (r1) + ((r1 >> 31u));
    r3 = (r6) + ((r3 << 3u));
    r1 = _cfg_asr32(r1, 1u);
    _cfg_wr16((r3 + 0x2u), r1);
    r3 = _cfg_rd8((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    r2 = (r2) + ((r2 >> 31u));
    r3 = (r6) + ((r3 << 3u));
    r2 = _cfg_asr32(r2, 1u);
    _cfg_wr16((r3 + 0x4u), r1);
    r0 = _cfg_rd8((r0 + 0x4u));
    r1 = r5 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    r0 = (r6) + ((r0 << 3u));
    r5 = ((r1) & 0xFFFFu);
    _cfg_wr16((r0 + 0x6u), r2);
    r0 = sp;
    r0 = __h18_call_00247414(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002f58e8; }
L_002f5980:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x003f8eac, 240)
extern "C" u32 __h18_lift_003f8eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8eac");
extern "C" u32 __h18_lift_003f8eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[2] = 0x3f000000u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[3] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    r1 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8f74; }
    r2 = _cfg_rd16(r4);
    r0 = (r4) + ((r2 << 2u));
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    r3 = (r3 << 20u);
    r3 = (r3 >> 20u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (C) { goto L_003f8f74; }
    r0 = (r2) - (0x1u);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8f5c; }
L_003f8f44:;
    r2 = _cfg_rd32((r0 - 0x4u));
    r0 = (r0 - 0x4u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_003f8f44; }
    goto L_003f8f74;
L_003f8f5c:;
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r2 = (r2 << 20u);
    r2 = (r2 >> 20u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C) { goto L_003f8f5c; }
    r0 = (r0) - (0x4u);
L_003f8f74:;
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    r0 = (r0 >> 12u);
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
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

// DECOMP_FUNC(0x002a4a5c, 240)
extern "C" u32 __h18_lift_002a4a5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_002a4a5c");
extern "C" u32 __h18_lift_002a4a5c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r4 = r3;
    r7 = r0;
    r0 = (sp) + (0x18u);
    r8 = r1;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (r2) - (0x1400u);
    r0 = _cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { r0 = 0x4u; }
    r5 = r2;
    r2 = (r4) * (r0);
    r0 = _cfg_rd32(r3);
    r0 = (r0) + (0x1fu);
    r6 = (r0) & ~(0x1fu);
    r0 = (r6) + (r2);
    _cfg_wr32(r3, r0);
    r0 = r6;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r3 = _cfg_rd32((r7 + 0x34u));
    r0 = 0x0u;
    r2 = r0;
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r7) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x38u), r8);
    r3 = _cfg_rd32((r7 + 0x34u));
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r7) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x3cu), r5);
    r3 = _cfg_rd32((r7 + 0x34u));
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r7) + ((r3 << 2u));
    _cfg_wr8((r3 + 0x40u), r4);
    r3 = _cfg_rd32((r7 + 0x34u));
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r7) + ((r3 << 2u));
    _cfg_wr8((r3 + 0x41u), r0);
    r1 = _cfg_rd32((r7 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r7) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x44u), r6);
    r1 = _cfg_rd32((r7 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r7) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x48u), r2);
    r1 = _cfg_rd32((r7 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r7) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x4cu), r0);
    r1 = _cfg_rd32((r7 + 0x34u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r7) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x50u), r0);
    r0 = _cfg_rd32((r7 + 0x34u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r7 + 0x34u), r0);
    r1 = ((r0 << 3u)) - (r0);
    r0 = (r7) + ((r1 << 2u));
    r0 = (r0) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9b68, 244)
extern "C" u32 __h18_lift_003f9b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9b68");
extern "C" u32 __h18_lift_003f9b68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8aa8(r0, r1, r2, r3);
    r2 = _cfg_rd16(r0);
    s[2] = 0x3d000000u;
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[1] = r2;
    r1 = _cfg_rd16(r4);
    r1 = (r1) + ((r1 << 1u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r4) + ((r1 << 1u));
    r1 = (r1) + (0xeu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9bd8; }
    r0 = _cfg_rd16((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003f9bd8:;
    r2 = _cfg_rd16((r0 + 0x6u));
    s[4] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[1]));
    s[7] = _cfg_rd32((r4 + 0x8u));
    s[3] = r2;
    r2 = _cfg_rd16((r0 + 0x2u));
    r1 = (r0) + (0x6u);
    r1 = _cfg_rd16s((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[8] = r1;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = 0x3b800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = r2;
    r2 = _cfg_rd16((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[2] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[1] = r2;
    s[6] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[6]) * _cfg_f32(s[7])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[3]));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034c6ec, 244)
extern "C" u32 __h18_lift_0034c6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034c6ec");
extern "C" u32 __h18_lift_0034c6ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r8 = 0x10u;
    r5 = 0x14u;
    r6 = 0x28u;
    s[0] = 0x0u;
    r9 = 0x3cu;
L_0034c708:;
    r7 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r2) + ((r2 << 2u));
    r3 = _cfg_rd32((r0 + 0x4u));
    r12 = (r8) + ((r1 << 3u));
    r10 = (r7) + (r12);
    r4 = (r5) + ((r1 << 3u));
    s[2] = _cfg_rd32(r10);
    r7 = (r7) + (r4);
    r3 = (r3) + ((r1 << 4u));
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_rd32(r7);
    r7 = (r5) + ((r1 << 4u));
    r10 = (r6) + ((r1 << 4u));
    r1 = (r9) + ((r1 << 4u));
    _cfg_wr32(r3, s[2]);
    _cfg_wr32((r3 + 0x4u), s[1]);
    _cfg_wr32((r3 + 0x8u), s[0]);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r11 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    lr = (r3) + (r12);
    r3 = (r3) + (r4);
    s[2] = _cfg_rd32(lr);
    s[1] = _cfg_rd32(r3);
    r7 = (r7) + (r11);
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    _cfg_wr32(r7, s[2]);
    _cfg_wr32((r7 + 0x4u), s[1]);
    _cfg_wr32((r7 + 0x8u), s[0]);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r7 = _cfg_rd32((r0 + 0x4u));
    r11 = (r3) + (r12);
    r3 = _cfg_rd32((r3 + r4));
    r7 = (r7) + (r10);
    r10 = _cfg_rd32(r11);
    _cfg_wr32((r7 + 0x4u), r3);
    _cfg_wr32(r7, r10);
    _cfg_wr32((r7 + 0x8u), s[0]);
    r3 = _cfg_rd32((r0 + 0x1cu));
    r7 = _cfg_rd32((r0 + 0x4u));
    r4 = (r4) + (r3);
    r3 = (r3) + (r12);
    s[1] = _cfg_rd32(r4);
    r1 = (r1) + (r7);
    s[2] = _cfg_rd32(r3);
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32(r1, s[2]);
    _cfg_wr32((r1 + 0x4u), s[1]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    if (N != V) { goto L_0034c708; }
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

// DECOMP_FUNC(0x003f93dc, 244)
extern "C" u32 __h18_lift_003f93dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f93dc");
extern "C" u32 __h18_lift_003f93dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd16(r0);
    r1 = (r0) + (0x8u);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r2 = (r0) + ((r3 << 3u));
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9488; }
    s[1] = s[0];
    s[2] = _cfg_rd32(r2);
    r1 = r2;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9488; }
    r1 = (r3) - (0x1u);
    s[1] = r1;
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[1];
    s[1] = s[0];
    r1 = (r0) + ((r1 << 3u));
    r1 = (r1) + (0x8u);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f946c; }
L_003f9450:;
    s[1] = s[0];
    r1 = (r1) - (0x8u);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9450; }
    goto L_003f9488;
L_003f946c:;
    s[1] = s[0];
    r1 = (r1) + (0x8u);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f946c; }
    r1 = (r1) - (0x8u);
L_003f9488:;
    s[1] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (Z) { s[0] = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { goto L_003f94c8; }
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[4] = 0x3f800000u;
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
L_003f94c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a7c4, 248)
extern "C" u32 __h18_lift_0023a7c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0023a7c4");
extern "C" u32 __h18_lift_0023a7c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = r0;
    r7 = r1;
    r8 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = (sp) + (0x2cu);
    s[18] = _cfg_rd32((sp + 0x3cu));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x34u);
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr32((r0 + 0x14u), r7);
    r3 = _cfg_rd32((r4 + 0x10u));
    r0 = 0xde1u;
    r1 = 0x10000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[17])));
    _cfg_wr32((r3 + 0x18u), r8);
    r3 = _cfg_rd32((r4 + 0x10u));
    r2 = 0x2000000u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    _cfg_wr32((r3 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r6;
    _cfg_wr32((r0 + 0xcu), r2);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r0 + 0x24u), s[18]);
    r0 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = r5;
    r2 = _cfg_rd32((r4 + 0x10u));
    r2 = (r2) + (0x34u);
    r0 = __h18_call_002a6a24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r0) + (0x14u);
    r0 = _cfg_rd32((r0 + 0x24u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) * (r2);
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd32((r0 + 0x24u));
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x10u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x30u), r0);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr8((r4 + 0x1cu), r0);
    _cfg_wr8((r4 + 0x1du), r0);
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

// DECOMP_FUNC(0x002b7b70, 248)
extern "C" u32 __h18_lift_002b7b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b70");
extern "C" u32 __h18_lift_002b7b70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r12 = (r0) + (0x10u);
    s[2] = _cfg_rd32(r3);
    s[1] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[0]));
    s[11] = 0x3f800000u;
    s[12] = _cfg_rd32((r2 + 0x8u));
    s[9] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[5]));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[12]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[10]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[12] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    s[9] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[12]));
    s[12] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[9]));
    s[3] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[9]));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    s[9] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[8]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[2]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[0]) * _cfg_f32(s[5])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[7]) * _cfg_f32(s[4])));
    s[4] = _cfg_u32((-_cfg_f32(s[12])));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[9]));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[9]);
    _cfg_wr32(_b + 4u, s[10]);
    _cfg_wr32(_b + 8u, s[11]);
    }
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[8]) * _cfg_f32(s[5])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32((-_cfg_f32(s[13])));
    _cfg_wr32((r0 + 0xcu), s[0]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[8]) * _cfg_f32(s[11])));
    s[0] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x2cu), s[4]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354c30, 248)
extern "C" u32 __h18_lift_00354c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354c30");
extern "C" u32 __h18_lift_00354c30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r6 = r2;
    r9 = r0;
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00354cfc; }
    r7 = (sp) + (0x10u);
    r4 = 0x0u;
    r8 = 0x1fu;
    goto L_00354c7c;
L_00354c64:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100b45u)(r0, r1, r2, r3);
    _cfg_wr8((r7 + r4), r0);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (C) { goto L_00354c88; }
L_00354c7c:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00354c64; }
L_00354c88:;
    r0 = 0x0u;
    _cfg_wr8((r7 + r4), r0);
    r0 = (r5) + (0x8u);
    r1 = 0x44e4c8u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r5) + (0x4u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035f984(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r0 = r5;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    r0 = (sp) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (!Z) { { u32 _a = r9; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    if (!Z) { goto L_00354d08; }
    r0 = r5;
    r0 = __h18_call_00354a44(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_00354d10; }
L_00354cfc:;
    r1 = r0;
    r0 = r9;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
L_00354d08:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_00354d10:;
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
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

// DECOMP_FUNC(0x0023aac0, 256)
extern "C" u32 __h18_lift_0023aac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023aac0");
extern "C" u32 __h18_lift_0023aac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr8(r0, r1);
    _cfg_wr8((r0 + 0x1u), r1);
    r3 = 0x6u;
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr8((r0 + 0x3u), r3);
    r12 = 0x7u;
    _cfg_wr8((r0 + 0x4u), r3);
    _cfg_wr8((r0 + 0x5u), r12);
    _cfg_wr8((r0 + 0x6u), r12);
    r2 = 0xffu;
    _cfg_wr8((r0 + 0x7u), r2);
    _cfg_wr8((r0 + 0x8u), r2);
    _cfg_wr8((r0 + 0x9u), r2);
    _cfg_wr8((r0 + 0xau), r2);
    _cfg_wr32((r0 + 0xcu), r0);
    _cfg_wr8((r0 + 0x10u), r1);
    _cfg_wr8((r0 + 0x11u), r3);
    _cfg_wr32((r0 + 0x14u), r0);
    r12 = 0x1u;
    s[0] = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
    s[1] = 0x3f800000u;
    _cfg_wr8((r0 + 0x19u), r12);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[1]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    _cfg_wr32((r0 + 0x2cu), r0);
    _cfg_wr8((r0 + 0x30u), r1);
    _cfg_wr8((r0 + 0x31u), r1);
    _cfg_wr8((r0 + 0x32u), r1);
    _cfg_wr32((r0 + 0x34u), r0);
    _cfg_wr8((r0 + 0x38u), r1);
    _cfg_wr8((r0 + 0x39u), r2);
    _cfg_wr8((r0 + 0x3cu), r12);
    _cfg_wr32((r0 + 0x40u), r1);
    _cfg_wr32((r0 + 0x44u), r2);
    _cfg_wr8((r0 + 0x48u), r1);
    _cfg_wr8((r0 + 0x49u), r1);
    _cfg_wr8((r0 + 0x4au), r1);
    r2 = 0xfu;
    _cfg_wr32((r0 + 0x4cu), r0);
    _cfg_wr8((r0 + 0x50u), r2);
    _cfg_wr8((r0 + 0x54u), r12);
    r3 = 0x4u;
    _cfg_wr8((r0 + 0x55u), r12);
    _cfg_wr8((r0 + 0x56u), r3);
    _cfg_wr32((r0 + 0x58u), r0);
    _cfg_wr8((r0 + 0x5cu), r12);
    _cfg_wr8((r0 + 0x5du), r12);
    _cfg_wr8((r0 + 0x5eu), r12);
    _cfg_wr32((r0 + 0x60u), r0);
    _cfg_wr32((r0 + 0x64u), s[0]);
    _cfg_wr8((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x6cu), s[0]);
    r1 = (r0) + (0x70u);
    r3 = 0x18u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r0 + 0x78u), r3);
    _cfg_wr32((r0 + 0x7cu), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ea258, 256)
extern "C" u32 __h18_lift_003ea258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea258");
extern "C" u32 __h18_lift_003ea258(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r0 = _cfg_rd16((r0 + 0x14u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r12 + 0x16u)); }
    if (Z) { goto L_003ea34c; }
    _cfg_wr16((r12 + 0x14u), r1);
    r2 = _cfg_rd32((r12 + 0x8u));
    r0 = 0xffffu;
    r2 = _cfg_rd32((r2 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ea348; }
L_003ea288:;
    r3 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { r3 = _cfg_rd16((r2 + 0x2u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r3, N, Z, C, V); }
    if (C && !Z) { goto L_003ea33c; }
    r3 = _cfg_rd16((r2 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ea2bc; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ea2d4; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003ea348; }
    goto L_003ea2e8;
L_003ea2bc:;
    r3 = _cfg_rd16(r2);
    r0 = _cfg_rd16((r2 + 0xcu));
    r1 = (r1) - (r3);
    r0 = (r0) + (r1);
    r0 = ((r0) & 0xFFFFu);
    goto L_003ea348;
L_003ea2d4:;
    r0 = _cfg_rd16(r2);
    r0 = (r1) - (r0);
    r0 = (r2) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0xcu));
    goto L_003ea348;
L_003ea2e8:;
    { u32 _a = (r2 + 0xcu); u32 _wb = (r2 + 0xcu); r4 = _cfg_rd16(_a); r2 = _wb; }
    r3 = (r2) + (0x2u);
    r2 = (r2) + ((r4 << 2u));
    r2 = (r2) - (0x2u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (C && !Z) { goto L_003ea348; }
L_003ea300:;
    r4 = (r2) - (r3);
    r4 = _cfg_asr32(r4, 2u);
    r4 = (r4) + ((r4 >> 31u));
    r4 = _cfg_asr32(r4, 1u);
    r4 = (r3) + ((r4 << 2u));
    r5 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C && !Z) { r2 = (r4) - (0x4u); }
    if (!C) { r3 = (r4) + (0x4u); }
    if (!Z) { goto L_003ea330; }
    r0 = _cfg_rd16((r4 + 0x2u));
    goto L_003ea348;
L_003ea330:;
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C || Z) { goto L_003ea300; }
    goto L_003ea348;
L_003ea33c:;
    r2 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ea288; }
L_003ea348:;
    _cfg_wr16((r12 + 0x16u), r0);
L_003ea34c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9698, 256)
extern "C" u32 __h18_lift_003f9698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9698");
extern "C" u32 __h18_lift_003f9698(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd16(r0);
    r1 = (r0) + (0x8u);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r2 = (r3) + ((r3 << 1u));
    r2 = (r0) + ((r2 << 2u));
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f974c; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r2 - 0x4u));
    r1 = (r2) - (0x4u);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f974c; }
    r1 = (r3) - (0x1u);
    s[1] = r1;
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[1];
    s[1] = s[0];
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x8u);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f9730; }
L_003f9714:;
    s[1] = s[0];
    r1 = (r1) - (0xcu);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9714; }
    goto L_003f974c;
L_003f9730:;
    s[1] = s[0];
    r1 = (r1) + (0xcu);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9730; }
    r1 = (r1) - (0xcu);
L_003f974c:;
    r0 = (r2) - (0x4u);
    s[1] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { s[0] = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { goto L_003f9790; }
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[4] = 0x3f800000u;
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
L_003f9790:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9958, 256)
extern "C" u32 __h18_lift_003f9958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9958");
extern "C" u32 __h18_lift_003f9958(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_rd32((r0 + 0x8u));
    r12 = _cfg_rd16(r0);
    r1 = r0;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r3 = (r0) + (0x8u);
    r2 = (r0) + ((r12 << 4u));
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r0 = r3; }
    if (!Z && (N == V)) { goto L_003f9a0c; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r2 - 0x8u));
    r0 = (r2) - (0x8u);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9a0c; }
    r0 = (r12) - (0x1u);
    s[1] = r0;
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[1];
    s[1] = s[0];
    r0 = (r1) + ((r0 << 4u));
    r0 = (r0) + (0x8u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f99f0; }
L_003f99d4:;
    s[1] = s[0];
    r0 = (r0) - (0x10u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f99d4; }
    goto L_003f9a0c;
L_003f99f0:;
    s[1] = s[0];
    r0 = (r0) + (0x10u);
    s[2] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f99f0; }
    r0 = (r0) - (0x10u);
L_003f9a0c:;
    r1 = (r2) - (0x8u);
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { s[0] = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_003f9a50; }
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[4] = 0x3f800000u;
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[2] = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
L_003f9a50:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003db004, 260)
extern "C" u32 __h18_lift_003db004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db004");
extern "C" u32 __h18_lift_003db004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r10 = 0x400850u;
    sp = (sp) - (0x104u);
    r5 = 0x0u;
    r7 = r0;
    r9 = 0xffu;
    r8 = r5;
    r11 = (sp) + (0x80u);
L_003db024:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r4 = (r4) + (0x2c00u);
    r4 = (r4) + (0xdcu);
    r0 = (r4) + (0x8u);
    _cfg_wr8(r4, r9);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db05c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
L_003db05c:;
    r1 = 0x80u;
    r0 = sp;
    _cfg_wr8((r4 + 0x88u), r8);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = (r10) + ((r5 << 5u));
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r6 = sp;
    r0 = r6;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003db0e8; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003db0e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003db024; }
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003dbc68, 260)
extern "C" u32 __h18_lift_003dbc68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dbc68");
extern "C" u32 __h18_lift_003dbc68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r10 = 0x400810u;
    sp = (sp) - (0x104u);
    r5 = 0x0u;
    r7 = r0;
    r9 = 0xffu;
    r8 = r5;
    r11 = (sp) + (0x80u);
L_003dbc88:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r4 = (r4) + (0x2800u);
    r4 = (r4) + (0x3c4u);
    r0 = (r4) + (0x8u);
    _cfg_wr8(r4, r9);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbcc0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
L_003dbcc0:;
    r1 = 0x80u;
    r0 = sp;
    _cfg_wr8((r4 + 0x88u), r8);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = (r10) + ((r5 << 5u));
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r6 = sp;
    r0 = r6;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003dbd4c; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dbd4c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003dbc88; }
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003bd400, 264)
extern "C" u32 __h18_lift_003bd400(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bd400");
extern "C" u32 __h18_lift_003bd400(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x28u);
    s[16] = 0x3f800000u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = r4;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r2 = _cfg_rd16s((sp + 0x8u));
    r7 = _cfg_rd16((sp + 0x6u));
    r0 = (r2) - (0x3u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C || Z) { s[0] = s[16]; }
    if (!C || Z) { goto L_003bd4f4; }
    r3 = (~(0x0u));
    r1 = r7;
    r0 = r8;
    r0 = __h18_call_002462a0(r0, r1, r2, r3);
    r4 = ((r0) & 0xFFFFu);
    _cfg_logic_f((r0) & (0x60000u), N, Z);
    if (Z) { goto L_003bd480; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x64u; }
L_003bd480:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r2 = r0;
    r1 = sp;
    r0 = r7;
    r0 = __h18_call_0022ac9c(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = (r0) & (0xffu);
    r0 = r2;
    r0 = __h18_call_0022abcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bd4d4; }
    (void)_cfg_sub_f(r4, 0x64u, N, Z, C, V);
    if (N == V) { goto L_003bd4d4; }
    r6 = (r6) + (0x4800u);
    r6 = (r6) + (0xb8u);
    r0 = 0x1u;
    r4 = 0x64u;
    _cfg_wr32(r6, r0);
L_003bd4d4:;
    s[0] = r4;
    s[1] = 0x3c23d70au;
    r1 = r7;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_003bdc10(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_003bd4f4:;
    sp = (sp) + (0x28u);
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

// DECOMP_FUNC(0x0035eccc, 264)
extern "C" u32 __h18_lift_0035eccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035eccc");
extern "C" u32 __h18_lift_0035eccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_0035edc8; }
    r1 = _cfg_rd16(r0);
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x24eau; }
    if (!Z) { r4 = (r12) | (_cfg_asr32(r12, 3u)); }
    if (Z) { goto L_0035edc4; }
L_0035ecf8:;
    r1 = ((r1) & 0xFFFFu);
    r3 = (r1) - (0x30u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0xf000u); }
    if (C && !Z) { r3 = (r3) - (0xf10u); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    r3 = (r1) - (0x2000u);
    r3 = (r3) - (0x70u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0x2080u); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    r3 = (r1) - (0x2000u);
    r3 = (r3) - (0x160u);
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0x2000u); }
    if (C && !Z) { r3 = (r3) - (0x170u); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    r3 = (r1) - (0x2000u);
    r3 = (r3) - (0x460u);
    (void)_cfg_sub_f(r3, 0x13u, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0x2400u); }
    if (C && !Z) { r3 = (r3) - (0x74u); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0x13u, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    r3 = (r1) - (0x2400u);
    r3 = (r3) - (0x88u);
    (void)_cfg_sub_f(r3, 0x13u, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0x2700u); }
    if (C && !Z) { r3 = (r3) - (0x76u); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    r3 = (r1) - (0x2780u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (C && !Z) { r3 = (r1) - (0x2700u); }
    if (C && !Z) { r3 = (r3) - (0x8au); }
    if (C && !Z) { (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V); }
    if (!C || Z) { goto L_0035edb4; }
    (void)_cfg_sub_f(r1, 0xb2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V); }
    if (Z) { goto L_0035edb4; }
    (void)_cfg_sub_f(r1, 0xb9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, r12, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, r4, N, Z, C, V); }
    if (!Z) { goto L_0035edb8; }
L_0035edb4:;
    r2 = (r2) + (0x1u);
L_0035edb8:;
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = (r0 + 0x2u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035ecf8; }
L_0035edc4:;
    r0 = r2;
L_0035edc8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ffc8c, 264)
extern "C" u32 __h18_lift_002ffc8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ffc8c");
extern "C" u32 __h18_lift_002ffc8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x1u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (((r5) & 0xFFu) >= 32u ? 0u : ((r7) << ((r5) & 31u))); }
    if (Z || (N != V)) { goto L_002ffd28; }
L_002ffcd0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002ffd14; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002ffd14; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_002ffd14; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (r6), N, Z);
    if (Z) { goto L_002ffd80; }
L_002ffd14:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ffcd0; }
L_002ffd28:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ffd6c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ffd6c; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & ((((r5 & 0xFFu) >= 32u) ? 0u : (r7 << (r5 & 31u)))), N, Z);
    if (Z) { goto L_002ffd80; }
L_002ffd6c:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002ffd80:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002107c4, 268)
extern "C" u32 __h18_lift_002107c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002107c4");
extern "C" u32 __h18_lift_002107c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    r8 = 0x1u;
    r0 = __h18_call_00126648(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_00210874; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_00210870; }
L_002107f0:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = (r4) + ((r4 << 2u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r7;
    r1 = _cfg_rd32(r5);
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00210860; }
    r1 = _cfg_rd32(r5);
    r0 = r7;
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00210860; }
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210840; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0xcu), r9);
L_00210840:;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00210854; }
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8u), r9);
L_00210854:;
    _cfg_wr32((r5 + 0x10u), r9);
    r5 = (r5 + 0x10u);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0xcu), r0);
L_00210860:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002107f0; }
L_00210870:;
    r0 = r8;
L_00210874:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r1 = 0x4729b8u;
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002108c4; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r1 + 0xcu), r0);
    _cfg_wr32((r1 + 0x10u), r0);
    _cfg_wr32((r1 + 0x14u), r0);
    _cfg_wr32((r1 + 0x18u), r0);
    _cfg_wr32((r1 + 0x1cu), r0);
    _cfg_wr32((r1 + 0x20u), r0);
    _cfg_wr32((r1 + 0x24u), r0);
    _cfg_wr32((r1 + 0x28u), r0);
    _cfg_wr32((r1 + 0x2cu), r0);
    _cfg_wr32((r1 + 0x30u), r0);
    _cfg_wr16((r1 + 0x34u), r0);
L_002108c4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1ea8, 268)
extern "C" u32 __h18_lift_002e1ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1ea8");
extern "C" u32 __h18_lift_002e1ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0xb0u);
    r5 = r1;
    _cfg_wr16((sp + 0x8u), r0);
    r0 = 0x433158u;
    r8 = 0x144968u;
    r4 = r2;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x368u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1ef0; }
    r2 = _cfg_rd32((r0 + 0x364u));
    r3 = 0xa8u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r8);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b48ddu)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e1f2c; }
L_002e1ef0:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xa8u;
    r1 = r7;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r8);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b48ddu)(r0, r1, r2, r3);
L_002e1f2c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1fa4; }
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r1 = (r4) - (0x1u); }
    if (!Z && (N == V)) { r4 = 0x8u; }
    if (Z || (N != V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002e1f88; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    r2 = (r5) - (0x2u);
    r1 = (r0) + (0x46u);
    if (!Z) { goto L_002e1f60; }
    r3 = _cfg_rd16((r1 + 0x2u));
    r1 = (r1 + 0x2u);
    _cfg_wr16((r2 + 0x2u), r3);
    r2 = (r2 + 0x2u);
L_002e1f60:;
    r12 = _cfg_rd16((r1 + 0x2u));
    r3 = (r4) - (0x1u);
    r3 = _cfg_asr32(r3, 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002e1f88; }
L_002e1f70:;
    r6 = _cfg_rd16((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    _cfg_wr16((r2 + 0x2u), r12);
    r12 = _cfg_rd16((r1 + 0x2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr16((r2 + 0x4u), r6);
    r2 = (r2 + 0x4u);
    if (!Z) { goto L_002e1f70; }
L_002e1f88:;
    r1 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N) { goto L_002e1fa0; }
    r0 = (r0) + ((r1 << 1u));
    r1 = (r5) + ((r1 << 1u));
    r0 = _cfg_rd16((r0 + 0x48u));
    _cfg_wr16(r1, r0);
L_002e1fa0:;
    r0 = 0x1u;
L_002e1fa4:;
    sp = (sp) + (0xb0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a420, 268)
extern "C" u32 __h18_lift_0035a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a420");
extern "C" u32 __h18_lift_0035a420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (~(0x1u));
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r12 = 0x1u;
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r1 = (r5) + ((r3 << 1u));
    r5 = (r4) + (r1);
    if (Z) { r1 = _cfg_rd16(r4); }
    if (Z) { (void)_cfg_sub_f(r1, 0x2eu, N, Z, C, V); }
    if (!Z) { goto L_0035a454; }
    r1 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r1, 0x2eu, N, Z, C, V);
    if (Z) { r12 = 0x2u; }
L_0035a454:;
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!C || Z) { goto L_0035a4fc; }
    r1 = (r4) - (0x2u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r3 = 0x0u;
    if (!C) { goto L_0035a4e0; }
L_0035a46c:;
    r6 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r6, 0x2fu, N, Z, C, V);
    if (!Z) { goto L_0035a4d0; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035a48c; }
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035a49c; }
    goto L_0035a4b0;
L_0035a48c:;
    r3 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r3, 0x2eu, N, Z, C, V);
    if (Z) { r12 = (r12) + (0x1u); }
    goto L_0035a4b0;
L_0035a49c:;
    r3 = _cfg_rd16((r1 + 0x2u));
    (void)_cfg_sub_f(r3, 0x2eu, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r1 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r3, 0x2eu, N, Z, C, V); }
    if (Z) { r12 = (r12) + (0x2u); }
L_0035a4b0:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a4f0; }
L_0035a4b8:;
    { u32 _a = (r1 - 0x2u); u32 _wb = (r1 - 0x2u); r3 = _cfg_rd16(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x2fu, N, Z, C, V);
    if (Z) { goto L_0035a4b8; }
    r5 = r1;
    r3 = 0x0u;
    r12 = (r12) - (0x1u);
L_0035a4d0:;
    r1 = (r1) - (0x2u);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (!C || Z) { goto L_0035a46c; }
L_0035a4e0:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0e046c9u; }
    if (!Z) { goto L_0035a520; }
    goto L_0035a4f4;
L_0035a4f0:;
    r4 = (r1) + (0x2u);
L_0035a4f4:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { r4 = (r2) + (0x2u); }
L_0035a4fc:;
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (C) { r1 = 0x0u; }
    if (C) { { u32 _b = r0; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r2); } }
    if (C) { goto L_0035a51c; }
    r1 = (r5) - (r4);
    r2 = 0x1u;
    r1 = (r2) + (_cfg_asr32(r1, 1u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
L_0035a51c:;
    r0 = 0x0u;
L_0035a520:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9a58, 272)
extern "C" u32 __h18_lift_003f9a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9a58");
extern "C" u32 __h18_lift_003f9a58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f89f8(r0, r1, r2, r3);
    r2 = _cfg_rd8(r0);
    s[1] = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16(r4);
    s[0] = r2;
    r1 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x10u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[5], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9ac8; }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) & (0xfu);
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + ((r1 << 8u));
    s[1] = r0;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f9ac8:;
    r2 = _cfg_rd8((r0 + 0x4u));
    r3 = _cfg_rd8((r0 + 0x2u));
    s[4] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[5]));
    s[0] = r2;
    r2 = _cfg_rd8((r0 + 0x1u));
    r12 = (r3) & (0xfu);
    r1 = (r0) + (0x4u);
    r2 = (r2) + ((r12 << 8u));
    s[3] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r12 = _cfg_rd8((r0 + 0x5u));
    r0 = _cfg_rd8s((r0 + 0x3u));
    r0 = (r0 << 4u);
    r0 = (r0) + ((r3 >> 4u));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[1] = r2;
    r2 = _cfg_rd8((r1 + 0x2u));
    s[0] = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd8s((r1 + 0x3u));
    r4 = (r2) & (0xfu);
    s[2] = s[0];
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r12 = (r12) + ((r4 << 8u));
    r1 = (r1 << 4u);
    r1 = (r1) + ((r2 >> 4u));
    s[6] = r1;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = r12;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = r0;
    s[3] = 0x3d000000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x002f73dc, 272)
extern "C" u32 __h18_lift_002f73dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f73dc");
extern "C" u32 __h18_lift_002f73dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r6 = 0x1u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f747c; }
L_002f7420:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002f7468; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002f7468; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_002f7468; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_002f74c4; }
L_002f7468:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f7420; }
L_002f747c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f74d8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f74d8; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_002f74d8; }
L_002f74c4:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002f74d8:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ff3b4, 272)
extern "C" u32 __h18_lift_002ff3b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ff3b4");
extern "C" u32 __h18_lift_002ff3b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r6 = 0x3u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_002ff454; }
L_002ff3f8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002ff440; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002ff440; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_002ff440; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_002ff49c; }
L_002ff440:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ff3f8; }
L_002ff454:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff4b0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ff4b0; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_002ff4b0; }
L_002ff49c:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002ff4b0:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ffb7c, 272)
extern "C" u32 __h18_lift_002ffb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ffb7c");
extern "C" u32 __h18_lift_002ffb7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    r6 = 0x4u;
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_002ffc1c; }
L_002ffbc0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002ffc08; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002ffc08; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_002ffc08; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (Z) { goto L_002ffc64; }
L_002ffc08:;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ffbc0; }
L_002ffc1c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ffc78; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ffc78; }
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r6, (r0 >> 10u), N, Z, C, V);
    if (!Z) { goto L_002ffc78; }
L_002ffc64:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002ffc78:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039ead4, 276)
extern "C" u32 __h18_lift_0039ead4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039ead4");
extern "C" u32 __h18_lift_0039ead4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r6 = r0;
    r1 = (sp) + (0x10u);
    r0 = (r0) + (0x164u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    r7 = (r6) + (0x5800u);
    r7 = (r7) + (0x288u);
    r5 = 0x0u;
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x49f91cu; }
    if (!Z && (N == V)) { r9 = 0xbu; }
    if (Z || (N != V)) { goto L_0039ebc4; }
L_0039eb2c:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r0 = (r6) + ((r0 << 2u));
    r4 = (r0) + (0xc00u);
    r4 = (r4) + (0x288u);
    r0 = _cfg_rd16((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r10 + 0x3e0u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0039ebb4; }
    r0 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_002be4dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x48u));
    r0 = (r0) & (0xffu);
    r0 = __h18_call_00246a98(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x3cu));
    s[1] = _cfg_rd32((sp + 0x14u));
    { u32 _a = (r4 + 0x40u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x4u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r9);
    }
    r0 = 0x9u;
    s[0] = _cfg_rd32((r4 + 0x38u));
    s[1] = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd16((r4 + 0x36u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
L_0039ebb4:;
    r0 = _cfg_rd32(r7);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039eb2c; }
L_0039ebc4:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = 0x3u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x003f9d60, 276)
extern "C" u32 __h18_lift_003f9d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9d60");
extern "C" u32 __h18_lift_003f9d60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_003f8b6c(r0, r1, r2, r3);
    r2 = _cfg_rd8(r0);
    s[1] = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd16(r4);
    s[0] = r2;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r4) + ((r1 << 1u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r1 = (r1) + (0xeu);
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[5], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { goto L_003f9dd0; }
    r1 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r1) + ((r0 << 8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003f9dd0:;
    r2 = _cfg_rd8((r0 + 0x6u));
    r3 = _cfg_rd8((r0 + 0x2u));
    s[4] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[5]));
    s[0] = r2;
    r2 = _cfg_rd8((r0 + 0x1u));
    s[6] = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) + (0x6u);
    r2 = (r2) + ((r3 << 8u));
    r3 = _cfg_rd8((r0 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r12 = _cfg_rd8((r1 + 0x4u));
    s[3] = 0x3d000000u;
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = r2;
    r2 = _cfg_rd8((r0 + 0x7u));
    r2 = (r2) + ((r3 << 8u));
    r3 = _cfg_rd8((r1 + 0x3u));
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[2] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[1] = r2;
    r2 = _cfg_rd8s((r0 + 0x5u));
    r0 = _cfg_rd8((r0 + 0x4u));
    r1 = (r2 << 4u);
    r2 = (r12 << 4u);
    r0 = (r1) + ((r0 >> 4u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    s[7] = r0;
    r1 = (r3) + ((r2 << 4u));
    s[8] = r1;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    r0 = __h18_call_00225704(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x003e6d48, 280)
extern "C" u32 __h18_lift_003e6d48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_003e6d48");
extern "C" u32 __h18_lift_003e6d48(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0xcu);
    r0 = r1;
    r1 = (sp) + (0x20u);
    r4 = (r12) + (0x100u);
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd8((r12 + 0x180u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6e4c; }
    (void)_cfg_sub_f(r2, 0x64u, N, Z, C, V);
    if (!C) { goto L_003e6e4c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = r0; }
    if (Z) { goto L_003e6ddc; }
    r1 = r3;
    r3 = _cfg_rd8s((r4 + 0x81u));
    r2 = 0x37b690u;
    lr = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    r3 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = r3;
    r0 = __h18_call_0037a750(r0, r1, r2, r3);
    r3 = 0x421860u;
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x54u), r2);
    r1 = (~(0x0u));
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x5cu), r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x58u), r2);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    r4 = r0;
    _cfg_wr32((r0 + 0x60u), r1);
    if (!Z) { r0 = (r4) + (0x54u); }
    if (!Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r5); _cfg_wr32(_b + 4u, r6); } }
L_003e6ddc:;
    r0 = _cfg_rd8((r4 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6e50; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6e04; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e6e1c; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (Z) { goto L_003e6e34; }
    goto L_003e6e4c;
L_003e6e04:;
    r1 = (~(0xfu));
    r0 = r4;
    r0 = __h18_call_0037a55c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e6e40;
L_003e6e1c:;
    r1 = (~(0x7u));
    r0 = r4;
    r0 = __h18_call_0037a55c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e6e40;
L_003e6e34:;
    r1 = 0x8u;
    r0 = r4;
    r0 = __h18_call_0037a55c(r0, r1, r2, r3);
L_003e6e40:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r4; }
    if (!Z) { goto L_003e6e50; }
L_003e6e4c:;
    r0 = 0x0u;
L_003e6e50:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f7168, 280)
extern "C" u32 __h18_lift_002f7168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f7168");
extern "C" u32 __h18_lift_002f7168(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r5 = 0x0u;
    r6 = r5;
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r4);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f720c; }
L_002f71ac:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002f71f4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002f71f4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_002f71f4; }
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16s((r0 + 0xb6u));
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r5 = (r5) + (r1);
    r6 = (r6) + (r0);
L_002f71f4:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f71ac; }
L_002f720c:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f7254; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002f7254; }
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16s((r0 + 0xb6u));
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r5 = (r5) + (r1);
    r6 = (r6) + (r0);
L_002f7254:;
    r0 = 0x64u;
    r1 = r5;
    r0 = (r6) * (r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c3a8, 284)
extern "C" u32 __h18_lift_0023c3a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c3a8");
extern "C" u32 __h18_lift_0023c3a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r6 = r0;
    r7 = r1;
    r8 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r10 = 0x1u;
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    r9 = r4;
L_0023c3d0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r6) + ((r0 << 3u));
    r5 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_0023c4a8; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023c4a8; }
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r5 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r1, r8, N, Z, C, V); }
    if (!Z) { goto L_0023c4a8; }
    s[0] = s[16];
    r1 = 0x0u;
    r0 = __h18_call_0023eb7c(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r10);
    r0 = _cfg_rd32((r5 + 0x24u));
    r0 = (r0) | (0x8u);
    _cfg_wr32((r5 + 0x24u), r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = _cfg_rd32(r0);
    r0 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 6u));
    r0 = (r2) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_0023c4a0; }
    r0 = _cfg_rd32((r0 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_0023c4a8; }
L_0023c480:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r9);
    goto L_0023c4a8;
L_0023c4a0:;
    _cfg_logic_f((r1) & (0x80000u), N, Z);
    if (Z) { goto L_0023c480; }
L_0023c4a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0023c3d0; }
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

// DECOMP_FUNC(0x002249c0, 288)
extern "C" u32 __h18_lift_002249c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002249c0");
extern "C" u32 __h18_lift_002249c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1; _cfg_logic_f(r5, N, Z);
    r6 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    if (Z) { goto L_00224ad0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002249e8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_00224ad0; }
L_002249e8:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r5) + ((r5 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r5 << 6u));
    r4 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_00224ad0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop */
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    /* nop */
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x50u));
    r0 = 0x0u;
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r0 = 0x1u; }
    _cfg_logic_f((r1) & (0x8000u), N, Z);
    if (!Z) { r0 = 0x1u; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { r1 = _cfg_rd8((r4 + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00224a64; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00224ac8; }
L_00224a64:;
    /* nop */
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    s[18] = _cfg_rd32((r0 + 0x4u));
    s[17] = _cfg_rd32((r0 + 0x8u));
    s[16] = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r5;
    r0 = __h18_call_0024d648(r0, r1, r2, r3);
    s[4] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[18]));
    r0 = 0x1u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[17]) * _cfg_f32(s[17])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = 0x40b33333u;
    s[0] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32(r6, s[0]);
L_00224ac8:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00224ad0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
