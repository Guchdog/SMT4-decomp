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


extern "C" u32 __h18_call_0010e580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010e580"); // 0x0010e580
extern "C" u32 __h18_call_0010e8c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010e8c4"); // 0x0010e8c4
extern "C" u32 __h18_call_0010ed98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ed98"); // 0x0010ed98
extern "C" u32 __h18_call_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011a244"); // 0x0011a244
extern "C" u32 __h18_call_001470e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001470e0"); // 0x001470e0
extern "C" u32 __h18_call_001a7cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a7cac"); // 0x001a7cac
extern "C" u32 __h18_call_001e2878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e2878"); // 0x001e2878
extern "C" u32 __h18_call_0022013c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022013c"); // 0x0022013c
extern "C" u32 __h18_call_0022033c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022033c"); // 0x0022033c
extern "C" u32 __h18_call_00241d88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00241d88"); // 0x00241d88
extern "C" u32 __h18_call_002544e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002544e4"); // 0x002544e4
extern "C" u32 __h18_call_00255198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255198"); // 0x00255198
extern "C" u32 __h18_call_0026d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetVisibility"); // 0x0026d8c0
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc"); // 0x0028cabc
extern "C" u32 __h18_call_0028df70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028df70"); // 0x0028df70
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002935ec"); // 0x002935ec
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_002a17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a17d4"); // 0x002a17d4
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b2d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2d6c"); // 0x002b2d6c
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b8794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8794"); // 0x002b8794
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd94"); // 0x002bcd94
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1f44"); // 0x002c1f44
extern "C" u32 __h18_call_002c1fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c1fa4"); // 0x002c1fa4
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002cbee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbee0"); // 0x002cbee0
extern "C" u32 __h18_call_002e13e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e13e4"); // 0x002e13e4
extern "C" u32 __h18_call_002ee514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ee514"); // 0x002ee514
extern "C" u32 __h18_call_00335b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00335b84"); // 0x00335b84
extern "C" u32 __h18_call_00343c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343c3c"); // 0x00343c3c
extern "C" u32 __h18_call_00343c64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343c64"); // 0x00343c64
extern "C" u32 __h18_call_00343cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343cac"); // 0x00343cac
extern "C" u32 __h18_call_00343dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343dd8"); // 0x00343dd8
extern "C" u32 __h18_call_00356dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356dfc"); // 0x00356dfc
extern "C" u32 __h18_call_003bc094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecIcon48_func_003bc094"); // 0x003bc094


// Batch 38 C: exact ARM instruction encodings; Capstone-covered code ends at the unconditional return.
// Word-aligned trailing bytes (when present) are preserved as bounded literal/data words.
// DECOMP_FUNC(0x0033c92c, 52)
// 10 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c92c");
extern "C" u32 __h18_lift_0033c92c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x40800000u;
    r1 = 0x3u;
    s[2] = 0x0u;
    _cfg_wr32((r0 + 0x390u), r1);
    _cfg_wr32((r0 + 0x398u), s[0]);
    _cfg_wr32((r0 + 0x394u), s[2]);
    s[1] = 0x41000000u;
    r0 = (r0) + (0x39cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d280, 76)
// 16 ARM instructions through pop {r4, pc}; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void func_0011d280() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe59f4034\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3500000\n"
        ".inst 0x059f002c\n"
        ".inst 0x0a000003\n"
        ".inst 0xef000023\n"
        ".inst 0xe59f1024\n"
        ".inst 0xe5911000\n"
        ".inst 0xe5841000\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a0100f\n"
        ".inst 0xe1b02fa0\n"
        ".inst 0x1b06908e\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8010\n"
        ".word 0x004656b0\n"
        ".word 0xe0a0cff8\n"
        ".word 0x0040b590\n"
    );
}

// DECOMP_FUNC(0x00356684, 76)
// 18 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00356684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00356684");
extern "C" u32 __h18_lift_00356684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = r2;
    r7 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0a046dau; }
    if (Z) { r1 = 0x3566acu; }
    if (Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = r7;
    r2 = r6;
    _cfg_wr32(sp, r0);
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_00356dfc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00123a58, 84)
// 16 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" __attribute__((naked)) void func_00123a58() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe59f4034\n"
        ".inst 0xe5941160\n"
        ".inst 0xe3510000\n"
        ".inst 0x159f002c\n"
        ".inst 0x112fff31\n"
        ".inst 0xe5940158\n"
        ".inst 0xe3a01105\n"
        ".inst 0xe2800001\n"
        ".inst 0xe0c12091\n"
        ".inst 0xe1a02ec1\n"
        ".inst 0xe0421fc1\n"
        ".inst 0xe0811f81\n"
        ".inst 0xe0800001\n"
        ".inst 0xe5840158\n"
        ".inst 0xe8bd8010\n"
        ".word 0x004c6290\n"
        ".word 0x00000401\n"
        ".word 0xea06404b\n"
        ".word 0xea06404a\n"
        ".word 0xea064049\n"
    );
}

// DECOMP_FUNC(0x001572f0, 88)
// 18 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void func_001572f0() {
    asm volatile(
        ".arm\n"
        ".inst 0xed9f1a10\n"
        ".inst 0xeddf0a10\n"
        ".inst 0xeeb40ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xceb00a41\n"
        ".inst 0xca000002\n"
        ".inst 0xeeb40ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x3eb00a60\n"
        ".inst 0xeddf0a09\n"
        ".inst 0xe59f1024\n"
        ".inst 0xee200a20\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xee100a10\n"
        ".inst 0xe2800fe2\n"
        ".inst 0xe0810100\n"
        ".inst 0xed900a00\n"
        ".inst 0xe12fff1e\n"
        ".word 0x40c00000\n"
        ".word 0xc2b4cccd\n"
        ".word 0x41200000\n"
        ".word 0x00411e78\n"
    );
}

// DECOMP_FUNC(0x001d24c8, 96)
// 18 ARM instructions through pop {r4, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_001d24c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d24c8");
extern "C" u32 __h18_lift_001d24c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x1b5054u;
    r1 = 0x20ec34u;
    r12 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1d2504u) + (0x14u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002df524, 96)
// 15 ARM instructions through pop {pc}; trailing data: 36 bytes.
extern "C" __attribute__((naked)) void engine_func_002df524() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004\n"
        ".inst 0xe24dd04c\n"
        ".inst 0xe1a03000\n"
        ".inst 0xe58d1000\n"
        ".inst 0xe1a02003\n"
        ".inst 0xe28f1020\n"
        ".inst 0xe28d0008\n"
        ".inst 0xfaff7cad\n"
        ".inst 0xe28d0008\n"
        ".inst 0xebfe123e\n"
        ".inst 0xe59f102c\n"
        ".inst 0xe5911004\n"
        ".inst 0xe58102b4\n"
        ".inst 0xe28dd04c\n"
        ".inst 0xe49df004\n"
        ".word 0x2f70616d\n"
        ".word 0x3330256d\n"
        ".word 0x61632f64\n"
        ".word 0x3330256d\n"
        ".word 0x30255f64\n"
        ".word 0x622e6432\n"
        ".word 0x6d616363\n"
        ".word 0x00000000\n"
        ".word 0x004474f0\n"
    );
}

// DECOMP_FUNC(0x00128034, 100)
// 21 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void func_00128034() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xee1d0f70\n"
        ".inst 0xe2802060\n"
        ".inst 0xe580205c\n"
        ".inst 0xe59f003c\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe1a04002\n"
        ".inst 0xe3500000\n"
        ".inst 0xe59f0030\n"
        ".inst 0xe5820004\n"
        ".inst 0xe59f002c\n"
        ".inst 0xe5820008\n"
        ".inst 0xe5821000\n"
        ".inst 0xe5c2100c\n"
        ".inst 0xe5821010\n"
        ".inst 0xe5821014\n"
        ".inst 0x03a00000\n"
        ".inst 0xe5821018\n"
        ".inst 0x1bff61ee\n"
        ".inst 0xe584001c\n"
        ".inst 0xe8bd8010\n"
        ".word 0x00000000\n"
        ".word 0x001005b4\n"
        ".word 0x00128094\n"
        ".word 0xeb06536a\n"
    );
}

// DECOMP_FUNC(0x0013a56c, 100)
// 12 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0013a56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a56c");
extern "C" u32 __h18_lift_0013a56c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013a598; }
    r1 = r4;
    _cfg_wr8((r5 + 0x2u), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4e6f64u;
    return __h18_call_001470e0(r0, r1, r2, r3);
L_0013a598:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109624, 108)
// 22 ARM instructions through pop {r4, r5, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00109624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00109624");
extern "C" u32 __h18_lift_00109624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = 0x4e3f4cu;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r4 = (~(0x0u));
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0x10u), r3);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x4u), r2);
    _cfg_wr32((r1 + 0x14u), r3);
    _cfg_wr32(r1, r12);
    r5 = 0x1181f4u;
    r1 = r0;
    r2 = r3;
    r0 = (0x109668u) + (0x1cu);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x8u), r3);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010deec, 112)
// 12 ARM instructions through pop {r3, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0010deec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxCommandList_func_0010deec");
extern "C" u32 __h18_lift_0010deec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x127u;
    r0 = (0x10def8u) + (0x28u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x10u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011d854, 112)
// 25 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void engine_func_0011d854() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0060\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe59f4054\n"
        ".inst 0xe5901004\n"
        ".inst 0xe3510000\n"
        ".inst 0xe5901000\n"
        ".inst 0x05801004\n"
        ".inst 0xe5941000\n"
        ".inst 0xe3510000\n"
        ".inst 0x159f0040\n"
        ".inst 0x1a000007\n"
        ".inst 0xe5900004\n"
        ".inst 0xe1a05000\n"
        ".inst 0xeb069680\n"
        ".inst 0xe1a02000\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb068f26\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a0100f\n"
        ".inst 0xe1b02fa0\n"
        ".inst 0x1b068f10\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
        ".word 0x004656b0\n"
        ".word 0x00465660\n"
        ".word 0xe0a0cff9\n"
    );
}

// DECOMP_FUNC(0x001eb428, 112)
// 22 ARM instructions through pop {pc}; trailing data: 24 bytes.
extern "C" __attribute__((naked)) void ui_func_001eb428() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe59f204c\n"
        ".inst 0xe59f0044\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe58d2000\n"
        ".inst 0xe58d1004\n"
        ".inst 0xe58d1008\n"
        ".inst 0xe5901000\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe1a02003\n"
        ".inst 0xe28f002c\n"
        ".inst 0xeb036946\n"
        ".inst 0xe59f0030\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe49de004\n"
        ".inst 0xe12fff10\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe49df004\n"
        ".word 0x004e3f64\n"
        ".word 0x00210640\n"
        ".word 0x72617453\n"
        ".word 0x6e654d74\n"
        ".word 0x00000075\n"
        ".word 0x00465108\n"
    );
}

// DECOMP_FUNC(0x002f5ec8, 112)
// 21 ARM instructions through pop {r4, r5, pc}; trailing data: 28 bytes.
extern "C" __attribute__((naked)) void engine_func_002f5ec8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe24dd044\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfe8421\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a04000\n"
        ".inst 0xebff3010\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000006\n"
        ".inst 0xe1a02005\n"
        ".inst 0xe28f1024\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xfaff223f\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xebff8947\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebfe6010\n"
        ".inst 0xe28dd044\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8030\n"
        ".word 0x74746162\n"
        ".word 0x652f656c\n"
        ".word 0x63656666\n"
        ".word 0x56452f74\n"
        ".word 0x3330255f\n"
        ".word 0x66652e64\n"
        ".word 0x00000074\n"
    );
}

// DECOMP_FUNC(0x00131128, 120)
// 29 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void engine_func_00131128() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a07000\n"
        ".inst 0xe5d00000\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000016\n"
        ".inst 0xe59f0058\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe0801290\n"
        ".inst 0xe1a08320\n"
        ".inst 0xe3580000\n"
        ".inst 0xda00000b\n"
        ".inst 0xe1b00004\n"
        ".inst 0xe2876010\n"
        ".inst 0x03a00000\n"
        ".inst 0x1b003dd5\n"
        ".inst 0xe2802058\n"
        ".inst 0xe2861004\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb06397e\n"
        ".inst 0xe2855001\n"
        ".inst 0xe1550008\n"
        ".inst 0xe2844060\n"
        ".inst 0xbafffff3\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5878020\n"
        ".inst 0xe5c70000\n"
        ".inst 0xe587801c\n"
        ".inst 0xe8bd81f0\n"
        ".word 0xaaaaaaab\n"
    );
}

// DECOMP_FUNC(0x001e257c, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001e257c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e257c");
extern "C" u32 __h18_lift_001e257c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e25a0; }
L_001e2590:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e2590; }
L_001e25a0:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e25c0; }
L_001e25b0:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001e25b0; }
L_001e25c0:;
    s[2] = 0x3f000000u;
    s[1] = 0x41b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e25f4, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_001e25f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e25f4");
