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

extern "C" u32 __h18_call_0010b8b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b8b4"); // 0x0010b8b4
extern "C" u32 __h18_call_0010c1fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c1fc"); // 0x0010c1fc
extern "C" u32 __h18_call_00118fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00118fd8"); // 0x00118fd8
extern "C" u32 __h18_call_00123964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00123964"); // 0x00123964
extern "C" u32 __h18_call_00126d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126d88"); // 0x00126d88
extern "C" u32 __h18_call_00126ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126ddc"); // 0x00126ddc
extern "C" u32 __h18_call_00126e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126e30"); // 0x00126e30
extern "C" u32 __h18_call_001310ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001310ec"); // 0x001310ec
extern "C" u32 __h18_call_00147d00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147d00"); // 0x00147d00
extern "C" u32 __h18_call_001564f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001564f8"); // 0x001564f8
extern "C" u32 __h18_call_0015bf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bf14"); // 0x0015bf14
extern "C" u32 __h18_call_0015bf68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015bf68"); // 0x0015bf68
extern "C" u32 __h18_call_001b1a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_DebugStatsRender"); // 0x001b1a90
extern "C" u32 __h18_call_0020fe98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020fe98"); // 0x0020fe98
extern "C" u32 __h18_call_0022c970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c970"); // 0x0022c970
extern "C" u32 __h18_call_00231068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00231068"); // 0x00231068
extern "C" u32 __h18_call_00235df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235df8"); // 0x00235df8
extern "C" u32 __h18_call_002390e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390e4"); // 0x002390e4
extern "C" u32 __h18_call_0023c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023c7e8"); // 0x0023c7e8
extern "C" u32 __h18_call_0023d190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d190"); // 0x0023d190
extern "C" u32 __h18_call_0023de18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de18"); // 0x0023de18
extern "C" u32 __h18_call_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ebc8"); // 0x0023ebc8
extern "C" u32 __h18_call_0023fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023fc3c"); // 0x0023fc3c
extern "C" u32 __h18_call_00246e64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00246e64"); // 0x00246e64
extern "C" u32 __h18_call_00250fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250fcc"); // 0x00250fcc
extern "C" u32 __h18_call_002565b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002565b8"); // 0x002565b8
extern "C" u32 __h18_call_00259a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a78"); // 0x00259a78
extern "C" u32 __h18_call_00264a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00264a50"); // 0x00264a50
extern "C" u32 __h18_call_0026b0d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetupTouchRegions"); // 0x0026b0d0
extern "C" u32 __h18_call_0026f17c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026f17c"); // 0x0026f17c
extern "C" u32 __h18_call_00273760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273760"); // 0x00273760
extern "C" u32 __h18_call_002767b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002767b0"); // 0x002767b0
extern "C" u32 __h18_call_0027d684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d684"); // 0x0027d684
extern "C" u32 __h18_call_0027f230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f230"); // 0x0027f230
extern "C" u32 __h18_call_0027f414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f414"); // 0x0027f414
extern "C" u32 __h18_call_002819f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f8"); // 0x002819f8
extern "C" u32 __h18_call_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00285f14"); // 0x00285f14
extern "C" u32 __h18_call_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec78"); // 0x0028ec78
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00293a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a74"); // 0x00293a74
extern "C" u32 __h18_call_00295cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00295cc4"); // 0x00295cc4
extern "C" u32 __h18_call_00295eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295eac"); // 0x00295eac
extern "C" u32 __h18_call_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976ac"); // 0x002976ac
extern "C" u32 __h18_call_00297850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297850"); // 0x00297850
extern "C" u32 __h18_call_0029bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Result_Init"); // 0x0029bc38
extern "C" u32 __h18_call_0029c958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029c958"); // 0x0029c958
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a4db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4db4"); // 0x002a4db4
extern "C" u32 __h18_call_002ad470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad470"); // 0x002ad470
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002b0208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0208"); // 0x002b0208
extern "C" u32 __h18_call_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b03b8"); // 0x002b03b8
extern "C" u32 __h18_call_002b2504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b2504"); // 0x002b2504
extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48
extern "C" u32 __h18_call_002b3378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b3378"); // 0x002b3378
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0"); // 0x002b4fb0
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9710"); // 0x002b9710
extern "C" u32 __h18_call_002bac28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac28"); // 0x002bac28
extern "C" u32 __h18_call_002bb7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb7c4"); // 0x002bb7c4
extern "C" u32 __h18_call_002bb804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb804"); // 0x002bb804
extern "C" u32 __h18_call_002bbb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bbb2c"); // 0x002bbb2c
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdbcc"); // 0x002bdbcc
extern "C" u32 __h18_call_002bdd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bdd20"); // 0x002bdd20
extern "C" u32 __h18_call_002bf148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf148"); // 0x002bf148
extern "C" u32 __h18_call_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf2b4"); // 0x002bf2b4
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000



extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_00151dd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00151dd0


extern "C" u32 camp_func_002976ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002976ac
extern "C" u32 engine_func_00292310(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292310
extern "C" u32 engine_func_002b777c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b777c
extern "C" u32 func_0012415c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012415c
extern "C" u32 func_0013ae14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013ae14
extern "C" u32 func_00147998(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00147998
extern "C" u32 func_00282ebc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282ebc
extern "C" u32 func_002ad8a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad8a8
extern "C" u32 func_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b03b8
extern "C" u32 func_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b80d4
extern "C" u32 func_002d88a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d88a8
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00


// Batch 36 A: exact code.bin byte wrappers; instruction semantics are intentionally not reconstructed.
// DECOMP_FUNC(0x00235df4, 4)
extern "C" u32 __h18_lift_00235df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235df4");
extern "C" u32 __h18_lift_00235df4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_00235df8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023de14, 4)
extern "C" u32 __h18_lift_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14");
extern "C" u32 __h18_lift_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_0023de18(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0024df10, 4)
extern "C" u32 func_0024df10(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00250368, 4)
extern "C" u32 ui_func_00250368(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0025b988, 4)
extern "C" u32 ui_func_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002b80d4(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0026b0cc, 4)
extern "C" u32 __h18_lift_0026b0cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026b0cc");
extern "C" u32 __h18_lift_0026b0cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_0026b0d0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027375c, 4)
extern "C" u32 __h18_lift_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c");
extern "C" u32 __h18_lift_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_00273760(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002767ac, 4)
extern "C" u32 __h18_lift_002767ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002767ac");
extern "C" u32 __h18_lift_002767ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002767b0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002819f4, 4)
extern "C" u32 __h18_lift_002819f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f4");
extern "C" u32 __h18_lift_002819f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002819f8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0028ec74, 4)
extern "C" u32 __h18_lift_0028ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028ec74");
extern "C" u32 __h18_lift_0028ec74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_0028ec78(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0028fde0, 4)
extern "C" u32 __h18_lift_0028fde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028fde0");
extern "C" u32 __h18_lift_0028fde0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_0028fde4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00295ea8, 4)
extern "C" u32 __h18_lift_00295ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00295ea8");
extern "C" u32 __h18_lift_00295ea8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_00295eac(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a4db0, 4)
extern "C" u32 __h18_lift_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4db0");
extern "C" u32 __h18_lift_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002a4db4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ad46c, 4)
extern "C" u32 __h18_lift_002ad46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad46c");
extern "C" u32 __h18_lift_002ad46c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002ad470(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ae64c, 4)
extern "C" u32 __h18_lift_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c");
extern "C" u32 __h18_lift_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002ae650(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b0204, 4)
extern "C" u32 __h18_lift_002b0204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0204");
extern "C" u32 __h18_lift_002b0204(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002b0208(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b6e40, 4)
extern "C" u32 __h18_lift_002b6e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b6e40");
extern "C" u32 __h18_lift_002b6e40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002b6e44(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002ba85c, 4)
extern "C" u32 battle_func_002ba85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0013ae14(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002bac24, 4)
extern "C" u32 __h18_lift_002bac24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac24");
extern "C" u32 __h18_lift_002bac24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bac28(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bbb28, 4)
extern "C" u32 __h18_lift_002bbb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbb28");
extern "C" u32 __h18_lift_002bbb28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bbb2c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bc300, 4)
extern "C" u32 engine_func_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00147998(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002bce44, 4)
extern "C" u32 __h18_lift_002bce44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bce44");
extern "C" u32 __h18_lift_002bce44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bce48(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bd258, 4)
extern "C" u32 __h18_lift_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258");
extern "C" u32 __h18_lift_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bd25c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bdd1c, 4)
extern "C" u32 __h18_lift_002bdd1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdd1c");
extern "C" u32 __h18_lift_002bdd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bdd20(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bf2b0, 4)
extern "C" u32 __h18_lift_002bf2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf2b0");
extern "C" u32 __h18_lift_002bf2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bf2b4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bf9e4, 4)
extern "C" u32 __h18_lift_002bf9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf9e4");
extern "C" u32 __h18_lift_002bf9e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    return __h18_call_002bf9e8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0010b8ac, 8)
extern "C" u32 __h18_lift_0010b8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b8ac");
extern "C" u32 __h18_lift_0010b8ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0010b8b4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0010c1f4, 8)
extern "C" u32 __h18_lift_0010c1f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c1f4");
extern "C" u32 __h18_lift_0010c1f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0010c1fc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00118fd0, 8)
extern "C" u32 __h18_lift_00118fd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00118fd0");
extern "C" u32 __h18_lift_00118fd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00118fd8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0012395c, 8)
extern "C" u32 __h18_lift_0012395c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012395c");
extern "C" u32 __h18_lift_0012395c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00123964(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00126d80, 8)
extern "C" u32 __h18_lift_00126d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126d80");
extern "C" u32 __h18_lift_00126d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_00126d88(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00126dd4, 8)
extern "C" u32 __h18_lift_00126dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126dd4");
extern "C" u32 __h18_lift_00126dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_00126ddc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00126e28, 8)
extern "C" u32 __h18_lift_00126e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126e28");
extern "C" u32 __h18_lift_00126e28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_00126e30(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00130e10, 8)
extern "C" u32 engine_func_00130e10(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_002c3b00((a0 + 0x1c4u), a1, a2, a3);
}

