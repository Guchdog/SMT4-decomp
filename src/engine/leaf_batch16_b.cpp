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


// DECOMP_FUNC(0x00262b28, 24)
extern "C" u32 __h18_lift_00262b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262b28");
extern "C" u32 __h18_lift_00262b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262b3c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00262b3c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6e68, 28)
extern "C" u32 __h18_lift_003e6e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6e68");
extern "C" u32 __h18_lift_003e6e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e6e80; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003e6e80:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00100c4c, 40)
extern "C" __attribute__((naked, target("thumb"))) void crt_func_00100c4c() {
    asm volatile(
        "push {r4, r5, lr}\n"
        "movs r5, r0\n"
        ".L_16b_00100c4c_00100c50:\n"
        "movs r2, r5\n"
        "movs r3, r1\n"
        ".L_16b_00100c4c_00100c54:\n"
        "ldrb r0, [r2]\n"
        "ldrb r4, [r3]\n"
        "adds r2, r2, #1\n"
        "adds r3, r3, #1\n"
        "cmp r0, #0\n"
        "beq .L_16b_00100c4c_00100c64\n"
        "cmp r0, r4\n"
        "beq .L_16b_00100c4c_00100c54\n"
        ".L_16b_00100c4c_00100c64:\n"
        "cmp r4, #0\n"
        "beq .L_16b_00100c4c_00100c70\n"
        "cmp r0, #0\n"
        "beq .L_16b_00100c4c_00100c72\n"
        "adds r5, r5, #1\n"
        "b .L_16b_00100c4c_00100c50\n"
        ".L_16b_00100c4c_00100c70:\n"
        "movs r0, r5\n"
        ".L_16b_00100c4c_00100c72:\n"
        "pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x00138294, 56)
extern "C" __attribute__((naked)) void func_00138294() {
    asm volatile(
        "mov r2, #0\n"
        "mov r1, r0\n"
        "ldr r0, [pc, #0x10]\n"
        "ldr r0, [r0]\n"
        "ldr r3, [r0]\n"
        "ldr r3, [r3, #0xc]\n"
        "ldr lr, [pc, #4]\n"
        "bx r3\n"
        ".word 0x0044e7ac\n"
        ".word 0x001448f8\n"
        ".L_16b_00138294_001382bc:\n"
        "subs r0, r0, #2\n"
        "nop\n"
        "bgt .L_16b_00138294_001382bc\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00141478, 64)
extern "C" u32 engine_func_00141478(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001414ac; }
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C || Z) { goto L_001414b0; }
    r2 = (r0) + ((r2 << 3u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_001414b0; }
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
L_001414ac:;
    return r0;
L_001414b0:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033854c, 64)
extern "C" u32 ui_func_0033854c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
L_00338550:;
    r3 = (r0) + ((r2 << 1u));
    r3 = (r3) + (0x2100u);
    r3 = _cfg_rd16s((r3 + 0xdcu));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { goto L_00338578; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033857c; }
    r0 = (r0) + ((r2 << 1u));
    r0 = (r0) + (0x2100u);
    _cfg_wr16((r0 + 0xdcu), r1);
L_00338578:;
    return r0;
L_0033857c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_00338550; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00361c24, 64)
extern "C" u32 __h18_lift_00361c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361c24");
extern "C" u32 __h18_lift_00361c24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00361c54; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00361c54:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d9dcc, 68)
extern "C" u32 __h18_lift_003d9dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d9dcc");
extern "C" u32 __h18_lift_003d9dcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    r3 = r2;
L_003d9dd4:;
    r1 = (r2) + ((r2 << 2u));
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x190u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9e00; }
    r12 = _cfg_rd32(r1);
    r12 = (r12) | (0x2u);
    _cfg_wr32(r1, r12);
    r1 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r3);
L_003d9e00:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9dd4; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027dc58, 72)
extern "C" u32 __h18_lift_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58");
extern "C" u32 __h18_lift_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
L_0027dc5c:;
    r3 = (r0) + ((r2 << 2u));
    r3 = (r3) + (0x2000u);
    r3 = _cfg_rd32((r3 + 0x134u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027dc8c; }
    r3 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0027dc8c; }
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x134u));
    return r0;
L_0027dc8c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0027dc5c; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003684e0, 72)
extern "C" u32 __h18_lift_003684e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003684e0");
extern "C" u32 __h18_lift_003684e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368524; }
    r1 = (r1) + (0x164u);
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00368524; }
L_00368504:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_00368504; }
L_00368524:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003932b4, 72)
extern "C" u32 __h18_lift_003932b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003932b4");
extern "C" u32 __h18_lift_003932b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r0) + ((r1 << 3u));
    r2 = _cfg_rd32((r1 + 0x160u));
    r1 = _cfg_rd32((r1 + 0x164u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003932dc; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003932f8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003932f8; }
L_003932dc:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003932f0; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003932f0:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003932f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120a7c, 76)
extern "C" __attribute__((naked)) void func_00120a7c() {
    asm volatile(
        "push {r4, lr}\n"
        "vpush {d8, d9}\n"
        "vmov.f64 d8, d0\n"
        "vmov.f64 d9, d1\n"
        "ldr r0, [r0, #0x260]\n"
        "ldr r1, [r0]\n"
        "ldr r1, [r1, #0x10]\n"
        "blx r1\n"
        "cmp r0, #0\n"
        "beq .L_16b_00120a7c_00120ab0\n"
        "ldr r1, [r0]\n"
        "tst r1, #0x20000000\n"
        "moveq r0, #0\n"
        ".L_16b_00120a7c_00120ab0:\n"
        "vstr s16, [r0, #0x10]\n"
        "vstr s17, [r0, #0xc]\n"
        "add r0, r0, #4\n"
        "vstmia r0, {s18, s19}\n"
        "vpop {d8, d9}\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002342b8, 76)
extern "C" u32 __h18_lift_002342b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002342b8");
extern "C" u32 __h18_lift_002342b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r6 = (r4) + (0x224u);
    r5 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x10u));
    _cfg_wr32((r4 + 0x234u), r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r2 = (r4) + (0x4u);
    r0 = 0x13u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r4 + 0x208u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00234300; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x208u), r5);
L_00234300:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035256c, 76)
extern "C" u32 __h18_lift_0035256c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035256c");
extern "C" u32 __h18_lift_0035256c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = _cfg_get_tls();
    r0 = 0x100a0000u;
    _cfg_wr32((r4 + 0x80u), r0);
    r4 = (r4 + 0x80u);
    r0 = 0x472a58u;
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_003525a4; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_003525a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128f58, 80)
extern "C" u32 __h18_lift_00128f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128f58");
extern "C" u32 __h18_lift_00128f58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32((r0 + 0x18u));
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r12) + (r3);
    if (N != V) { goto L_00128fa0; }
    r12 = _cfg_rd32((r2 + 0x14u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!C || Z) { goto L_00128fa0; }
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1) + (r2);
    r1 = _cfg_add_f(r1, 0x14u, N, Z, C, V);
    if (Z) { goto L_00128fa0; }
    r0 = _cfg_rd32((r0 + 0x24u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + (r3);
    r0 = (r0) + (r1);
    return r0;
L_00128fa0:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153940, 80)
extern "C" u32 __h18_lift_00153940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153940");
extern "C" u32 __h18_lift_00153940(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = _cfg_get_tls();
    r1 = 0x180000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0015398c; }
    r0 = (r4) + (0x8u);
    r6 = (r4) + (0x18u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((r4 + 0x24u));
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r5 + 0x1cu), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r5 = (r5) + (0x10u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
L_0015398c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034f058, 80)
extern "C" u32 __h18_lift_0034f058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f058");
extern "C" u32 __h18_lift_0034f058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x58u));
    r3 = _cfg_rd32((r0 + 0x5cu));
    r2 = 0x0u;
    r3 = (r1) - (r3);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = r2;
    if (!C || Z) { goto L_0034f0a0; }
L_0034f074:;
    r12 = _cfg_rd32((r0 + 0x5cu));
    r12 = (r12) + (r1);
    r12 = (r12) & (0x3u);
    r12 = (r12) + ((r12 << 2u));
    r12 = (r0) + ((r12 << 2u));
    r12 = _cfg_rd8((r12 + 0x18u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x1u); }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!C) { goto L_0034f074; }
L_0034f0a0:;
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001414b8, 84)
extern "C" u32 __h18_lift_001414b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001414b8");
extern "C" u32 __h18_lift_001414b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r3); }
    if (!Z) { (void)_cfg_sub_f(r12, r2, N, Z, C, V); }
    if (!C || Z) { goto L_00141504; }
    r2 = (r3) + ((r2 << 3u));
    r2 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_add_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_00141504; }
    r3 = _cfg_rd32(r2);
    _cfg_wr32(r1, r3);
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = (r0) + (r2); }
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x1u;
    return r0;
L_00141504:;
    r0 = 0x0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003623b8, 84)
extern "C" __attribute__((naked)) void func_003623b8() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r0, [r1]\n"
        "mov r4, r1\n"
        "mov r1, r5\n"
        "ldr r2, [r0, #0x3c]\n"
        "mov r0, r4\n"
        "blx r2\n"
        "add r0, r5, #0x10\n"
        "mov r6, r4\n"
        "ldrd r4, r5, [r0, #8]\n"
        "b .L_16b_003623b8_003623fc\n"
        ".L_16b_003623b8_003623e8:\n"
        "ldr r1, [r0]\n"
        "ldr r2, [r1, #0x10]\n"
        "mov r1, r6\n"
        "blx r2\n"
        "add r4, r4, #4\n"
        ".L_16b_003623b8_003623fc:\n"
        "cmp r4, r5\n"
        "ldrne r0, [r4]\n"
        "bne .L_16b_003623b8_003623e8\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00364004, 84)
extern "C" __attribute__((naked)) void func_00364004() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r0, [r1]\n"
        "mov r4, r1\n"
        "mov r1, r5\n"
        "ldr r2, [r0, #0x2c]\n"
        "mov r0, r4\n"
        "blx r2\n"
        "add r0, r5, #0x10\n"
        "mov r6, r4\n"
        "ldrd r4, r5, [r0, #8]\n"
        "b .L_16b_00364004_00364048\n"
        ".L_16b_00364004_00364034:\n"
        "ldr r1, [r0]\n"
        "ldr r2, [r1, #0x10]\n"
        "mov r1, r6\n"
        "blx r2\n"
        "add r4, r4, #4\n"
        ".L_16b_00364004_00364048:\n"
        "cmp r4, r5\n"
        "ldrne r0, [r4]\n"
        "bne .L_16b_00364004_00364034\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00366504, 84)
extern "C" __attribute__((naked)) void func_00366504() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r0, [r1]\n"
        "mov r4, r1\n"
        "mov r1, r5\n"
        "ldr r2, [r0, #0x10]\n"
        "mov r0, r4\n"
        "blx r2\n"
        "add r0, r5, #0x10\n"
        "mov r6, r4\n"
        "ldrd r4, r5, [r0, #8]\n"
        "b .L_16b_00366504_00366548\n"
        ".L_16b_00366504_00366534:\n"
        "ldr r1, [r0]\n"
        "ldr r2, [r1, #0x10]\n"
        "mov r1, r6\n"
        "blx r2\n"
        "add r4, r4, #4\n"
        ".L_16b_00366504_00366548:\n"
        "cmp r4, r5\n"
        "ldrne r0, [r4]\n"
        "bne .L_16b_00366504_00366534\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00367fb8, 84)
extern "C" __attribute__((naked)) void func_00367fb8() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r0, [r1]\n"
        "mov r4, r1\n"
        "mov r1, r5\n"
        "ldr r2, [r0, #0x40]\n"
        "mov r0, r4\n"
        "blx r2\n"
        "add r0, r5, #0x10\n"
        "mov r6, r4\n"
        "ldrd r4, r5, [r0, #8]\n"
        "b .L_16b_00367fb8_00367ffc\n"
        ".L_16b_00367fb8_00367fe8:\n"
        "ldr r1, [r0]\n"
        "ldr r2, [r1, #0x10]\n"
        "mov r1, r6\n"
        "blx r2\n"
        "add r4, r4, #4\n"
        ".L_16b_00367fb8_00367ffc:\n"
        "cmp r4, r5\n"
        "ldrne r0, [r4]\n"
        "bne .L_16b_00367fb8_00367fe8\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00371d14, 84)
extern "C" __attribute__((naked)) void func_00371d14() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r0, [r1]\n"
        "mov r4, r1\n"
        "mov r1, r5\n"
        "ldr r2, [r0, #0x18]\n"
        "mov r0, r4\n"
        "blx r2\n"
        "add r0, r5, #0x10\n"
        "mov r6, r4\n"
        "ldrd r4, r5, [r0, #8]\n"
        "b .L_16b_00371d14_00371d58\n"
        ".L_16b_00371d14_00371d44:\n"
        "ldr r1, [r0]\n"
        "ldr r2, [r1, #0x10]\n"
        "mov r1, r6\n"
        "blx r2\n"
        "add r4, r4, #4\n"
        ".L_16b_00371d14_00371d58:\n"
        "cmp r4, r5\n"
        "ldrne r0, [r4]\n"
        "bne .L_16b_00371d14_00371d44\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00379430, 84)
extern "C" u32 func_00379430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0x10eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00379480; }
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x10eu), r1);
    r3 = _cfg_rd8((r0 + 0x10du));
    r2 = r1;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00379480; }
L_00379454:;
    r3 = (r0) + ((r2 << 2u));
    r12 = (r0) + ((r2 << 3u));
    _cfg_wr32((r3 + 0x44u), r1);
    _cfg_wr32((r3 + 0x54u), r1);
    _cfg_wr32((r12 + 0x64u), r1);
    _cfg_wr32((r12 + 0x68u), r1);
    _cfg_wr32((r3 + 0x84u), r1);
    r3 = _cfg_rd8((r0 + 0x10du));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00379454; }
L_00379480:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003622b8, 88)
extern "C" u32 func_003622b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = 0x0u;
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N == V) { goto L_0036230c; }
L_003622d8:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003622f4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_003622f4:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = (r4) + (0x1u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r4, _cfg_asr32(r0, 2u), N, Z, C, V);
    if (N != V) { goto L_003622d8; }
L_0036230c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039916c, 88)
extern "C" __attribute__((naked)) void script_vm_func_0039916c() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "ldrb r0, [r0, #1]\n"
        "add r1, r4, r0, lsl #3\n"
        "ldr r0, [r1, #0xd8]\n"
        "ldr r1, [r1, #0xd4]\n"
        "tst r0, #1\n"
        "add r0, r4, r0, asr #1\n"
        "beq .L_16b_0039916c_00399198\n"
        "ldr r2, [r0]\n"
        "ldr r1, [r2, r1]\n"
        ".L_16b_0039916c_00399198:\n"
        "nop\n"
        "blx r1\n"
        "ldr r1, [r4, #0xc]\n"
        "add r0, r4, #0x900\n"
        "add r1, r1, #1\n"
        "str r1, [r4, #0xc]\n"
        "ldrsh r1, [r0, #0x42]\n"
        "cmp r1, #0\n"
        "subgt r1, r1, #1\n"
        "strhgt r1, [r0, #0x42]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003aa99c, 88)
