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

extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84



extern "C" u32 __h18_call_0011d1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d1d0"); // 0x0011d1d0
extern "C" u32 __h18_call_0015ef34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015ef34"); // 0x0015ef34
extern "C" u32 __h18_call_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50"); // 0x00239c50
extern "C" u32 __h18_call_0023f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f554"); // 0x0023f554
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00297178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297178"); // 0x00297178
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad630"); // 0x002ad630
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002ae6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdLoadFile_func_002ae6c8"); // 0x002ae6c8
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c14a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14a8"); // 0x002c14a8
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_00356d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356d94"); // 0x00356d94


extern "C" u32 battle_func_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00b4
extern "C" u32 camp_func_00288380(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00288380
extern "C" u32 func_001564f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001564f0
extern "C" u32 script_vm_func_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd9ec
extern "C" u32 ui_func_002a0fec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fec
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00


extern "C" u32 battle_func_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024eed4
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002b087c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b087c
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002ad630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad630
extern "C" u32 engine_func_0035798c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035798c
extern "C" u32 func_00244f38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f38
extern "C" u32 func_00338424(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00338424
extern "C" u32 func_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a54c
extern "C" u32 func_0036a7b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a7b8
extern "C" u32 func_003e46a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e46a4
extern "C" u32 script_vm_func_00256020(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256020
extern "C" u32 script_vm_func_0025b920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025b920
extern "C" u32 script_vm_func_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fbd0
extern "C" u32 script_vm_func_0027de00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027de00
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002f4edc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f4edc
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_00297004(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297004
extern "C" u32 ui_func_002ebb30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ebb30


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdLoadFile_func_002ae6c8();
extern "C" void AsdSequence_func_002c59b8();
extern "C" void battle_func_0023f554();
extern "C" void engine_func_002adf14();
extern "C" void func_0011d1d0();
extern "C" void func_0015ef34();
extern "C" void func_0023a270();
extern "C" void func_002a6d94();
extern "C" void func_002c14a8();
extern "C" void func_00356d94();
extern "C" void nn_sdk_func_00239c50();
extern "C" void script_vm_func_002904d0();
extern "C" void script_vm_func_00290694();
extern "C" void script_vm_func_002b5f84();
extern "C" void shop_func_00297178();
extern "C" void ui_func_002c0ac8();

// DECOMP_FUNC(0x003ba954, 32)
extern "C" u32 engine_func_003ba954(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x42u);
    u32 t1 = script_vm_func_002bd9ec(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    u32 t3 = (t2 | 0x10u);
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x003dfc38, 32)
extern "C" u32 __h18_lift_003dfc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dfc38");
extern "C" u32 __h18_lift_003dfc38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_00356d94(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e5f34, 32)
extern "C" u32 func_003e5f34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_003e46a4(a0, a1, a2, a3);
    u32 t1 = func_0036a54c(a1, 0u, 0u, 0u);
    u32 t2 = (t1 & t0);
    return t2;
}

// DECOMP_FUNC(0x003e6004, 32)
extern "C" u32 func_003e6004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_003e46a4(a0, a1, a2, a3);
    u32 t1 = func_0036a7b8(a1, 0u, 0u, 0u);
    u32 t2 = (t1 & t0);
    return t2;
}

// DECOMP_FUNC(0x003e6a8c, 32)
extern "C" u32 __h18_lift_003e6a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6a8c");
extern "C" u32 __h18_lift_003e6a8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6aac, 32)
extern "C" u32 __h18_lift_003e6aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6aac");
extern "C" u32 __h18_lift_003e6aac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110058, 36)
extern "C" u32 __h18_lift_00110058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110058");
extern "C" u32 __h18_lift_00110058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0011d1d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00110074; }
    r0 = __h18_call_002c14a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00110078; }
L_00110074:;
    r0 = 0x1u;
L_00110078:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001520d0, 36)
extern "C" u32 __h18_lift_001520d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001520d0");
extern "C" u32 __h18_lift_001520d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152120, 36)
extern "C" u32 __h18_lift_00152120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152120");
extern "C" u32 __h18_lift_00152120(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x11u;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (!Z) { r0 = (r0) & (0x1u); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017fa7c, 36)
extern "C" u32 func_0017fa7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x9u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0017faa0, 36)
extern "C" u32 func_0017faa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x8u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0018b26c, 36)
extern "C" u32 func_0018b26c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x6u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0018b330, 36)
extern "C" u32 func_0018b330(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0xbu, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0018b354, 36)
extern "C" u32 func_0018b354(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x4u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0018b378, 36)
extern "C" u32 func_0018b378(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0xau, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x001927a4, 36)
extern "C" u32 func_001927a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x0u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x001927c8, 36)
extern "C" u32 func_001927c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x5u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x001927ec, 36)
extern "C" u32 func_001927ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x3u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x0019283c, 36)
extern "C" u32 func_0019283c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x2u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x00192860, 36)
extern "C" u32 func_00192860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x7u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x00192948, 36)
extern "C" u32 func_00192948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a0fec(a0, 0x1u, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t2 = (t1 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x18u)) = static_cast<u32>(t2);
    return 0x1u;
}

