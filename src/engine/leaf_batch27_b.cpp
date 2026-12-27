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

extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c


extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260


extern "C" u32 __h18_call_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8d24"); // 0x002b8d24



extern "C" u32 __h18_call_00137314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00137314"); // 0x00137314
extern "C" u32 __h18_call_001ed164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ed164"); // 0x001ed164
extern "C" u32 __h18_call_0022e614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022e614"); // 0x0022e614
extern "C" u32 __h18_call_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249acc"); // 0x00249acc
extern "C" u32 __h18_call_0024c1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c1cc"); // 0x0024c1cc
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0028757c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028757c"); // 0x0028757c
extern "C" u32 __h18_call_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec"); // 0x0028c0ec
extern "C" u32 __h18_call_0028c124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c124"); // 0x0028c124
extern "C" u32 __h18_call_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c850"); // 0x0028c850
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a6fa0"); // 0x002a6fa0
extern "C" u32 __h18_call_002a704c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a704c"); // 0x002a704c
extern "C" u32 __h18_call_002ae2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae2c4"); // 0x002ae2c4
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc9d8"); // 0x002bc9d8
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf2b4"); // 0x002bf2b4
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002f62d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("3dEventOpening_func_002f62d0"); // 0x002f62d0
extern "C" u32 __h18_call_0030a28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("3dEventEffect_func_0030a28c"); // 0x0030a28c
extern "C" u32 __h18_call_0030f924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030f924"); // 0x0030f924
extern "C" u32 __h18_call_003bbd74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003bbd74"); // 0x003bbd74
extern "C" u32 __h18_call_003bbdb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bbdb8"); // 0x003bbdb8
extern "C" u32 __h18_call_003bbec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bbec0"); // 0x003bbec0


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_0029f248(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f248
extern "C" u32 camp_func_0029f260(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f260
extern "C" u32 effParts_func_0024972c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024972c
extern "C" u32 effParts_func_0024fe64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024fe64
extern "C" u32 engine_func_0024db60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024db60
extern "C" u32 engine_func_0024de78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024de78
extern "C" u32 engine_func_00250440(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250440
extern "C" u32 engine_func_002525d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002525d4
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c028c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c028c
extern "C" u32 script_vm_func_0024c828(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c828
extern "C" u32 script_vm_func_0024d9e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024d9e4
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 ui_func_00262c64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262c64


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 btlActionReflect_func_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226b2c
extern "C" u32 camp_func_002116a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002116a4
extern "C" u32 camp_func_00252574(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00252574
extern "C" u32 camp_func_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c6dc
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 engine_func_0024736c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024736c
extern "C" u32 engine_func_00259510(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259510
extern "C" u32 engine_func_00259760(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259760
extern "C" u32 engine_func_0025c110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c110
extern "C" u32 engine_func_00266d70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00266d70
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289628
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_0028a494(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a494
extern "C" u32 engine_func_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bab5c
extern "C" u32 engine_func_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf86c
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_002bf558(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf558
extern "C" u32 func_0030a0b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0030a0b8
extern "C" u32 func_00317cdc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00317cdc
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_00248728(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00248728
extern "C" u32 script_vm_func_00252630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00252630
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 script_vm_func_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6fa0
extern "C" u32 script_vm_func_002a704c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a704c
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002bef14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef14
extern "C" u32 script_vm_func_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c6c00
extern "C" u32 ui_func_002473ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002473ac
extern "C" u32 ui_func_002820a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002820a4
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a5058
extern "C" u32 ui_func_002bf710(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf710
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94


// Batch 27 B: full ARM instruction coverage, explicit returns, and bounded referenced literal tails.

// DECOMP_FUNC(0x0020fe3c, 56)
extern "C" u32 script_vm_func_0020fe3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002525d4(0x1u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + (a1 << 0x2u))));
    u32 t3 = engine_func_002c028c(t0, t2, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4dad80u));
    u32 t5 = (t4 + 0x1u);
    *reinterpret_cast<u32*>(0x4dad80u) = static_cast<u32>(t5);
    return 0x4dad80u;
}

// DECOMP_FUNC(0x00221a78, 56)
extern "C" u32 __h18_lift_00221a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221a78");
extern "C" u32 __h18_lift_00221a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x433278u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32(r1);
    r1 = (r1) - (r0);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N) { goto L_00221aa4; }
    r0 = __h18_call_001ed164(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { goto L_00221aa8; }
L_00221aa4:;
    r0 = 0x0u;
L_00221aa8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00222a00, 56)
extern "C" u32 battle_func_00222a00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44d1b0u));
    if (t0 == 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_002c45b8(t1, 0x0u, a2, a3);
    u32 t3 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44d1b0u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00223bb0, 56)
extern "C" u32 camp_func_00223bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x660u);
    u32 t2 = camp_func_0029f260(t1, a1, a2, a3);
    u32 t3 = (t0 + 0x660u);
    u32 t4 = camp_func_0029f248(t3, 0u, 0u, 0u);
    u32 t5 = (t4 + t2);
    u32 t6 = (t0 + (t5 << 0x1u));
    u32 t7 = (t6 + 0x700u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t7 + 0x8au)));
    return t8;
}

