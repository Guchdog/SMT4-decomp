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

extern "C" u32 __h18_call_00128cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128cbc"); // 0x00128cbc
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48



extern "C" u32 __h18_call_0015f0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015f0b8"); // 0x0015f0b8
extern "C" u32 __h18_call_001e18c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e18c4"); // 0x001e18c4
extern "C" u32 __h18_call_002a213c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a213c"); // 0x002a213c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24


extern "C" u32 camp_func_0025c294(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c294


extern "C" u32 ui_func_00131420(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00131420


// Direct branch encodings are preserved to keep code-bin displacements unchanged.
// Bounded literal-pool/padding bytes after each return are emitted as data.

// DECOMP_FUNC(0x00100c44, 8)
extern "C" __attribute__((naked)) void crt_func_00100c44() {
    asm volatile(
        ".thumb\n"
        "push {r4, lr}\n"
        ".hword 0xf000 @ bl#0x10108c\n"
        ".hword 0xfa21 @ bl (continued)\n"
        "pop {r4, pc}\n"
        ".arm\n"
    );
}

// DECOMP_FUNC(0x0011c368, 12)
extern "C" u32 __h18_lift_0011c368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c368");
extern "C" u32 __h18_lift_0011c368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6c7cu;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c374, 12)
extern "C" u32 __h18_lift_0011c374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c374");
extern "C" u32 __h18_lift_0011c374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6c84u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c5e0, 12)
extern "C" u32 __h18_lift_0011c5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c5e0");
extern "C" u32 __h18_lift_0011c5e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e6c74u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d300, 12)
extern "C" u32 __h18_lift_0011d300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d300");
extern "C" u32 __h18_lift_0011d300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4e529cu;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f72c, 16)
extern "C" u32 func_0010f72c() {
    return *reinterpret_cast<const u32*>(0x471b48u + 0x8u);
}

// DECOMP_FUNC(0x0010f878, 16)
extern "C" u32 func_0010f878() {
    return *reinterpret_cast<const u32*>(0x1ff80000u + 0x40u);
}

// DECOMP_FUNC(0x0011007c, 16)
extern "C" s32 func_0011007c() {
    return *reinterpret_cast<const s8*>(0x44e380u);
}

// DECOMP_FUNC(0x0011059c, 16)
extern "C" u32 func_0011059c() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0x5u);
}

// DECOMP_FUNC(0x001174d4, 16)
extern "C" void func_001174d4(u32 val) {
    *reinterpret_cast<u8*>(0x4c5634u + 0x1e6u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0011a0c8, 16)
extern "C" u32 engine_func_0011a0c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464c88u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x0011bab0, 16)
extern "C" void nn_sdk_func_0011bab0(u32 val) {
    *reinterpret_cast<u32*>(0x471a68u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0011d0d4, 16)
extern "C" void func_0011d0d4(u32 val) {
    *reinterpret_cast<u32*>(0x44e380u + 0x18u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0011d11c, 16)
extern "C" u32 func_0011d11c() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0xau);
}

// DECOMP_FUNC(0x0011d1c0, 16)
extern "C" u32 func_0011d1c0() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0xbu);
}

// DECOMP_FUNC(0x0011d1d0, 16)
extern "C" s32 func_0011d1d0() {
    return *reinterpret_cast<const s8*>(0x44e380u + 0xdu);
}