extern "C" u32 __h18_lift_003aa99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aa99c");
extern "C" u32 __h18_lift_003aa99c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = (r0) + ((r1 << 3u));
    r2 = (r1) + (0x8000u);
    r2 = (r2) + (0x26c0u);
    r1 = (r1) + (0xa400u);
    r1 = (r1) + (0x2c4u);
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003aa9d4; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003aa9f0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aa9f0; }
L_003aa9d4:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0) + (_cfg_asr32(r1, 1u));
    if (Z) { goto L_003aa9e8; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + r2));
L_003aa9e8:;
    /* nop/hint */
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003aa9f0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dd378, 88)
extern "C" u32 func_003dd378(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_003dd380:;
    r12 = (r3) + ((r3 << 2u));
    r12 = (r0) + ((r12 << 3u));
    r4 = _cfg_rd32((r12 + 0x190u));
    r12 = (r12 + 0x190u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dd3b8; }
    r4 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { goto L_003dd3b8; }
    r4 = _cfg_rd32((r12 + 0x8u));
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_003dd3b8; }
    r0 = _cfg_rd32(r12);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003dd3b8:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dd380; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034cb90, 92)
extern "C" u32 func_0034cb90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0034cbe4; }
    r1 = _cfg_rd32((r2 + 0x14u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cbc4; }
    s[0] = _cfg_rd32((r1 + 0x38u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { r0 = 0x0u; }
L_0034cbc4:;
    r1 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034cbe8; }
    s[0] = _cfg_rd32((r1 + 0x38u));
    s[1] = _cfg_rd32((r1 + 0x48u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0034cbe8; }
L_0034cbe4:;
    r0 = 0x0u;
L_0034cbe8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6fb8, 92)
extern "C" u32 func_003e6fb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x218u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x21cu)); }
    if (!Z) { r2 = 0x1u; }
    if (Z) { goto L_003e6fe4; }
L_003e6fcc:;
    r3 = (r0) + ((r2 << 3u));
    r12 = _cfg_rd32((r3 + 0x218u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003e6fe8; }
    r0 = (r0) + ((r2 << 3u));
    r0 = _cfg_rd32((r0 + 0x21cu));
L_003e6fe4:;
    return r0;
L_003e6fe8:;
    r3 = _cfg_rd32((r3 + 0x220u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_003e7000; }
    r0 = (r0) + ((r2 << 3u));
    r0 = _cfg_rd32((r0 + 0x224u));
    return r0;
L_003e7000:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003e6fcc; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023cfec, 96)
extern "C" u32 __h18_lift_0023cfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cfec");
extern "C" u32 __h18_lift_0023cfec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r1 = 0x0u;
    r2 = 0xcu;
    r5 = (~(0x0u));
    r12 = (r0) + (0x1fc0u);
L_0023d000:;
    r3 = (r0) + ((r1 << 1u));
    r3 = (r3) + (0x2f00u);
    r4 = _cfg_rd16s((r3 + 0x6u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0023d038; }
    r6 = _cfg_rd32(r12);
    r7 = (r4) + ((r4 << 4u));
    r4 = (r7) + ((r4 << 6u));
    r4 = _cfg_rd32((r6 + (r4 << 3u)));
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0023d034; }
    _cfg_logic_f((r4) & (0x40u), N, Z);
    if (Z) { goto L_0023d038; }
L_0023d034:;
    _cfg_wr16((r3 + 0x6u), r5);
L_0023d038:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0023d000; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003704f0, 96)
extern "C" u32 __h18_lift_003704f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003704f0");
extern "C" u32 __h18_lift_003704f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r0;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0 + 0x8u);
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370538; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = (r5) + (0x8u);
    r0 = r4;
    if (!Z) { r2 = (r1) + (r3); }
    r1 = r2;
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00370538:;
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x00264670, 100)
extern "C" u32 __h18_lift_00264670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264670");
extern "C" u32 __h18_lift_00264670(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r8 = r4;
L_00264680:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_002646c4; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x18u), r8);
    if (!Z) { goto L_002646b8; }
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x14u), r1);
L_002646b8:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x10u), r1);
L_002646c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00264680; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8964, 100)
extern "C" u32 __h18_lift_003e8964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8964");
extern "C" u32 __h18_lift_003e8964(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x2u;
    r0 = r0;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r5 = (r1) + (0x8u);
    r0 = _cfg_rd32((r1 + 0x4u));
    r12 = 0x1u;
    r0 = (r0) & ~(0xfu);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_003e89c0; }
L_003e8990:;
    r6 = _cfg_rd32((r1 + 0x4u));
    r4 = r12;
    r7 = (r2) + ((r0 << 2u));
    r4 = (r4) | (r6);
    _cfg_wr32((r1 + 0x4u), r4);
    r4 = _cfg_rd32(r7);
    r8 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    r12 = (r12 << 1u);
    _cfg_wr32(r8, r4);
    if (!Z && (N == V)) { goto L_003e8990; }
L_003e89c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d534, 108)
extern "C" u32 __h18_lift_0014d534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d534");
extern "C" u32 __h18_lift_0014d534(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd16((r0 + 0x10u));
    r3 = (r0) + (0x14u);
    r5 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = 0x7800u;
    r1 = r0;
    if (Z || (N != V)) { goto L_0014d584; }
L_0014d558:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z) { goto L_0014d58c; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r3, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { goto L_0014d584; }
L_0014d584:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0014d58c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0014d558; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015bba0, 108)
extern "C" __attribute__((naked)) void func_0015bba0() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r1, [r0]\n"
        "mov r4, r0\n"
        "ldr r0, [r1, #0x2c]\n"
        "bic r0, r0, #8\n"
        "str r0, [r1, #0x2c]\n"
        "ldr r0, [r4]\n"
        "ldr r1, [r0, #0x60]\n"
        "cmp r1, #0\n"
        "beq .L_16b_0015bba0_0015bc08\n"
        "ldr r0, [r0, #0x80]\n"
        "ldr r2, [r0]\n"
        "ldr r2, [r2, #0xc]\n"
        "blx r2\n"
        "ldr r1, [r4]\n"
        "mov r0, #0\n"
        "str r0, [r1, #0x60]\n"
        "ldr r1, [r4]\n"
        "str r0, [r1, #0x64]\n"
        "ldr r1, [r4]\n"
        "ldr r2, [r1, #0x68]\n"
        "cmp r2, #0\n"
        "beq .L_16b_0015bba0_0015bc08\n"
        "str r0, [r1, #0x68]\n"
        "ldr r1, [r4]\n"
        "str r0, [r1, #0x6c]\n"
        ".L_16b_0015bba0_0015bc08:\n"
        "pop {r4, pc}\n"
    );
}
// DECOMP_FUNC(0x002a88dc, 108)
extern "C" __attribute__((naked)) void ui_func_002a88dc() {
    asm volatile(
        "push {r4, r5, r6, r7, r8, lr}\n"
        "mov r5, r1\n"
        "mov r6, r2\n"
        "ldr r0, [r0, #0x260]\n"
        "ldr r4, [sp, #0x18]\n"
        "mov r7, r3\n"
        "ldr r1, [r0]\n"
        "ldr r1, [r1, #0x14]\n"
        "blx r1\n"
        "cmp r0, #0\n"
        "beq .L_16b_002a88dc_002a8914\n"
        "ldr r1, [r0]\n"
        "tst r1, #0x20000000\n"
        "moveq r0, #0\n"
        ".L_16b_002a88dc_002a8914:\n"
        "cmp r5, #0\n"
        "ldrne r1, [r0, #0x10]\n"
        "strne r1, [r5]\n"
        "cmp r6, #0\n"
        "ldrne r1, [r0, #0xc]\n"
        "strne r1, [r6]\n"
        "cmp r7, #0\n"
        "ldrne r1, [r0, #4]\n"
        "strne r1, [r7]\n"
        "cmp r4, #0\n"
        "ldrne r0, [r0, #8]\n"
        "strne r0, [r4]\n"
        "pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x00140778, 112)
extern "C" u32 __h18_lift_00140778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140778");
extern "C" u32 __h18_lift_00140778(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0xcu), r1);
L_00140784:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_001407e4; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x80u;
    r2 = 0x0u;
L_001407a0:;
    r1 = (r4) + (0x4u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_001407d0; }
    r12 = _cfg_rd8((r0 - 0x54u));
    r1 = _cfg_rd32((r0 - 0x9cu));
    r1 = (r1) + (r12);
    { s32 _sv = static_cast<s32>(r1); r1 = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x7fu ? 0x7fu : static_cast<u32>(_sv)); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r0) - (0xecu); }
    r0 = _cfg_rd32(r0);
    if (!Z && (N == V)) { r3 = r1; }
    goto L_001407a0;
L_001407d0:;
    r1 = _cfg_rd32(r2);
    r0 = r2;
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_00140784;
L_001407e4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00396cb4, 112)
extern "C" u32 __h18_lift_00396cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00396cb4");
extern "C" u32 __h18_lift_00396cb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r8 = r4;
L_00396cc4:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396d14; }
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_00396d14; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r6 + 0x18u), r8);
    if (!Z) { goto L_00396d08; }
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x14u), r1);
L_00396d08:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r5 + 0x10u), r1);
L_00396d14:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00396cc4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013fc98, 116)
extern "C" u32 __h18_lift_0013fc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fc98");
extern "C" u32 __h18_lift_0013fc98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, r7);
    r3 = 0xcu;
    r5 = _cfg_rd32((r0 + 0x38u));
    r12 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0013fcf4; }
    r4 = _cfg_rd32((r0 + 0x3cu));
    r6 = 0x0u;
L_0013fcb8:;
    r2 = (r0) + (0x3cu);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r4); }
    if (Z) { r2 = r6; }
    { u32 _a = (r2 + (r12 << 2u)); u32 _wb = (r2 + (r12 << 2u)); r7 = _cfg_rd32(_a); r2 = _wb; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r7); }
    if (Z) { r2 = r6; }
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (!Z) { r3 = (r3) + (0x6u); }
    if (Z) { r3 = (r3) + (0x4u); }
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (N != V) { goto L_0013fcb8; }
L_0013fcf4:;
    r0 = _cfg_rd32((r1 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r3 = (r3) + (0x4u); }
    r0 = (r3 << 2u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcf58, 116)
extern "C" __attribute__((naked)) void ui_func_002bcf58() {
    asm volatile(
        "push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        "subs r2, r2, #0x20\n"
        "blo .L_16b_002bcf58_002bcf8c\n"
        "ldm r1!, {r3, r4, r5, r6}\n"
        "pld [r1, #0x40]\n"
        "ldm r1!, {r7, r8, sb, sl}\n"
        ".L_16b_002bcf58_002bcf70:\n"
        "stm r0!, {r3, r4, r5, r6}\n"
        "subs r2, r2, #0x20\n"
        "stm r0!, {r7, r8, sb, sl}\n"
        "ldmhs r1!, {r3, r4, r5, r6}\n"
        "pld [r1, #0x40]\n"
        "ldmhs r1!, {r7, r8, sb, sl}\n"
        "bhs .L_16b_002bcf58_002bcf70\n"
        ".L_16b_002bcf58_002bcf8c:\n"
        "lsls ip, r2, #0x1c\n"
        "ldmhs r1!, {r3, r4, ip, lr}\n"
        "stmhs r0!, {r3, r4, ip, lr}\n"
        "ldmmi r1!, {r3, r4}\n"
        "stmmi r0!, {r3, r4}\n"
        "pop {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        "lsls ip, r2, #0x1e\n"
        "ldrhs r3, [r1], #4\n"
        "strhs r3, [r0], #4\n"
        "bxeq lr\n"
        "lsls r2, r2, #0x1f\n"
        "ldrhhs r3, [r1], #2\n"
        "ldrbmi r2, [r1], #1\n"
        "strhhs r3, [r0], #2\n"
        "strbmi r2, [r0], #1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0023d3d0, 120)
extern "C" u32 __h18_lift_0023d3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d3d0");
extern "C" u32 __h18_lift_0023d3d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = _cfg_rd32((r0 + 0x24u));
    r2 = r0;
    r5 = 0x0u;
    r0 = _cfg_rd16(r12);
    r3 = _cfg_rd16((r12 + 0x2u));
    r4 = (r0) - (0x1u);
    r4 = (r4) + (r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { r2 = _cfg_rd32((r2 + 0x30u)); }
    if (!Z && (N == V)) { goto L_0023d42c; }
L_0023d3fc:;
    r3 = (r0) + ((r0 << 1u));
    r3 = _cfg_rd32((r2 + (r3 << 2u)));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_0023d434; }
    r3 = (r0) + ((r0 << 1u));
    r2 = _cfg_rd32((r2 + (r3 << 2u)));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_0023d42c; }
    r1 = (r12) + ((r5 << 2u));
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1u); }
L_0023d42c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0023d434:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { goto L_0023d3fc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a9b4, 120)
extern "C" u32 __h18_lift_0033a9b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0033a9b4");
extern "C" u32 __h18_lift_0033a9b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, r9);
    r4 = (r0) + (0x1c00u);
    r1 = 0x0u;
    r2 = 0x6du;
    r7 = 0x60u;
    r6 = 0x50u;
    r12 = (r0) + (0x1fc0u);
    r4 = (r4) + (0x298u);
L_0033a9d4:;
    r0 = (r1) + ((r1 << 2u));
    r3 = _cfg_rd32(r4);
    r5 = (r0) + ((r1 << 6u));
    r0 = (r7) + ((r5 << 2u));
    r0 = _cfg_rd16s((r3 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033aa18; }
    r8 = _cfg_rd32(r12);
    r9 = (r0) + ((r0 << 4u));
    r0 = (r9) + ((r0 << 6u));
    r0 = _cfg_rd32((r8 + (r0 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0033aa18; }
    r0 = (r6) + ((r5 << 2u));
    r5 = _cfg_rd32((r3 + r0));
    r5 = (r5) | (0x4000u);
    _cfg_wr32((r3 + r0), r5);
L_0033aa18:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0033a9d4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003eae34, 124)
extern "C" u32 func_003eae34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) - (0xcu);
    r0 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_003eae40:;
    r12 = (r3) + ((r0 << 3u));
    r12 = _cfg_rd32((r12 + 0x218u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_003eae64; }
    r1 = (r3) + ((r0 << 3u));
    r0 = _cfg_rd32((r1 + 0x21cu));
    _cfg_wr32((r1 + 0x21cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003eae64:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003eae40; }
    r12 = 0x0u;
    r0 = r12;
L_003eae78:;
    r4 = (r3) + ((r12 << 3u));
    r4 = _cfg_rd32((r4 + 0x218u));
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_003eae9c; }
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003eae78; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003eae9c:;
    r3 = (r3) + ((r12 << 3u));
    r3 = (r3) + (0x218u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027dca0, 128)
extern "C" u32 __h18_lift_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0");
extern "C" u32 __h18_lift_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r2 = (r2) + (0x1fc0u);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r0 = 0x0u;
    r6 = _cfg_rd32(r2);
    r3 = r0;
    r12 = 0x8u;
L_0027dcbc:;
    r4 = (r3) + ((r3 << 4u));
    r4 = (r4) + ((r3 << 6u));
    r2 = 0x0u;
    r4 = (r6) + ((r4 << 3u));
L_0027dccc:;
    r5 = (r12) + ((r2 << 1u));
    r5 = _cfg_rd16s((r4 + r5));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027dd0c; }
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_0027dd00; }
    r1 = (r3) + ((r3 << 4u));
    r1 = (r1) + ((r3 << 6u));
    r0 = 0xccu;
    r0 = (r0) + ((r1 << 3u));
    r0 = (r0) + (r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0027dd00:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0027dccc; }
