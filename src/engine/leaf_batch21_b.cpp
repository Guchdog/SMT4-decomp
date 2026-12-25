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


// Trailing literal words are bounded and referenced by in-function PC-relative loads.
// DECOMP_FUNC(0x002741f4, 12)
extern "C" u32 __h18_lift_002741f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002741f4");
extern "C" u32 __h18_lift_002741f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x493784u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ad4f0, 12)
extern "C" u32 __h18_lift_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0");
extern "C" u32 __h18_lift_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471a84u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5b38, 12)
extern "C" u32 __h18_lift_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5b38");
extern "C" u32 __h18_lift_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4eac74u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5f84, 12)
extern "C" u32 __h18_lift_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84");
extern "C" u32 __h18_lift_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471a38u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb7b0, 12)
extern "C" u32 __h18_lift_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7b0");
extern "C" u32 __h18_lift_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6f08u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5e20, 12)
extern "C" u32 __h18_lift_002c5e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e20");
extern "C" u32 __h18_lift_002c5e20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x464b38u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c6bf4, 12)
extern "C" u32 __h18_lift_002c6bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c6bf4");
extern "C" u32 __h18_lift_002c6bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4efca0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cec9c, 12)
extern "C" u32 __h18_lift_002cec9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cec9c");
extern "C" u32 __h18_lift_002cec9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4bd04cu;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256780, 16)
extern "C" u32 func_00256780() {
    return *reinterpret_cast<const u32*>(0x446db0u + 0x18u);
}

// DECOMP_FUNC(0x002582e8, 16)
extern "C" u32 func_002582e8() {
    return *reinterpret_cast<const u32*>(0x433d10u);
}

// DECOMP_FUNC(0x0025a0a4, 16)
extern "C" u32 script_vm_func_0025a0a4() {
    return *reinterpret_cast<const u8*>(0x44e098u);
}