// DECOMP_FUNC(0x0011d1e0, 16)
extern "C" void func_0011d1e0(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0xdu) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0011d270, 16)
extern "C" void func_0011d270(u32 val) {
    *reinterpret_cast<u32*>(0x44e380u + 0x14u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0011d2cc, 16)
extern "C" void func_0011d2cc(u32 val) {
    *reinterpret_cast<u32*>(0x465668u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0011d2dc, 16)
extern "C" void func_0011d2dc(u32 val) {
    *reinterpret_cast<u32*>(0x465690u + 0x8u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0011d30c, 16)
extern "C" void func_0011d30c(u32 val) {
    *reinterpret_cast<u8*>(0x465690u + 0x1u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0011d49c, 16)
extern "C" void func_0011d49c(u32 val) {
    *reinterpret_cast<u32*>(0x465690u + 0x4u) = static_cast<u32>(val);
}

// DECOMP_FUNC(0x0012a654, 16)
extern "C" u32 __h18_lift_0012a654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a654");
extern "C" u32 __h18_lift_0012a654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x465630u;
    { u32 _a = (r2 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012f4c0, 16)
extern "C" s32 engine_func_0012f4c0() {
    return *reinterpret_cast<const s8*>(0x44e908u + 0x1u);
}

// DECOMP_FUNC(0x00138f34, 16)
extern "C" u32 func_00138f34() {
    return *reinterpret_cast<volatile u8*>(0x0047388Bu);
}

// DECOMP_FUNC(0x0013afb8, 16)
extern "C" s32 func_0013afb8() {
    return *reinterpret_cast<const s8*>(0x44e380u + 0x8u);
}

// DECOMP_FUNC(0x0013aff0, 16)
extern "C" s32 func_0013aff0() {
    return *reinterpret_cast<const s8*>(0x44e380u + 0x7u);
}

// DECOMP_FUNC(0x0013b19c, 16)
extern "C" u32 func_0013b19c() {
    return *reinterpret_cast<const u8*>(0x44e380u + 0x3u);
}

// DECOMP_FUNC(0x0013b1ac, 16)
extern "C" void func_0013b1ac(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0x4u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0013b1bc, 16)
extern "C" void func_0013b1bc(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0x3u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x0013b1ec, 16)
extern "C" void func_0013b1ec(u32 val) {
    *reinterpret_cast<u8*>(0x44e380u + 0x2u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x001456c0, 16)
extern "C" u32 func_001456c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e0b48u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x001457a8, 16)
extern "C" u32 func_001457a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e0c48u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x00147ce8, 16)
extern "C" s32 func_00147ce8() {
    return *reinterpret_cast<const s8*>(0x471a70u + 0x2u);
}

// DECOMP_FUNC(0x0014f994, 16)
extern "C" u32 func_0014f994() {
    return *reinterpret_cast<const u32*>(0x4e7f64u + 0x32cu);
}

// DECOMP_FUNC(0x00152790, 16)
extern "C" u32 script_vm_func_00152790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464bb4u + (a0 << 0x2u))));
    return t0;
}

// DECOMP_FUNC(0x0015e7f8, 16)
extern "C" s32 func_0015e7f8() {
    return *reinterpret_cast<const s8*>(0x44e7c0u + 0x4u);
}

// DECOMP_FUNC(0x00193b44, 16)
extern "C" s32 camp_func_00193b44() {
    return *reinterpret_cast<const s8*>(0x43e310u + 0x3u);
}

// DECOMP_FUNC(0x00193b54, 16)
extern "C" s32 func_00193b54() {
    return *reinterpret_cast<const s8*>(0x43e310u + 0x2u);
}