extern "C" u32 __h18_lift_001e25f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e2618; }
L_001e2608:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e2608; }
L_001e2618:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e2638; }
L_001e2628:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001e2628; }
L_001e2638:;
    s[2] = 0x3f000000u;
    s[1] = 0x41340000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282588, 120)
// 25 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00282588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282588");
extern "C" u32 __h18_lift_00282588(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43b40000u;
    r1 = s[0];
    s[1] = 0x43b40000u;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_002825ac; }
L_0028259c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0028259c; }
L_002825ac:;
    s[2] = 0x0u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002825cc; }
L_002825bc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_002825bc; }
L_002825cc:;
    s[2] = 0x3f000000u;
    s[1] = 0x42b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00334064, 120)
// 25 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00334064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00334064");
extern "C" u32 __h18_lift_00334064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1fdu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = 0x1feu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = 0x1ffu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003340c4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r0 + 0x74u));
    r0 = (r0) + (r4);
    (void)_cfg_add_f(r0, 0x3e8u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xfffffc19u; }
    if (Z || (N != V)) { goto L_003340c0; }
    (void)_cfg_sub_f(r0, 0x3e8u, N, Z, C, V);
    if (N == V) { r0 = 0x3e7u; }
L_003340c0:;
    _cfg_wr16((r1 + 0x74u), r0);
L_003340c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c4c8, 124)
// 30 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void func_0011c4c8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3520000\n"
        ".inst 0xd12fff1e\n"
        ".inst 0xe92d0070\n"
        ".inst 0xe283c002\n"
        ".inst 0xe2830004\n"
        ".inst 0xed9f0a17\n"
        ".inst 0xe2814004\n"
        ".inst 0xe2815008\n"
        ".inst 0xe0d360f6\n"
        ".inst 0xe2522001\n"
        ".inst 0xee006a90\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xee600a80\n"
        ".inst 0xedc10a00\n"
        ".inst 0xe0dc60f6\n"
        ".inst 0xe281100c\n"
        ".inst 0xee006a90\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xee600a80\n"
        ".inst 0xedc40a00\n"
        ".inst 0xe0d060f6\n"
        ".inst 0xe284400c\n"
        ".inst 0xee006a90\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xee600a80\n"
        ".inst 0xedc50a00\n"
        ".inst 0xe285500c\n"
        ".inst 0x1affffeb\n"
        ".inst 0xe8bd0070\n"
        ".inst 0xe12fff1e\n"
        ".word 0x3b000000\n"
    );
}

// DECOMP_FUNC(0x0029c0fc, 124)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc");
extern "C" u32 __h18_lift_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_002544e4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + (r5 << 2u)));
    r0 = (r0 + (r5 << 2u));
    r2 = (~(r1));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (C && !Z) { r1 = (r1) + (r4); }
    if (!C || Z) { r1 = (~(0x0u)); }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    _cfg_wr32(r0, r1);
    if (Z) { goto L_0029c150; }
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (Z) { goto L_0029c15c; }
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z) { goto L_0029c168; }
    (void)_cfg_sub_f(r5, 0x26u, N, Z, C, V);
    if (!Z) { goto L_0029c174; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343c64(r0, r1, r2, r3);
L_0029c150:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343cac(r0, r1, r2, r3);
L_0029c15c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343dd8(r0, r1, r2, r3);
L_0029c168:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00343c3c(r0, r1, r2, r3);
L_0029c174:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b740c, 124)
// 27 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void ui_func_002b740c() {
    asm volatile(
        ".arm\n"
        ".inst 0xeef00ac0\n"
        ".inst 0xe59f0060\n"
        ".inst 0xee101a90\n"
        ".inst 0xe1510000\n"
        ".inst 0xad9f1a16\n"
        ".inst 0xba000003\n"
        ".inst 0xee700ac1\n"
        ".inst 0xee101a90\n"
        ".inst 0xe1510000\n"
        ".inst 0xaafffffb\n"
        ".inst 0xeebc1ae0\n"
        ".inst 0xeddf1a11\n"
        ".inst 0xe59f103c\n"
        ".inst 0xeeb40ae1\n"
        ".inst 0xee110a10\n"
        ".inst 0xe6ff0070\n"
        ".inst 0xee010a10\n"
        ".inst 0xe20000ff\n"
        ".inst 0xe0810200\n"
        ".inst 0xeeb81a41\n"
        ".inst 0xee700ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xed900a00\n"
        ".inst 0xed901a02\n"
        ".inst 0xee000a81\n"
        ".inst 0x3eb10a40\n"
        ".inst 0xe12fff1e\n"
        ".word 0x47800000\n"
        ".word 0x47800000\n"
        ".word 0x00407fc0\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x003954cc, 124)
// 27 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_003954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003954cc");
extern "C" u32 __h18_lift_003954cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x70u));
    s[0] = 0x0u;
    s[1] = 0xc3fa0000u;
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x70u), r1);
    r1 = (r0) + (0x74u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = 0x49f91cu;
    _cfg_wr32((r0 + 0x7cu), s[0]);
    r1 = _cfg_rd8((r1 + 0x348u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395534; }
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395534; }
    r1 = (r0) + (0x28u);
    s[2] = 0x3eaaaaabu;
    s[3] = _cfg_rd32((r0 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x60u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    return __h18_call_001e2878(r0, r1, r2, r3);
L_00395534:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00242130, 128)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void camp_func_00242130() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe2800010\n"
        ".inst 0xeb017447\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe2840010\n"
        ".inst 0xeb01743e\n"
        ".inst 0xe59432b0\n"
        ".inst 0xe0800005\n"
        ".inst 0xe0840100\n"
        ".inst 0xe3530000\n"
        ".inst 0xe5902074\n"
        ".inst 0x859412ac\n"
        ".inst 0xe3a00000\n"
        ".inst 0x9a00000e\n"
        ".inst 0xe080c080\n"
        ".inst 0xe081c28c\n"
        ".inst 0xe1dcc0b0\n"
        ".inst 0xe15c0002\n"
        ".inst 0x1a000006\n"
        ".inst 0xe0800080\n"
        ".inst 0xe3a02002\n"
        ".inst 0xe0820280\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xe0800001\n"
        ".inst 0xe59f1010\n"
        ".inst 0xea0173db\n"
        ".inst 0xe2800001\n"
        ".inst 0xe1530000\n"
        ".inst 0x8afffff0\n"
        ".inst 0xe8bd8070\n"
        ".word 0x323232ff\n"
    );
}

// DECOMP_FUNC(0x002562e4, 128)
// 30 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002562e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002562e4");
extern "C" u32 __h18_lift_002562e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r5 = (r0) + (0x600u);
    r1 = _cfg_rd16((r5 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00256358; }
    r3 = 0x3u;
    r2 = r4;
    r1 = (~(0x0u));
    r0 = __h18_call_001a7cac(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr16((r5 + 0x4u), r0);
    r0 = 0x2a5u;
    r1 = (r4) - (0x200u);
    r1 = _cfg_sub_f(r1, 0xa3u, N, Z, C, V);
    if (!Z) { goto L_0025633c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r1 = r2;
    r0 = (r0) - (0x43u);
    return __h18_call_002899c4(r0, r1, r2, r3);
L_0025633c:;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00256358; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x1u;
    r0 = 0x263u;
    r1 = r2;
    return __h18_call_002899c4(r0, r1, r2, r3);
L_00256358:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acbd8, 128)
// 28 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8");
extern "C" u32 __h18_lift_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x476634u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002acc40; }
    r0 = 0x476634u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002acc40; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_002acc40:;
    r0 = 0x4efd6cu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb270, 128)
// 28 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270");
extern "C" u32 __h18_lift_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x47235cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb2d8; }
    r0 = 0x47235cu;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb2d8; }
    r3 = 0x4ea470u;
    r1 = 0x0u;
    r0 = (r3) + (0x4u);
    r2 = (r3) + (0x8u);
    _cfg_wr8(r3, r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r3) + (0x10u);
    _cfg_wr32((r3 + 0xcu), r2);
    r2 = (r3) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = r3;
    _cfg_wr32((r3 + 0x18u), r2);
    r2 = 0x100000u;
    r1 = 0x1409d0u;
    r0 = r0;
    r0 = 0x47235cu;
    r0 = r0;
L_002bb2d8:;
    r0 = 0x4ea470u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019d84c, 132)
// 17 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 64 bytes.
extern "C" __attribute__((naked)) void btlAction_func_0019d84c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038\n"
        ".inst 0xe59f4038\n"
        ".inst 0xe5940004\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a00000a\n"
        ".inst 0xe59f102c\n"
        ".inst 0xe28f002c\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe3a01c01\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe59f304c\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xeb049cbe\n"
        ".inst 0xe5840004\n"
        ".inst 0xe8bd8038\n"
        ".word 0x00434278\n"
        ".word 0x00002f23\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x735c3638\n"
        ".word 0x34736464\n"
        ".word 0x6f72705c\n"
        ".word 0x6d617267\n"
        ".word 0x7461625c\n"
        ".word 0x5c656c74\n"
        ".word 0x416c7462\n"
        ".word 0x6f697463\n"
        ".word 0x70632e6e\n"
        ".word 0x00000070\n"
        ".word 0x00003c74\n"
    );
}

// DECOMP_FUNC(0x0020edb0, 132)
// 31 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0020edb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020edb0");
extern "C" u32 __h18_lift_0020edb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = 0x435d60u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0020ee28; }
    r2 = _cfg_rd32((r1 + 0x8u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x10000u, N, Z, C, V);
    _cfg_wr32((r1 + 0x8u), r2);
    if (C) { r2 = 0xffffu; }
    if (C) { _cfg_wr32((r1 + 0x8u), r2); }
    r2 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0020ee18; }
    r3 = (r0) + (0x4000u);
    r3 = (r3) + (0x4a0u);
    { u32 _a = r3; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) & (0x40000u);
    r3 = (r3) & (0x4u);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0020ee18; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r1;
    return __h18_call_00335b84(r0, r1, r2, r3);
L_0020ee18:;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = __h18_call_0022013c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
L_0020ee28:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210074, 132)
// 32 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void func_00210074() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe590002c\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe5901150\n"
        ".inst 0xe3510000\n"
        ".inst 0x0a000018\n"
        ".inst 0xe5901028\n"
        ".inst 0xe5900154\n"
        ".inst 0xe5913028\n"
        ".inst 0xe591101c\n"
        ".inst 0xe0202390\n"
        ".inst 0xe7914100\n"
        ".inst 0xe3540000\n"
        ".inst 0x0a000010\n"
        ".inst 0xe1b00004\n"
        ".inst 0x0ddf0a0f\n"
        ".inst 0x1dd00a12\n"
        ".inst 0xe2841044\n"
        ".inst 0xe5940050\n"
        ".inst 0xeeb40ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xceb00a60\n"
        ".inst 0xeeb01a40\n"
        ".inst 0xec910a02\n"
        ".inst 0xe594104c\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe5940038\n"
        ".inst 0xed840a0e\n"
        ".inst 0xe584003c\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5c40058\n"
        ".inst 0xe8bd8010\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x00231ec0, 132)
// 28 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" __attribute__((naked)) void ui_func_00231ec0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xeb024cd3\n"
        ".inst 0xed900a04\n"
        ".inst 0xedd01a01\n"
        ".inst 0xedd00a06\n"
        ".inst 0xed901a03\n"
        ".inst 0xee300a61\n"
        ".inst 0xed9f2a14\n"
        ".inst 0xee700ac1\n"
        ".inst 0xed9f1a11\n"
        ".inst 0xee601a00\n"
        ".inst 0xee411a01\n"
        ".inst 0xee401aa0\n"
        ".inst 0xeef12ae1\n"
        ".inst 0xee821a22\n"
        ".inst 0xee200a01\n"
        ".inst 0xee600a81\n"
        ".inst 0xeb0069c8\n"
        ".inst 0xed9f1a0a\n"
        ".inst 0xeddf1a0a\n"
        ".inst 0xe59f1028\n"
        ".inst 0xeef00a41\n"
        ".inst 0xee400a21\n"
        ".inst 0xeeb00a60\n"
        ".inst 0xee100a10\n"
        ".inst 0xe1500001\n"
        ".inst 0xce300a41\n"
        ".inst 0xe8bd8010\n"
        ".word 0x00000000\n"
        ".word 0x3f800000\n"
        ".word 0x43b40000\n"
        ".word 0x3fb40000\n"
        ".word 0x43b40000\n"
    );
}

