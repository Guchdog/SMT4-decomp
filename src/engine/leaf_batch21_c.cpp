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

extern "C" u32 __h18_call_00238990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238990"); // 0x00238990
extern "C" u32 __h18_call_002a337c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a337c"); // 0x002a337c
extern "C" u32 __h18_call_0036b5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036b5b0"); // 0x0036b5b0
extern "C" u32 __h18_call_0036840c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036840c"); // 0x0036840c
extern "C" u32 __h18_call_002c5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e10"); // 0x002c5e10
extern "C" u32 __h18_call_00232ab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232ab4"); // 0x00232ab4
extern "C" u32 __h18_call_00232a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232a54"); // 0x00232a54


extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_00379b08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379b08"); // 0x00379b08
extern "C" u32 __h18_call_00379c08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379c08"); // 0x00379c08


extern "C" u32 __h18_call_00238308(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238308"); // 0x00238308
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44


extern "C" u32 __h18_call_002a7060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7060"); // 0x002a7060
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a8d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a8d68"); // 0x002a8d68
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0


extern "C" u32 __h18_call_003816e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("qcUtility_func_003816e4"); // 0x003816e4


extern "C" u32 __h18_call_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858"); // 0x00123858
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002bad44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bad44"); // 0x002bad44
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_00353d10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353d10"); // 0x00353d10
extern "C" u32 __h18_call_00355f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00355f14"); // 0x00355f14
extern "C" u32 __h18_call_00377dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00377dac"); // 0x00377dac


extern "C" u32 __h18_call_00152434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152434"); // 0x00152434
extern "C" u32 __h18_call_00231178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231178"); // 0x00231178
extern "C" u32 __h18_call_00234840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00234840"); // 0x00234840
extern "C" u32 __h18_call_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348a0"); // 0x002348a0
extern "C" u32 __h18_call_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348e0"); // 0x002348e0
extern "C" u32 __h18_call_00235dbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235dbc"); // 0x00235dbc
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8


extern "C" u32 __h18_call_001390c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001390c0"); // 0x001390c0
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_00351eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351eb0"); // 0x00351eb0
extern "C" u32 __h18_call_00377638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377638"); // 0x00377638


extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_00238d84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238d84"); // 0x00238d84
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_00355fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00355fc0"); // 0x00355fc0
extern "C" u32 __h18_call_0035c754(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c754"); // 0x0035c754
extern "C" u32 __h18_call_0035ec28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ec28"); // 0x0035ec28
extern "C" u32 __h18_call_003e743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e743c"); // 0x003e743c
extern "C" u32 __h18_call_003fc9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fc9a4"); // 0x003fc9a4



extern "C" u32 __h18_call_001404ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001404ac"); // 0x001404ac
extern "C" u32 __h18_call_001500a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001500a0"); // 0x001500a0
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00152434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152434"); // 0x00152434
extern "C" u32 __h18_call_001ad328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad328"); // 0x001ad328
extern "C" u32 __h18_call_0022df64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022df64"); // 0x0022df64
extern "C" u32 __h18_call_00230f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230f98"); // 0x00230f98
extern "C" u32 __h18_call_00231060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231060"); // 0x00231060
extern "C" u32 __h18_call_002310d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002310d8"); // 0x002310d8
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002315c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002315c8"); // 0x002315c8
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_0023282c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023282c"); // 0x0023282c
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00234840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00234840"); // 0x00234840
extern "C" u32 __h18_call_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348a0"); // 0x002348a0
extern "C" u32 __h18_call_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348e0"); // 0x002348e0
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4
extern "C" u32 __h18_call_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00235e08"); // 0x00235e08
extern "C" u32 __h18_call_00236710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236710"); // 0x00236710
extern "C" u32 __h18_call_00236834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236834"); // 0x00236834
extern "C" u32 __h18_call_0023780c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023780c"); // 0x0023780c
extern "C" u32 __h18_call_00237a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237a5c"); // 0x00237a5c
extern "C" u32 __h18_call_00237c14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c14"); // 0x00237c14
extern "C" u32 __h18_call_00237c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c2c"); // 0x00237c2c
extern "C" u32 __h18_call_00237e94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237e94"); // 0x00237e94
extern "C" u32 __h18_call_00237efc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237efc"); // 0x00237efc
extern "C" u32 __h18_call_00237f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f34"); // 0x00237f34
extern "C" u32 __h18_call_00237f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f9c"); // 0x00237f9c
extern "C" u32 __h18_call_0023833c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023833c"); // 0x0023833c
extern "C" u32 __h18_call_00239bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239bfc"); // 0x00239bfc
extern "C" u32 __h18_call_002466dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002466dc"); // 0x002466dc
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_0024c740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c740"); // 0x0024c740
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026b7cc"); // 0x0026b7cc
extern "C" u32 __h18_call_0027de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de00"); // 0x0027de00
extern "C" u32 __h18_call_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00285f14"); // 0x00285f14
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ccb0"); // 0x0028ccb0
extern "C" u32 __h18_call_0028fde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028fde0"); // 0x0028fde0
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
extern "C" u32 __h18_call_002958bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958bc"); // 0x002958bc
extern "C" u32 __h18_call_00295ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00295ea8"); // 0x00295ea8
extern "C" u32 __h18_call_00297178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297178"); // 0x00297178
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c468"); // 0x0029c468
extern "C" u32 __h18_call_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c49c"); // 0x0029c49c
extern "C" u32 __h18_call_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c"); // 0x0029c68c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a17e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a17e4"); // 0x002a17e4
extern "C" u32 __h18_call_002a308c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a308c"); // 0x002a308c
extern "C" u32 __h18_call_002a30a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a30a8"); // 0x002a30a8
extern "C" u32 __h18_call_002a31a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a31a8"); // 0x002a31a8
extern "C" u32 __h18_call_002a32bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a32bc"); // 0x002a32bc
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002ac614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac614"); // 0x002ac614
extern "C" u32 __h18_call_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac6d0"); // 0x002ac6d0
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b5820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5820"); // 0x002b5820
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002e3118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e3118"); // 0x002e3118
extern "C" u32 __h18_call_00362934(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00362934"); // 0x00362934
extern "C" u32 __h18_call_00362e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00362e38"); // 0x00362e38
extern "C" u32 __h18_call_00363e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00363e78"); // 0x00363e78
extern "C" u32 __h18_call_003655ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003655ec"); // 0x003655ec
extern "C" u32 __h18_call_00367b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00367b24"); // 0x00367b24
extern "C" u32 __h18_call_00370890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00370890"); // 0x00370890
extern "C" u32 __h18_call_003723f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003723f0"); // 0x003723f0
extern "C" u32 __h18_call_003726b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003726b4"); // 0x003726b4
extern "C" u32 __h18_call_00375d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375d28"); // 0x00375d28
extern "C" u32 __h18_call_00376130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376130"); // 0x00376130
extern "C" u32 __h18_call_00376280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376280"); // 0x00376280
extern "C" u32 __h18_call_0037c9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c9e4"); // 0x0037c9e4
extern "C" u32 __h18_call_00380348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00380348"); // 0x00380348
extern "C" u32 __h18_call_003816e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("qcUtility_func_003816e4"); // 0x003816e4
extern "C" u32 __h18_call_0038bd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocFileContent_func_0038bd00"); // 0x0038bd00
extern "C" u32 __h18_call_003ad900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003ad900"); // 0x003ad900
extern "C" u32 __h18_call_003f74fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f74fc"); // 0x003f74fc
extern "C" u32 __h18_call_003f77ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f77ac"); // 0x003f77ac
extern "C" u32 __h18_call_003f794c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f794c"); // 0x003f794c
extern "C" u32 __h18_call_003f821c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003f821c"); // 0x003f821c


extern "C" u32 camp_func_002b9220(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9220
extern "C" u32 engine_func_002b5124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5124
extern "C" u32 engine_func_002b5148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5148
extern "C" u32 engine_func_002b777c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b777c
extern "C" u32 engine_func_002bb218(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb218
extern "C" u32 engine_func_0035a01c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0035a01c
extern "C" u32 func_0013c0f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013c0f0
extern "C" u32 func_0014ffb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014ffb8
extern "C" u32 func_002a17e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a17e4
extern "C" u32 func_002ac4b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac4b8
extern "C" u32 func_002bb170(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb170
extern "C" u32 func_00379660(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00379660
extern "C" u32 func_0037e940(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e940
extern "C" u32 func_0039c798(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039c798
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 ui_func_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bef7c


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c


extern "C" void AsdSequence_func_002c59b8();
extern "C" void aocFileContent_func_0038bd00();
extern "C" void battle_func_00123858();
extern "C" void battle_func_002ad6d8();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002c00b4();
extern "C" void battle_func_00362934();
extern "C" void battle_func_00362e38();
extern "C" void battle_func_00363e78();
extern "C" void battle_func_00367b24();
extern "C" void battle_func_003723f0();
extern "C" void battle_func_003f821c();
extern "C" void camp_func_00152434();
extern "C" void camp_func_002315c8();
extern "C" void camp_func_0023282c();
extern "C" void camp_func_00234840();
extern "C" void camp_func_002348a0();
extern "C" void camp_func_002348e0();
extern "C" void camp_func_00249a44();
extern "C" void camp_func_002883bc();
extern "C" void camp_func_0028ccb0();
extern "C" void camp_func_00290c38();
extern "C" void camp_func_0029c0fc();
extern "C" void camp_func_0029c468();
extern "C" void camp_func_0029c49c();
extern "C" void camp_func_0029c68c();
extern "C" void camp_func_0029d100();
extern "C" void camp_func_002a0f68();
extern "C" void* camp_func_002bdac0(void* object, u32 mode, u32 selector);
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_003ad900();
extern "C" void engine_func_001390c0();
extern "C" void engine_func_001404ac();
extern "C" void engine_func_00152298();
extern "C" void engine_func_002310d8();
extern "C" void engine_func_00235e08();
extern "C" void engine_func_002a1578();
extern "C" void engine_func_002a308c();
extern "C" void engine_func_002a30a8();
extern "C" void engine_func_002a31a8();
extern "C" void engine_func_002a32bc();
extern "C" void engine_func_002a7d80();
extern "C" void engine_func_002a7e08();
extern "C" void engine_func_002ac614();
extern "C" void engine_func_002ac6d0();
extern "C" void engine_func_002b5820();
extern "C" void engine_func_002b93f0();
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex);
extern "C" void engine_func_002bab5c();
extern "C" void engine_func_002bad80();
extern "C" void engine_func_002bb09c();
extern "C" void engine_func_002bd630();
extern "C" void engine_func_002bf774();
extern "C" void engine_func_002bf85c();
extern "C" void engine_func_002bf86c();
extern "C" void engine_func_002c31e8();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c3b48();
extern "C" void engine_func_002c583c();
extern "C" void engine_func_00353d10();
extern "C" void engine_func_003655ec();
extern "C" void engine_func_0036b5b0();
extern "C" void engine_func_00377dac();
extern "C" void engine_func_0037c9e4();
extern "C" void engine_func_003e743c();
extern "C" void func_001500a0();
extern "C" void func_001ad328();
extern "C" void func_00231060();
extern "C" void func_00231d4c();
extern "C" void func_00232a54();
extern "C" void func_00232ab4();
extern "C" void func_00235dbc();
extern "C" void func_00236710();
extern "C" void func_00236834();
extern "C" void func_0023780c();
extern "C" void func_00237a5c();
extern "C" void func_00237c14();
extern "C" void func_00237c2c();
extern "C" void func_00237e94();
extern "C" void func_00237efc();
extern "C" void func_00237f34();
extern "C" void func_00237f9c();
extern "C" void func_00238308();
extern "C" void func_0023833c();
extern "C" void func_00238990();
extern "C" void func_00238c44();
extern "C" void func_00238d84();
extern "C" void func_00239bfc();
extern "C" void func_0024c740();
extern "C" void func_00250614();
extern "C" void func_002a337c();
extern "C" void func_002a7060();
extern "C" void func_002a7094();
extern "C" void func_002bad44();
extern "C" void func_002e3118();
extern "C" void func_00351eb0();
extern "C" void func_00355f14();
extern "C" void func_00355fc0();
extern "C" void func_0035c754();
extern "C" void func_0035ec28();
extern "C" void func_0036840c();
extern "C" void func_00370890();
extern "C" void func_003726b4();
extern "C" void func_00375d28();
extern "C" void func_00376130();
extern "C" void func_00376280();
extern "C" void func_00377638();
extern "C" void func_00379b08();
extern "C" void func_00379c08();
extern "C" void func_003f74fc();
extern "C" void func_003f77ac();
extern "C" void func_003f794c();
extern "C" void func_003fc9a4();
extern "C" void qcUtility_func_003816e4();
extern "C" void script_vm_func_0022df64();
extern "C" void script_vm_func_0027de00();
extern "C" void script_vm_func_00285f14();
extern "C" void script_vm_func_002958bc();
extern "C" void script_vm_func_002990bc();
extern "C" void script_vm_func_0029c768();
extern "C" void script_vm_func_002a0f88();
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002c5e10();
extern "C" void shop_func_00230f98();
extern "C" void shop_func_002313d4();
extern "C" void shop_func_002329dc();
extern "C" void shop_func_002337a0();
extern "C" void shop_func_002356d4();
extern "C" void shop_func_002466dc();
extern "C" void shop_func_0028fde0();
extern "C" void shop_func_00295ea8();
extern "C" void shop_func_00297178();
extern "C" void shop_func_002ae64c();
extern "C" void shop_func_002bef70();
extern "C" void ui_func_00231178();
extern "C" void ui_func_0026b7cc();
extern "C" void ui_func_0029eb14();
extern "C" void ui_func_002a8d68();
extern "C" void ui_func_002b6a98();
extern "C" void ui_func_002bf9f0();
extern "C" void ui_func_00380348();

// DECOMP_FUNC(0x00356e7c, 84)
extern "C" u32 __h18_lift_00356e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356e7c");
extern "C" u32 __h18_lift_00356e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x8u);
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r0;
    r0 = _cfg_rd32(r0);
    r5 = r2;
    r4 = r3;
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_00355fc0(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356ecc; }
    r3 = (r6) + (0x4u);
    _cfg_wr32((r6 + 0x10u), r4);
    _cfg_wr32((r6 + 0xcu), r5);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_sub_f(r5, r3, N, Z, C, V);
    { u32 _sa = (r4), _sb = (r12), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r3 = static_cast<u32>(_sw); N = (r3 >> 31) != 0; Z = (r3 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r3)) >> 31) != 0); }
    if (N != V) { _cfg_wr32((r6 + 0x4u), r5); r6 = (r6 + 0x4u); }
    if (N != V) { _cfg_wr32((r6 + 0x4u), r4); }
    if (N == V) { goto L_00356ecc; }
L_00356ecc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356ed0, 176)
extern "C" u32 __h18_lift_00356ed0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356ed0");
extern "C" u32 __h18_lift_00356ed0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r5 = r3; _cfg_logic_f(r5, N, Z);
    r4 = r0;
    r9 = r1;
    r8 = _cfg_rd32((sp + 0x38u));
    r7 = 0x0u;
    if (!Z) { r6 = r2; }
    if (Z) { goto L_00356f70; }
L_00356ef4:;
    r0 = (r4) + (0x4u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32(r4);
    r10 = (sp) + (0x4u);
    r12 = (sp) + (0xcu);
    if (Z) { r1 = (r1) | (0x1u); }
    if (!Z) { r1 = (r1) & ~(0x1u); }
    _cfg_wr32(r4, r1);
    _cfg_wr32(sp, r6);
    r1 = (r1) & ~(0x1u);
    r0 = r12;
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_00355f14(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00356f78; }
    r3 = (r4) + (0x4u);
    r0 = _cfg_rd32((sp + 0xcu));
    { u32 _b = r3;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r7 = (r7) + (r0);
    r2 = _cfg_add_f(r2, r0, N, Z, C, V);
    r1 = (r12) + (_cfg_asr32(r0, 31u)) + (C ? 1u : 0u);
    _cfg_wr32((r4 + 0x8u), r1);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r2);
    if (Z) { goto L_00356f70; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r6) + (r0); }
    if (!Z) { r5 = (r5) - (r0); }
    if (!Z) { goto L_00356ef4; }
L_00356f70:;
    r0 = 0x0u;
    _cfg_wr32(r9, r7);
L_00356f78:;
    sp = (sp) + (0x14u);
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
// DECOMP_FUNC(0x00357530, 132)
// 4 trailing bytes after an unconditional return are emitted as literal/data words.
extern "C" u32 __h18_lift_00357530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00357530");
extern "C" u32 __h18_lift_00357530(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = __h18_call_00239bfc(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x5u;
    _cfg_wr8((r4 + 0x1cu), r0);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr32((r4 + 0x24u), r5);
    _cfg_wr32((r4 + 0x28u), r5);
    r1 = (r4) + (0x34u);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x30u), r5);
    r0 = (r4) + (0x3cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_00239bfc(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x1cu), r5);
    _cfg_wr32((r0 + 0x20u), r4);
    r4 = (r0) - (0x3cu);
    r0 = (r0) + (0x24u);
    r0 = __h18_call_00239bfc(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x1cu), r5);
    _cfg_wr8((r0 + 0x1du), r5);
    _cfg_wr32((r0 + 0x20u), r4);
    r4 = (r0) - (0x60u);
    r0 = (r0) + (0x24u);
    r0 = __h18_call_00239bfc(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x1cu), r5);
    _cfg_wr8((r0 + 0x1du), r5);
    _cfg_wr32((r0 + 0x20u), r4);
    r0 = (r0) - (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035a154, 76)