// DECOMP_FUNC(0x001a15a0, 16)
extern "C" void script_vm_func_001a15a0(u32 val) {
    *reinterpret_cast<u8*>(0x44db88u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x001a1e6c, 16)
extern "C" void camp_func_001a1e6c(u32 val) {
    *reinterpret_cast<u8*>(0x43e310u + 0x3u) = static_cast<u8>(val);
}

// DECOMP_FUNC(0x001ab8c8, 16)
extern "C" u32 func_001ab8c8() {
    return *reinterpret_cast<const u32*>(0x433278u);
}

// DECOMP_FUNC(0x001db7f4, 16)
extern "C" u32 func_001db7f4() {
    return *reinterpret_cast<const u32*>(0x4651e8u + 0x10u);
}

// DECOMP_FUNC(0x00100238, 20)
extern "C" __attribute__((naked)) void crt_func_00100238() {
    asm volatile(
        ".thumb\n"
        "movs r2, r1\n"
        "movs r1, r0\n"
        "push {r4, lr}\n"
        "ldr r0, [pc, #8]\n"
        ".hword 0xf1c6 @ bl#0x2c6af2\n"
        ".hword 0xfc57 @ bl (continued)\n"
        "pop {r4, pc}\n"
        ".hword 0x0000 @ tail data\n"
        ".hword 0xfcb4 @ tail data\n"
        ".hword 0x004e @ tail data\n"
        ".arm\n"
    );
}

// DECOMP_FUNC(0x0010fa60, 20)
extern "C" u32 __h18_lift_0010fa60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010fa60");
extern "C" u32 __h18_lift_0010fa60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_get_tls();
    r1 = 0x44e7acu;
    _cfg_wr32((r1 + 0x4u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011001c, 20)
extern "C" u32 __h18_lift_0011001c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011001c");
extern "C" u32 __h18_lift_0011001c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e3b0u;
    _cfg_wr32((r2 + 0x2cu), r0);
    r2 = (r2 + 0x2cu);
    _cfg_wr32((r2 + 0x40u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110030, 20)
extern "C" u32 __h18_lift_00110030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110030");
extern "C" u32 __h18_lift_00110030(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e3b0u;
    _cfg_wr32((r2 + 0x20u), r0);
    r2 = (r2 + 0x20u);
    _cfg_wr32((r2 + 0x40u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d00c, 20)
extern "C" void func_0011d00c() {
    *reinterpret_cast<u8*>(0x471a70u + 0x1u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x0011d2ec, 20)
extern "C" void func_0011d2ec() {
    *reinterpret_cast<u8*>(0x465690u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x00129cbc, 20)
extern "C" u32 battle_func_00129cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x471a70u + 0xcu)));
    return t0;
}

// DECOMP_FUNC(0x0012a28c, 20)
extern "C" void func_0012a28c() {
    *reinterpret_cast<u8*>(0x44e380u + 0x9u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x0013afa4, 20)
extern "C" void func_0013afa4() {
    *reinterpret_cast<u8*>(0x44e380u + 0x8u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x0013afc8, 20)
extern "C" void func_0013afc8() {
    *reinterpret_cast<u8*>(0x44e380u + 0x8u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x0013afdc, 20)
extern "C" void func_0013afdc() {
    *reinterpret_cast<u8*>(0x44e380u + 0x7u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x0013b000, 20)
extern "C" void func_0013b000() {
    *reinterpret_cast<u8*>(0x44e380u + 0x7u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x0013b1cc, 20)
extern "C" void func_0013b1cc() {
    *reinterpret_cast<u8*>(0x44e380u + 0x3u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x0013b1fc, 20)
extern "C" void func_0013b1fc() {
    *reinterpret_cast<u8*>(0x44e380u + 0x2u) = static_cast<u8>(0x0u);
}

// DECOMP_FUNC(0x00145774, 20)
extern "C" u32 __h18_lift_00145774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00145774");
extern "C" u32 __h18_lift_00145774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44ea58u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x84u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158524, 20)
extern "C" u32 func_00158524(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4ea494u + (a0 << 0x1u));
    *reinterpret_cast<u16*>(t0) = static_cast<u16>(a1);
    return t0;
}

// DECOMP_FUNC(0x0015eef8, 20)
extern "C" u32 __h18_lift_0015eef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015eef8");
extern "C" u32 __h18_lift_0015eef8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015ef08; }
    return __h18_call_0015f0b8(r0, r1, r2, r3);
L_0015ef08:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0018af58, 20)
extern "C" void engine_func_0018af58() {
    *reinterpret_cast<u8*>(0x446fd0u) = static_cast<u8>(0x1u);
}

// DECOMP_FUNC(0x0018bfd8, 20)
extern "C" u32 __h18_lift_0018bfd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0018bfd8");
extern "C" u32 __h18_lift_0018bfd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e2a8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16(r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001921e4, 20)
extern "C" u32 func_001921e4() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x44e050u) + 0x18u);
}

// DECOMP_FUNC(0x001e18ec, 20)
extern "C" u32 __h18_lift_001e18ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e18ec");
extern "C" u32 __h18_lift_001e18ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e18fc; }
    return __h18_call_001e18c4(r0, r1, r2, r3);
L_001e18fc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fb434, 20)
extern "C" s32 script_vm_func_001fb434() {
    return *reinterpret_cast<const s8*>(*reinterpret_cast<const u32*>(0x448c20u) + 0x9u);
}

