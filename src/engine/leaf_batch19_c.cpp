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

extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_003513dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003513dc"); // 0x003513dc


extern "C" u32 __h18_call_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235ddc"); // 0x00235ddc
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60


extern "C" u32 __h18_call_0015a044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a044"); // 0x0015a044
extern "C" u32 __h18_call_0015a050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a050"); // 0x0015a050
extern "C" u32 __h18_call_0015eef8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015eef8"); // 0x0015eef8
extern "C" u32 __h18_call_002a9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002a9acc"); // 0x002a9acc


extern "C" u32 __h18_call_00138f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00138f44"); // 0x00138f44



extern "C" u32 __h18_call_00118488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdProcess_func_00118488"); // 0x00118488
extern "C" u32 __h18_call_0013aef0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013aef0"); // 0x0013aef0
extern "C" u32 __h18_call_00225dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225dac"); // 0x00225dac
extern "C" u32 __h18_call_0023d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d448"); // 0x0023d448
extern "C" u32 __h18_call_00253fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253fa0"); // 0x00253fa0
extern "C" u32 __h18_call_002546ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002546ec"); // 0x002546ec
extern "C" u32 __h18_call_00282d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282d98"); // 0x00282d98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a728c"); // 0x002a728c
extern "C" u32 __h18_call_002aad14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aad14"); // 0x002aad14
extern "C" u32 __h18_call_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad4f0"); // 0x002ad4f0
extern "C" u32 __h18_call_002ad714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad714"); // 0x002ad714
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b5a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5a1c"); // 0x002b5a1c
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c3a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a44"); // 0x002c3a44
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002d81d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d81d0"); // 0x002d81d0
extern "C" u32 __h18_call_00322cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00322cc4"); // 0x00322cc4
extern "C" u32 __h18_call_00324db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00324db0"); // 0x00324db0
extern "C" u32 __h18_call_003492d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003492d8"); // 0x003492d8
extern "C" u32 __h18_call_00377dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00377dac"); // 0x00377dac
extern "C" u32 __h18_call_003aff38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aff38"); // 0x003aff38
extern "C" u32 __h18_call_003e69a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e69a8"); // 0x003e69a8
extern "C" u32 __h18_call_003f8b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8b6c"); // 0x003f8b6c


extern "C" u32 AsdCamera_func_00310124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00310124
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae4c4
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002f6ac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f6ac0
extern "C" u32 func_00245318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245318
extern "C" u32 func_00379660(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00379660
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c


extern "C" u32 battle_func_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024eed4
extern "C" u32 battle_func_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae3f0
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a0c4
extern "C" u32 func_0028412c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028412c
extern "C" u32 script_vm_func_002954cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002954cc
extern "C" u32 script_vm_func_0029923c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029923c
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e78
extern "C" u32 script_vm_func_0033b2e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033b2e0
extern "C" u32 ui_func_00249da4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249da4
extern "C" u32 ui_func_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f0d8
extern "C" u32 ui_func_002b902c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b902c
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdModel_func_002a9acc();
extern "C" void AsdProcess_func_00118488();
extern "C" void battle_func_0013aef0();
extern "C" void battle_func_002ad4f0();
extern "C" void camp_func_00253fa0();
extern "C" void camp_func_002b4854();
extern "C" void engine_func_002a728c();
extern "C" void engine_func_002aad14();
extern "C" void engine_func_002c3628();
extern "C" void engine_func_002c3a44();
extern "C" void engine_func_003492d8();
extern "C" void engine_func_003513dc();
extern "C" void engine_func_00377dac();
extern "C" void func_0015a044();
extern "C" void func_0015a050();
extern "C" void func_0015eef8();
extern "C" void func_00225dac();
extern "C" void func_00235ddc();
extern "C" void func_0023d448();
extern "C" void func_002546ec();
extern "C" void func_002a337c();
extern "C" void func_002a6d94();
extern "C" void func_002a7094();
extern "C" void func_002ad714();
extern "C" void func_002b5a1c();
extern "C" void func_00322cc4();
extern "C" void func_003aff38();
extern "C" void func_003e69a8();
extern "C" void func_003f8b6c();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_00324db0();
extern "C" void ui_func_00138f44();
extern "C" void ui_func_00282d98();
extern "C" void ui_func_002c0ac8();
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_002d81d0();

// DECOMP_FUNC(0x00276550, 48)
extern "C" u32 script_vm_func_00276550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x2u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0x1u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0027f10c, 48)
extern "C" u32 script_vm_func_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x1u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0x0u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0028ec44, 48)
extern "C" u32 __h18_lift_0028ec44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec44");
extern "C" u32 __h18_lift_0028ec44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x3bu, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (C && !Z) { goto L_0028ec6c; }
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6du));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0028ec70; }
L_0028ec6c:;
    r0 = 0x0u;