// DECOMP_FUNC(0x0025b968, 16)
extern "C" void script_vm_func_0025b968(u32 val) {
    *reinterpret_cast<u8*>(0x465040u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0025b978, 16)
extern "C" s32 script_vm_func_0025b978() {
    return *reinterpret_cast<const s8*>(0x465040u);
}

// DECOMP_FUNC(0x00262a44, 16)
extern "C" u32 func_00262a44() {
    return *reinterpret_cast<const u32*>(0x43dd68u);
}

// DECOMP_FUNC(0x00269cb8, 16)
extern "C" u32 ui_func_00269cb8() {
    return *reinterpret_cast<const u32*>(0x4640d0u);
}

// DECOMP_FUNC(0x0026b844, 16)
extern "C" u32 ui_func_0026b844() {
    return *reinterpret_cast<const u32*>(0x43e2a8u + 0x4u);
}

// DECOMP_FUNC(0x0026b854, 16)
extern "C" s32 ui_func_0026b854() {
    return *reinterpret_cast<const s8*>(0x43e2f0u + 0x3u);
}

// DECOMP_FUNC(0x0026b864, 16)
extern "C" s32 ui_func_0026b864() {
    return *reinterpret_cast<const s8*>(0x43e2f0u);
}

// DECOMP_FUNC(0x0028756c, 16)
extern "C" s32 engine_func_0028756c() {
    return *reinterpret_cast<const s8*>(0x49fb1cu + 0xf8u);
}

// DECOMP_FUNC(0x00289a18, 16)
extern "C" void script_vm_func_00289a18(u32 val) {
    *reinterpret_cast<u8*>(0x43e0b8u + 0x3u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00289a28, 16)
extern "C" s32 script_vm_func_00289a28() {
    return *reinterpret_cast<const s8*>(0x43e0b8u + 0x3u);
}

// DECOMP_FUNC(0x00289a38, 16)
extern "C" void script_vm_func_00289a38(u32 val) {
    *reinterpret_cast<u8*>(0x43e0b8u + 0x2u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x00289a48, 16)
extern "C" s32 script_vm_func_00289a48() {
    return *reinterpret_cast<const s8*>(0x43e0b8u + 0x2u);
}

// DECOMP_FUNC(0x00293c98, 16)
extern "C" u32 ui_func_00293c98() {
    return *reinterpret_cast<const u32*>(0x435d90u);
}

// DECOMP_FUNC(0x002972e8, 16)
extern "C" void ui_func_002972e8(u32 val) {
    *reinterpret_cast<u8*>(0x43e188u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002a3494, 16)
extern "C" u32 camp_func_002a3494(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b9cu + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x002a44f8, 16)
extern "C" u32 script_vm_func_002a44f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b7cu + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x002a4508, 16)
extern "C" u32 script_vm_func_002a4508(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464bacu + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x002a4518, 16)
extern "C" u32 script_vm_func_002a4518(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464ba4u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x002a462c, 16)
extern "C" u32 ui_func_002a462c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x10000000u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    f32 f1 = (f0 * f0);
    return a0;
}

// DECOMP_FUNC(0x002a84dc, 16)
extern "C" u32 func_002a84dc() {
    return *reinterpret_cast<const u32*>(0x44e380u + 0x10u);
}

// DECOMP_FUNC(0x002ad45c, 16)
extern "C" void func_002ad45c(u32 val) {
    *reinterpret_cast<u32*>(0x44e380u + 0x10u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x002ad4c0, 16)
extern "C" u32 func_002ad4c0() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0x2u);
}

// DECOMP_FUNC(0x002ad4d0, 16)
extern "C" u32 func_002ad4d0() {
    return *reinterpret_cast<const u32*>(0x471a70u + 0x1cu);
}

// DECOMP_FUNC(0x002ad4e0, 16)
extern "C" s32 func_002ad4e0() {
    return *reinterpret_cast<const s8*>(0x471a70u);
}

// DECOMP_FUNC(0x002b3ca0, 16)
extern "C" s32 engine_func_002b3ca0() {
    return *reinterpret_cast<const s8*>(0x471a70u + 0x1u);
}

// DECOMP_FUNC(0x002bb410, 16)
extern "C" s32 func_002bb410() {
    return *reinterpret_cast<const s8*>(0x44e3b0u);
}

// DECOMP_FUNC(0x002bb440, 16)
extern "C" u32 func_002bb440() {
    return *reinterpret_cast<const u32*>(0x44e380u + 0x14u);
}

// DECOMP_FUNC(0x002bb450, 16)
extern "C" u32 func_002bb450() {
    return *reinterpret_cast<const u32*>(0x44e380u + 0x18u);
}

// DECOMP_FUNC(0x002bb460, 16)
extern "C" void func_002bb460(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0x6u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002bb470, 16)
extern "C" void func_002bb470(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0x5u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002bb480, 16)
extern "C" void func_002bb480(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0xau) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002bb5b4, 16)
extern "C" s32 func_002bb5b4() {
    return *reinterpret_cast<const s8*>(0x44e458u + 0x1u);
}

// DECOMP_FUNC(0x002bb7a0, 16)
extern "C" void func_002bb7a0(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0xcu) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002bb978, 16)
extern "C" s32 func_002bb978() {
    return *reinterpret_cast<volatile s8*>(0x0044E362u);
}

// DECOMP_FUNC(0x002bc9c8, 16)
extern "C" s32 func_002bc9c8() {
    return *reinterpret_cast<volatile s8*>(0x0044E381u);
}

// DECOMP_FUNC(0x002bff9c, 16)
extern "C" u32 script_vm_func_002bff9c() {
    return *reinterpret_cast<const u8*>(0x4c5634u + 0x1e5u);
}

// DECOMP_FUNC(0x002bffac, 16)
extern "C" u32 script_vm_func_002bffac() {
    return *reinterpret_cast<const u8*>(0x4c5634u + 0x1e4u);
}

// DECOMP_FUNC(0x002c14a8, 16)
extern "C" u32 func_002c14a8() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0xcu);
}

// DECOMP_FUNC(0x002c14e4, 16)
extern "C" void func_002c14e4(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0xbu) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x002c31d8, 16)
extern "C" u32 engine_func_002c31d8() {
    return *reinterpret_cast<const u32*>(0x465170u + 0x8u);
}

// DECOMP_FUNC(0x002c3618, 16)
extern "C" u32 func_002c3618() {
    return *reinterpret_cast<const u32*>(0x4651e8u);
}