extern "C" u32 engine_func_0035a154(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x130u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x138u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x144u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x148u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x14cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x150u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x154u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x158u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x15cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x160u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x13cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x140u)) = static_cast<u32>(0x0u);
    u32 t0 = engine_func_0035a01c(a0, a1, a2, a3);
    return a0;
}
// DECOMP_FUNC(0x0035af20, 168)
extern "C" u32 __h18_lift_0035af20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035af20");
extern "C" u32 __h18_lift_0035af20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x2cu);
    r0 = __h18_call_001390c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r4 = (r4 + 0x40u);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035af48; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0035af48:;
    r5 = (r4) - (0x40u);
    r0 = _cfg_rd32((r4 - 0x1cu));
    r4 = (r4 - 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035af60; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0035af60:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r4 = (r5) + (0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035af78; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0035af78:;
    r4 = (r4) - (0x1cu);
    r5 = (r4) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035af94; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_0035af94:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r4) + (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035afac; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r5, r6);
L_0035afac:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035afc0; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0035afc0:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035b0c4, 400)
extern "C" u32 __h18_lift_0035b0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b0c4");
extern "C" u32 __h18_lift_0035b0c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r8 = r0;
    r7 = 0x1u;
    r0 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x11u;
    _cfg_wr32(r8, r0);
    r0 = r8;
    r0 = __h18_call_00238d84(r0, r1, r2, r3);
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035b100; }
    goto L_0035b238;
L_0035b0f8:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035b15c; }
L_0035b100:;
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (Z) { goto L_0035b14c; }
    if (!Z && (N == V)) { goto L_0035b128; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_0035b14c; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_0035b13c; }
L_0035b120:;
    r9 = (~(0x0u));
    goto L_0035b15c;
