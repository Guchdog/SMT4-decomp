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

extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94


extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8



extern "C" u32 __h18_call_00146df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146df8"); // 0x00146df8
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_00233804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233804"); // 0x00233804
extern "C" u32 __h18_call_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50"); // 0x00239c50
extern "C" u32 __h18_call_0023a308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a308"); // 0x0023a308
extern "C" u32 __h18_call_00246874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246874"); // 0x00246874
extern "C" u32 __h18_call_00247214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247214"); // 0x00247214
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_002912f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002912f4"); // 0x002912f4
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002977b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002977b0"); // 0x002977b0
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbd40"); // 0x002bbd40
extern "C" u32 __h18_call_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbd58"); // 0x002bbd58
extern "C" u32 __h18_call_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac"); // 0x002bbdac
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002e12d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e12d0"); // 0x002e12d0
extern "C" u32 __h18_call_0033f5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033f5d4"); // 0x0033f5d4
extern "C" u32 __h18_call_00355160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00355160"); // 0x00355160
extern "C" u32 __h18_call_00356dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356dcc"); // 0x00356dcc
extern "C" u32 __h18_call_0035aea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035aea8"); // 0x0035aea8
extern "C" u32 __h18_call_0036f11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0036f11c"); // 0x0036f11c
extern "C" u32 __h18_call_0037dc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037dc24"); // 0x0037dc24
extern "C" u32 __h18_call_003ea258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea258"); // 0x003ea258
extern "C" u32 __h18_call_003f8aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f8aa8"); // 0x003f8aa8


extern "C" u32 Npc2d_func_00327634(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00327634
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 battle_func_00245414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245414
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 camp_func_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ec64
extern "C" u32 camp_func_0029c468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c468
extern "C" u32 camp_func_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c49c
extern "C" u32 camp_func_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ed08
extern "C" u32 engine_func_0023a690(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a690
extern "C" u32 engine_func_00259510(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259510
extern "C" u32 engine_func_0027ddb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027ddb0
extern "C" u32 engine_func_0028949c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028949c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002bb648(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb648
extern "C" u32 engine_func_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb6b8
extern "C" u32 engine_func_002d1ae8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d1ae8
extern "C" u32 engine_func_002d8568(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d8568
extern "C" u32 func_0014ff34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014ff34
extern "C" u32 func_002f463c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f463c
extern "C" u32 script_vm_func_00254674(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254674
extern "C" u32 script_vm_func_00259544(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259544
extern "C" u32 script_vm_func_0027db24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027db24
extern "C" u32 script_vm_func_0027de00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027de00
extern "C" u32 script_vm_func_00287c44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287c44
extern "C" u32 script_vm_func_00295780(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295780
extern "C" u32 script_vm_func_00295798(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295798
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 script_vm_func_002eb59c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002eb59c
extern "C" u32 script_vm_func_002eb634(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002eb634
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94
extern "C" u32 ui_func_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c17d4


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdSequence_func_002c59b8();
extern "C" void AsdTMTexTable_func_002c4e28();
extern "C" void battle_func_002934d4();
extern "C" void camp_func_002a0fac();
extern "C" void camp_func_002a6214();
extern "C" void camp_func_0036f11c();
extern "C" void engine_func_00246874();
extern "C" void engine_func_002c2be8();
extern "C" void engine_func_002e12d0();
extern "C" void engine_func_00355160();
extern "C" void func_00146df8();
extern "C" void func_0023a308();
extern "C" void func_002977b0();
extern "C" void func_002a6d94();
extern "C" void func_002bbd40();
extern "C" void func_0033f5d4();
extern "C" void func_00356dcc();
extern "C" void func_0035aea8();
extern "C" void func_003ea258();
extern "C" void func_003f8aa8();
extern "C" void nn_sdk_func_00239c50();
extern "C" s32 script_vm_func_0019dfbc(void* work);
extern "C" void script_vm_func_00247214();
extern "C" void script_vm_func_002899c4();
extern "C" void script_vm_func_002912f4();
extern "C" void script_vm_func_002aec80();
extern "C" void script_vm_func_002b66ec();
extern "C" u32 ui_func_002adb40(void* destination, const void* source);
extern "C" void ui_func_002bbd58();
extern "C" void ui_func_002bbdac();
extern "C" void ui_func_0037dc24();
extern "C" void unite_func_00233804();

// DECOMP_FUNC(0x001fc4f4, 40)
extern "C" u32 engine_func_001fc4f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 & 0xffu);
    u32 t2 = ui_func_002c17d4(t1, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0021eb10, 40)
extern "C" u32 engine_func_0021eb10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 & 0xffu);
    u32 t2 = ui_func_002bffbc(t1, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0022b1d0, 40)
extern "C" u32 __h18_lift_0022b1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b1d0");
extern "C" u32 __h18_lift_0022b1d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0xau;
    r2 = 0x5u;
    r1 = 0x2au;
    r0 = (r0) + (0x74u);
    r0 = __h18_call_00233804(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x84u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00234b08, 40)
extern "C" u32 __h18_lift_00234b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234b08");
extern "C" u32 __h18_lift_00234b08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r0) | (r1); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00234b2c; }
    r0 = __h18_call_0023a308(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
L_00234b2c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00238e18, 40)
extern "C" u32 __h18_lift_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00238e18");
extern "C" u32 __h18_lift_00238e18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_00238e30; }
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    goto L_00238e38;
L_00238e30:;
    /* nop */
    r0 = __h18_call_002912f4(r0, r1, r2, r3);
L_00238e38:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023953c, 40)
extern "C" u32 __h18_lift_0023953c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023953c");
extern "C" u32 __h18_lift_0023953c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    if (Z) { goto L_00239554; }
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    goto L_0023955c;
L_00239554:;
    /* nop */
    r0 = __h18_call_002912f4(r0, r1, r2, r3);
L_0023955c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00247344, 40)
extern "C" u32 __h18_lift_00247344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247344");
extern "C" u32 __h18_lift_00247344(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x74u));
    (void)_cfg_add_f(r0, 0x9u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x5u; }
    if (Z || (N != V)) { goto L_00247368; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (N == V) { r0 = 0x4u; }
    if (N != V) { r0 = 0x1u; }
L_00247368:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00255398, 40)
extern "C" u32 script_vm_func_00255398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = ui_func_00282b94(t0, a0, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? ((t1 + (a1 << 0x1u))) : (t1);
    u32 t3 = (t1 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0x72u)))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002741cc, 40)