// DECOMP_FUNC(0x002c3714, 16)
extern "C" void func_002c3714(u32 val) {
    *reinterpret_cast<u32*>(0x4651e8u + 0x10u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x002c3724, 16)
extern "C" u32 func_002c3724() {
    return *reinterpret_cast<const u32*>(0x4651e8u + 0x4u);
}

// DECOMP_FUNC(0x002c3b88, 16)
extern "C" u32 engine_func_002c3b88() {
    return *reinterpret_cast<const u32*>(0x471b48u + 0x4u);
}

// DECOMP_FUNC(0x002c3b98, 16)
extern "C" u32 engine_func_002c3b98() {
    return *reinterpret_cast<const u32*>(0x471b48u);
}

// DECOMP_FUNC(0x002c540c, 16)
extern "C" u32 ui_func_002c540c() {
    return *reinterpret_cast<const u32*>(0x4e39e0u + 0x1c8u);
}

// DECOMP_FUNC(0x002c57a4, 16)
extern "C" s32 func_002c57a4() {
    return *reinterpret_cast<const s8*>(0x44e380u + 0x9u);
}

// DECOMP_FUNC(0x002c57b4, 16)
extern "C" u32 func_002c57b4() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0x6u);
}

// DECOMP_FUNC(0x002c583c, 16)
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x446da0u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x002c5e10, 16)
extern "C" u32 script_vm_func_002c5e10() {
    return *reinterpret_cast<const u32*>(0x464af0u + 0x44u);
}

// DECOMP_FUNC(0x002cc17c, 16)
extern "C" u32 func_002cc17c() {
    return *reinterpret_cast<const u8*>(0x4d4680u + 0x6cu);
}

// DECOMP_FUNC(0x002cc18c, 16)
extern "C" s32 func_002cc18c() {
    return *reinterpret_cast<const s8*>(0x4d4880u + 0x90u);
}

// DECOMP_FUNC(0x002d568c, 16)
extern "C" u32 camp_func_002d568c() {
    return *reinterpret_cast<const u32*>(0x4e411cu + 0x18u);
}

// DECOMP_FUNC(0x002ebb30, 16)
extern "C" u32 ui_func_002ebb30() {
    return *reinterpret_cast<const u32*>(0x465170u + 0x10u);
}

// DECOMP_FUNC(0x002ebdf0, 16)
extern "C" s32 func_002ebdf0() {
    return *reinterpret_cast<const s8*>(0x4d4880u + 0x93u);
}

// DECOMP_FUNC(0x002ebe00, 16)
extern "C" s32 func_002ebe00() {
    return *reinterpret_cast<const s8*>(0x4d4880u + 0x91u);
}

// DECOMP_FUNC(0x002ef814, 16)
extern "C" u32 script_vm_func_002ef814() {
    return *reinterpret_cast<const u32*>(0x4bce8cu + 0x240u);
}

// DECOMP_FUNC(0x002f3470, 16)
extern "C" s32 script_vm_func_002f3470() {
    return *reinterpret_cast<const s8*>(0x4937a0u);
}

// DECOMP_FUNC(0x002feb94, 16)
extern "C" s32 ui_func_002feb94() {
    return *reinterpret_cast<const s8*>(0x43e2f0u + 0x2u);
}

// DECOMP_FUNC(0x002feba4, 16)
extern "C" s32 ui_func_002feba4() {
    return *reinterpret_cast<const s8*>(0x43e2f0u + 0x1u);
}

// DECOMP_FUNC(0x0025487c, 20)
extern "C" u32 camp_func_0025487c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    u32 t1 = (t0 + 0x48u);
    return t1;
}

// DECOMP_FUNC(0x0026b830, 20)
extern "C" u32 ui_func_0026b830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x80u);
    return t1;
}

// DECOMP_FUNC(0x0026f460, 20)
extern "C" u32 script_vm_func_0026f460() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x43daa8u) + 0xcf8u);
}

// DECOMP_FUNC(0x0027de00, 20)
extern "C" void script_vm_func_0027de00() {
    *reinterpret_cast<u8*>(0x4937a0u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x0027f13c, 20)
extern "C" u32 script_vm_func_0027f13c() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x447e88u));
}