// DECOMP_FUNC(0x002f52c4, 132)
// 30 ARM instructions through pop {r4, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002f52c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f52c4");
extern "C" u32 __h18_lift_002f52c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    r0 = 0xe7e3ffffu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { goto L_002f52f8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f530c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f5320; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = r1; }
    if (Z) { r0 = __h18_call_002e13e4(r0, r1, r2, r3); }
    goto L_002f5328;
L_002f52f8:;
    r1 = 0x4651e8u;
    r0 = 0xc8804464u;
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002f530c:;
    r0 = r1;
    r0 = __h18_call_002cbee0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f5328;
L_002f5320:;
    r0 = r1;
    r0 = __h18_call_0022033c(r0, r1, r2, r3);
L_002f5328:;
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017fae4, 136)
// 29 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0017fae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0017fae4");
extern "C" u32 __h18_lift_0017fae4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002ee514(r0, r1, r2, r3);
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    r2 = (r4) + (0x400u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r4) + (0x400u);
    _cfg_wr32((sp + 0x8u), s[0]);
    r3 = sp;
    r2 = (r2) + (0x114u);
    r1 = (r1) + (0x108u);
    r0 = r4;
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    s[3] = 0x3fd55555u;
    s[0] = _cfg_rd32((r0 + 0x120u));
    r1 = 0x1u;
    s[2] = 0x46c80000u;
    s[1] = 0x3dcccccdu;
    r0 = r4;
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00241d88(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00223fc4, 136)
// 34 ARM instructions through pop {r4, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void camp_func_00223fc4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xeb01f3f6\n"
        ".inst 0xe354000a\n"
        ".inst 0xe280001c\n"
        ".inst 0x379ff104\n"
        ".inst 0xea000018\n"
        ".inst 0x00224044\n"
        ".inst 0x00224044\n"
        ".inst 0x00224044\n"
        ".inst 0x00224044\n"
        ".inst 0x00224044\n"
        ".inst 0x00224044\n"
        ".inst 0x00224008\n"
        ".inst 0x00224018\n"
        ".inst 0x00224028\n"
        ".inst 0x00224038\n"
        ".inst 0xe5d00013\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a00000c\n"
        ".inst 0xea00000a\n"
        ".inst 0xe5d00014\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a000008\n"
        ".inst 0xea000006\n"
        ".inst 0xe5d00017\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a000004\n"
        ".inst 0xea000002\n"
        ".inst 0xe5d00016\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x0027e00c, 136)
// 34 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void script_vm_func_0027e00c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe3e08000\n"
        ".inst 0xe1a07005\n"
        ".inst 0xe0850105\n"
        ".inst 0xe0860180\n"
        ".inst 0xe2804e19\n"
        ".inst 0xe59001b0\n"
        ".inst 0xe5848004\n"
        ".inst 0xe5847024\n"
        ".inst 0xe5848008\n"
        ".inst 0xe3500000\n"
        ".inst 0xe584701c\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5901000\n"
        ".inst 0xe5911004\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe5847020\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000007\n"
        ".inst 0xe5901008\n"
        ".inst 0xe591100c\n"
        ".inst 0xe3510000\n"
        ".inst 0xabfb52a0\n"
        ".inst 0xe5940000\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00a687\n"
        ".inst 0xe5847000\n"
        ".inst 0xe2855001\n"
        ".inst 0xe3550032\n"
        ".inst 0xbaffffe3\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002a17fc, 136)
// 29 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" __attribute__((naked)) void func_002a17fc() {
    asm volatile(
        ".arm\n"
        ".inst 0xed9f1a1b\n"
        ".inst 0xeddf0a1b\n"
        ".inst 0xeeb40ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xceb00a41\n"
        ".inst 0xca000003\n"
        ".inst 0xeef01a60\n"
        ".inst 0xeeb40ae1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x3eb00a60\n"
        ".inst 0xeddf1a13\n"
        ".inst 0xed9f2a13\n"
        ".inst 0xe5d00000\n"
        ".inst 0xe59f1048\n"
        ".inst 0xee200a21\n"
        ".inst 0xe7910100\n"
        ".inst 0xee401a02\n"
        ".inst 0xeebd0ae1\n"
        ".inst 0xee101a10\n"
        ".inst 0xe0800101\n"
        ".inst 0xed900a00\n"
        ".inst 0xeeb40ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xceb00a41\n"
        ".inst 0xca000002\n"
        ".inst 0xeeb40ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x3eb00a60\n"
        ".inst 0xe12fff1e\n"
        ".word 0x40000000\n"
        ".word 0x00000000\n"
        ".word 0x3f000000\n"
        ".word 0x43800000\n"
        ".word 0x0047354c\n"
    );
}

// DECOMP_FUNC(0x003e0a18, 136)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void engine_func_003e0a18() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe24dd010\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a06001\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe58d000c\n"
        ".inst 0xe1a04002\n"
        ".inst 0xe3a01060\n"
        ".inst 0xe1a00006\n"
        ".inst 0xebfb903b\n"
        ".inst 0xe3a00012\n"
        ".inst 0xe3a01002\n"
        ".inst 0xe58d0008\n"
        ".inst 0xe58d1004\n"
        ".inst 0xe58d4000\n"
        ".inst 0xe5950000\n"
        ".inst 0xe28d300c\n"
        ".inst 0xe3a02060\n"
        ".inst 0xe1a01006\n"
        ".inst 0xe590c034\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe12fff3c\n"
        ".inst 0xe59f1020\n"
        ".inst 0xe1510b00\n"
        ".inst 0x0a000003\n"
        ".inst 0xe59d100c\n"
        ".inst 0xe3510000\n"
        ".inst 0x059f0010\n"
        ".inst 0x1affffff\n"
        ".inst 0xe28dd010\n"
        ".inst 0xe8bd8070\n"
        ".word 0xe0e10bfd\n"
        ".word 0xfdc00000\n"
        ".word 0xc8810bef\n"
    );
}

// DECOMP_FUNC(0x00230d24, 140)
// 35 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void shop_func_00230d24() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb02166e\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb01f643\n"
        ".inst 0xe2400002\n"
        ".inst 0xe3500007\n"
        ".inst 0x379ff100\n"
        ".inst 0xea000016\n"
        ".inst 0x00230d68\n"
        ".inst 0x00230d70\n"
        ".inst 0x00230d78\n"
        ".inst 0x00230d80\n"
        ".inst 0x00230d88\n"
        ".inst 0x00230d90\n"
        ".inst 0x00230d98\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xea00000a\n"
        ".inst 0xe1d400b2\n"
        ".inst 0xea000008\n"
        ".inst 0xe1d400b6\n"
        ".inst 0xea000006\n"
        ".inst 0xe1d400b8\n"
        ".inst 0xea000004\n"
        ".inst 0xe1d400ba\n"
        ".inst 0xea000002\n"
        ".inst 0xe1d400bc\n"
        ".inst 0xea000000\n"
        ".inst 0xe1d400b4\n"
        ".inst 0xe1550000\n"
        ".inst 0x03a00001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00297724, 140)
// 32 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void func_00297724() {
    asm volatile(
        ".arm\n"
        ".inst 0xe590101c\n"
        ".inst 0xe2802020\n"
        ".inst 0xed9f0a1c\n"
        ".inst 0xe2411001\n"
        ".inst 0xe580101c\n"
        ".inst 0xe7d12002\n"
        ".inst 0xe3520004\n"
        ".inst 0x379ff102\n"
        ".inst 0xe12fff1e\n"
        ".inst 0x00297758\n"
        ".inst 0x00297764\n"
        ".inst 0x00297770\n"
        ".inst 0x0029778c\n"
        ".inst 0xe0800101\n"
        ".inst 0xed900a0f\n"
        ".inst 0xea000007\n"
        ".inst 0xe0800101\n"
        ".inst 0xed900a0f\n"
        ".inst 0xe12fff1e\n"
        ".inst 0xe0800101\n"
        ".inst 0xe59f102c\n"
        ".inst 0xe590003c\n"
        ".inst 0xe7910100\n"
        ".inst 0xee000a10\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xe12fff1e\n"
        ".inst 0xe0800101\n"
        ".inst 0xe59f1014\n"
        ".inst 0xe590003c\n"
        ".inst 0xe0810100\n"
        ".inst 0xed900a00\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00000000\n"
        ".word 0x004c4744\n"
        ".word 0x004c4d44\n"
    );
}

// DECOMP_FUNC(0x00255108, 144)
// 36 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" u32 __h18_lift_00255108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255108");
extern "C" u32 __h18_lift_00255108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x2f00u);
    r5 = r0;
    r0 = _cfg_rd16s((r4 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0025512c; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00255198(r0, r1, r2, r3);
L_0025512c:;
    r0 = _cfg_rd16((r4 + 0x1eu));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    _cfg_wr16((r4 + 0x1eu), r0);
    if (N != V) { goto L_00255158; }
    r0 = r5;
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0025516c;
L_00255158:;
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x2f00u);
    r0 = _cfg_rd16s((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0025512c; }
L_0025516c:;
    r0 = _cfg_rd16s((r4 + 0x1eu));
    r1 = (r5) + (0x1f00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r5) + ((r0 << 1u)); }
    if (N == V) { r0 = (r0) + (0x2f00u); }
    if (N != V) { r2 = 0x0u; }
    if (N == V) { r0 = _cfg_rd16((r0 + 0x6u)); }
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { _cfg_wr16((r4 + 0x1eu), r2); }
    _cfg_wr16((r1 + 0xc8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026a96c, 144)
// 35 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void camp_func_0026a96c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe59f707c\n"
        ".inst 0xe5975004\n"
        ".inst 0xe0640184\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe0800100\n"
        ".inst 0xe0850100\n"
        ".inst 0xe2800034\n"
        ".inst 0xeb0151a6\n"
        ".inst 0xe0856104\n"
        ".inst 0xe5d60494\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000b\n"
        ".inst 0xe3500007\n"
        ".inst 0x13500009\n"
        ".inst 0x0b00f836\n"
        ".inst 0xe5d60494\n"
        ".inst 0xe3500008\n"
        ".inst 0x1a000003\n"
        ".inst 0xeb00f832\n"
        ".inst 0xe320f000\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00f82f\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00f82d\n"
        ".inst 0xe2844001\n"
        ".inst 0xe3540006\n"
        ".inst 0xbaffffe6\n"
        ".inst 0xe5970004\n"
        ".inst 0xe3a02003\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe280000c\n"
        ".inst 0xe8800006\n"
        ".inst 0xe8bd81f0\n"
        ".word 0x0043da28\n"
    );
}

// DECOMP_FUNC(0x0028dc54, 144)
// 27 ARM instructions through pop {r4, pc}; trailing data: 36 bytes.
extern "C" __attribute__((naked)) void camp_func_0028dc54() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe59f4060\n"
        ".inst 0xe1d400d1\n"
        ".inst 0xe3500000\n"
        ".inst 0xca000011\n"
        ".inst 0xe3a00012\n"
        ".inst 0xeb00dc6d\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe3a00012\n"
        ".inst 0xeb00df8e\n"
        ".inst 0xebfe4aff\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000002\n"
        ".inst 0xe28f0030\n"
        ".inst 0xeb00e065\n"
        ".inst 0xe5840008\n"
        ".inst 0xe594000c\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000002\n"
        ".inst 0xe28f0028\n"
        ".inst 0xeb00e05f\n"
        ".inst 0xe584000c\n"
        ".inst 0xe5d40001\n"
        ".inst 0xe2800001\n"
        ".inst 0xe5c40001\n"
        ".inst 0xe8bd8010\n"
        ".word 0x0043da28\n"
        ".word 0x706d6163\n"
        ".word 0x6d61632f\n"
        ".word 0x626d2e70\n"
        ".word 0x0000006d\n"
        ".word 0x706d6163\n"
        ".word 0x6d61632f\n"
        ".word 0x66622e70\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x002a7f04, 144)
// 32 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04");
extern "C" u32 __h18_lift_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x476638u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002a7f7c; }
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7f7c; }
    r0 = 0x4efd9cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476638u;
    r0 = r0;
L_002a7f7c:;
    r0 = 0x4efd9cu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ad5a0, 144)
// 32 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void script_vm_func_002ad5a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xeef00ac0\n"
        ".inst 0xe59f2074\n"
        ".inst 0xee103a90\n"
        ".inst 0xe1530002\n"
        ".inst 0xad9f1a1b\n"
        ".inst 0xba000003\n"
        ".inst 0xee700ac1\n"
        ".inst 0xee103a90\n"
        ".inst 0xe1530002\n"
        ".inst 0xaafffffb\n"
        ".inst 0xeebc1ae0\n"
        ".inst 0xeddf1a16\n"
        ".inst 0xe59f3050\n"
        ".inst 0xeeb40ae1\n"
        ".inst 0xee112a10\n"
        ".inst 0xe6ff2072\n"
        ".inst 0xee012a10\n"
        ".inst 0xe20220ff\n"
        ".inst 0xe0832202\n"
        ".inst 0xeeb81a41\n"
        ".inst 0xee700ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xed920a00\n"
        ".inst 0xed922a02\n"
        ".inst 0xed921a01\n"
        ".inst 0xedd21a03\n"
        ".inst 0xee000a82\n"
        ".inst 0xee001aa1\n"
        ".inst 0x3eb10a40\n"
        ".inst 0xed800a00\n"
        ".inst 0xed811a00\n"
        ".inst 0xe12fff1e\n"
        ".word 0x47800000\n"
        ".word 0x47800000\n"
        ".word 0x00407fc0\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x002adbe4, 144)
