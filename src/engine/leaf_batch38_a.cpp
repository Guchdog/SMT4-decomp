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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_00111f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00111f30"); // 0x00111f30
extern "C" u32 __h18_call_0011bca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bca4"); // 0x0011bca4
extern "C" u32 __h18_call_0011bd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bd1c"); // 0x0011bd1c
extern "C" u32 __h18_call_00127fe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127fe8"); // 0x00127fe8
extern "C" u32 __h18_call_00128034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128034"); // 0x00128034
extern "C" u32 __h18_call_001316b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001316b4"); // 0x001316b4
extern "C" u32 __h18_call_00138288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138288"); // 0x00138288
extern "C" u32 __h18_call_00138e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138e44"); // 0x00138e44
extern "C" u32 __h18_call_001423cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001423cc"); // 0x001423cc
extern "C" u32 __h18_call_00146e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146e08"); // 0x00146e08
extern "C" u32 __h18_call_0014c988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014c988"); // 0x0014c988
extern "C" u32 __h18_call_0014dac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014dac8"); // 0x0014dac8
extern "C" u32 __h18_call_00152224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152224"); // 0x00152224
extern "C" u32 __h18_call_00152b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152b0c"); // 0x00152b0c
extern "C" u32 __h18_call_001582a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001582a8"); // 0x001582a8
extern "C" u32 __h18_call_0015a050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a050"); // 0x0015a050
extern "C" u32 __h18_call_0015e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e2b0"); // 0x0015e2b0
extern "C" u32 __h18_call_0015e84c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e84c"); // 0x0015e84c
extern "C" u32 __h18_call_0015e93c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e93c"); // 0x0015e93c
extern "C" u32 __h18_call_0019fb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexTMX_func_0019fb58"); // 0x0019fb58
extern "C" u32 __h18_call_001adc78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001adc78"); // 0x001adc78
extern "C" u32 __h18_call_0020148c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020148c"); // 0x0020148c
extern "C" u32 __h18_call_0020fe90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fe90"); // 0x0020fe90
extern "C" u32 __h18_call_0020ffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020ffac"); // 0x0020ffac
extern "C" u32 __h18_call_00210600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210600"); // 0x00210600
extern "C" u32 __h18_call_00212134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00212134"); // 0x00212134
extern "C" u32 __h18_call_00221660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221660"); // 0x00221660
extern "C" u32 __h18_call_002273bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002273bc"); // 0x002273bc
extern "C" u32 __h18_call_002273f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002273f0"); // 0x002273f0
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002390a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002390a8"); // 0x002390a8
extern "C" u32 __h18_call_00241af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00241af0"); // 0x00241af0
extern "C" u32 __h18_call_00243e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243e8c"); // 0x00243e8c
extern "C" u32 __h18_call_00257e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexTGA_func_00257e6c"); // 0x00257e6c
extern "C" u32 __h18_call_002582e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002582e8"); // 0x002582e8
extern "C" u32 __h18_call_0025a274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025a274"); // 0x0025a274
extern "C" u32 __h18_call_002626fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002626fc"); // 0x002626fc
extern "C" u32 __h18_call_00263784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00263784"); // 0x00263784
extern "C" u32 __h18_call_002672b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002672b0"); // 0x002672b0
extern "C" u32 __h18_call_00269758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269758"); // 0x00269758
extern "C" u32 __h18_call_0026cae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026cae4"); // 0x0026cae4
extern "C" u32 __h18_call_0026f480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026f480"); // 0x0026f480
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4"); // 0x002872a4
extern "C" u32 __h18_call_002872b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002872b0"); // 0x002872b0
extern "C" u32 __h18_call_00292310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00292310"); // 0x00292310
extern "C" u32 __h18_call_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180"); // 0x00294180
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002a2b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2b08"); // 0x002a2b08
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a8988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a8988"); // 0x002a8988
extern "C" u32 __h18_call_002aa234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aa234"); // 0x002aa234
extern "C" u32 __h18_call_002ac360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ac360"); // 0x002ac360
extern "C" u32 __h18_call_002ac394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ac394"); // 0x002ac394
extern "C" u32 __h18_call_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad630"); // 0x002ad630
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002af630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002af630"); // 0x002af630
extern "C" u32 __h18_call_002b5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5058"); // 0x002b5058
extern "C" u32 __h18_call_002b5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b5070"); // 0x002b5070
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8"); // 0x002b77b8
extern "C" u32 __h18_call_002b8b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8b54"); // 0x002b8b54


extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48


extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610