L_0028ec70:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002915b4, 48)
extern "C" u32 __h18_lift_002915b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002915b4");
extern "C" u32 __h18_lift_002915b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x1cu);
    r12 = (sp) + (0x20u);
    lr = (sp) + (0xcu);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r12 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    _cfg_wr32((sp + 0x8u), r12);
    r0 = __h18_call_002d81d0(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b6e10, 48)
extern "C" u32 __h18_lift_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10");
extern "C" u32 __h18_lift_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b6e38; }
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002b6e3c; }
L_002b6e38:;
    r0 = 0x0u;
L_002b6e3c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5978, 48)
extern "C" u32 __h18_lift_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978");
extern "C" u32 __h18_lift_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r12 = (sp) + (0x18u);
    lr = (sp) + (0x4u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r12 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((sp + 0x10u), r12);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_00118488(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d87b0, 48)
extern "C" u32 battle_func_002d87b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002dcd38, 48)
extern "C" u32 engine_func_002dcd38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = engine_func_002b47cc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = engine_func_002b47cc(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x98u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x98u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x002e231c, 48)
extern "C" u32 engine_func_002e231c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00249da4(t0, t1, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e291c, 48)
extern "C" u32 engine_func_002e291c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_0029923c(t1, t2, 0u, 0u);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4968, 48)
extern "C" u32 func_002e4968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002ae4c4(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002ae4c4(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x54u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x54u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x002ee9c8, 48)
extern "C" u32 battle_func_002ee9c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002fe184, 48)
extern "C" u32 battle_func_002fe184(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x0030bb60, 48)
extern "C" u32 engine_func_0030bb60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_002954cc(t1, t2, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c204, 48)
extern "C" u32 func_0031c204(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0024eed4(0x0u, 0x1u, a2, a3);
    u32 t1 = battle_func_0024eed4(0x0u, 0x2u, 0u, 0u);
    u32 t2 = battle_func_0024eed4(0x0u, 0x3u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0034dff8, 48)
extern "C" u32 ui_func_0034dff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    *reinterpret_cast<u32*>((t0 + 0x24u)) = static_cast<u32>(0x0u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    u32 t2 = ui_func_002c0a6c(t1, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x00377bf0, 48)
extern "C" u32 __h18_lift_00377bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377bf0");
extern "C" u32 __h18_lift_00377bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x10u);
    r4 = 0x0u;
    r12 = _cfg_rd32((sp + 0x18u));
    lr = (sp) + (0x4u);
    _cfg_wr32(sp, r4);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = r4;
    r0 = __h18_call_00377dac(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = (r0) & (0xffu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380500, 48)
extern "C" u32 func_00380500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00379660(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x190u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x45cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x45du)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((a0 + 0x45eu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x450u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x454u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003c2c7c, 48)
extern "C" u32 ui_func_003c2c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x5u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xeu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2cac, 48)
extern "C" u32 ui_func_003c2cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x5u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002bffbc(0xeu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2cdc, 48)
extern "C" u32 ui_func_003c2cdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x6u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xfu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d0c, 48)
extern "C" u32 ui_func_003c2d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x4u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xdu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d3c, 48)
extern "C" u32 ui_func_003c2d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x3u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xcu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d6c, 48)
extern "C" u32 ui_func_003c2d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x6u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002bffbc(0xfu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c8a78, 48)
extern "C" u32 script_vm_func_003c8a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6e78(a0, a1, a2, a3);
    if (t0 == 0x2u) {
        u32 t1 = battle_func_002b6e60(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x46u)));
        u32 t3 = camp_func_0022a0c4(t2, 0u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x4u)));
        u32 t5 = (t4 >> 0x1u);
    }
    return 0x0u;
}