// DECOMP_FUNC(0x0023a3a4, 56)
extern "C" u32 func_0023a3a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x471a50u));
    u32 t1 = (0x4e655cu + (t0 << 0x6u));
    u32 t2 = engine_func_002bab5c(t1, a0, 0x40u, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x471a50u));
    u32 t4 = (t3 + 0x1u);
    *reinterpret_cast<u32*>(0x471a50u) = static_cast<u32>(t4);
    return t4;
}

// DECOMP_FUNC(0x00248320, 56)
extern "C" u32 script_vm_func_00248320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x30u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x27u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x00248f6c, 56)
extern "C" u32 engine_func_00248f6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x31u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x26u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x0024aef0, 56)
extern "C" u32 script_vm_func_0024aef0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2du, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x25u, 0x1u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x0024f210, 56)
extern "C" u32 engine_func_0024f210(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2du, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x25u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x0024f6fc, 56)
extern "C" u32 script_vm_func_0024f6fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x29u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x23u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x002673e8, 56)
extern "C" u32 engine_func_002673e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x32u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x28u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x0026a5f4, 56)
extern "C" u32 camp_func_0026a5f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return a0;
    u32 t1 = (a0 != 0x0u) ? (0x0u) : (t0);
    u32 t2 = (a0 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t4 = (t3 + 0x1000u);
    u32 t5 = (t4 + 0x7f0u);
    *reinterpret_cast<u8*>(t5) = static_cast<u8>(t2);
    return t5;
}

// DECOMP_FUNC(0x0026f25c, 56)
extern "C" u32 __h18_lift_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f25c");
extern "C" u32 __h18_lift_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r1 = 0x0u;
    if (C) { goto L_0026f288; }
    r2 = 0x43e2a8u;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r1) + ((r0 << 4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + (0x88u);
    r0 = (r0) + ((r1 << 2u));
    r1 = (r0) + (0x24400u);
    r1 = (r1) + (0x38cu);
L_0026f288:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002934d4, 56)
extern "C" u32 __h18_lift_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4");
extern "C" u32 __h18_lift_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43427cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293504; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_00293500; }
    r0 = (r0) & (0x1000u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00293504; }
L_00293500:;
    r0 = 0x1u;
L_00293504:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295624, 56)
extern "C" u32 __h18_lift_00295624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295624");
extern "C" u32 __h18_lift_00295624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e2f68u;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r2 = 0x0u;
    r1 = _cfg_rd32((r1 + 0x204u));
    if (C) { goto L_00295650; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295650; }
    r0 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x1u; }
L_00295650:;
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd598, 56)
extern "C" u32 __h18_lift_002cd598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cd598");
extern "C" u32 __h18_lift_002cd598(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r1 = 0x0u;
    if (C) { goto L_002cd5c4; }
    r2 = 0x43de68u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd5c4; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r2) + ((r0 << 2u));
    r1 = (r0) + (0x80u);
L_002cd5c4:;
    r0 = r1;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1470, 56)
extern "C" u32 battle_func_002e1470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (~(0x0u));
    if (a0 >= 0x4u) return t0;
    u32 t1 = (a0 + (a0 << 0x2u));
    u32 t2 = (0x4e1f68u + (t1 << 0x4u));
    u32 t3 = (t2 + 0x400u);
    u32 t4 = (t3 + 0xbcu);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x10u)));
    u32 t6 = (t5 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x44u)))) : (t0);
    return t6;
}

// DECOMP_FUNC(0x002e289c, 56)
extern "C" u32 engine_func_002e289c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00259510(0x1u, 0u, 0u, 0u);
    u32 t2 = (0x49f91cu + 0x5cu);
    *reinterpret_cast<u32*>((0x49f91cu + 0x54u)) = static_cast<u32>(t0);
    u32 t3 = engine_func_002bf86c(t2, t1, 0x49f91cu, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3a58, 56)
extern "C" u32 engine_func_002e3a58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>(0x434228u) = static_cast<u32>(t0);
    u32 t1 = script_vm_func_00248728(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434228u));
        u32 t3 = camp_func_0029c6dc(t2, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002e3eb4, 56)
extern "C" u32 ui_func_002e3eb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x4968u)));
    u32 t2 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t3 = (t2 + 0x4900u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const s16*>((t3 + 0x6au)));
    u32 t5 = (static_cast<s32>(t4) > static_cast<s32>(t1)) ? (t4) : (t1);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4434, 56)
extern "C" u32 __h18_lift_002e4434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e4434");
extern "C" u32 __h18_lift_002e4434(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x434210u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e4460; }
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x90u));
    r1 = _cfg_rd32((r4 + 0x2f8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002e4464; }
L_002e4460:;
    r0 = 0x0u;
L_002e4464:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eeeb4, 56)
extern "C" u32 engine_func_002eeeb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00259510(0x1u, 0u, 0u, 0u);
    u32 t2 = (0x49f91cu + 0x5cu);
    *reinterpret_cast<u32*>((0x49f91cu + 0x54u)) = static_cast<u32>(t0);
    u32 t3 = engine_func_002bf86c(t2, t1, 0x49f91cu, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f47cc, 56)