extern "C" u32 camp_func_002a80e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a80e0
extern "C" u32 engine_func_00138f5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138f5c
extern "C" u32 engine_func_00153208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00153208
extern "C" u32 engine_func_00155bd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155bd8
extern "C" u32 engine_func_00155ef4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155ef4
extern "C" u32 engine_func_002c3628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3628
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 func_0011bc80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011bc80
extern "C" u32 func_00128e24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128e24
extern "C" u32 func_0013a5c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013a5c4
extern "C" u32 func_0013b7c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013b7c8
extern "C" u32 func_00146d38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00146d38
extern "C" u32 func_00155fac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155fac
extern "C" u32 func_002ad470(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad470
extern "C" u32 func_002b0208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b0208
extern "C" u32 script_vm_func_00263eac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00263eac
extern "C" u32 script_vm_func_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b91c4
extern "C" u32 ui_func_00267fb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00267fb0


extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 engine_func_0013ad64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013ad64
extern "C" u32 engine_func_00292310(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292310
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 func_0027f3d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027f3d4
extern "C" u32 ui_func_001238f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001238f8
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c


// Batch 38 A: exact raw code.bin wrappers; bytes are preserved without semantic reconstruction.
// DECOMP_FUNC(0x0010f9f0, 12)
extern "C" u32 func_0010f9f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6ce0u;
    return func_0011bc80(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00138e38, 12)
extern "C" u32 __h18_lift_00138e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138e38");
extern "C" u32 __h18_lift_00138e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x3u;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_00138e44(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0013a5d0, 12)
extern "C" u32 func_0013a5d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6f14u;
    return func_00146d38(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013b1e0, 12)
extern "C" u32 func_0013b1e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465644u;
    return func_002ad470(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0013c024, 12)
extern "C" u32 func_0013c024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x406u;
    return camp_func_002a80e0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001423c0, 12)
extern "C" u32 __h18_lift_001423c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001423c0");
extern "C" u32 __h18_lift_001423c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x42u;
    _cfg_wr32(r0, r1);
    r0 = r0;
    return __h18_call_001423cc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00147edc, 12)
extern "C" u32 func_00147edc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465644u;
    return engine_func_002c3628(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00150158, 12)
extern "C" u32 engine_func_00150158(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00152218, 12)
extern "C" u32 __h18_lift_00152218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152218");
extern "C" u32 __h18_lift_00152218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = 0x0u;
    r0 = r0;
    return __h18_call_00152224(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015a044, 12)
extern "C" u32 __h18_lift_0015a044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a044");
extern "C" u32 __h18_lift_0015a044(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (~(0x0u));
    _cfg_wr16((r0 + 0x6cu), r1);
    r0 = r0;
    return __h18_call_0015a050(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015e840, 12)
extern "C" u32 __h18_lift_0015e840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e840");
extern "C" u32 __h18_lift_0015e840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x56u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0015e84c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015e930, 12)
extern "C" u32 __h18_lift_0015e930(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e930");
extern "C" u32 __h18_lift_0015e930(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x104u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0015e93c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0019fb4c, 12)
extern "C" u32 __h18_lift_0019fb4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0019fb4c");
extern "C" u32 __h18_lift_0019fb4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_0019fb58(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001d2454, 12)
extern "C" u32 func_001d2454(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x3f800000u;
    return ui_func_00267fb0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00201480, 12)
extern "C" u32 __h18_lift_00201480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00201480");
extern "C" u32 __h18_lift_00201480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8s(r2);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    return __h18_call_0020148c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00208a64, 12)
extern "C" u32 script_vm_func_00208a64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f3f0u;
    return script_vm_func_00263eac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0020fe84, 12)
extern "C" u32 __h18_lift_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84");
extern "C" u32 __h18_lift_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_0020fe90(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0020ffa0, 12)
extern "C" u32 __h18_lift_0020ffa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020ffa0");
extern "C" u32 __h18_lift_0020ffa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_0020ffac(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002105f4, 12)
extern "C" u32 __h18_lift_002105f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002105f4");
extern "C" u32 __h18_lift_002105f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { return r0; }
    return __h18_call_00210600(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00212128, 12)
extern "C" u32 __h18_lift_00212128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00212128");
extern "C" u32 __h18_lift_00212128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8s(r2);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    return __h18_call_00212134(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0022fc8c, 12)
extern "C" u32 shop_func_0022fc8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x100016fu;
    return script_vm_func_002b91c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002329dc, 12)
extern "C" u32 shop_func_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x100016eu;
    return script_vm_func_002b91c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00232a48, 12)
extern "C" u32 shop_func_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x100016du;
    return script_vm_func_002b91c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00233598, 12)