// 34 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" __attribute__((naked)) void ui_func_002adbe4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe3500000\n"
        ".inst 0xe59f5078\n"
        ".inst 0x13a06064\n"
        ".inst 0x03a06f5f\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe5d50000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000017\n"
        ".inst 0xe5d50001\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000007\n"
        ".inst 0xef000028\n"
        ".inst 0xe3100010\n"
        ".inst 0x0a000004\n"
        ".inst 0xe200000f\n"
        ".inst 0xe2801001\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb0063f7\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5950018\n"
        ".inst 0xe0800004\n"
        ".inst 0xe1a01800\n"
        ".inst 0xe1b01821\n"
        ".inst 0x0a000007\n"
        ".inst 0xe59fc020\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a03002\n"
        ".inst 0xe0840c91\n"
        ".inst 0xe0224c92\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xe0212391\n"
        ".inst 0xea003609\n"
        ".inst 0xe8bd8070\n"
        ".word 0x0044e650\n"
        ".word 0x000f4240\n"
    );
}

// DECOMP_FUNC(0x002ba948, 144)
// 34 ARM instructions through bx lr; trailing data: 8 bytes.
extern "C" __attribute__((naked)) void battle_func_002ba948() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500000\n"
        ".inst 0x012fff1e\n"
        ".inst 0xe92d00f0\n"
        ".inst 0xe59f1074\n"
        ".inst 0xe5914000\n"
        ".inst 0xe5941000\n"
        ".inst 0xe3510000\n"
        ".inst 0x159f6068\n"
        ".inst 0x13a02000\n"
        ".inst 0x0a000015\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe081c203\n"
        ".inst 0xe59c500c\n"
        ".inst 0xe1550000\n"
        ".inst 0x1a00000a\n"
        ".inst 0xe5945008\n"
        ".inst 0xe1550001\n"
        ".inst 0x1a000003\n"
        ".inst 0xe5965000\n"
        ".inst 0xe5957000\n"
        ".inst 0xe3877001\n"
        ".inst 0xe5857000\n"
        ".inst 0xe58c200c\n"
        ".inst 0xe58c2000\n"
        ".inst 0xe58c2004\n"
        ".inst 0xe58c2008\n"
        ".inst 0xe2833001\n"
        ".inst 0xe3530002\n"
        ".inst 0xbaffffed\n"
        ".inst 0xe5911024\n"
        ".inst 0xe3510000\n"
        ".inst 0x1affffe9\n"
        ".inst 0xe8bd00f0\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004652a8\n"
        ".word 0x004655c0\n"
    );
}

// DECOMP_FUNC(0x002bda1c, 144)
// 21 ARM instructions through pop {r4, pc}; trailing data: 60 bytes.
extern "C" __attribute__((naked)) void AsdText_func_002bda1c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a01089\n"
        ".inst 0xe28f0040\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe3a000b4\n"
        ".inst 0xebf99c2f\n"
        ".inst 0xe59f3060\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe3e01000\n"
        ".inst 0xe5803034\n"
        ".inst 0xe5c020ac\n"
        ".inst 0xe5801050\n"
        ".inst 0xe58020b0\n"
        ".inst 0xe580109c\n"
        ".inst 0xe59f1044\n"
        ".inst 0xe5911008\n"
        ".inst 0xe3c110ff\n"
        ".inst 0xe5801038\n"
        ".inst 0xe8bd8010\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x415c3638\n"
        ".word 0x44536473\n"
        ".word 0x6f535c4b\n"
        ".word 0x65637275\n"
        ".word 0x7866475c\n"
        ".word 0x7865545c\n"
        ".word 0x73415c74\n"
        ".word 0x78655464\n"
        ".word 0x70632e74\n"
        ".word 0x00000070\n"
        ".word 0x00000402\n"
        ".word 0x00464d48\n"
    );
}

// DECOMP_FUNC(0x0033f90c, 144)
// 20 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 64 bytes.
extern "C" __attribute__((naked)) void EventSaveData_func_0033f90c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8\n"
        ".inst 0xebfdb97f\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a05044\n"
        ".inst 0xe3a01079\n"
        ".inst 0xe28f0034\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe3a01c01\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe1a03005\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xebfe16ea\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe2841c01\n"
        ".inst 0xe1a02005\n"
        ".inst 0xebfe19a7\n"
        ".inst 0xe1a00006\n"
        ".inst 0xe8bd80f8\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x735c3638\n"
        ".word 0x34736464\n"
        ".word 0x6f72705c\n"
        ".word 0x6d617267\n"
        ".word 0x6d61675c\n"
        ".word 0x74616465\n"
        ".word 0x76655c61\n"
        ".word 0x5c746e65\n"
        ".word 0x6e657645\n"
        ".word 0x76615374\n"
        ".word 0x74614465\n"
        ".word 0x70632e61\n"
        ".word 0x00000070\n"
    );
}

// DECOMP_FUNC(0x00357b54, 144)
// 33 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void func_00357b54() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe24dd018\n"
        ".inst 0xe3530001\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe58d3010\n"
        ".inst 0xe28d3008\n"
        ".inst 0xe59d6028\n"
        ".inst 0xe8830006\n"
        ".inst 0xe28d5010\n"
        ".inst 0xe3a04008\n"
        ".inst 0xe1cd40f0\n"
        ".inst 0xe5901000\n"
        ".inst 0xe1a03006\n"
        ".inst 0xe5914014\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a0100c\n"
        ".inst 0xe12fff34\n"
        ".inst 0xe2101102\n"
        ".inst 0x4a000003\n"
        ".inst 0xe59d0010\n"
        ".inst 0xe3500000\n"
        ".inst 0x059f002c\n"
        ".inst 0x13a00000\n"
        ".inst 0xe28dd018\n"
        ".inst 0xe8bd8070\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe1a0100c\n"
        ".inst 0xe12fff34\n"
        ".inst 0xe2101102\n"
        ".inst 0x5afffff4\n"
        ".inst 0xe28dd018\n"
        ".inst 0xe8bd8070\n"
        ".word 0xc8810bea\n"
        ".word 0xe0e10bfd\n"
        ".word 0xc8810bef\n"
    );
}

// DECOMP_FUNC(0x003e616c, 144)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void engine_func_003e616c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe590000c\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5901000\n"
        ".inst 0xe591101c\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xe12fff11\n"
        ".inst 0xe59f0058\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3100001\n"
        ".inst 0x1a000011\n"
        ".inst 0xe59f0048\n"
        ".inst 0xfafb67cb\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe59f4038\n"
        ".inst 0xe59f5038\n"
        ".inst 0xebfb1a86\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebfb67ba\n"
        ".inst 0xed9f0a0a\n"
        ".inst 0xe59f0018\n"
        ".inst 0xed840a0c\n"
        ".inst 0xed840a0d\n"
        ".inst 0xed840a0e\n"
        ".inst 0xe584503c\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe59f0004\n"
        ".inst 0xe8bd8070\n"
        ".word 0x00476640\n"
        ".word 0x004efdf4\n"
        ".word 0x000007e1\n"
        ".word 0x3f800000\n"
    );
}

// DECOMP_FUNC(0x003e61fc, 144)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void engine_func_003e61fc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe590000c\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5901000\n"
        ".inst 0xe5911018\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xe12fff11\n"
        ".inst 0xe59f0058\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3100001\n"
        ".inst 0x1a000011\n"
        ".inst 0xe59f0048\n"
        ".inst 0xfafb67a7\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe59f4038\n"
        ".inst 0xe59f5038\n"
        ".inst 0xebfb1a62\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebfb6796\n"
        ".inst 0xed9f0a0a\n"
        ".inst 0xe59f0018\n"
        ".inst 0xed840a0c\n"
        ".inst 0xed840a0d\n"
        ".inst 0xed840a0e\n"
        ".inst 0xe584503c\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe59f0004\n"
        ".inst 0xe8bd8070\n"
        ".word 0x00476640\n"
        ".word 0x004efdf4\n"
        ".word 0x000007e1\n"
        ".word 0x3f800000\n"
    );
}

// DECOMP_FUNC(0x001a06d4, 148)
// 23 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_001a06d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecProcess_func_001a06d4");
extern "C" u32 __h18_lift_001a06d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (0x1a06e0u) + (0x54u);
    r1 = 0x281u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x460u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x460u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x43de68u;
    r1 = r5;
    _cfg_wr32(r0, r4);
    r0 = 0x14u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_003bc094(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x4u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00257bf0, 148)
// 35 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0");
extern "C" u32 __h18_lift_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dcf0u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x43dcf0u;
    if (!Z) { r2 = 0x0u; }
    if (Z) { r2 = 0x1u; }
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1000u);
    r0 = (r0) + (0x7f0u);
    _cfg_wr8(r0, r2);
    r0 = 0x17f0u;
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00257c4c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x1u;
    r2 = 0x0u;
    r1 = 0x12u;
    r0 = 0x3u;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_00257c4c:;
    r0 = 0x3u;
    r0 = __h18_call_0028df70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00257c78; }
    r1 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = 0x1u;
    r2 = 0xbu;
    r0 = r1;
    return __h18_call_002b8794(r0, r1, r2, r3);
L_00257c78:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00276718, 148)
// 33 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00276718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276718");
extern "C" u32 __h18_lift_00276718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x1b8u);
    r4 = r0;
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276788; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x15eu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00276784; }
    _cfg_wr16((sp + 0x4u), r0);
    r0 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x388u));
    r3 = 0x1b4u;
    r2 = _cfg_rd32(r0);
    r0 = 0x38e4b4u;
    r2 = _cfg_rd32((r2 + 0x384u));
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276790; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276790; }
L_00276784:;
    r0 = 0x0u;
L_00276788:;
    sp = (sp) + (0x1b8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00276790:;
    sp = (sp) + (0x1b8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00292eb0, 148)
// 36 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void script_vm_func_00292eb0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe59f6084\n"
        ".inst 0xe5d60000\n"
        ".inst 0xe2400001\n"
        ".inst 0xe6af0070\n"
        ".inst 0xe3500000\n"
        ".inst 0xe5c60000\n"
        ".inst 0xca00001a\n"
        ".inst 0xe5964004\n"
        ".inst 0xe2845c12\n"
        ".inst 0xe1d50ffc\n"
        ".inst 0xe3500000\n"
        ".inst 0x13a01001\n"
        ".inst 0x1b000b2c\n"
        ".inst 0xe1d50ffe\n"
        ".inst 0xe3a07000\n"
        ".inst 0xe3500000\n"
        ".inst 0xda000006\n"
        ".inst 0xe2845b07\n"
        ".inst 0xe2855f9d\n"
        ".inst 0xe5950000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb0008bd\n"
        ".inst 0xe5857000\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3a01000\n"
        ".inst 0xeb00c5a5\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00c50c\n"
        ".inst 0xe5867004\n"
        ".inst 0xe5c67000\n"
        ".inst 0xe8bd41f0\n"
        ".inst 0xea018d84\n"
        ".inst 0xe8bd81f0\n"
        ".word 0x0044e140\n"
    );
}

// DECOMP_FUNC(0x002bb8e4, 148)
// 36 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void engine_func_002bb8e4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe24dd010\n"
        ".inst 0xe1a07002\n"
        ".inst 0xe1a08001\n"
        ".inst 0xe1a00001\n"
        ".inst 0xebffe8cf\n"
        ".inst 0xe3500000\n"
        ".inst 0x059f0068\n"
        ".inst 0x0a000017\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe28d5004\n"
        ".inst 0xe1a00008\n"
        ".inst 0xe0d010b2\n"
        ".inst 0xe351003a\n"
        ".inst 0x1afffffc\n"
        ".inst 0xe3a01004\n"
        ".inst 0xe58d0008\n"
        ".inst 0xe58d1004\n"
        ".inst 0xfaffe8bd\n"
        ".inst 0xe2800001\n"
        ".inst 0xe1a02005\n"
        ".inst 0xe1a00080\n"
        ".inst 0xe58d000c\n"
        ".inst 0xe5940000\n"
        ".inst 0xe1a03007\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe590c000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe12fff3c\n"
        ".inst 0xe2001102\n"
        ".inst 0xe3510000\n"
        ".inst 0xa59d1000\n"
        ".inst 0xa5861000\n"
        ".inst 0xe28dd010\n"
        ".inst 0xe8bd81f0\n"
        ".word 0xc8804465\n"
    );
}