L_0027dd0c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0027dcbc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033a820, 132)
extern "C" u32 __h18_lift_0033a820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033a820");
extern "C" u32 __h18_lift_0033a820(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x1c00u);
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r0 = (r0) + (0x3bcu);
    r5 = 0x0u;
    r0 = _cfg_rd32(r0);
    r2 = r5;
    r12 = 0x2u;
    r6 = 0x1au;
L_0033a840:;
    r3 = (r2) + ((r2 << 1u));
    r4 = (r12) + ((r3 << 3u));
    r4 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { goto L_0033a864; }
    r1 = (r2) + ((r2 << 1u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r1 << 3u));
    return r0;
L_0033a864:;
    r3 = (r6) + ((r3 << 3u));
    r3 = _cfg_rd16s((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_0033a88c; }
    r1 = (r2) + ((r2 << 1u));
    r2 = 0x18u;
    r1 = (r2) + ((r1 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_0033a88c:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033a840; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eb72c, 136)
extern "C" __attribute__((naked)) void script_vm_func_002eb72c() {
    asm volatile(
        "push {r4, r5, r6}\n"
        "mov r3, #0\n"
        "ldr r4, [r0, #0x48]\n"
        "mov ip, r3\n"
        "mov r2, r3\n"
        "ldrh r5, [r4, #6]\n"
        "cmp r3, r5, lsr #2\n"
        "ldrlo r4, [r4, #0x18]\n"
        "bhs .L_16b_002eb72c_002eb77c\n"
        ".L_16b_002eb72c_002eb750:\n"
        "cmp r3, r1\n"
        "bne .L_16b_002eb72c_002eb760\n"
        "add r1, r4, r2, lsl #2\n"
        "b .L_16b_002eb72c_002eb780\n"
        ".L_16b_002eb72c_002eb760:\n"
        "add r6, r4, r2, lsl #2\n"
        "add r2, r2, #1\n"
        "ldrsh r6, [r6]\n"
        "cmn r6, #1\n"
        "addeq r3, r3, #1\n"
        "cmp r2, r5, lsr #2\n"
        "blo .L_16b_002eb72c_002eb750\n"
        ".L_16b_002eb72c_002eb77c:\n"
        "mov r1, ip\n"
        ".L_16b_002eb72c_002eb780:\n"
        "cmp r1, #0\n"
        "str r1, [r0, #0x70]\n"
        "beq .L_16b_002eb72c_002eb7ac\n"
        "strh ip, [r0, #0x74]\n"
        "strh ip, [r0, #0x76]\n"
        "strb ip, [r0, #0x89]\n"
        "strb ip, [r0, #0x8a]\n"
        "ldrsh r1, [r1]\n"
        "add r0, r0, #4\n"
        "mvn r2, #0\n"
        "stm r0, {r1, r2}\n"
        ".L_16b_002eb72c_002eb7ac:\n"
        "pop {r4, r5, r6}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00336c14, 144)
extern "C" u32 __h18_lift_00336c14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336c14");
extern "C" u32 __h18_lift_00336c14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_00336c1c:;
    r12 = (r0) + ((r3 << 2u));
    r12 = (r12) + (0x2000u);
    r4 = _cfg_rd32((r12 + 0x270u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336c54; }
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z) { goto L_00336c54; }
    r0 = (r0) + ((r3 << 2u));
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x288u));
    r0 = (r0) + (r2);
    _cfg_wr32((r12 + 0x288u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_00336c54:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00336c1c; }
    r3 = (r0) + (0x2000u);
    r12 = _cfg_rd32((r3 + 0x2a0u));
    r12 = (r0) + ((r12 << 2u));
    r12 = (r12) + (0x2000u);
    _cfg_wr32((r12 + 0x270u), r1);
    r1 = _cfg_rd32((r3 + 0x2a0u));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x2000u);
    _cfg_wr32((r0 + 0x288u), r2);
    r0 = _cfg_rd32((r3 + 0x2a0u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    _cfg_wr32((r3 + 0x2a0u), r0);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { _cfg_wr32((r3 + 0x2a0u), r0); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00238e40, 148)
extern "C" u32 __h18_lift_00238e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238e40");
extern "C" u32 __h18_lift_00238e40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r0;
    r0 = (sp) + (0xcu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x8u;
    r2 = 0xau;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = 0x1u;
    r0 = 0x14u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r5);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = 0x18cu;
    r1 = (r4) + (0x10u);
    r12 = _cfg_rd32((r0 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00238ecc; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x12u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32(r4);
    r3 = (sp) + (0xcu);
    r2 = 0x18cu;
    r1 = (r4) + (0x10u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00238ecc:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034efbc, 156)
extern "C" u32 func_0034efbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r6 = r1;
    r7 = r2;
    r5 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((r0 + 0x58u));
    r8 = r3;
    r1 = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0034eff4; }
    r0 = _cfg_rd32((r7 + 0x14u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { goto L_0034effc; }
L_0034eff4:;
    r0 = 0x0u;
L_0034eff8:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0034effc:;
    r0 = _cfg_rd32(r6);
    r1 = sp;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = (0x0u) - (r0);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0034eff8; }
    r0 = _cfg_rd32((r4 + 0x58u));
    r1 = 0x0u;
    r0 = (r0) & (0x3u);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r2 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x14u), r5);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    _cfg_wr8((r0 + 0x18u), r1);
    r0 = _cfg_rd32((r4 + 0x58u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x58u), r0);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013fd0c, 164)
extern "C" u32 __h18_lift_0013fd0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fd0c");
extern "C" u32 __h18_lift_0013fd0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r12 = r2;
    r5 = _cfg_rd32((r0 + 0x38u));
    r3 = r2;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x6u; }
    if (Z || (N != V)) { goto L_0013fda4; }
    r4 = _cfg_rd32((r0 + 0x3cu));
    r6 = 0x0u;
L_0013fd34:;
    r1 = (r0) + (0x3cu);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    if (Z) { r1 = r6; }
    r7 = (r1) + ((r3 << 2u));
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r7); }
    if (Z) { r1 = r6; }
    r7 = _cfg_rd32((r1 + 0x8u));
    _cfg_logic_f((r7) & (0x1u), N, Z);
    if (!Z) { r2 = (r2) + (0x1u); }
    if (!Z) { goto L_0013fd7c; }
    _cfg_logic_f((r7) & (0x2u), N, Z);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x28u)); }
    r12 = (r12) + (0x2u);
    if (!Z) { r2 = (r2) + (r1); }
    if (Z) { r2 = (r2) + (0x1u); }
L_0013fd7c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (N != V) { goto L_0013fd34; }
    r1 = (r2) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r12) + (0x6u);
    if (Z || (N != V)) { goto L_0013fda4; }
    r1 = (r2) + ((r2 << 1u));
    r0 = (r0) + ((r1 << 1u));
    r0 = (r0) - (0x6u);
L_0013fda4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = (r0 << 2u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00351a88, 164)
extern "C" u32 ui_func_00351a88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    r3 = (r0) + (0x4u);
    r2 = (~(0x0u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x20u), r1);
    _cfg_wr32((r0 + 0x24u), r1);
    r3 = 0x1u;
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr8((r0 + 0x2cu), r3);
    r12 = 0x2u;
    _cfg_wr32((r0 + 0x158u), r1);
    _cfg_wr8((r0 + 0x15cu), r12);
    _cfg_wr8((r0 + 0x15du), r3);
    _cfg_wr32((r0 + 0x1b8u), r1);
    _cfg_wr32((r0 + 0x1bcu), r1);
    _cfg_wr32((r0 + 0x1c0u), r1);
    _cfg_wr32((r0 + 0x2e8u), r1);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x484u), r1);
L_00351ae0:;
    r3 = (r2) + ((r2 << 1u));
    r12 = (r0) + ((r3 << 3u));
    r3 = (r0) + ((r2 << 2u));
    r2 = (r2) + (0x2u);
    _cfg_wr32((r3 + 0x2ecu), r1);
    _cfg_wr32((r12 + 0x1d8u), r1);
    _cfg_wr32((r3 + 0x2f0u), r1);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    _cfg_wr32((r12 + 0x1f0u), r1);
    if (N != V) { goto L_00351ae0; }
    _cfg_wr32((r0 + 0x488u), r1);
    _cfg_wr32((r0 + 0x48cu), r1);
    _cfg_wr32((r0 + 0x490u), r1);
    _cfg_wr32((r0 + 0x494u), r1);
    _cfg_wr32((r0 + 0x498u), r1);
    _cfg_wr32((r0 + 0x49cu), r1);
    _cfg_wr32((r0 + 0x4a0u), r1);
    _cfg_wr32((r0 + 0x4a4u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033b334, 172)
extern "C" u32 __h18_lift_0033b334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b334");
extern "C" u32 __h18_lift_0033b334(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, r9);
    r2 = 0x0u;
    r3 = (r0) + (0x1c00u);
    r6 = 0x60u;
    r7 = 0xccu;
    r8 = r2;
    r3 = (r3) + (0x298u);
    r12 = (r0) + (0x1fc0u);
L_0033b354:;
    r4 = (r2) + ((r2 << 2u));
    r0 = _cfg_rd32(r3);
    r4 = (r4) + ((r2 << 6u));
    r4 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033b3cc; }
    r4 = _cfg_rd32(r12);
    r5 = (r0) + ((r0 << 4u));
    r5 = (r5) + ((r0 << 6u));
    r0 = _cfg_rd32((r4 + (r5 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0033b3cc; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0033b3cc; }
    r5 = (r7) + ((r5 << 3u));
    r4 = _cfg_add_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0033b3cc; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033b3b0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033b3bc; }
    goto L_0033b3c4;
L_0033b3b0:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_0033b3cc; }
    goto L_0033b3c4;
L_0033b3bc:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0033b3cc; }
L_0033b3c4:;
    _cfg_wr32((r4 + 0x14cu), r8);
    _cfg_wr32((r4 + 0x150u), r8);
L_0033b3cc:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0033b354; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013d3b0, 176)
extern "C" u32 __h18_lift_0013d3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013d3b0");
extern "C" u32 __h18_lift_0013d3b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = 0x0u;
    { u32 _a = (r1 + 0x118u); u32 _wb = (r1 + 0x118u); r2 = _cfg_rd32(_a); r1 = _wb; }
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r6; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x11cu));
    r0 = (r5) + (0x11cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1) + (r0); }
    r7 = (r6) + (0x8u);
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r0, r7, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (Z) { goto L_0013d410; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0013d410:;
    r0 = _cfg_rd32(r4);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = (r5) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (Z) { goto L_0013d448; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0013d448:;
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x003f90a0, 176)
extern "C" u32 func_003f90a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) + (0x8u);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9148; }
    r2 = _cfg_rd16(r0);
    s[1] = s[0];
    r1 = (r2) + ((r2 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) - (0x4u);
    s[2] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9148; }
    r1 = (r2) - (0x1u);
    s[1] = r1;
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = s[0];
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[1];
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x8u);
    s[1] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003f9130; }
L_003f9118:;
    r1 = (r1) - (0xcu);
    s[1] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_003f9118; }
    goto L_003f9148;
L_003f9130:;
    r1 = (r1) + (0xcu);
    s[1] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_003f9130; }
    r1 = (r1) - (0xcu);
L_003f9148:;
    s[0] = _cfg_rd32((r1 + 0x4u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039680c, 180)
extern "C" u32 __h18_lift_0039680c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039680c");
extern "C" u32 __h18_lift_0039680c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r8 = r4;
L_0039681c:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003968b0; }
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    r1 = _cfg_rd32(r0);
    if (Z) { goto L_0039685c; }
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd8((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00396880; }
    goto L_003968b0;
L_0039685c:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x18u), r8);
    if (!Z) { goto L_003968a4; }
L_00396870:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x14u), r1);
    goto L_003968a4;
L_00396880:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { goto L_003968b0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x18u), r8);
    if (Z) { goto L_00396870; }
L_003968a4:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = (r0) - (0x1u);
    _cfg_wr32((r6 + 0x10u), r1);
L_003968b0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0039681c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140dfc, 188)
extern "C" u32 __h18_lift_00140dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00140dfc");
extern "C" u32 __h18_lift_00140dfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x60u;
    r12 = _cfg_rd32((r0 + 0x3a8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00140e50; }
    r2 = (r12) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = _cfg_rd32((r0 + 0x3acu)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00140e50; }
L_00140e28:;
    r6 = (r5) + ((r3 << 7u));
    r6 = _cfg_rd16((r4 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_00140e44; }
    r0 = (r4) + ((r3 << 7u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00140e44:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00140e28; }
L_00140e50:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3acu)); }
    if (N != V) { r4 = 0xe0u; }
    if (N == V) { goto L_00140eac; }
L_00140e60:;
    r3 = (r5) + ((r2 << 7u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00140e7c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r2 << 7u));
    return r0;
L_00140e7c:;
    r3 = (r4) + ((r2 << 7u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00140ea0; }
    r1 = 0x80u;
    r1 = (r1) + ((r2 << 7u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_00140ea0:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00140e60; }
L_00140eac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ee2f0, 188)
extern "C" u32 func_001ee2f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x200u);
    r2 = 0x1u;
    r12 = _cfg_rd8s((r3 + 0xe5u));
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N == V) { r12 = 0x4u; }
    if (N == V) { _cfg_wr8((r0 + 0x2e5u), r12); }
    r3 = _cfg_rd8s((r3 + 0xe5u));
    r12 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r3) + ((r3 << 4u));
    r4 = (r1) + ((r5 << 2u));
L_001ee324:;
    r12 = (r3) + (r2);
    r6 = _cfg_rd32((r4 + 0x24u));
    r12 = (r12) + ((r12 << 4u));
    r12 = (r1) + ((r12 << 2u));
    r12 = _cfg_rd32((r12 + 0x24u));
    r12 = (r12) - (r6);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x324u), r12);
    if (Z || (N != V)) { goto L_001ee394; }
    r1 = (r3) + (r2);
    r3 = (r0) + ((r5 << 2u));
    r2 = (r1) + ((r1 << 4u));
    s[1] = _cfg_rd32((r3 + 0x44u));
    r2 = (r0) + ((r2 << 2u));
    r12 = _cfg_rd32((r3 + 0x24u));
    r3 = _cfg_rd32((r2 + 0x24u));
    s[0] = _cfg_rd32((r2 + 0x44u));
    r3 = (r3) - (r12);
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x228u), s[0]);
    r2 = _cfg_rd32((r2 + 0x44u));
    _cfg_wr32((r0 + 0x254u), r2);
    _cfg_wr8((r0 + 0x2e5u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_001ee394:;
    r2 = (r2) + (0x1u);
    r12 = (r3) + (r2);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001ee324; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003381cc, 200)
extern "C" u32 func_003381cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = 0x0u;
    r2 = r4;
    r12 = (r0) + (0x1e00u);
L_003381dc:;
    r3 = (r1) + ((r4 << 2u));
    r3 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd16((r12 + 0x8cu)); }
    if (!Z) { (void)_cfg_sub_f(r5, r3, N, Z, C, V); }
    if (Z) { goto L_00338230; }
    r5 = _cfg_rd16((r12 + 0x8eu));
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd16((r12 + 0x90u)); }
    if (!Z) { (void)_cfg_sub_f(r5, r3, N, Z, C, V); }
    if (Z) { goto L_00338230; }
    r5 = _cfg_rd16((r12 + 0x92u));
    (void)_cfg_sub_f(r5, r3, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd16((r12 + 0x94u)); }
    if (!Z) { (void)_cfg_sub_f(r5, r3, N, Z, C, V); }
    if (Z) { goto L_00338230; }
    r5 = (r0) + ((r2 << 1u));
    r5 = (r5) + (0x1e00u);
    r2 = (r2) + (0x1u);
    r2 = (r2) & (0xffu);
    _cfg_wr16((r5 + 0x8cu), r3);