extern "C" u32 camp_func_002f47cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2du, 0x4u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x25u, 0x4u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x002fb3b8, 56)
extern "C" u32 engine_func_002fb3b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2du, 0x3u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x25u, 0x3u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x002fb468, 56)
extern "C" u32 engine_func_002fb468(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2au, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x24u, 0x0u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x00201690, 60)
extern "C" u32 __h18_lift_00201690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00201690");
extern "C" u32 __h18_lift_00201690(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r4 + 0x35u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002016c4; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr8((r4 + 0x35u), r0);
L_002016c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002032fc, 60)
extern "C" u32 __h18_lift_002032fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002032fc");
extern "C" u32 __h18_lift_002032fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00203330; }
    r3 = 0x43e2a8u;
    r3 = _cfg_rd32((r3 + 0x4u));
    r3 = (r3) + (0x88u);
    r0 = (r3) + ((r0 << 3u));
    r3 = (r0) + (0x24800u);
    r3 = (r3) + (0x32cu);
    r0 = (r0) + (0x24000u);
    r0 = (r0) + (0xb30u);
    _cfg_wr32(r3, r1);
    _cfg_wr32(r0, r2);
L_00203330:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00208a28, 60)
extern "C" u32 script_vm_func_00208a28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x49f91cu + 0x370u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4474f0u + 0x4u)));
    if (t0 == 0x1u) { *reinterpret_cast<u32*>((t1 + 0xc4u)) = static_cast<u32>(0x0u); }
    if (t0 == 0x1u) return t1;
    *reinterpret_cast<u32*>(t1) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0xc4u)) = static_cast<u32>(0x2u);
    *reinterpret_cast<u32*>((t1 + 0xacu)) = static_cast<u32>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x0020fd8c, 60)
extern "C" u32 engine_func_0020fd8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e0e0u));
    if (t0 != 0x0u) {
        u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
        *reinterpret_cast<u32*>(0x44e0e0u) = static_cast<u32>(0x0u);
    }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e0e0u + 0x4u)));
    if (t2 == 0x0u) return t2;
    u32 t3 = engine_func_002c4360(t2, a1, a2, a3);
    *reinterpret_cast<u32*>((0x44e0e0u + 0x4u)) = static_cast<u32>(0x0u);
    return t3;
}

// DECOMP_FUNC(0x002227fc, 60)
extern "C" u32 script_vm_func_002227fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x2eu)));
    u32 t8 = (t7 << 0x18u);
    u32 t9 = (t8 >> 0x1au);
    return t9;
}

// DECOMP_FUNC(0x0023c274, 60)
extern "C" u32 battle_func_0023c274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x11u);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    *reinterpret_cast<u32*>((t2 + 0x4cu)) = static_cast<u32>(a3);
    return t2;
}

// DECOMP_FUNC(0x0023f518, 60)
extern "C" u32 __h18_lift_0023f518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f518");
extern "C" u32 __h18_lift_0023f518(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r4 = (r0) + (0x84u);
    s[0] = 0x3c8efa35u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r2;
    s[3] = _cfg_rd32(_b + 0u);
    r2 = _b + 4u;
    }
    r0 = (r0) + (0x4cu);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r0 = __h18_call_0024c1cc(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002486ec, 60)
extern "C" u32 __h18_lift_002486ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002486ec");
extern "C" u32 __h18_lift_002486ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x44u);
    r1 = sp;
    r0 = __h18_call_0030f924(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = 0x4ea81cu;
    r1 = (r0) + (0x140u);
    r0 = (r0) + (0x160u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r1 = (sp) + (0x20u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    sp = (sp) + (0x44u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00254c6c, 60)
extern "C" u32 engine_func_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = ((t0 & 0x1u) != 0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x50u)))) : (a0);
    u32 t2 = ((t0 & 0x1u) == 0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4cu)))) : (t1);
    if (t2 == 0x0u) return t2;
    u32 t3 = (a1 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x254ca0u))) : (a1);
    u32 t4 = (a1 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x254ca4u))) : (t3);
    *reinterpret_cast<u8*>((t2 + 0x58u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((t2 + 0x4cu)) = static_cast<u32>(t4);
    return t2;
}

// DECOMP_FUNC(0x002599bc, 60)
extern "C" u32 __h18_lift_002599bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002599bc");
extern "C" u32 __h18_lift_002599bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43de68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32(r1);
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002599ec; }
    r2 = _cfg_rd32((r2 + 0x4u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_003bbdb8(r0, r1, r2, r3);
    r1 = r0;
L_002599ec:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e584, 60)
extern "C" u32 __h18_lift_0027e584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e584");
extern "C" u32 __h18_lift_0027e584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e5b4; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0027e5b8; }
L_0027e5b4:;
    r0 = 0x0u;
L_0027e5b8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e5c0, 60)
extern "C" u32 __h18_lift_0027e5c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5c0");
extern "C" u32 __h18_lift_0027e5c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e5f0; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0027e5f4; }
L_0027e5f0:;
    r0 = 0x0u;
L_0027e5f4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ed08, 60)
extern "C" u32 camp_func_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x2eu)));
    u32 t8 = (t7 & 0x2u);
    u32 t9 = (t8 >> 0x1u);
    return t9;
}

// DECOMP_FUNC(0x002bc2c4, 60)
extern "C" u32 __h18_lift_002bc2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bc2c4");
extern "C" u32 __h18_lift_002bc2c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4d4680u;
    s[0] = 0x3f800000u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    _cfg_wr32((r0 + 0x84u), s[0]);
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = sp;
    r0 = __h18_call_002ae2c4(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5094, 60)