// DECOMP_FUNC(0x002bcd00, 148)
// 36 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002bcd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd00");
extern "C" u32 __h18_lift_002bcd00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3154u;
    r0 = 0x0u;
    r3 = r0;
    r12 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { return r0; }
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd32(r1);
L_002bcd20:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r12, r3, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002bcd7c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = r4;
    if (Z || (N != V)) { goto L_002bcd58; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x70u)); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r3, 1u)) >= 32u ? 31u : (_cfg_asr32(r3, 1u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002bcd58; }
L_002bcd48:;
    r1 = _cfg_rd32((r1 + 0x70u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x70u));
    if (!Z) { goto L_002bcd48; }
L_002bcd58:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bcd7c; }
    r1 = _cfg_rd32((r1 + 0x90u));
    r1 = (r1) & (0x2u);
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bcd7c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
L_002bcd7c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002bcd20; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035771c, 148)
// 34 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void func_0035771c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900008\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe3500000\n"
        ".inst 0xe59dc018\n"
        ".inst 0x159f0064\n"
        ".inst 0xe1a06002\n"
        ".inst 0x1a000010\n"
        ".inst 0xe1b00a05\n"
        ".inst 0x159f0058\n"
        ".inst 0x1a00000d\n"
        ".inst 0xe1b00a06\n"
        ".inst 0x159f0050\n"
        ".inst 0x1a00000a\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe58d0004\n"
        ".inst 0xe28d0004\n"
        ".inst 0xe58dc000\n"
        ".inst 0xebf81ff5\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0x1a000003\n"
        ".inst 0xe59d2004\n"
        ".inst 0xe5842014\n"
        ".inst 0xe2844008\n"
        ".inst 0xe8840060\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0x0a000002\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xeafdb732\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe8bd8070\n"
        ".word 0x08a01bf9\n"
        ".word 0xe0e01bf1\n"
        ".word 0xe0e01bf2\n"
    );
}

// DECOMP_FUNC(0x0015712c, 152)
// 31 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" __attribute__((naked)) void func_0015712c() {
    asm volatile(
        ".arm\n"
        ".inst 0xeddf0a1e\n"
        ".inst 0xed9f1a1e\n"
        ".inst 0xe59f106c\n"
        ".inst 0xeeb40ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0xceb00a60\n"
        ".inst 0xca000008\n"
        ".inst 0xeef00a40\n"
        ".inst 0xeef40ac1\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x3a000002\n"
        ".inst 0xee100a10\n"
        ".inst 0xe1500001\n"
        ".inst 0xaa000001\n"
        ".inst 0xe3a00050\n"
        ".inst 0xe12fff1e\n"
        ".inst 0xe59f1040\n"
        ".inst 0xee100a10\n"
        ".inst 0xe1510000\n"
        ".inst 0xd3a00dfa\n"
        ".inst 0xdafffff9\n"
        ".inst 0xe59f1038\n"
        ".inst 0xeddf0a0b\n"
        ".inst 0xed9f1a0b\n"
        ".inst 0xee300a60\n"
        ".inst 0xee200a01\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xee100a10\n"
        ".inst 0xe0810080\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe12fff1e\n"
        ".word 0x3e0ade7f\n"
        ".word 0x3f800000\n"
        ".word 0x00000000\n"
        ".word 0x3f666666\n"
        ".word 0x3e0ade7f\n"
        ".word 0x41efffff\n"
        ".word 0x00411a18\n"
    );
}

// DECOMP_FUNC(0x002ac4b8, 152)
// 38 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void func_002ac4b8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe3a01000\n"
        ".inst 0xebfa938e\n"
        ".inst 0xe1a07000\n"
        ".inst 0xe3a08000\n"
        ".inst 0xe5960004\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00001b\n"
        ".inst 0xe596500c\n"
        ".inst 0xe3570000\n"
        ".inst 0x15c58014\n"
        ".inst 0xe5d50014\n"
        ".inst 0xe3500000\n"
        ".inst 0x1285400c\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe595000c\n"
        ".inst 0xe1540000\n"
        ".inst 0x0a000007\n"
        ".inst 0xe5944004\n"
        ".inst 0xe5943010\n"
        ".inst 0xe3530000\n"
        ".inst 0x0afffff8\n"
        ".inst 0xe5942014\n"
        ".inst 0xe1c400d8\n"
        ".inst 0xe12fff33\n"
        ".inst 0xeafffff4\n"
        ".inst 0xe595100c\n"
        ".inst 0xe285200c\n"
        ".inst 0xe2850008\n"
        ".inst 0xeb000195\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe2860004\n"
        ".inst 0xeb002c8e\n"
        ".inst 0xe320f000\n"
        ".inst 0xe320f000\n"
        ".inst 0xeaffffe0\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002aefc8, 152)
// 32 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_002aefc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aefc8");
extern "C" u32 __h18_lift_002aefc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r4 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = s[0];
    s[18] = s[1];
    s[16] = 0x0u;
    r5 = r1;
    if (C) { goto L_002af03c; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002af03c; }
    r0 = 0x409430u;
    r1 = 0x464a70u;
    s[2] = s[16];
    s[1] = s[18];
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    r1 = _cfg_rd32((r1 + 0xcu));
    s[0] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = r5;
    s[6] = s[2];
    s[3] = s[2];
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[7] = 0x3f800000u;
    s[5] = 0x41500000u;
    s[4] = 0x41200000u;
    return __h18_call_002b2d6c(r0, r1, r2, r3);
L_002af03c:;
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022fd54, 156)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void shop_func_0022fd54() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900860\n"
        ".inst 0xe0801080\n"
        ".inst 0xe0610280\n"
        ".inst 0xe0840100\n"
        ".inst 0xe2805d22\n"
        ".inst 0xe2840b02\n"
        ".inst 0xe2800028\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a06000\n"
        ".inst 0xeb000358\n"
        ".inst 0xe594085c\n"
        ".inst 0xe5901000\n"
        ".inst 0xe591200c\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe12fff32\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb000e00\n"
        ".inst 0xe3a01002\n"
        ".inst 0xe2840fea\n"
        ".inst 0xeb000dca\n"
        ".inst 0xe3a01003\n"
        ".inst 0xe2840fea\n"
        ".inst 0xeb000dc7\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe1a00006\n"
        ".inst 0xe1d001d2\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000006\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb000deb\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb000dd5\n"
        ".inst 0xe3500000\n"
        ".inst 0x13a04001\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002a337c, 156)
// 35 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void func_002a337c() {
    asm volatile(
        ".arm\n"
        ".inst 0xee100a10\n"
        ".inst 0xe1a01080\n"
        ".inst 0xe1a01c21\n"
        ".inst 0xe241107f\n"
        ".inst 0xe3510017\n"
        ".inst 0xa12fff1e\n"
        ".inst 0xe3510000\n"
        ".inst 0xeddf0a1a\n"
        ".inst 0xed9f1a1a\n"
        ".inst 0xee700a20\n"
        ".inst 0xaa000008\n"
        ".inst 0xeeb41ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x2a000012\n"
        ".inst 0xe3500000\n"
        ".inst 0xa3a00000\n"
        ".inst 0xaa00000f\n"
        ".inst 0xe3500102\n"
        ".inst 0x159f0044\n"
        ".inst 0xea00000c\n"
        ".inst 0xe59f2040\n"
        ".inst 0xe1a02132\n"
        ".inst 0xe1100002\n"
        ".inst 0x012fff1e\n"
        ".inst 0xeeb41ae0\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x2a000005\n"
        ".inst 0xe3500000\n"
        ".inst 0xaa000002\n"
        ".inst 0xe3a03502\n"
        ".inst 0xe1a01133\n"
        ".inst 0xe0800001\n"
        ".inst 0xe1c00002\n"
        ".inst 0xee000a10\n"
        ".inst 0xe12fff1e\n"
        ".word 0x7149f2ca\n"
        ".word 0x00000000\n"
        ".word 0xbf800000\n"
        ".word 0x007fffff\n"
    );
}

// DECOMP_FUNC(0x002b288c, 156)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void engine_func_002b288c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1b02000\n"
        ".inst 0xe5910018\n"
        ".inst 0xe1a04001\n"
        ".inst 0x13540000\n"
        ".inst 0xe1a05000\n"
        ".inst 0x0a000017\n"
        ".inst 0xe5941014\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe191c000\n"
        ".inst 0x05823000\n"
        ".inst 0x05823004\n"
        ".inst 0x0a000007\n"
        ".inst 0xe3510000\n"
        ".inst 0x15810018\n"
        ".inst 0x05803014\n"
        ".inst 0x05820000\n"
        ".inst 0xe3500000\n"
        ".inst 0x15801014\n"
        ".inst 0x05813018\n"
        ".inst 0x05821004\n"
        ".inst 0xe5920000\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe5801000\n"
        ".inst 0xe5900018\n"
        ".inst 0xe2811001\n"
        ".inst 0xe3500000\n"
        ".inst 0x1afffffa\n"
        ".inst 0xe5821008\n"
        ".inst 0xe5941010\n"
        ".inst 0xe3510000\n"
        ".inst 0x15940008\n"
        ".inst 0x112fff31\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb00468f\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00105e9c, 160)
// 33 ARM instructions through pop {r4, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00105e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105e9c");
extern "C" u32 __h18_lift_00105e9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00105f1c; }
    r0 = 0x0u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000000u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000002u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    r0 = 0x3u;
    r0 = __h18_call_002c1fa4(r0, r1, r2, r3);
    r0 = 0x6000001u;
    r0 = __h18_call_002c1f44(r0, r1, r2, r3);
    s[0] = 0x43480000u;
    r0 = __h18_call_0010e580(r0, r1, r2, r3);
    s[0] = 0x44480000u;
    r0 = __h18_call_0010e8c4(r0, r1, r2, r3);
    s[0] = 0x437a0000u;
    r0 = __h18_call_0010ed98(r0, r1, r2, r3);
    r0 = 0x44e0b0u;
    r0 = _cfg_rd8((r0 + 0x1u));
    r0 = __h18_call_0011a244(r0, r1, r2, r3);
    r0 = 0x4c5404u;
    r1 = 0x80u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return __h18_call_002c583c(r0, r1, r2, r3);
L_00105f1c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015d44c, 160)
// 38 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 8 bytes.
extern "C" __attribute__((naked)) void engine_func_0015d44c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0\n"
        ".inst 0xe2806008\n"
        ".inst 0xe1a07000\n"
        ".inst 0xe24dd014\n"
        ".inst 0xe1a04002\n"
        ".inst 0xe1a05003\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb05998e\n"
        ".inst 0xe5970000\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe58d0008\n"
        ".inst 0xe28d1008\n"
        ".inst 0xe28d000c\n"
        ".inst 0xe1cd40f0\n"
        ".inst 0xeb059b9b\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0xe1a04000\n"
        ".inst 0x1b059ff3\n"
        ".inst 0xe59f0044\n"
        ".inst 0xe1500b04\n"
        ".inst 0x13a04001\n"
        ".inst 0x03a04000\n"
        ".inst 0x0a000008\n"
        ".inst 0xe5970000\n"
        ".inst 0xef000019\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0x1b059fea\n"
        ".inst 0xe59f0024\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe7d00007\n"
        ".inst 0xe2800001\n"
        ".inst 0xe7c10007\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb059952\n"
        ".inst 0xe28dd014\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd80f0\n"
        ".word 0xff800000\n"
        ".word 0x00001319\n"
    );
}

// DECOMP_FUNC(0x001dd038, 160)
// 35 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" __attribute__((naked)) void func_001dd038() {
    asm volatile(
        ".arm\n"
        ".inst 0xee10ca10\n"
        ".inst 0xed9f1a23\n"
        ".inst 0xe92d0030\n"
        ".inst 0xe35c05fe\n"
        ".inst 0xe59fc084\n"
        ".inst 0xbeb00a41\n"
        ".inst 0xeddf1a1c\n"
        ".inst 0xed9f2a1c\n"
        ".inst 0xe59c4000\n"
        ".inst 0xee10ca90\n"
        ".inst 0xed9f3a17\n"
        ".inst 0xe3a05001\n"
        ".inst 0xe35c05fe\n"
        ".inst 0xbef00a41\n"
        ".inst 0xeeb11a40\n"
        ".inst 0xee300a21\n"
        ".inst 0xe284cb03\n"
        ".inst 0xeef12a60\n"
        ".inst 0xee700a82\n"
        ".inst 0xed8c1aa6\n"
        ".inst 0xed8c0aa7\n"
        ".inst 0xed8c1aa8\n"
        ".inst 0xed8c0aa9\n"
        ".inst 0xedcc2aaa\n"
        ".inst 0xedcc2aab\n"
        ".inst 0xedcc0aac\n"
        ".inst 0xedcc0aad\n"
        ".inst 0xe5841ec0\n"
        ".inst 0xed8c3ab1\n"
        ".inst 0xe5c42ecc\n"
        ".inst 0xe5840ec8\n"
        ".inst 0xe5843e90\n"
        ".inst 0xe5c45e8d\n"
        ".inst 0xe8bd0030\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00000000\n"
        ".word 0x43c80000\n"
        ".word 0x43700000\n"
        ".word 0x3f800000\n"
        ".word 0x0043e278\n"
    );
}