L_0035b128:;
    r0 = (r0) - (0x2000u);
    r0 = _cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0035b14c; }
    goto L_0035b120;
L_0035b13c:;
    r0 = _cfg_rd16((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r9 = 0x2u; }
    if (Z) { goto L_0035b150; }
L_0035b14c:;
    r9 = 0x1u;
L_0035b150:;
    r1 = 0x2u;
    r0 = r8;
    r0 = __h18_call_00238d84(r0, r1, r2, r3);
L_0035b15c:;
    r0 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (Z) { goto L_0035b204; }
    if (!Z && (N == V)) { goto L_0035b17c; }
    r0 = (r0) - (0x9u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C && !Z) { goto L_0035b19c; }
    goto L_0035b204;
L_0035b17c:;
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x2000u); }
    if (!Z) { r0 = _cfg_sub_f(r0, 0x28u, N, Z, C, V); }
    if (Z) { goto L_0035b204; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0xc00u); }
    if (!Z) { r0 = _cfg_sub_f(r0, 0x3d8u, N, Z, C, V); }
    if (Z) { goto L_0035b204; }
L_0035b19c:;
    r4 = 0x0u;
L_0035b1a0:;
    _cfg_logic_f((r4) ^ (r7), N, Z);
    if (!Z) { r1 = 0x4u; }
    if (Z) { r1 = 0x8u; }
    r0 = r8;
    r0 = __h18_call_00238d84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r7 = r4;
    r10 = _cfg_rd16(r6);
    r5 = (r0) + (0x8u);
    r4 = _cfg_rd32((r0 + 0xcu));
L_0035b1c8:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035b20c; }
    r0 = (r4) + (0x8u);
    r1 = r10;
    r0 = __h18_call_003fc9a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (Z) { goto L_0035b1c8; }
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32(r8, r0);
    if (Z) { goto L_0035b220; }
    r9 = _cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035b214; }
    goto L_0035b220;
L_0035b204:;
    r4 = 0x1u;
    goto L_0035b1a0;
L_0035b20c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0035b214:;
    r1 = 0x1u;
    r0 = r8;
    r0 = __h18_call_00238d84(r0, r1, r2, r3);
L_0035b220:;
    r0 = _cfg_rd16((r6 + 0x2u));
    r6 = (r6 + 0x2u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035b0f8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_0035b23c; }
L_0035b238:;
    r0 = 0x8u;
L_0035b23c:;
    r1 = (r0) | (0x62u);
    r0 = r8;
    r0 = __h18_call_00238d84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd8s((r0 + 0x2cu));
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
// DECOMP_FUNC(0x0035b780, 148)
extern "C" u32 __h18_lift_0035b780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b780");
extern "C" u32 __h18_lift_0035b780(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = 0x8u;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_0035b808; }
    r2 = _cfg_rd32((r4 + 0xcu));
    r3 = (r2) + ((r0 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x7bu, N, Z, C, V);
    if (!Z) { goto L_0035b808; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_0035b808; }
    r1 = (r1) - (r0);
    r0 = (r2) + ((r0 << 1u));
    r2 = sp;
    r0 = __h18_call_0035ec28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (Z) { goto L_0035b808; }
    r2 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r6);
    r2 = _cfg_rd32(r5);
    _cfg_wr8((r2 + 0xau), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(sp);
    r0 = (r0) + (r2);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_0035b80c;
L_0035b808:;
    r1 = 0x9u;
L_0035b80c:;
    r0 = r1;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035ba0c, 148)
extern "C" u32 __h18_lift_0035ba0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035ba0c");
extern "C" u32 __h18_lift_0035ba0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r4 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = 0x7u;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_0035ba94; }
    r2 = _cfg_rd32((r4 + 0xcu));
    r3 = (r2) + ((r0 << 1u));
    r3 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r3, 0x7bu, N, Z, C, V);
    if (!Z) { goto L_0035ba94; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_0035ba94; }
    r1 = (r1) - (r0);
    r0 = (r2) + ((r0 << 1u));
    r2 = sp;
    r0 = __h18_call_0035ec28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (Z) { goto L_0035ba94; }
    r2 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r2 + 0x8u), r6);
    r2 = _cfg_rd32(r5);
    _cfg_wr8((r2 + 0xau), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(sp);
    r0 = (r0) + (r2);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_0035ba98;
L_0035ba94:;
    r1 = 0x9u;
L_0035ba98:;
    r0 = r1;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d008, 176)
extern "C" u32 __h18_lift_0035d008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d008");
extern "C" u32 __h18_lift_0035d008(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x10u);
    r4 = r0;
    r1 = r0;
    r6 = r2;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d0ac; }
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d0ac; }
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00237c14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = (r0) + (0x10u);
    r0 = r4;
    r0 = __h18_call_0023833c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035d0a4; }
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d0a4:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035d0ac:;
    sp = (sp) + (0x10u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d0b8, 104)
extern "C" u32 __h18_lift_0035d0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d0b8");
extern "C" u32 __h18_lift_0035d0b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r2);
    r6 = r1;
    sp = (sp) - (0x8u);
    r1 = (r0) + (0x8u);
    r5 = r3;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035d118; }
    r2 = _cfg_rd32(r5);
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d118:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d120, 196)
extern "C" u32 __h18_lift_0035d120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d120");
extern "C" u32 __h18_lift_0035d120(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x10u);
    r4 = r0;
    r1 = r0;
    r6 = r2;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d1d8; }
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d1d8; }
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00237c14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r0) + (0x10u);
    r0 = r4;
    r0 = __h18_call_0023833c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035d1d0; }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_00237f9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d1d8; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d1d0:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035d1d8:;
    sp = (sp) + (0x10u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d1fc, 108)
extern "C" u32 __h18_lift_0035d1fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d1fc");
extern "C" u32 __h18_lift_0035d1fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r1;
    r0 = _cfg_rd32(r3);
    sp = (sp) - (0xcu);
    r7 = r2;
    r1 = (r0) + (0x8u);
    r5 = r3;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035d260; }
    r2 = _cfg_rd32(r7);
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d260:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d284, 104)
extern "C" u32 __h18_lift_0035d284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d284");
extern "C" u32 __h18_lift_0035d284(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r3);
    r6 = r1;
    sp = (sp) - (0x8u);
    r1 = (r0) + (0x8u);
    r5 = r2;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035d2e4; }
    r2 = _cfg_rd32(r5);
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r0 = __h18_call_00237efc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d2e4:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d6ac, 108)
extern "C" u32 __h18_lift_0035d6ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d6ac");
extern "C" u32 __h18_lift_0035d6ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r2 = _cfg_rd32(r2);
    r0 = r4;
    _cfg_wr32(sp, r2);
    r2 = sp;
    r0 = __h18_call_0035c754(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035d714; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    if (!Z) { goto L_0035d714; }
    r1 = _cfg_rd32((r4 + 0x18u));
    r1 = (r1) - (0x1u);
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    r0 = 0x0u;
L_0035d714:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d720, 144)
extern "C" u32 __h18_lift_0035d720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d720");
extern "C" u32 __h18_lift_0035d720(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x10u);
    r4 = r0;
    r1 = r0;
    r6 = r2;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d7a4; }
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d7a4; }
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32(r4);
    r2 = _cfg_rd8((r2 + 0xau));
    r0 = __h18_call_003f74fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035d7a4:;
    sp = (sp) + (0x10u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d7b0, 188)
extern "C" u32 __h18_lift_0035d7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d7b0");
extern "C" u32 __h18_lift_0035d7b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x10u);
    r4 = r0;
    r1 = r0;
    r6 = r2;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d860; }
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d860; }
    r2 = _cfg_rd32((sp + 0x8u));
    r1 = (sp) + (0x4u);
    r0 = (r0) + (0x8u);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00237c14(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd8((r1 + 0xau));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_00237f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d860; }
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_00237f9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d860; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035d860:;
    sp = (sp) + (0x10u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d86c, 168)
extern "C" u32 __h18_lift_0035d86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d86c");
extern "C" u32 __h18_lift_0035d86c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp = (sp) - (0x10u);
    r4 = r0;
    r1 = r0;
    r6 = r2;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00237e94(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d908; }
    r0 = _cfg_rd32(r6);
    r1 = (r0) + (0x8u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00237c2c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d908; }
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = sp;
    r0 = (r0) + (0x8u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = __h18_call_00237c14(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd8((r1 + 0xau));
    r0 = (r0) + (0x10u);
    r0 = __h18_call_00237f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035d908; }
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035d908:;
    sp = (sp) + (0x10u);
    r0 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035d914, 188)
extern "C" u32 __h18_lift_0035d914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035d914");
extern "C" u32 __h18_lift_0035d914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r2 + 0x4u));
    r5 = (r4) + (0x4u);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = r1;
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0035d9cc; }
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0035d964; }
    _cfg_wr32((r1 + 0x8u), r2);
    _cfg_wr32(r1, r1);
    _cfg_wr32((r1 + 0xcu), r2);
    _cfg_wr32((r1 + 0x4u), r1);
L_0035d964:;
    r1 = _cfg_rd32(r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = (r4) + (0x10u);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32(sp, r0);
    r2 = sp;
    r0 = r4;
    r0 = __h18_call_0035c754(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0035d9cc; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r4) + (0x4u);
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0035d9c8; }
L_0035d9b4:;
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0035d9b4; }
L_0035d9c8:;
    r0 = 0x0u;
