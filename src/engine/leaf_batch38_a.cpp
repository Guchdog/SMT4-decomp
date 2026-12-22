#include "types.h"

#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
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
extern "C" __attribute__((naked)) void func_00138e38() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x03, 0x20, 0xa0, 0xe3, 0x00, 0x10, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void battle_func_001423c0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x42, 0x10, 0xa0, 0xe3, 0x00, 0x10, 0x80, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void func_00152218() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x04, 0x00, 0x90, 0xe5, 0x00, 0x30, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0015a044, 12)
extern "C" __attribute__((naked)) void func_0015a044() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xe0, 0xe3, 0xbc, 0x16, 0xc0, 0xe1\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0015e840, 12)
extern "C" __attribute__((naked)) void func_0015e840() {
    asm volatile(
        ".arm\n"
        ".byte 0x56, 0x20, 0xd0, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0015e930, 12)
extern "C" __attribute__((naked)) void func_0015e930() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x21, 0xd0, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0019fb4c, 12)
extern "C" __attribute__((naked)) void engine_func_0019fb4c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x00, 0x00, 0x51, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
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
extern "C" __attribute__((naked)) void func_00201480() {
    asm volatile(
        ".arm\n"
        ".byte 0xd0, 0xc0, 0xd2, 0xe1, 0x04, 0x00, 0x5c, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0xa1\n"
    );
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
extern "C" __attribute__((naked)) void ui_func_0020fe84() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0020ffa0, 12)
extern "C" __attribute__((naked)) void ui_func_0020ffa0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x58, 0x10, 0x90, 0xe5, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x002105f4, 12)
extern "C" __attribute__((naked)) void script_vm_func_002105f4() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x01, 0x00, 0x50, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x11\n"
    );
}

