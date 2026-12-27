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

extern "C" u32 __h18_call_002adbe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adbe4"); // 0x002adbe4

extern "C" u32 __h18_call_003b0530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0530"); // 0x003b0530
extern "C" u32 __h18_call_0016e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e468"); // 0x0016e468
extern "C" u32 __h18_call_0016cac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cac4"); // 0x0016cac4
extern "C" u32 __h18_call_0016cadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cadc"); // 0x0016cadc
extern "C" u32 __h18_call_0016caf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016caf0"); // 0x0016caf0
extern "C" u32 __h18_call_0016cb04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb04"); // 0x0016cb04
extern "C" u32 __h18_call_0016cb18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb18"); // 0x0016cb18
extern "C" u32 __h18_call_0016cb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb2c"); // 0x0016cb2c
extern "C" u32 __h18_call_0016cb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb40"); // 0x0016cb40
extern "C" u32 __h18_call_0016cb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb58"); // 0x0016cb58
extern "C" u32 __h18_call_0016e47c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e47c"); // 0x0016e47c
extern "C" u32 __h18_call_00172658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172658"); // 0x00172658
extern "C" u32 __h18_call_001726c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001726c8"); // 0x001726c8
extern "C" u32 __h18_call_0017278c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017278c"); // 0x0017278c
extern "C" u32 __h18_call_00172814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172814"); // 0x00172814
extern "C" u32 __h18_call_00172674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172674"); // 0x00172674
extern "C" u32 __h18_call_001726fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001726fc"); // 0x001726fc
extern "C" u32 __h18_call_001727b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001727b0"); // 0x001727b0
extern "C" u32 __h18_call_0017284c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017284c"); // 0x0017284c
extern "C" u32 __h18_call_001728e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001728e8"); // 0x001728e8
extern "C" u32 __h18_call_00172938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172938"); // 0x00172938
extern "C" u32 __h18_call_001728fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001728fc"); // 0x001728fc
extern "C" u32 __h18_call_0017295c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017295c"); // 0x0017295c
extern "C" u32 __h18_call_00174a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a68"); // 0x00174a68
extern "C" u32 __h18_call_001730c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001730c4"); // 0x001730c4
extern "C" u32 __h18_call_001730dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001730dc"); // 0x001730dc
extern "C" u32 __h18_call_001730f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001730f0"); // 0x001730f0
extern "C" u32 __h18_call_00173104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173104"); // 0x00173104
extern "C" u32 __h18_call_00173118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173118"); // 0x00173118
extern "C" u32 __h18_call_0017312c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017312c"); // 0x0017312c
extern "C" u32 __h18_call_00173140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173140"); // 0x00173140
extern "C" u32 __h18_call_00173158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173158"); // 0x00173158
extern "C" u32 __h18_call_00174a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00174a7c"); // 0x00174a7c
extern "C" u32 __h18_call_00178c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178c58"); // 0x00178c58
extern "C" u32 __h18_call_00178cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178cc8"); // 0x00178cc8
extern "C" u32 __h18_call_00178d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178d8c"); // 0x00178d8c
extern "C" u32 __h18_call_00178e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178e14"); // 0x00178e14
extern "C" u32 __h18_call_00178c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178c74"); // 0x00178c74
extern "C" u32 __h18_call_00178cfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178cfc"); // 0x00178cfc
extern "C" u32 __h18_call_00178db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178db0"); // 0x00178db0
extern "C" u32 __h18_call_00178e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178e4c"); // 0x00178e4c
extern "C" u32 __h18_call_00178ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178ee8"); // 0x00178ee8
extern "C" u32 __h18_call_00178f38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178f38"); // 0x00178f38
extern "C" u32 __h18_call_00178efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178efc"); // 0x00178efc
extern "C" u32 __h18_call_00178f5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178f5c"); // 0x00178f5c
extern "C" u32 __h18_call_0017b068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b068"); // 0x0017b068
extern "C" u32 __h18_call_001796c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001796c4"); // 0x001796c4
extern "C" u32 __h18_call_001796dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001796dc"); // 0x001796dc
extern "C" u32 __h18_call_001796f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001796f0"); // 0x001796f0
extern "C" u32 __h18_call_00179704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179704"); // 0x00179704
extern "C" u32 __h18_call_00179718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179718"); // 0x00179718
extern "C" u32 __h18_call_0017972c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017972c"); // 0x0017972c
extern "C" u32 __h18_call_00179740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179740"); // 0x00179740
extern "C" u32 __h18_call_00179758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179758"); // 0x00179758
extern "C" u32 __h18_call_0017b07c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017b07c"); // 0x0017b07c
extern "C" u32 __h18_call_0017f258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f258"); // 0x0017f258
extern "C" u32 __h18_call_0017f2c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f2c8"); // 0x0017f2c8
extern "C" u32 __h18_call_0017f38c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f38c"); // 0x0017f38c
extern "C" u32 __h18_call_0017f414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f414"); // 0x0017f414
extern "C" u32 __h18_call_0017f274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f274"); // 0x0017f274
extern "C" u32 __h18_call_0017f2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f2fc"); // 0x0017f2fc
extern "C" u32 __h18_call_0017f3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f3b0"); // 0x0017f3b0
extern "C" u32 __h18_call_0017f44c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f44c"); // 0x0017f44c
extern "C" u32 __h18_call_0017f4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f4e8"); // 0x0017f4e8
extern "C" u32 __h18_call_0017f538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f538"); // 0x0017f538
extern "C" u32 __h18_call_0017f4fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f4fc"); // 0x0017f4fc
extern "C" u32 __h18_call_0017f55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f55c"); // 0x0017f55c
extern "C" u32 __h18_call_001703a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001703a0"); // 0x001703a0
extern "C" u32 __h18_call_00170990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00170990"); // 0x00170990
extern "C" u32 __h18_call_001769a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001769a0"); // 0x001769a0
extern "C" u32 __h18_call_00176f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00176f90"); // 0x00176f90
extern "C" u32 __h18_call_0017cfa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017cfa0"); // 0x0017cfa0
extern "C" u32 __h18_call_0017d590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017d590"); // 0x0017d590
extern "C" u32 __h18_call_0016c88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c88c"); // 0x0016c88c
extern "C" u32 __h18_call_0016c8a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8a4"); // 0x0016c8a4
extern "C" u32 __h18_call_0016c8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8b8"); // 0x0016c8b8
extern "C" u32 __h18_call_0016c8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8cc"); // 0x0016c8cc
extern "C" u32 __h18_call_0016c8e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8e0"); // 0x0016c8e0
extern "C" u32 __h18_call_0016c8f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8f4"); // 0x0016c8f4
extern "C" u32 __h18_call_0016c908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c908"); // 0x0016c908
extern "C" u32 __h18_call_0016c920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c920"); // 0x0016c920
extern "C" u32 __h18_call_00172160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172160"); // 0x00172160
extern "C" u32 __h18_call_001721b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001721b4"); // 0x001721b4
extern "C" u32 __h18_call_0017226c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017226c"); // 0x0017226c
extern "C" u32 __h18_call_00172308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172308"); // 0x00172308
extern "C" u32 __h18_call_001723e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001723e8"); // 0x001723e8
extern "C" u32 __h18_call_0017246c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017246c"); // 0x0017246c
extern "C" u32 __h18_call_0017252c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017252c"); // 0x0017252c
extern "C" u32 __h18_call_001725a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001725a8"); // 0x001725a8
extern "C" u32 __h18_call_00172174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172174"); // 0x00172174
extern "C" u32 __h18_call_001721e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001721e4"); // 0x001721e4
extern "C" u32 __h18_call_00172294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172294"); // 0x00172294
extern "C" u32 __h18_call_00172344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172344"); // 0x00172344
extern "C" u32 __h18_call_00172408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172408"); // 0x00172408
extern "C" u32 __h18_call_001724a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001724a0"); // 0x001724a0
extern "C" u32 __h18_call_0017254c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017254c"); // 0x0017254c
extern "C" u32 __h18_call_001725d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001725d8"); // 0x001725d8
extern "C" u32 __h18_call_00172e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172e8c"); // 0x00172e8c
extern "C" u32 __h18_call_00172ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ea4"); // 0x00172ea4
extern "C" u32 __h18_call_00172eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172eb8"); // 0x00172eb8
extern "C" u32 __h18_call_00172ecc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ecc"); // 0x00172ecc
extern "C" u32 __h18_call_00172ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ee0"); // 0x00172ee0
extern "C" u32 __h18_call_00172ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172ef4"); // 0x00172ef4
extern "C" u32 __h18_call_00172f08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f08"); // 0x00172f08
extern "C" u32 __h18_call_00172f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f20"); // 0x00172f20
extern "C" u32 __h18_call_00178760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178760"); // 0x00178760
extern "C" u32 __h18_call_001787b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001787b4"); // 0x001787b4
extern "C" u32 __h18_call_0017886c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017886c"); // 0x0017886c
extern "C" u32 __h18_call_00178908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178908"); // 0x00178908
extern "C" u32 __h18_call_001789e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001789e8"); // 0x001789e8
extern "C" u32 __h18_call_00178a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178a6c"); // 0x00178a6c
extern "C" u32 __h18_call_00178b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178b2c"); // 0x00178b2c
extern "C" u32 __h18_call_00178ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178ba8"); // 0x00178ba8
extern "C" u32 __h18_call_00178774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178774"); // 0x00178774
extern "C" u32 __h18_call_001787e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001787e4"); // 0x001787e4
extern "C" u32 __h18_call_00178894(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178894"); // 0x00178894
extern "C" u32 __h18_call_00178944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178944"); // 0x00178944
extern "C" u32 __h18_call_00178a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178a08"); // 0x00178a08
extern "C" u32 __h18_call_00178aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178aa0"); // 0x00178aa0
extern "C" u32 __h18_call_00178b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178b4c"); // 0x00178b4c
extern "C" u32 __h18_call_00178bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00178bd8"); // 0x00178bd8
extern "C" u32 __h18_call_0017948c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017948c"); // 0x0017948c
extern "C" u32 __h18_call_001794a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794a4"); // 0x001794a4
extern "C" u32 __h18_call_001794b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794b8"); // 0x001794b8
extern "C" u32 __h18_call_001794cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794cc"); // 0x001794cc
extern "C" u32 __h18_call_001794e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794e0"); // 0x001794e0
extern "C" u32 __h18_call_001794f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001794f4"); // 0x001794f4
extern "C" u32 __h18_call_00179508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179508"); // 0x00179508
extern "C" u32 __h18_call_00179520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179520"); // 0x00179520
extern "C" u32 __h18_call_0017ed60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ed60"); // 0x0017ed60
extern "C" u32 __h18_call_0017edb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017edb4"); // 0x0017edb4
extern "C" u32 __h18_call_0017ee6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ee6c"); // 0x0017ee6c
extern "C" u32 __h18_call_0017ef08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ef08"); // 0x0017ef08
extern "C" u32 __h18_call_0017efe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017efe8"); // 0x0017efe8
extern "C" u32 __h18_call_0017f06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f06c"); // 0x0017f06c
extern "C" u32 __h18_call_0017f12c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f12c"); // 0x0017f12c
extern "C" u32 __h18_call_0017f1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f1a8"); // 0x0017f1a8
extern "C" u32 __h18_call_0017ed74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ed74"); // 0x0017ed74
extern "C" u32 __h18_call_0017ede4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ede4"); // 0x0017ede4
extern "C" u32 __h18_call_0017ee94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ee94"); // 0x0017ee94
extern "C" u32 __h18_call_0017ef44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017ef44"); // 0x0017ef44
extern "C" u32 __h18_call_0017f008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f008"); // 0x0017f008
extern "C" u32 __h18_call_0017f0a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f0a0"); // 0x0017f0a0
extern "C" u32 __h18_call_0017f14c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f14c"); // 0x0017f14c
extern "C" u32 __h18_call_0017f1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017f1d8"); // 0x0017f1d8


extern "C" u32 __h18_call_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002572dc"); // 0x002572dc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008


extern "C" u32 __h18_call_0024c5dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5dc"); // 0x0024c5dc
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758


extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_0013b320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b320"); // 0x0013b320
extern "C" u32 __h18_call_001f7104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f7104"); // 0x001f7104
extern "C" u32 __h18_call_0024af9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024af9c"); // 0x0024af9c
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_003aadf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aadf8"); // 0x003aadf8
extern "C" u32 __h18_call_003ad0d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ad0d4"); // 0x003ad0d4
extern "C" u32 __h18_call_003ad5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ad5b0"); // 0x003ad5b0


extern "C" u32 __h18_call_0011fff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011fff8"); // 0x0011fff8
extern "C" u32 __h18_call_0013fe34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fe34"); // 0x0013fe34
extern "C" u32 __h18_call_001408ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001408ac"); // 0x001408ac
extern "C" u32 __h18_call_0014bd7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014bd7c"); // 0x0014bd7c
extern "C" u32 __h18_call_001a1000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a1000"); // 0x001a1000
extern "C" u32 __h18_call_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c5ec"); // 0x0024c5ec
extern "C" u32 __h18_call_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c60c"); // 0x0024c60c
extern "C" u32 __h18_call_00250368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250368"); // 0x00250368
extern "C" u32 __h18_call_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c"); // 0x0025036c
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_0028ca7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028ca7c"); // 0x0028ca7c
extern "C" u32 __h18_call_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc"); // 0x0028cabc
extern "C" u32 __h18_call_0028cba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028cba8"); // 0x0028cba8
extern "C" u32 __h18_call_002912f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002912f4"); // 0x002912f4
extern "C" u32 __h18_call_002abde8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002abde8"); // 0x002abde8
extern "C" u32 __h18_call_002abdf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdf4"); // 0x002abdf4
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002d16b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_002d16b8"); // 0x002d16b8
extern "C" u32 __h18_call_002e708c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e708c"); // 0x002e708c



extern "C" u32 __h18_call_0011b590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011b590"); // 0x0011b590
extern "C" u32 __h18_call_0011b6a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011b6a8"); // 0x0011b6a8
extern "C" u32 __h18_call_0011d020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d020"); // 0x0011d020
extern "C" u32 __h18_call_00123674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123674"); // 0x00123674
extern "C" u32 __h18_call_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc"); // 0x002358dc
extern "C" u32 __h18_call_002572dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002572dc"); // 0x002572dc
extern "C" u32 __h18_call_0025733c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025733c"); // 0x0025733c
extern "C" u32 __h18_call_00257390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00257390"); // 0x00257390
extern "C" u32 __h18_call_0025a318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a318"); // 0x0025a318
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00267fb0"); // 0x00267fb0
extern "C" u32 __h18_call_0026959c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026959c"); // 0x0026959c
extern "C" u32 __h18_call_00276170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276170"); // 0x00276170
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5058"); // 0x002a5058
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002abdb0"); // 0x002abdb0
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf2b4"); // 0x002bf2b4
extern "C" u32 __h18_call_002bf2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf2cc"); // 0x002bf2cc
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_002c36fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c36fc"); // 0x002c36fc
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c4320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c4320"); // 0x002c4320
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c58cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c58cc"); // 0x002c58cc
extern "C" u32 __h18_call_002c5918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c5918"); // 0x002c5918
extern "C" u32 __h18_call_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5948"); // 0x002c5948
extern "C" u32 __h18_call_002c6190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c6190"); // 0x002c6190
extern "C" u32 __h18_call_002c61b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c61b8"); // 0x002c61b8
extern "C" u32 __h18_call_002c61e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c61e8"); // 0x002c61e8
extern "C" u32 __h18_call_002c621c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c621c"); // 0x002c621c
extern "C" u32 __h18_call_002c6240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c6240"); // 0x002c6240
extern "C" u32 __h18_call_002c6264(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c6264"); // 0x002c6264
extern "C" u32 __h18_call_002c68bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c68bc"); // 0x002c68bc
extern "C" u32 __h18_call_002c7420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7420"); // 0x002c7420
extern "C" u32 __h18_call_002d5558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d5558"); // 0x002d5558
extern "C" u32 __h18_call_00380bb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380bb0"); // 0x00380bb0
extern "C" u32 __h18_call_00381324(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381324"); // 0x00381324
extern "C" u32 __h18_call_00381464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381464"); // 0x00381464


extern "C" u32 battle_func_002af854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af854
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 camp_func_0033504c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033504c
extern "C" u32 engine_func_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138f5c
extern "C" u32 engine_func_0015250c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015250c
extern "C" u32 engine_func_001a9db8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001a9db8
extern "C" u32 engine_func_002a4528(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a4528
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bac34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bac34
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_00360048(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00360048
extern "C" u32 func_00248c58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00248c58
extern "C" u32 func_002a0fc4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fc4
extern "C" u32 func_002b3378(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b3378
extern "C" u32 func_002b7354(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7354
extern "C" u32 func_002b737c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b737c
extern "C" u32 func_00376a90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00376a90
extern "C" u32 func_00376e8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00376e8c
extern "C" u32 script_vm_func_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7b50
extern "C" u32 ui_func_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dc58
extern "C" u32 ui_func_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dca0
extern "C" u32 ui_func_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dd20


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6d94
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 camp_func_001f5db4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f5db4
extern "C" u32 camp_func_00218ae4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00218ae4
extern "C" u32 camp_func_002983dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002983dc
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002dc47c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002dc47c
extern "C" u32 engine_func_0023a3dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a3dc
extern "C" u32 engine_func_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262bd4
extern "C" u32 engine_func_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262c1c
extern "C" u32 engine_func_002b5124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5124
extern "C" u32 engine_func_002b5148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5148
extern "C" u32 engine_func_002bb218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb218
extern "C" u32 func_00108244(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00108244
extern "C" u32 func_00108b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00108b00
extern "C" u32 func_00109614(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00109614
extern "C" u32 func_00245060(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245060
extern "C" u32 func_002c36ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c36ec
extern "C" u32 func_003520c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003520c4
extern "C" u32 func_0035218c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035218c
extern "C" u32 func_0035b044(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035b044
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 ui_func_00295208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295208
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 40 C: 100 fresh disjoint TODO functions, encoded byte-for-byte.

// DECOMP_FUNC(0x003f7270, 40)
extern "C" u32 func_003f7270(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420adcu);
    u32 t0 = func_002a0fc4(a0, a1, a2, a3);
    return engine_func_002a4528(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003f7324, 40)
extern "C" u32 func_003f7324(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420adcu);
    u32 t0 = func_002a0fc4(a0, a1, a2, a3);
    return engine_func_002a4528(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c14b8, 44)
extern "C" u32 __h18_lift_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14b8");
extern "C" u32 __h18_lift_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_0013b320(r0, r1, r2, r3);
    r1 = 0x2c14d8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bb648(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00309e64, 44)
extern "C" u32 script_vm_func_00309e64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = script_vm_func_002a7b50(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t3 = script_vm_func_002a7b50(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t5 = script_vm_func_002a7b50(t4, 0u, 0u, 0u);
    return engine_func_002c4360(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003408ec, 44)
extern "C" u32 __h18_lift_003408ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003408ec");
extern "C" u32 __h18_lift_003408ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x376b84u;
    r3 = 0x8u;
    r2 = 0x4u;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002c68bc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00380bb0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00347554, 44)
extern "C" u32 __h18_lift_00347554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00347554");
extern "C" u32 __h18_lift_00347554(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0x4u;
    r1 = 0x376b84u;
    r2 = r3;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002c68bc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00380bb0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c39f4, 48)
extern "C" u32 __h18_lift_002c39f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c39f4");
extern "C" u32 __h18_lift_002c39f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1c4u);
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1b8u), r0);
    _cfg_wr32((r4 + 0x1bcu), r0);
    _cfg_wr32((r4 + 0x1c0u), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002c3a24(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002c5918, 48)
extern "C" u32 __h18_lift_002c5918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c5918");
extern "C" u32 __h18_lift_002c5918(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r2 = _cfg_rd32((r1 + 0x14u));
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    _cfg_wr32((r1 + 0x14u), r0);
    if (Z) { goto L_002c5938; }
    r0 = 0x0u;
    _cfg_wr8((r1 + 0x1u), r0);
    return __h18_call_002c4320(r0, r1, r2, r3);
L_002c5938:;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x1u), r0);
    return __h18_call_002c4320(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c5948, 48)
extern "C" u32 __h18_lift_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5948");
extern "C" u32 __h18_lift_002c5948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    r2 = _cfg_rd32((r1 + 0x10u));
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    _cfg_wr32((r1 + 0x10u), r0);
    if (Z) { goto L_002c5968; }
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
    return __h18_call_002c36fc(r0, r1, r2, r3);
L_002c5968:;
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
    return __h18_call_002c36fc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c5a6c, 48)
extern "C" u32 script_vm_func_002c5a6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x44e0f8u));
    u32 t1 = func_00108244(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((0x44e0f8u + 0x1u)));
    u32 t3 = func_002c36ec(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((0x44e0f8u + 0x2u)));
    u32 t5 = func_00109614(t4, 0u, 0u, 0u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u8*>((0x44e0f8u + 0x3u)));
    return func_00108b00(t6, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c6c10, 48)
extern "C" u32 __h18_lift_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10");
extern "C" u32 __h18_lift_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u; _cfg_logic_f(r2, N, Z);
    r3 = _cfg_sub_f((r0 >> 2u), r1, N, Z, C, V);
    if (!C) { return __h18_call_002c6264(r0, r1, r2, r3); }
    r3 = _cfg_sub_f((r0 >> 5u), r1, N, Z, C, V);
    if (!C) { return __h18_call_002c6240(r0, r1, r2, r3); }
    r3 = _cfg_sub_f((r0 >> 8u), r1, N, Z, C, V);
    if (!C) { return __h18_call_002c621c(r0, r1, r2, r3); }
    r3 = _cfg_sub_f((r0 >> 12u), r1, N, Z, C, V);
    if (!C) { return __h18_call_002c61e8(r0, r1, r2, r3); }
    r3 = _cfg_sub_f((r0 >> 16u), r1, N, Z, C, V);
    if (!C) { return __h18_call_002c61b8(r0, r1, r2, r3); }
    return __h18_call_002c6190(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002db938, 48)
extern "C" u32 ui_func_002db938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    if (t1 != 0x0u) {
        u32 t2 = ui_func_00295208(t1, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((t0 + 0x34u)) = static_cast<u32>(0x0u);
    }
    return engine_func_002c4360(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002e42f8, 48)
extern "C" u32 camp_func_002e42f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x800u);
    u32 t1 = (t0 + 0x16cu);
    u32 t2 = camp_func_002bdac0(t1, 0xdu, 0x0u, a3);
    return camp_func_002983dc(a0, 0xeu, 0x1u, 0u);
}

// DECOMP_FUNC(0x00351e68, 48)
extern "C" u32 func_00351e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x44e348u));
    if (t0 != 0x0u) {
        u32 t1 = func_0035b044(t0, a1, a2, a3);
        *reinterpret_cast<u8*>(0x44e348u) = static_cast<u8>(0x0u);
        u32 t2 = engine_func_0023a3dc(0x0u, 0u, 0u, 0u);
    }
    return func_003520c4(t0, a1, a2, a3);
}

// DECOMP_FUNC(0x00351eb0, 48)
extern "C" u32 func_00351eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x44e348u));
    if (t0 != 0x0u) {
        u32 t1 = func_0035b044(t0, a1, a2, a3);
        *reinterpret_cast<u8*>(0x44e348u) = static_cast<u8>(0x0u);
        u32 t2 = engine_func_0023a3dc(0x0u, 0u, 0u, 0u);
    }
    return func_0035218c(t0, a1, a2, a3);
}