extern "C" u32 __h18_lift_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc");
extern "C" u32 __h18_lift_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
L_002741d4:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = (r4) + (0x310u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_002741d4; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00288aac, 40)
extern "C" u32 __h18_lift_00288aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288aac");
extern "C" u32 __h18_lift_00288aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r3 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x9u;
    r1 = 0x13u;
    r0 = 0x2u;
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028f134, 40)
extern "C" u32 script_vm_func_0028f134(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002b6e60(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x600u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x8u)));
    u32 t3 = (t2 | 0x1u);
    *reinterpret_cast<u16*>((t1 + 0x8u)) = static_cast<u16>(t3);
    *reinterpret_cast<u16*>((t0 + 0x46u)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t1 + 0x4u)) = static_cast<u16>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0029066c, 40)
extern "C" u32 script_vm_func_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x384u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    u32 t4 = (t3 - 0x1u);
    u32 t5 = (t4 <= 0x2u) ? (0x1u) : (t4);
    u32 t6 = (t4 > 0x2u) ? (0x0u) : (t5);
    return t6;
}

// DECOMP_FUNC(0x002a0fc4, 40)
extern "C" u32 __h18_lift_002a0fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a0fc4");
extern "C" u32 __h18_lift_002a0fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0fe8; }
    r0 = (r4) + (0x18u);
    r0 = __h18_call_0035aea8(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r0);