extern "C" u32 __h18_lift_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5094");
extern "C" u32 __h18_lift_002c5094(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c50c8; }
    r0 = 0x207u;
    r1 = sp;
    r0 = __h18_call_002bc9d8(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = _cfg_rd32(sp);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00137314(r0, r1, r2, r3);
    r0 = __h18_call_002bf2b4(r0, r1, r2, r3);
L_002c50c8:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8774, 60)
extern "C" u32 func_002d8774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc50u));
    u32 t1 = (t0 == 0x0u) ? (0x1u) : (t0);
    if (t0 == 0x0u) return t1;
    u32 t2 = engine_func_00289640(t1, a1, a2, a3);
    if (t2 == 0x0u) {
        u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc50u));
        *reinterpret_cast<u8*>((t3 + 0x8u)) = static_cast<u8>(0x1u);
    }
    return 0x0u;
}

// DECOMP_FUNC(0x002e32c8, 60)
extern "C" u32 unite_func_002e32c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    u32 t1 = (t0 + 0x9400u);
    u32 t2 = (t1 + 0x1ccu);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    if (t3 == 0x0u) return t3;
    u32 t4 = script_vm_func_00152af8(t3, a1, a2, a3);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t6 = script_vm_func_002a7aa0(t5, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002e3abc, 60)
extern "C" u32 engine_func_002e3abc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + 0x100u);
    *reinterpret_cast<u16*>((t4 + 0x4cu)) = static_cast<u16>(0x2u);
    *reinterpret_cast<u16*>((t4 + 0x4eu)) = static_cast<u16>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x002f01c8, 60)
extern "C" u32 script_vm_func_002f01c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x28u)));
    u32 t3 = (t2 + 0x100u);
    *reinterpret_cast<u16*>((t3 + 0x4cu)) = static_cast<u16>(0xbu);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t5 = script_vm_func_0024c828(t4, 0xfu, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f3590, 60)
extern "C" u32 ui_func_002f3590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4474f0u + 0x4u)));
    f32 f0 = *reinterpret_cast<const f32*>((t0 + 0x4cu));
    f32 f1 = *reinterpret_cast<const f32*>((t0 + 0x58u));
    f32 f2 = *reinterpret_cast<const f32*>((t0 + 0x54u));
    f32 f3 = *reinterpret_cast<const f32*>((t0 + 0x60u));
    f32 f4 = (f0 - f1);
    f32 f5 = (f2 - f3);
    u32 t1 = ui_func_002820a4(t0, a1, a2, a3);
    u32 t2 = 0x42654ca3u; f32 f6; __builtin_memcpy(&f6, &t2, 4);
    f32 f7 = (f4 * f6);
    return t1;
}

// DECOMP_FUNC(0x002f5fa8, 60)
extern "C" u32 __h18_lift_002f5fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5fa8");
extern "C" u32 __h18_lift_002f5fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43df98u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f5fd0; }
    r0 = _cfg_rd32((r0 + 0x564u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002f5fdc; }
    goto L_002f5fd8;
L_002f5fd0:;
    /* nop */
    r0 = __h18_call_002f62d0(r0, r1, r2, r3);
L_002f5fd8:;
    r0 = 0x0u;
L_002f5fdc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fcce4, 60)
extern "C" u32 func_002fcce4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x40u)));
    if (t0 != 0x0u) {
        u32 t1 = ui_func_002473ac(t0, a1, a2, a3);
        *reinterpret_cast<u32*>((0x44ea80u + 0x40u)) = static_cast<u32>(0x0u);
    }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x3cu)));
    if (t2 == 0x0u) return t2;
    u32 t3 = engine_func_0024736c(t2, a1, a2, a3);
    *reinterpret_cast<u32*>((0x44ea80u + 0x3cu)) = static_cast<u32>(0x0u);
    return t3;
}

// DECOMP_FUNC(0x002fecc0, 60)
extern "C" u32 camp_func_002fecc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd90u));
    u32 t1 = script_vm_func_002a497c(0x25u, a1, a2, a3);
    u32 t2 = script_vm_func_00252630(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t4 = battle_func_002c45b8(t3, 0x0u, 0u, 0u);
    u32 t5 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43dd90u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002012ac, 64)
extern "C" u32 __h18_lift_002012ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002012ac");
extern "C" u32 __h18_lift_002012ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43dfc0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002012e0; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002012e0; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_002012e0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002221b0, 64)
extern "C" u32 __h18_lift_002221b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002221b0");
extern "C" u32 __h18_lift_002221b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43e088u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002221e4; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002221e4; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_002221e4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022a458, 64)
extern "C" u32 script_vm_func_0022a458(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t1 = script_vm_func_002a704c(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = script_vm_func_002a6fa0(a0, 0x1eu, a1, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0022a498, 64)
extern "C" u32 func_0022a498(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x2c00u);
    u32 t1 = (t0 + 0x398u);
    *reinterpret_cast<u32*>(t1) = static_cast<u32>(0x0u);
    u32 t2 = engine_func_0024de78(t1, 0x0u, a2, a3);
    u32 t3 = ui_func_00262c64(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4342c8u));
    if (t4 == 0x0u) return t4;
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x634u)));
    u32 t6 = (t5 & ~(0x8000000u));
    *reinterpret_cast<u32*>((t4 + 0x634u)) = static_cast<u32>(t6);
    return t4;
}