// DECOMP_FUNC(0x00376f84, 48)
extern "C" u32 func_00376f84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x421560u + 0x24u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421560u);
    *reinterpret_cast<u32*>((a0 + 0x58u)) = static_cast<u32>(t0);
    u32 t1 = func_00376e8c(a0, t0, a2, a3);
    return func_00376a90(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00379b70, 48)
extern "C" u32 __h18_lift_00379b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379b70");
extern "C" u32 __h18_lift_00379b70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr8((r4 + 0x98u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (!Z) { r0 = __h18_call_0014bd7c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0038146c, 48)
extern "C" u32 __h18_lift_0038146c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038146c");
extern "C" u32 __h18_lift_0038146c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x421d58u;
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    _cfg_wr32(r0, r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00381324(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_00381464(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ae25c, 48)
extern "C" u32 func_003ae25c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    *reinterpret_cast<u8*>((0x7e4bu + t0)) = static_cast<u8>(0x1u);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x3ec0u);
    return battle_func_002af854(t2, 0xdu, 0x0u, a3);
}

// DECOMP_FUNC(0x003f7298, 48)
extern "C" u32 engine_func_003f7298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = (t0 + 0x58u);
    u32 t2 = engine_func_002c3aa8(t1, a1, a2, a3);
    u32 t3 = func_002b3378(t0, a1, 0u, 0u);
    return engine_func_002c3a24(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c7b84, 52)
extern "C" u32 __h18_lift_002c7b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7b84");
extern "C" u32 __h18_lift_002c7b84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x472718u;
    r1 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c7c90, 52)
extern "C" u32 __h18_lift_002c7c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c7c90");
extern "C" u32 __h18_lift_002c7c90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002d17b4, 52)
extern "C" u32 __h18_lift_002d17b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d17b4");
extern "C" u32 __h18_lift_002d17b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x472608u;
    r1 = ((r0 << 3u)) - (r0);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e8228, 52)