L_002a0fe8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b70f0, 40)
extern "C" u32 __h18_lift_002b70f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b70f0");
extern "C" u32 __h18_lift_002b70f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = r1;
    r2 = r0;
    r1 = 0x13u;
    r0 = 0x2u;
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd6bc, 40)
extern "C" u32 camp_func_002cd6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_0029c49c(t0, 0u, 0u, 0u);
    u32 t2 = camp_func_0029c468(t1, t0, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002cd8e8, 40)
extern "C" u32 engine_func_002cd8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00259544(t1, t0, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002d7804, 40)
extern "C" u32 __h18_lift_002d7804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d7804");
extern "C" u32 __h18_lift_002d7804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r0 = (r0) + ((r4 >> 3u));
    r3 = (r4) & (0x7u);
    r2 = _cfg_rd8((r0 + 0x51u));
    r1 = 0x1u;
    r1 = (r2) | (((r3 >= 32u) ? 0u : (r1 << (r3 & 31u))));
    _cfg_wr8((r0 + 0x51u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8b98, 40)
extern "C" u32 engine_func_002d8b98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00259510(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00254674(t1, t0, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf80, 40)
extern "C" u32 ui_func_002dbf80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = (t0 + 0x4800u);
    u32 t3 = (t2 + 0x1dcu);
    *reinterpret_cast<u32*>(t3) = static_cast<u32>(t1);
    return 0x1u;
}

// DECOMP_FUNC(0x002f5f38, 40)
extern "C" u32 engine_func_002f5f38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = Npc2d_func_00327634(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_002d8568(t1, 0u, 0u, 0u);
    u32 t3 = engine_func_0028949c(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f6154, 40)
extern "C" u32 script_vm_func_002f6154(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0027de00(t0, 0u, 0u, 0u);
    u32 t2 = script_vm_func_0027db24(t0, 0u, 0u, 0u);
    u32 t3 = script_vm_func_002eb59c(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f617c, 40)
extern "C" u32 script_vm_func_002f617c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0027de00(t0, 0u, 0u, 0u);
    u32 t2 = script_vm_func_0027db24(t0, 0u, 0u, 0u);
    u32 t3 = script_vm_func_002eb634(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f670c, 40)
extern "C" u32 __h18_lift_002f670c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f670c");
extern "C" u32 __h18_lift_002f670c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xdu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fe8bc, 40)
extern "C" u32 engine_func_002fe8bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = engine_func_002d1ae8(t1, t0, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffd94, 40)
extern "C" u32 __h18_lift_002ffd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ffd94");
extern "C" u32 __h18_lift_002ffd94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    r0 = (r0) & (0x2u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fffec, 40)
extern "C" u32 script_vm_func_002fffec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = script_vm_func_00295798(t1, 0x1u, 0u, 0u);
    u32 t3 = script_vm_func_00295780(0x1u, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b578, 40)
extern "C" u32 engine_func_0030b578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = camp_func_0024ec64(t1, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00310724, 40)
extern "C" u32 camp_func_00310724(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x15u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = (a0 + (a0 << 0x3u));
    u32 t3 = (t2 + (a0 << 0x4u));
    u32 t4 = (t1 + (t3 << 0x2u));
    return t4;
}

// DECOMP_FUNC(0x00311158, 40)
extern "C" u32 engine_func_00311158(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = func_002f463c(t1, t0, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312bd8, 40)
extern "C" u32 engine_func_00312bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x4800u);
    u32 t3 = (t2 + 0x178u);
    *reinterpret_cast<u32*>(t3) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x0031cca4, 40)
extern "C" u32 engine_func_0031cca4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = camp_func_0029ed08(t1, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031ecf4, 40)
extern "C" u32 engine_func_0031ecf4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(static_cast<s16>(t0));
    u32 t3 = battle_func_00245414(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0033d638, 40)
extern "C" u32 __h18_lift_0033d638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033d638");
extern "C" u32 __h18_lift_0033d638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r12 = 0x0u;
    s[2] = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(sp, s[2]);
    _cfg_wr32((sp + 0x4u), r12);
    _cfg_wr32((sp + 0x8u), r12);
    r0 = __h18_call_0033f5d4(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033fa2c, 40)
extern "C" u32 ui_func_0033fa2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f800u);
    *reinterpret_cast<u32*>((t1 + 0x72u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0x76u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0x7au)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0x7eu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u16*>((t1 + 0x82u)) = static_cast<u16>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x0034355c, 40)