L_00338230:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003381dc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033828c; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r1 = 0x0u;
    if (!C) { r3 = r2; }
    if (C) { goto L_0033828c; }
    if (N == V) { goto L_0033828c; }
L_00338258:;
    r12 = (r0) + ((r1 << 1u));
    r12 = (r12) + (0x1e00u);
    r4 = (r0) + ((r3 << 1u));
    r1 = (r1) + (0x1u);
    r12 = _cfg_rd16((r12 + 0x8cu));
    r1 = (r1) & (0xffu);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r4 = (r4) + (0x1e00u);
    if (C && !Z) { r1 = 0x0u; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x5u, N, Z, C, V);
    _cfg_wr16((r4 + 0x8cu), r12);
    if (N != V) { goto L_00338258; }
L_0033828c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dd86c, 204)
extern "C" u32 func_001dd86c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = (r0) + (0x200u);
    r2 = 0x1u;
    r12 = _cfg_rd8s((r3 + 0xe2u));
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N == V) { r12 = 0x4u; }
    if (N == V) { _cfg_wr8((r0 + 0x2e2u), r12); }
    r3 = _cfg_rd8s((r3 + 0xe2u));
    r12 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N == V) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r3) + ((r3 << 4u));
    r12 = (r1) + ((r5 << 2u));
L_001dd8a0:;
    r4 = (r3) + (r2);
    r6 = _cfg_rd32((r12 + 0x14u));
    r4 = (r4) + ((r4 << 4u));
    r4 = (r1) + ((r4 << 2u));
    r4 = _cfg_rd32((r4 + 0x14u));
    r4 = (r4) - (r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x318u), r4);
    if (Z || (N != V)) { goto L_001dd920; }
    r1 = (r3) + (r2);
    r12 = (r0) + ((r5 << 2u));
    r2 = (r1) + ((r1 << 4u));
    r3 = _cfg_rd32((r12 + 0x14u));
    r2 = (r0) + ((r2 << 2u));
    r12 = _cfg_rd8((r12 + 0x37u));
    r5 = _cfg_rd32((r2 + 0x14u));
    r4 = _cfg_rd8((r2 + 0x37u));
    r3 = (r5) - (r3);
    r12 = (r4) - (r12);
    s[1] = r3;
    s[0] = r12;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x21cu), s[2]);
    r2 = _cfg_rd8((r2 + 0x37u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    _cfg_wr32((r0 + 0x248u), s[0]);
    _cfg_wr8((r0 + 0x2e2u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_001dd920:;
    r2 = (r2) + (0x1u);
    r4 = (r3) + (r2);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001dd8a0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001317bc, 208)
extern "C" u32 __h18_lift_001317bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001317bc");
extern "C" u32 __h18_lift_001317bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x20u;
    r12 = _cfg_rd32((r0 + 0x3ccu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00131818; }
    r2 = (r12) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r5 = _cfg_rd32((r0 + 0x3d0u)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00131818; }
L_001317e8:;
    r6 = (r3) + ((r3 << 1u));
    r6 = (r4) + ((r6 << 4u));
    r6 = _cfg_rd16((r5 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0013180c; }
    r0 = (r3) + ((r3 << 1u));
    r0 = (r5) + ((r0 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0013180c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001317e8; }
L_00131818:;
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3d0u)); }
    if (N != V) { r5 = 0x50u; }
    if (N == V) { goto L_00131880; }
L_00131828:;
    r3 = (r2) + ((r2 << 1u));
    r6 = (r4) + ((r3 << 4u));
    r6 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0013184c; }
    r1 = (r2) + ((r2 << 1u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r1 << 4u));
    return r0;
L_0013184c:;
    r3 = (r5) + ((r3 << 4u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00131874; }
    r1 = (r2) + ((r2 << 1u));
    r2 = 0x30u;
    r1 = (r2) + ((r1 << 4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_00131874:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00131828; }
L_00131880:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00362860, 212)
extern "C" u32 __h18_lift_00362860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362860");
extern "C" u32 __h18_lift_00362860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r3 = 0x8u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r1 + 0x18u));
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00362890; }
    { u32 _a = (r1 + 0xdcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0xe4u));
    _cfg_wr32((r0 + 0x184u), r1);
    r0 = (r0) + (0x17cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
L_0036288c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00362890:;
    r2 = _cfg_rd32((r0 + 0xcu));
    r4 = (r1) + (0xdcu);
    r5 = (r0) + (0x17cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { { u32 _b = r4; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); } }
    if (Z) { { u32 _b = r5; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r1); _cfg_wr32(_b + 8u, r2); } }
    if (Z) { goto L_0036288c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x14u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r0);
    s[5] = _cfg_rd32(r4);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32(r5, s[0]);
    s[0] = _cfg_rd32((r0 + 0x10u));
    s[5] = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x18u));
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[5] = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[4] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    _cfg_wr32((r5 + 0x8u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00337e54, 220)
extern "C" u32 __h18_lift_00337e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00337e54");
extern "C" u32 __h18_lift_00337e54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 20u, r9);
    r2 = 0x0u;
    r3 = (r0) + (0x1c00u);
    r7 = 0x60u;
    r8 = 0xccu;
    r6 = r2;
    r3 = (r3) + (0x298u);
    r12 = (r0) + (0x1fc0u);
L_00337e74:;
    r4 = (r2) + ((r2 << 2u));
    r0 = _cfg_rd32(r3);
    r4 = (r4) + ((r2 << 6u));
    r4 = (r7) + ((r4 << 2u));
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00337f1c; }
    r4 = _cfg_rd32(r12);
    r5 = (r0) + ((r0 << 4u));
    r5 = (r5) + ((r0 << 6u));
    r0 = _cfg_rd32((r4 + (r5 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00337f1c; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_00337f1c; }
    r5 = (r8) + ((r5 << 3u));
    r4 = _cfg_add_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00337f1c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00337ed0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00337ee0; }
    goto L_00337ee8;
L_00337ed0:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (!Z) { goto L_00337f1c; }
    goto L_00337ee8;
L_00337ee0:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00337f1c; }
L_00337ee8:;
    _cfg_wr32((r4 + 0x184u), r6);
    _cfg_wr32((r4 + 0x14cu), r6);
    _cfg_wr32((r4 + 0x150u), r6);
    _cfg_wr32((r4 + 0x15cu), r6);
    _cfg_wr32((r4 + 0x160u), r6);
    _cfg_wr32((r4 + 0x164u), r6);
    _cfg_wr32((r4 + 0x168u), r6);
    _cfg_wr32((r4 + 0x16cu), r6);
    _cfg_wr32((r4 + 0x170u), r6);
    _cfg_wr32((r4 + 0x174u), r6);
    _cfg_wr32((r4 + 0x178u), r6);
    _cfg_wr32((r4 + 0x17cu), r6);
    _cfg_wr32((r4 + 0x180u), r6);
L_00337f1c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00337e74; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140f9c, 228)
extern "C" u32 __h18_lift_00140f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00140f9c");
extern "C" u32 __h18_lift_00140f9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x50u;
    r5 = _cfg_rd32((r0 + 0x39cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00141000; }
    r2 = (r5) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = _cfg_rd32((r0 + 0x3a0u)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_00141000; }
L_00140fc8:;
    r6 = (r3) + ((r3 << 1u));
    r6 = (r6) + ((r3 << 3u));
    r6 = (r12) + ((r6 << 3u));
    r6 = _cfg_rd16((r4 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_00140ff4; }
    r0 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    r0 = (r4) + ((r0 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_00140ff4:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00140fc8; }
L_00141000:;
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3a0u)); }
    if (N != V) { r4 = 0xa8u; }
    if (N == V) { goto L_00141074; }
L_00141010:;
    r3 = (r2) + ((r2 << 1u));
    r3 = (r3) + ((r2 << 3u));
    r6 = (r12) + ((r3 << 3u));
    r6 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_0014103c; }
    r1 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r1 << 3u));
    return r0;
L_0014103c:;
    r3 = (r4) + ((r3 << 3u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00141068; }
    r3 = (r2) + ((r2 << 1u));
    r2 = (r3) + ((r2 << 3u));
    r1 = 0x58u;
    r1 = (r1) + ((r2 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_00141068:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00141010; }
L_00141074:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b46e8, 228)
extern "C" u32 __h18_lift_002b46e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b46e8");
extern "C" u32 __h18_lift_002b46e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x20u;
    r5 = _cfg_rd32((r0 + 0x3d8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_002b474c; }
    r2 = (r5) & (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = _cfg_rd32((r0 + 0x3dcu)); }
    r3 = 0x0u;
    if (Z || (N != V)) { goto L_002b474c; }
L_002b4714:;
    r6 = (r3) + ((r3 << 1u));
    r6 = (r6) + ((r3 << 3u));
    r6 = (r12) + ((r6 << 2u));
    r6 = _cfg_rd16((r4 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_002b4740; }
    r0 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    r0 = (r4) + ((r0 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_002b4740:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b4714; }
L_002b474c:;
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd32((r0 + 0x3dcu)); }
    if (N != V) { r4 = 0x4cu; }
    if (N == V) { goto L_002b47c0; }
L_002b475c:;
    r3 = (r2) + ((r2 << 1u));
    r3 = (r3) + ((r2 << 3u));
    r6 = (r12) + ((r3 << 2u));
    r6 = _cfg_rd16((r0 + r6));
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    if (!Z) { goto L_002b4788; }
    r1 = (r2) + ((r2 << 1u));
    r1 = (r1) + ((r2 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + ((r1 << 2u));
    return r0;
L_002b4788:;
    r3 = (r4) + ((r3 << 2u));
    r3 = _cfg_rd16((r0 + r3));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_002b47b4; }
    r3 = (r2) + ((r2 << 1u));
    r2 = (r3) + ((r2 << 3u));
    r1 = 0x2cu;
    r1 = (r1) + ((r2 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = (r0) + (r1);
    return r0;
L_002b47b4:;
    r2 = (r2) + (0x2u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002b475c; }
L_002b47c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033832c, 248)
extern "C" u32 func_0033832c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r3 = 0x0u;
L_00338334:;
    r12 = (r0) + ((r3 << 3u));
    r12 = (r12) + (0x4400u);
    r12 = (r12) + (0xb8u);
    r4 = _cfg_rd16s((r12 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd32(r12); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0033840c; }
    r6 = _cfg_rd32(r1);
    _cfg_logic_f((r6) & (0x2u), N, Z);
    if (Z) { goto L_00338374; }
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_0033840c; }
    (void)_cfg_add_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_003383d0; }
    goto L_0033840c;
L_00338374:;
    _cfg_logic_f((r6) & (0x8u), N, Z);
    if (Z) { goto L_00338394; }
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_0033840c; }
    r5 = _cfg_rd16((r1 + 0xceu));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_003383d0; }
    goto L_0033840c;
L_00338394:;
    _cfg_logic_f((r6) & (0x10u), N, Z);
    if (Z) { goto L_003383b4; }
    _cfg_logic_f((r5) & (0x10u), N, Z);
    if (Z) { goto L_0033840c; }
    r5 = _cfg_rd16((r1 + 0xceu));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_003383d0; }
    goto L_0033840c;
L_003383b4:;
    _cfg_logic_f((r6) & (0x20u), N, Z);
    if (Z) { goto L_0033840c; }
    _cfg_logic_f((r5) & (0x20u), N, Z);
    if (Z) { goto L_0033840c; }
    r5 = _cfg_rd16((r1 + 0xceu));
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_0033840c; }
L_003383d0:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003383e4; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003383f4; }
    goto L_0033840c;
L_003383e4:;
    r12 = _cfg_rd8((r12 + 0x6u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00338400; }
    goto L_0033840c;
L_003383f4:;
    r12 = _cfg_rd8((r12 + 0x7u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033840c; }
L_00338400:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return r0;
L_0033840c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x80u, N, Z, C, V);
    if (N != V) { goto L_00338334; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151304, 256)
extern "C" u32 __h18_lift_00151304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151304");
extern "C" u32 __h18_lift_00151304(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp = (sp) - (0xcu);
    r3 = r0;
    r0 = 0x0u;
    r12 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r12);
    r11 = _cfg_rd32((r3 + 0x8u));
    r10 = _cfg_rd32((r3 + 0x4u));
    r9 = r0;
    r12 = (r3) + (0x8u);
    (void)_cfg_sub_f(r12, r11, N, Z, C, V);
    r0 = 0x1u;
    if (Z) { goto L_001513f8; }
L_0015133c:;
    r8 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r10 = (r10) - (0x1u);
    r12 = r8;
    lr = (r8) + (0x8u);
    if (!Z) { goto L_00151378; }
    r3 = _cfg_rd32(lr);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151378; }
    r2 = _cfg_rd32((lr + 0x8u));
    r3 = (r2) + (0x8u);
    r6 = _cfg_rd32((r2 + 0x10u));
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r2 + 0x14u));
    r9 = (r3) + (r4);
L_00151378:;
    r3 = _cfg_rd32((lr + 0x4u));
    r4 = (lr) + (0x4u);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { goto L_001513b8; }
L_00151388:;
    r4 = r3;
    r3 = _cfg_rd32(r3);
    r7 = _cfg_rd32((r4 + 0x10u));
    r4 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r4, N, Z, C, V); }
    if (Z) { goto L_001513ac; }
    r0 = 0x0u;
    goto L_001513b8;
L_001513ac:;
    r4 = (lr) + (0x4u);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_00151388; }
L_001513b8:;
    (void)_cfg_sub_f(r10, r1, N, Z, C, V);
    if (!Z) { goto L_001513c8; }
    _cfg_wr32(sp, r12);
    goto L_001513d0;
L_001513c8:;
    (void)_cfg_sub_f(r12, r11, N, Z, C, V);
    if (!Z) { goto L_0015133c; }
L_001513d0:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001513f8; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001513f0; }
    r0 = _cfg_rd32(sp);
    r1 = (r9) - (r0);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r6)(r0, r1, r2, r3);
L_001513f0:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
L_001513f8:;
    r0 = _cfg_rd32((sp + 0x4u));
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x00236240, 272)
extern "C" u32 __h18_lift_00236240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236240");
extern "C" u32 __h18_lift_00236240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; } }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r5 = (r0) + (0x10u);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_00236348; }
L_00236258:;
    r12 = _cfg_rd32((r5 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x4u));
    s[6] = _cfg_rd32(r5);
    s[5] = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    s[0] = _cfg_rd32((r5 + 0xcu));
    r2 = r5;
    if (C) { r4 = r5; }
    if (C) { goto L_0023631c; }
    r4 = (r2) - (r0);
    r3 = (r2) + (0x10u);
    r6 = _cfg_asr32(r4, 4u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002362e4; }
    r6 = (r4 << 27u); _cfg_logic_f(r6, N, Z);
    if (!N) { goto L_002362a8; }
    r2 = (r5) - (0x10u);
    r3 = (r3) - (0x10u);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