extern "C" u32 __h18_lift_002e8228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e8228");
extern "C" u32 __h18_lift_002e8228(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002f341c, 52)
extern "C" u32 __h18_lift_002f341c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f341c");
extern "C" u32 __h18_lift_002f341c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x140u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0025733c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x144u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00257390(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x13cu));
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00360320, 52)
extern "C" u32 func_00360320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (static_cast<s32>(a1) > static_cast<s32>(0x7fffu)) ? (0x7fffu) : (a1);
    u32 t1 = (static_cast<s32>(t0) < static_cast<s32>(0x0u)) ? (0x0u) : (t0);
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(t1);
    return engine_func_00360048(0x4e8568u, a0, t1, a3);
}

// DECOMP_FUNC(0x0038d408, 52)
extern "C" u32 func_0038d408(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421e98u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t1 = (t0 + 0x88u);
    u32 t2 = engine_func_002bac34(t1, 0x421e98u, a2, a3);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bc130, 52)
extern "C" u32 engine_func_003bc130(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x42066cu);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002c4360(t0, 0x42066cu, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t3 = engine_func_002c4360(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_001a9db8(t3, 0u, 0u, 0u);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031bcdc, 56)
extern "C" u32 battle_func_0031bcdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002b6e60(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x600u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x6u)));
    u32 t3 = battle_func_002b6e60(t1, 0u, 0u, 0u);
    u32 t4 = (t3 + 0x600u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const s16*>((t4 + 0x4u)));
    u32 t6 = battle_func_002b6d94(t5, t2, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x8u)));
    u32 t8 = (t7 << 0xau);
    u32 t9 = (t8 >> 0x1bu);
    return func_00245060(t9, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003af2e4, 56)
extern "C" u32 func_003af2e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    u32 t2 = camp_func_00218ae4(t1, a1, a2, a3);
    u32 t3 = (t0 + 0x2200u);
    u32 t4 = camp_func_001f5db4(t3, 0u, 0u, 0u);
    u32 t5 = (t0 + 0x2000u);
    u32 t6 = (t5 + 0x460u);
    return camp_func_002dc47c(t6, a1, 0u, 0u);
}

// DECOMP_FUNC(0x003f674c, 56)
extern "C" u32 __h18_lift_003f674c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003f674c");
extern "C" u32 __h18_lift_003f674c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = 0x40000cau;
    r0 = 0x0u;
    r0 = r0;
    r0 = 0x44e978u;
    { u32 _a = r0; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4d4674u;
    return __h18_call_002c3b00(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002dfe30, 60)
extern "C" u32 script_vm_func_002dfe30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbd0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return script_vm_func_002aeb2c(0xau, 0x25u, 0u, 0u);
}

// DECOMP_FUNC(0x002e12d0, 60)
extern "C" u32 __h18_lift_002e12d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e12d0");
extern "C" u32 __h18_lift_002e12d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002e30dc, 60)
extern "C" u32 camp_func_002e30dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    *reinterpret_cast<u8*>((0x1eb4u + t0)) = static_cast<u8>(0x1u);
    u32 t1 = (t0 + 0x274u);
    u32 t2 = camp_func_002bf030(t1, 0x7u, a2, a3);
    u32 t3 = (t0 + 0x300u);
    return camp_func_002bf030(t3, 0x8u, 0u, 0u);
}

// DECOMP_FUNC(0x0035607c, 64)
// DECOMP_FUNC(0x0035607c, 60)
extern "C" u32 __h18_lift_0035607c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035607c");
extern "C" u32 __h18_lift_0035607c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r6 = r2;
    r7 = r3;
    r0 = 0x1u;
    r0 = __h18_call_002adbe4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r12 = _cfg_rd32(r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003b0498, 64)