// DECOMP_FUNC(0x001b4b98, 36)
extern "C" u32 engine_func_001b4b98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00297004(0x0u, t0, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001db440, 36)
extern "C" u32 ui_func_001db440(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002ebb30(a0, a1, a2, a3);
    u32 t1 = engine_func_0035798c(t0, 0u, 0u, 0u);
    u32 t2 = (t1 & 0x80000000u);
    u32 t3 = (static_cast<s32>(t2) >= static_cast<s32>(0x0u)) ? (0x1u) : (0x0u);
    return t3;
}

// DECOMP_FUNC(0x001eb71c, 36)
extern "C" u32 __h18_lift_001eb71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001eb71c");
extern "C" u32 __h18_lift_001eb71c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = (r0) + (0x34u);
    r4 = (r0) + (0x4cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x78u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00205af0, 36)
extern "C" u32 engine_func_00205af0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00256020(0x0u, t0, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00222174, 36)
extern "C" u32 script_vm_func_00222174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0027de00(t0, 0u, 0u, 0u);
    u32 t2 = script_vm_func_0026fbd0(t0, 0u, 0u, 0u);
    return 0x2u;
}

// DECOMP_FUNC(0x0023a24c, 36)
extern "C" u32 __h18_lift_0023a24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a24c");
extern "C" u32 __h18_lift_0023a24c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027dbd8, 36)
extern "C" u32 __h18_lift_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8");
extern "C" u32 __h18_lift_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027dbf4; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027dbf8; }
L_0027dbf4:;
    r0 = (~(0x0u));
L_0027dbf8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002931cc, 36)
extern "C" u32 __h18_lift_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc");
extern "C" u32 __h18_lift_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + (r4 >> 3u)));
    r2 = (r4) & (0x7u);
    r3 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r3 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a14e8, 36)
extern "C" u32 __h18_lift_002a14e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a14e8");
extern "C" u32 __h18_lift_002a14e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r12 = 0x0u;
    _cfg_wr32((sp + 0x4u), r3);
    r3 = r12;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002ae6c8(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcfcc, 36)
extern "C" u32 script_vm_func_002bcfcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = (a1 == 0x0u) ? ((t0 + 0x8u)) : (t0);
    u32 t2 = (a1 != 0x0u) ? ((t1 + 0x38u)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002c0ba8, 36)
extern "C" u32 __h18_lift_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8");
extern "C" u32 __h18_lift_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r1 = 0x1u;
    r0 = (r0) & (((r3 >= 32u) ? 0u : (r1 << (r3 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = r1; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd85c, 36)
extern "C" u32 __h18_lift_002cd85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cd85c");
extern "C" u32 __h18_lift_002cd85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0x13u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd910, 36)
extern "C" u32 engine_func_002cd910(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002f4edc(t0, 0u, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (0x0u);
    return t2;
}

// DECOMP_FUNC(0x002e4034, 36)
extern "C" u32 engine_func_002e4034(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0025b920(t0, 0u, 0u, 0u);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e40c0, 36)
extern "C" u32 battle_func_002e40c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x2u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f11a0, 36)
extern "C" u32 ui_func_002f11a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xe0u)));
    u32 t2 = ((t1 & 0x40000u) != 0u) ? (0x0u) : (t1);
    u32 t3 = ((t1 & 0x40000u) == 0u) ? (0x1u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7734, 36)
extern "C" u32 engine_func_002f7734(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = camp_func_002b9364(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x30u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030012c, 36)
extern "C" u32 battle_func_0030012c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x78u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b534, 36)
extern "C" u32 ui_func_0030b534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xe0u)));
    u32 t2 = ((t1 & 0x80000u) == 0u) ? (0x1u) : (t1);
    u32 t3 = ((t1 & 0x80000u) != 0u) ? (0x0u) : (t2);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00310590, 36)
extern "C" u32 battle_func_00310590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x2cu)));
    u32 t1 = (t0 + 0x4cu);
    u32 t2 = battle_func_002c00b4(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x3cu)));
    u32 t4 = (t3 | 0x800u);
    *reinterpret_cast<u32*>((t1 + 0x3cu)) = static_cast<u32>(t4);
    return t4;
}