// DECOMP_FUNC(0x00212128, 12)
extern "C" __attribute__((naked)) void func_00212128() {
    asm volatile(
        ".arm\n"
        ".byte 0xd0, 0xc0, 0xd2, 0xe1, 0x04, 0x00, 0x5c, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0xa1\n"
    );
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
extern "C" __attribute__((naked)) void engine_func_00257e60() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x00, 0x00, 0x51, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0025a268, 12)
extern "C" __attribute__((naked)) void ui_func_0025a268() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002626f0, 12)
extern "C" __attribute__((naked)) void camp_func_002626f0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0xb6, 0x24, 0xd2, 0xe1, 0xb6, 0x14, 0xd1, 0xe1\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00263778, 12)
extern "C" __attribute__((naked)) void ui_func_00263778() {
    asm volatile(
        ".arm\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x00, 0x00, 0xa0, 0x23\n"
        ".byte 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x0026f474, 12)
extern "C" __attribute__((naked)) void camp_func_0026f474() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x00, 0x00, 0x51, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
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
extern "C" __attribute__((naked)) void ui_func_00287298() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002872a4, 12)
extern "C" __attribute__((naked)) void ui_func_002872a4() {
    asm volatile(
        ".arm\n"
        ".byte 0x34, 0x10, 0x90, 0xe5, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x00294174, 12)
extern "C" __attribute__((naked)) void engine_func_00294174() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x09, 0x80, 0xe2, 0x94, 0x03, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void ui_func_0029bda8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002a2afc, 12)
extern "C" __attribute__((naked)) void func_002a2afc() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x00, 0x00, 0x52, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002a5a48, 12)
extern "C" __attribute__((naked)) void ui_func_002a5a48() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void script_vm_func_002adb34() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x03, 0x0a, 0x80, 0xe2, 0x74, 0x00, 0x80, 0xe2\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002af624, 12)
extern "C" __attribute__((naked)) void engine_func_002af624() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x41, 0xe0, 0x03, 0x00, 0xc0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b5064, 12)
extern "C" __attribute__((naked)) void func_002b5064() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x80, 0xe2, 0xcc, 0x30, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b7770, 12)
extern "C" __attribute__((naked)) void func_002b7770() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x77, 0x0f, 0x80, 0xe2, 0x04, 0x10, 0x81, 0xe2\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void func_00111f20() {
    asm volatile(
        ".arm\n"
        ".byte 0x34, 0x03, 0x9f, 0xe5, 0x00, 0x10, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x001316a4, 16)
extern "C" __attribute__((naked)) void func_001316a4() {
    asm volatile(
        ".arm\n"
        ".byte 0x2c, 0x24, 0x90, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0x01\n"
    );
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
extern "C" __attribute__((naked)) void func_00146df8() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x40, 0x2d, 0xe9, 0x0b, 0x9a, 0x05, 0xeb\n"
        ".byte 0x10, 0x40, 0xbd, 0xe8, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0014c978, 16)
extern "C" __attribute__((naked)) void battle_func_0014c978() {
    asm volatile(
        ".arm\n"
        ".byte 0x34, 0x24, 0x90, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0x01\n"
    );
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
extern "C" __attribute__((naked)) void camp_func_001adc68() {
    asm volatile(
        ".arm\n"
        ".byte 0x24, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00221650, 16)
extern "C" __attribute__((naked)) void func_00221650() {
    asm volatile(
        ".arm\n"
        ".byte 0x1c, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002273ac, 16)
extern "C" __attribute__((naked)) void nn_sdk_func_002273ac() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x40, 0x2d, 0xe9, 0xcc, 0xc3, 0x00, 0xeb\n"
        ".byte 0x10, 0x40, 0xbd, 0xe8, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002273e0, 16)
extern "C" __attribute__((naked)) void func_002273e0() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x40, 0x2d, 0xe9, 0xbf, 0xc3, 0x00, 0xeb\n"
        ".byte 0x10, 0x40, 0xbd, 0xe8, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0023399c, 16)
extern "C" __attribute__((naked)) void engine_func_0023399c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x84, 0x10, 0xc0, 0xe5\n"
        ".byte 0x74, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void func_00239098() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x30, 0x90, 0xe5, 0x00, 0x00, 0x53, 0xe3\n"
        ".byte 0x30, 0x00, 0x9f, 0x05, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00240650, 16)
extern "C" u32 engine_func_00240650(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0027f3d4(a0, a1, 0x20u, 0x2d0380u);
}

// DECOMP_FUNC(0x00241ae0, 16)
extern "C" __attribute__((naked)) void camp_func_00241ae0() {
    asm volatile(
        ".arm\n"
        ".byte 0x38, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00243e7c, 16)
extern "C" __attribute__((naked)) void func_00243e7c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x24, 0x10, 0x80, 0xe2\n"
        ".byte 0xb8, 0x20, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void func_002582f8() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x10, 0x9f, 0xe5, 0x04, 0x10, 0x91, 0xe5\n"
        ".byte 0x11, 0xff, 0x2f, 0xe1, 0x78, 0xe9, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x002672a0, 16)
extern "C" __attribute__((naked)) void script_vm_func_002672a0() {
    asm volatile(
        ".arm\n"
        ".byte 0x4c, 0xc0, 0x9f, 0xe5, 0x00, 0xc0, 0x9c, 0xe5\n"
        ".byte 0x00, 0x00, 0x5c, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00269748, 16)
extern "C" __attribute__((naked)) void engine_func_00269748() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x20, 0xa0, 0xe1, 0x01, 0x00, 0xa0, 0xe1\n"
        ".byte 0x14, 0x10, 0x82, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0026cad4, 16)
extern "C" __attribute__((naked)) void script_vm_func_0026cad4() {
    asm volatile(
        ".arm\n"
        ".byte 0x48, 0x01, 0x9f, 0xe5, 0x00, 0x10, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0027e658, 16)
extern "C" __attribute__((naked)) void battle_func_0027e658() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x02, 0x30, 0xa0, 0xe1, 0xf0, 0x26, 0xd1, 0xe1\n"
        ".byte 0x05, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00284a98, 16)
extern "C" __attribute__((naked)) void func_00284a98() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x10, 0x9f, 0xe5, 0x00, 0x10, 0x91, 0xe5\n"
        ".byte 0x11, 0xff, 0x2f, 0xe1, 0x78, 0xe9, 0x44, 0x00\n"
    );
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
extern "C" __attribute__((naked)) void func_00292300() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xa0, 0xe1, 0x01, 0x20, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xe0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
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
extern "C" __attribute__((naked)) void ui_func_002a464c() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0xbd, 0x10, 0xb5, 0x04, 0x00, 0x22, 0xf0\n"
        ".byte 0xf6, 0xe8, 0x04, 0x60, 0x10, 0xbd, 0xff, 0xff\n"
    );
}

// DECOMP_FUNC(0x002a8978, 16)
extern "C" __attribute__((naked)) void func_002a8978() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x84, 0x10, 0x90, 0x15\n"
        ".byte 0x01, 0x00, 0x71, 0x13, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002aa224, 16)
extern "C" __attribute__((naked)) void camp_func_002aa224() {
    asm volatile(
        ".arm\n"
        ".byte 0x3c, 0x24, 0x90, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002ac350, 16)
extern "C" __attribute__((naked)) void engine_func_002ac350() {
    asm volatile(
        ".arm\n"
        ".byte 0x45, 0x10, 0xd0, 0xe5, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002ac384, 16)
extern "C" __attribute__((naked)) void engine_func_002ac384() {
    asm volatile(
        ".arm\n"
        ".byte 0x45, 0x10, 0xd0, 0xe5, 0x00, 0x00, 0x51, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002b5048, 16)
extern "C" __attribute__((naked)) void func_002b5048() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xe0, 0xe3, 0x34, 0x10, 0xa0, 0xe5\n"
        ".byte 0x04, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b77a8, 16)
extern "C" __attribute__((naked)) void func_002b77a8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x00, 0xa0, 0xe1, 0x00, 0x10, 0xa0, 0xe3\n"
        ".byte 0x14, 0x10, 0x80, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b8b44, 16)
extern "C" __attribute__((naked)) void battle_func_002b8b44() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x20, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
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
extern "C" __attribute__((naked)) void engine_func_0011bc90() {
    asm volatile(
        ".arm\n"
        ".byte 0x6c, 0x00, 0x9f, 0xe5, 0x14, 0x00, 0xd0, 0xe5\n"
        ".byte 0x01, 0x00, 0x10, 0xe3, 0x00, 0x00, 0xa0, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x11\n"
    );
}

// DECOMP_FUNC(0x0011bd08, 20)
extern "C" __attribute__((naked)) void engine_func_0011bd08() {
    asm volatile(
        ".arm\n"
        ".byte 0x64, 0x00, 0x9f, 0xe5, 0x14, 0x00, 0xd0, 0xe5\n"
        ".byte 0x01, 0x00, 0x10, 0xe3, 0x00, 0x00, 0xa0, 0x13\n"
        ".byte 0x1e, 0xff, 0x2f, 0x11\n"
    );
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
extern "C" __attribute__((naked)) void func_00138274() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x40, 0x2d, 0xe9, 0x5a, 0xbf, 0xff, 0xeb\n"
        ".byte 0x6c, 0xbf, 0xff, 0xeb, 0x10, 0x40, 0xbd, 0xe8\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0014dab4, 20)
extern "C" __attribute__((naked)) void func_0014dab4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x10, 0xa0, 0xe3, 0x28, 0x10, 0xc0, 0xe5\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x38, 0x00, 0x80, 0xe2\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00152af8, 20)
extern "C" __attribute__((naked)) void script_vm_func_00152af8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0x90, 0xe5, 0x02, 0x16, 0x81, 0xe3\n"
        ".byte 0x00, 0x10, 0x80, 0xe5, 0x08, 0x00, 0x90, 0xe5\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00158294, 20)
extern "C" __attribute__((naked)) void func_00158294() {
    asm volatile(
        ".arm\n"
        ".byte 0x50, 0xc0, 0xd0, 0xe5, 0x00, 0x00, 0x5c, 0xe3\n"
        ".byte 0x00, 0x00, 0x51, 0x13, 0x00, 0x00, 0xa0, 0x03\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0015d14c, 20)
extern "C" __attribute__((naked)) void func_0015d14c() {
    asm volatile(
        ".arm\n"
        ".byte 0x01, 0x01, 0x90, 0xe7, 0x02, 0x10, 0xa0, 0xe1\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1, 0x68, 0x00, 0x90, 0xe5\n"
        ".byte 0x53, 0x04, 0x00, 0xea\n"
    );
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