L_0035d9cc:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035e8d0, 236)
extern "C" u32 __h18_lift_0035e8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e8d0");
extern "C" u32 __h18_lift_0035e8d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0035e9b4; }
L_0035e8e4:;
    r2 = _cfg_rd16((r1 + 0x8u));
    r5 = _cfg_rd16((r1 + 0xau));
    r12 = r1;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0035e938; }
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { goto L_0035e92c; }
    { u32 _a = r12; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r2 + 0x4u), r3);
    r3 = _cfg_rd32((r1 + 0x4u));
    r2 = _cfg_rd32(r12);
    _cfg_wr32(r3, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x1u;
    r0 = __h18_call_00238308(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0035e9b4;
L_0035e92c:;
    r0 = (r2) + (0x1u);
    _cfg_wr16((r12 + 0x8u), r0);
    goto L_0035e9b4;
L_0035e938:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    r3 = r5;
    if (!Z) { goto L_0035e950; }
    r0 = (r3) - (0x1u);
    _cfg_wr16((r12 + 0xau), r0);
    goto L_0035e9b4;
L_0035e950:;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (C && !Z) { goto L_0035e9a8; }
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (C && !Z) { goto L_0035e9a8; }
    r2 = (r4) - (0x1u);
    _cfg_wr16((r12 + 0xau), r2);
    r6 = _cfg_rd32((r12 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0035e9b8; }
    r1 = _cfg_rd32(r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32(r6, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = (r4) + (0x1u);
    _cfg_wr16((r0 + 0x8u), r1);
    _cfg_wr16((r0 + 0xau), r5);
    goto L_0035e9b4;
L_0035e9a8:;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0035e8e4; }
L_0035e9b4:;
    r0 = 0x1u;
L_0035e9b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035e9bc, 64)
extern "C" u32 __h18_lift_0035e9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035e9bc");
extern "C" u32 __h18_lift_0035e9bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r1 + 0x4u));
    r5 = r1;
L_0035e9cc:;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_0035e9f4; }
    r2 = _cfg_rd16((r4 + 0xau));
    r1 = _cfg_rd16((r4 + 0x8u));
    r0 = r6;
    r0 = __h18_call_00238990(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { goto L_0035e9cc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035e9f4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00361adc, 56)
extern "C" u32 __h18_lift_00361adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361adc");
extern "C" u32 __h18_lift_00361adc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r2;
    { u32 _b = lr;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x8u);
    _cfg_wr32(sp, r3);
    r3 = r4;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = r1;
    r1 = 0x5u;
    r0 = __h18_call_002b5820(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036280c, 84)
extern "C" u32 __h18_lift_0036280c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036280c");
extern "C" u32 __h18_lift_0036280c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_0036285c; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00362934(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_0036285c; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023780c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_0036285c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00362de4, 84)
extern "C" u32 __h18_lift_00362de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362de4");
extern "C" u32 __h18_lift_00362de4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00362e34; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00362e38(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00362e34; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023780c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_00362e34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036354c, 84)
extern "C" u32 __h18_lift_0036354c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036354c");
extern "C" u32 __h18_lift_0036354c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x1cu);
    r4 = r1;
    r1 = (sp) + (0x28u);
    r12 = _cfg_rd32((r0 + 0x8u));
    lr = (sp) + (0x8u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0x18u);
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd8((r0 + 0x20u));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    lr = (sp) + (0x10u);
    _cfg_wr32(sp, r3);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r2;
    _cfg_wr32((sp + 0x4u), s[0]);
    r2 = r4;
    r0 = r12;
    r0 = __h18_call_003f821c(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003635a0, 80)
extern "C" u32 __h18_lift_003635a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003635a0");
extern "C" u32 __h18_lift_003635a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r1;
    r1 = (sp) + (0x20u);
    r12 = _cfg_rd32((r0 + 0x8u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd8((r0 + 0x20u));
    _cfg_wr32((sp + 0x8u), s[1]);
    _cfg_wr32((sp + 0xcu), s[3]);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), s[2]);
    _cfg_wr32(sp, r3);
    r3 = r2;
    _cfg_wr32((sp + 0x4u), s[0]);
    r2 = r4;
    r0 = r12;
    r0 = __h18_call_003f794c(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00363d4c, 84)
extern "C" u32 __h18_lift_00363d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363d4c");
extern "C" u32 __h18_lift_00363d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00363d9c; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00363e78(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00363d9c; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023780c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_00363d9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00365598, 84)
extern "C" u32 __h18_lift_00365598(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00365598");
extern "C" u32 __h18_lift_00365598(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00370890(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003655e8; }
    r0 = _cfg_rd8((r5 + 0x230u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003655e4; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_003655ec(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003655e8; }
L_003655e4:;
    r0 = r4;
L_003655e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00366838, 96)
extern "C" u32 __h18_lift_00366838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366838");
extern "C" u32 __h18_lift_00366838(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0xcu);
    r4 = r1;
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = (r0) + (0x68u);
    r0 = __h18_call_00236710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((sp + 0x4u), r4);
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366890; }
    r1 = (sp) + (0x4u);
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_00366890:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00366898, 96)
extern "C" u32 __h18_lift_00366898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366898");
extern "C" u32 __h18_lift_00366898(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    sp = (sp) - (0xcu);
    r4 = r1;
    _cfg_wr32(sp, r1);
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r4);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_003f77ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((sp + 0x4u), r4);
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003668f0; }
    r1 = (sp) + (0x4u);
    r0 = (r0) + (0xe8u);
    r0 = __h18_call_00236834(r0, r1, r2, r3);
L_003668f0:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00367ad0, 84)
extern "C" u32 __h18_lift_00367ad0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00367ad0");
extern "C" u32 __h18_lift_00367ad0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00367b20; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00367b24(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00367b20; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023780c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_00367b20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036fd98, 124)
extern "C" u32 __h18_lift_0036fd98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0036fd98");
extern "C" u32 __h18_lift_0036fd98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r3 = (r4) + (0x10u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = (r1) + (0x10u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r4) + (0x1cu);
    r0 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (r1) + (0x1cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd8((r1 + 0x24u));
    _cfg_wr8((r4 + 0x24u), r0);
    r0 = _cfg_rd8((r1 + 0x25u));
    _cfg_wr8((r4 + 0x25u), r0);
    r0 = _cfg_rd16((r1 + 0x26u));
    r1 = (r1) + (0x28u);
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00371888, 296)
extern "C" u32 __h18_lift_00371888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00371888");
extern "C" u32 __h18_lift_00371888(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { goto L_003719ac; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_00371928; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003719ac; }
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    r6 = sp;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    r0 = _cfg_rd32((r4 + 0x8u));
    if (Z) { r5 = r7; }
    r1 = _cfg_rd32((r0 + 0xd0u));
    r0 = (r0 + 0xd0u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00371960; }
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00371960; }
    r1 = _cfg_rd32(sp);
    r0 = (r0) - (r1);
    r0 = (r0) - (0x1cu);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 4u)) >= 32u ? 31u : (_cfg_asr32(r0, 4u)));
    goto L_00371964;