extern "C" u32 __h18_lift_003b0498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0498");
extern "C" u32 __h18_lift_003b0498(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r3 = (~(0x0u)); }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (Z) { goto L_003b051c; }
    r3 = _cfg_rd8(r1);
    r12 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r12 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x14u), r3);
    r3 = (~(0x0u));
    if (Z) { goto L_003b051c; }
    r12 = _cfg_rd8(r12);
    r4 = (r2) - (0x2u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    _cfg_wr32((r0 + 0x18u), r12);
    r12 = (r1) + (0x2u);
    if (!C) { goto L_003b0524; }
    r4 = _cfg_rd16(r12);
    r3 = 0xcu;
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x1cu), r4);
    r4 = _cfg_rd16((r12 + 0x2u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x20u), r4);
    r4 = _cfg_rd16((r12 + 0x4u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x24u), r4);
    r4 = _cfg_rd16((r12 + 0x6u));
    r4 = _cfg_rev16(r4);
    _cfg_wr32((r0 + 0x28u), r4);
    r4 = _cfg_rd8((r12 + 0x8u));
    _cfg_wr32((r0 + 0x2cu), r4);
    r12 = _cfg_rd8((r12 + 0x9u));
    _cfg_wr32((r0 + 0x30u), r12);
L_003b051c:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { return __h18_call_003b0530(r0, r1, r2, r3); }
L_003b0524:;
    r0 = r3;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016cb70, 68)
extern "C" u32 __h18_lift_0016cb70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb70");
extern "C" u32 __h18_lift_0016cb70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x16cb7cu) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16cb84u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16cb9cu) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016cac4(r0, r1, r2, r3); case 1u: return __h18_call_0016cadc(r0, r1, r2, r3); case 2u: return __h18_call_0016caf0(r0, r1, r2, r3); case 3u: return __h18_call_0016cb04(r0, r1, r2, r3); case 4u: return __h18_call_0016cb18(r0, r1, r2, r3); case 5u: return __h18_call_0016cb2c(r0, r1, r2, r3); case 8u: return __h18_call_0016cb40(r0, r1, r2, r3); case 9u: return __h18_call_0016cb58(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 26u)); }
    if (Z) { r0 = (r4) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r8); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x3u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 2u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x16cc1cu) - (0x2b0u);
    lr = (0x16cc20u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00172658(r0, r1, r2, r3); case 1u: return __h18_call_001726c8(r0, r1, r2, r3); case 2u: return __h18_call_0017278c(r0, r1, r2, r3); case 3u: return __h18_call_00172814(r0, r1, r2, r3); case 4u: return __h18_call_00172674(r0, r1, r2, r3); case 5u: return __h18_call_001726fc(r0, r1, r2, r3); case 6u: return __h18_call_001727b0(r0, r1, r2, r3); case 7u: return __h18_call_0017284c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x16cc5cu) - (0xb8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 1u));
    lr = (0x16cc78u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_001728e8(r0, r1, r2, r3); case 1u: return __h18_call_00172938(r0, r1, r2, r3); case 2u: return __h18_call_001728fc(r0, r1, r2, r3); case 3u: return __h18_call_0017295c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x200u);
    r1 = (r1) - ((r2 << 10u));
    r1 = (r1) + (0x200u);
    r3 = (0x16cc9cu) - (0xf8u);
    lr = (0x16cca0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_001728e8(r0, r1, r2, r3); case 1u: return __h18_call_00172938(r0, r1, r2, r3); case 2u: return __h18_call_001728fc(r0, r1, r2, r3); case 3u: return __h18_call_0017295c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173170, 68)
extern "C" u32 __h18_lift_00173170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173170");
extern "C" u32 __h18_lift_00173170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17317cu) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x173184u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x17319cu) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001730c4(r0, r1, r2, r3); case 1u: return __h18_call_001730dc(r0, r1, r2, r3); case 2u: return __h18_call_001730f0(r0, r1, r2, r3); case 3u: return __h18_call_00173104(r0, r1, r2, r3); case 4u: return __h18_call_00173118(r0, r1, r2, r3); case 5u: return __h18_call_0017312c(r0, r1, r2, r3); case 8u: return __h18_call_00173140(r0, r1, r2, r3); case 9u: return __h18_call_00173158(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 26u)); }
    if (Z) { r0 = (r4) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r8); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x3u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 2u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x17321cu) - (0x2b0u);
    lr = (0x173220u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00178c58(r0, r1, r2, r3); case 1u: return __h18_call_00178cc8(r0, r1, r2, r3); case 2u: return __h18_call_00178d8c(r0, r1, r2, r3); case 3u: return __h18_call_00178e14(r0, r1, r2, r3); case 4u: return __h18_call_00178c74(r0, r1, r2, r3); case 5u: return __h18_call_00178cfc(r0, r1, r2, r3); case 6u: return __h18_call_00178db0(r0, r1, r2, r3); case 7u: return __h18_call_00178e4c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x17325cu) - (0xb8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 1u));
    lr = (0x173278u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178ee8(r0, r1, r2, r3); case 1u: return __h18_call_00178f38(r0, r1, r2, r3); case 2u: return __h18_call_00178efc(r0, r1, r2, r3); case 3u: return __h18_call_00178f5c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x80u);
    r1 = (r1) - ((r2 << 8u));
    r1 = (r1) + (0x80u);
    r3 = (0x17329cu) - (0xf8u);
    lr = (0x1732a0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178ee8(r0, r1, r2, r3); case 1u: return __h18_call_00178f38(r0, r1, r2, r3); case 2u: return __h18_call_00178efc(r0, r1, r2, r3); case 3u: return __h18_call_00178f5c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179770, 68)
extern "C" u32 __h18_lift_00179770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179770");
extern "C" u32 __h18_lift_00179770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 28u);
    r5 = (0x17977cu) - (0xfcu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x179784u) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x17979cu) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_001796c4(r0, r1, r2, r3); case 1u: return __h18_call_001796dc(r0, r1, r2, r3); case 2u: return __h18_call_001796f0(r0, r1, r2, r3); case 3u: return __h18_call_00179704(r0, r1, r2, r3); case 4u: return __h18_call_00179718(r0, r1, r2, r3); case 5u: return __h18_call_0017972c(r0, r1, r2, r3); case 8u: return __h18_call_00179740(r0, r1, r2, r3); case 9u: return __h18_call_00179758(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 26u)); }
    if (Z) { r0 = (r4) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r8, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { _cfg_wr16(r0, r5); r0 = (r0 - r8); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x3u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 2u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x17981cu) - (0x2b0u);
    lr = (0x179820u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_0017f258(r0, r1, r2, r3); case 1u: return __h18_call_0017f2c8(r0, r1, r2, r3); case 2u: return __h18_call_0017f38c(r0, r1, r2, r3); case 3u: return __h18_call_0017f414(r0, r1, r2, r3); case 4u: return __h18_call_0017f274(r0, r1, r2, r3); case 5u: return __h18_call_0017f2fc(r0, r1, r2, r3); case 6u: return __h18_call_0017f3b0(r0, r1, r2, r3); case 7u: return __h18_call_0017f44c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x17985cu) - (0xb8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x1u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 1u));
    lr = (0x179878u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017f4e8(r0, r1, r2, r3); case 1u: return __h18_call_0017f538(r0, r1, r2, r3); case 2u: return __h18_call_0017f4fc(r0, r1, r2, r3); case 3u: return __h18_call_0017f55c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x100u);
    r1 = (r1) - ((r2 << 9u));
    r1 = (r1) + (0x100u);
    r3 = (0x17989cu) - (0xf8u);
    lr = (0x1798a0u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017f4e8(r0, r1, r2, r3); case 1u: return __h18_call_0017f538(r0, r1, r2, r3); case 2u: return __h18_call_0017f4fc(r0, r1, r2, r3); case 3u: return __h18_call_0017f55c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00192464, 68)
extern "C" u32 __h18_lift_00192464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00192464");
extern "C" u32 __h18_lift_00192464(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (0x19246cu) + (0x24u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = 0x448c58u;
    r2 = 0x0u;
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = (r1 + 0x4u);
    r0 = 0x38u;
    _cfg_wr32((r1 + 0x14u), r2);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r2;
    return __h18_call_002c5b04(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001dd828, 68)
extern "C" u32 script_vm_func_001dd828(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (0x986cu + 0x4u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x986cu + t0)));
    *reinterpret_cast<u32*>((t1 + t0)) = static_cast<u32>(t2);
    u32 t3 = (t0 + 0x9800u);
    u32 t4 = (t3 + 0x1eu);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t4 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t4 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u16*>((t4 + 0x10u)) = static_cast<u16>(0x0u);
    return camp_func_0033504c(t4, 0x0u, t2, a3);
}

// DECOMP_FUNC(0x002d1674, 68)
extern "C" u32 __h18_lift_002d1674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d1674");
extern "C" u32 __h18_lift_002d1674(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0024c5ec(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d1698; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
L_002d1698:;
    r0 = r4;
    r0 = __h18_call_0024c60c(r0, r1, r2, r3);
    r3 = _cfg_rd16((r4 + 0xcu));
    r2 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r0;
    r0 = r3;
    r0 = r0;
    return __h18_call_002d16b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002de3d8, 68)
extern "C" u32 __h18_lift_002de3d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002de3d8");
extern "C" u32 __h18_lift_002de3d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4cu));
    s[16] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002de404; }
    r0 = __h18_call_0026959c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = r4;
    r0 = __h18_call_002c7420(r0, r1, r2, r3);
L_002de404:;
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00267fb0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00315ccc, 68)
extern "C" u32 __h18_lift_00315ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00315ccc");
extern "C" u32 __h18_lift_00315ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r7 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(r7);
    r6 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00315d04; }