extern "C" u32 engine_func_00233598(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x100016cu;
    return script_vm_func_002b91c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00257e60, 12)
extern "C" u32 __h18_lift_00257e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00257e60");
extern "C" u32 __h18_lift_00257e60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_00257e6c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0025a268, 12)
extern "C" u32 __h18_lift_0025a268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a268");
extern "C" u32 __h18_lift_0025a268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_0025a274(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002626f0, 12)
extern "C" u32 __h18_lift_002626f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002626f0");
extern "C" u32 __h18_lift_002626f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd16((r2 + 0x46u));
    r1 = _cfg_rd16((r1 + 0x46u));
    r0 = r0;
    return __h18_call_002626fc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00263778, 12)
extern "C" u32 __h18_lift_00263778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00263778");
extern "C" u32 __h18_lift_00263778(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { return r0; }
    return __h18_call_00263784(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0026f474, 12)
extern "C" u32 __h18_lift_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f474");
extern "C" u32 __h18_lift_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_0026f480(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027fbbc, 12)
extern "C" u32 __h18_lift_0027fbbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027fbbc");
extern "C" u32 __h18_lift_0027fbbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    return __h18_call_002b2d48(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00287298, 12)
extern "C" u32 __h18_lift_00287298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00287298");
extern "C" u32 __h18_lift_00287298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_002872a4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002872a4, 12)
extern "C" u32 __h18_lift_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4");
extern "C" u32 __h18_lift_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_002872b0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00294174, 12)
extern "C" u32 __h18_lift_00294174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294174");
extern "C" u32 __h18_lift_00294174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4000u);
    r0 = _cfg_rd32((r0 + 0x394u));
    r0 = r0;
    return __h18_call_00294180(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002960c8, 12)
extern "C" u32 script_vm_func_002960c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0029bda8, 12)
extern "C" u32 __h18_lift_0029bda8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bda8");
extern "C" u32 __h18_lift_0029bda8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_0029bdb4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a2afc, 12)
extern "C" u32 __h18_lift_002a2afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2afc");
extern "C" u32 __h18_lift_002a2afc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_002a2b08(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a5a48, 12)
extern "C" u32 __h18_lift_002a5a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5a48");
extern "C" u32 __h18_lift_002a5a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_002a5a54(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a84d0, 12)
extern "C" u32 func_002a84d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465644u;
    return engine_func_00138f5c(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002adb34, 12)
extern "C" u32 __h18_lift_002adb34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002adb34");
extern "C" u32 __h18_lift_002adb34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x74u);
    r0 = r0;
    return __h18_call_002adb40(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002af624, 12)
extern "C" u32 __h18_lift_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624");
extern "C" u32 __h18_lift_002af624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r1) - (r0);
    r0 = (r0) & ~(0x3u);
    r0 = r0;
    return __h18_call_002af630(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b5064, 12)
extern "C" u32 __h18_lift_002b5064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5064");
extern "C" u32 __h18_lift_002b5064(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r3 = 0xccu;
    r0 = r0;
    return __h18_call_002b5070(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b7770, 12)
extern "C" u32 __h18_lift_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7770");
extern "C" u32 __h18_lift_002b7770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1dcu);
    r1 = (r1) + (0x4u);
    r0 = r0;
    return __h18_call_002b777c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bce38, 12)
extern "C" u32 engine_func_002bce38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6f14u;
    return func_00128e24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010f5b8, 16)
extern "C" u32 engine_func_0010f5b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e644u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00111c08, 16)
extern "C" u32 func_00111c08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4652acu;
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00111f20, 16)
extern "C" u32 __h18_lift_00111f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111f20");
extern "C" u32 __h18_lift_00111f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4655e8u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00111f30(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001316a4, 16)
extern "C" u32 __h18_lift_001316a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001316a4");
extern "C" u32 __h18_lift_001316a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x42cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_001316b4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0013af78, 16)
extern "C" u32 battle_func_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x4e6c5cu;
    return engine_func_002c3aa8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00146d58, 16)
extern "C" u32 engine_func_00146d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr8((r0 + 0x26u), r1);
    r0 = 0x4ead10u;
    return func_0013a5c4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00146df8, 16)