// DECOMP_FUNC(0x001310e4, 8)
extern "C" u32 __h18_lift_001310e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001310e4");
extern "C" u32 __h18_lift_001310e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_001310ec(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00147cf8, 8)
extern "C" u32 __h18_lift_00147cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147cf8");
extern "C" u32 __h18_lift_00147cf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00147d00(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0014c968, 8)
extern "C" u32 func_0014c968(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x0014c970, 8)
extern "C" u32 func_0014c970(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x001564f0, 8)
extern "C" u32 __h18_lift_001564f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001564f0");
extern "C" u32 __h18_lift_001564f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x68u));
    r0 = r0;
    return __h18_call_001564f8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015bf0c, 8)
extern "C" u32 __h18_lift_0015bf0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bf0c");
extern "C" u32 __h18_lift_0015bf0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0015bf14(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0015bf60, 8)
extern "C" u32 __h18_lift_0015bf60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bf60");
extern "C" u32 __h18_lift_0015bf60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0015bf68(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001b1a88, 8)
extern "C" u32 __h18_lift_001b1a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001b1a88");
extern "C" u32 __h18_lift_001b1a88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_001b1a90(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0020137c, 8)
extern "C" u32 func_0020137c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002d88a8(0x1u, a1, a2, a3);
}

// DECOMP_FUNC(0x00205a90, 8)
extern "C" u32 func_00205a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x16u, a1, a2, a3);
}

// DECOMP_FUNC(0x0020fe90, 8)
extern "C" u32 __h18_lift_0020fe90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fe90");
extern "C" u32 __h18_lift_0020fe90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_0020fe98(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002116a4, 8)
extern "C" u32 camp_func_002116a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x15u, a1, a2, a3);
}

// DECOMP_FUNC(0x00215a60, 8)
extern "C" u32 script_vm_func_00215a60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (C && !Z) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00220880, 8)
extern "C" u32 camp_func_00220880(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0xeu, a1, a2, a3);
}