L_00315cec:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x30u);
    if (C && !Z) { goto L_00315cec; }
L_00315d04:;
    r0 = _cfg_rd32((r7 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00321a60, 68)
extern "C" u32 __h18_lift_00321a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00321a60");
extern "C" u32 __h18_lift_00321a60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r7 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(r7);
    r6 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00321a98; }
L_00321a80:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0x10u);
    if (C && !Z) { goto L_00321a80; }
L_00321a98:;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00324d6c, 68)
extern "C" u32 __h18_lift_00324d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00324d6c");
extern "C" u32 __h18_lift_00324d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_002c5948(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002c5918(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002c58cc(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00328108, 68)
extern "C" u32 __h18_lift_00328108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00328108");
extern "C" u32 __h18_lift_00328108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    { u32 _a = (r0 + 0x30u); u32 _wb = (r0 + 0x30u); r7 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = _cfg_rd32(r7);
    r6 = _cfg_rd32((r1 + 0x38u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00328140; }
L_00328128:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    r4 = (r4) + (0xcu);
    if (C && !Z) { goto L_00328128; }
L_00328140:;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00380aa4, 68)
extern "C" u32 __h18_lift_00380aa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380aa4");
extern "C" u32 __h18_lift_00380aa4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x184u));
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x30u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00381040, 68)
extern "C" u32 __h18_lift_00381040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00381040");
extern "C" u32 __h18_lift_00381040(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = r1;
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[2] = _cfg_rd32((r4 + 0x4u));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    r0 = s[1];
    if (Z) { r0 = (r0) + (0x1u); }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r1 = (r0) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c00b4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003946ac, 68)
extern "C" u32 __h18_lift_003946ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003946ac");
extern "C" u32 __h18_lift_003946ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = 0x1u;
    _cfg_wr8((r0 + 0x1au), r12);
    _cfg_wr16((r0 + 0x1cu), r1);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x1eu), r3);
    _cfg_wr32((r0 + 0x22u), r3);
    _cfg_wr32((r0 + 0x26u), r3);
    _cfg_wr32((r0 + 0x2au), r3);
    r4 = r2;
    _cfg_wr32((r0 + 0x2eu), r3);
    _cfg_wr32((r0 + 0x32u), r3);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x18u;
    r0 = (r0) + (0x1eu);
    return __h18_call_00262b60(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0011305c, 72)
extern "C" u32 __h18_lift_0011305c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011305c");
extern "C" u32 __h18_lift_0011305c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4c6290u;
    r0 = _cfg_rd32((r1 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    r2 = _cfg_rd8((r1 + 0x11u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { return r0; }
    r2 = 0x1u;
    _cfg_wr32((r1 + 0xa0u), r0);
    _cfg_wr8((r1 + 0x12u), r2);
    r3 = _cfg_rd32((r0 + 0x28u));
    r12 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (N == V) { return r0; }
    _cfg_wr8((r1 + 0x11u), r2);
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x300u, N, Z, C, V);
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0013ad64, 72)
extern "C" u32 __h18_lift_0013ad64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013ad64");
extern "C" u32 __h18_lift_0013ad64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x76u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0013ad98; }
    r1 = 0x1u;
    r0 = r4;
    _cfg_wr8((r4 + 0x76u), r1);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (r4) + (0x64u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c3628(r0, r1, r2, r3);
L_0013ad98:;
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr8((r4 + 0x76u), r1);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013fdec, 72)
extern "C" u32 __h18_lift_0013fdec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013fdec");
extern "C" u32 __h18_lift_0013fdec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x180u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013fe28; }
    r0 = _cfg_rd32((r4 + 0x110u));
    r5 = 0x0u;
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0013fe1c; }
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x110u), r5);
L_0013fe1c:;
    r0 = (r4) + (0x12cu);
    r0 = __h18_call_001408ac(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x180u), r5);
L_0013fe28:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_0013fe34(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00155a38, 72)
extern "C" u32 __h18_lift_00155a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00155a38");
extern "C" u32 __h18_lift_00155a38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (Z) { goto L_00155a74; }
L_00155a50:;
    r5 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155a68; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_00155a68:;
    r4 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00155a50; }
L_00155a74:;
    r0 = (r6) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (Z) { goto L_00155b2c; }
L_00155a98:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    r5 = r0;
    if (Z) { goto L_00155b08; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = (r1) | (r0); _cfg_logic_f(r2, N, Z);
    if (Z) { _cfg_wr32(r6, r7); }
    if (Z) { _cfg_wr32((r6 + 0x4u), r7); }
    if (Z) { goto L_00155ae0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x18u), r0); }
    if (Z) { _cfg_wr32((r0 + 0x14u), r7); }
    if (Z) { _cfg_wr32(r6, r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x14u), r1); }
    if (Z) { _cfg_wr32((r1 + 0x18u), r7); }
    if (Z) { _cfg_wr32((r6 + 0x4u), r1); }
L_00155ae0:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155b04; }
L_00155af0:;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00155af0; }
L_00155b04:;
    _cfg_wr32((r6 + 0x8u), r1);
L_00155b08:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00155a98; }
L_00155b2c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c0a24, 72)
extern "C" u32 __h18_lift_002c0a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0a24");
extern "C" u32 __h18_lift_002c0a24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = __h18_call_0028cba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_002c0a4c; }
    r0 = __h18_call_0028cabc(r0, r1, r2, r3);
    goto L_002c0a54;
L_002c0a4c:;
    /* nop/hint */
    r0 = __h18_call_0028ca7c(r0, r1, r2, r3);
L_002c0a54:;
    r5 = r0;
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = __h18_call_00269758(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_002c0a6c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0030f1ec, 72)
extern "C" u32 __h18_lift_0030f1ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030f1ec");
extern "C" u32 __h18_lift_0030f1ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002572dc(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x472718u;
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = _cfg_rd32((r5 + 0x3cu));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003338b4, 72)
extern "C" u32 __h18_lift_003338b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003338b4");
extern "C" u32 __h18_lift_003338b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003338e8; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003338e8; }
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00295e48(r0, r1, r2, r3);
L_003338e8:;
    r0 = _cfg_rd32(r4);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037ad18, 72)
extern "C" u32 __h18_lift_0037ad18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ad18");
extern "C" u32 __h18_lift_0037ad18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x184u));
    r2 = (r5) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x11u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037aeac, 72)
extern "C" u32 func_0037aeac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb218(a0, a1, a2, a3);
    u32 t1 = engine_func_002b5148(t0, 0x6u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x184u)));
    u32 t3 = (a0 + 0xf4u);
    *reinterpret_cast<u32*>((t1 + 0xcu)) = static_cast<u32>(t2);
    *reinterpret_cast<u8*>((t1 + 0x4u)) = static_cast<u8>(0x12u);
    *reinterpret_cast<u32*>((t1 + 0x10u)) = static_cast<u32>(t3);
    *reinterpret_cast<u8*>((t1 + 0x14u)) = static_cast<u8>(a1);
    return engine_func_002b5124(t0, t1, t3, 0u);
}

// DECOMP_FUNC(0x00380654, 72)
extern "C" u32 __h18_lift_00380654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380654");
extern "C" u32 __h18_lift_00380654(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x184u));
    r2 = (r5) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x26u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003807a4, 72)
extern "C" u32 func_003807a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb218(a0, a1, a2, a3);
    u32 t1 = engine_func_002b5148(t0, 0x6u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x184u)));
    u32 t3 = (a0 + 0xf4u);
    *reinterpret_cast<u32*>((t1 + 0xcu)) = static_cast<u32>(t2);
    *reinterpret_cast<u8*>((t1 + 0x4u)) = static_cast<u8>(0x27u);
    *reinterpret_cast<u32*>((t1 + 0x10u)) = static_cast<u32>(t3);
    *reinterpret_cast<u8*>((t1 + 0x14u)) = static_cast<u8>(a1);
    return engine_func_002b5124(t0, t1, t3, 0u);
}

// DECOMP_FUNC(0x00100b88, 76)
extern "C" s32 crt_func_00100b88(u16* dst, u32 count, const u16* fmt, ...) {
    struct WideBoundedCtx { u16* ptr; u16* end; };
    WideBoundedCtx ctx = { dst, (count != 0u) ? (dst + count - 1u) : dst };
    va_list ap;
    va_start(ap, fmt);
    using Vfn = u32 (*)(const u16*, WideBoundedCtx*, va_list, u32);
    using FlushFn = void (*)(u32, WideBoundedCtx*);
    // 0x00100ce6 & 0x00100d0c are Thumb helpers; set bit 0.
    u32 n = reinterpret_cast<Vfn>(0x00100ce7u)(fmt, &ctx, ap, 0x00100d0du);
    va_end(ap);
    if (count != 0u) {
        ++ctx.end;
        reinterpret_cast<FlushFn>(0x00100d0du)(0u, &ctx);
    }
    return (n < count) ? static_cast<s32>(n) : -1;
}

// DECOMP_FUNC(0x00193adc, 76)
extern "C" u32 __h18_lift_00193adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00193adc");
extern "C" u32 __h18_lift_00193adc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43e2a8u;
    r4 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x80u);
    r0 = r4;
    r0 = __h18_call_002912f4(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr8(r4, r0);
    _cfg_wr8((r4 + 0x1u), r0);
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x2u), r0);
    _cfg_wr8((r4 + 0x3u), r1);
    _cfg_wr8((r4 + 0x4u), r1);
    r0 = __h18_call_001a1000(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x80u;
    return __h18_call_002c4b30(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c0a7c, 76)
extern "C" u32 __h18_lift_002c0a7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0a7c");
extern "C" u32 __h18_lift_002c0a7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x24u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0aa8; }
    r1 = _cfg_rd32((r4 + 0x2cu));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_002c0aa8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r5);