// DECOMP_FUNC(0x0022b818, 64)
extern "C" u32 engine_func_0022b818(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x1u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s16*>((a0 + 0x3cu)));
    u32 t1 = (t0 + 0xc8u);
    *reinterpret_cast<u32*>((0x49f91cu + 0x2fcu)) = static_cast<u32>(t1);
    *reinterpret_cast<u32*>((0x49f91cu + 0x31cu)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xd60u)));
    if (t2 == 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x20u)));
    *reinterpret_cast<u32*>((0x49f91cu + 0x300u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x20u)));
    *reinterpret_cast<u32*>((0x49f91cu + 0x320u)) = static_cast<u32>(t4);
    return t4;
}

// DECOMP_FUNC(0x002335c0, 64)
extern "C" u32 __h18_lift_002335c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002335c0");
extern "C" u32 __h18_lift_002335c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x0u;
    r2 = r0;
    r0 = r1;
    s[3] = s[0];
    s[2] = s[0];
    s[4] = 0x3f800000u;
    r1 = 0x1u;
    s[1] = 0xc1a00000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027db38, 64)
extern "C" u32 __h18_lift_0027db38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db38");
extern "C" u32 __h18_lift_0027db38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e2a8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1f400u);
    r0 = (r0) + (0xdcu);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027db68; }
    r0 = 0x528u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027db6c; }
L_0027db68:;
    r0 = 0x1u;
L_0027db6c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e9e4, 64)
extern "C" u32 script_vm_func_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e128u));
    u32 t1 = (t0 + 0x44u);
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x1u);
    u32 t2 = camp_func_002bdac0(t1, 0x0u, 0x0u, a3);
    *reinterpret_cast<u8*>((t0 + 0x23u)) = static_cast<u8>(a0);
    *reinterpret_cast<u8*>((t0 + 0x20u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(0x1eu);
    return 0x1eu;
}

// DECOMP_FUNC(0x00289984, 64)
extern "C" u32 __h18_lift_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984");
extern "C" u32 __h18_lift_00289984(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002899bc; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr8((r4 + 0x35u), r0);
L_002899bc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029a384, 64)
extern "C" u32 engine_func_0029a384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1300u);
    u32 t2 = engine_func_0024db60(t1, a0, 0x44e140u, a3);
    u32 t3 = (t0 + 0x1e00u);
    u32 t4 = (t3 + 0x66u);
    u32 t5 = (t0 + 0x1c00u);
    u32 t6 = (t5 + 0x2b8u);
    *reinterpret_cast<u8*>(t4) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>(t6) = static_cast<u8>(0x1u);
    return t4;
}

extern "C" void* ui_func_002b0188(u32 group, u32 node_index);
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);

// DECOMP_FUNC(0x002bf6d0, 64)
extern "C" __attribute__((minsize)) void* camp_func_002bf6d0(u32 group, u32 node_index) {
    auto* manager = static_cast<u8*>(ui_func_002b0188(group, node_index));
    auto* indirect_nodes = *reinterpret_cast<u8**>(manager + 4);
    auto* node_base = *reinterpret_cast<u8**>(indirect_nodes);

    const s32 signed_index = static_cast<s32>(node_index);
    const s32 quotient = static_cast<s32>(ui_func_002c615c(node_index, 1000));
    const s32 remainder = signed_index - quotient * 1000;
    const u32 result_address = reinterpret_cast<u32>(node_base)
                             + static_cast<u32>(remainder * 20);
    return reinterpret_cast<void*>(result_address);
}

// DECOMP_FUNC(0x002d3d6c, 64)
extern "C" u32 script_vm_func_002d3d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x20u)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x20u)) = static_cast<u32>(0x0u);
    u32 t5 = (t0 + 0xcc00u);
    u32 t6 = (t5 + 0x94u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x20u)));
    u32 t8 = script_vm_func_002a7aa0(t7, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((t6 + 0x20u)) = static_cast<u32>(0x0u);
    return t8;
}

// DECOMP_FUNC(0x002dbb9c, 64)
extern "C" u32 engine_func_002dbb9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x2u)));
    u32 t5 = (t4 == t0) ? (0x1u) : (t4);
    u32 t6 = (t4 != t0) ? (0x0u) : (t5);
    u32 t7 = battle_func_0028df54(t6, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dfdf0, 64)
extern "C" u32 script_vm_func_002dfdf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x20u)));
    u32 t4 = script_vm_func_00152af8(t3, a1, a2, a3);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    u32 t5 = (t0 + 0xcc00u);
    u32 t6 = (t5 + 0x94u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x20u)));
    u32 t8 = script_vm_func_00152af8(t7, 0u, 0u, 0u);
    *reinterpret_cast<u8*>(t6) = static_cast<u8>(0x0u);
    return t8;
}

// DECOMP_FUNC(0x002e3c28, 64)
extern "C" u32 __h18_lift_002e3c28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e3c28");
extern "C" u32 __h18_lift_002e3c28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = 0x1u;
    r1 = _cfg_rd16((r1 + 0xfau));
    r0 = (r1) & (((r4 >= 32u) ? 0u : (r0 << (r4 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e8b60, 64)
extern "C" u32 script_vm_func_002e8b60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0xcbecu + t0)));
    u32 t2 = script_vm_func_00152af8(t1, a1, a2, a3);
    u32 t3 = (t0 + 0xcc00u);
    u32 t4 = (t3 + 0xd8u);
    u32 t5 = (t0 + 0xcc00u);
    u32 t6 = (t5 + 0xdcu);
    *reinterpret_cast<u8*>(t4) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>(t6) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002f063c, 64)