extern "C" u32 __h18_lift_00146df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146df8");
extern "C" u32 __h18_lift_00146df8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002ad630(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_00146e08(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0014c978, 16)
extern "C" u32 __h18_lift_0014c978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0014c978");
extern "C" u32 __h18_lift_0014c978(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x434u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_0014c988(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0014f8b8, 16)
extern "C" u32 func_0014f8b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4e6f14u;
    return engine_func_00153208(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001596b0, 16)
extern "C" u32 func_001596b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4eac5cu;
    return engine_func_00155bd8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x001adc68, 16)
extern "C" u32 __h18_lift_001adc68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001adc68");
extern "C" u32 __h18_lift_001adc68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_001adc78(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00221650, 16)
extern "C" u32 __h18_lift_00221650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221650");
extern "C" u32 __h18_lift_00221650(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dea8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00221660(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002273ac, 16)
extern "C" u32 __h18_lift_002273ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002273ac");
extern "C" u32 __h18_lift_002273ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002582e8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002273bc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002273e0, 16)
extern "C" u32 __h18_lift_002273e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002273e0");
extern "C" u32 __h18_lift_002273e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002582e8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_002273f0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023399c, 16)
extern "C" u32 __h18_lift_0023399c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023399c");
extern "C" u32 __h18_lift_0023399c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x84u), r1);
    r0 = (r0) + (0x74u);
    r0 = r0;
    return __h18_call_002339ac(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00235500, 16)
extern "C" u32 __h18_lift_00235500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235500");
extern "C" u32 __h18_lift_00235500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4def08u;
    r2 = 0x10u;
    return __h18_call_002bd610(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00239098, 16)
extern "C" u32 __h18_lift_00239098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239098");
extern "C" u32 __h18_lift_00239098(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810beau; }
    if (Z) { return r0; }
    return __h18_call_002390a8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00240650, 16)
extern "C" u32 engine_func_00240650(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0027f3d4(a0, a1, 0x20u, 0x2d0380u);
}

// DECOMP_FUNC(0x00241ae0, 16)
extern "C" u32 __h18_lift_00241ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241ae0");
extern "C" u32 __h18_lift_00241ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00241af0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00243e7c, 16)
extern "C" u32 __h18_lift_00243e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00243e7c");
extern "C" u32 __h18_lift_00243e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r0) + (0x24u);
    r2 = _cfg_rd32((r0 + 0xb8u));
    r0 = r0;
    return __h18_call_00243e8c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002575fc, 16)
extern "C" u32 ui_func_002575fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[3] = 0x0u;
    s[4] = s[3];
    return func_002b0208(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002582f8, 16)
extern "C" u32 __h18_lift_002582f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002582f8");
extern "C" u32 __h18_lift_002582f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e978u;
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002672a0, 16)
extern "C" u32 __h18_lift_002672a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002672a0");
extern "C" u32 __h18_lift_002672a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x44cdf0u;
    r12 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002672b0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00269748, 16)
extern "C" u32 __h18_lift_00269748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269748");
extern "C" u32 __h18_lift_00269748(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = r1;
    _cfg_wr32((r2 + 0x14u), r1);
    r0 = r0;
    return __h18_call_00269758(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0026cad4, 16)
extern "C" u32 __h18_lift_0026cad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cad4");
extern "C" u32 __h18_lift_0026cad4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0026cae4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027e658, 16)
extern "C" u32 __h18_lift_0027e658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e658");
extern "C" u32 __h18_lift_0027e658(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r2;
    r2 = _cfg_rd16s((r1 + 0x60u));
    r1 = 0x5u;
    r0 = r0;
    return __h18_call_0027e668(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00284a98, 16)
extern "C" u32 __h18_lift_00284a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00284a98");
extern "C" u32 __h18_lift_00284a98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e978u;
    r1 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0028c0a8, 16)
extern "C" u32 camp_func_0028c0a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002bdac0((a0 + 0x1c4u), 0x3u, 0x0u, a3);
}

// DECOMP_FUNC(0x0028c204, 16)
extern "C" u32 camp_func_0028c204(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002bdac0((a0 + 0x1c4u), 0x3u, 0x1u, a3);
}

// DECOMP_FUNC(0x00292300, 16)
extern "C" u32 __h18_lift_00292300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00292300");
extern "C" u32 __h18_lift_00292300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r2 = 0x1u;
    r0 = (~(0x0u));
    r0 = r0;
    return __h18_call_00292310(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0029c650, 16)
extern "C" u32 script_vm_func_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00292310(0xffffffffu, a0, 0x0u, a3);
}

// DECOMP_FUNC(0x002a2404, 16)
extern "C" u32 func_002a2404(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002bf774(a0, (a0 + 0x4u), (a1 + 0x4u), a3);
}

// DECOMP_FUNC(0x002a3418, 16)
extern "C" u32 func_002a3418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4e6f14u;
    return func_00155fac(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002a463c, 16)