// DECOMP_FUNC(0x003d701c, 48)
extern "C" u32 __h18_lift_003d701c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d701c");
extern "C" u32 __h18_lift_003d701c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r2 = 0x0u;
    r0 = s[2];
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = (r4) + (0x44u);
    r0 = __h18_call_002546ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x634u));
    r1 = (r1) | (0x400000u);
    _cfg_wr32((r4 + 0x634u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003db168, 48)
extern "C" u32 func_003db168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<u16>(a1));
    u32 t1 = (a3 != 0x0u) ? (0x1u) : (a2);
    u32 t2 = (a3 == 0x0u) ? (0x0u) : (t1);
    u32 t3 = engine_func_002f6ac0(a2, t0, t2, a3);
    u32 t4 = (a0 + 0x1c00u);
    u32 t5 = (t4 + 0xfcu);
    *reinterpret_cast<u32*>(t5) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x003e70f8, 48)
extern "C" u32 __h18_lift_003e70f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e70f8");
extern "C" u32 __h18_lift_003e70f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r1;
    r0 = __h18_call_003e69a8(r0, r1, r2, r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (0x20u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r4 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f7240, 48)
extern "C" u32 __h18_lift_003f7240(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003f7240");
extern "C" u32 __h18_lift_003f7240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r12 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd8((r0 + 0x8u));
    r4 = _cfg_rd8((r0 + 0x9u));
    r0 = _cfg_rd8s((r0 + 0xau));
    sp = (sp) - (0x8u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = r12;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c3a44(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9150, 48)
extern "C" u32 __h18_lift_003f9150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9150");
extern "C" u32 __h18_lift_003f9150(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_003f8b6c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd8((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = (r1) + ((r0 << 8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00129c24, 52)
extern "C" u32 __h18_lift_00129c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00129c24");
extern "C" u32 __h18_lift_00129c24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r4 = r3;
    r0 = __h18_call_002ad4f0(r0, r1, r2, r3);
    r3 = r7;
    r2 = r6;
    r1 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0013aef0(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012a5f8, 52)
extern "C" u32 __h18_lift_0012a5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a5f8");
extern "C" u32 __h18_lift_0012a5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr8((sp + 0xcu), r1);
    r1 = (sp) + (0x8u);
    r0 = 0x5u;
    r2 = 0x8u;
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0x4u), r3);
    r0 = __h18_call_002b5a1c(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139f20, 52)
extern "C" u32 __h18_lift_00139f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139f20");
extern "C" u32 __h18_lift_00139f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r12 = _cfg_rd16s((r1 + 0xau));
    r3 = _cfg_rd8s((r1 + 0x8u));
    r4 = _cfg_rd8s((r1 + 0x9u));
    r2 = _cfg_rd8s((r1 + 0x7u));
    sp = (sp) - (0x10u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = _cfg_rd8s((r1 + 0x5u));
    r2 = _cfg_rd8s((r1 + 0x4u));
    r1 = _cfg_rd32(r1);
    r0 = __h18_call_002ad714(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00139fd8, 52)
extern "C" u32 __h18_lift_00139fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139fd8");
extern "C" u32 __h18_lift_00139fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_00139fe4:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x1dcu);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = __h18_call_0015a044(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00139fe4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015209c, 52)
extern "C" u32 __h18_lift_0015209c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015209c");
extern "C" u32 __h18_lift_0015209c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x1u;
    r1 = sp;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001520c8; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001520cc; }
L_001520c8:;
    r0 = 0x1u;
L_001520cc:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015dd3c, 52)
extern "C" u32 __h18_lift_0015dd3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dd3c");
extern "C" u32 __h18_lift_0015dd3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0015dd48:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x1dcu);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = __h18_call_0015a050(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0015dd48; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015dee8, 52)
extern "C" u32 __h18_lift_0015dee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015dee8");
extern "C" u32 __h18_lift_0015dee8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_0015def4:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x1dcu);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = __h18_call_0015eef8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0015def4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a518, 52)
extern "C" u32 __h18_lift_0023a518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a518");
extern "C" u32 __h18_lift_0023a518(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_00225dac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xeu; }
    if (Z) { goto L_0023a548; }
    r0 = __h18_call_003aff38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x14u; }
    if (!Z) { r0 = 0x0u; }