extern "C" u32 __h18_lift_002f063c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f063c");
extern "C" u32 __h18_lift_002f063c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x28u));
    r5 = 0x1u;
    r0 = _cfg_rd16((r1 + 0xfau));
    r0 = (r0) & (((r4 >= 32u) ? 0u : (r5 << (r4 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f60e0, 64)
extern "C" u32 __h18_lift_002f60e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f60e0");
extern "C" u32 __h18_lift_002f60e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dc88u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x200u);
    r1 = _cfg_rd8((r0 + 0xb4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r0 + 0xb5u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002f6114; }
    r1 = _cfg_rd8((r0 + 0xb6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0xb7u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002f6118; }
L_002f6114:;
    r0 = 0x1u;
L_002f6118:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002032b8, 68)
extern "C" u32 func_002032b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x2eu)));
    u32 t8 = (t7 & ~(0x2u));
    u32 t9 = (t8 | (a1 << 0x1u));
    *reinterpret_cast<u16*>((t6 + 0x2eu)) = static_cast<u16>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x002116c4, 68)
extern "C" u32 script_vm_func_002116c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da90u));
    u32 t1 = camp_func_00252574(a0, a1, a2, a3);
    u32 t2 = engine_func_0028a494(t1, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00291be8(t2, 0u, 0u, 0u);
    u32 t4 = script_vm_func_00291a5c(t3, 0u, 0u, 0u);
    u32 t5 = camp_func_002116a4(t4, 0u, 0u, 0u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t7 = battle_func_002c45b8(t6, 0x0u, 0u, 0u);
    u32 t8 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43da90u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00221f70, 68)
extern "C" u32 __h18_lift_00221f70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00221f70");
extern "C" u32 __h18_lift_00221f70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = 0x43df70u;
    r3 = r0;
    r2 = 0x0u;
    r12 = _cfg_rd32((r1 + (r4 << 2u)));
    r1 = r2;
    r0 = r12;
    r0 = __h18_call_0030a28c(r0, r1, r2, r3);
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a5b0, 68)
extern "C" u32 camp_func_0026a5b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    u32 t1 = ui_func_002c0b94(0x43e188u, a1, a2, a3);
    u32 t2 = (t1 + 0x1f400u);
    u32 t3 = (t2 + 0x54u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
    u32 t5 = (t4 == 0x0u) ? (0x1u) : (t4);
    if (t4 == 0x0u) return t5;
    u32 t6 = (t0 + 0x400u);
    u32 t7 = (t6 + 0x354u);
    u32 t8 = camp_func_002bf030(t7, 0x7u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0029c784, 68)
extern "C" u32 script_vm_func_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = (t1 + 0x8b0u);
    u32 t3 = script_vm_func_0024d9e4(t2, a0, a2, a3);
    if (a1 == 0x0u) return t3;
    u32 t4 = (t0 + 0x1800u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0xbcu)));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0xbeu)));
    *reinterpret_cast<u16*>((t4 + 0xb8u)) = static_cast<u16>(t5);
    *reinterpret_cast<u16*>((t4 + 0xbau)) = static_cast<u16>(t6);
    return t4;
}

// DECOMP_FUNC(0x002a8988, 68)
extern "C" u32 __h18_lift_002a8988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a8988");
extern "C" u32 __h18_lift_002a8988(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a89c4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r4 + 0x84u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    r1 = (~(0x0u));
    r0 = 0x0u;
    { u32 _a = (r4 + 0x80u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_002a89c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b2530, 68)
extern "C" u32 __h18_lift_002b2530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2530");
extern "C" u32 __h18_lift_002b2530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3cf4u;
    r2 = (r0 >> 20u);
    r3 = _cfg_rd32(r1);
    r1 = (r0 << 12u);
    r0 = _cfg_rd32((r3 + (r2 << 3u)));
    r1 = (r1 >> 12u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b2568; }
L_002b2550:;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_002b256c; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b2550; }
L_002b2568:;
    r0 = 0x0u;
L_002b256c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cdb0c, 68)
extern "C" u32 __h18_lift_002cdb0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cdb0c");
extern "C" u32 __h18_lift_002cdb0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cdb30; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002cdb40; }
L_002cdb30:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_002cdb40:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8d4c, 68)
extern "C" u32 __h18_lift_002d8d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d8d4c");
extern "C" u32 __h18_lift_002d8d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d8d70; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d8d80; }
L_002d8d70:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_002d8d80:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002de1c4, 68)
extern "C" u32 engine_func_002de1c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    if (t0 != 0x0u) {
        u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x8u)));
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
        u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x1cu)));
        u32 t4 = effParts_func_0024972c(t3, t0, t2, t1);
    }
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x1cu)));
    u32 t6 = effParts_func_0024fe64(t5, t0, a2, a3);
    u32 t7 = engine_func_00250440(t6, 0u, 0u, 0u);
    return t6;
}