L_002362a8:;
    r4 = _cfg_asr32(r4, 5u); _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002362e4; }
L_002362b0:;
    r6 = r3;
    s[1] = _cfg_rd32((r2 - 0x10u));
    s[2] = _cfg_rd32((r2 - 0xcu));
    s[3] = _cfg_rd32((r2 - 0x8u));
    s[4] = _cfg_rd32((r2 - 0x4u));
    r6 = (r6) - (0x10u);
    r2 = (r2) - (0x20u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    r3 = (r3) - (0x20u);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    }
    if (!Z) { goto L_002362b0; }
L_002362e4:;
    _cfg_wr32(r0, s[6]);
    _cfg_wr32((r0 + 0x4u), r12);
    _cfg_wr32((r0 + 0x8u), s[5]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    goto L_0023633c;
L_002362f8:;
    r6 = r4;
    s[1] = _cfg_rd32(r2);
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32(r6, s[1]);
    _cfg_wr32((r6 + 0x4u), r3);
    r6 = (r6 + 0x4u);
    r6 = (r6) + (0x4u);
    r4 = r2;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
L_0023631c:;
    r2 = (r4) - (0x10u);
    r3 = _cfg_rd32((r4 - 0xcu));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { goto L_002362f8; }
    _cfg_wr32(r4, s[6]);
    _cfg_wr32((r4 + 0x4u), r12);
    _cfg_wr32((r4 + 0x8u), s[5]);
    _cfg_wr32((r4 + 0xcu), s[0]);
L_0023633c:;
    r5 = (r5) + (0x10u);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_00236258; }
L_00236348:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x003d8c44, 284)
extern "C" u32 __h18_lift_003d8c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d8c44");
extern "C" u32 __h18_lift_003d8c44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (!Z) { r2 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (!Z) { r2 = 0x4u; }
    if (Z) { goto L_003d8c94; }
L_003d8c64:;
    r3 = _cfg_rd32(r1);
    r12 = (r2) + ((r2 << 2u));
    r12 = (r12) + ((r2 << 6u));
    r2 = (r2) + (0x1u);
    r3 = (r3) + ((r12 << 2u));
    r12 = _cfg_rd32((r3 + 0x50u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r12) & (0x80u), N, Z); }
    if (!Z) { r12 = (r12) & ~(0x8u); }
    if (!Z) { _cfg_wr32((r3 + 0x50u), r12); }
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003d8c64; }
L_003d8c94:;
    r3 = _cfg_rd32(r1);
    r2 = 0x4u;
L_003d8c9c:;
    r1 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 6u));
    r1 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r12) & (0x80u), N, Z); }
    if (Z) { goto L_003d8cf4; }
    r12 = _cfg_rd8s((r1 + 0x44u));
    r4 = _cfg_rd8s((r0 + 0x12u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_003d8cf4; }
    r12 = _cfg_rd8s((r1 + 0x45u));
    r4 = _cfg_rd8s((r0 + 0x13u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_003d8cf4; }
    r2 = _cfg_rd32((r1 + 0x50u));
    r2 = (r2) | (0x8u);
    _cfg_wr32((r1 + 0x50u), r2);
    r1 = _cfg_rd16((r1 + 0x62u));
    _cfg_wr16((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003d8cf4:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003d8c9c; }
    r2 = 0x4u;
L_003d8d04:;
    r1 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 6u));
    r1 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r12) & (0x80u), N, Z); }
    if (Z) { goto L_003d8d4c; }
    r2 = _cfg_rd32((r1 + 0x50u));
    r2 = (r2) | (0x8u);
    _cfg_wr32((r1 + 0x50u), r2);
    r2 = _cfg_rd16((r1 + 0x62u));
    _cfg_wr16((r0 + 0x10u), r2);
    r2 = _cfg_rd8((r1 + 0x44u));
    _cfg_wr8((r0 + 0x12u), r2);
    r1 = _cfg_rd8((r1 + 0x45u));
    _cfg_wr8((r0 + 0x13u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_003d8d4c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003d8d04; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036d974, 288)
extern "C" __attribute__((naked)) void func_0036d974() {
    asm volatile(
        "push {r4, r5, r6, r7, r8, lr}\n"
        "mov r4, r0\n"
        "mov r8, r1\n"
        "vpush {d8}\n"
        "ldr r2, [r0, #0xc]\n"
        "vldr s16, [r1, #8]\n"
        "ldrd r0, r1, [r4, #0x10]\n"
        "sub r2, r0, r2\n"
        "bic r0, r1, #0xc0000000\n"
        "cmp r0, r2, asr #4\n"
        "bgt .L_16b_0036d974_0036da64\n"
        "cmp r0, #0\n"
        "lslne r5, r0, #1\n"
        "moveq r5, #1\n"
        "bic r0, r1, #0xc0000000\n"
        "cmp r0, r5\n"
        "bge .L_16b_0036d974_0036da64\n"
        "ldr r0, [r4, #8]\n"
        "cmp r0, #0\n"
        "beq .L_16b_0036d974_0036da8c\n"
        "and r1, r1, #0xc0000000\n"
        "cmp r1, #0x40000000\n"
        "bne .L_16b_0036d974_0036da8c\n"
        "ldr r1, [r0]\n"
        "mov r2, #0x20\n"
        "ldr r3, [r1, #8]\n"
        "lsl r1, r5, #4\n"
        "blx r3\n"
        "add r1, r4, #0xc\n"
        "mov r6, r0\n"
        "ldm r1, {r1, r2}\n"
        "mov r7, #0\n"
        "cmp r1, r2\n"
        "beq .L_16b_0036d974_0036da30\n"
        ".L_16b_0036d974_0036d9fc:\n"
        "cmp r0, #0\n"
        "beq .L_16b_0036d974_0036da10\n"
        "vldmia r1, {s0, s1, s2, s3}\n"
        "vstmia r0, {s0, s1, s2}\n"
        "vstr s3, [r0, #0xc]\n"
        ".L_16b_0036d974_0036da10:\n"
        "add r1, r1, #0x10\n"
        "cmp r1, r2\n"
        "add r0, r0, #0x10\n"
        "bne .L_16b_0036d974_0036d9fc\n"
        "ldr r0, [r4, #0x10]\n"
        "ldr r1, [r4, #0xc]\n"
        "sub r0, r0, r1\n"
        "asr r7, r0, #4\n"
        ".L_16b_0036d974_0036da30:\n"
        "cmp r1, #0\n"
        "beq .L_16b_0036d974_0036da48\n"
        "ldr r0, [r4, #8]\n"
        "ldr r2, [r0]\n"
        "ldr r2, [r2, #0xc]\n"
        "blx r2\n"
        ".L_16b_0036d974_0036da48:\n"
        "add r0, r6, r7, lsl #4\n"
        "str r0, [r4, #0x10]\n"
        "str r6, [r4, #0xc]\n"
        "ldr r0, [r4, #0x14]\n"
        "and r0, r0, #0xc0000000\n"
        "orr r0, r0, r5\n"
        "str r0, [r4, #0x14]\n"
        ".L_16b_0036d974_0036da64:\n"
        "ldr r0, [r4, #0x10]\n"
        "cmp r0, #0\n"
        "beq .L_16b_0036d974_0036da80\n"
        "vstr s17, [r0]\n"
        "vstr s16, [r0, #4]\n"
        "vstr s18, [r0, #8]\n"
        "str r8, [r0, #0xc]\n"
        ".L_16b_0036d974_0036da80:\n"
        "ldr r0, [r4, #0x10]\n"
        "add r0, r0, #0x10\n"
        "str r0, [r4, #0x10]\n"
        ".L_16b_0036d974_0036da8c:\n"
        "vpop {d8}\n"
        "pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x00236834, 292)
extern "C" u32 func_00236834(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r4 = r0;
    r8 = r1;
    r1 = (r4) + (0x8u);
    r3 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00236938; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (((r1 << 1u)) >= 32u ? 0u : ((r5) << (((r1 << 1u)) & 31u))); }
    if (Z) { r5 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    r9 = 0x1u;
    if (N == V) { goto L_00236938; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00236898; }
    r2 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_002368a0; }
L_00236898:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002368a0:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 2u)) >= 32u ? 0u : ((r1) << (((r5 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x4u);
    r6 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_002368fc; }
L_002368d0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002368d0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r7, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_002368fc:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00236918; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00236918:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r6);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r9;
L_00236938:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32(r8); }
    if (!Z) { _cfg_wr32(r1, r2); }
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x8u), r1);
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

// DECOMP_FUNC(0x0033a250, 296)
extern "C" u32 __h18_lift_0033a250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a250");
extern "C" u32 __h18_lift_0033a250(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    lr = (r0) + (0x1c00u);
    lr = (lr) + (0x3bcu);
    r1 = _cfg_rd32(lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033a374; }
    r10 = (r0) + (0x1c00u);
    r7 = 0x4u;
    r12 = 0x8u;
    r10 = (r10) + (0x298u);
L_0033a278:;
    r2 = (r7) + ((r7 << 2u));
    r1 = _cfg_rd32(r10);
    r2 = (r2) + ((r7 << 6u));
    r8 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r8 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0033a368; }
    r1 = 0x1fc0u;
    r3 = _cfg_rd16s((r8 + 0x62u));
    r6 = _cfg_rd32((r1 + r0));
    r9 = 0x0u;
    r2 = r9;
L_0033a2ac:;
    r1 = 0x0u;
    r4 = (r2) + ((r2 << 4u));
    r4 = (r4) + ((r2 << 6u));
    r5 = (r6) + ((r4 << 3u));
L_0033a2bc:;
    r4 = (r12) + ((r1 << 1u));
    r4 = _cfg_rd16s((r5 + r4));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033a2f0; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!Z) { goto L_0033a2e4; }
    r1 = (r2) + ((r2 << 4u));
    r1 = (r1) + ((r2 << 6u));
    r9 = (r6) + ((r1 << 3u));
    goto L_0033a2fc;
L_0033a2e4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033a2bc; }
L_0033a2f0:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0033a2ac; }
L_0033a2fc:;
    r5 = _cfg_rd32(lr);
    r6 = _cfg_rd16s((r9 + 0x6eu));
    r4 = (r9) + (0xccu);
    r2 = 0x0u;
L_0033a30c:;
    r1 = (r2) + ((r2 << 1u));
    r1 = (r5) + ((r1 << 3u));
    r9 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r9, r6, N, Z, C, V);
    if (Z) { r9 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r9, r3, N, Z, C, V); }
    if (!Z) { goto L_0033a35c; }
    r9 = _cfg_rd16((r1 + 0x4u));
    r11 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r9, r11, N, Z, C, V);
    if (!Z) { goto L_0033a35c; }
    r9 = _cfg_rd32((r1 + 0x8u));
    r11 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r9, r11, N, Z, C, V);
    if (!Z) { goto L_0033a35c; }
    r2 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32(r8, r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r8 + 0xcu), r1);
    goto L_0033a368;
L_0033a35c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0033a30c; }
L_0033a368:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0033a278; }
L_0033a374:;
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
// DECOMP_FUNC(0x00235fc8, 324)
extern "C" u32 __h18_lift_00235fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235fc8");
extern "C" u32 __h18_lift_00235fc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r3;
    r7 = r0;
    r0 = _cfg_rd32(r2);
    r8 = r2;
    r6 = 0x0u;
    r2 = 0x4u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r1 = 0xcu;
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { { u32 _b = r5; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); r3 = _cfg_rd32(_b + 8u); } }
    if (!Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, r1); _cfg_wr32(_b + 4u, r2); _cfg_wr32(_b + 8u, r3); } }
    if (Z) { goto L_002360d8; }
    r4 = r0;
    r0 = _cfg_rd32(r8);
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002360e8; }
    r3 = _cfg_rd32((r5 + 0x8u));
    r0 = (r5) + (0x8u);
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = r2; }
    if (!Z) { r0 = (r0) + (r3); }
    r3 = (r0) + (0xcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r12 = (r1) + (0xcu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r8 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r8); }
    if (Z) { r3 = r2; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) - (r12); }
    if (Z) { _cfg_wr32(r12, r2); }
    if (!Z) { _cfg_wr32(r12, r3); }
    r8 = _cfg_rd32((r0 + 0x4u));
    r3 = (r0) + (0x4u);
    r12 = (r1) + (0x4u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_add_f(r3, r8, N, Z, C, V); }
    if (!Z) { r3 = (r3) - (r12); }
    if (Z) { _cfg_wr32(r12, r2); }
    if (!Z) { _cfg_wr32(r12, r3); }
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r12 = _cfg_rd32(_a); r0 = _wb; }
    r3 = (r1) + (0x8u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r12, N, Z, C, V); }
    if (!Z) { r0 = (r0) - (r3); }
    if (Z) { _cfg_wr32(r3, r2); }
    if (!Z) { _cfg_wr32(r3, r0); }
    r0 = _cfg_rd32(r5);
    r0 = (r0) & (0xffu);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = (r0) & (0xffu);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = (r4) + (0x8u);
    r1 = (r1) - (r0);
    _cfg_wr32((r4 + 0x8u), r1);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002360d8:;
    r1 = (r6) | (0x80000000u);
    r0 = 0x0u;
    { u32 _a = r7; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002360e8:;
    r0 = _cfg_rd32(r8);
    r5 = (r6) | (0x80000000u);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0022c970, 340)