L_00371928:;
    r2 = (r4) + (0x170u);
    r1 = _cfg_rd32((r0 + 0x1cu));
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_00371950; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0 + 0xb8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
L_00371950:;
    r1 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = (r0 + (r1 << 2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    goto L_003719a8;
L_00371960:;
    r1 = (~(0x0u));
L_00371964:;
    r0 = (r4) + (0x17cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r0 = (r0) + ((r1 << 3u)); }
    if (!Z) { goto L_003719ac; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r0 + 0xd0u));
    r0 = (r0 + 0xd0u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003719ac; }
    r0 = (r0) + ((r1 << 4u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (!Z) { goto L_003719ac; }
L_003719a8:;
    r0 = r7;
L_003719ac:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003723a8, 72)
extern "C" u32 __h18_lift_003723a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003723a8");
extern "C" u32 __h18_lift_003723a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00237a5c(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_003723ec; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_003723f0(r0, r1, r2, r3);
    r4 = (r4) | (r0);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_003726b4(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_003723ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00375c70, 88)
extern "C" u32 __h18_lift_00375c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375c70");
extern "C" u32 __h18_lift_00375c70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = 0x0u;
    r0 = __h18_call_00375d28(r0, r1, r2, r3);
    r0 = (r0) | (r5);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (N) { goto L_00375cc4; }
    r1 = r6;
    r0 = r4;
    _cfg_wr32((r4 + 0x10u), r4);
    r0 = __h18_call_00376130(r0, r1, r2, r3);
    r0 = (r0) | (r5);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (N) { goto L_00375cc4; }
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00376280(r0, r1, r2, r3);
    r0 = (r0) | (r5);
L_00375cc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00376914, 64)
extern "C" u32 __h18_lift_00376914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376914");
extern "C" u32 __h18_lift_00376914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd8((r0 + 0x54u));
    sp = (sp) - (0x10u);
    r12 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0037694c; }
    r12 = _cfg_rd8s(r12);
    _cfg_wr32((sp + 0x8u), r3);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_00377dac(r0, r1, r2, r3);
    r0 = (r0) & (0xffu);
L_0037694c:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00376988, 68)
extern "C" u32 __h18_lift_00376988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376988");
extern "C" u32 __h18_lift_00376988(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r5 = (sp) + (0x18u);
    { u32 _b = r5;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r5 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_003769c4; }
    r12 = _cfg_rd8s(r12);
    _cfg_wr32((sp + 0x8u), r3);
    r3 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_00377dac(r0, r1, r2, r3);
    r0 = (r0) & (0xffu);
L_003769c4:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00376ccc, 72)
extern "C" u32 func_00376ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x1cu)));
    u32 t3 = (t1 + 0x18u);
    u32 t4 = (t2 - 0x18u);
    u32 t5 = func_002bb170(t3, t2, a2, a3);
    *reinterpret_cast<u32*>((t4 + 0x4u)) = static_cast<u32>(a1);
    *reinterpret_cast<u32*>((a1 + 0x4u)) = static_cast<u32>(t4);
    return t4;
}
// DECOMP_FUNC(0x00377a28, 100)
extern "C" u32 __h18_lift_00377a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00377a28");
extern "C" u32 __h18_lift_00377a28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x10u);
    r8 = r0;
    r5 = r1;
    r4 = r3;
    { u32 _a = (sp + 0x28u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = sp;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    r3 = (sp) + (0x4u);
    r4 = (r4) + (0x4u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    { u32 _b = r3;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = sp;
    r1 = r6;
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r2 = r7;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[2] = _cfg_rd32((r8 + 0x20u));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_rd32((r5 + 0x48u));
    r0 = __h18_call_00377638(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00378828, 128)
extern "C" u32 __h18_lift_00378828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00378828");
extern "C" u32 __h18_lift_00378828(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r0 = _cfg_rd32((r0 + 0x4u));
    r6 = r3;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003788a0; }
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003788a0; }
    r0 = sp;
    r0 = r0;
    r0 = (r4) + ((r5 << 4u));
    r2 = (r0) + (0xf0u);
    r0 = (r5) + ((r5 << 1u));
    r3 = r6;
    r0 = (r4) + ((r0 << 2u));
    r1 = (r0) + (0x130u);
    r0 = sp;
    r0 = __h18_call_003e743c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x1fcu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x1fcu), r1);
    r0 = sp;
    r0 = r0;
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003788a0:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00378d9c, 168)
extern "C" u32 __h18_lift_00378d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00378d9c");
extern "C" u32 __h18_lift_00378d9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00378e40; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r4 + 0x58u), r0);
    r0 = _cfg_rd8((r4 + 0x18u));
    _cfg_wr8((r4 + 0x5cu), r0);
    r0 = _cfg_rd32((r4 + 0x44u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r0) + ((r0 << 2u));
    r0 = (r1) + (0x1fu);
    r1 = _cfg_rd8((r4 + 0x5du));
    r3 = (r0) & ~(0x1fu);
    r2 = (((r2 << 7u)) >= 32u ? 0u : ((r2) << (((r2 << 7u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00378e04; }
L_00378dec:;
    r5 = r3 + (r2 * r0);
    r12 = (r4) + ((r0 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r12 + 0x24u), r5);
    if (!Z) { goto L_00378dec; }
L_00378e04:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r5);
    { u32 _a = (r4 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_00378e38; }
L_00378e24:;
    r2 = (r4) + ((r1 << 2u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r2 + 0x34u), r5);
    if (!Z) { goto L_00378e24; }
L_00378e38:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5eu), r0);
L_00378e40:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00379b30, 64)
extern "C" u32 func_00379b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0xcu);
    u32 t1 = (a1 + 0xe4u);
    u32 t2 = engine_func_002b777c(t0, t1, a2, a3);
    u32 t3 = (a1 + 0xdcu);
    u32 t4 = engine_func_002b777c(a0, t3, 0u, 0u);
    *reinterpret_cast<u32*>((a1 + 0x10u)) = static_cast<u32>(0x0u);
    return a1;
}
// DECOMP_FUNC(0x00379f0c, 88)
extern "C" u32 func_00379f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bb218(a0, a1, a2, a3);
    u32 t1 = engine_func_002b5148(t0, 0x6u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x184u)));
    *reinterpret_cast<u32*>((t1 + 0xcu)) = static_cast<u32>(t2);
    *reinterpret_cast<u8*>((t1 + 0x4u)) = static_cast<u8>(0x30u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    *reinterpret_cast<u32*>((t1 + 0x10u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x14u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t6 = (t4 - t5);
    *reinterpret_cast<u32*>((t1 + 0x14u)) = static_cast<u32>(t6);
    u32 t7 = engine_func_002b5124(t0, t1, t5, 0u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    *reinterpret_cast<u32*>((a0 + 0x14u)) = static_cast<u32>(t8);
    return t8;
}
// DECOMP_FUNC(0x0037a70c, 68)
extern "C" u32 __h18_lift_0037a70c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037a70c");
extern "C" u32 __h18_lift_0037a70c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x51u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037a74c; }
    r5 = _cfg_rd32((r4 + 0x34u));
    r6 = 0x0u;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0037a748; }
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r6);
L_0037a748:;
    _cfg_wr8((r4 + 0x50u), r6);
L_0037a74c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037aa68, 92)
extern "C" u32 func_0037aa68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00379660(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x254u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x554u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x264u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x52cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x530u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x540u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x550u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x534u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x544u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x551u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x538u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x548u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x552u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x53cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x54cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x553u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x555u)) = static_cast<u8>(0x1u);
    return 0x1u;
}
// DECOMP_FUNC(0x0037b958, 124)
extern "C" u32 __h18_lift_0037b958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b958");
extern "C" u32 __h18_lift_0037b958(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r4 = r0;
    r5 = r2;
    r6 = r3;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r12 = 0x0u;
    _cfg_wr8((sp + 0x8u), r12);
    _cfg_wr8((sp + 0x9u), r12);
    _cfg_wr8((sp + 0xau), r12);
    r3 = r12;
    r2 = r5;
    r1 = sp;
    r0 = (sp) + (0x18u);
    _cfg_wr8((sp + 0xbu), r12);
    _cfg_wr8((sp + 0xcu), r12);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037b9cc; }
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    r0 = 0x8u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = r6;
    r0 = r4;
    r0 = __h18_call_001404ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_0037b9cc:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037bb60, 120)
// 32 trailing bytes after an unconditional return are emitted as literal/data words.
extern "C" u32 __h18_lift_0037bb60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bb60");
extern "C" u32 __h18_lift_0037bb60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r8 = r1;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r4 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_0037bbb4; }
L_0037bb78:;
    r0 = (r4) - (0xecu);
    r6 = r4;
    r4 = _cfg_rd32(r4);
    r1 = r8;
    r0 = __h18_call_00379b08(r0, r1, r2, r3);
    r1 = r6;
    r7 = (r6) - (0xecu);
    r0 = r5;
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_00379c08(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_0037bb78; }
L_0037bbb4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    r1 = (r0) + (0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0xcu), r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037bbd8, 60)
extern "C" u32 __h18_lift_0037bbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bbd8");
extern "C" u32 __h18_lift_0037bbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r4 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_0037bc0c; }
L_0037bbec:;
    r0 = r4;
    r4 = _cfg_rd32(r4);
    r0 = (r0) - (0xecu);
    r1 = r5;
    r0 = __h18_call_00379c08(r0, r1, r2, r3);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_0037bbec; }
L_0037bc0c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037c15c, 164)
extern "C" u32 __h18_lift_0037c15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c15c");
extern "C" u32 __h18_lift_0037c15c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x40u);
    r1 = r0;
    r6 = r2;
    r5 = r3;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r12 = 0x0u;
    _cfg_wr8((sp + 0x8u), r12);
    _cfg_wr8((sp + 0x9u), r12);
    _cfg_wr8((sp + 0xau), r12);
    r3 = r12;
    r2 = r4;
    r1 = sp;
    r0 = (sp) + (0x38u);
    _cfg_wr8((sp + 0xbu), r12);
    _cfg_wr8((sp + 0xcu), r12);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = r5;
    r0 = __h18_call_00235e08(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0037c1f8; }
    r0 = (~(0x0u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr8((sp + 0x20u), r1);
    r1 = _cfg_rd32(sp);
    r2 = (sp) + (0x18u);
    r0 = r6;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    r2 = _cfg_rd8s((sp + 0x20u));
    r1 = r4;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
L_0037c1f8:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037c4a4, 68)
extern "C" u32 __h18_lift_0037c4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c4a4");
extern "C" u32 __h18_lift_0037c4a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0037c9e4(r0, r1, r2, r3);
    r3 = (r4) + (0x34u);
    r0 = 0x0u;
    r2 = (~(0x0u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x44u), r0);
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr8((r4 + 0x4du), r0);
    _cfg_wr8((r4 + 0xa90u), r1);
    _cfg_wr32((r4 + 0xc24u), r0);
    _cfg_wr32((r4 + 0xc28u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037da70, 84)
extern "C" u32 __h18_lift_0037da70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037da70");
extern "C" u32 __h18_lift_0037da70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037dac0; }
L_0037da84:;
    r0 = _cfg_rd8((r4 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037dab4; }
    r0 = _cfg_rd8((r4 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0037dab4; }
    _cfg_wr8((r4 + 0xc5u), r5);
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = r5;
    r0 = __h18_call_00235dbc(r0, r1, r2, r3);
L_0037dab4:;
    r4 = _cfg_rd32((r4 + 0x138u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0037da84; }
L_0037dac0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037e26c, 72)
// 16 trailing bytes after an unconditional return are emitted as literal/data words.
extern "C" u32 __h18_lift_0037e26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037e26c");
extern "C" u32 __h18_lift_0037e26c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a17e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_0037e28c; }
    r0 = __h18_call_00380348(r0, r1, r2, r3);
    r5 = r0;
L_0037e28c:;
    r0 = (r4) + (0x4u);
    r1 = (r4) + (0x8u);
    r2 = (r5) + (0x13cu);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r1 = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr8((r0 + 0x4u), r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037fc54, 56)
extern "C" u32 func_0037fc54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x8u);
    u32 t1 = func_002a17e4(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = func_0037e940(t1, 0u, 0u, 0u);
    if (t2 == 0x0u) return t2;
    *reinterpret_cast<u32*>((t2 + 0xc0u)) = static_cast<u32>(a1);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    *reinterpret_cast<u32*>((t2 + 0xc8u)) = static_cast<u32>(t3);
    return t2;
}
// DECOMP_FUNC(0x00380438, 112)
extern "C" u32 __h18_lift_00380438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00380438");
extern "C" u32 __h18_lift_00380438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = (r1) + (0x1fu);
    r4 = r1;
    r0 = (r0) & ~(0x1fu);
    r7 = r2;
    r1 = (r0) + (0x20u);
    r0 = _cfg_rd32(r5);
    r8 = r3;
    r2 = 0x20u;
    r0 = __h18_call_001500a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003804a4; }
    r1 = 0x0u;
    r2 = (r0) + (0x4u);
    r6 = (r0) + (0x20u);
    _cfg_wr32(r0, r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0xcu);
    r2 = r0;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r1 = _cfg_rd32((r5 + 0xcu));
    r3 = (r1) + (0x8u);
    r1 = (r1) + (0xcu);
    r0 = r3;
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    r0 = r6;
L_003804a4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003804c0, 64)
extern "C" u32 func_003804c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    if (t0 != 0x0u) {
        u32 t1 = func_002ac4b8(a0, a1, a2, a3);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
        u32 t3 = func_0014ffb8(t2, 0x3u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
        u32 t5 = func_0013c0f0(t4, 0u, 0u, 0u);
        *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    }
    return a0;
}
// DECOMP_FUNC(0x003808b0, 120)
extern "C" u32 __h18_lift_003808b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003808b0");
extern "C" u32 __h18_lift_003808b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = r1;
    r7 = r2;
    r5 = r3;
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0xau;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x184u));
    r2 = (r4) + (0xf4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x25u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = (r0) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x1cu), r1);
    r1 = _cfg_rd8((r5 + 0x4u));
    _cfg_wr32((r0 + 0x20u), r1);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r0 + 0x24u), r1);
    r1 = r0;
    r0 = r8;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r1 = (r4) + (0x450u);
    r0 = 0x1u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr8((r4 + 0x45eu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038121c, 80)
extern "C" u32 __h18_lift_0038121c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038121c");
extern "C" u32 __h18_lift_0038121c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[1];
    s[19] = s[0];
    s[17] = s[2];
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[16]));
    s[18] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[18]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = s[19];
    r0 = s[3];
    s[3] = r0;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    if (!Z) { s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[17])); }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    if (!Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0])); }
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
// DECOMP_FUNC(0x003812a0, 80)
extern "C" u32 __h18_lift_003812a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003812a0");
extern "C" u32 __h18_lift_003812a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[1];
    s[19] = s[0];
    s[17] = s[2];
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[16]));
    s[18] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[18]));
    r0 = __h18_call_002a337c(r0, r1, r2, r3);
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = s[19];
    r0 = s[3];
    s[3] = r0;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    if (!Z) { s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[17])); }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    if (!Z) { s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0])); }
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
// DECOMP_FUNC(0x003816a0, 68)
extern "C" u32 __h18_lift_003816a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003816a0");
extern "C" u32 __h18_lift_003816a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = r0;
    r5 = r1;
    { u32 _a = (sp + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r3);
    r3 = (~(0x0u));
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003816e4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x9u));
    r2 = 0x1u;
    r1 = (r1) | ((((r5 & 0xFFu) >= 32u) ? 0u : (r2 << (r5 & 31u))));
    _cfg_wr8((r4 + 0x9u), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00381b68, 96)