// DECOMP_FUNC(0x0022c968, 8)
extern "C" u32 __h18_lift_0022c968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022c968");
extern "C" u32 __h18_lift_0022c968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0022c970(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00231060, 8)
extern "C" u32 __h18_lift_00231060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231060");
extern "C" u32 __h18_lift_00231060(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00231068(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002390dc, 8)
extern "C" u32 __h18_lift_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc");
extern "C" u32 __h18_lift_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_002390e4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023c7e0, 8)
extern "C" u32 __h18_lift_0023c7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c7e0");
extern "C" u32 __h18_lift_0023c7e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0023c7e8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023d188, 8)
extern "C" u32 __h18_lift_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d188");
extern "C" u32 __h18_lift_0023d188(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0023d190(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023ebc0, 8)
extern "C" u32 __h18_lift_0023ebc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023ebc0");
extern "C" u32 __h18_lift_0023ebc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x27u;
    r0 = r0;
    return __h18_call_0023ebc8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0023fc34, 8)
extern "C" u32 __h18_lift_0023fc34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fc34");
extern "C" u32 __h18_lift_0023fc34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x3u;
    r0 = r0;
    return __h18_call_0023fc3c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00246e5c, 8)
extern "C" u32 __h18_lift_00246e5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246e5c");
extern "C" u32 __h18_lift_00246e5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { return r0; }
    return __h18_call_00246e64(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00250fc4, 8)
extern "C" u32 __h18_lift_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250fc4");
extern "C" u32 __h18_lift_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00250fcc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002565b0, 8)
extern "C" u32 __h18_lift_002565b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002565b0");
extern "C" u32 __h18_lift_002565b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_002565b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0025760c, 8)
extern "C" u32 func_0025760c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002b03b8(0x2u, a1, a2, a3);
}

// DECOMP_FUNC(0x00259a70, 8)
extern "C" u32 __h18_lift_00259a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259a70");
extern "C" u32 __h18_lift_00259a70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00259a78(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00262bcc, 8)
extern "C" u32 script_vm_func_00262bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00292310(a0, a1, 0x0u, a3);
}

// DECOMP_FUNC(0x00263734, 8)
extern "C" u32 func_00263734(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x00264a48, 8)
extern "C" u32 __h18_lift_00264a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264a48");
extern "C" u32 __h18_lift_00264a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00264a50(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00269594, 8)
extern "C" u32 engine_func_00269594(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x28u));
    return engine_func_002c4360(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0026f174, 8)
extern "C" u32 __h18_lift_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f174");
extern "C" u32 __h18_lift_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0026f17c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027d67c, 8)
extern "C" u32 __h18_lift_0027d67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d67c");
extern "C" u32 __h18_lift_0027d67c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0027d684(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027f228, 8)
extern "C" u32 __h18_lift_0027f228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f228");
extern "C" u32 __h18_lift_0027f228(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_0027f230(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0027f40c, 8)
extern "C" u32 __h18_lift_0027f40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f40c");
extern "C" u32 __h18_lift_0027f40c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    return __h18_call_0027f414(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00282ea0, 8)
extern "C" u32 script_vm_func_00282ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00282ebc(a0, a1, 0x3f800000u, a3);
}

// DECOMP_FUNC(0x00285f0c, 8)
extern "C" u32 __h18_lift_00285f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00285f0c");
extern "C" u32 __h18_lift_00285f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    r0 = r0;
    return __h18_call_00285f14(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00293a6c, 8)
extern "C" u32 __h18_lift_00293a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00293a6c");
extern "C" u32 __h18_lift_00293a6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x10u);
    r0 = r0;
    return __h18_call_00293a74(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00295cbc, 8)
extern "C" u32 __h18_lift_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc");
extern "C" u32 __h18_lift_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00295cc4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002976a4, 8)
extern "C" u32 __h18_lift_002976a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976a4");
extern "C" u32 __h18_lift_002976a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x15u;
    r0 = r0;
    return __h18_call_002976ac(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x00297848, 8)
extern "C" u32 __h18_lift_00297848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297848");
extern "C" u32 __h18_lift_00297848(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_00297850(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0029bc30, 8)
extern "C" u32 __h18_lift_0029bc30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029bc30");
extern "C" u32 __h18_lift_0029bc30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    r0 = r0;
    return __h18_call_0029bc38(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0029c950, 8)
extern "C" u32 __h18_lift_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950");
extern "C" u32 __h18_lift_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_0029c958(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x0029cedc, 8)
extern "C" u32 __h18_lift_0029cedc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029cedc");
extern "C" u32 __h18_lift_0029cedc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    r0 = r0;
    return __h18_call_0029cee4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002a23fc, 8)