// DECOMP_FUNC(0x00113104, 24)
extern "C" u32 __h18_lift_00113104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00113104");
extern "C" u32 __h18_lift_00113104(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4c6290u;
    _cfg_wr32((r3 + 0x170u), r2);
    r3 = (r3 + 0x170u);
    r3 = (r3) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121d58, 24)
extern "C" u32 ui_func_00121d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00131420(a0, a1, a2, a3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x421d58u);
    return t0;
}

// DECOMP_FUNC(0x0012342c, 24)
extern "C" u32 func_0012342c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4c6290u + 0x9cu)));
    if (t0 != 0x0u) { *reinterpret_cast<u32*>((t0 + 0x38u)) = static_cast<u32>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00129c58, 24)
extern "C" u32 __h18_lift_00129c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00129c58");
extern "C" u32 __h18_lift_00129c58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x471a70u;
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd8s((r0 + 0x75u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152d64, 24)
extern "C" u32 script_vm_func_00152d64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b74u + (a0 << 0x2u))));
    u32 t1 = (t0 & ~(0x1u));
    *reinterpret_cast<u32*>((0x464b74u + (a0 << 0x2u))) = static_cast<u32>(t1);
    return a0;
}

// DECOMP_FUNC(0x00158350, 24)
extern "C" u32 __h18_lift_00158350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158350");
extern "C" u32 __h18_lift_00158350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x20u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001583ec, 24)
extern "C" u32 __h18_lift_001583ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001583ec");
extern "C" u32 __h18_lift_001583ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158418, 24)
extern "C" u32 __h18_lift_00158418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158418");
extern "C" u32 __h18_lift_00158418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158430, 24)
extern "C" u32 __h18_lift_00158430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158430");
extern "C" u32 __h18_lift_00158430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001584dc, 24)
extern "C" u32 __h18_lift_001584dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001584dc");
extern "C" u32 __h18_lift_001584dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x48u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001584f4, 24)
extern "C" u32 __h18_lift_001584f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001584f4");
extern "C" u32 __h18_lift_001584f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x50u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015850c, 24)
extern "C" u32 __h18_lift_0015850c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015850c");
extern "C" u32 __h18_lift_0015850c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x40u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00158658, 24)
extern "C" u32 __h18_lift_00158658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158658");
extern "C" u32 __h18_lift_00158658(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x40b7b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _a = (r2 + 0x28u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002a213c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ad8d4, 24)
extern "C" u32 script_vm_func_001ad8d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43dd38u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x10u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x001b0ae8, 24)
extern "C" u32 ui_func_001b0ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x432fe0u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x001c34e8, 24)
extern "C" u32 func_001c34e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1c000u);
    u32 t2 = (t1 + 0x2b80u);
    return t2;
}

// DECOMP_FUNC(0x001c3588, 24)
extern "C" u32 __h18_lift_001c3588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001c3588");
extern "C" u32 __h18_lift_001c3588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x660u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001c35a0, 24)
extern "C" u32 __h18_lift_001c35a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c35a0");
extern "C" u32 __h18_lift_001c35a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcb0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x664u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db538, 24)
extern "C" u32 script_vm_func_001db538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b74u + (a0 << 0x2u))));
    u32 t1 = (t0 | 0x1u);
    *reinterpret_cast<u32*>((0x464b74u + (a0 << 0x2u))) = static_cast<u32>(t1);
    return a0;
}