L_0023a548:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002487e4, 52)
extern "C" u32 __h18_lift_002487e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002487e4");
extern "C" u32 __h18_lift_002487e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002a728c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00248814; }
    r1 = r0;
    r0 = r3;
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8s((r0 + 0xdu)); }
L_00248814:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00258074, 52)
extern "C" u32 __h18_lift_00258074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00258074");
extern "C" u32 __h18_lift_00258074(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x28u);
    r4 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_00253fa0(r0, r1, r2, r3);
    r0 = sp;
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    sp = (sp) + (0x28u);
    r0 = (((r0 >> 10u)) >= 32u ? 0u : ((r0) >> (((r0 >> 10u)) & 31u)));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a6410, 52)
extern "C" u32 __h18_lift_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410");
extern "C" u32 __h18_lift_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = r0;
    r0 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002a728c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r1 = r0;
    if (Z) { goto L_002a6440; }
    r0 = r3;
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr8((r0 + 0xdu), r1); }
L_002a6440:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3188, 52)
extern "C" u32 __h18_lift_002c3188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3188");
extern "C" u32 __h18_lift_002c3188(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    r12 = (sp) + (0x4u);
    r3 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = r3;
    _cfg_wr32((sp + 0x10u), r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32(sp, r1);
    r1 = r3;
    r0 = __h18_call_002aad14(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c541c, 52)
extern "C" u32 __h18_lift_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c");
extern "C" u32 __h18_lift_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00138f44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (~(0x1u)); }
    if (Z) { r1 = (~(0x0u)); }
L_002c543c:;
    r0 = _cfg_rd32(r4);
    _cfg_wr32(r4, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c543c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e2040, 52)
extern "C" u32 __h18_lift_002e2040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e2040");
extern "C" u32 __h18_lift_002e2040(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00322cc4(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_002e2070; }
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e2070; }
    r0 = r4;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x94u), r1);
L_002e2070:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e3b7c, 52)
extern "C" u32 engine_func_002e3b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x1f00u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xc6u)));
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(t0)) ? (0x1u) : (t3);
    u32 t5 = (static_cast<s32>(t3) > static_cast<s32>(t0)) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e42ac, 52)
extern "C" u32 __h18_lift_002e42ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e42ac");
extern "C" u32 __h18_lift_002e42ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x1bcu);
    r1 = 0x1u;
    r2 = _cfg_rd32(r0);
    r1 = (r2) | ((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u))));
    _cfg_wr32(r0, r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003002dc, 52)
extern "C" u32 engine_func_003002dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(static_cast<u16>(t0));
    u32 t4 = script_vm_func_0033b2e0(t2, t3, t1, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312538, 52)
extern "C" u32 engine_func_00312538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x1f00u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xcau)));
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(t0)) ? (0x1u) : (t3);
    u32 t5 = (static_cast<s32>(t3) > static_cast<s32>(t0)) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c34c, 52)
extern "C" u32 engine_func_0031c34c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = (t0 + (t2 << 0x1u));
    u32 t4 = (t3 + 0xd00u);
    *reinterpret_cast<u16*>((t4 + 0x5cu)) = static_cast<u16>(t1);
    return 0x1u;
}

// DECOMP_FUNC(0x00322d3c, 52)
extern "C" u32 __h18_lift_00322d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00322d3c");
extern "C" u32 __h18_lift_00322d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = ((r0) & 0xFFFFu);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r0 = r4;
    r0 = __h18_call_003492d8(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00325410, 52)