extern "C" u32 func_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b777c(a0, (a1 + 0x4u), a2, a3);
}

// DECOMP_FUNC(0x002a4974, 8)
extern "C" u32 __h18_lift_002a4974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4974");
extern "C" u32 __h18_lift_002a4974(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x27u;
    r0 = r0;
    return __h18_call_002a497c(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002aca0c, 8)
extern "C" u32 engine_func_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    return func_00151dd0(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002b03b0, 8)
extern "C" u32 __h18_lift_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0");
extern "C" u32 __h18_lift_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    r0 = r0;
    return __h18_call_002b03b8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b24fc, 8)
extern "C" u32 __h18_lift_002b24fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b24fc");
extern "C" u32 __h18_lift_002b24fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002b2504(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b2d40, 8)
extern "C" u32 __h18_lift_002b2d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2d40");
extern "C" u32 __h18_lift_002b2d40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_002b2d48(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b3370, 8)
extern "C" u32 __h18_lift_002b3370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b3370");
extern "C" u32 __h18_lift_002b3370(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    return __h18_call_002b3378(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b49d0, 8)
extern "C" u32 __h18_lift_002b49d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b49d0");
extern "C" u32 __h18_lift_002b49d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x12u;
    r0 = r0;
    return __h18_call_002b49d8(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b4fa8, 8)
extern "C" u32 __h18_lift_002b4fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fa8");
extern "C" u32 __h18_lift_002b4fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r0 = r0;
    return __h18_call_002b4fb0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b8b70, 8)
extern "C" u32 __h18_lift_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b70");
extern "C" u32 __h18_lift_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x90u;
    r0 = r0;
    return __h18_call_002b8b78(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002b9708, 8)
extern "C" u32 __h18_lift_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708");
extern "C" u32 __h18_lift_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    return __h18_call_002b9710(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bb7bc, 8)
extern "C" u32 __h18_lift_002bb7bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb7bc");
extern "C" u32 __h18_lift_002bb7bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    r0 = r0;
    return __h18_call_002bb7c4(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bb7fc, 8)
extern "C" u32 __h18_lift_002bb7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb7fc");
extern "C" u32 __h18_lift_002bb7fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r0 = r0;
    return __h18_call_002bb804(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bce48, 8)
extern "C" u32 engine_func_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002ad8a8(0x0u, a1, a2, a3);
}

// DECOMP_FUNC(0x002bcf50, 8)
extern "C" u32 __h18_lift_002bcf50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcf50");
extern "C" u32 __h18_lift_002bcf50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x90u;
    r0 = r0;
    return __h18_call_002bcf58(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bdbc4, 8)
extern "C" u32 __h18_lift_002bdbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bdbc4");
extern "C" u32 __h18_lift_002bdbc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = r0;
    return __h18_call_002bdbcc(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bf140, 8)
extern "C" u32 __h18_lift_002bf140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf140");
extern "C" u32 __h18_lift_002bf140(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = r0;
    return __h18_call_002bf148(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bf6c8, 8)
extern "C" u32 __h18_lift_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8");
extern "C" u32 __h18_lift_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = r0;
    return __h18_call_002bf6d0(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x002bf9e8, 8)
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0012415c(a0, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002bfff8, 8)
extern "C" u32 __h18_lift_002bfff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bfff8");
extern "C" u32 __h18_lift_002bfff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r1) + (0x530u);
    r0 = r0;
    return __h18_call_002c0000(r0, r1, r2, r3);
}

// DECOMP_FUNC(0x001012fc, 12)
extern "C" u32 __h18_lift_001012fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_001012fc");
extern "C" u32 __h18_lift_001012fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x3" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x3u, r0, r1, r2, r3);
#endif

    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f474, 12)
extern "C" u32 func_0010f474(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { return r0; }
    return r0;
}

// DECOMP_FUNC(0x0010f4b0, 12)
extern "C" u32 func_0010f4b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (C) { r0 = 0x0u; }
    if (C) { return r0; }
    return r0;
}