// DECOMP_FUNC(0x00312770, 36)
extern "C" u32 battle_func_00312770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x86u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312c00, 36)
extern "C" u32 ui_func_00312c00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x4a0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x4u)));
    u32 t4 = (t3 | 0x1u);
    *reinterpret_cast<u32*>((t2 + 0x4u)) = static_cast<u32>(t4);
    return 0x1u;
}

// DECOMP_FUNC(0x0031874c, 36)
extern "C" u32 battle_func_0031874c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0xa0u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318974, 36)
extern "C" u32 battle_func_00318974(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t2 + 0x84u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x003189c4, 36)
extern "C" u32 engine_func_003189c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = camp_func_002b9364(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x31u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x003189e8, 36)
extern "C" u32 battle_func_003189e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = battle_func_002b087c(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x74u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00323590, 36)
extern "C" u32 ui_func_00323590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x4a0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = (t3 | 0x20000u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(t4);
    return 0x1u;
}

// DECOMP_FUNC(0x003235f8, 36)
extern "C" u32 engine_func_003235f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00338424(t1, t0, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00324d48, 36)
extern "C" u32 engine_func_00324d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = func_00244f38(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0024eed4(0x0u, t1, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00398b5c, 36)
extern "C" u32 __h18_lift_00398b5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00398b5c");
extern "C" u32 __h18_lift_00398b5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = __h18_call_00297178(r0, r1, r2, r3);
    r0 = 0x140u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0xa4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0xacu), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aab30, 36)
extern "C" u32 func_003aab30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_00288380(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_00288380(t2, 0u, 0u, 0u);
    u32 t4 = (t1 - t3);
    return t4;
}

// DECOMP_FUNC(0x003aaecc, 36)
extern "C" u32 func_003aaecc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_00288380(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_00288380(t2, 0u, 0u, 0u);
    u32 t4 = (t3 - t1);
    return t4;
}

// DECOMP_FUNC(0x003e64cc, 36)
extern "C" u32 __h18_lift_003e64cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e64cc");
extern "C" u32 __h18_lift_003e64cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6b28, 36)
extern "C" u32 __h18_lift_003e6b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6b28");
extern "C" u32 __h18_lift_003e6b28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1fu;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = (~(0x0u)); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013a274, 40)
extern "C" u32 ui_func_0013a274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(a0));
    if (t0 != 0x0u) return t0;
    u32 t1 = (a0 + 0x34u);
    u32 t2 = ui_func_002c3b00(t1, a1, a2, a3);
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00146f1c, 40)
extern "C" u32 func_00146f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002ad630(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x30u)));
    if (t1 == 0x0u) { *reinterpret_cast<u8*>((t0 + 0x8u)) = static_cast<u8>(a0); }
    return t0;
}

// DECOMP_FUNC(0x0014d0f8, 40)
extern "C" u32 __h18_lift_0014d0f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d0f8");
extern "C" u32 __h18_lift_0014d0f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d14c, 40)
extern "C" u32 __h18_lift_0014d14c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d14c");
extern "C" u32 __h18_lift_0014d14c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x0014d1e8, 40)
extern "C" u32 __h18_lift_0014d1e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d1e8");
extern "C" u32 __h18_lift_0014d1e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { r0 = 0x60u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014fac8, 40)
extern "C" u32 __h18_lift_0014fac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fac8");
extern "C" u32 __h18_lift_0014fac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002ad630(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00151fa0, 40)
extern "C" u32 __h18_lift_00151fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151fa0");
extern "C" u32 __h18_lift_00151fa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00152074, 40)
extern "C" u32 __h18_lift_00152074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152074");
extern "C" u32 __h18_lift_00152074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015217c, 40)
extern "C" u32 __h18_lift_0015217c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015217c");
extern "C" u32 __h18_lift_0015217c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!Z) { r0 = _cfg_rd32(sp); }
    if (Z) { r0 = 0x40u; }
    if (!Z) { r0 = (r0) & (0xffu); }
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d91c, 40)
extern "C" u32 func_0015d91c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + (a1 << 0x2u))));
    u32 t1 = func_001564f0(t0, a2, a2, a3);
    if (a3 != 0x0u) { *reinterpret_cast<u32*>((a0 + 0x1cu)) = static_cast<u32>(a2); }
    return t1;
}

// DECOMP_FUNC(0x0015e7d0, 40)
extern "C" u32 __h18_lift_0015e7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e7d0");
extern "C" u32 __h18_lift_0015e7d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    lr = (sp) + (0x28u);
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r12);
    }
    r3 = r2;
    r2 = 0x0u;
    r0 = __h18_call_0015ef34(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
