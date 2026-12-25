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

extern "C" u32 __h18_call_0035ffd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035ffd8"); // 0x0035ffd8



extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002aca14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aca14"); // 0x002aca14
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc9d8"); // 0x002bc9d8
extern "C" u32 __h18_call_002c0144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0144"); // 0x002c0144
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002cc110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cc110"); // 0x002cc110
extern "C" u32 __h18_call_00356ed0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356ed0"); // 0x00356ed0
extern "C" u32 __h18_call_003e698c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e698c"); // 0x003e698c
extern "C" u32 __h18_call_003e69c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e69c0"); // 0x003e69c0


extern "C" u32 camp_func_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028fde4
extern "C" u32 camp_func_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e8e8
extern "C" u32 engine_func_0021f43c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021f43c
extern "C" u32 engine_func_00234a3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00234a3c
extern "C" u32 engine_func_0023963c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023963c
extern "C" u32 engine_func_00246874(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246874
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_001215dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001215dc
extern "C" u32 func_0023a774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a774
extern "C" u32 func_00292300(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292300
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_002c85f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c85f0
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae650
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94
extern "C" u32 ui_func_00380b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00380b4c


extern "C" void camp_func_002c0144();
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex);
extern "C" void engine_func_002bc9d8();
extern "C" void engine_func_0035ffd8();
extern "C" void func_002aca14();
extern "C" void func_00356ed0();
extern "C" void func_003e698c();
extern "C" void func_003e69c0();
extern "C" void script_vm_func_002cc110();
extern "C" void shop_func_002337a0();

// DECOMP_FUNC(0x0037a548, 20)
extern "C" u32 func_0037a548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_001215dc(a0, a1, a2, a3);
    return a0;
}
// DECOMP_FUNC(0x003bbec0, 20)
extern "C" u32 camp_func_003bbec0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0021f43c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}
// DECOMP_FUNC(0x003c3044, 20)
extern "C" u32 __h18_lift_003c3044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c3044");
extern "C" u32 __h18_lift_003c3044(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x0u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c3058, 20)
extern "C" u32 __h18_lift_003c3058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c3058");
extern "C" u32 __h18_lift_003c3058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r12 = 0x3u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002c0144(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dce60, 20)
extern "C" u32 script_vm_func_003dce60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00246874(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003dd1f4, 20)
extern "C" u32 engine_func_003dd1f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00246874(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003e0790, 20)
extern "C" u32 engine_func_003e0790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0023963c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003e7024, 20)
extern "C" u32 __h18_lift_003e7024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7024");
extern "C" u32 __h18_lift_003e7024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_003e698c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e706c, 20)
extern "C" u32 __h18_lift_003e706c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e706c");
extern "C" u32 __h18_lift_003e706c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_003e69c0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022737c, 24)
extern "C" u32 __h18_lift_0022737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022737c");
extern "C" u32 __h18_lift_0022737c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    { u32 _a = (r0 + 0x58u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227394, 24)
extern "C" u32 __h18_lift_00227394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227394");
extern "C" u32 __h18_lift_00227394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    { u32 _a = (r0 + 0x7cu); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022ba54, 24)
extern "C" u32 __h18_lift_0022ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba54");
extern "C" u32 __h18_lift_0022ba54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x530u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022f34c, 24)
extern "C" u32 func_0022f34c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = shop_func_002ae650(a0, a1, a2, a3);
    u32 t1 = (t0 == 0xau) ? (0x1u) : (t0);
    u32 t2 = (t0 != 0xau) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00240e04, 24)
extern "C" u32 script_vm_func_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = (t1 + 0x200u);
    return t2;
}
// DECOMP_FUNC(0x00241d70, 24)
extern "C" u32 script_vm_func_00241d70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x201u)));
    return t2;
}

// DECOMP_FUNC(0x0025c064, 24)
extern "C" u32 __h18_lift_0025c064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c064");
extern "C" u32 __h18_lift_0025c064(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, lr);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    r1 = sp;
    r0 = __h18_call_002cc110(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002762d0, 24)