// DECOMP_FUNC(0x002e43f0, 68)
extern "C" u32 __h18_lift_002e43f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e43f0");
extern "C" u32 __h18_lift_002e43f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x434210u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e4428; }
    r0 = (r4) + (0x20u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e4428; }
    r0 = (r4) + (0x20u);
    r0 = _cfg_rd16s((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
L_002e4428:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f06ec, 68)
extern "C" u32 engine_func_002f06ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + 0x100u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>(t4));
    u32 t6 = (static_cast<s32>(t5) >= static_cast<s32>(t0)) ? (0x1u) : (t5);
    u32 t7 = (static_cast<s32>(t5) < static_cast<s32>(t0)) ? (0x0u) : (t6);
    u32 t8 = battle_func_0028df54(t7, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00211d44, 72)
extern "C" u32 engine_func_00211d44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00266d70(0x1u, 0u, 0u, 0u);
    u32 t2 = 0x0u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    u32 t3 = func_00317cdc(t0, 0u, 0u, 0u);
    u32 t4 = engine_func_00289628(t3, 0u, 0u, 0u);
    u32 t5 = engine_func_00259760(t3, 0u, 0u, 0u);
    u32 t6 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0022013c, 72)
extern "C" u32 __h18_lift_0022013c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022013c");
extern "C" u32 __h18_lift_0022013c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3cf4u;
    r2 = (r0 >> 20u);
    r3 = _cfg_rd32(r1);
    r1 = (r0 << 12u);
    r0 = _cfg_rd32((r3 + (r2 << 3u)));
    r1 = (r1 >> 12u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220174; }
L_0022015c:;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_00220178; }
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022015c; }
L_00220174:;
    r0 = 0x0u;
L_00220178:;
    r0 = _cfg_rd32((r0 + 0x30u));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023e48c, 72)
extern "C" u32 __h18_lift_0023e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e48c");
extern "C" u32 __h18_lift_0023e48c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    r4 = r1;
    if (Z) { goto L_0023e4b4; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a704c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e4cc; }
L_0023e4b4:;
    r2 = r4;
    r1 = 0xcu;
    r0 = r5;
    r0 = __h18_call_002a6fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_0023e4cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023e500, 72)
extern "C" u32 __h18_lift_0023e500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e500");
extern "C" u32 __h18_lift_0023e500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    r4 = r1;
    if (Z) { goto L_0023e528; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a704c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e540; }
L_0023e528:;
    r2 = r4;
    r1 = 0x10u;
    r0 = r5;
    r0 = __h18_call_002a6fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_0023e540:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00270250, 72)
extern "C" u32 script_vm_func_00270250(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x448c58u));
    if (t0 != 0x0u) {
        u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
        *reinterpret_cast<u32*>(0x448c58u) = static_cast<u32>(0x0u);
    }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x448c58u + 0x30u)));
    if (t2 == 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x448c58u + 0x34u)));
    u32 t4 = script_vm_func_002aeb2c(0x38u, t3, a2, a3);
    *reinterpret_cast<u32*>((0x448c58u + 0x34u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x448c58u + 0x30u)) = static_cast<u32>(0x0u);
    return t4;
}

// DECOMP_FUNC(0x0029a320, 72)
extern "C" u32 __h18_lift_0029a320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a320");
extern "C" u32 __h18_lift_0029a320(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44e140u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x4u));
    if (Z) { r2 = (r2) + (0x1c00u); }
    if (Z) { r2 = (r2) + (0x2a8u); }
    if (Z) { goto L_0029a35c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x1c00u); }
    if (Z) { r2 = (r2) + (0x2acu); }
    if (Z) { _cfg_wr32(r2, r1); }
    if (Z) { goto L_0029a360; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = (r2) + (0x1000u); }
    if (Z) { r2 = (r2) + (0xeb0u); }
    if (!Z) { goto L_0029a360; }
L_0029a35c:;
    _cfg_wr32(r2, r1);
L_0029a360:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a7ebc, 72)
extern "C" u32 __h18_lift_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7ebc");
extern "C" u32 __h18_lift_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x421960u;
    r5 = 0x0u;
    r1 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r5);
    _cfg_wr32((r4 + 0x10u), r5);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x14u), r5);
    r0 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x18u), r5);
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e226c, 72)
extern "C" u32 engine_func_002e226c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00266d70(0x1u, 0u, 0u, 0u);
    u32 t2 = 0x41700000u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    u32 t3 = func_0030a0b8(t0, 0u, 0u, 0u);
    u32 t4 = engine_func_00289628(t3, 0u, 0u, 0u);
    u32 t5 = engine_func_00259760(t3, 0u, 0u, 0u);
    u32 t6 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ec05c, 72)
extern "C" u32 ui_func_002ec05c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[12] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = script_vm_func_002bef14(a0, a1, a2, a3);
    u32 t1 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t1, 4);
    u32 t2 = ui_func_002bf710(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x76u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(a1);
    u32 t3 = func_002bf558(0x2u, 0x39u, 0xdu, a0);
    return t3;
}

// DECOMP_FUNC(0x002f5f60, 72)
extern "C" u32 engine_func_002f5f60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00266d70(0x1u, 0u, 0u, 0u);
    u32 t2 = 0x41700000u; f32 f0; __builtin_memcpy(&f0, &t2, 4);
    u32 t3 = func_00317cdc(t0, 0u, 0u, 0u);
    u32 t4 = engine_func_00289628(t3, 0u, 0u, 0u);
    u32 t5 = engine_func_00259760(t3, 0u, 0u, 0u);
    u32 t6 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f70c0, 72)