extern "C" u32 __h18_lift_00381b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00381b68");
extern "C" u32 __h18_lift_00381b68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r2;
    r4 = r0;
    lr = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    r2 = 0x14u;
    r0 = 0x0u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r1;
    r3 = r12;
    r1 = 0x4u;
    r0 = r4;
    r0 = __h18_call_003816e4(r0, r1, r2, r3);
    r2 = _cfg_rd8((r4 + 0x9u));
    r3 = _cfg_rd8((r4 + 0x8u));
    r1 = 0x4u;
    r2 = (r2) | (0x10u);
    _cfg_wr8((r4 + 0xau), r1);
    r3 = (r3) | (0x10u);
    _cfg_wr8((r4 + 0x9u), r2);
    _cfg_wr8((r4 + 0x8u), r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00385498, 64)
extern "C" u32 __h18_lift_00385498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00385498");
extern "C" u32 __h18_lift_00385498(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r1 = _cfg_rd32((r0 + 0x14u));
    sp = (sp) - (0x24u);
    r2 = (~(0x0u));
    r1 = _cfg_rd16((r1 + 0x10u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x1u;
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00385cc4, 56)
extern "C" u32 camp_func_00385cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x28u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a1 < t2) ? ((t1 + (a1 << 0x6u))) : (t3);
    return t4;
}
// DECOMP_FUNC(0x00385d34, 56)
extern "C" u32 camp_func_00385d34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x28u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a1 < t2) ? ((t1 + (a1 << 0x6u))) : (t3);
    return t4;
}
// DECOMP_FUNC(0x003890c4, 136)
extern "C" u32 __h18_lift_003890c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_003890c4");
extern "C" u32 __h18_lift_003890c4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r3;
    r8 = r2;
    r2 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x40u);
    r1 = 0x17u;
    { u32 _a = (sp + 0x60u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    s[16] = _cfg_rd32((sp + 0x68u));
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!Z) { r4 = _cfg_rd32((r0 + 0x4u)); }
    r1 = r5;
    r0 = 0x17u;
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r5 = r0;
    _cfg_wr32(sp, s[16]);
    r3 = r7;
    r2 = r6;
    r1 = r8;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a7060(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r2 = r5;
    r1 = (sp) + (0x4u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a8d68(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038a184, 212)
extern "C" u32 __h18_lift_0038a184(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0038a184");
extern "C" u32 __h18_lift_0038a184(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 52u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, r5);
    _cfg_wr32(sp + 24u, r6);
    _cfg_wr32(sp + 28u, r7);
    _cfg_wr32(sp + 32u, r8);
    _cfg_wr32(sp + 36u, r9);
    _cfg_wr32(sp + 40u, r10);
    _cfg_wr32(sp + 44u, r11);
    _cfg_wr32(sp + 48u, lr);
    r2 = r3;
    r1 = 0x17u;
    r11 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x44u);
    r4 = (sp) + (0x80u);
    s[16] = _cfg_rd32((sp + 0x88u));
    { u32 _b = r4;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r6 = (sp) + (0x8cu);
    { u32 _a = (sp + 0x94u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    { u32 _b = r6;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!Z) { r6 = _cfg_rd32((r0 + 0x4u)); }
    r1 = r11;
    r0 = 0x17u;
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r11 = r0;
    _cfg_wr32(sp, s[16]);
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = r8;
    r2 = r7;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a7060(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = (r7) - (r9);
    r3 = (r8) - (r10);
    r0 = _cfg_rd32(r0);
    r1 = (r1) | (0x28000u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x4u), r1);
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd16(_a); r0 = _wb; }
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x28u), r1);
    r1 = (r1) + (r4);
    _cfg_wr32((sp + 0x2cu), r1);
    r1 = _cfg_rd16((r0 + 0x2u));
    r2 = r11;
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r1 = (r1) + (r3);
    _cfg_wr32((sp + 0x20u), r1);
    r1 = (r1) + (r5);
    _cfg_wr32((sp + 0x24u), r1);
    r1 = (sp) + (0x4u);
    r0 = __h18_call_002a8d68(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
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
// DECOMP_FUNC(0x0038a364, 140)
extern "C" u32 __h18_lift_0038a364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a364");
extern "C" u32 __h18_lift_0038a364(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 320));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r6 = r1;
    r7 = r0;
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xbcu);
    r0 = (sp) + (0xd8u);
    r5 = r3;
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002a32bc(r0, r1, r2, r3);
    r2 = 0x40u;
    r1 = r6;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), r5);
    _cfg_wr32((sp + 0x2cu), s[16]);
    _cfg_wr32((sp + 0x18u), r4);
    _cfg_wr32((sp + 0xb4u), s[17]);
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = sp;
    r0 = (r0) | (0x1u);
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32(r4, r0); }
    r0 = r7;
    r0 = __h18_call_002a31a8(r0, r1, r2, r3);
    r0 = r7;
    r0 = __h18_call_002a30a8(r0, r1, r2, r3);
    sp = (sp) + (0xbcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038aee4, 156)
extern "C" u32 __h18_lift_0038aee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0038aee4");
extern "C" u32 __h18_lift_0038aee4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_00152434(r0, r1, r2, r3);
    r1 = 0x4fu;
    r0 = 0x3au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r3 + 0x2u));
    r3 = _cfg_rd16s(r3);
    _cfg_wr32(sp, r0);
    r0 = r4;
    r0 = __h18_call_002348e0(r0, r1, r2, r3);
    r1 = 0x50u;
    r0 = 0x3au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = r4;
    r12 = _cfg_rd16s((r3 + 0x2u));
    r3 = _cfg_rd16s(r3);
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002348a0(r0, r1, r2, r3);
    r1 = 0x4eu;
    r0 = 0x3au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r3 + 0x2u));
    r3 = _cfg_rd16s(r3);
    _cfg_wr32(sp, r0);
    r0 = r4;
    r0 = __h18_call_00234840(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x64u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038af80, 176)