// DECOMP_FUNC(0x0028686c, 20)
extern "C" u32 func_0028686c(u32 ignored_input) {
    (void)ignored_input;
    auto* const global_slots = reinterpret_cast<volatile u32*>(0x0044de98u);
    const u32 context = global_slots[8];
    return *reinterpret_cast<volatile u32*>(context + 0xc0u);
}

// DECOMP_FUNC(0x00289640, 20)
extern "C" u32 engine_func_00289640(u32 input) {
    (void)input;
    auto* const global_slots = reinterpret_cast<volatile u32*>(0x0044de98u);
    const u32 state = global_slots[8];
    return *reinterpret_cast<volatile u32*>(state + 0xd0u);
}

// DECOMP_FUNC(0x00291140, 20)
extern "C" u32 script_vm_func_00291140() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x43e188u + 0x8u) + 0x18u);
}

// DECOMP_FUNC(0x002954b8, 20)
extern "C" u32 __h18_lift_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8");
extern "C" u32 __h18_lift_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43da28u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0x4cbu), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00297674, 20)
extern "C" u32 script_vm_func_00297674() {
    auto* const object = *reinterpret_cast<u32**>(0x0043E190u);
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(object) + 0x1Cu);
}

// DECOMP_FUNC(0x00298fec, 20)
extern "C" u32 __h18_lift_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec");
extern "C" u32 __h18_lift_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44ea58u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r1 + 0x80u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029bc1c, 20)
extern "C" u32 camp_func_0029bc1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e88u));
    *reinterpret_cast<u8*>((t0 + 0x134u)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x002a0dd4, 20)
extern "C" u32 camp_func_002a0dd4() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x447e88u) + 0x194u);
}

// DECOMP_FUNC(0x002a8a08, 20)
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x8cu);
    return t1;
}

// DECOMP_FUNC(0x002b66ec, 20)
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x90u);
    return t1;
}

// DECOMP_FUNC(0x002b9094, 20)
extern "C" u32 __h18_lift_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094");
extern "C" u32 __h18_lift_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x8u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb4c0, 20)
extern "C" void func_002bb4c0() {
    *reinterpret_cast<u8*>(0x44e380u + 0x1u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x002bd100, 20)
extern "C" u32 func_002bd100(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x1u));
    u32 t1 = (0x4def48u + (t0 << 0x5u));
    return t1;
}

// DECOMP_FUNC(0x002c0b94, 20)
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x88u);
    return t1;
}

// DECOMP_FUNC(0x002c1494, 20)
extern "C" u32 func_002c1494(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = (t0 & 0x7u);
    return t1;
}

// DECOMP_FUNC(0x002c23e4, 20)
extern "C" u32 engine_func_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    *reinterpret_cast<f32*>((a0 + 0x50u)) = f0;
    *reinterpret_cast<f32*>((a0 + 0x5cu)) = f0;
    return a0;
}

// DECOMP_FUNC(0x002c5218, 20)
extern "C" u32 __h18_lift_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218");
extern "C" u32 __h18_lift_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea58u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x80u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c85f0, 20)
extern "C" u32 func_002c85f0() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x447060u) + 0xccu);
}

// DECOMP_FUNC(0x002cf754, 20)
extern "C" u32 camp_func_002cf754(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd90u));
    *reinterpret_cast<u16*>((t0 + 0xcu)) = static_cast<u16>(a0);
    return a0;
}
// DECOMP_FUNC(0x002d65e8, 20)
extern "C" u32 __h18_lift_002d65e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002d65e8");
extern "C" u32 __h18_lift_002d65e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43da28u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0x4c4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8160, 20)
extern "C" void func_002d8160() {
    *reinterpret_cast<u32*>(0x44ea80u + 0x54u) = static_cast<u32>(0x1u);
}

// DECOMP_FUNC(0x002d8bc0, 20)
extern "C" u32 __h18_lift_002d8bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d8bc0");
extern "C" u32 __h18_lift_002d8bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e2a8u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e28d4, 20)
extern "C" u32 __h18_lift_002e28d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e28d4");
extern "C" u32 __h18_lift_002e28d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e188u;
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r1 + 0xa34u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e32b4, 20)
extern "C" u32 camp_func_002e32b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd90u));
    *reinterpret_cast<u8*>((t0 + 0x20u)) = static_cast<u8>(a0);
    return a0;
}