extern "C" __attribute__((naked)) void func_0022c970() {
    asm volatile(
        "push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        "cmp r1, r2\n"
        "mov r4, r3\n"
        "mov sb, #0\n"
        "bhi .L_16b_0022c970_0022ca1c\n"
        "ldr r0, [r0, #4]\n"
        "add r6, r0, r1, lsl #4\n"
        "add r7, r0, r2, lsl #4\n"
        ".L_16b_0022c970_0022c990:\n"
        "cmp r6, r7\n"
        "mov r8, r6\n"
        "mov r5, r7\n"
        "add r6, r6, #0x10\n"
        "add r7, r7, #0x10\n"
        "beq .L_16b_0022c970_0022ca10\n"
        "ldr r0, [r8, #8]\n"
        "cmp r0, #0\n"
        "cmpne r0, r8\n"
        "bne .L_16b_0022c970_0022c9d8\n"
        "ldr r1, [r8, #4]\n"
        "cmp r1, #0\n"
        "beq .L_16b_0022c970_0022c9f0\n"
        "ldr r0, [r8]\n"
        "ldr r2, [r0]\n"
        "ldr r2, [r2, #4]\n"
        "blx r2\n"
        "b .L_16b_0022c970_0022c9f0\n"
        ".L_16b_0022c970_0022c9d8:\n"
        "ldr r1, [r8, #0xc]\n"
        "str r1, [r0, #0xc]\n"
        "ldrd r0, r1, [r8, #8]\n"
        "str r0, [r1, #8]\n"
        "str sb, [r8, #8]\n"
        "str sb, [r8, #0xc]\n"
        ".L_16b_0022c970_0022c9f0:\n"
        "str sb, [r8, #4]\n"
        "ldr r0, [r5, #4]\n"
        "str r0, [r8, #4]\n"
        "ldr r0, [r5, #0xc]\n"
        "str r0, [r8, #0xc]\n"
        "str r8, [r0, #8]\n"
        "str r5, [r8, #8]\n"
        "str r8, [r5, #0xc]\n"
        ".L_16b_0022c970_0022ca10:\n"
        "subs r4, r4, #1\n"
        "bne .L_16b_0022c970_0022c990\n"
        "pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".L_16b_0022c970_0022ca1c:\n"
        "lsl r3, r1, #4\n"
        "ldr r0, [r0, #4]\n"
        "lsl r1, r2, #4\n"
        "add r2, r3, r4, lsl #4\n"
        "add r1, r1, r4, lsl #4\n"
        "add r7, r2, r0\n"
        "add r8, r1, r0\n"
        ".L_16b_0022c970_0022ca38:\n"
        "sub r6, r7, #0x10\n"
        "sub r5, r8, #0x10\n"
        "cmp r6, r5\n"
        "mov r7, r6\n"
        "mov r8, r5\n"
        "beq .L_16b_0022c970_0022cab8\n"
        "ldr r0, [r7, #8]\n"
        "cmp r0, #0\n"
        "cmpne r0, r6\n"
        "bne .L_16b_0022c970_0022ca80\n"
        "ldr r1, [r6, #4]\n"
        "cmp r1, #0\n"
        "beq .L_16b_0022c970_0022ca98\n"
        "ldr r0, [r6]\n"
        "ldr r2, [r0]\n"
        "ldr r2, [r2, #4]\n"
        "blx r2\n"
        "b .L_16b_0022c970_0022ca98\n"
        ".L_16b_0022c970_0022ca80:\n"
        "ldr r1, [r6, #0xc]\n"
        "str r1, [r0, #0xc]\n"
        "ldrd r0, r1, [r6, #8]\n"
        "str r0, [r1, #8]\n"
        "str sb, [r6, #8]\n"
        "str sb, [r6, #0xc]\n"
        ".L_16b_0022c970_0022ca98:\n"
        "str sb, [r6, #4]\n"
        "ldr r0, [r5, #4]\n"
        "str r0, [r6, #4]\n"
        "ldr r0, [r5, #0xc]\n"
        "str r0, [r6, #0xc]\n"
        "str r6, [r0, #8]\n"
        "str r5, [r6, #8]\n"
        "str r6, [r5, #0xc]\n"
        ".L_16b_0022c970_0022cab8:\n"
        "subs r4, r4, #1\n"
        "bne .L_16b_0022c970_0022ca38\n"
        "pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
    );
}

// DECOMP_FUNC(0x0012a900, 372)
extern "C" __attribute__((naked)) void func_0012a900() {
    asm volatile(
        "push {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}\n"
        "sub sp, sp, #4\n"
        "mov ip, #0\n"
        "cmp r2, #0\n"
        "ldr r3, [sp, #0x10]\n"
        "str ip, [r3]\n"
        "ble .L_16b_0012a900_0012aa6c\n"
        "cmp r2, #7\n"
        "movgt r2, #7\n"
        "str r2, [sp]\n"
        ".L_16b_0012a900_0012a928:\n"
        "ldr sb, [r0, #0x10]\n"
        "ldrd r2, r3, [r0]\n"
        "subs r4, sb, #0\n"
        "mov r5, r2\n"
        "add r2, r0, #8\n"
        "mov lr, r3\n"
        "ldrd r2, r3, [r2]\n"
        "mov fp, r2\n"
        "mov sl, r3\n"
        "bgt .L_16b_0012a900_0012a970\n"
        "bne .L_16b_0012a900_0012aa6c\n"
        "eor r2, r5, fp\n"
        "eor r3, lr, sl\n"
        "orrs r2, r2, r3\n"
        "bne .L_16b_0012a900_0012a970\n"
        "cmp lr, #0\n"
        "movge r4, #7\n"
        "blt .L_16b_0012a900_0012aa6c\n"
        ".L_16b_0012a900_0012a970:\n"
        "ldr r2, [sp, #0x38]\n"
        "ldr r3, [r2]\n"
        "ldr r2, [r2, #4]\n"
        "subs ip, r3, r5\n"
        "sbcs ip, r2, lr\n"
        "blt .L_16b_0012a900_0012a998\n"
        "ldr r2, [sp, #0x3c]\n"
        "ldr r2, [r2]\n"
        "sub r8, r4, r2\n"
        "b .L_16b_0012a900_0012a9c4\n"
        ".L_16b_0012a900_0012a998:\n"
        "cmp sl, #0\n"
        "addlt r8, r4, #1\n"
        "blt .L_16b_0012a900_0012a9c4\n"
        "subs r3, r3, fp\n"
        "sbcs r2, r2, sl\n"
        "ldrlt r8, [sp]\n"
        "blt .L_16b_0012a900_0012a9c4\n"
        "ldr r2, [sp, #0x3c]\n"
        "ldr r2, [r2]\n"
        "sub r2, r4, r2\n"
        "add r8, r2, #8\n"
        ".L_16b_0012a900_0012a9c4:\n"
        "ldr r2, [sp]\n"
        "mov ip, #0\n"
        "cmp r8, r2\n"
        "movgt r8, r2\n"
        "cmp r8, #0\n"
        "ble .L_16b_0012a900_0012aa20\n"
        ".L_16b_0012a900_0012a9dc:\n"
        "sub r2, r4, ip\n"
        "add r2, r2, #8\n"
        "add r7, r1, ip, lsl #3\n"
        "asr r3, r2, #0x1f\n"
        "add r3, r2, r3, lsr #29\n"
        "bic r3, r3, #7\n"
        "sub r2, r2, r3\n"
        "add r3, r0, r2, lsl #3\n"
        "ldrh r6, [r3, #0x20]\n"
        "add ip, ip, #1\n"
        "cmp r8, ip\n"
        "strh r6, [r7]\n"
        "ldrh r2, [r3, #0x22]\n"
        "strh r2, [r7, #2]\n"
        "ldrb r2, [r3, #0x24]\n"
        "strb r2, [r7, #4]\n"
        "bgt .L_16b_0012a900_0012a9dc\n"
        ".L_16b_0012a900_0012aa20:\n"
        "ldr ip, [r0, #0x10]\n"
        "ldrd r2, r3, [r0]\n"
        "ldrd r6, r7, [r0, #8]\n"
        "cmp ip, sb\n"
        "bne .L_16b_0012a900_0012a928\n"
        "eor r2, r2, r5\n"
        "eor r3, r3, lr\n"
        "orrs r2, r2, r3\n"
        "bne .L_16b_0012a900_0012a928\n"
        "eor r2, r6, fp\n"
        "eor r3, r7, sl\n"
        "orrs r2, r2, r3\n"
        "bne .L_16b_0012a900_0012a928\n"
        "ldr r1, [sp, #0x10]\n"
        "ldr r0, [sp, #0x38]\n"
        "str r8, [r1]\n"
        "stm r0, {r5, lr}\n"
        "ldr r0, [sp, #0x3c]\n"
        "str r4, [r0]\n"
        ".L_16b_0012a900_0012aa6c:\n"
        "add sp, sp, #0x14\n"
        "pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}\n"
    );
}

// DECOMP_FUNC(0x001d21a0, 384)
extern "C" u32 __h18_lift_001d21a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001d21a0");
extern "C" u32 __h18_lift_001d21a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r12 = (r1) + ((r1 << 2u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x4u));
    r3 = (r3) + ((r12 << 2u));
    r4 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d231c; }
    r4 = _cfg_rd32((r3 + 0x10u));
    r7 = 0x0u;
    lr = 0x1u;
    _cfg_logic_f((r4) & (0x10000000u), N, Z);
    if (Z) { goto L_001d2270; }
    r4 = 0x10000000u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r4);
    r1 = _cfg_rd32((r3 + 0xcu));
    r12 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r1);
    r5 = _cfg_rd32((r3 + 0xcu));
    r1 = _cfg_rd32(r2);
    r4 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0x4u; }
    r8 = (r1) + (r4);
    if (!C || Z) { goto L_001d2318; }
L_001d2208:;
    r4 = (r12) + ((r12 << 1u));
    { u32 _b = r2;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r5 = (r8) + ((r4 << 3u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r4 = _cfg_rd16s(r5);
    r6 = (r12) + ((r12 << 2u));
    r12 = (r12) + (0x1u);
    r1 = (r1) + ((r6 << 2u));
    r4 = (r4) + ((r4 << 2u));
    r4 = (r10) + ((r4 << 2u));
    r10 = _cfg_rd32(r4);
    _cfg_wr32((r1 + 0x4u), r7);
    r9 = (r9) + (r10);
    r10 = _cfg_rd16s((r9 + 0x12u));
    _cfg_wr32((r1 + 0x8u), r10);
    r1 = (r1 + 0x8u);
    r1 = (r1) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = (r11) + ((r6 << 2u));
    r4 = _cfg_rd16s((r5 + 0x2u));
    r5 = _cfg_rd32((r0 + 0x10u));
    r4 = (0x0u) - (r4);
    _cfg_wr32((r5 + r1), r4);
    r1 = _cfg_rd32((r3 + 0xcu));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (C && !Z) { goto L_001d2208; }
    goto L_001d2318;
L_001d2270:;
    r3 = _cfg_rd32((r3 + 0x8u));
    _cfg_logic_f((r3) & (0xc0u), N, Z);
    if (Z) { goto L_001d22e8; }
    r5 = (r0) + (0x8u);
    r4 = 0x2u;
    _cfg_wr32((r0 + 0x4u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = _cfg_rd32((r2 + 0x4u));
    r3 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_rd32(r2);
    { u32 _a = (r4 + (r12 << 2u)); u32 _wb = (r4 + (r12 << 2u)); r12 = _cfg_rd32(_a); r4 = _wb; }
    _cfg_wr32((r3 + 0x4u), r7);
    r12 = (r12) + (r5);
    r5 = _cfg_rd16s((r12 + 0x12u));
    _cfg_wr32((r3 + 0x8u), r5);
    r3 = (r3 + 0x8u);
    r3 = (r3) + (0x4u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x1u);
    r12 = _cfg_rd32((r0 + 0x10u));
    r4 = (r3) + ((r3 << 2u));
    r1 = (r12) + (0x14u);
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r12) + ((r4 << 2u));
    r12 = _cfg_rd32(r2);
    _cfg_wr32((r1 + 0x4u), r7);
    r3 = (r3) + (r12);
    r12 = _cfg_rd16s((r3 + 0x12u));
    _cfg_wr32((r1 + 0x8u), r12);
    { u32 _a = (r1 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001d2318;
L_001d22e8:;
    r3 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r7);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, lr);
    }
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = (r4) + ((r12 << 2u));
    r12 = _cfg_rd32(r2);
    _cfg_wr32((r1 + 0x4u), r7);
    r3 = (r3) + (r12);
    r12 = _cfg_rd16s((r3 + 0x12u));
    _cfg_wr32((r1 + 0x8u), r12);
    { u32 _a = (r1 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
L_001d2318:;
    _cfg_wr16((r0 + 0x14u), lr);
L_001d231c:;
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

// DECOMP_FUNC(0x00156e7c, 416)
extern "C" u32 __h18_lift_00156e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156e7c");
extern "C" u32 __h18_lift_00156e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r6 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156e9c; }
    r0 = _cfg_rd32(r6);
    r1 = 0x80000002u;
    r0 = (r1) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r6 = 0x0u; }
L_00156e9c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00157018; }
    r1 = _cfg_rd32((r6 + 0x38u));
    r0 = _cfg_rd32((r6 + 0x44u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156ecc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x38u), r9);
    _cfg_wr32((r6 + 0x3cu), r9);
L_00156ecc:;
    r1 = _cfg_rd32((r6 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156eec; }
    r0 = _cfg_rd32((r6 + 0x44u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x40u), r9);
L_00156eec:;
    r1 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r6) + (0x2cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    r0 = _cfg_rd32((r6 + 0x28u));
    if (Z) { r5 = r9; }
    r7 = (r5) + ((r0 << 2u));
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!Z) { r8 = (~(0x0u)); }
    if (Z) { goto L_00156fbc; }
L_00156f14:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r0) + (r5); }
    if (Z) { r4 = r9; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156fb0; }
    r3 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00156f74; }