// DECOMP_FUNC(0x002310d8, 160)
// 40 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void engine_func_002310d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe1d050b0\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb01f558\n"
        ".inst 0xe350000b\n"
        ".inst 0x379ff100\n"
        ".inst 0xea00001d\n"
        ".inst 0x00231170\n"
        ".inst 0x00231124\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x00231138\n"
        ".inst 0x0023114c\n"
        ".inst 0x00231160\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb020dc9\n"
        ".inst 0xe3500000\n"
        ".inst 0x15d0406f\n"
        ".inst 0xea00000d\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb020da2\n"
        ".inst 0xe3500000\n"
        ".inst 0x11d049b8\n"
        ".inst 0xea000008\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb00963e\n"
        ".inst 0xe3500000\n"
        ".inst 0x11d042b6\n"
        ".inst 0xea000003\n"
        ".inst 0xe1a00005\n"
        ".inst 0xebfff508\n"
        ".inst 0xe3500000\n"
        ".inst 0x11d042b8\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00240578, 160)
// 24 ARM instructions through pop {r4, pc}; trailing data: 64 bytes.
extern "C" __attribute__((naked)) void engine_func_00240578() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe24dd080\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a01080\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb021167\n"
        ".inst 0xe59430c0\n"
        ".inst 0xe3530000\n"
        ".inst 0xba000004\n"
        ".inst 0xe28f2034\n"
        ".inst 0xe3a01080\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xfa0047e2\n"
        ".inst 0xea000006\n"
        ".inst 0xe59430c4\n"
        ".inst 0xe3530000\n"
        ".inst 0xba000003\n"
        ".inst 0xe28f2034\n"
        ".inst 0xe3a01080\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xfa0047da\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xe28dd080\n"
        ".inst 0xe8bd8010\n"
        ".word 0x74746162\n"
        ".word 0x702f656c\n"
        ".word 0x615f736f\n"
        ".word 0x6e617272\n"
        ".word 0x302f6567\n"
        ".word 0x30255f30\n"
        ".word 0x652e6434\n"
        ".word 0x00677261\n"
        ".word 0x74746162\n"
        ".word 0x702f656c\n"
        ".word 0x615f736f\n"
        ".word 0x6e617272\n"
        ".word 0x302f6567\n"
        ".word 0x30255f31\n"
        ".word 0x652e6434\n"
        ".word 0x00677261\n"
    );
}

// DECOMP_FUNC(0x00250aac, 160)
// 33 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" __attribute__((naked)) void func_00250aac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe350000a\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe28f2074\n"
        ".inst 0xe92d0030\n"
        ".inst 0xba000013\n"
        ".inst 0xe59fc080\n"
        ".inst 0xe0cc409c\n"
        ".inst 0xe1a0414c\n"
        ".inst 0xe044cfcc\n"
        ".inst 0xe082408c\n"
        ".inst 0xe26cc000\n"
        ".inst 0xe5d45000\n"
        ".inst 0xe08cc10c\n"
        ".inst 0xe5c15000\n"
        ".inst 0xe5d44001\n"
        ".inst 0xe080008c\n"
        ".inst 0xe0820080\n"
        ".inst 0xe5c14001\n"
        ".inst 0xe5d02000\n"
        ".inst 0xe5c12002\n"
        ".inst 0xe5d00001\n"
        ".inst 0xe5c10003\n"
        ".inst 0xe5c13004\n"
        ".inst 0xe8bd0030\n"
        ".inst 0xe12fff1e\n"
        ".inst 0xe0820080\n"
        ".inst 0xe5d02000\n"
        ".inst 0xe5c12000\n"
        ".inst 0xe5d00001\n"
        ".inst 0xe5c10001\n"
        ".inst 0xe5c13002\n"
        ".inst 0xe8bd0030\n"
        ".inst 0xe12fff1e\n"
        ".word 0x50824f82\n"
        ".word 0x52825182\n"
        ".word 0x54825382\n"
        ".word 0x56825582\n"
        ".word 0x58825782\n"
        ".word 0x00000000\n"
        ".word 0x66666667\n"
    );
}

// DECOMP_FUNC(0x0027d77c, 160)
// 27 ARM instructions through pop {r4, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d77c");
extern "C" u32 __h18_lift_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x448c58u;
    sp = (sp) - (0x40u);
    r1 = 0x80u;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r3 = r0;
    _cfg_wr32((r4 + 0x8u), r1);
    if (N != V) { goto L_0027d7c0; }
    r2 = (r3) - (0x64u);
    r1 = (0x27d7a8u) + (0x44u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0027d7c0:;
    r2 = r3;
    r1 = (0x27d7ccu) + (0x38u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002acc98, 160)
// 40 ARM instructions through pop {r3, r4, r5, r6, r7, r8, sb, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void engine_func_002acc98() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f8\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a06000\n"
        ".inst 0xe1a08001\n"
        ".inst 0xe5900000\n"
        ".inst 0xe1a04006\n"
        ".inst 0xe5900018\n"
        ".inst 0xe3500000\n"
        ".inst 0xc3a09000\n"
        ".inst 0xc1a07002\n"
        ".inst 0xda00001a\n"
        ".inst 0xe5950000\n"
        ".inst 0xe5b0101c\n"
        ".inst 0xe3510000\n"
        ".inst 0x10800001\n"
        ".inst 0x01a00009\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe0800204\n"
        ".inst 0xe5b01028\n"
        ".inst 0xe3510000\n"
        ".inst 0x01a00009\n"
        ".inst 0x10800001\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe5900008\n"
        ".inst 0xe1a0300d\n"
        ".inst 0xe1a01008\n"
        ".inst 0xe3500007\n"
        ".inst 0xe1a02007\n"
        ".inst 0x01a00003\n"
        ".inst 0x13a00000\n"
        ".inst 0x0bfa118d\n"
        ".inst 0xe1866000\n"
        ".inst 0xe5950000\n"
        ".inst 0xe2844001\n"
        ".inst 0xe5900018\n"
        ".inst 0xe1500004\n"
        ".inst 0xcaffffe4\n"
        ".inst 0xe1a00006\n"
        ".inst 0xe8bd83f8\n"
    );
}

// DECOMP_FUNC(0x002bc014, 160)
// 36 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002bc014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc014");
extern "C" u32 __h18_lift_002bc014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x476638u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bc090; }
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bc090; }
    r0 = 0x4efd9cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476638u;
    r0 = r0;
L_002bc090:;
    r1 = 0x4efd9cu;
    r0 = r4;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299410, 164)
// 40 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void engine_func_00299410() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0\n"
        ".inst 0xe1a08000\n"
        ".inst 0xe1a07001\n"
        ".inst 0xe59f008c\n"
        ".inst 0xe5906000\n"
        ".inst 0xeb007ef7\n"
        ".inst 0xeb007ef6\n"
        ".inst 0xeb007ef5\n"
        ".inst 0xe2860c0e\n"
        ".inst 0xe3e09000\n"
        ".inst 0xe1c090b2\n"
        ".inst 0xe1c090b4\n"
        ".inst 0xe1c090b6\n"
        ".inst 0xe1c090b8\n"
        ".inst 0xe1c090ba\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe1a00008\n"
        ".inst 0xeb001122\n"
        ".inst 0xe3500000\n"
        ".inst 0xda00000c\n"
        ".inst 0xe0860084\n"
        ".inst 0xe2805c0e\n"
        ".inst 0xe1d500fc\n"
        ".inst 0xe3500000\n"
        ".inst 0xba000001\n"
        ".inst 0xeb007ee3\n"
        ".inst 0xe1c590bc\n"
        ".inst 0xe2844001\n"
        ".inst 0xe1a00008\n"
        ".inst 0xeb001116\n"
        ".inst 0xe1500004\n"
        ".inst 0xe320f000\n"
        ".inst 0xcafffff2\n"
        ".inst 0xe3570000\n"
        ".inst 0x1a000003\n"
        ".inst 0xeb007ed9\n"
        ".inst 0xe8bd47f0\n"
        ".inst 0xe320f000\n"
        ".inst 0xea007ed6\n"
        ".inst 0xe8bd87f0\n"
        ".word 0x0043da90\n"
    );
}

// DECOMP_FUNC(0x002fdf00, 164)
// 26 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_002fdf00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_002fdf00");
extern "C" u32 __h18_lift_002fdf00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r1;
    r1 = 0x478000u;
    r2 = (r0) + ((r0 << 3u));
    r0 = (r2) + ((r0 << 5u));
    r5 = (r1) + ((r0 << 3u));
    if (Z || (N != V)) { goto L_002fdf60; }
    r1 = 0xbdu;
    r0 = (0x2fdf2cu) + (0x40u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = 0x348u;
    r1 = 0x100u;
    r6 = (r4) * (r0);
    r2 = 0x0u;
    r0 = r1;
    r3 = r6;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    _cfg_wr32((r5 + 0x24u), r0);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_002fdf60:;
    _cfg_wr32((r5 + 0x20u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00309db8, 164)
// 26 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 60 bytes.
extern "C" __attribute__((naked)) void CampCecDraw_func_00309db8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038\n"
        ".inst 0xe3a01038\n"
        ".inst 0xe28f0058\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe3a01c01\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe3a03010\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xebfeeb67\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfecf0a\n"
        ".inst 0xe5840000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfecf07\n"
        ".inst 0xe5840004\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfecf04\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe5841008\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe5c4200c\n"
        ".inst 0xe8bd8038\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x735c3638\n"
        ".word 0x34736464\n"
        ".word 0x6f72705c\n"
        ".word 0x6d617267\n"
        ".word 0x6d61635c\n"
        ".word 0x61435c70\n"
        ".word 0x6543706d\n"
        ".word 0x61435c63\n"
        ".word 0x6543706d\n"
        ".word 0x61724463\n"
        ".word 0x70632e77\n"
        ".word 0x00000070\n"
    );
}

// DECOMP_FUNC(0x0031bc38, 164)
// 26 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_0031bc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EffectSave_func_0031bc38");
extern "C" u32 __h18_lift_0031bc38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r1;
    r1 = 0x478000u;
    r2 = (r0) + ((r0 << 3u));
    r0 = (r2) + ((r0 << 5u));
    r5 = (r1) + ((r0 << 3u));
    if (Z || (N != V)) { goto L_0031bc98; }
    r1 = 0xd5u;
    r0 = (0x31bc64u) + (0x40u);
    r0 = r0;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = (r4) + ((r4 << 2u));
    r1 = 0x100u;
    r6 = (((r0 << 2u)) >= 32u ? 0u : ((r6) << (((r0 << 2u)) & 31u)));
    r3 = r6;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    _cfg_wr32((r5 + 0x13cu), r0);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_0031bc98:;
    _cfg_wr32((r5 + 0x28u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011a244, 168)
// 37 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011a244");
extern "C" u32 __h18_lift_0011a244(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x4e26ecu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011a2d0; }
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (C && !Z) { r1 = 0x40u; }
    _cfg_wr8((r5 + 0xa49u), r0);
    if (C && !Z) { _cfg_wr8((r5 + 0xa49u), r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[16] = 0x0u; }
    if (Z) { goto L_0011a2a4; }
    r0 = _cfg_rd8((r5 + 0xa49u));
    s[3] = 0x42800000u;
    s[0] = 0x3f800000u;
    s[1] = r0;
    s[2] = 0x3c810204u;
    s[16] = s[0];
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = s[0]; }
L_0011a2a4:;
    r4 = 0x0u;
L_0011a2a8:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x87cu));
    s[0] = s[16];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_002bcd94(r0, r1, r2, r3); }
    r0 = (r4) + (0x1u);
    r4 = (r0) & (0xffu);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_0011a2a8; }
L_0011a2d0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024bc58, 168)
// 41 ARM instructions through bx lr; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bc58");
extern "C" u32 __h18_lift_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r2 = _cfg_rd32(r0);
    r4 = 0x4e494246u;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0024bcf4; }
    r3 = (r0) + (0xcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    r2 = 0x0u;
    if (!Z) { (void)_cfg_sub_f(r12, r1, N, Z, C, V); }
    if (!C || Z) { goto L_0024bcf0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_0024bcd4; }
    r3 = (r3) - (0x4u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r2 = _cfg_rd32((r3 + 0x4u)); r3 = (r3 + 0x4u); }
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u))); _cfg_logic_f(r1, N, Z);
    r12 = 0x0u;
    if (Z) { goto L_0024bcd0; }