extern "C" u32 func_002a463c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (0x2a4644u) + (0xbu);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002a464c, 16)
extern "C" u32 __h18_lift_002a464c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a464c");
extern "C" u32 __h18_lift_002a464c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    if (N != V) { r11 = _cfg_rd32((r0 - 0xd10u)); }
    return r0;
}

// DECOMP_FUNC(0x002a8978, 16)
extern "C" u32 __h18_lift_002a8978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8978");
extern "C" u32 __h18_lift_002a8978(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x84u)); }
    if (!Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { return r0; }
    return __h18_call_002a8988(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002aa224, 16)
extern "C" u32 __h18_lift_002aa224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa224");
extern "C" u32 __h18_lift_002aa224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x43cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_002aa234(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ac350, 16)
extern "C" u32 __h18_lift_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350");
extern "C" u32 __h18_lift_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_002ac360(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ac384, 16)
extern "C" u32 __h18_lift_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384");
extern "C" u32 __h18_lift_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_002ac394(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b5048, 16)
extern "C" u32 __h18_lift_002b5048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5048");
extern "C" u32 __h18_lift_002b5048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x34u), r1);
    r0 = (r0 + 0x34u);
    r0 = (r0) + (0x4u);
    r0 = r0;
    return __h18_call_002b5058(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b77a8, 16)
extern "C" u32 __h18_lift_002b77a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77a8");
extern "C" u32 __h18_lift_002b77a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r1;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = r0;
    return __h18_call_002b77b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b8b44, 16)
extern "C" u32 __h18_lift_002b8b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8b44");
extern "C" u32 __h18_lift_002b8b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e0d0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002b8b54(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bd610, 16)
extern "C" u32 engine_func_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c5ff4(a1, a0, a2, a1);
}

// DECOMP_FUNC(0x002bd620, 16)
extern "C" u32 func_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4e8568u;
    return engine_func_00155ef4(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0010f9fc, 20)
extern "C" u32 func_0010f9fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_001238f8(0x4d4600u, 0xe000000u, 0x2000000u, a3);
}

// DECOMP_FUNC(0x0010fa10, 20)
extern "C" u32 func_0010fa10(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_001238f8(0x4eac5cu, 0x10000000u, 0x4000000u, a3);
}

// DECOMP_FUNC(0x0011bc90, 20)
extern "C" u32 __h18_lift_0011bc90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bc90");
extern "C" u32 __h18_lift_0011bc90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1ff80000u;
    r0 = _cfg_rd8((r0 + 0x14u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { return r0; }
    return __h18_call_0011bca4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0011bd08, 20)
extern "C" u32 __h18_lift_0011bd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011bd08");
extern "C" u32 __h18_lift_0011bd08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1ff80000u;
    r0 = _cfg_rd8((r0 + 0x14u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { return r0; }
    return __h18_call_0011bd1c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00129a24, 20)
extern "C" u32 battle_func_00129a24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x471a70u + 0x1cu)));
    return engine_func_0013ad64(t0, a1, a2, a3);
}

// DECOMP_FUNC(0x0012a6d8, 20)
extern "C" u32 func_0012a6d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a6e4; }
    return func_0013b7c8(r0, r1, r2, r3);
L_0012a6e4:;
    /* nop */
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x00138274, 20)
extern "C" u32 __h18_lift_00138274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138274");
extern "C" u32 __h18_lift_00138274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00127fe8(r0, r1, r2, r3);
    r0 = __h18_call_00128034(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    return __h18_call_00138288(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0014dab4, 20)
extern "C" u32 __h18_lift_0014dab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dab4");
extern "C" u32 __h18_lift_0014dab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x28u), r1);
    r1 = 0x0u;
    r0 = (r0) + (0x38u);
    r0 = r0;
    return __h18_call_0014dac8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00152af8, 20)
extern "C" u32 __h18_lift_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8");
extern "C" u32 __h18_lift_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x200000u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_00152b0c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00158294, 20)
extern "C" u32 __h18_lift_00158294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158294");
extern "C" u32 __h18_lift_00158294(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd8((r0 + 0x50u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { return r0; }
    return __h18_call_001582a8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015d14c, 20)
extern "C" u32 __h18_lift_0015d14c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015d14c");
extern "C" u32 __h18_lift_0015d14c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = r2;
    r0 = r0;
    r0 = _cfg_rd32((r0 + 0x68u));
    return __h18_call_0015e2b0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002009ac, 20)
extern "C" u32 battle_func_002009ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4b30(0x47d200u, 0x1308u, a2, a3);
}

// DECOMP_FUNC(0x00208b44, 20)
extern "C" u32 script_vm_func_00208b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4475d0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return ui_func_002c0a6c(t1, a1, a2, a3);
}