extern "C" u32 __h18_lift_0038af80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038af80");
extern "C" u32 __h18_lift_0038af80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r7 = r1;
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0x58u));
    r5 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x54u));
    r6 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x56u));
    r1 = _cfg_rd8((r4 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0038afc4; }
    r5 = (~(0x0u));
    r6 = r5;
    r0 = r5;
L_0038afc4:;
    r1 = 0x0u;
    r2 = (sp) + (0x24u);
    _cfg_wr32((sp + 0x2cu), r1);
    _cfg_wr32((sp + 0x20u), r6);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = 0x48u;
    r2 = 0x49u;
    _cfg_wr32((sp + 0x14u), r1);
    r3 = 0x47u;
    _cfg_wr32((sp + 0x10u), r2);
    r7 = 0x4bu;
    lr = (sp) + (0x18u);
    _cfg_wr32((sp + 0xcu), r3);
    r0 = 0x4au;
    _cfg_wr32(sp, r7);
    r1 = (sp) + (0x4u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r12 = 0x4du;
    r6 = 0x4cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = 0x0u;
    r0 = _cfg_rd32((r4 + 0x50u));
    r3 = 0x3au;
    r1 = r2;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038b470, 160)
extern "C" u32 __h18_lift_0038b470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b470");
extern "C" u32 __h18_lift_0038b470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r5 = r0;
    r4 = r1;
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = (r4) + (0x18u);
    r0 = (r4) + (0x4u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (r4) + (0x10u);
    r2 = (r4) + (0x80u);
    r1 = (r4) + (0x7cu);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_00353d10(r0, r1, r2, r3);
    { u32 _a = (sp + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0038b4f8; }
    r2 = _cfg_rd32((r4 + 0x80u));
    r1 = (r4) + (0x84u);
    r0 = sp;
    r0 = __h18_call_002bad44(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (Z) { { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    if (Z) { goto L_0038b508; }
L_0038b4f8:;
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    { u32 _a = (sp + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0038b508:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038b708, 84)
extern "C" u32 __h18_lift_0038b708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b708");
extern "C" u32 __h18_lift_0038b708(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r3) & (0x8u), N, Z);
    if (!Z) { goto L_0038b754; }
    r12 = _cfg_rd32(r1);
    r4 = (r1) + (0x4u);
    r1 = _cfg_rd32((r1 + 0x10u));
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    }
    lr = (r0) + (0x400u);
    _cfg_wr32((r0 + 0x768u), r1);
    _cfg_wr32((r0 + 0xd60u), r2);
    lr = (lr) + (0x354u);
    r0 = (r0) + (0x400u);
    r1 = (r3) | (0x9u);
    r0 = (r0) + (0x35cu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0038b754:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038b8f0, 136)
extern "C" u32 __h18_lift_0038b8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b8f0");
extern "C" u32 __h18_lift_0038b8f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = r0;
    r0 = 0x0u;
    _cfg_wr8(sp, r0);
    r5 = r1;
    r6 = r2;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    lr = (r5) + (0x8u);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r12 = _cfg_rd32(_b + 20u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r12);
    }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_002a308c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { { u32 _b = sp; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); r3 = _cfg_rd32(_b + 12u); r12 = _cfg_rd32(_b + 16u); } }
    if (Z) { { u32 _b = r7; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r1); _cfg_wr32(_b + 8u, r2); _cfg_wr32(_b + 12u, r3); _cfg_wr32(_b + 16u, r12); } }
    if (Z) { goto L_0038b970; }
    r0 = r6;
    r0 = _cfg_rd16(r0);
    r2 = r0;
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_0038bd00(r0, r1, r2, r3);
L_0038b970:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003945d8, 60)
extern "C" u32 __h18_lift_003945d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003945d8");
extern "C" u32 __h18_lift_003945d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003945f8; }
    r0 = __h18_call_00351eb0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x4u), r5);
L_003945f8:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039460c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_0039460c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00394638, 116)
extern "C" u32 __h18_lift_00394638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394638");
extern "C" u32 __h18_lift_00394638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r2 = _cfg_rd16s((r0 + 0x1cu));
    sp = (sp) - (0x24u);
    r1 = 0x0u;
    r3 = (~(0x0u));
    _cfg_wr8((r0 + 0x1au), r1);
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd32((r0 + 0x1eu));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x22u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x26u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x2au));
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_rd32((r0 + 0x2eu));
    _cfg_wr32((sp + 0x18u), r1);
    r0 = _cfg_rd32((r0 + 0x32u));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = __h18_call_0027de00(r0, r1, r2, r3);
    r0 = 0x2u;
    r0 = __h18_call_00285f14(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x1u;
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003948d0, 104)
extern "C" u32 __h18_lift_003948d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003948d0");
extern "C" u32 __h18_lift_003948d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r3;
    r0 = _cfg_rd32((r0 + 0x4u));
    r8 = _cfg_rd32((r1 + 0x4u));
    { u32 _a = (r2 + 0x4u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r6 = (r0) + (0x40u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z) { goto L_00394914; }
L_003948f0:;
    r0 = _cfg_rd32(r4);
    r1 = r8;
    r0 = __h18_call_0036b5b0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = r6;
    r0 = __h18_call_0036840c(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!Z) { goto L_003948f0; }
L_00394914:;
    r0 = _cfg_rd32((r6 + 0x6cu));
    _cfg_wr32(r0, r7);
    r0 = 0x2u;
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002c5e10(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x6cu));
    _cfg_wr32((r2 + (r4 << 2u)), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00397120, 56)
extern "C" u32 script_vm_func_00397120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x98u)));
    if (t0 != 0x0u) {
        u32 t1 = script_vm_func_002a7aa0(t0, a1, a2, a3);
        *reinterpret_cast<u32*>((a0 + 0x98u)) = static_cast<u32>(0x0u);
    }
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x9cu)));
    if (t2 == 0x0u) return t2;
    u32 t3 = script_vm_func_002a7aa0(t2, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x9cu)) = static_cast<u32>(0x0u);
    return t3;
}
// DECOMP_FUNC(0x00397158, 176)
extern "C" u32 __h18_lift_00397158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00397158");
extern "C" u32 __h18_lift_00397158(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x8u);
    r4 = r0;
    _cfg_wr32(r1, r5);
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x4u), r5);
    _cfg_wr8((r1 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { _cfg_wr32((r4 + 0x18u), r1); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { _cfg_wr32((r4 + 0x1cu), r1); }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r6 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z) { goto L_003971e8; }
L_003971b4:;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r7 = r6; }
    if (!Z) { r7 = (r6) + (0x4u); }
    r0 = r7;
    r0 = __h18_call_00232ab4(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_00232a54(r0, r1, r2, r3);
    r1 = r6;
    r6 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z) { goto L_003971b4; }
L_003971e8:;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_00232ab4(r0, r1, r2, r3);
    r0 = (r4) + (0x4u);
    /* nop/hint */
    r0 = __h18_call_00232a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00398a4c, 68)
extern "C" u32 camp_func_00398a4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x400u);
    u32 t1 = (t0 + 0x308u);
    u32 t2 = camp_func_002b9220(t1, 0x0u, a2, a3);
    if (t2 != 0x0u) {
        *reinterpret_cast<u8*>((a0 + 0x1u)) = static_cast<u8>(0x2u);
        *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    }
    u32 t3 = ui_func_002bef7c(t1, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((a0 + 0xa4u)) = static_cast<u32>(t3);
    return t3;
}
// DECOMP_FUNC(0x00398a90, 172)
extern "C" u32 __h18_lift_00398a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00398a90");
extern "C" u32 __h18_lift_00398a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x308u);
    r5 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398b2c; }
    r1 = _cfg_rd8((r4 + 0x29u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00398af0; }
    r3 = _cfg_rd8((r4 + 0x21u));
    r1 = _cfg_rd8s((r4 + 0x2au));
    r2 = _cfg_rd8s((r4 + 0x2bu));
    _cfg_wr8((r4 + 0x20u), r3);
    r3 = (r4) + (0x10u);
    _cfg_wr8((r4 + 0x29u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0023282c(r0, r1, r2, r3);
    r0 = 0x96u;
    goto L_00398b0c;
L_00398af0:;
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr8((r4 + 0x29u), r1);
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = r4;
    r0 = __h18_call_0023282c(r0, r1, r2, r3);
    r0 = 0x97u;
L_00398b0c:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = 0xbu;
    r0 = r4;
    r0 = __h18_call_00297178(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00398b2c:;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xa4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039c280, 56)
extern "C" u32 func_0039c280(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0039c798(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    u32 t2 = (a0 + 0x5800u);
    u32 t3 = (t2 + 0x28cu);
    u32 t4 = (t1 & ~(0x10u));
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(t4);
    u32 t5 = (a0 + 0x5a00u);
    u32 t6 = (t5 + 0x8du);
    *reinterpret_cast<u8*>(t3) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>(t6) = static_cast<u8>(0x1u);
    return 0x1u;
}
// DECOMP_FUNC(0x0039fd54, 144)
extern "C" u32 __h18_lift_0039fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0039fd54");
extern "C" u32 __h18_lift_0039fd54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r7 = r1;
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r5 = r2;
    r6 = r3;
    s[16] = _cfg_rd32((sp + 0x30u));
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039fda0; }
    r2 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd16s(r1); }
    if (Z) { r0 = _cfg_rd16s((r1 + 0x2u)); }
    if (Z) { goto L_0039fdb0; }
L_0039fda0:;
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r2 = (r1) & ~(0x8000u);
    r0 = (r0) & ~(0x8000u);
L_0039fdb0:;
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = r7;
    _cfg_wr32((sp + 0x10u), s[16]);
    r2 = r4;
    r1 = 0x1cu;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_00231178(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039fde4, 88)
extern "C" u32 __h18_lift_0039fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fde4");
extern "C" u32 __h18_lift_0039fde4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    s[0] = r2;
    s[1] = r3;
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r12 = r1;
    r0 = 0x0u;
    r4 = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32(sp, r0);
    r3 = r4;
    r0 = r12;
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r1 = s[1];
    r2 = s[0];
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039fe50, 60)
extern "C" u32 camp_func_0039fe50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x3u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x1u))) : (t2);
    u32 t4 = (a1 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a1 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}
// DECOMP_FUNC(0x0039fe8c, 56)
extern "C" u32 camp_func_0039fe8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a1 < t2) ? ((t1 + (a1 << 0x4u))) : (t3);
    return t4;
}
// DECOMP_FUNC(0x0039fef4, 76)
extern "C" u32 __h18_lift_0039fef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0039fef4");
extern "C" u32 __h18_lift_0039fef4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = _cfg_rd16(r0);
    r6 = _cfg_rd16(r1);
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r7, r0, N, Z, C, V);
    if (!Z) { goto L_0039ff3c; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_0039ff3c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a0334, 76)