// DECOMP_FUNC(0x001e2860, 24)
extern "C" u32 func_001e2860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0025c294(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((0x447620u + t0)));
    return t1;
}

// DECOMP_FUNC(0x001ea7f0, 24)
extern "C" u32 script_vm_func_001ea7f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 < 0xbu) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x1ea804u))) : (a1);
    u32 t1 = (a0 < 0xbu) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + a0)))) : (a0);
    u32 t2 = (a0 >= 0xbu) ? (0x50u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x001ed164, 24)
extern "C" u32 func_001ed164(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (0x478000u + (t1 << 0x3u));
    return t2;
}

// DECOMP_FUNC(0x001f2f40, 24)
extern "C" u32 camp_func_001f2f40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x420u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x001fe3b8, 24)
extern "C" u32 script_vm_func_001fe3b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 < 0xbu) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x1fe3ccu))) : (a1);
    u32 t1 = (a0 < 0xbu) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + a0)))) : (a0);
    u32 t2 = (a0 >= 0xbu) ? (0x32u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x001ffadc, 24)
extern "C" u32 camp_func_001ffadc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dad0u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00111f04, 28)
extern "C" u32 func_00111f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4655c0u));
    u32 t1 = (t0 != 0x0u) ? (0x0u) : (t0);
    if (t0 != 0x0u) { *reinterpret_cast<u32*>(0x4655c0u) = static_cast<u32>(t1); }
    return 0x4655c0u;
}

// DECOMP_FUNC(0x0011239c, 28)
extern "C" u32 func_0011239c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e32cu));
    u32 t1 = (t0 != 0x0u) ? (0x0u) : (t0);
    if (t0 != 0x0u) { *reinterpret_cast<u32*>(0x44e32cu) = static_cast<u32>(t1); }
    return 0x44e32cu;
}

// DECOMP_FUNC(0x001182c0, 28)
extern "C" u32 __h18_lift_001182c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001182c0");
extern "C" u32 __h18_lift_001182c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = (r2) & ~(0xffu);
    r2 = 0x464d48u;
    _cfg_wr32((r2 + 0xcu), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00139230, 28)
extern "C" u32 __h18_lift_00139230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139230");
extern "C" u32 __h18_lift_00139230(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00128cbc(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00139248; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002bce48(r0, r1, r2, r3);
L_00139248:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013af88, 28)
extern "C" u32 __h18_lift_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88");
extern "C" u32 __h18_lift_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    r0 = 0x4e6c5cu;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00195408, 28)
extern "C" u32 script_vm_func_00195408(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24000u);
    u32 t2 = (t1 + 0xbb0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x001ab8ac, 28)
extern "C" u32 func_001ab8ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (0x478000u + (t1 << 0x3u));
    u32 t3 = (t2 + 0xbcu);
    return t3;
}

// DECOMP_FUNC(0x001c05f4, 28)
extern "C" u32 engine_func_001c05f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x432ce0u + 0x4u)));
    u32 t1 = (static_cast<s32>(t0) < static_cast<s32>(0x0u)) ? (0x0u) : (t0);
    u32 t2 = (static_cast<s32>(t0) >= static_cast<s32>(0x0u)) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x001db4e4, 28)
extern "C" u32 __h18_lift_001db4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001db4e4");
extern "C" u32 __h18_lift_001db4e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465108u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001db4f8; }
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
L_001db4f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eca68, 28)
extern "C" u32 func_001eca68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(0x5u);
    *reinterpret_cast<u16*>((t0 + 0x18u)) = static_cast<u16>(a0);
    return a0;
}