L_002c0aa8:;
    r0 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0abc; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r5);
L_002c0abc:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037b024, 76)
extern "C" u32 __h18_lift_0037b024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b024");
extern "C" u32 __h18_lift_0037b024(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x7u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x184u));
    r2 = (r5) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x13u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016e3e8, 80)
extern "C" u32 __h18_lift_0016e3e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016e3e8");
extern "C" u32 __h18_lift_0016e3e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r10);
    _cfg_wr32(sp + 4u, r11);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = 0x0u;
    r6 = 0x0u;
    r7 = 0x0u;
    r8 = 0x0u;
    r9 = 0x0u;
    r10 = 0x0u;
    r11 = 0x0u;
    r12 = (r0) + (0x1b8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    r12 = (r0) + (0x178u);
    r0 = __h18_call_001703a0(r0, r1, r2, r3);
    r12 = (r12) - (r0);
    r4 = (0x16e42cu) + (0x2400u);
    r4 = (r4) + (0x23cu);
    (void)_cfg_sub_f(r12, 0x17cu, N, Z, C, V);
    if (Z || (N != V)) { return r4; }
    return __h18_call_00170990(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001749e8, 80)
extern "C" u32 __h18_lift_001749e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001749e8");
extern "C" u32 __h18_lift_001749e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r10);
    _cfg_wr32(sp + 4u, r11);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = 0x0u;
    r6 = 0x0u;
    r7 = 0x0u;
    r8 = 0x0u;
    r9 = 0x0u;
    r10 = 0x0u;
    r11 = 0x0u;
    r12 = (r0) + (0x1b8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    r12 = (r0) + (0x178u);
    r0 = __h18_call_001769a0(r0, r1, r2, r3);
    r12 = (r12) - (r0);
    r4 = (0x174a2cu) + (0x2400u);
    r4 = (r4) + (0x23cu);
    (void)_cfg_sub_f(r12, 0x17cu, N, Z, C, V);
    if (Z || (N != V)) { return r4; }
    return __h18_call_00176f90(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0017afe8, 80)
extern "C" u32 __h18_lift_0017afe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017afe8");
extern "C" u32 __h18_lift_0017afe8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r10);
    _cfg_wr32(sp + 4u, r11);
    _cfg_wr32(sp + 8u, r12);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r5 = 0x0u;
    r6 = 0x0u;
    r7 = 0x0u;
    r8 = 0x0u;
    r9 = 0x0u;
    r10 = 0x0u;
    r11 = 0x0u;
    r12 = (r0) + (0x1b8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r11);
    r12 = _b + 32u;
    }
    r12 = (r0) + (0x178u);
    r0 = __h18_call_0017cfa0(r0, r1, r2, r3);
    r12 = (r12) - (r0);
    r4 = (0x17b02cu) + (0x2400u);
    r4 = (r4) + (0x23cu);
    (void)_cfg_sub_f(r12, 0x17cu, N, Z, C, V);
    if (Z || (N != V)) { return r4; }
    return __h18_call_0017d590(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002d186c, 80)
extern "C" u32 __h18_lift_002d186c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d186c");
extern "C" u32 __h18_lift_002d186c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_001f7104(r0, r1, r2, r3); }
    r5 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d18a4; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0024af9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = __h18_call_0024af9c(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_002d18a4:;
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002fe108, 80)
extern "C" u32 __h18_lift_002fe108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002fe108");
extern "C" u32 __h18_lift_002fe108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x1cu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fe130; }
    r0 = 0x0u;
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x1cu), r5);
L_002fe130:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fe144; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r5);
L_002fe144:;
    /* nop */
    r0 = __h18_call_002a5058(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00309578, 80)
extern "C" u32 func_00309578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b737c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    *reinterpret_cast<u32*>((t1 + (t2 << 0x2u))) = static_cast<u32>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0xf0104u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t6 = (t5 + 0x2u);
    *reinterpret_cast<u32*>(0x4729e4u) = static_cast<u32>(t6);
    return func_002b7354(0x4729e4u, t6, 0xf0104u, t3);
}

// DECOMP_FUNC(0x00309720, 80)
extern "C" u32 func_00309720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b737c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    *reinterpret_cast<u32*>((t1 + (t2 << 0x2u))) = static_cast<u32>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0x10040u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t6 = (t5 + 0x2u);
    *reinterpret_cast<u32*>(0x4729e4u) = static_cast<u32>(t6);
    return func_002b7354(0x4729e4u, t6, 0x10040u, t3);
}

// DECOMP_FUNC(0x003099d4, 80)
extern "C" u32 func_003099d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b737c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    *reinterpret_cast<u32*>((t1 + (t2 << 0x2u))) = static_cast<u32>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0xf0106u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t6 = (t5 + 0x2u);
    *reinterpret_cast<u32*>(0x4729e4u) = static_cast<u32>(t6);
    return func_002b7354(0x4729e4u, t6, 0xf0106u, t3);
}

// DECOMP_FUNC(0x0034dacc, 80)
extern "C" u32 ui_func_0034dacc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + (a1 << 0x2u));
    u32 t1 = (t0 + (a1 << 0x6u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x1e98u + t2)));
    u32 t4 = (t3 + (t1 << 0x2u));
    u32 t5 = ui_func_0027dd20(t2, t4, t1, a3);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const s16*>((t4 + 0x62u)));
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t8 = ui_func_0027dca0(t7, t6, 0u, 0u);
    u32 t9 = (t8 + (t5 << 0x2u));
    u32 t10 = static_cast<u32>(*reinterpret_cast<const u32*>((t9 + 0xcu)));
    u32 t11 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    return ui_func_0027dc58(t11, t10, 0u, 0u);
}

// DECOMP_FUNC(0x003557e0, 80)
extern "C" u32 __h18_lift_003557e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003557e0");
extern "C" u32 __h18_lift_003557e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = (r0) + (0xb8u);
    r4 = (r0) + (0xe8u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00355bac, 80)
extern "C" u32 __h18_lift_00355bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00355bac");
extern "C" u32 __h18_lift_00355bac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = (r0) + (0xf4u);
    r4 = (r0) + (0x124u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0035627c, 80)
extern "C" u32 __h18_lift_0035627c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035627c");
extern "C" u32 __h18_lift_0035627c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x34u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = 0x4d431cu;
    r4 = (r6) + (0x30u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0037b070, 80)
extern "C" u32 __h18_lift_0037b070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b070");
extern "C" u32 __h18_lift_0037b070(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r8 = r3;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x8u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x184u));
    r2 = (r5) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0xdu;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003a7470, 80)
extern "C" u32 __h18_lift_003a7470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a7470");
extern "C" u32 __h18_lift_003a7470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x590u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7498; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x590u), r0);
L_003a7498:;
    r0 = (r4) + (0x96u);
    r0 = __h18_call_003aadf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003c3164, 80)
extern "C" u32 __h18_lift_003c3164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c3164");
extern "C" u32 __h18_lift_003c3164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4221e4u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd16s((r0 + 0x5au));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c319c; }
L_003c3184:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x5au));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003c3184; }
L_003c319c:;
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x5au), r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b2520(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00130e18, 84)
extern "C" u32 __h18_lift_00130e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130e18");
extern "C" u32 __h18_lift_00130e18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x1c4u);
    r6 = r1;
    r7 = r2;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x1f6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00130e60; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1c0u), r0);
    r4 = (r4) + (0x1b8u);
    r0 = r5;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00130e60:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0016c938, 84)