extern "C" u32 script_vm_func_002762d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + a0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0xbd8u)));
    return t2;
}

// DECOMP_FUNC(0x00288918, 24)
extern "C" u32 script_vm_func_00288918(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00240e04(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>(t0));
    u32 t2 = (t1 & 0x40u);
    u32 t3 = (t2 >> 0x6u);
    return t3;
}

// DECOMP_FUNC(0x00288930, 24)
extern "C" u32 script_vm_func_00288930(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00240e04(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>(t0));
    u32 t2 = (t1 & 0x20u);
    u32 t3 = (t2 >> 0x5u);
    return t3;
}

// DECOMP_FUNC(0x0028ec78, 24)
extern "C" u32 battle_func_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0028fde4(a0, a1, a2, a3);
    u32 t1 = (static_cast<s32>(t0) > static_cast<s32>(0x0u)) ? (0x1u) : (t0);
    u32 t2 = (static_cast<s32>(t0) <= static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00299224, 24)
extern "C" u32 script_vm_func_00299224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x7u)))) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 & 0x1u)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002a63f8, 24)
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex) {
    const u32 record = engine_func_002b96f0(group, subindex);
    return (*reinterpret_cast<const u32*>(record + 0x10u) & 4u) != 0 ? 1u : 0u;
}

// DECOMP_FUNC(0x002b7488, 24)
extern "C" u32 __h18_lift_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488");
extern "C" u32 __h18_lift_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = sp;
    r0 = 0x208u;
    r0 = __h18_call_002bc9d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b756c, 24)
extern "C" u32 engine_func_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t3 = (t2 + t1);
    return t3;
}

// DECOMP_FUNC(0x002c0c5c, 24)
extern "C" u32 ui_func_002c0c5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0x51u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x002cd844, 24)
extern "C" u32 func_002cd844(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00292300(0x0u, 0x1u, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002df798, 24)
extern "C" u32 engine_func_002df798(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + a0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0xc18u)));
    return t2;
}

// DECOMP_FUNC(0x002e4238, 24)
extern "C" u32 camp_func_002e4238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0029e8e8(0x0u, 0x0u, a2, a3);
    return 0x1u;
}
// DECOMP_FUNC(0x00310d00, 24)
extern "C" u32 func_00310d00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002c85f0(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x5u) ? (0x0u) : (t0);
    u32 t2 = (t0 != 0x5u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00316e2c, 24)
extern "C" u32 engine_func_00316e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x1cu)));
    u32 t2 = (t1 != 0x1u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0032483c, 24)
extern "C" u32 ui_func_0032483c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00328658, 24)
extern "C" u32 ui_func_00328658(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00328670, 24)
extern "C" u32 ui_func_00328670(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00343d28, 24)
extern "C" u32 engine_func_00343d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x10u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00348a94, 24)
extern "C" u32 func_00348a94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00380b4c(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x20u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x24u)) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x00351028, 24)
extern "C" u32 func_00351028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x158u);
    u32 t1 = func_0023a774(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x003537e8, 24)
extern "C" u32 __h18_lift_003537e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003537e8");
extern "C" u32 __h18_lift_003537e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x14u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0035ffd8(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354d50, 24)
extern "C" u32 __h18_lift_00354d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354d50");
extern "C" u32 __h18_lift_00354d50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = (r0) + (0x8u);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r1);
    r0 = __h18_call_002aca14(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00354d68, 24)
extern "C" u32 __h18_lift_00354d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354d68");
extern "C" u32 __h18_lift_00354d68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = (r0) + (0x8u);
    r12 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00356ed0(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00383884, 24)
extern "C" u32 __h18_lift_00383884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00383884");
extern "C" u32 __h18_lift_00383884(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0xd0cu));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038b600, 24)
extern "C" u32 func_0038b600(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x88u);
    u32 t1 = engine_func_00234a3c(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}