extern "C" u32 __h18_lift_0034355c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0034355c");
extern "C" u32 __h18_lift_0034355c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bbdac(r0, r1, r2, r3);
    r1 = (r4) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = __h18_call_002bbd58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5f4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350024, 40)
extern "C" u32 func_00350024(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x158u);
    u32 t1 = engine_func_0023a690(t0, a1, a2, a3);
    u32 t2 = (t1 == 0x0u) ? (0x7u) : (t1);
    if (t1 == 0x0u) { *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t2); }
    u32 t3 = (t1 == 0x0u) ? (0x0u) : (t2);
    u32 t4 = (t1 != 0x0u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x00355304, 40)
extern "C" u32 __h18_lift_00355304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00355304");
extern "C" u32 __h18_lift_00355304(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    lr = (sp) + (0x18u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = r2;
    r2 = 0x0u;
    r0 = __h18_call_00355160(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035637c, 40)
extern "C" u32 __h18_lift_0035637c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035637c");
extern "C" u32 __h18_lift_0035637c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r5 = r2;
    r4 = r3;
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r2 = r5;
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_00356dcc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039d730, 40)
extern "C" u32 script_vm_func_0039d730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002c0ba8(0x400u, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = battle_func_002931cc(0x76u, 0u, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x003ab9c0, 40)
extern "C" u32 __h18_lift_003ab9c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ab9c0");
extern "C" u32 __h18_lift_003ab9c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003ab9e4; }
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003ab9e4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003db9e0, 40)
extern "C" u32 __h18_lift_003db9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db9e0");
extern "C" u32 __h18_lift_003db9e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003dba00; }
    r0 = __h18_call_00246874(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dba04; }
L_003dba00:;
    r0 = 0x1u;
L_003dba04:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e64a4, 40)
extern "C" u32 __h18_lift_003e64a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64a4");
extern "C" u32 __h18_lift_003e64a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r1 = sp;
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e64c8; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_asr32(r0, 8u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
L_003e64c8:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6acc, 40)
extern "C" u32 __h18_lift_003e6acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6acc");
extern "C" u32 __h18_lift_003e6acc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6b4c, 40)
extern "C" u32 __h18_lift_003e6b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6b4c");
extern "C" u32 __h18_lift_003e6b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r2 = 0x8u;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (!Z) { r0 = (r0) + (r4); }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e7e28, 40)
extern "C" u32 __h18_lift_003e7e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7e28");
extern "C" u32 __h18_lift_003e7e28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = r1;
    r1 = _cfg_rd32((sp + 0xcu));
    r12 = r2;
    r2 = r3;
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd32((sp + 0x8u));
    r1 = r12;
    r0 = __h18_call_0037dc24(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e852c, 40)
extern "C" u32 __h18_lift_003e852c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e852c");
extern "C" u32 __h18_lift_003e852c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x3cu; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e85c4, 40)
extern "C" u32 __h18_lift_003e85c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e85c4");
extern "C" u32 __h18_lift_003e85c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x2u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e8660, 40)
extern "C" u32 __h18_lift_003e8660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e8660");
extern "C" u32 __h18_lift_003e8660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x7fu; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ea4d0, 40)
extern "C" u32 __h18_lift_003ea4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea4d0");
extern "C" u32 __h18_lift_003ea4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_003ea258(r0, r1, r2, r3);
    r1 = (r0) - (0xff00u);
    r1 = _cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    sp += 4u;
    return r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x14u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f9078, 40)
extern "C" u32 __h18_lift_003f9078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f9078");
extern "C" u32 __h18_lift_003f9078(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_003f8aa8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f4bc, 44)
extern "C" u32 __h18_lift_0010f4bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010f4bc");
extern "C" u32 __h18_lift_0010f4bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x001218b0, 44)
extern "C" u32 __h18_lift_001218b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001218b0");
extern "C" u32 __h18_lift_001218b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x1f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001218d8; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x1f7u), r0);
    r0 = __h18_call_00146df8(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1f4u), r0);