extern "C" u32 __h18_lift_0016c938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c938");
extern "C" u32 __h18_lift_0016c938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x16c944u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x16c94cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0016e468(r0, r1, r2, r3); }
    r6 = (0x16c964u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0016c88c(r0, r1, r2, r3); case 1u: return __h18_call_0016c8a4(r0, r1, r2, r3); case 2u: return __h18_call_0016c8b8(r0, r1, r2, r3); case 3u: return __h18_call_0016c8cc(r0, r1, r2, r3); case 4u: return __h18_call_0016c8e0(r0, r1, r2, r3); case 5u: return __h18_call_0016c8f4(r0, r1, r2, r3); case 8u: return __h18_call_0016c908(r0, r1, r2, r3); case 9u: return __h18_call_0016c920(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_ror32(r12, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { r5 = (r0) & ((r0 >> 28u)); }
    if (Z) { r5 = (r0) & ((r8 >> 29u)); }
    if (Z) { r5 = (r0) & ((r8 << 26u)); }
    if (Z) { r0 = (r0) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 28u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 29u)); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0016e47c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x16c9f4u) - (0x2f0u);
    lr = (0x16c9f8u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00172160(r0, r1, r2, r3); case 1u: return __h18_call_001721b4(r0, r1, r2, r3); case 2u: return __h18_call_0017226c(r0, r1, r2, r3); case 3u: return __h18_call_00172308(r0, r1, r2, r3); case 4u: return __h18_call_001723e8(r0, r1, r2, r3); case 5u: return __h18_call_0017246c(r0, r1, r2, r3); case 6u: return __h18_call_0017252c(r0, r1, r2, r3); case 7u: return __h18_call_001725a8(r0, r1, r2, r3); case 8u: return __h18_call_00172174(r0, r1, r2, r3); case 9u: return __h18_call_001721e4(r0, r1, r2, r3); case 10u: return __h18_call_00172294(r0, r1, r2, r3); case 11u: return __h18_call_00172344(r0, r1, r2, r3); case 12u: return __h18_call_00172408(r0, r1, r2, r3); case 13u: return __h18_call_001724a0(r0, r1, r2, r3); case 14u: return __h18_call_0017254c(r0, r1, r2, r3); case 15u: return __h18_call_001725d8(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 10u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x16ca34u) - (0xc8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x3u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 2u));
    lr = (0x16ca50u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00172658(r0, r1, r2, r3); case 1u: return __h18_call_001726c8(r0, r1, r2, r3); case 2u: return __h18_call_0017278c(r0, r1, r2, r3); case 3u: return __h18_call_00172814(r0, r1, r2, r3); case 4u: return __h18_call_00172674(r0, r1, r2, r3); case 5u: return __h18_call_001726fc(r0, r1, r2, r3); case 6u: return __h18_call_001727b0(r0, r1, r2, r3); case 7u: return __h18_call_0017284c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x200u);
    r1 = (r1) - ((r2 << 10u));
    r1 = (r1) + (0x200u);
    r3 = (0x16ca74u) - (0x108u);
    lr = (0x16ca78u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00172658(r0, r1, r2, r3); case 1u: return __h18_call_001726c8(r0, r1, r2, r3); case 2u: return __h18_call_0017278c(r0, r1, r2, r3); case 3u: return __h18_call_00172814(r0, r1, r2, r3); case 4u: return __h18_call_00172674(r0, r1, r2, r3); case 5u: return __h18_call_001726fc(r0, r1, r2, r3); case 6u: return __h18_call_001727b0(r0, r1, r2, r3); case 7u: return __h18_call_0017284c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00172f38, 84)
extern "C" u32 __h18_lift_00172f38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f38");
extern "C" u32 __h18_lift_00172f38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x172f44u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x172f4cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_00174a68(r0, r1, r2, r3); }
    r6 = (0x172f64u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_00172e8c(r0, r1, r2, r3); case 1u: return __h18_call_00172ea4(r0, r1, r2, r3); case 2u: return __h18_call_00172eb8(r0, r1, r2, r3); case 3u: return __h18_call_00172ecc(r0, r1, r2, r3); case 4u: return __h18_call_00172ee0(r0, r1, r2, r3); case 5u: return __h18_call_00172ef4(r0, r1, r2, r3); case 8u: return __h18_call_00172f08(r0, r1, r2, r3); case 9u: return __h18_call_00172f20(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_ror32(r12, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { r5 = (r0) & ((r0 >> 28u)); }
    if (Z) { r5 = (r0) & ((r8 >> 29u)); }
    if (Z) { r5 = (r0) & ((r8 << 26u)); }
    if (Z) { r0 = (r0) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 28u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 29u)); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_00174a7c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x172ff4u) - (0x2f0u);
    lr = (0x172ff8u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_00178760(r0, r1, r2, r3); case 1u: return __h18_call_001787b4(r0, r1, r2, r3); case 2u: return __h18_call_0017886c(r0, r1, r2, r3); case 3u: return __h18_call_00178908(r0, r1, r2, r3); case 4u: return __h18_call_001789e8(r0, r1, r2, r3); case 5u: return __h18_call_00178a6c(r0, r1, r2, r3); case 6u: return __h18_call_00178b2c(r0, r1, r2, r3); case 7u: return __h18_call_00178ba8(r0, r1, r2, r3); case 8u: return __h18_call_00178774(r0, r1, r2, r3); case 9u: return __h18_call_001787e4(r0, r1, r2, r3); case 10u: return __h18_call_00178894(r0, r1, r2, r3); case 11u: return __h18_call_00178944(r0, r1, r2, r3); case 12u: return __h18_call_00178a08(r0, r1, r2, r3); case 13u: return __h18_call_00178aa0(r0, r1, r2, r3); case 14u: return __h18_call_00178b4c(r0, r1, r2, r3); case 15u: return __h18_call_00178bd8(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 8u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x173034u) - (0xc8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x3u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 2u));
    lr = (0x173050u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178c58(r0, r1, r2, r3); case 1u: return __h18_call_00178cc8(r0, r1, r2, r3); case 2u: return __h18_call_00178d8c(r0, r1, r2, r3); case 3u: return __h18_call_00178e14(r0, r1, r2, r3); case 4u: return __h18_call_00178c74(r0, r1, r2, r3); case 5u: return __h18_call_00178cfc(r0, r1, r2, r3); case 6u: return __h18_call_00178db0(r0, r1, r2, r3); case 7u: return __h18_call_00178e4c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x80u);
    r1 = (r1) - ((r2 << 8u));
    r1 = (r1) + (0x80u);
    r3 = (0x173074u) - (0x108u);
    lr = (0x173078u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_00178c58(r0, r1, r2, r3); case 1u: return __h18_call_00178cc8(r0, r1, r2, r3); case 2u: return __h18_call_00178d8c(r0, r1, r2, r3); case 3u: return __h18_call_00178e14(r0, r1, r2, r3); case 4u: return __h18_call_00178c74(r0, r1, r2, r3); case 5u: return __h18_call_00178cfc(r0, r1, r2, r3); case 6u: return __h18_call_00178db0(r0, r1, r2, r3); case 7u: return __h18_call_00178e4c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179538, 84)
extern "C" u32 __h18_lift_00179538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179538");
extern "C" u32 __h18_lift_00179538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r6 = (r3 >> 27u);
    r5 = (0x179544u) - (0x10cu);
    r5 = _cfg_rd8((r5 + r6));
    r6 = (0x17954cu) - (0xccu);
    r6 = _cfg_rd8((r6 + r5));
    r3 = (((r6) & 0xFFu) >= 32u ? 0u : ((r3) << ((r6) & 31u)));
    r2 = _cfg_sub_f(r2, r6, N, Z, C, V);
    r8 = lr;
    if (N != V) { r0 = __h18_call_0017b068(r0, r1, r2, r3); }
    r6 = (0x179564u) - (0x10cu);
    r5 = _cfg_rd32((r6 + (r5 << 2u)));
    lr = r8;
    switch (r5) { case 0u: return __h18_call_0017948c(r0, r1, r2, r3); case 1u: return __h18_call_001794a4(r0, r1, r2, r3); case 2u: return __h18_call_001794b8(r0, r1, r2, r3); case 3u: return __h18_call_001794cc(r0, r1, r2, r3); case 4u: return __h18_call_001794e0(r0, r1, r2, r3); case 5u: return __h18_call_001794f4(r0, r1, r2, r3); case 8u: return __h18_call_00179508(r0, r1, r2, r3); case 9u: return __h18_call_00179520(r0, r1, r2, r3); default: break; }
    if (Z) { r5 = (r0) & (_cfg_ror32(r12, 25u)); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r12, ((sp & 0xFFu) >= 32u ? 31u : (sp & 0xFFu)))); }
    if (Z) { r5 = (r0) & ((r0 >> 28u)); }
    if (Z) { r5 = (r0) & ((r8 >> 29u)); }
    if (Z) { r5 = (r0) & ((r8 << 26u)); }
    if (Z) { r0 = (r0) * (sp); }
    if (Z) { r5 = (r0) & (_cfg_asr32(r4, 28u)); }
    if (Z) { r5 = (r0) & (_cfg_ror32(r0, 29u)); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r11);
    _cfg_wr32(sp + 16u, r12);
    _cfg_wr32(sp + 20u, lr);
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r5 = r6;
    r0 = __h18_call_0017b07c(r0, r1, r2, r3);
    r9 = (r0) + (0x3bcu);
    { u32 _b = r9;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r5 = (r5) + (r7);
    r6 = (r6) + (r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r5) + ((r11 << 1u));
    r7 = (r7) & (0x7u);
    r8 = (r6) & (0x1u);
    r7 = (r7) + ((r8 << 3u));
    sp -= 16u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = _cfg_asr32(r6, 1u);
    r0 = (r0) + (r11);
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 1u));
    r1 = (r1) + (r11);
    r2 = _cfg_rd32((sp + 0x18u));
    r3 = (0x1795f4u) - (0x2f0u);
    lr = (0x1795f8u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r7 << 2u)));
    switch (r7) { case 0u: return __h18_call_0017ed60(r0, r1, r2, r3); case 1u: return __h18_call_0017edb4(r0, r1, r2, r3); case 2u: return __h18_call_0017ee6c(r0, r1, r2, r3); case 3u: return __h18_call_0017ef08(r0, r1, r2, r3); case 4u: return __h18_call_0017efe8(r0, r1, r2, r3); case 5u: return __h18_call_0017f06c(r0, r1, r2, r3); case 6u: return __h18_call_0017f12c(r0, r1, r2, r3); case 7u: return __h18_call_0017f1a8(r0, r1, r2, r3); case 8u: return __h18_call_0017ed74(r0, r1, r2, r3); case 9u: return __h18_call_0017ede4(r0, r1, r2, r3); case 10u: return __h18_call_0017ee94(r0, r1, r2, r3); case 11u: return __h18_call_0017ef44(r0, r1, r2, r3); case 12u: return __h18_call_0017f008(r0, r1, r2, r3); case 13u: return __h18_call_0017f0a0(r0, r1, r2, r3); case 14u: return __h18_call_0017f14c(r0, r1, r2, r3); case 15u: return __h18_call_0017f1d8(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x14u));
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = (r0) + (r2);
    r0 = _cfg_rd32((r0 + 0x24u));
    r8 = _cfg_asr32(r6, 2u);
    r0 = (r0) + ((r11 >> 1u));
    r0 = (r0) + ((r8 << 9u));
    r0 = (r0) + (_cfg_asr32(r5, 2u));
    r1 = (r1) + ((r11 >> 1u));
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r3 = (0x179634u) - (0xc8u);
    r5 = (r5) + ((r11 << 1u));
    r5 = _cfg_asr32(r5, 1u);
    r5 = (r5) & (0x3u);
    r8 = _cfg_asr32(r6, 1u);
    r8 = (r8) & (0x1u);
    r5 = (r5) + ((r8 << 2u));
    lr = (0x179650u) + (0x8u);
    r6 = r0;
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017f258(r0, r1, r2, r3); case 1u: return __h18_call_0017f2c8(r0, r1, r2, r3); case 2u: return __h18_call_0017f38c(r0, r1, r2, r3); case 3u: return __h18_call_0017f414(r0, r1, r2, r3); case 4u: return __h18_call_0017f274(r0, r1, r2, r3); case 5u: return __h18_call_0017f2fc(r0, r1, r2, r3); case 6u: return __h18_call_0017f3b0(r0, r1, r2, r3); case 7u: return __h18_call_0017f44c(r0, r1, r2, r3); default: break; }
    r2 = _cfg_rd32((sp + 0x18u));
    r2 = (r2 >> 1u);
    r0 = (r6) + (0x100u);
    r1 = (r1) - ((r2 << 9u));
    r1 = (r1) + (0x100u);
    r3 = (0x179674u) - (0x108u);
    lr = (0x179678u) + (0x4u);
    r8 = _cfg_rd32((r3 + (r5 << 2u)));
    switch (r5) { case 0u: return __h18_call_0017f258(r0, r1, r2, r3); case 1u: return __h18_call_0017f2c8(r0, r1, r2, r3); case 2u: return __h18_call_0017f38c(r0, r1, r2, r3); case 3u: return __h18_call_0017f414(r0, r1, r2, r3); case 4u: return __h18_call_0017f274(r0, r1, r2, r3); case 5u: return __h18_call_0017f2fc(r0, r1, r2, r3); case 6u: return __h18_call_0017f3b0(r0, r1, r2, r3); case 7u: return __h18_call_0017f44c(r0, r1, r2, r3); default: break; }
    r0 = _cfg_rd32(sp + 0u);
    r1 = _cfg_rd32(sp + 4u);
    r2 = _cfg_rd32(sp + 8u);
    r3 = _cfg_rd32(sp + 12u);
    r4 = _cfg_rd32(sp + 16u);
    r5 = _cfg_rd32(sp + 20u);
    r6 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f64d4, 84)