L_0024bcb4:;
    r5 = (r3) + (0x4u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x8u);
    r2 = (r2) + (r5);
    r12 = (r12) + (r6);
    if (!Z) { goto L_0024bcb4; }
L_0024bcd0:;
    r2 = (r2) + (r12);
L_0024bcd4:;
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0024bcec; }
    r3 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r1 = 0x0u; }
L_0024bcec:;
    r2 = (r2) + (r1);
L_0024bcf0:;
    r0 = (r0) + (r2);
L_0024bcf4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002637b4, 168)
// 42 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void ui_func_002637b4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a06000\n"
        ".inst 0xe5905004\n"
        ".inst 0xe3550000\n"
        ".inst 0x0a000009\n"
        ".inst 0xe5950000\n"
        ".inst 0xe5901000\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe5950004\n"
        ".inst 0xe5901000\n"
        ".inst 0xe591200c\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe12fff32\n"
        ".inst 0xe5846004\n"
        ".inst 0xe5945008\n"
        ".inst 0xe3550000\n"
        ".inst 0x0a000009\n"
        ".inst 0xe5950000\n"
        ".inst 0xe5901000\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe5950004\n"
        ".inst 0xe5901000\n"
        ".inst 0xe591200c\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe12fff32\n"
        ".inst 0xe5846008\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3500000\n"
        ".inst 0xe58d0000\n"
        ".inst 0x11a0000d\n"
        ".inst 0x1b010217\n"
        ".inst 0xe5940014\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb0182c5\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb0182c2\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd80f8\n"
    );
}

// DECOMP_FUNC(0x00291a5c, 168)
// 41 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void script_vm_func_00291a5c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe59f6098\n"
        ".inst 0xe5d60000\n"
        ".inst 0xe2400001\n"
        ".inst 0xe6af0070\n"
        ".inst 0xe3500000\n"
        ".inst 0xe5c60000\n"
        ".inst 0xca00001f\n"
        ".inst 0xe5965004\n"
        ".inst 0xe5950558\n"
        ".inst 0xeb005831\n"
        ".inst 0xe3a07000\n"
        ".inst 0xe5857558\n"
        ".inst 0xe5950010\n"
        ".inst 0xe3500003\n"
        ".inst 0x13a04000\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe0640184\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe0800100\n"
        ".inst 0xe0850100\n"
        ".inst 0xe2800034\n"
        ".inst 0xeb00b55d\n"
        ".inst 0xe0850104\n"
        ".inst 0xe5d00494\n"
        ".inst 0xe3500000\n"
        ".inst 0x1b005bf0\n"
        ".inst 0xe2844001\n"
        ".inst 0xe3540006\n"
        ".inst 0xbafffff2\n"
        ".inst 0xe5950560\n"
        ".inst 0xeb00569f\n"
        ".inst 0xe5950000\n"
        ".inst 0xe3a01000\n"
        ".inst 0xeb00cab3\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00ca1a\n"
        ".inst 0xe5867004\n"
        ".inst 0xe5c67000\n"
        ".inst 0xe8bd81f0\n"
        ".word 0x0043da28\n"
    );
}

// DECOMP_FUNC(0x002ad630, 168)
// 38 ARM instructions through pop {r4, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad630");
extern "C" u32 __h18_lift_002ad630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471b78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002ad6c0; }
    r0 = 0x471b78u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ad6c0; }
    r0 = 0x4e8518u;
    r1 = 0x0u;
    r2 = r1;
    r3 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr8((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr8((r0 + 0x1cu), r3);
    r1 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x34u), r2);
    r3 = (~(0x0u));
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0x44u), r2);
    _cfg_wr32((r0 + 0x48u), r2);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr8((r0 + 0xcu), r2);
    _cfg_wr8((r0 + 0xeu), r2);
    _cfg_wr8((r0 + 0x8u), r2);
    _cfg_wr8((r0 + 0x30u), r2);
    r2 = 0x100000u;
    r1 = 0x14fbe8u;
    r0 = r0;
    r0 = 0x471b78u;
    r0 = r0;
L_002ad6c0:;
    r0 = 0x4e8518u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b6ecc, 168)
// 36 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 24 bytes.
extern "C" __attribute__((naked)) void func_002b6ecc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe1a07001\n"
        ".inst 0xe1a05002\n"
        ".inst 0xe1a06003\n"
        ".inst 0xe3a04000\n"
        ".inst 0xebffde4b\n"
        ".inst 0xe5d00023\n"
        ".inst 0xe3500006\n"
        ".inst 0x379ff100\n"
        ".inst 0xea000010\n"
        ".inst 0x002b6f10\n"
        ".inst 0x002b6f18\n"
        ".inst 0x002b6f20\n"
        ".inst 0x002b6f28\n"
        ".inst 0x002b6f30\n"
        ".inst 0x002b6f38\n"
        ".inst 0xe59f4044\n"
        ".inst 0xea000008\n"
        ".inst 0xe59f4040\n"
        ".inst 0xea000006\n"
        ".inst 0xe59f403c\n"
        ".inst 0xea000004\n"
        ".inst 0xe59f4038\n"
        ".inst 0xea000002\n"
        ".inst 0xe59f4034\n"
        ".inst 0xea000000\n"
        ".inst 0xe59f4030\n"
        ".inst 0xe1a03007\n"
        ".inst 0xe3a01013\n"
        ".inst 0xe1a02004\n"
        ".inst 0xe3a00002\n"
        ".inst 0xe88d0060\n"
        ".inst 0xebffdf4a\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe8bd80f0\n"
        ".word 0x00000411\n"
        ".word 0x00000412\n"
        ".word 0x00000413\n"
        ".word 0x00000414\n"
        ".word 0x00000415\n"
        ".word 0x00000416\n"
    );
}

// DECOMP_FUNC(0x002bd688, 168)
// 41 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void engine_func_002bd688() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe5912000\n"
        ".inst 0xe59f0090\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe5921000\n"
        ".inst 0xe3510292\n"
        ".inst 0x0a00000f\n"
        ".inst 0xca000004\n"
        ".inst 0xe3510222\n"
        ".inst 0x0a000014\n"
        ".inst 0xe3510242\n"
        ".inst 0x1a000019\n"
        ".inst 0xea00000d\n"
        ".inst 0xe2411010\n"
        ".inst 0xe2511212\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3510010\n"
        ".inst 0x1a000013\n"
        ".inst 0xea00000f\n"
        ".inst 0xe5901000\n"
        ".inst 0xe1a00002\n"
        ".inst 0xe12fff31\n"
        ".inst 0xea00000e\n"
        ".inst 0xe5901004\n"
        ".inst 0xe1a00002\n"
        ".inst 0xe12fff31\n"
        ".inst 0xea00000a\n"
        ".inst 0xe5901008\n"
        ".inst 0xe1a00002\n"
        ".inst 0xe12fff31\n"
        ".inst 0xea000006\n"
        ".inst 0xe590100c\n"
        ".inst 0xe1a00002\n"
        ".inst 0xe12fff31\n"
        ".inst 0xea000002\n"
        ".inst 0xe5901010\n"
        ".inst 0xe1a00002\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8010\n"
        ".word 0x0044e8b0\n"
    );
}

// DECOMP_FUNC(0x002fc16c, 168)
// 30 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 48 bytes.
extern "C" u32 __h18_lift_002fc16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fc16c");
extern "C" u32 __h18_lift_002fc16c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r7 = 0x4640e8u;
    sp = (sp) - (0x104u);
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x4d96f0u; }
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_002fc1dc; }
L_002fc18c:;
    r2 = (r4) + (0x1u);
    r1 = (0x2fc198u) + (0x54u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_0028cabc(r0, r1, r2, r3);
    _cfg_wr32((r6 + (r4 << 2u)), r0);
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x16u, N, Z, C, V);
    if (N != V) { goto L_002fc18c; }
    r0 = 0x1u;
    _cfg_wr8(r7, r0);
L_002fc1dc:;
    sp = (sp) + (0x104u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a4dc, 172)
// 40 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" __attribute__((naked)) void battle_func_0010a4dc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59fc098\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe3a02080\n"
        ".inst 0xe24c1004\n"
        ".inst 0xe92d0030\n"
        ".inst 0xe2404040\n"
        ".inst 0xe240303f\n"
        ".inst 0xe1a04804\n"
        ".inst 0xe5a14004\n"
        ".inst 0xe1a03803\n"
        ".inst 0xe2522001\n"
        ".inst 0xe2800002\n"
        ".inst 0xe5a13004\n"
        ".inst 0x1afffff6\n"
        ".inst 0xe59f1064\n"
        ".inst 0xeddf0a19\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe3a03c01\n"
        ".inst 0xee002a10\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xee200a20\n"
        ".inst 0xee100a10\n"
        ".inst 0xe3d04102\n"
        ".inst 0x01a00fa0\n"
        ".inst 0x01a00b80\n"
        ".inst 0x0a000007\n"
        ".inst 0xe1a05080\n"
        ".inst 0xe1a04480\n"
        ".inst 0xe1a05c25\n"
        ".inst 0xe1a00fa0\n"
        ".inst 0xe79c5105\n"
        ".inst 0xe1a04824\n"
        ".inst 0xe1840b80\n"
        ".inst 0xe1800005\n"
        ".inst 0xe2533001\n"
        ".inst 0xe2822001\n"
        ".inst 0xe4810004\n"
        ".inst 0x1affffeb\n"
        ".inst 0xe8bd0030\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e31a0\n"
        ".word 0x004e35a0\n"
        ".word 0x3b808081\n"
    );
}

// DECOMP_FUNC(0x00158e9c, 172)
// 39 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" __attribute__((naked)) void func_00158e9c() {
    asm volatile(
        ".arm\n"
        ".inst 0xed9f0a25\n"
        ".inst 0xedd00a00\n"
        ".inst 0xeef40a40\n"
        ".inst 0xeef1fa10\n"
        ".inst 0x0a000020\n"
        ".inst 0xe5901010\n"
        ".inst 0xe5902008\n"
        ".inst 0xe1520001\n"
        ".inst 0x8a00001c\n"
        ".inst 0xed900a05\n"
        ".inst 0xed9f1a1c\n"
        ".inst 0xe59f2070\n"
        ".inst 0xee200a01\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xee101a10\n"
        ".inst 0xe3510020\n"
        ".inst 0xb19210d1\n"
        ".inst 0xba00000a\n"
        ".inst 0xe3510040\n"
        ".inst 0xb2611040\n"
        ".inst 0xb19210d1\n"
        ".inst 0xba000006\n"
        ".inst 0xe3510060\n"
        ".inst 0xb0811002\n"
        ".inst 0xb5511040\n"
        ".inst 0xa2611080\n"
        ".inst 0xa7d21001\n"
        ".inst 0xe2611000\n"
        ".inst 0xe6af1071\n"
        ".inst 0xee001a10\n"
        ".inst 0xed9f1a0a\n"
        ".inst 0xe5d0000c\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xee200a01\n"
        ".inst 0xee010a10\n"
        ".inst 0xee200a80\n"
        ".inst 0xeef80a41\n"
        ".inst 0xee200a80\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00000000\n"
        ".word 0x43000000\n"
        ".word 0x0041499c\n"
        ".word 0x3c010204\n"
    );
}

// DECOMP_FUNC(0x0021ec00, 172)
// 42 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0021ec00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021ec00");
extern "C" u32 __h18_lift_0021ec00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r7 = 0x435d48u;
    r5 = r0;
    r4 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec80; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec34; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_0021ec34:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec48; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r6);
L_0021ec48:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec5c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
L_0021ec5c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021ec70; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r6);
L_0021ec70:;
    _cfg_wr32(r4, r6);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r7, r6);