L_001218d8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001481e4, 44)
extern "C" u32 func_001481e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb6b8(a0, a1, a2, a3);
    u32 t1 = func_0014ff34(a0, a1, 0u, 0u);
    u32 t2 = engine_func_002bb648(t1, 0u, 0u, 0u);
    return t1;
}

// DECOMP_FUNC(0x0014d120, 44)
extern "C" u32 __h18_lift_0014d120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d120");
extern "C" u32 __h18_lift_0014d120(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x2u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d148; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_0014d148:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151fc8, 44)
extern "C" u32 __h18_lift_00151fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151fc8");
extern "C" u32 __h18_lift_00151fc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151ff0; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_00151ff0:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001520f4, 44)
extern "C" u32 __h18_lift_001520f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001520f4");
extern "C" u32 __h18_lift_001520f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015211c; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_0015211c:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152144, 44)
extern "C" u32 __h18_lift_00152144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152144");
extern "C" u32 __h18_lift_00152144(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x2u;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015216c; }
    r0 = _cfg_rd32(sp);
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r0 = (((r0 >> 24u)) >= 32u ? 0u : ((r0) >> (((r0 >> 24u)) & 31u)));
L_0015216c:;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00192778, 44)
extern "C" u32 __h18_lift_00192778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00192778");
extern "C" u32 __h18_lift_00192778(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1du;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_00192788:;
    r1 = r4;
    r0 = 0x1du;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00192788; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00192810, 44)
extern "C" u32 __h18_lift_00192810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00192810");
extern "C" u32 __h18_lift_00192810(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192838; }
    r0 = r4;
    r0 = __h18_call_002977b0(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x1u;
L_00192838:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed3c8, 44)
extern "C" u32 engine_func_001ed3c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00259544(t1, t0, 0u, 0u);
    u32 t3 = engine_func_0027ddb0(t2, 0u, 0u, 0u);
    return 0x2u;
}

// DECOMP_FUNC(0x00200410, 44)
extern "C" u32 __h18_lift_00200410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00200410");
extern "C" u32 __h18_lift_00200410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = (r0) + ((r4 >> 3u));
    r2 = (r4) & (0x7u);
    r1 = _cfg_rd8((r1 + 0x51u));
    r0 = 0x1u;
    _cfg_logic_f((r1) & (((r2 >= 32u) ? 0u : (r0 << (r2 & 31u)))), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002012ec, 44)
extern "C" u32 engine_func_002012ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00259510(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00254674(t1, t0, 0u, 0u);
    u32 t3 = engine_func_0027ddb0(t2, 0u, 0u, 0u);
    return 0x2u;
}

// DECOMP_FUNC(0x00222894, 44)
extern "C" u32 engine_func_00222894(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x1u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00287c44(t1, t0, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00241e88, 44)
extern "C" u32 __h18_lift_00241e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241e88");
extern "C" u32 __h18_lift_00241e88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00241eb0; }
    r0 = __h18_call_002e12d0(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    r0 = __h18_call_0036f11c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_00241eb0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245630, 44)
extern "C" u32 __h18_lift_00245630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245630");
extern "C" u32 __h18_lift_00245630(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = r2;
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_00247214(r0, r1, r2, r3);
    r4 = (r4) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002553c0, 44)
extern "C" u32 script_vm_func_002553c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = ui_func_00282b94(t0, a0, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? ((t1 + (a1 << 0x1u))) : (t1);
    if (t1 != 0x0u) { *reinterpret_cast<u16*>((t2 + 0x72u)) = static_cast<u16>(a2); }
    return t2;
}

// DECOMP_FUNC(0x0025bcc4, 44)
extern "C" u32 __h18_lift_0025bcc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bcc4");
extern "C" u32 __h18_lift_0025bcc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xecu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xecu);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    _cfg_wr32((r1 + 0x108u), r0);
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