extern "C" u32 __h18_lift_001f64d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001f64d4");
extern "C" u32 __h18_lift_001f64d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x30u);
    r1 = _cfg_rd32((r0 + 0x94u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x98u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001f6500; }
    r0 = _cfg_rd32((r4 + 0x10cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002d5558(r0, r1, r2, r3); }
L_001f6500:;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x464b84u;
    r1 = _cfg_rd32(r0);
    r0 = 0x464b7cu;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002abdb0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002d1380, 84)
extern "C" u32 engine_func_002d1380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x10u)));
    if (t0 != 0x0u) {
        u32 t1 = engine_func_00262c1c(t0, 0x3u, a2, a3);
        *reinterpret_cast<u32*>((0x44ea80u + 0x10u)) = static_cast<u32>(0x0u);
    }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x20u)));
    if (t2 != 0x0u) {
        u32 t3 = engine_func_00262bd4(t2, 0x3u, a2, a3);
        *reinterpret_cast<u32*>((0x44ea80u + 0x20u)) = static_cast<u32>(0x0u);
    }
    return engine_func_00262bd4(a0, 0x3u, a2, a3);
}

// DECOMP_FUNC(0x0035679c, 84)
extern "C" u32 __h18_lift_0035679c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035679c");
extern "C" u32 __h18_lift_0035679c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x34u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x44e650u;
    r6 = _cfg_rd32((r0 + 0x4u));
    r4 = (r6) + (0x30u);
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x24u));
    _cfg_wr32(r5, r0);
    _cfg_wr32((r6 + 0x24u), r5);
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x2cu), r0);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0039bdf0, 84)
extern "C" u32 __h18_lift_0039bdf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039bdf0");
extern "C" u32 __h18_lift_0039bdf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd8((r0 + 0x251u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039be24; }
    r1 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r1 + 0x251u), r0);
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039be2c; }
    r0 = __h18_call_0025a318(r0, r1, r2, r3);
L_0039be24:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00276170(r0, r1, r2, r3);
L_0039be2c:;
    /* nop */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0039be24;
    return r0;
}

// DECOMP_FUNC(0x003a6640, 84)
extern "C" u32 camp_func_003a6640(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x17u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x2u))) : (t2);
    u32 t4 = (a1 < t2) ? ((t3 + (a1 << 0x3u))) : (t3);
    u32 t5 = (a1 >= t2) ? (0x0u) : (t4);
    u32 t6 = (a1 < t2) ? ((t1 + (t5 << 0x3u))) : (t5);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x26u)));
    u32 t8 = (t7 + 0x2u);
    u32 t9 = Tbb_GetGlobalSubTable(0x17u, t8, 0u, 0u);
    return Tbb_GetRowCount(t9, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0015beb4, 88)
extern "C" u32 engine_func_0015beb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x2cu);
    u32 t1 = engine_func_002c3aa8(t0, a1, a2, a3);
    u32 t2 = (a1 + 0xcu);
    u32 t3 = engine_func_00138f5c(t2, 0u, 0u, 0u);
    *reinterpret_cast<u8*>((a1 + 0x14u)) = static_cast<u8>(0x1u);
    u32 t4 = (a2 + (a2 << 0x1u));
    u32 t5 = (a1 + 0x4u);
    u32 t6 = (a0 + (t4 << 0x2u));
    u32 t7 = (t6 + 0x4u);
    u32 t8 = engine_func_002bf774(t6, t7, t5, 0u);
    u32 t9 = (a0 + 0x38u);
    u32 t10 = engine_func_0015250c(t9, 0x0u, 0u, 0u);
    return engine_func_002c3a24(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00310600, 88)
extern "C" u32 func_00310600(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b737c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    *reinterpret_cast<u32*>((t1 + (t2 << 0x2u))) = static_cast<u32>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0xf0103u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t6 = (t5 + 0x2u);
    *reinterpret_cast<u32*>(0x4729e4u) = static_cast<u32>(t6);
    u32 t7 = func_002b7354(0x4729e4u, t6, 0xf0103u, t3);
    return func_00248c58(0x0u, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003171a0, 88)
extern "C" u32 func_003171a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b737c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    *reinterpret_cast<u32*>((t1 + (t2 << 0x2u))) = static_cast<u32>(a0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(0xf0105u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4729e4u));
    u32 t6 = (t5 + 0x2u);
    *reinterpret_cast<u32*>(0x4729e4u) = static_cast<u32>(t6);
    u32 t7 = func_002b7354(0x4729e4u, t6, 0xf0105u, t3);
    return func_00248c58(0x0u, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010a6a0, 92)
extern "C" u32 __h18_lift_0010a6a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0010a6a0");
extern "C" u32 __h18_lift_0010a6a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r4 = 0x4c3b20u;
    if (Z) { goto L_0010a6e0; }
    r5 = 0x3fffu;
    r0 = r5;
    r0 = __h18_call_002bf2cc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00123674(r0, r1, r2, r3);
    r0 = __h18_call_002bf2b4(r0, r1, r2, r3);
L_0010a6cc:;
    r0 = r4;
    r0 = __h18_call_0011b6a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1c0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0011b590(r0, r1, r2, r3);
L_0010a6e0:;
    /* nop */
    r0 = __h18_call_0011d020(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0010a6cc;
    return r0;
}

// DECOMP_FUNC(0x0015dadc, 92)
extern "C" u32 __h18_lift_0015dadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dadc");
extern "C" u32 __h18_lift_0015dadc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x10u);
    r1 = (r1) + (0x58u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = (r5) + (0x8u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0015db28; }
L_0015db04:;
    r0 = _cfg_rd32((r1 + 0x4u));
    r3 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r0 - 0x18u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015db28; }
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = r0;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_0015db04; }
L_0015db28:;
    r0 = (r5) + (0x4u);
    r2 = (r4) + (0x58u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bf774(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c2b34, 92)
extern "C" u32 __h18_lift_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b34");
extern "C" u32 __h18_lift_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    r5 = r1;
    r0 = r0;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0011fff8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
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
    return __h18_call_002abde8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00313768, 92)
extern "C" u32 __h18_lift_00313768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00313768");
extern "C" u32 __h18_lift_00313768(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44ea80u;
    r0 = _cfg_rd32((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00313788; }
    r0 = __h18_call_00250368(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x48u), r0);
L_00313788:;
    r4 = 0x4d8bd0u;
    r0 = (0x313794u) + (0x28u);
    r0 = __h18_call_0025036c(r0, r1, r2, r3);
    r2 = 0x64u;
    r1 = 0xb6u;
    _cfg_wr32((r5 + 0x48u), r0);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r5 + 0x48u));
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002e708c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0031d20c, 92)
extern "C" u32 __h18_lift_0031d20c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031d20c");
extern "C" u32 __h18_lift_0031d20c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = ((r1) & 0xFFFFu);
    r0 = __h18_call_0024c5dc(r0, r1, r2, r3);
    r2 = (r0) + (0x14u);
    s[3] = 0x3f000000u;
    s[2] = 0x3d800000u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (r4) + (0x54u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = _cfg_rd32((r4 + 0x50u));
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r1 + 0xb4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00269758(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x003797c0, 92)
extern "C" u32 __h18_lift_003797c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003797c0");
extern "C" u32 __h18_lift_003797c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x9u;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = r4;
    r0 = r5;
    _cfg_wr8((r4 + 0x14u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00379a74, 92)
extern "C" u32 __h18_lift_00379a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379a74");
extern "C" u32 __h18_lift_00379a74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r1;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x184u));
    r4 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0xbu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = r4;
    r0 = r5;
    _cfg_wr8((r4 + 0x14u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b5124(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x003ab278, 92)
extern "C" u32 __h18_lift_003ab278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ab278");
extern "C" u32 __h18_lift_003ab278(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x590u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab2a0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x590u), r0);
L_003ab2a0:;
    /* nop/hint */
    r0 = __h18_call_003ad0d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003ad5b0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
}

// End of Batch 40 C.