extern "C" u32 engine_func_00325410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00245318(t1, 0x4u, 0u, 0u);
    u32 t3 = Tbb_GetPayloadData(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0x2u)));
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00325444, 52)
extern "C" u32 engine_func_00325444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00245318(t1, 0x4u, 0u, 0u);
    u32 t3 = Tbb_GetPayloadData(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>(t4));
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00328c0c, 52)
extern "C" u32 __h18_lift_00328c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00328c0c");
extern "C" u32 __h18_lift_00328c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = r1;
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002a9acc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003340dc, 52)
extern "C" u32 battle_func_003340dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002ae3f0(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x22u)));
    u32 t2 = func_0028412c(t0, a1, 0x4u, 0u);
    u32 t3 = (t1 - t2);
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(0x0u)) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x0034227c, 52)
extern "C" u32 __h18_lift_0034227c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034227c");
extern "C" u32 __h18_lift_0034227c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x2f0u);
    r1 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r2 = 0x1u;
    r0 = ((r3) >= 32u ? 0u : ((r2) << ((r3) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00342338, 52)
extern "C" u32 __h18_lift_00342338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00342338");
extern "C" u32 __h18_lift_00342338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r0 = (r0) + (0x2000u);
    r0 = (r0) + (0x2f0u);
    r1 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r2 = 0x1u;
    r0 = ((r3) >= 32u ? 0u : ((r2) << ((r3) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003492a4, 52)
extern "C" u32 ui_func_003492a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f400u);
    u32 t2 = (t0 + 0x1f800u);
    u32 t3 = (t1 + 0x58u);
    u32 t4 = (t2 + 0x5cu);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t7 = (t5 - t6);
    u32 t8 = (t7 >= 0x384u) ? (0x1u) : (t7);
    u32 t9 = (t7 < 0x384u) ? (0x0u) : (t8);
    return t9;
}

// DECOMP_FUNC(0x0034fda4, 52)
extern "C" u32 __h18_lift_0034fda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034fda4");
extern "C" u32 __h18_lift_0034fda4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
L_0034fdac:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034fdd4; }
    r0 = r4;
    r0 = __h18_call_003513dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0034fdac;
L_0034fdd4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037da34, 52)
extern "C" u32 __h18_lift_0037da34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037da34");
extern "C" u32 __h18_lift_0037da34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037da5c; }
L_0037da48:;
    r0 = r4;
    r0 = __h18_call_00235ddc(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037da48; }
L_0037da5c:;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0xc4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038126c, 52)
extern "C" u32 __h18_lift_0038126c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038126c");
extern "C" u32 __h18_lift_0038126c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = s[0];
    s[16] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[16]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = s[17];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003812f0, 52)
extern "C" u32 __h18_lift_003812f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003812f0");
extern "C" u32 __h18_lift_003812f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = s[0];
    s[16] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[16]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = s[17];
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00381f88, 52)
extern "C" u32 __h18_lift_00381f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00381f88");
extern "C" u32 __h18_lift_00381f88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00381fb8; }
    r1 = _cfg_rd8((r4 + 0x11u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { r1 = 0x4u; }
    if (Z) { r1 = 0x5u; }
    _cfg_wr32((r4 + 0x4u), r1);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r0);
L_00381fb8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a1a88, 52)
extern "C" u32 __h18_lift_003a1a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a1a88");
extern "C" u32 __h18_lift_003a1a88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1ab8; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) | (0x100u);
    r0 = (r0) | (0x2u);
    _cfg_wr32(r4, r0);
    r0 = 0x2u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003a1ab8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad8cc, 52)
extern "C" u32 __h18_lift_003ad8cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ad8cc");
extern "C" u32 __h18_lift_003ad8cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x64u;
    r0 = (r4) * (r0);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003ad8f4; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (C && !Z) { r0 = 0x64u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003ad8f4:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d6d74, 52)
extern "C" u32 engine_func_003d6d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x400u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x734u)));
    u32 t2 = (t0 + 0x334u);
    if (t1 == 0x0u) return t1;
    u32 t3 = AsdCamera_func_00310124(t1, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x730u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    *reinterpret_cast<u32*>((t3 + 0x14u)) = static_cast<u32>(t4);
    return 0x1u;
}

// DECOMP_FUNC(0x003dc334, 52)
extern "C" u32 __h18_lift_003dc334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dc334");
extern "C" u32 __h18_lift_003dc334(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r12 = _cfg_rd32((sp + 0x8u));
    r4 = r0;
    r0 = r2;
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r3 = r12;
    r0 = __h18_call_00324db0(r0, r1, r2, r3);
    r4 = (r4) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