extern "C" u32 engine_func_002f70c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + (t0 << 0x1u));
    u32 t5 = (t4 + 0x100u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t5 + 0x26u)));
    u32 t7 = (0x1u != (t6 >> 0xau)) ? (0x0u) : (0x1u);
    u32 t8 = battle_func_0028df54(t7, t6, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fea58, 72)
extern "C" u32 ui_func_002fea58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a5058(a0, a1, a2, a3);
    u32 t1 = ui_func_002c0ac8(a0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x64u)));
    if (t2 != 0x0u) {
        u32 t3 = script_vm_func_002c6c00(t2, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((t1 + 0x64u)) = static_cast<u32>(0x0u);
    }
    u32 t4 = engine_func_002c4360(t1, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((0x44d048u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x44d048u;
}

// DECOMP_FUNC(0x0020043c, 76)
extern "C" u32 __h18_lift_0020043c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020043c");
extern "C" u32 __h18_lift_0020043c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43de68u;
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020047c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_003bbec0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020047c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r6;
    r0 = __h18_call_003bbd74(r0, r1, r2, r3);
    r5 = 0x1u;
L_0020047c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022ccec, 76)
extern "C" u32 __h18_lift_0022ccec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ccec");
extern "C" u32 __h18_lift_0022ccec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4220ccu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x20u);
    r0 = __h18_call_0028757c(r0, r1, r2, r3);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0022e614(r0, r1, r2, r3);
    r2 = 0x4221d8u;
    r0 = (r0) - (0xc8u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x55cu), r2);
    _cfg_wr8((r0 + 0x1cu), r1);
    _cfg_wr8((r0 + 0x1du), r1);
    _cfg_wr8((r0 + 0x1eu), r1);
    _cfg_wr32((r0 + 0x5a0u), r1);
    _cfg_wr32((r0 + 0x598u), r1);
    _cfg_wr32((r0 + 0x59cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023b834, 76)
extern "C" u32 __h18_lift_0023b834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b834");
extern "C" u32 __h18_lift_0023b834(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4daec0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd32((r2 + 0x10u));
    r12 = (r2) + ((r3 << 2u));
    r1 = _cfg_rd32((r12 + 0x8u));
    _cfg_logic_f((r1) & (0xfu), N, Z);
    if (Z) { goto L_0023b864; }
    r4 = _cfg_asr32(r4, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r4 = (r1) + ((r4 >> 28u));
    r4 = (r4) & ~(0xfu);
    r4 = (r1) - (r4);
    r1 = (r1) + (r4);
L_0023b864:;
    r2 = _cfg_rd32((r2 + (r3 << 2u)));
    r3 = (r1) + (r0);
    _cfg_wr32((r12 + 0x8u), r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = (r2) + (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c748, 76)
extern "C" u32 __h18_lift_0023c748(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0023c748");
extern "C" u32 __h18_lift_0023c748(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x18u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x24u), r4);
    _cfg_wr16((r0 + 0x26u), r5);
    _cfg_wr32((r0 + 0x28u), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00240660, 76)
extern "C" u32 __h18_lift_00240660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_00240660");
extern "C" u32 __h18_lift_00240660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x9u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x28u), r5);
    _cfg_wr32((r0 + 0x4cu), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00245888, 76)
extern "C" u32 __h18_lift_00245888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245888");
extern "C" u32 __h18_lift_00245888(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_002458c8; }
    r2 = 0x43e2a8u;
    r12 = (r0) + ((r0 << 2u));
    r0 = (r12) + ((r0 << 3u));
    r1 = ((r1) & 0xFFFFu);
    r3 = _cfg_rd32((r2 + 0x4u));
    r2 = 0x270fu;
    r0 = (r3) + ((r0 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x1f8u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr16((r0 + 0x2cu), r1);
    if (C && !Z) { _cfg_wr16((r0 + 0x2cu), r2); }
    r0 = 0x1u;
L_002458c8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00248c0c, 76)
extern "C" u32 __h18_lift_00248c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00248c0c");
extern "C" u32 __h18_lift_00248c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x464fa8u;
    r0 = _cfg_rd32((r5 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00248c4c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r1 + 0x210u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = r0; }
    r0 = r1;
    r0 = __h18_call_002390dc(r0, r1, r2, r3);
L_00248c4c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027fd08, 76)
extern "C" u32 __h18_lift_0027fd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fd08");
extern "C" u32 __h18_lift_0027fd08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447e88u;
    r1 = _cfg_rd32(r1);
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_0027fd44; }
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    if (Z) { s[0] = 0x40a00000u; }
    _cfg_wr32((r1 + 0x8u), r2);
    if (Z) { _cfg_wr32((r1 + 0x58u), s[0]); }
    if (Z) { goto L_0027fd44; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = 0x49f91cu; }
    if (!Z) { _cfg_wr8((r0 + 0x17cu), r2); }
L_0027fd44:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002883bc, 76)
extern "C" u32 __h18_lift_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc");
extern "C" u32 __h18_lift_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_00288400; }
    r2 = 0x43e2a8u;
    r3 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 3u));
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x1f8u);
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
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r1 = (r1) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    }
L_00288400:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e3d0, 76)
extern "C" u32 __h18_lift_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0");
extern "C" u32 __h18_lift_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd20u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x4bu;
    r1 = _cfg_rd8((r4 + 0x74cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029e414; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x388u);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (r4);
    r0 = _cfg_rd8((r0 + 0x758u));
L_0029e414:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