L_0021ec80:;
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0021eca4; }
    r0 = _cfg_rd32((r5 + 0x50u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
L_0021eca4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00266704, 172)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void script_vm_func_00266704() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3100001\n"
        ".inst 0x1a000024\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe1c50ab0\n"
        ".inst 0xebffa3f5\n"
        ".inst 0xe2506000\n"
        ".inst 0xe3a04000\n"
        ".inst 0xda000014\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebffa3fe\n"
        ".inst 0xe1d010d0\n"
        ".inst 0xe3710001\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe5952004\n"
        ".inst 0xe1510002\n"
        ".inst 0x1a000009\n"
        ".inst 0xe1d000d1\n"
        ".inst 0xe5951008\n"
        ".inst 0xe1500001\n"
        ".inst 0x1a000005\n"
        ".inst 0xe1d50ab0\n"
        ".inst 0xe0850080\n"
        ".inst 0xe1c04ab2\n"
        ".inst 0xe1d50ab0\n"
        ".inst 0xe2800001\n"
        ".inst 0xe1c50ab0\n"
        ".inst 0xe2844001\n"
        ".inst 0xe1540006\n"
        ".inst 0xbaffffea\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb04c163\n"
        ".inst 0xe2844001\n"
        ".inst 0xe3540004\n"
        ".inst 0xbafffff9\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xea04c049\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00220184, 176)
// 44 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 0 bytes.
extern "C" __attribute__((naked)) void engine_func_00220184() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900000\n"
        ".inst 0xe1a05002\n"
        ".inst 0xe1a02001\n"
        ".inst 0xe1a06003\n"
        ".inst 0xe5901018\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe12fff31\n"
        ".inst 0xeb028d57\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe5940000\n"
        ".inst 0xe1a03006\n"
        ".inst 0xe1a02005\n"
        ".inst 0xe28d1004\n"
        ".inst 0xe590c034\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe12fff3c\n"
        ".inst 0xe1a05000\n"
        ".inst 0xeb028d4c\n"
        ".inst 0xe2150102\n"
        ".inst 0x5a00000c\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3d01001\n"
        ".inst 0x0a000006\n"
        ".inst 0xe3100001\n"
        ".inst 0x1b027312\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3c00001\n"
        ".inst 0xeb026479\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5840008\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe1a04000\n"
        ".inst 0xeb028d3a\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00227220, 176)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void script_vm_func_00227220() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe2804a03\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe1c453ba\n"
        ".inst 0xe1c453bc\n"
        ".inst 0xe1c453be\n"
        ".inst 0xe5c45040\n"
        ".inst 0xe5c45041\n"
        ".inst 0xe1c454b6\n"
        ".inst 0xe2801a03\n"
        ".inst 0xe1c454b2\n"
        ".inst 0xe1c454b4\n"
        ".inst 0xed9f0a1d\n"
        ".inst 0xe2811060\n"
        ".inst 0xe5845050\n"
        ".inst 0xe2800a03\n"
        ".inst 0xe5845054\n"
        ".inst 0xed810a01\n"
        ".inst 0xe2800068\n"
        ".inst 0xed810a00\n"
        ".inst 0xed800a01\n"
        ".inst 0xed800a00\n"
        ".inst 0xe5940028\n"
        ".inst 0xe3c00a07\n"
        ".inst 0xe5840028\n"
        ".inst 0xe594004c\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5901000\n"
        ".inst 0xe5911004\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe584504c\n"
        ".inst 0xe5940058\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb009b17\n"
        ".inst 0xe5845058\n"
        ".inst 0xe594005c\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb009b12\n"
        ".inst 0xe584505c\n"
        ".inst 0xe8bd8070\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x0025722c, 176)
// 31 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 52 bytes.
extern "C" __attribute__((naked)) void effP2A_func_0025722c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe5904000\n"
        ".inst 0xe3a01018\n"
        ".inst 0xe5940010\n"
        ".inst 0xe2800001\n"
        ".inst 0xe5840010\n"
        ".inst 0xe5940008\n"
        ".inst 0xe0800100\n"
        ".inst 0xe0815100\n"
        ".inst 0xe3a01096\n"
        ".inst 0xe28f0048\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe3a06001\n"
        ".inst 0xe3a00010\n"
        ".inst 0xe88d0041\n"
        ".inst 0xe1a03005\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe3a01c01\n"
        ".inst 0xe3a00801\n"
        ".inst 0xeb01b088\n"
        ".inst 0xe2801018\n"
        ".inst 0xe5801010\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe5804000\n"
        ".inst 0xebfdebc1\n"
        ".inst 0xe1c561b4\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
        ".word 0x535c3a63\n"
        ".word 0x5c34544d\n"
        ".word 0x36445258\n"
        ".word 0x415c3638\n"
        ".word 0x44536473\n"
        ".word 0x6f535c4b\n"
        ".word 0x65637275\n"
        ".word 0x7866475c\n"
        ".word 0x6666455c\n"
        ".word 0x5c746365\n"
        ".word 0x50666665\n"
        ".word 0x632e4132\n"
        ".word 0x00007070\n"
    );
}

// DECOMP_FUNC(0x0026d810, 176)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810");
extern "C" u32 __h18_lift_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d8b8; }
    r0 = _cfg_rd8((r5 + 0x66cu));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0026d87c; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0026d87c; }
L_0026d840:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x7u;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0026d840; }
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = (r0) + (0xc8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_0026d87c:;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0026d8a0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0029ccf8(r0, r1, r2, r3); }
L_0026d8a0:;
    r0 = 0x1u;
    r0 = __h18_call_0026d8c0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    r0 = 0x15u;
    return __h18_call_002935ec(r0, r1, r2, r3);
L_0026d8b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a80e0, 176)
// 42 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" __attribute__((naked)) void camp_func_002a80e0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe24dd018\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe59f7094\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d760d0\n"
        ".inst 0xe3560000\n"
        ".inst 0x13a08000\n"
        ".inst 0x15c75000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe3a00003\n"
        ".inst 0xeb0064f4\n"
        ".inst 0xe1a00008\n"
        ".inst 0xeb0064e7\n"
        ".inst 0xe28d8008\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe28d300c\n"
        ".inst 0xe1a01002\n"
        ".inst 0xe58d5004\n"
        ".inst 0xe58d8000\n"
        ".inst 0xebfa9f33\n"
        ".inst 0xe1dd20dc\n"
        ".inst 0xe1dd10d8\n"
        ".inst 0xe0000002\n"
        ".inst 0xe1100001\n"
        ".inst 0x0a000006\n"
        ".inst 0xe3560000\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5c70000\n"
        ".inst 0xe28dd018\n"
        ".inst 0xe8bd41f0\n"
        ".inst 0xea006364\n"
        ".inst 0xe59f001c\n"
        ".inst 0xe3a01000\n"
        ".inst 0xeb004cc6\n"
        ".inst 0xe320f000\n"
        ".inst 0xe320f000\n"
        ".inst 0xeaffffe6\n"
        ".inst 0xe28dd018\n"
        ".inst 0xe8bd81f0\n"
        ".word 0x0044e3b0\n"
        ".word 0x00989680\n"
    );
}

// DECOMP_FUNC(0x002aca14, 176)
// 43 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void func_002aca14() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe1a08000\n"
        ".inst 0xe59d0020\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe1a07003\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00001a\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a00000d\n"
        ".inst 0xe3500002\n"
        ".inst 0x159f0078\n"
        ".inst 0x1a00001b\n"
        ".inst 0xe5980000\n"
        ".inst 0xe3c01001\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xebffef95\n"
        ".inst 0xe2101102\n"
        ".inst 0x4a000008\n"
        ".inst 0xe59d4004\n"
        ".inst 0xe59d5000\n"
        ".inst 0xe5884010\n"
        ".inst 0xe588500c\n"
        ".inst 0xea000006\n"
        ".inst 0xe1c800d4\n"
        ".inst 0xe0966000\n"
        ".inst 0xe0a17003\n"
        ".inst 0xea000006\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe588100c\n"
        ".inst 0xe5881010\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0x1a000007\n"
        ".inst 0xe0966005\n"
        ".inst 0xe0a77004\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe1a02006\n"
        ".inst 0xe1a03007\n"
        ".inst 0xe1a00008\n"
        ".inst 0xe8bd41f0\n"
        ".inst 0xeafa6667\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe8bd81f0\n"
        ".word 0xe0e046bd\n"
    );
}

// DECOMP_FUNC(0x002bb360, 176)
// 39 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360");
extern "C" u32 __h18_lift_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x47236cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002bb3f4; }
    r0 = 0x47236cu;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb3f4; }
    r0 = 0x4ea6d0u;
    r1 = 0x144294u;
    r3 = 0x3u;
    r2 = 0xcu;
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r3 = 0x0u;
    r12 = r0;
    _cfg_wr32((r0 + 0x24u), r3);
    _cfg_wr8((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    r0 = (r0 + 0x2cu);
    r0 = (r0) + (0x4u);
    r4 = (~(0x0u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r12 + 0x3cu), r3);
    _cfg_wr16((r12 + 0x40u), r3);
    _cfg_wr32((r12 + 0x44u), r3);
    _cfg_wr16((r12 + 0x48u), r3);
    _cfg_wr32((r12 + 0x4cu), r3);
    r2 = (r12) + (0x50u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r12 + 0x64u), r3);
    _cfg_wr32((r12 + 0x68u), r3);
    r2 = 0x100000u;
    r1 = 0x140190u;
    r0 = r12;
    r0 = r0;
    r0 = 0x47236cu;
    r0 = r0;
L_002bb3f4:;
    r0 = 0x4ea6d0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001df5d4, 180)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" __attribute__((naked)) void camp_func_001df5d4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe59f0090\n"
        ".inst 0xed2d8b02\n"
        ".inst 0xe5904000\n"
        ".inst 0xe3540000\n"
        ".inst 0x0a00001e\n"
        ".inst 0xe59f0080\n"
        ".inst 0xed9f8a20\n"
        ".inst 0xeeb00a48\n"
        ".inst 0xe7900004\n"
        ".inst 0xeb00c28b\n"
        ".inst 0xe59f0074\n"
        ".inst 0xeeb00a48\n"
        ".inst 0xe7900004\n"
        ".inst 0xeb00c287\n"
        ".inst 0xe59f0068\n"
        ".inst 0xeeb01a48\n"
        ".inst 0xe7900004\n"
        ".inst 0xe5905004\n"
        ".inst 0xe2851044\n"
        ".inst 0xe5950050\n"
        ".inst 0xec910a02\n"
        ".inst 0xe595104c\n"
        ".inst 0xe12fff31\n"
        ".inst 0xe5950038\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe3a02e1e\n"
        ".inst 0xe585003c\n"
        ".inst 0xe59f0038\n"
        ".inst 0xed850a0e\n"
        ".inst 0xe5c51058\n"
        ".inst 0xe7802004\n"
        ".inst 0xe2844b25\n"
        ".inst 0xe2844f76\n"
        ".inst 0xe5940000\n"
        ".inst 0xe2800001\n"
        ".inst 0xe5840000\n"
        ".inst 0xecbd8b02\n"
        ".inst 0xe8bd8070\n"
        ".word 0x0043dd68\n"
        ".word 0x000095c8\n"
        ".word 0x43f00000\n"
        ".word 0x000095cc\n"
        ".word 0x000095d0\n"
        ".word 0x000095dc\n"
    );
}

// DECOMP_FUNC(0x0020eb58, 180)
// 45 ARM instructions through bx lr; trailing data: 0 bytes.
extern "C" u32 __h18_lift_0020eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020eb58");
extern "C" u32 __h18_lift_0020eb58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x432fe0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020eb78; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_0020eb78:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0020ee34, 180)
// 44 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" __attribute__((naked)) void engine_func_0020ee34() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xeb02c722\n"
        ".inst 0xe59f60a0\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe5964000\n"
        ".inst 0xe3540000\n"
        ".inst 0x0a00001a\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000013\n"
        ".inst 0xe59022a8\n"
        ".inst 0xe5961000\n"
        ".inst 0xe3520000\n"
        ".inst 0x059022a4\n"
        ".inst 0x159032a4\n"
        ".inst 0x05812000\n"
        ".inst 0x158232a4\n"
        ".inst 0xe59022a4\n"
        ".inst 0xe3520000\n"
        ".inst 0x059022a8\n"
        ".inst 0x159032a8\n"
        ".inst 0x05812004\n"
        ".inst 0x158232a8\n"
        ".inst 0xe5912008\n"
        ".inst 0xe2422001\n"
        ".inst 0xe5812008\n"
        ".inst 0xeb02d52f\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3500000\n"
        ".inst 0x1affffeb\n"
        ".inst 0xe5960000\n"
        ".inst 0xeb02d52a\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5860000\n"
        ".inst 0xe595004c\n"
        ".inst 0xeb02c155\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe595004c\n"
        ".inst 0xe8bd4070\n"
        ".inst 0xe3a01000\n"
        ".inst 0xea02d5b5\n"
        ".inst 0xe8bd8070\n"
        ".word 0x00435d78\n"
    );
}

// DECOMP_FUNC(0x0025036c, 180)
// 31 ARM instructions through pop {r4, r5, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0025036c");
extern "C" u32 __h18_lift_0025036c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    r1 = 0xdb3u;
    sp = (sp) - (0xcu);
    r0 = (0x250384u) + (0x68u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x38u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = 0x8u;
    r4 = r0;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x8u);
    r3 = 0x9u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = (r4) + (0x1cu);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = r5;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