L_00156f3c:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r4) + (0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r1 = _cfg_rd32((r0 + (r2 << 2u)));
    r0 = (r0 + (r2 << 2u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr8((r0 + 0x5u), r9);
    if (N != V) { goto L_00156f3c; }
L_00156f74:;
    _cfg_wr32((r4 + 0x74u), r9);
    r1 = _cfg_rd32((r4 + 0x7cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156fb0; }
    r2 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + (0x84u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r0 = _cfg_rd32((r0 + 0x44u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x7cu), r9);
    _cfg_wr32((r4 + 0x80u), r9);
L_00156fb0:;
    r5 = (r5) + (0x4u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!Z) { goto L_00156f14; }
L_00156fbc:;
    r1 = _cfg_rd32((r6 + 0x30u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00157014; }
L_00156fcc:;
    r2 = _cfg_rd32((r6 + 0x34u));
    r1 = (r6) + (0x34u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r9; }
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00157004; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r6) + (0x34u);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r9; }
    r3 = 0x0u;
    _cfg_wr32((r1 + (r0 << 2u)), r3);
L_00157004:;
    r1 = _cfg_rd32((r6 + 0x30u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00156fcc; }
L_00157014:;
    _cfg_wr32((r6 + 0x44u), r9);
L_00157018:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014540c, 480)
extern "C" u32 engine_func_0014540c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    _cfg_wr32(sp + 28u, r11);
    r12 = 0x0u;
    r4 = 0x4daee8u;
    r3 = 0x4def18u;
L_0014541c:;
    r2 = _cfg_rd32((r4 + (r12 << 2u)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001455bc; }
    r2 = (r3) + ((r12 << 1u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_001455bc; }
    r1 = 0x4def28u;
    r1 = _cfg_rd32((r1 + (r12 << 2u)));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001454dc; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0014550c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00145558; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001455c8; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = _cfg_rd32((r0 + 0x10u));
    r5 = (r1) + (0x1u);
    r3 = (r1) + (0x2u);
    r2 = (r2) + (0x1u);
    r7 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = _cfg_rd32(r0);
    r6 = (r1) + (0x3u);
    r9 = (r7) + (0x1u);
    r1 = (r2) + ((r1 << 5u));
    r10 = (r2) + ((r5 << 5u));
    r8 = _cfg_rd16(r1);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0x10u), r7);
    r1 = _cfg_rd16(r10);
    _cfg_wr32((r0 + 0x8u), r3);
    r5 = (r7) + (0x2u);
    r3 = (r2) + ((r3 << 5u));
    r7 = (r2) + ((r6 << 5u));
    _cfg_wr32((r0 + 0x10u), r9);
    r2 = _cfg_rd16(r3);
    _cfg_wr32((r0 + 0x8u), r6);
    r0 = (r0 + 0x8u);
    _cfg_wr32((r0 + 0x8u), r5);
    r3 = _cfg_rd16(r7);
    r12 = _cfg_rd32((r4 + (r12 << 2u)));
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001454dc:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = _cfg_rd32((r0 + 0x10u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r2);
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r1 << 5u));
    r1 = _cfg_rd32((r4 + (r12 << 2u)));
    r0 = _cfg_rd16(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0014550c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = _cfg_rd32((r0 + 0x10u));
    r3 = (r1) + (0x1u);
    r2 = (r2) + (0x1u);
    r5 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 5u));
    r6 = (r2) + ((r3 << 5u));
    r2 = _cfg_rd16(r1);
    _cfg_wr32((r0 + 0x8u), r3);
    r0 = (r0 + 0x8u);
    _cfg_wr32((r0 + 0x8u), r5);
    r1 = _cfg_rd16(r6);
    r3 = _cfg_rd32((r4 + (r12 << 2u)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = r2;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00145558:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r3 = _cfg_rd32((r0 + 0x10u));
    r2 = (r1) + (0x1u);
    r5 = (r1) + (0x2u);
    r3 = (r3) + (0x1u);
    r6 = (r3) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r3);
    r3 = _cfg_rd32(r0);
    r7 = (r6) + (0x1u);
    r8 = (r3) + ((r1 << 5u));
    r1 = (r3) + ((r2 << 5u));
    r9 = (r3) + ((r5 << 5u));
    r3 = _cfg_rd16(r8);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x10u), r6);
    r1 = _cfg_rd16(r1);
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = (r0 + 0x8u);
    _cfg_wr32((r0 + 0x8u), r7);
    r2 = _cfg_rd16(r9);
    r12 = _cfg_rd32((r4 + (r12 << 2u)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = r3;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001455bc:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0014541c; }
L_001455c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e93c, 548)
extern "C" u32 __h18_lift_0015e93c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e93c");
extern "C" u32 __h18_lift_0015e93c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    sp = (sp) - (0x4cu);
    r2 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x28u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((sp + 0x2cu), r2);
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x30u), r2);
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0x34u), r1);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x3cu), r1);
L_0015e96c:;
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((sp + 0x38u), r1);
    r2 = _cfg_rd32((sp + 0x3cu));
    r8 = _cfg_rd32((r0 + 0xb8u));
    r6 = _cfg_rd32((r0 + 0xc8u));
    r5 = _cfg_rd32((r1 + 0x7cu));
    r2 = (r0) + ((r2 << 3u));
    r11 = _cfg_rd32((r0 + 0xa0u));
    { u32 _a = (r2 + 0x5cu); u32 _wb = (r2 + 0x5cu); r12 = _cfg_rd32(_a); r2 = _wb; }
    r5 = (r5) + ((r6 << 2u));
    r4 = _cfg_rd32((r2 + 0x4u));
    r7 = _cfg_rd32((r1 + 0x3cu));
    r9 = _cfg_rd32((r0 + 0xb4u));
    r4 = (r4) + ((r8 << 2u));
    r8 = _cfg_rd32((sp + 0x3cu));
    r10 = _cfg_rd32((r0 + 0xa8u));
    r6 = (sp) + (0x28u);
    r3 = _cfg_rd32((r1 + 0x4cu));
    r1 = _cfg_rd32((r1 + 0xd0u));
    r6 = _cfg_rd32((r6 + (r8 << 2u)));
    r2 = (r7) + ((r11 << 2u));
    r7 = 0x0u;
    r3 = (r3) + ((r10 << 2u));
    r12 = (r12) + ((r9 << 2u));
L_0015e9cc:;
    r8 = _cfg_rd32(r6);
    r11 = _cfg_rd32(r3);
    r7 = (r7) + (0x1u);
    _cfg_wr32(r3, r8);
    r3 = (r3 + 0x4u);
    r9 = _cfg_rd32(r12);
    lr = _cfg_rd32((r0 + 0xbcu));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r10 = (0x0u) - (r9); }
    if (N == V) { r10 = r9; }
    _cfg_wr32((sp + 0x8u), r9);
    r10 = (r10) * (lr);
    r10 = _cfg_asr32(r10, 7u);
    if (N != V) { r10 = (0x0u) - (r10); }
    r10 = (r10) + (r11);
    _cfg_wr32(r12, r10);
    r12 = (r12 + 0x4u);
    r9 = _cfg_rd32(r4);
    lr = _cfg_rd32((r0 + 0xc0u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { r10 = (0x0u) - (r9); }
    if (N == V) { r10 = r9; }
    r10 = (r10) * (lr);
    r10 = _cfg_asr32(r10, 7u);
    if (N != V) { r10 = (0x0u) - (r10); }
    r11 = (r11) + (r10);
    r10 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r4, r11);
    r4 = (r4 + 0x4u);
    r11 = _cfg_rd32((r0 + 0xccu));
    lr = (r10) - (r9);
    r10 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { r9 = (0x0u) - (r10); }
    if (N == V) { r9 = r10; }
    r9 = (r9) * (r11);
    r9 = _cfg_asr32(r9, 7u);
    if (N != V) { r9 = (0x0u) - (r9); }
    r9 = (r9) + (lr);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr32(r5, r9);
    r5 = (r5 + 0x4u);
    if (N != V) { r9 = (0x0u) - (r9); }
    r9 = (r9) * (r11);
    r11 = _cfg_asr32(r9, 7u);
    if (N != V) { r11 = (0x0u) - (r11); }
    r9 = _cfg_rd32((r0 + 0xe8u));
    r10 = (r10) - (r11);
    _cfg_wr32((sp + 0x8u), r10);
    r11 = _cfg_rd32(r2);
    lr = _cfg_rd32((r0 + 0xe0u));
    r10 = _cfg_rd32((r0 + 0xecu));
    _cfg_wr32(r2, r8);
    r2 = (r2 + 0x4u);
    r8 = _cfg_rd32((sp + 0x8u));
    r11 = (r11) * (lr);
    (void)_cfg_sub_f(r7, 0xa0u, N, Z, C, V);
    r9 = (r9) * (r8);
    r8 = _cfg_rd32((r0 + 0xe4u));
    r1 = r9 + (r1 * r10);
    r1 = _cfg_asr32(r1, 7u);
    r8 = r11 + (r8 * r1);
    r8 = _cfg_asr32(r8, 7u);
    _cfg_wr32(r6, r8);
    r6 = (r6 + 0x4u);
    if (N != V) { goto L_0015e9cc; }
    r2 = _cfg_rd32((sp + 0x3cu));
    r2 = (r2) + (0x1u);
    _cfg_wr32((sp + 0x3cu), r2);
    r2 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r2 + 0xd0u), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0015e96c; }
    r2 = _cfg_rd32((r0 + 0xa0u));
    r3 = _cfg_rd32((r0 + 0x9cu));
    r1 = 0x0u;
    r2 = (r2) + (0xa0u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0xa0u), r2);
    if (N == V) { _cfg_wr32((r0 + 0xa0u), r1); }
    r2 = _cfg_rd32((r0 + 0xa8u));
    r3 = _cfg_rd32((r0 + 0xa4u));
    r2 = (r2) + (0xa0u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0xa8u), r2);
    if (N == V) { _cfg_wr32((r0 + 0xa8u), r1); }
    r2 = _cfg_rd32((r0 + 0xb4u));
    r3 = _cfg_rd32((r0 + 0xacu));
    r2 = (r2) + (0xa0u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0xb4u), r2);
    if (N == V) { _cfg_wr32((r0 + 0xb4u), r1); }
    r2 = _cfg_rd32((r0 + 0xb8u));
    r3 = _cfg_rd32((r0 + 0xb0u));
    r2 = (r2) + (0xa0u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0xb8u), r2);
    if (N == V) { _cfg_wr32((r0 + 0xb8u), r1); }
    r2 = _cfg_rd32((r0 + 0xc8u));
    r3 = _cfg_rd32((r0 + 0xc4u));
    r2 = (r2) + (0xa0u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r0 + 0xc8u), r2);
    if (N == V) { _cfg_wr32((r0 + 0xc8u), r1); }
    sp = (sp) + (0x4cu);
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


// DECOMP_FUNC(0x0014bb20, 604)
extern "C" u32 __h18_lift_0014bb20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bb20");
extern "C" u32 __h18_lift_0014bb20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r4 = r1;
    r0 = _cfg_rd32(r1);
    r6 = r2;
    r7 = 0x0u;
    r3 = _cfg_rd32((r0 + 0x8u));
    if (Z) { goto L_0014bce0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = 0x4u;
    r1 = 0x14u;
    r0 = r4;
    if (Z) { goto L_0014bbb4; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    r9 = (((r6 << 2u)) >= 32u ? 0u : ((r9) << (((r6 << 2u)) & 31u)));
    if (Z) { r8 = r7; }
    if (Z) { goto L_0014bc58; }
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = r9;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0014bc40; }
    _cfg_wr32(r8, r4);
    _cfg_wr32((r8 + 0x8u), r1);
    _cfg_wr32((r8 + 0x4u), r4);
    _cfg_wr32((r8 + 0xcu), r1);
    r1 = _cfg_rd32((r8 + 0x10u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r8 + 0x10u), r1);
    goto L_0014bc58;
L_0014bbb4:;
    /* nop/hint */
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { goto L_0014bbf0; }
    r1 = r0;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    r2 = r4;
    r3 = 0x0u;
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x8u), r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r2);
L_0014bbf0:;
    _cfg_wr32((r5 + 0x10u), r1);
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bd74; }
    r2 = 0x0u;
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r4);
    _cfg_wr32((r0 + 0xcu), r2);
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = (r0) + (0x4u);
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = (r2) & ~(0xc0000000u);
    goto L_0014bd6c;
L_0014bc40:;
    r0 = _cfg_rd32(r4);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r8 = r7;
L_0014bc58:;
    _cfg_wr32((r5 + 0x10u), r8);
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    if (Z) { goto L_0014bd74; }
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = r9;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0014bcc8; }
    _cfg_wr32(r8, r4);
    _cfg_wr32((r8 + 0x8u), r1);
    _cfg_wr32((r8 + 0x4u), r4);
    _cfg_wr32((r8 + 0xcu), r1);
    r1 = _cfg_rd32((r8 + 0x10u));
    r7 = r8;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r8 + 0x10u), r1);
    goto L_0014bd74;
L_0014bcc8:;
    r0 = _cfg_rd32(r4);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0014bd74;
L_0014bce0:;
    r2 = 0x4u;
    r1 = 0x14u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = r7; }
    if (Z) { goto L_0014bd24; }
    r1 = r0;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    r2 = r4;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((r0 + 0x8u), r7);
    r2 = _cfg_rd32((r0 + 0xcu));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    _cfg_wr32((r0 + 0xcu), r2);
L_0014bd24:;
    _cfg_wr32((r5 + 0x10u), r1);
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = 0x14u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bd74; }
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((r0 + 0xcu), r7);
    r2 = _cfg_rd32((r0 + 0x10u));
    r2 = (r2) & (0xc0000000u);
    _cfg_wr32((r0 + 0x10u), r2);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
L_0014bd6c:;
    r7 = r0;
    _cfg_wr32((r1 + 0xcu), r2);
L_0014bd74:;
    _cfg_wr32((r5 + 0x14u), r7);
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

// DECOMP_FUNC(0x00373848, 760)
extern "C" u32 __h18_lift_00373848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00373848");
extern "C" u32 __h18_lift_00373848(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1; _cfg_logic_f(r6, N, Z);
    r5 = r0;
    if (Z) { goto L_00373b3c; }
    r0 = (r1) + (0x28u);
    r1 = _cfg_rd32((r1 + 0x28u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = (r1) + (r0); }
    if (Z) { r4 = r7; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373b24; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r4); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003738e0; }
    r1 = _cfg_rd32(r4);
    r0 = r5;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    if (Z) { r1 = r7; }
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = r5;
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    r2 = _cfg_rd32((r2 + 0xcu));
    if (Z) { r1 = r7; }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003738e0:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r4) + (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373950; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r4) + (0x4u);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    r0 = r5;
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x4u));
    r0 = r5;
    r1 = (r4) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373950:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r4) + (0x8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003739c0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r4) + (0x8u);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    r0 = r5;
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = r5;
    r1 = (r4) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003739c0:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373a30; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r4) + (0xcu);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    r0 = r5;
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xcu));
    r0 = r5;
    r1 = (r4) + (0xcu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373a30:;
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373aa0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r4) + (0x10u);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    r0 = r5;
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = r5;
    r1 = (r4) + (0x10u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373aa0:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x14u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00373b10; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r4) + (0x14u);
    if (!Z) { r1 = (r1) + (r2); }
    if (Z) { r1 = r7; }
    r0 = r5;
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    r2 = _cfg_rd32(r0);
    if (Z) { r1 = r7; }
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = r5;
    r1 = (r4) + (0x14u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r2) + (r1); }
    r2 = _cfg_rd32(r0);
    r1 = r7;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373b10:;
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373b24:;
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00373b3c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038e4c4, 76)
extern "C" __attribute__((naked)) void engine_func_0038e4c4() {
    asm volatile(
        "str r4, [sp, #-4]!\n"
        "ldr ip, [r0, #0x14]\n"
        "mov r1, #0\n"
        "mov r3, r1\n"
        ".L_16b_0038e4c4_0038e4d4:\n"
        "add r2, r0, r1, lsl #4\n"
        "add r2, r2, ip\n"
        "cmp r2, r3\n"
        "bne .L_16b_0038e4c4_0038e4f0\n"
        "str r1, [r0, #0x10]\n"
        "pop {r4}\n"
        "bx lr\n"
        ".L_16b_0038e4c4_0038e4f0:\n"
        "ldr r4, [r2, #4]\n"
        "cmp r4, #0\n"
        "beq .L_16b_0038e4c4_0038e508\n"
        "cmp r3, #0\n"
        "ldreq r2, [r2, #8]\n"
        "addeq r3, r2, r0\n"
        ".L_16b_0038e4c4_0038e508:\n"
        "add r1, r1, #1\n"
        "b .L_16b_0038e4c4_0038e4d4\n"
    );
}

// DECOMP_FUNC(0x002a7170, 80)
extern "C" u32 engine_func_002a7170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002a71ac; }
    (void)_cfg_sub_f(r1, 0x10000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r2 + 0x8u), r1); }
    if (Z) { goto L_002a71ac; }
    (void)_cfg_sub_f(r1, 0x20000u, N, Z, C, V);
    if (Z) { goto L_002a71b0; }
    (void)_cfg_sub_f(r1, 0x30000u, N, Z, C, V);
    if (!Z) { goto L_002a71ac; }
    _cfg_wr32((r2 + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) | (0x40u);
L_002a71a8:;
    _cfg_wr32((r0 + 0x10u), r1);
L_002a71ac:;
    return r0;
L_002a71b0:;
    _cfg_wr32((r2 + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) | (0x20u);
    goto L_002a71a8;
    return r0;
}

// DECOMP_FUNC(0x003fca08, 100)
extern "C" u32 func_003fca08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003fca24; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0xcu)); }
    if (!Z) { goto L_003fca38; }
    goto L_003fca5c;