extern "C" u32 __h18_lift_003a0334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0334");
extern "C" u32 __h18_lift_003a0334(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = _cfg_rd16(r0);
    r6 = _cfg_rd16(r1);
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_003a037c; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a037c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a04a0, 136)
extern "C" u32 __h18_lift_003a04a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a04a0");
extern "C" u32 __h18_lift_003a04a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0508; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0504; }
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a04e0; }
L_003a04cc:;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003a0504; }
L_003a04e0:;
    r0 = _cfg_rd16((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0500; }
L_003a04ec:;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0504; }
L_003a0500:;
    r0 = 0x2u;
L_003a0504:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003a0508:;
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a04cc; }
    r0 = _cfg_rd16((r4 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { goto L_003a04ec; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a0528, 340)
extern "C" u32 __h18_lift_003a0528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a0528");
extern "C" u32 __h18_lift_003a0528(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r5 = r0;
    r4 = _cfg_rd32((r1 + 0x4u));
    r0 = __h18_call_00152434(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    r7 = (sp) + (0x14u);
    r6 = (sp) + (0x8u);
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    if (Z) { goto L_003a05e8; }
    r1 = 0xfau;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r4 = (sp) + (0xcu);
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_002348e0(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r1 = 0xfbu;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_002348a0(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r1 = 0xfcu;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_00234840(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003a05e8:;
    r1 = 0xfdu;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r4 = (sp) + (0xcu);
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_002348e0(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r1 = 0xfeu;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_002348a0(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r1 = 0xffu;
    r0 = 0x2bu;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_00234840(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a067c, 340)
extern "C" u32 __h18_lift_003a067c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a067c");
extern "C" u32 __h18_lift_003a067c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x38u);
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32((r0 + 0x64u));
    r1 = (sp) + (0x30u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    r0 = r4;
    if (Z) { goto L_003a073c; }
    r0 = _cfg_rd16s((r0 + 0x56u));
    r7 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x54u));
    r6 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x58u));
    lr = (sp) + (0x28u);
    r1 = 0x3cu;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = 0x3au;
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = 0x3bu;
    r6 = 0x3eu;
    r7 = 0x3du;
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x14u), r2);
    r12 = 0x39u;
    r5 = 0x3fu;
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (sp) + (0x30u);
    r3 = 0x2bu;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r2 = s[1];
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a073c:;
    /* nop */
    r0 = _cfg_rd16s((r0 + 0x56u));
    r7 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x54u));
    r6 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x58u));
    lr = (sp) + (0x28u);
    r1 = 0x43u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r8);
    }
    r2 = 0x41u;
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((sp + 0x1cu), r0);
    r3 = 0x42u;
    r6 = 0x45u;
    r7 = 0x44u;
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x14u), r2);
    r12 = 0x40u;
    r5 = 0x46u;
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (sp) + (0x30u);
    r3 = 0x2bu;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r2 = s[1];
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a0804, 140)
extern "C" u32 __h18_lift_003a0804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0804");
extern "C" u32 __h18_lift_003a0804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = r1;
    r9 = _cfg_rd16(r0);
    r8 = _cfg_rd16(r1);
    r7 = r6;
    r0 = r9;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_003a0844; }
    r0 = r9;
    r0 = __h18_call_00231060(r0, r1, r2, r3);
    r6 = r0;
L_003a0844:;
    r0 = r8;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_003a0868; }
    r0 = r8;
    r0 = __h18_call_00231060(r0, r1, r2, r3);
    r7 = r0;
L_003a0868:;
    r0 = _cfg_sub_f(r7, r6, N, Z, C, V);
    if (!Z) { goto L_003a088c; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a088c:;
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
// DECOMP_FUNC(0x003a0890, 68)
extern "C" u32 __h18_lift_003a0890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0890");
extern "C" u32 __h18_lift_003a0890(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003a08d0; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a08d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a08d4, 68)
extern "C" u32 __h18_lift_003a08d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a08d4");
extern "C" u32 __h18_lift_003a08d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002466dc(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002466dc(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003a0914; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a0914:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a0918, 96)
// 28 trailing bytes after an unconditional return are emitted as literal/data words.
extern "C" u32 __h18_lift_003a0918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0918");
extern "C" u32 __h18_lift_003a0918(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_00230f98(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003a0958; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a0958:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r1 = _cfg_rd16((r0 + 0x2u));
    r2 = 0x0u;
    _cfg_wr16(r0, r2);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    r1 = (((r1 << 10u)) >= 32u ? 0u : ((r1) << (((r1 << 10u)) & 31u)));
    _cfg_wr16((r0 + 0x2u), r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a0978, 68)
extern "C" u32 __h18_lift_003a0978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a0978");
extern "C" u32 __h18_lift_003a0978(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002466dc(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002466dc(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003a09b8; }
    r0 = r5;
    r6 = r4;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a09b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a7d74, 144)
extern "C" u32 __h18_lift_003a7d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003a7d74");
extern "C" u32 __h18_lift_003a7d74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x188u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = __h18_call_002958bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7e00; }
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7e00; }
    r0 = __h18_call_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a7e00; }
    r0 = (r4) + (0x96u);
    r0 = __h18_call_0022df64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a7e00; }
    r0 = 0x0u;
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = 0xcu;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003a7e00:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a8004, 200)
extern "C" u32 __h18_lift_003a8004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a8004");
extern "C" u32 __h18_lift_003a8004(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003a80c8; }
    r0 = __h18_call_002e3118(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a80c8; }
    r0 = 0x0u;
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r6 = ((r5) & 0xFFFFu);
    r0 = __h18_call_0029c49c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a8070; }
    r1 = _cfg_rd8((r4 + 0x5a5u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (!Z) { r2 = 0x1u; }
    r1 = r6;
    r0 = __h18_call_0029c468(r0, r1, r2, r3);
L_003a8070:;
    r6 = 0x0u;
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd8s((r4 + 0x94u));
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = ((r5) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r5 = r0;
    r0 = (0x0u) - (r5);
    r0 = __h18_call_00295ea8(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x28u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_003a80c8:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a820c, 264)
extern "C" u32 __h18_lift_003a820c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a820c");
extern "C" u32 __h18_lift_003a820c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_003ad900(r0, r1, r2, r3);
    r4 = r0;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a830c; }
    r1 = _cfg_rd8((r4 + 0x48u));
    r0 = (r4) + (0x500u);
    lr = (sp) + (0x1cu);
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd32((r4 + 0x30u));
    r2 = 0x3cu;
    _cfg_wr32((sp + 0x30u), r1);
    r1 = _cfg_rd16(r4);
    _cfg_wr16((sp + 0x18u), r1);
    r1 = _cfg_rd16((r4 + 0x2u));
    _cfg_wr16((sp + 0x1au), r1);
    r1 = _cfg_rd16((r0 + 0x90u));
    r3 = _cfg_rd16((r4 + 0x4u));
    r1 = (r1) + (r3);
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r4 + 0x20u));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd16((r4 + 0x6u));
    r3 = _cfg_rd16((r0 + 0x92u));
    r1 = (r1) + (r3);
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd16((r4 + 0x22u));
    _cfg_wr16((sp + 0xeu), r1);
    r1 = _cfg_rd16((r4 + 0x8u));
    r3 = _cfg_rd16((r0 + 0x94u));
    r1 = (r1) + (r3);
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd16((r4 + 0x24u));
    _cfg_wr16((sp + 0x10u), r1);
    r1 = _cfg_rd16((r4 + 0xau));
    r3 = _cfg_rd16((r0 + 0x96u));
    r1 = (r1) + (r3);
    _cfg_wr16((sp + 0x8u), r1);
    r1 = _cfg_rd16((r4 + 0x26u));
    _cfg_wr16((sp + 0x12u), r1);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0xcu));
    r0 = (r0) + (r1);
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd16((r4 + 0x28u));
    _cfg_wr16((sp + 0x14u), r0);
    r0 = (r4) + (0x34u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = _cfg_rd8((r4 + 0x601u));
    r0 = _cfg_rd8((sp + 0x16u));
    r1 = (r2) & ((r1 << 2u));
    r0 = (r0) & ~(0x3cu);
    r0 = (r0) | (r1);
    _cfg_wr8((sp + 0x16u), r0);
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_001ad328(r0, r1, r2, r3);
L_003a830c:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aaa90, 108)
extern "C" u32 __h18_lift_003aaa90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aaa90");
extern "C" u32 __h18_lift_003aaa90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_003aaaf8; }
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003aaaf8; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003aaaf8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aab54, 112)
extern "C" u32 __h18_lift_003aab54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003aab54");
extern "C" u32 __h18_lift_003aab54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_003aabc0; }
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2cu));
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003aabc0; }
    r0 = _cfg_rd16(r4);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_003aabc0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aae3c, 108)
extern "C" u32 __h18_lift_003aae3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aae3c");
extern "C" u32 __h18_lift_003aae3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r0 + 0x26u));
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_003aaea4; }
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003aaea4; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003aaea4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003aaf58, 112)
extern "C" u32 __h18_lift_003aaf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003aaf58");
extern "C" u32 __h18_lift_003aaf58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r0 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_003aafc4; }
    r0 = _cfg_rd16((r6 + 0x26u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
    r0 = _cfg_rd16((r7 + 0x26u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2cu));
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003aafc4; }
    r0 = _cfg_rd16(r5);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_003aafc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ab058, 120)
extern "C" u32 __h18_lift_003ab058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003ab058");
extern "C" u32 __h18_lift_003ab058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ab0cc; }
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003ab0cc; }
    r0 = 0x0u;
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_0028ccb0(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r5 = _cfg_rd32((r0 + 0x5b4u));
    r0 = (0x0u) - (r5);
    r0 = __h18_call_00295ea8(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x1u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003ab0cc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