L_003fca24:;
    r0 = _cfg_rd16((r0 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003fca38; }
L_003fca30:;
    r0 = 0x1u;
    return r0;
L_003fca38:;
    r0 = 0x0u;
    return r0;
L_003fca40:;
    r12 = _cfg_rd16((r2 + 0x8u));
    r3 = (r2) + (0x8u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!C || Z) { r12 = _cfg_rd16((r3 + 0x2u)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r12, N, Z, C, V); }
    if (C && !Z) { r2 = _cfg_rd32((r2 + 0x4u)); }
    if (!C || Z) { goto L_003fca30; }
L_003fca5c:;
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_003fca40; }
    goto L_003fca38;
    return r0;
}

// DECOMP_FUNC(0x0035bc78, 128)
extern "C" u32 __h18_lift_0035bc78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035bc78");
extern "C" u32 __h18_lift_0035bc78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd32((r0 + 0x18u));
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035bcb8; }
    r3 = (r0) + (0x10u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r12 = (r12) - (0x1u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { goto L_0035bcb8; }
    r12 = _cfg_rd32((r0 + 0xcu));
    r4 = 0x2u;
    r3 = (r4) + ((r3 << 1u));
    r3 = _cfg_rd16((r12 + r3));
    (void)_cfg_sub_f(r3, 0x26u, N, Z, C, V);
    if (Z) { goto L_0035bce4; }
L_0035bcb8:;
    r12 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r12);
    r1 = _cfg_rd32(r1);
    r3 = 0x26u;
    _cfg_wr16((r1 + 0xau), r3);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
L_0035bcd4:;
    _cfg_wr32((r0 + 0x10u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
L_0035bce4:;
    r1 = 0x6u;
    _cfg_wr8((r2 + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x2u);
    goto L_0035bcd4;
    return r0;
}


// DECOMP_FUNC(0x003e8bf8, 132)
extern "C" u32 __h18_lift_003e8bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8bf8");
extern "C" u32 __h18_lift_003e8bf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r0 = 0x1u;
    r6 = _cfg_rd32((sp + 0x10u));
    r4 = (r1) + (0x8u);
    r5 = (r3) + (0x8u);
    r2 = 0x0u;
L_003e8c10:;
    r12 = _cfg_rd32((r3 + 0x4u));
    r12 = (r0) & ~(r12); _cfg_logic_f(r12, N, Z);
    if (!Z) { goto L_003e8c4c; }
    r7 = (r5) + ((r2 << 2u));
    s[0] = _cfg_rd32(r6);
    s[1] = _cfg_rd32(r7);
    r12 = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r12 = (r0) & ~(r12); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_003e8c68; }
    r7 = (r4) + ((r2 << 2u));
    _cfg_wr32(r7, s[0]);
    r12 = _cfg_rd32((r1 + 0x4u));
    r12 = (r12) | (r0);
    _cfg_wr32((r1 + 0x4u), r12);
L_003e8c4c:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    r0 = (r0 << 1u);
    if (N != V) { goto L_003e8c10; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_003e8c68:;
    r12 = (r4) + ((r2 << 2u));
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32(r12, s[0]);
    goto L_003e8c4c;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0014c2d0, 152)
extern "C" u32 func_0014c2d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r3 = _cfg_rd8((r0 + 0x18cu));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0014c34c; }
    r3 = (r0) + (0x184u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C || Z) { goto L_0014c314; }
    r1 = (r1) + (r3);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (C && !Z) { goto L_0014c348; }
    r2 = _cfg_rd32((r0 + 0x17cu));
    _cfg_wr32((r0 + 0x184u), r1);
    r2 = (r2) + ((r3 << 2u));
    goto L_0014c330;
L_0014c314:;
    r5 = _cfg_rd32((r0 + 0x180u));
    r4 = (r3) + (r1);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!C) { goto L_0014c354; }
    r1 = _cfg_rd32((r0 + 0x17cu));
    _cfg_wr32((r0 + 0x184u), r4);
    r2 = (r1) + ((r3 << 2u));
L_0014c330:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014c348; }
    r1 = _cfg_rd32((r0 + 0x184u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr8((r0 + 0x18cu), r1); }
L_0014c348:;
    r0 = r2;
L_0014c34c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_0014c354:;
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (C) { _cfg_wr32((r0 + 0x184u), r1); }
    if (C) { r2 = _cfg_rd32((r0 + 0x17cu)); }
    if (C) { goto L_0014c330; }
    goto L_0014c348;
    return r0;
}

// DECOMP_FUNC(0x003e88cc, 152)
extern "C" u32 __h18_lift_003e88cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e88cc");
extern "C" u32 __h18_lift_003e88cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = _cfg_rd32(sp);
    r2 = r3;
    r3 = 0x2u;
    s[0] = _cfg_rd32(r12);
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    r5 = (r1) + (0x8u);
    r6 = (r2) + (0x8u);
    r12 = 0x0u;
    if (Z || (N != V)) { goto L_003e8944; }
L_003e88fc:;
    r4 = _cfg_rd32((r2 + 0x4u));
    r4 = (r0) & ~(r4); _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_003e8934; }
    r7 = (r6) + ((r12 << 2u));
    r4 = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32(r7);
    r4 = (r0) & ~(r4); _cfg_logic_f(r4, N, Z);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    if (Z) { goto L_003e8950; }
    r7 = (r5) + ((r12 << 2u));
    _cfg_wr32(r7, s[1]);
    r4 = _cfg_rd32((r1 + 0x4u));
    r4 = (r4) | (r0);
    _cfg_wr32((r1 + 0x4u), r4);
L_003e8934:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    r0 = (r0 << 1u);
    if (N != V) { goto L_003e88fc; }
L_003e8944:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_003e8950:;
    r4 = (r5) + ((r12 << 2u));
    s[2] = _cfg_rd32(r4);
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32(r4, s[1]);
    goto L_003e8934;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x003e42c0, 220)
extern "C" u32 __h18_lift_003e42c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e42c0");
extern "C" u32 __h18_lift_003e42c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = s[0];
    r3 = (r0) + (0x40000000u);
    r3 = _cfg_add_f(r3, 0x800000u, N, Z, C, V);
    if (Z) { goto L_003e434c; }
    r3 = _cfg_rd32((r1 + 0x3cu));
    r0 = 0x10u;
    r0 = (r0) & ~(r3); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4350; }
    s[1] = _cfg_rd32(r1);
    s[2] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32(r1, s[1]);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x8u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x10u));
    s[2] = _cfg_rd32((r2 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x10u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x14u));
    s[2] = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x14u), s[1]);
    s[2] = _cfg_rd32((r2 + 0x18u));
    s[1] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x18u), s[1]);
L_003e4340:;
    r0 = (r3) & ~(0x10u);
    r0 = (r0) | (0x800u);
    _cfg_wr32((r1 + 0x3cu), r0);
L_003e434c:;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_003e4350:;
    s[1] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x10u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x14u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x14u), s[1]);
    s[1] = _cfg_rd32((r2 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x18u), s[0]);
    goto L_003e4340;
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x003556b8, 296)
extern "C" u32 __h18_lift_003556b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003556b8");
extern "C" u32 __h18_lift_003556b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = r0;
    r5 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0xcu);
    if (Z) { r0 = 0x2u; }
    if (N == V) { goto L_003556f4; }
    (void)_cfg_add_f(r1, 0x8u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
L_003556e0:;
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035570c; }
    goto L_003557b0;
L_003556f4:;
    /* nop/hint */
    if (Z || (N != V)) { goto L_003556e0; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3u; }
    if (!Z && (N == V)) { r0 = 0x4u; }
    goto L_003556e0;
L_0035570c:;
    r7 = 0x0u;
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32(r5);
    r1 = (sp) + (0x4u);
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003557b4; }
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = sp;
    r3 = _cfg_rd32((r0 + 0x3cu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003557b4; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x14u));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0035578c; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r7;
    goto L_003557b4;
L_0035578c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (N == V) { goto L_003557c8; }
    (void)_cfg_add_f(r4, 0x8u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
L_003557a4:;
    r1 = _cfg_rd32(sp);
    r0 = (r5) + ((r0 << 2u));
    _cfg_wr32((r0 + 0xcu), r1);
L_003557b0:;
    r0 = 0x0u;
L_003557b4:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { _cfg_wr32((r6 + 0x18u), r4); }
    sp = (sp) + (0xcu);
    if (Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003557c8:;
    /* nop/hint */
    if (Z || (N != V)) { goto L_003557a4; }
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3u; }
    if (!Z && (N == V)) { r0 = 0x4u; }
    goto L_003557a4;
    return r0;
}
// DECOMP_FUNC(0x00151d94, 464)
extern "C" u32 __h18_lift_00151d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151d94");
extern "C" u32 __h18_lift_00151d94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x3u;
    (void)_cfg_sub_f(r2, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151db8; }
    r2 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { goto L_00151dc0; }
L_00151db8:;
    r0 = 0x0u;
    return r0;
L_00151dc0:;
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
    return r0;
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = r0;
    r3 = (((r1 >> 24u)) >= 32u ? 0u : ((r3) >> (((r1 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r3, 0x7u, N, Z, C, V);
    r12 = 0x1u;
    r2 = (~(0x0u));
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    if (!C) { switch (r3) { case 0u: goto L_00151e44; case 1u: goto L_00151e10; case 2u: goto L_00151ef8; case 3u: goto L_00151e50; case 4u: goto L_00151e44; case 5u: goto L_00151e88; case 6u: goto L_00151ec0; default: break; } }
    goto L_00151e44;
L_00151e10:;
    (void)_cfg_sub_f(r12, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00151e44; }
L_00151e40:;
    r2 = _cfg_rd32(r0);
L_00151e44:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = r2;
    return r0;
L_00151e50:;
    r3 = 0x3u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r3 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00151e44; }
    goto L_00151e40;
L_00151e88:;
    r3 = 0x5u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00151e44; }
    goto L_00151e40;
L_00151ec0:;
    r3 = 0x6u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r3 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00151e44; }
    goto L_00151e40;
L_00151ef8:;
    r3 = 0x2u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r4 = _cfg_rd32((r0 + 0xcu));
    r3 = (r1) & ~(0xff000000u);
    r1 = (r4) + (r0);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r3 = (r1) + ((r3 << 3u));
    r3 = _cfg_rd32((r3 + 0x8u));
    r1 = _cfg_add_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_00151e44; }
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_00151e44; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_00151e44; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00151e44; }
    goto L_00151e40;
    return r0;
}

// DECOMP_FUNC(0x0012c69c, 736)
extern "C" u32 __h18_lift_0012c69c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012c69c");
extern "C" u32 __h18_lift_0012c69c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd8((r1 + 0xc0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c6c8; }
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x20u);
    _cfg_wr32(r0, r12);
L_0012c6c8:;
    r12 = _cfg_rd32((r1 + 0xbcu));
    r3 = (r1) + (0xbcu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r12); }
    if (Z) { r3 = 0x0u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c74c; }
    r12 = _cfg_rd8((r3 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012c74c; }
    r3 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r3, 0x10000000u, N, Z, C, V);
    if (Z) { goto L_0012c908; }
    if (!Z && (N == V)) { goto L_0012c71c; }
    (void)_cfg_sub_f(r3, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_0012c730; }
    (void)_cfg_sub_f(r3, 0x4000000u, N, Z, C, V);
    if (Z) { goto L_0012c940; }
    (void)_cfg_sub_f(r3, 0x8000000u, N, Z, C, V);
    if (!Z) { goto L_0012c74c; }
    goto L_0012c924;
L_0012c71c:;
    (void)_cfg_sub_f(r3, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_0012c8ec; }
    (void)_cfg_sub_f(r3, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0012c74c; }
    goto L_0012c940;
L_0012c730:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x1cu);
L_0012c748:;
    _cfg_wr32(r0, r12);
L_0012c74c:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r7 = (r5) & ~(0xffu);
    r3 = (r2) + (0x4u);
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x188u);
    _cfg_wr32(r0, r12);
    r4 = _cfg_rd32(r2);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    r6 = (r4 << 16u);
    r4 = (r4) & (0xffu);
    r5 = _cfg_asr32(r6, 24u);
    r4 = (r4) | (r7);
    r5 = (r5 << 8u);
    r4 = (r4) & ~(0xff00u);
    r5 = (r5) & (0xff00u);
    r4 = (r4) | (r5);
    r6 = (r12 << 2u);
    r12 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x20u;
    _cfg_wr32((r0 + 0x4u), r5);
    r7 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r7, 0x20u, N, Z, C, V);
    if (C) { r5 = r7; }
    _cfg_wr32((r0 + 0x8u), r5);
    r7 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, r12, N, Z, C, V);
    if (!C) { r5 = r12; }
    r7 = (r7) + (0x1fu);
    r7 = (r7) & ~(0x1fu);
    r6 = (r6) + (r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r12 = r0;
    _cfg_wr32((r0 + 0x8u), r5);
    if (Z) { goto L_0012c95c; }
    r5 = _cfg_rd32((r12 + 0x4u));
    r7 = _cfg_rd32(r12);
    r8 = (r7) + (r5);
    r7 = (r5) - (0x1u);
    r5 = (r8) - (0x1u);
    r5 = (r5) & ~(r7);
    r5 = (r5) + (0x14u);
    _cfg_wr32(r12, r5);
    r8 = _cfg_rd32((r12 + 0x4u));
    r5 = (r5) + (r8);
    r5 = (r5) - (0x1u);
    r5 = (r5) & ~(r7);
    r5 = (r5) + ((r3 << 2u));
L_0012c81c:;
    r12 = (r4 << 16u);
    _cfg_wr32(r0, r5);
    r12 = _cfg_asr32(r12, 24u); _cfg_logic_f(r12, N, Z);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r12 = _cfg_rd32((r1 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0012c8a0; }
    r4 = _cfg_rd32((r0 + 0x4u));
    r5 = _cfg_rd32(r0);
    r2 = (r12) * (r2);
    r5 = (r5) + (r4);
    r4 = (r4) - (0x1u);
    r5 = (r5) - (0x1u);
    r4 = (r5) & ~(r4);
    r4 = (r4) + (0x2cu);
    r5 = (r12 << 2u);
    _cfg_wr32(r0, r4);
    r12 = _cfg_rd32((r0 + 0x4u));
    r1 = r0;
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (r5);
    r4 = (r2 << 2u);
    _cfg_wr32(r1, r12);
    r2 = _cfg_rd32((r1 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (r4);
    _cfg_wr32(r0, r2);
L_0012c8a0:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r1 = (r1) + (0x14u);
    if (Z) { goto L_0012c8e0; }
    _cfg_wr32(r0, r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (r2);
    r2 = (r2) - (0x1u);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r2);
    r1 = (r1) + ((r3 << 2u));
L_0012c8e0:;
    _cfg_wr32(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_0012c8ec:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x24u);
    goto L_0012c748;
L_0012c908:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x8u);
    goto L_0012c748;
L_0012c924:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x18u);
    goto L_0012c748;
L_0012c940:;
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (r12);
    r12 = (r12) - (0x1u);
    r4 = (r4) - (0x1u);
    r12 = (r4) & ~(r12);
    r12 = (r12) + (0x28u);
    goto L_0012c748;
L_0012c95c:;
    r5 = _cfg_rd32((r12 + 0x4u));
    r6 = _cfg_rd32(r12);
    r6 = (r6) + (r5);
    r5 = (r5) - (0x1u);
    r6 = (r6) - (0x1u);
    r5 = (r6) & ~(r5);
    r5 = (r5) + (0x14u);
    goto L_0012c81c;
    return r0;
}
